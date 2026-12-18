/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRINITY_FOREVER_SINGLE_BUTTON_H
#define TRINITY_FOREVER_SINGLE_BUTTON_H

#include <array>
#include "CellImpl.h"
#include "DB2Stores.h"
#include "ForeverComboPoints.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "SharedDefines.h"
#include "SpellAuraDefines.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "UpdateFields.h"
#include <algorithm>
#include <array>

// Forever single button: one button that stands for the next spell of a fixed priority list. Spells 1500000 (Destruction warlock),
// 1500001 (Protection warrior), 1500002 (Hunter), 1500003 (Arcane Fire mage) and 1500004 (Rogue) (hotfix rows only, they never cast themselves) are swapped for the picked spell when the client
// asks to cast them (WorldSession::HandleCastSpellOpcode), and ".sba" casts the picked spell at the selected unit. Either way the
// picked spell casts as if its own button was pressed. The list is chosen by the character's class.
// 2026-11-14: the buttons sit on real, unused client test spells. The client only counts a learned spell as known (and shows it in
// the spellbook) when the spell ID exists in its own data, so the first IDs (1500000-1500005, hotfix rows only) never appeared there.
// Hotfix rows rename the test spells and replace their effect, see ALL_CHANGES.sql section 6.
// 2026-11-15: three druid buttons (Balance, Feral cat, Feral bear), ALL_CHANGES.sql sections 6i-6k.
// 2026-11-15: one universal button (Teddy's idea): it picks the list from the class and the talent tab with the most points,
// see DominantTalentTab and Pick. ALL_CHANGES.sql section 6l. The older per-spec buttons keep working.
// 2026-11-16: paladin (Retribution and Protection lists) on the universal button. From now on every new list goes on the universal
// button (Teddy): no new button spells, no SQL.
// 2026-11-16: mage lists per talent tab (Arcane, Fire, Frost) on the universal button. The Arcane Fire button keeps its own list.
// 2026-11-16: hunter lists per talent tab (Beast Mastery, Marksmanship, Survival) on the universal button; Volley left the
// Marksmanship list (Teddy: the channel breaks after a second whatever is done, it looks bugged on the server).
// 2026-11-17: Volley back on the Marksmanship and Beast Mastery lists with 3 or more enemies around the target (Teddy fixes the
// channel interrupt flags in the spell editor).
// 2026-11-17: Volley is now a normal 1.5 s cast with a 6 s cooldown (Teddy reworked it, no channel). Survival list: Volley after
// Explosive Trap with 3 or more enemies around the target, and the Survival list starts the melee auto attack.
// 2026-11-18: Balance list order (Teddy): Mark of the Wild and Thorns first when missing on the player, Moonkin Form, Insect Swarm and
// Moonfire (spread), Hurricane with 3 or more enemies (now a 2 s cast, 10 s cooldown, ground spell like Volley), then Starfire/Wrath.
// 2026-11-16: Arms warrior list on the universal button, so the warrior has all three tabs (Arms, Fury, Protection).
// 2026-11-16: Affliction and Demonology warlock lists on the universal button (Destruction is the list of the first button).
namespace ForeverSingleButton
{
    constexpr uint32 SpellId = 6747;            // Destruction warlock button (client test spell "Test Combo")
    constexpr uint32 WarriorSpellId = 6748;     // Protection warrior button ("Test Finishing")

    constexpr uint32 HunterSpellId = 448;       // Hunter button ("Editor test spell 2")

    constexpr uint32 MageSpellId = 260;         // Arcane Fire mage button ("Charm (TEST)")

    constexpr uint32 RogueSpellId = 18209;     // Rogue button ("Test Grow")

    constexpr uint32 FuryWarriorSpellId = 18210;  // Fury warrior button ("Test Shrink")

    constexpr uint32 BalanceDruidSpellId = 18800; // Balance druid button ("Light Test")
    constexpr uint32 CatDruidSpellId = 6954;      // Feral cat druid button ("Nalpak (TEST)")
    constexpr uint32 BearDruidSpellId = 739;      // Feral bear druid button ("Debuff Fire Resist (TEST)")

    constexpr uint32 UniversalSpellId = 6766;     // Universal button, any class ("Test of Lore")

    // Cast animations (2026-11-15): true = a button press starts the picked spell like a server cast, so the client plays the spell's
    // own cast animation and hand effects. false = the old way (the client's silent button cast is linked to the real one: it works,
    // but the character stands still while casting). Set to false and rebuild if the button misbehaves (global cooldown sweep, queueing).
    constexpr bool ServerSideCast = true;

    inline bool IsButton(uint32 spellId)
    {
        return spellId == SpellId || spellId == WarriorSpellId || spellId == HunterSpellId || spellId == MageSpellId || spellId == RogueSpellId || spellId == FuryWarriorSpellId
            || spellId == BalanceDruidSpellId || spellId == CatDruidSpellId || spellId == BearDruidSpellId
            || spellId == UniversalSpellId;
    }

    // The talent tab the character has put the most points in: 0, 1 or 2, counted left to right as in the talent window
    // (warrior: Arms, Fury, Protection; druid: Balance, Feral Combat, Restoration). Another tab only beats defaultTab with strictly
    // more points, so a character with no points spent, or a tie, gets defaultTab.
    // Forever keeps Classic talents as trait entries (talent node + rank) in the active combat trait config. Each class has one
    // TraitTree holding all three tabs; a node's tab shows in its PosX (TraitNode.db2): below 4000 the first tab, 4000 to 8000 the
    // second, 8000 to 12000 the third (checked for all nine class trees in Forever's data).
    inline uint32 DominantTalentTab(Player const* player, uint32 defaultTab)
    {
        std::array<int32, 3> points = { };
        if (UF::TraitConfig const* config = player->GetTraitConfig(player->m_activePlayerData->ActiveCombatTraitConfigID))
            for (UF::TraitEntry const& entry : config->Entries)
                if (entry.Rank > 0)
                    if (TraitNodeEntry const* node = sTraitNodeStore.LookupEntry(entry.TraitNodeID))
                        if (node->PosX >= 0 && node->PosX < 12000)
                            points[node->PosX < 4000 ? 0 : node->PosX < 8000 ? 1 : 2] += entry.Rank;

        uint32 best = defaultTab < points.size() ? defaultTab : 0;
        for (uint32 tab = 0; tab < points.size(); ++tab)
            if (points[tab] > points[best])
                best = tab;
        return best;
    }

    // A press while a channel runs (Arcane Missiles and the like) does nothing, so the button never cuts the channel short.
    // Volley used to be such a channel; since 2026-11-17 it is a normal cast, so this no longer touches it.
    inline bool Channeling(Player const* caster) { return caster->GetCurrentSpell(CURRENT_CHANNELED_SPELL) != nullptr; }

    // Whether the spell is aimed at a spot on the ground. The button then casts it at the target's position, no circle to place.
    inline bool IsGroundSpell(SpellInfo const* spellInfo) { return (spellInfo->GetExplicitTargetMask() & TARGET_FLAG_DEST_LOCATION) != 0; }

    // Melee lists (warrior, rogue, paladin, druid in Cat or Bear Form, Survival hunter) start the auto attack on the target when the
    // press is made and the caster is not already swinging at that target. Ranged casters, Beast Mastery and Marksmanship hunters (they
    // use Auto Shot) and the Balance list never do. The Survival hunter only starts it with the target in melee reach, so a press at
    // range (Hunter's Mark, a trap, Volley) leaves a running Auto Shot alone.
    inline void StartAutoAttack(Player* caster, Unit* target)
    {
        if (!target || target == caster || caster->IsMounted() || !caster->IsAlive())
            return;

        switch (caster->GetClass())
        {
            case CLASS_WARRIOR:
            case CLASS_ROGUE:
            case CLASS_PALADIN:
                break;
            case CLASS_SHAMAN:
                // Enhancement only (second tab), with the target in melee reach
                if (DominantTalentTab(caster, 1) != 1 || !caster->IsWithinMeleeRange(target))
                    return;
                break;
            case CLASS_DRUID:
            {
                uint32 const form = uint32(caster->GetShapeshiftForm());
                if (form != 1 && form != 5 && form != 8) // Cat, Bear, Dire Bear
                    return;
                break;
            }
            case CLASS_HUNTER:
                // Survival only: the third talent tab (the same choice Pick makes, Marksmanship being the default)
                if (DominantTalentTab(caster, 1) != 2 || !caster->IsWithinMeleeRange(target))
                    return;
                break;
            default:
                return;
        }

        if (!target->IsAlive() || !caster->IsValidAttackTarget(target))
            return;
        if (caster->GetVictim() == target && caster->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
            return;

        caster->Attack(target, true);
    }

    // Called just before the picked spell is cast: a channelled pick first stops Auto Shot, whose shots would cut the channel short.
    // The hunter list starts Auto Shot again on the first press after the channel. (Written for the old channelled Volley; since
    // 2026-11-17 Volley is a normal cast and this check does not fire for it.)
    inline void BeforeCast(Player* caster, SpellInfo const* spellInfo, Unit* target = nullptr)
    {
        StartAutoAttack(caster, target);

        if (spellInfo->IsChanneled() && caster->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL))
            caster->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);

        // Druid: a picked spell that the current form refuses but the caster form allows (the Balance list in Cat or Bear Form without
        // Moonkin Form, Cat or Dire Bear Form out of Moonkin Form) first drops the form, then casts.
        uint32 const form = uint32(caster->GetShapeshiftForm());
        if (caster->GetClass() == CLASS_DRUID && form
            && spellInfo->CheckShapeshift(form) != SPELL_CAST_OK && spellInfo->CheckShapeshift(0) == SPELL_CAST_OK)
            caster->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT);
    }

    // Live enemies within radius of the target (the target included) that fight the caster or the pet and are not under a
    // crowd control that damage breaks. 2 or more makes the button use its area spells. With opener, a caster who is not fighting yet
    // also counts the hostile ones that stand there, so a pull can start with the area spell.
    inline std::vector<Unit*> Enemies(Player* caster, Unit const* target, float radius, bool opener = false)
    {
        std::vector<Unit*> units;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(target, caster, radius);
        Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(target, units, check);
        Cell::VisitAllObjects(target, searcher, radius);

        Pet const* pet = caster->GetPet();
        std::erase_if(units, [&](Unit const* unit)
        {
            if (!unit->IsAlive() || unit->HasBreakableByDamageCrowdControlAura())
                return true;
            if (unit == target || unit->IsInCombatWith(caster) || (pet && unit->IsInCombatWith(pet)))
                return false;
            return !(opener && !caster->IsInCombat() && unit->IsHostileTo(caster));
        });
        return units;
    }

    inline uint32 CountEnemies(Player* caster, Unit const* target, float radius)
    {
        return uint32(Enemies(caster, target, radius).size());
    }

    // Whether the caster could cast the spell right now as far as the spell itself is concerned (the target, range and line of sight
    // are the cast's own business): off cooldown, right stance, aura state, required item, reagents and the power cost. A press then
    // never picks a spell the cast would refuse for one of these. With ignoreForm the spell is judged as if the caster stood in caster
    // form (druid: BeforeCast drops the form for such a spell).
    inline bool Usable(Player* caster, uint32 spellId, bool ignoreForm = false)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
        if (!spellInfo || !caster->GetSpellHistory()->IsReady(spellInfo))
            return false;

        if (spellInfo->CheckShapeshift(ignoreForm ? 0 : uint32(caster->GetShapeshiftForm())) != SPELL_CAST_OK)
            return false;

        if (spellInfo->CasterAuraState && !caster->HasAuraState(AuraStateType(spellInfo->CasterAuraState), spellInfo, caster))
            return false;
        if (spellInfo->ExcludeCasterAuraState && caster->HasAuraState(AuraStateType(spellInfo->ExcludeCasterAuraState), spellInfo, caster))
            return false;

        if (!caster->HasItemFitToSpellRequirements(spellInfo))
            return false;

        if (!caster->CanNoReagentCast(spellInfo))
            for (size_t i = 0; i < spellInfo->Reagent.size(); ++i)
                if (spellInfo->Reagent[i] > 0 && caster->GetItemCount(uint32(spellInfo->Reagent[i])) < uint32(spellInfo->ReagentCount[i]))
                    return false;

        for (SpellPowerCost const& cost : spellInfo->CalcPowerCost(caster, spellInfo->GetSchoolMask()))
            if (cost.Power != POWER_HEALTH && cost.Amount > 0 && caster->GetPower(cost.Power) < cost.Amount)
                return false;

        return true;
    }

    // Whether the spell's aura should be put on the unit now: the unit does not carry it (the caster's own, or anyone's with anyCaster)
    // and is not immune to the spell or its school. An immune enemy is skipped, the button never retries a spell that cannot land.
    inline bool NeedsAura(Player* caster, Unit const* unit, uint32 spellId, bool anyCaster = false)
    {
        if (anyCaster ? unit->HasAura(spellId) : unit->HasAura(spellId, caster->GetGUID()))
            return false;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
        if (!spellInfo)
            return false;

        return !unit->IsImmunedToSpell(spellInfo, 0xFFFFFFFFu, caster) && !unit->IsImmunedToDamage(caster, spellInfo);
    }

    // Like NeedsAura, and also true when the aura is on the unit with refreshMs or less left: the button renews it just before it drops.
    inline bool NeedsAuraOrRefresh(Player* caster, Unit const* unit, uint32 spellId, int32 refreshMs = 2000, bool anyCaster = false)
    {
        Aura const* aura = anyCaster ? unit->GetAura(spellId) : unit->GetAura(spellId, caster->GetGUID());
        if (aura && (aura->IsPermanent() || aura->GetDuration() > refreshMs))
            return false;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
        if (!spellInfo)
            return false;

        return !unit->IsImmunedToSpell(spellInfo, 0xFFFFFFFFu, caster) && !unit->IsImmunedToDamage(caster, spellInfo);
    }

    // Another enemy within radius of the target (one that fights the caster or the pet) that needs the spell and that the cast can
    // reach from where the caster stands: in front, in sight, and in melee reach (melee) or inside the spell's range. nullptr when none.
    template <class NeedsCheck>
    inline Unit* SpreadTarget(Player* caster, Unit const* target, uint32 spellId, float radius, bool melee, NeedsCheck needs)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
        if (!spellInfo)
            return nullptr;

        for (Unit* enemy : Enemies(caster, target, radius))
        {
            if (enemy == target || !caster->HasInArc(float(M_PI), enemy) || !caster->IsWithinLOSInMap(enemy))
                continue;
            if (melee ? !caster->IsWithinMeleeRange(enemy) : caster->GetDistance(enemy) > spellInfo->GetMaxRange(false, caster))
                continue;
            if (needs(enemy))
                return enemy;
        }
        return nullptr;
    }

    // Destruction warlock.
    inline uint32 PickWarlock(Player* caster, Unit*& target)
    {
        auto active = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) ? spellId : 0;
        };
        auto ready = [caster](uint32 spellId)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
            return spellInfo && caster->GetSpellHistory()->IsReady(spellInfo);
        };

        // Corruption, Immolate, Curse of Agony: when the target does not carry the caster's own
        for (uint32 firstRank : { 172u, 348u, 980u })
            if (uint32 const spellId = active(firstRank))
                if (NeedsAura(caster, target, spellId))
                    return spellId;

        // The same three on every other enemy near the target that fights the caster or the pet: the cast goes to that enemy (target is
        // changed for the caller), the player's selection stays. Only enemies the cast can reach: in front, in sight, in range, mana there.
        for (Unit* enemy : Enemies(caster, target, 30.0f))
        {
            if (enemy == target || !caster->HasInArc(float(M_PI), enemy) || !caster->IsWithinLOSInMap(enemy))
                continue;

            for (uint32 firstRank : { 172u, 348u, 980u })
            {
                uint32 const spellId = active(firstRank);
                if (!spellId || !NeedsAura(caster, enemy, spellId) || !Usable(caster, spellId))
                    continue;

                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
                if (caster->GetDistance(enemy) > spellInfo->GetMaxRange(false, caster))
                    continue;

                target = enemy;
                return spellId;
            }
        }

        // Rain of Fire: with 3 or more enemies around the target, cast at the target's feet (a press during the channel does nothing)
        if (uint32 const spellId = active(5740u))
            if (Usable(caster, spellId) && CountEnemies(caster, target, 8.0f) >= 3)
                return spellId;

        // Shadowburn: when off cooldown and a Soul Shard is in the bags (a cast without one only fails)
        if (uint32 const spellId = active(17877u))
            if (Usable(caster, spellId))
                return spellId;

        // Conflagrate: when off cooldown
        if (uint32 const spellId = active(1293817u))
            if (ready(spellId))
                return spellId;

        // Incinerate, else Shadow Bolt
        for (uint32 firstRank : { 412758u, 686u })
            if (uint32 const spellId = active(firstRank))
                return spellId;

        return 0;
    }

    // Affliction and Demonology warlock, on the universal button (2026-11-16, Teddy's lists; ids checked against Forever's data,
    // the damage over time spells and Shadow Bolt are the Destruction list's). "Refresh" = the caster's own is missing or has
    // 2 seconds or less left.
    //
    // Affliction: Life Tap (mana below 20%; not while health is below 30%, my addition); Siphon Life (caster below 50% health and the
    // target lacks the caster's own); Bane of Agony, Curse of the Elements (anyone's counts, a target holds one), Corruption on the
    // target (refresh); Bane of Agony and Corruption on the other enemies near the target (refresh); Shadow Bolt with Shadow Trance;
    // Wrack when known, else Shadow Bolt.
    // Demonology: Curse of the Elements, Immolate, Corruption on the target (refresh); Immolate and Corruption on the other enemies
    // near the target (refresh); Soul Fire with Decimation; Searing Pain when known, else Shadow Bolt.
    //
    // Shadow Trance 17941 is the real buff (Nightfall's instant Shadow Bolt). Decimation 440870 is the always-on passive of the
    // talent, its buff (Soul Fire casts faster) is 440873: Teddy's rule is "with Decimation talented", so Soul Fire is cast whenever
    // it can be while either one is on the warlock. Siphon Life 18881 is the last of four spells without rank links in the data
    // (18265, 18879, 18880, 18881), the highest one known is cast. Wrack is a channel: a press during it does nothing.
    namespace WarlockSpec
    {
        constexpr uint32 LifeTap             = 1454;
        constexpr uint32 BaneOfAgony         = 980;
        constexpr uint32 CurseOfTheElements  = 440892;
        constexpr uint32 Corruption          = 172;
        constexpr uint32 Immolate            = 348;
        constexpr uint32 ShadowBolt          = 686;
        constexpr uint32 ShadowTrance        = 17941;
        constexpr uint32 Wrack               = 1316697;
        constexpr uint32 SoulFire            = 6353;
        constexpr uint32 SearingPain         = 5676;
        constexpr uint32 DecimationPassive   = 440870;
        constexpr uint32 DecimationBuff      = 440873;
        constexpr std::array<uint32, 4> SiphonLife = { 18881, 18880, 18879, 18265 };
        constexpr float LifeTapManaPct       = 20.0f;
        constexpr float LifeTapMinHealthPct  = 30.0f;
        constexpr float SiphonLifeHealthPct  = 50.0f;
        constexpr int32 RefreshMs            = 2000;
        constexpr float SpreadRadius         = 30.0f;
    }

    // The spell of a warlock list when it is known and usable now
    inline uint32 WarlockPick(Player* caster, uint32 firstRank)
    {
        uint32 const spellId = caster->ResolveSupersededRank(firstRank);
        return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
    }

    // The listed damage over time spells on the other enemies near the target, each when missing there or about to drop: the cast
    // goes to that enemy (target is changed for the caller), the player's selection stays.
    template <size_t N>
    inline uint32 WarlockSpread(Player* caster, Unit*& target, std::array<uint32, N> const& firstRanks)
    {
        for (uint32 firstRank : firstRanks)
            if (uint32 const spellId = WarlockPick(caster, firstRank))
                if (Unit* enemy = SpreadTarget(caster, target, spellId, WarlockSpec::SpreadRadius, false,
                    [&](Unit const* unit) { return NeedsAuraOrRefresh(caster, unit, spellId, WarlockSpec::RefreshMs); }))
                {
                    target = enemy;
                    return spellId;
                }
        return 0;
    }

    inline uint32 PickAfflictionWarlock(Player* caster, Unit*& target)
    {
        // Life Tap: below 20% mana
        if (float(caster->GetPower(POWER_MANA)) * 100.0f < WarlockSpec::LifeTapManaPct * float(caster->GetMaxPower(POWER_MANA))
            && caster->GetHealthPct() >= WarlockSpec::LifeTapMinHealthPct)
            if (uint32 const spellId = WarlockPick(caster, WarlockSpec::LifeTap))
                return spellId;

        // Siphon Life: caster below 50% health, when the target does not carry the caster's own
        if (caster->GetHealthPct() < WarlockSpec::SiphonLifeHealthPct)
            for (uint32 id : WarlockSpec::SiphonLife)
                if (caster->HasActiveSpell(id))
                {
                    if (Usable(caster, id) && NeedsAuraOrRefresh(caster, target, id, WarlockSpec::RefreshMs))
                        return id;
                    break;
                }

        // Bane of Agony, Curse of the Elements, Corruption on the target
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::BaneOfAgony))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs))
                return spellId;
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::CurseOfTheElements))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs, true))
                return spellId;
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::Corruption))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs))
                return spellId;
		        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::Corruption))
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::Immolate))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs))
                return spellId;
		        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::Immolate))

        // Bane of Agony and Corruption on the other enemies near the target
        if (uint32 const spellId = WarlockSpread(caster, target, std::array<uint32, 2>{ WarlockSpec::BaneOfAgony, WarlockSpec::Corruption }))
            return spellId;

        // Shadow Bolt: with Shadow Trance
        if (caster->HasAura(WarlockSpec::ShadowTrance))
            if (uint32 const spellId = WarlockPick(caster, WarlockSpec::ShadowBolt))
                return spellId;

        // Wrack when known, else Shadow Bolt
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::Wrack))
            return spellId;
        return WarlockPick(caster, WarlockSpec::ShadowBolt);
    }

    inline uint32 PickDemonologyWarlock(Player* caster, Unit*& target)
    {
        // Bane of Agony, Curse of the Elements, Immolate, Corruption on the target
		if (uint32 const spellId = WarlockPick(caster, WarlockSpec::BaneOfAgony))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs))
                return spellId;
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::CurseOfTheElements))
            if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs, true))
                return spellId;
        for (uint32 firstRank : { WarlockSpec::Immolate, WarlockSpec::Corruption })
            if (uint32 const spellId = WarlockPick(caster, firstRank))
                if (NeedsAuraOrRefresh(caster, target, spellId, WarlockSpec::RefreshMs))
                    return spellId;

        // Immolate and Corruption on the other enemies near the target
        if (uint32 const spellId = WarlockSpread(caster, target, std::array<uint32, 2>{ WarlockSpec::Immolate, WarlockSpec::Corruption }))
            return spellId;

        // Soul Fire: with Decimation (the talent's passive, or its buff)
        if (caster->HasAura(WarlockSpec::DecimationPassive) || caster->HasAura(WarlockSpec::DecimationBuff) || caster->HasSpell(WarlockSpec::DecimationPassive))
            if (uint32 const spellId = WarlockPick(caster, WarlockSpec::SoulFire))
                return spellId;

        // Searing Pain when known, else Shadow Bolt
        if (uint32 const spellId = WarlockPick(caster, WarlockSpec::SearingPain))
            return spellId;
        return WarlockPick(caster, WarlockSpec::ShadowBolt);
    }

    // Battle Shout (first rank 6673): the rank the warrior holds, when it is usable and the caster does not carry it. All three warrior lists use it.
    inline uint32 PickBattleShout(Player* caster)
    {
        uint32 const spellId = caster->ResolveSupersededRank(6673u);
        if (caster->HasActiveSpell(spellId) && Usable(caster, spellId) && !caster->HasAura(spellId) && !caster->HasAura(6673u))
            return spellId;
        return 0;
    }

    // Protection warrior. Rage is held x10 (Shield Slam 200 = 20 rage). Revenge and Shield Block need Defensive Stance (Rend and Thunder Clap
    // also work in Battle Stance), the button never changes stance: out of it they are skipped and the rest of the list runs.
    // Order: Battle Shout, Revenge, Heroic Strike (rage above 50), Demoralizing Shout, Rend (each when the target lacks the caster's own),
    // Execute (target below 20% health; a Battle/Berserker Stance spell in classic, so Usable skips it in Defensive Stance),
    // Shield Block, Thunder Clap, Shield Slam.
    namespace Prot
    {
        constexpr uint32 Revenge           = 6572;
        constexpr uint32 HeroicStrike      = 78;
        constexpr int32  HeroicStrikeRage  = 500;
        constexpr uint32 DemoralizingShout = 1160;
        constexpr uint32 Rend              = 772;
        constexpr uint32 Execute           = 5308;
        constexpr uint32 ShieldBlock       = 2565;
        constexpr uint32 ThunderClap       = 6343;
        constexpr uint32 ShieldSlam        = 23922;
    }

    inline uint32 PickWarrior(Player* caster, Unit const* target)
    {
        auto active = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) ? spellId : 0;
        };
        // The spell to cast when it is known and usable now
        auto pick = [&](uint32 firstRank) -> uint32
        {
            uint32 const spellId = active(firstRank);
            return spellId && Usable(caster, spellId) ? spellId : 0;
        };
        int32 const rage = caster->GetPower(POWER_RAGE);

        // Battle Shout: when the caster does not carry it
        if (uint32 const spellId = PickBattleShout(caster))
            return spellId;

        // Revenge
        if (uint32 const spellId = pick(Prot::Revenge))
            return spellId;

        // Heroic Strike: above 50 rage, and none queued for the next swing already
        if (rage > Prot::HeroicStrikeRage && !caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(Prot::HeroicStrike))
                return spellId;

        // Demoralizing Shout, Rend: when the target does not carry the caster's own
        for (uint32 firstRank : { Prot::DemoralizingShout, Prot::Rend })
            if (uint32 const spellId = pick(firstRank))
                if (NeedsAura(caster, target, spellId))
                    return spellId;

        // Execute: target below 20% health
        if (target->GetHealthPct() < 20.0f)
            if (uint32 const spellId = pick(Prot::Execute))
                return spellId;

        // Shield Block, Thunder Clap, Shield Slam
        for (uint32 firstRank : { Prot::ShieldBlock, Prot::ThunderClap, Prot::ShieldSlam })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
    }

    // Fury warrior. Rage is held x10 (Cleave 650 = 65 rage). The button never changes stance: Usable() skips what the current stance refuses
    // (Overpower and Execute are Battle Stance spells, Recklessness and Whirlwind Berserker Stance ones in classic) and the list runs on.
    // Order: Battle Shout (not on self), Recklessness, Death Wish, Sunder Armor (target lacks it from anyone),
    // Rend (target lacks the caster's own), Thunder Clap (target in melee range), Execute (target below 20% health), Cleave (rage above 65), Overpower (rage below 30), Bloodthirst, Whirlwind.
    namespace Fury
    {
        constexpr uint32 BattleShout  = 6673;
        constexpr uint32 Recklessness = 1719;
        constexpr uint32 DeathWish    = 12328;
        constexpr uint32 SunderArmor  = 7386;
        constexpr uint32 Rend         = 772;
        constexpr uint32 ThunderClap  = 6343;
        constexpr uint32 Execute      = 5308;
        constexpr uint32 Cleave       = 20569;   // as given by Teddy (the last classic rank); the first rank 845 is tried as well
        constexpr uint32 CleaveFirst  = 845;
        constexpr uint32 Overpower    = 7384;
        constexpr uint32 Bloodthirst  = 23881;
        constexpr uint32 Whirlwind    = 1680;
    }

    inline uint32 PickFuryWarrior(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };
        int32 const rage = caster->GetPower(POWER_RAGE);

        // Battle Shout: when the caster does not carry it
        if (uint32 const spellId = PickBattleShout(caster))
            return spellId;

        // Recklessness, Death Wish: when ready
        for (uint32 firstRank : { Fury::Recklessness, Fury::DeathWish })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        // Sunder Armor: a single stack now (300% effect), so cast it when the target does not carry it from anyone. No rage gate, it costs 15.
        if (uint32 const spellId = pick(Fury::SunderArmor))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;

        // Rend: when the target does not carry the caster's own
        if (uint32 const spellId = pick(Fury::Rend))
            if (NeedsAura(caster, target, spellId))
                return spellId;

        // Thunder Clap: it bursts around the caster, so only with the target in melee range
        if (caster->IsWithinMeleeRange(target))
            if (uint32 const spellId = pick(Fury::ThunderClap))
                return spellId;

        // Execute: target below 20% health
        if (target->GetHealthPct() < 20.0f)
            if (uint32 const spellId = pick(Fury::Execute))
                return spellId;

        // Overpower: below 30 rage (Usable checks the dodge aura state it needs)
        if (rage < 300)
            if (uint32 const spellId = pick(Fury::Overpower))
                return spellId;

        // Bloodthirst, Whirlwind
        for (uint32 firstRank : { Fury::Bloodthirst, Fury::Whirlwind })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
    }

    // Arms warrior, on the universal button (2026-11-16, Teddy's list; ids checked against Forever's data). Rage is held x10.
    // Order: Rend (target lacks the caster's own), Thunder Clap (target in melee range), Overpower (after a dodge, Usable checks its
    // aura state), Mortal Strike, Spearing Strike, Slam, Heroic Strike (rage above 50, none queued for the next swing already).
    // Mortal Strike: Teddy gave 21553, the last of four ranks (12294, 21551, 21552, 21553). The first rank is resolved to the rank
    // the warrior holds; 21553 itself is tried as well. Slam 1240193 is the first rank already (1464 follows it).
    namespace Arms
    {
        constexpr uint32 Rend             = 772;
        constexpr uint32 ThunderClap      = 6343;
        constexpr uint32 Overpower        = 7384;
		constexpr uint32 SunderArmor      = 7386;
        constexpr uint32 MortalStrike     = 12294;
        constexpr uint32 MortalStrikeLast = 21553;
        constexpr uint32 SpearingStrike   = 1310222;
        constexpr uint32 Slam             = 1240193;
        constexpr uint32 HeroicStrike     = 78;
        constexpr int32 HeroicStrikeRage  = 500;
    }

    inline uint32 PickArmsWarrior(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        // Battle Shout: when the caster does not carry it
        if (uint32 const spellId = PickBattleShout(caster))
            return spellId;

        // Sunder Armor: a single stack now (300% effect), so cast it when the target does not carry it from anyone. No rage gate, it costs 15.
        if (uint32 const spellId = pick(Arms::SunderArmor))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;

        // Rend: when the target does not carry the caster's own
        if (uint32 const spellId = pick(Arms::Rend))
            if (NeedsAura(caster, target, spellId))
                return spellId;

        // Thunder Clap: it bursts around the caster, so only with the target in melee range
        if (caster->IsWithinMeleeRange(target))
            if (uint32 const spellId = pick(Arms::ThunderClap))
                return spellId;

        // Overpower, Mortal Strike, Spearing Strike, Slam
        for (uint32 firstRank : { Arms::Overpower, Arms::MortalStrike, Arms::MortalStrikeLast, Arms::SpearingStrike, Arms::Slam })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        // Heroic Strike: above 50 rage, and none queued for the next swing already
        if (caster->GetPower(POWER_RAGE) > Arms::HeroicStrikeRage && !caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(Arms::HeroicStrike))
                return spellId;

        return 0;
    }

    // Hunter. First ranks (given by Teddy from Forever).
    // Marksmanship = "Elemental Sniper" (Teddy, 2026-11-21), replaces the old Marksmanship order:
    // Aspect of the Hawk (caster lacks it), Exhileration (below 25% health), Hunter's Mark (target carries none), Volley (3 or more
    // enemies around the target), Frost Sting, Immolation Sting, Serpent Sting (each when the target lacks the caster's own),
    // Sniper Shot, Aimed Shot, Arcane Sting (filler).
    // ArcaneShot and MultiShot stay here because the Beast Mastery list still uses ArcaneShot.
    namespace Hunter
    {
        constexpr uint32 HuntersMark  = 1130;
        constexpr uint32 SerpentSting = 1978;
        constexpr uint32 ArcaneShot   = 3044;
        constexpr uint32 AimedShot    = 19434;
        constexpr uint32 SniperShot   = 1310687;
        constexpr uint32 MultiShot    = 2643;
        constexpr uint32 Volley       = 1510;
        constexpr uint32 AutoShot     = 75;
        constexpr uint32 AspectOfTheHawk = 13165;
        constexpr uint32 FrostSting      = 1500033;  // custom
        constexpr uint32 ImmolationSting = 1500028;  // custom, ranks 1500028-1500032
        constexpr uint32 ArcaneSting     = 1500040;  // custom; must be the RANK 1 id (the chain is walked up from it)
        constexpr uint32 Exhileration    = 1500021;  // same as HunterSpec::Exhileration (that namespace comes later in the file)
        constexpr float ExhilerationHealthPct = 25.0f;
        constexpr float AreaRadius    = 8.0f;
        constexpr uint32 VolleyTargets = 3;   // 3 or more enemies around the target: Volley at the target's spot
    }

    inline uint32 PickHunter(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            if (!firstRank)
                return 0;
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        // Aspect of the Hawk: when the hunter does not have it on
        if (uint32 const spellId = pick(Hunter::AspectOfTheHawk))
            if (!caster->HasAura(spellId))
                return spellId;

        // Exhileration: the hunter's own health below 25% of max (self heal; on cooldown the list just runs on)
        if (caster->GetHealthPct() < Hunter::ExhilerationHealthPct)
            if (uint32 const spellId = pick(Hunter::Exhileration))
                return spellId;

        // Hunter's Mark: when the target carries none (anyone's, a target holds one mark)
        if (uint32 const spellId = pick(Hunter::HuntersMark))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;

        // 3 or more enemies around the target: Volley, cast at the target's spot
        if (CountEnemies(caster, target, Hunter::AreaRadius) >= Hunter::VolleyTargets)
            if (uint32 const spellId = pick(Hunter::Volley))
                return spellId;

        // Stings: each when the target does not carry the caster's own
        for (uint32 firstRank : { Hunter::FrostSting, Hunter::ImmolationSting, Hunter::SerpentSting })
            if (uint32 const spellId = pick(firstRank))
                if (NeedsAura(caster, target, spellId))
                    return spellId;

        // Shots, then Arcane Sting as the filler
        for (uint32 firstRank : { Hunter::SniperShot, Hunter::AimedShot, Hunter::ArcaneSting })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
    }

    // Hunter, Beast Mastery and Survival lists on the universal button (2026-11-16, Teddy's lists). Spell ids as given by Teddy from
    // Forever, all checked against Forever's SpellName / SpellEffect data.
    //
    // Beast Mastery: Hunter's Mark (target carries none, anyone's counts: one mark per target); Auto Shot when it is not running;
    // Serpent Sting (the caster's own missing, or 2 seconds or less left); Summon Hawk until 2 hawks are out; Arcane Shot; Aimed Shot.
    // Survival (melee): Hunter's Mark; Summon Hawk until 2 hawks are out; Explosive Trap with 3 or more enemies around the target,
    // else Immolation Trap (traps drop at the caster's feet, so only with the target within 10 yards); Volley at the target's spot
    // with 3 or more enemies around it; Strider Kick; Raptor Strike
    // (none queued for the next swing already); Mongoose Bite. The melee spells wait for the target in melee reach.
    //
    // Hawks give no buff. Summon Hawk (any rank) shoots a missile, and the summon behind it (1312637 / 1293248, effect SUMMON) makes
    // creature 264850. The hawks out = the live creatures of that entry near the hunter that name the hunter as owner, creator or
    // summoner. Should that count ever read 0 with hawks out, the list only casts Summon Hawk whenever it is off cooldown.
    namespace HunterSpec
    {
        constexpr uint32 SummonHawk     = 1293527;
        constexpr uint32 HawkCreature   = 264850;
        constexpr uint32 HawksWanted    = 2;
        constexpr float HawkSearchRange = 100.0f;
        constexpr uint32 ExplosiveTrap  = 13813;
        constexpr uint32 ImmolationTrap = 13795;
        constexpr uint32 StriderKick    = 1317257;
        constexpr uint32 SerpentSlash   = 1500020;
		constexpr uint32 Exhileration       = 1500021;  // custom heal (clone of 331), self only
        constexpr float ExhilerationHealthPct = 25.0f;  // used when the hunter is below this % of max health
        constexpr uint32 RapidFire      = 3045;
        constexpr uint32 BestialWrath   = 19574;
        constexpr uint32 RaptorStrike   = 2973;
        constexpr uint32 MongooseBite   = 1495;
        constexpr uint32 TrapTargets    = 3;
        constexpr float TrapReach       = 10.0f;
        constexpr int32 StingRefreshMs  = 2000;
    }

    // The hunter's own hawks that are out now.
    inline uint32 CountHawks(Player* caster)
    {
        std::vector<Creature*> hawks;
        caster->GetCreatureListWithEntryInGrid(hawks, HunterSpec::HawkCreature, HunterSpec::HawkSearchRange);

        ObjectGuid const guid = caster->GetGUID();
        uint32 count = 0;
        for (Creature* hawk : hawks)
        {
            if (!hawk->IsAlive())
                continue;
            TempSummon const* summon = hawk->ToTempSummon();
            if (hawk->GetOwnerGUID() == guid || hawk->GetCreatorGUID() == guid || (summon && summon->GetSummonerGUID() == guid))
                ++count;
        }
        return count;
    }

    // Summon Hawk: until 2 hawks are out
    inline uint32 HunterSummonHawk(Player* caster)
    {
        uint32 const spellId = caster->ResolveSupersededRank(HunterSpec::SummonHawk);
        if (!caster->HasActiveSpell(spellId) || !Usable(caster, spellId))
            return 0;
        return CountHawks(caster) < HunterSpec::HawksWanted ? spellId : 0;
    }

    inline uint32 PickBeastMasteryHunter(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        // Hunter's Mark: when the target carries none (anyone's, a target holds one mark)
        if (uint32 const spellId = pick(Hunter::HuntersMark))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;

        // 3 or more enemies around the target: Volley, cast at the target's spot
        if (CountEnemies(caster, target, Hunter::AreaRadius) >= Hunter::VolleyTargets)
            if (uint32 const spellId = pick(Hunter::Volley))
                return spellId;


        // Exhileration: the hunter's own health below 25% of max -> heal first (self cast, ignores the enemy target).
        // pick() already checks known + cooldown + mana, so on cooldown the list just runs on.
        if (caster->GetHealthPct() < HunterSpec::ExhilerationHealthPct)
            if (uint32 const spellId = pick(HunterSpec::Exhileration))
                return spellId;

        // Cooldowns: Rapid Fire and Bestial Wrath whenever ready (pick() checks known + cooldown + mana)
        if (uint32 const spellId = pick(HunterSpec::RapidFire))
            return spellId;
        if (uint32 const spellId = pick(HunterSpec::BestialWrath))
            return spellId;

        // Serpent Sting: only out of melee reach (in melee, Serpent Slash keeps it up)
        if (!caster->IsWithinMeleeRange(target))
            if (uint32 const spellId = pick(Hunter::SerpentSting))
                if (NeedsAura(caster, target, spellId))
            return spellId;
		
		// Summon Hawk
        if (uint32 const spellId = HunterSummonHawk(caster))
            return spellId;

        // Out of melee reach: ranged shots instead of nothing
        if (!caster->IsWithinMeleeRange(target))
        {	
            for (uint32 firstRank : { Hunter::ArcaneShot, Hunter::AimedShot, Hunter::SniperShot })
                if (uint32 const spellId = pick(firstRank))
                    return spellId;

            return 0;
        }

        // Serpent Slash (1500020): hits around the hunter, so only in melee reach
        if (uint32 const spellId = pick(HunterSpec::SerpentSlash))
            return spellId;

        // Raptor Strike: it rides the next swing, so only when none is queued already
        if (!caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(HunterSpec::RaptorStrike))
                return spellId;

        // Mongoose Bite
        return pick(HunterSpec::MongooseBite);
    }

    inline uint32 PickSurvivalHunter(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };
        
        // Exhileration: the hunter's own health below 25% of max -> heal first (self cast, ignores the enemy target).
        // pick() already checks known + cooldown + mana, so on cooldown the list just runs on.
        if (caster->GetHealthPct() < HunterSpec::ExhilerationHealthPct)
            
        if (uint32 const spellId = pick(HunterSpec::Exhileration))
                
        return spellId;
		
        // Hunter's Mark: when the target carries none (anyone's, a target holds one mark)
        if (uint32 const spellId = pick(Hunter::HuntersMark))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;
			
        // Explosive Trap with 3 or more enemies around the target, else Immolation Trap. Not both: when the one that fits cannot be
        // cast (the traps share their cooldown) the list runs on.
        if (caster->GetDistance(target) <= HunterSpec::TrapReach)
        {
            bool const area = Enemies(caster, target, Hunter::AreaRadius, true).size() >= HunterSpec::TrapTargets;
            if (uint32 const spellId = pick(area ? HunterSpec::ExplosiveTrap : HunterSpec::ImmolationTrap))
                return spellId;
        }

        // 3 or more enemies around the target: Volley (1.5 s cast, 6 s cooldown since 2026-11-17), cast at the target's spot. Same
        // rule as the Marksmanship and Beast Mastery lists. Not bound to melee or trap reach.
        if (CountEnemies(caster, target, Hunter::AreaRadius) >= Hunter::VolleyTargets)
            if (uint32 const spellId = pick(Hunter::Volley))
                return spellId;

        if (!caster->IsWithinMeleeRange(target))
            return 0;
		
        // Serpent Slash (1500020): hits around the hunter, so only in melee reach
        if (uint32 const spellId = pick(HunterSpec::SerpentSlash))
            return spellId;

        // Strider Kick
        if (uint32 const spellId = pick(HunterSpec::StriderKick))
            return spellId;

        // Raptor Strike: it rides the next swing, so only when none is queued already
        if (!caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(HunterSpec::RaptorStrike))
                return spellId;

        // Mongoose Bite
        return pick(HunterSpec::MongooseBite);
    }

    // Arcane Fire mage. First ranks (given by Teddy from Forever; Missile Barrage's proc aura is the Season of Discovery id, assumed).
    // 2 or more enemies around the target: Flamestrike at the target when the caster's own is not burning there, then Arcane Explosion
    // when an enemy stands close enough to the caster. Otherwise: Pyroblast as the opener (caster not fighting yet) and at 3 stacks of
    // Heating Up, Fire Blast, Arcane Wrath, Arcane Missiles with Missile Barrage, Arcane Blast.
    namespace Mage
    {
        constexpr uint32 Pyroblast          = 11366;
        constexpr uint32 ArcaneBlast        = 400574;
        constexpr uint32 HeatingUp          = 400624;
        constexpr uint32 FireBlast          = 2136;
        constexpr uint32 ArcaneWrath        = 1326079;
        constexpr uint32 ArcaneMissiles     = 5143;
        constexpr uint32 MissileBarrageProc = 400589;
        constexpr uint32 Flamestrike        = 2120;
        constexpr uint32 ArcaneExplosion    = 1449;
        constexpr float AreaRadius          = 8.0f;
        constexpr float ExplosionRadius     = 10.0f;
    }

    inline uint32 PickMage(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        if (Enemies(caster, target, Mage::AreaRadius, true).size() >= 2)
        {
            // Flamestrike: when the caster's own fire is not on the ground (or on the target) already
            if (uint32 const spellId = pick(Mage::Flamestrike))
                if (!caster->GetDynObject(spellId) && !caster->GetAreaTrigger(spellId) && !target->HasAura(spellId, caster->GetGUID()))
                    return spellId;

            // Arcane Explosion: it bursts around the caster, so only with an enemy in its reach
            if (uint32 const spellId = pick(Mage::ArcaneExplosion))
                if (!Enemies(caster, caster, Mage::ExplosionRadius).empty())
                    return spellId;
        }

        // Pyroblast: the opener, and at 3 stacks of Heating Up
        if (!caster->IsInCombat() || caster->GetAuraCount(Mage::HeatingUp) >= 3)
            if (uint32 const spellId = pick(Mage::Pyroblast))
                return spellId;

        for (uint32 firstRank : { Mage::FireBlast, Mage::ArcaneWrath })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        // Arcane Missiles: with Missile Barrage
        if (caster->HasAura(Mage::MissileBarrageProc))
            if (uint32 const spellId = pick(Mage::ArcaneMissiles))
                return spellId;

        return pick(Mage::ArcaneBlast);
    }

    // Mage on the universal button (2026-11-16, Teddy's lists): one list per talent tab, Fire with no points spent. Spell ids as
    // given by Teddy from Forever, all checked against Forever's SpellName / SpellEffect / SpellAuraOptions data. Four of the given
    // buff ids are the always-on passive (talent or rune) and not the buff it gives, as with the druid's Eclipse; the list looks at
    // the real buff (the given id still counts if it ever sits on the unit as a real, not passive, aura):
    //   Missile Barrage 400588 is the passive, its proc buff is 400589 (variants 1326083, 467409).
    //   Winter's Chill 11180 is the talent, the stacking debuff on the target is 12579 (to 5 stacks).
    //   Fingers of Frost 400647 is the passive, the buff is 400670 (2 stacks, shown) with 400669 (hidden) beside it.
    //   Heating Up 400624 is the passive, the stacking buff is 400625 (to 3 stacks).
    // Arcane Blast 400586 (to 4 stacks, on the caster) and Fire Vulnerability 22959 (to 5 stacks, on the target) are the real ones.
    //
    // "3 or more targets" = 3 or more enemies within 8 yards of the target that fight the caster (before the fight starts, hostile
    // ones standing there count, so a pull can open with the area spell). As on the Arcane Fire button: Flamestrike is cast again
    // only when the caster's own is not burning, and the spells that burst around the caster (Arcane Explosion, Blast Wave) and
    // Cone of Cold wait for an enemy in their reach; otherwise the list runs on.
    //
    // Arcane: Flamestrike, Arcane Explosion (3 or more targets); Arcane Missiles with Missile Barrage; Arcane Wrath; Arcane Blast
    // until 4 stacks of Arcane Blast; Arcane Missiles.
    // Frost: Ice Barrier when not on the caster; Cone of Cold at 5 stacks of Winter's Chill on the target; with Fingers of Frost:
    // Frostbolt on the first charge, Ice Lance on the last (Frostbolt when Ice Lance is on cooldown); Blizzard (3 or more targets);
    // Frostbolt.
    // Fire: Flamestrike, Blast Wave, Arcane Explosion (3 or more targets); Pyroblast on a target at full health; Scorch until the
    // target has 5 stacks of Fire Vulnerability, and again with 3 seconds or less of it left; Pyroblast at 3 stacks of Heating Up;
    // Fire Blast; Arcane Missiles with Missile Barrage; Fireball.
    namespace MageSpec
    {
        constexpr uint32 Flamestrike         = 2120;
        constexpr uint32 BlastWave           = 13021;
        constexpr uint32 ArcaneExplosion     = 1449;
        constexpr uint32 ArcaneMissiles      = 5143;
        constexpr uint32 ArcaneWrath         = 1326079;
        constexpr uint32 ArcaneBlast         = 1239700;  // as given by Teddy; 400574 (the Arcane Fire button's) is tried as well
        constexpr uint32 ArcaneBlastOther    = 400574;
        constexpr uint32 ArcaneBlastBuff     = 400586;
        // Arcane rework 2026-12-02 (IDs checked in the server DB2 extract): all ranks, highest first
        constexpr std::array<uint32, 4> ArcaneWrathRanks = { 1326082, 1326081, 1326080, 1326079 };            // 6 s cooldown
        constexpr std::array<uint32, 5> ArcaneBlastRanks = { 1239700, 1239699, 1239697, 1239696, 400574 };
        // Arcane Blast stack buff on the caster: 400573, applied by the core script classic_spell_mage_arcane_blast (4 stacks, 18 s).
        // 400586 / 1300176 / 1300177 are kept in case another source gives them; 401729 is the rune passive, not a stack
        constexpr std::array<uint32, 4> ArcaneBlastStackBuffs = { 400573, 400586, 1300176, 1300177 };
        constexpr uint32 SpellfrostBolt      = 412532;   // the rune spell; 415734 is the rune passive
        constexpr uint32 WaistRuneAbility    = 415449;   // "Waist Rune Ability": the known spell the engraved belt rune turns into 412532
        constexpr uint32 ArcaneBlastStacksArcane = 2;    // Arcane list: Arcane Blast until 2 stacks
        constexpr uint32 IceBarrier          = 11426;
        constexpr uint32 ConeOfCold          = 120;
        constexpr uint32 Frostbolt           = 116;
        constexpr uint32 IceLance            = 1312002;
        constexpr uint32 Blizzard            = 10;
        constexpr uint32 Pyroblast           = 18809;    // as given by Teddy; 11366 (the first rank) is tried as well
        constexpr uint32 PyroblastOther      = 11366;
        constexpr uint32 Scorch              = 2948;
        constexpr uint32 FireVulnerability   = 22959;
        constexpr uint32 FireBlast           = 2136;
        constexpr uint32 Fireball            = 133;
        constexpr std::array<uint32, 4> MissileBarrage = { 400589, 1326083, 467409, 400588 };
        constexpr std::array<uint32, 2> WintersChill   = { 12579, 11180 };
        constexpr std::array<uint32, 3> FingersOfFrost = { 400670, 400669, 400647 };
        constexpr std::array<uint32, 2> HeatingUp      = { 400625, 400624 };
        constexpr uint32 AreaTargets         = 3;
        constexpr uint32 ArcaneBlastStacks   = 4;
        constexpr uint32 WintersChillStacks  = 5;
        constexpr uint32 FireVulnStacks      = 5;
        constexpr int32 FireVulnRefreshMs    = 3000;
        constexpr uint32 HeatingUpStacks     = 3;
        constexpr float AreaRadius           = 8.0f;
        constexpr float BurstRadius          = 10.0f;    // Arcane Explosion, Blast Wave: around the caster
        constexpr float ConeReach            = 8.0f;     // Cone of Cold: in front of the caster
    }

    // The highest stack (or charge) count among the listed auras on the unit, from any caster. Passive auras do not count: a talent
    // or rune passive that shares its name with the buff it gives is always on, the buff is not. 0 when none is there.
    template <size_t N>
    inline uint32 RealAuraStacks(Unit const* unit, std::array<uint32, N> const& spellIds)
    {
        uint32 stacks = 0;
        for (uint32 spellId : spellIds)
            if (Aura const* aura = unit->GetAura(spellId))
                if (!aura->IsPassive())
                    stacks = std::max({ stacks, uint32(aura->GetStackAmount()), uint32(aura->GetCharges()), 1u });
        return stacks;
    }

    // The spell of a mage list to cast when it is known and usable now. Two ids = two spells of the same name, the first known one counts.
    inline uint32 MagePick(Player* caster, uint32 firstRank, uint32 other = 0)
    {
        for (uint32 id : { firstRank, other })
        {
            if (!id)
                continue;
            uint32 const spellId = caster->ResolveSupersededRank(id);
            if (caster->HasActiveSpell(spellId))
                return Usable(caster, spellId) ? spellId : 0;
        }
        return 0;
    }

    // The highest known rank of a mage spell from a highest-first list, when usable now (0 when the highest known rank is not)
    template <size_t N>
    inline uint32 MagePickRank(Player* caster, std::array<uint32, N> const& ranks)
    {
        for (uint32 id : ranks)
            if (caster->HasActiveSpell(id))
                return Usable(caster, id) ? id : 0;
        return 0;
    }

    // A rune spell (Season of Discovery engraving): the player does not know the rune spell itself, only the slot's placeholder spell
    // ("Waist Rune Ability" etc.), which the rune passive's override aura turns into the rune spell. The cast request checks the
    // known spell BEFORE it applies the override, so the placeholder is what must be cast. Returns the rune spell when known
    // outright, else the placeholder when it is known and currently overridden into the rune spell; 0 when not usable now.
    inline uint32 MageRuneSpell(Player* caster, uint32 placeholder, uint32 runeSpell)
    {
        if (caster->HasActiveSpell(runeSpell))
            return Usable(caster, runeSpell) ? runeSpell : 0;
        if (!caster->HasActiveSpell(placeholder))
            return 0;
        for (AuraEffect const* effect : caster->GetAuraEffectsByType(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS))
            if (uint32(effect->GetMiscValue()) == placeholder && uint32(effect->GetAmountAsInt()) == runeSpell)
                return Usable(caster, runeSpell) ? placeholder : 0;
        return 0;
    }

    // Flamestrike for 3 or more targets: when the caster's own fire is not on the ground (or on the target) already
    inline uint32 MageFlamestrike(Player* caster, Unit const* target)
    {
        if (uint32 const spellId = MagePick(caster, MageSpec::Flamestrike))
            if (!caster->GetDynObject(spellId) && !caster->GetAreaTrigger(spellId) && !target->HasAura(spellId, caster->GetGUID()))
                return spellId;
        return 0;
    }

    // Arcane Explosion, Blast Wave: they burst around the caster, so only with an enemy in their reach
    inline uint32 MageBurst(Player* caster, uint32 firstRank)
    {
        if (uint32 const spellId = MagePick(caster, firstRank))
            if (!Enemies(caster, caster, MageSpec::BurstRadius).empty())
                return spellId;
        return 0;
    }

    inline bool MageAreaFight(Player* caster, Unit const* target)
    {
        return Enemies(caster, target, MageSpec::AreaRadius, true).size() >= MageSpec::AreaTargets;
    }

    inline uint32 PickArcaneMage(Player* caster, Unit const* target)
    {
        if (MageAreaFight(caster, target))
        {
            if (uint32 const spellId = MageFlamestrike(caster, target))
                return spellId;
            if (uint32 const spellId = MageBurst(caster, MageSpec::ArcaneExplosion))
                return spellId;
        }

        // Arcane Missiles: with Missile Barrage
        if (RealAuraStacks(caster, MageSpec::MissileBarrage))
            if (uint32 const spellId = MagePick(caster, MageSpec::ArcaneMissiles))
                return spellId;

        // Arcane Wrath: whenever it is off cooldown
        if (uint32 const spellId = MagePickRank(caster, MageSpec::ArcaneWrathRanks))
            return spellId;

        // Arcane Blast: until the caster holds 2 stacks of the Arcane Blast buff
        if (RealAuraStacks(caster, MageSpec::ArcaneBlastStackBuffs) < MageSpec::ArcaneBlastStacksArcane)
            if (uint32 const spellId = MagePickRank(caster, MageSpec::ArcaneBlastRanks))
                return spellId;

        // Spellfrost Bolt otherwise (Arcane Blast when the Spellfrost Bolt rune is not engraved)
        if (uint32 const spellId = MageRuneSpell(caster, MageSpec::WaistRuneAbility, MageSpec::SpellfrostBolt))
            return spellId;
        if (!caster->HasActiveSpell(MageSpec::SpellfrostBolt) && !caster->HasAura(415734u))
            return MagePickRank(caster, MageSpec::ArcaneBlastRanks);
        return 0;
    }

    inline uint32 PickFrostMage(Player* caster, Unit const* target)
    {
        // Ice Barrier: when not on the caster
        if (uint32 const spellId = MagePick(caster, MageSpec::IceBarrier))
            if (!caster->HasAura(spellId))
                return spellId;

        // Cone of Cold: at 5 stacks of Winter's Chill on the target, with the target inside the cone
        if (RealAuraStacks(target, MageSpec::WintersChill) >= MageSpec::WintersChillStacks
            && caster->GetDistance(target) <= MageSpec::ConeReach && caster->HasInArc(float(M_PI) / 2.0f, target))
            if (uint32 const spellId = MagePick(caster, MageSpec::ConeOfCold))
                return spellId;

        // Fingers of Frost: Spellfrost Bolt first, then Ice Lance on the last charge (Spellfrost Bolt again while Ice Lance is on cooldown)
        if (uint32 const charges = RealAuraStacks(caster, MageSpec::FingersOfFrost))
        {
            if (charges == 1)
                if (uint32 const spellId = MagePick(caster, MageSpec::IceLance))
                    return spellId;
            if (uint32 const spellId = MagePick(caster, MageSpec::SpellfrostBolt, MageSpec::Frostbolt))
                return spellId;
        }

        // Blizzard: 3 or more targets (a press during the channel does nothing)
        if (MageAreaFight(caster, target))
            if (uint32 const spellId = MagePick(caster, MageSpec::Blizzard))
                return spellId;

        // Spellfrost Bolt (2026-12-03, Teddy: learned at level 1; Frostbolt only if Spellfrost Bolt is not known)
        return MagePick(caster, MageSpec::SpellfrostBolt, MageSpec::Frostbolt);
    }

    inline uint32 PickFireMage(Player* caster, Unit const* target)
    {
        if (MageAreaFight(caster, target))
        {
            if (uint32 const spellId = MageFlamestrike(caster, target))
                return spellId;
            for (uint32 firstRank : { MageSpec::BlastWave, MageSpec::ArcaneExplosion })
                if (uint32 const spellId = MageBurst(caster, firstRank))
                    return spellId;
        }

        // Pyroblast: on a target at full health
        if (target->IsFullHealth())
            if (uint32 const spellId = MagePick(caster, MageSpec::Pyroblast, MageSpec::PyroblastOther))
                return spellId;

        // Scorch: until the target has 5 stacks of Fire Vulnerability (anyone's), and again when 3 seconds or less of it are left
        if (uint32 const spellId = MagePick(caster, MageSpec::Scorch))
        {
            Aura const* vulnerability = target->GetAura(MageSpec::FireVulnerability);
            if (!vulnerability || vulnerability->GetStackAmount() < MageSpec::FireVulnStacks
                || (!vulnerability->IsPermanent() && vulnerability->GetDuration() <= MageSpec::FireVulnRefreshMs))
                return spellId;
        }

        // Pyroblast: at 3 stacks of Heating Up
        if (RealAuraStacks(caster, MageSpec::HeatingUp) >= MageSpec::HeatingUpStacks)
            if (uint32 const spellId = MagePick(caster, MageSpec::Pyroblast, MageSpec::PyroblastOther))
                return spellId;

        // Fire Blast
        if (uint32 const spellId = MagePick(caster, MageSpec::FireBlast))
            return spellId;

        // Arcane Missiles: with Missile Barrage
        if (RealAuraStacks(caster, MageSpec::MissileBarrage))
            if (uint32 const spellId = MagePick(caster, MageSpec::ArcaneMissiles))
                return spellId;

        return MagePick(caster, MageSpec::Fireball);
    }

    // Rogue. First ranks (given by Teddy from Forever, all five present in Forever's SpellCooldowns export).
    // Order: Blade Flurry (when its buff is not up), Slice and Dice (2 or more combo points and its buff not up), Riposte (after a parry,
    // its caster aura state, checked by Usable), Eviscerate (5 combo
    // points, or any points with the target at 30% health or lower), Shank (energy below 60), then Backstab from behind the target and
    // Sinister Strike from any other side (0.1.37: Backstab can only be cast from behind).
    // Combo points are the caster's POWER_COMBO_POINTS, and they belong to one enemy: UnitData ClassicComboTarget
    // (Spell::EffectEnergize sets it, Player::Update clears it). Points held on another enemy count as none for this target.
    namespace Rogue
    {
        constexpr uint32 BladeFlurry    = 13877;
        constexpr uint32 SliceAndDice   = 5171;
        constexpr uint32 Riposte        = 14251;
        constexpr uint32 Eviscerate     = 2098;
        constexpr uint32 Shank          = 1329549;
        constexpr uint32 Backstab       = 53;
        constexpr uint32 SinisterStrike = 1752;
    }

    inline uint32 PickRogue(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };
        // Forever: player-wide combo points (points count on any target; off = points of this target only)
        int32 const comboPoints = (FOREVER_PLAYER_WIDE_COMBO_POINTS || caster->GetClassicComboTarget() == target->GetGUID()) ? caster->GetPower(POWER_COMBO_POINTS) : 0;

        // Blade Flurry: when the caster does not have it
        if (uint32 const spellId = pick(Rogue::BladeFlurry))
            if (!caster->HasAura(spellId))
                return spellId;

        // Slice and Dice: from 2 combo points, when the caster does not have it
        if (comboPoints >= 2)
            if (uint32 const spellId = pick(Rogue::SliceAndDice))
                if (!caster->HasAura(spellId))
                    return spellId;

        // Riposte: only usable for a few seconds after a parry (Usable checks the aura state)
        if (uint32 const spellId = pick(Rogue::Riposte))
            return spellId;

        // Eviscerate: at 5 combo points, or with any points once the target is at 30% health or lower
        if (comboPoints >= 5 || (comboPoints >= 1 && target->GetHealthPct() <= 30.0f))
            if (uint32 const spellId = pick(Rogue::Eviscerate))
                return spellId;

        // Shank: below 60 energy
        if (caster->GetPower(POWER_ENERGY) < 60)
            if (uint32 const spellId = pick(Rogue::Shank))
                return spellId;

        // Backstab only from behind the target (the same test as the cast check: the target does not have the caster in its front half)
        if (!target->HasInArc(float(M_PI), caster))
            if (uint32 const spellId = pick(Rogue::Backstab))
                return spellId;

        return pick(Rogue::SinisterStrike);
    }

    // Druid, three buttons. First ranks (given by Teddy from Forever, all checked against Forever's SpellName / SpellEffect data).
    // Each button first puts the druid in its form (2026-11-15, Teddy): the cat button casts Cat Form, the bear button Dire Bear Form
    // when known, else Bear Form (two separate spells, not ranks), the Balance button Moonkin Form when known, else it leaves any
    // other form (BeforeCast drops it) so the spells can be cast. "Refresh" = the caster's own aura is missing or has 2 seconds or less left.
    //
    // Balance: Starfire while the Eclipse buff is up; Insect Swarm, then Moonfire on the target (refresh); the same two on the other
    // enemies near the target; Wrath. Eclipse 408248 is the passive that is always on the druid, the buff Wrath builds is 408255
    // ("Eclipse", stacks to 4, shortens Starfire). Either one counts when it sits on the caster as a real (not passive) buff.
    namespace Balance
    {
        constexpr uint32 EclipseBuff    = 408255;
        constexpr uint32 EclipsePassive = 408248;
        constexpr uint32 Starfire       = 2912;
        constexpr uint32 InsectSwarm    = 5570;
        constexpr uint32 Moonfire       = 8921;
        constexpr uint32 Wrath          = 5176;
        constexpr uint32 MoonkinForm    = 24858;
        constexpr uint32 Hurricane      = 16914;
        constexpr uint32 HurricaneTargets = 3;   // 3 or more enemies around the target: Hurricane at the target's spot
        constexpr float HurricaneRadius = 8.0f;
        constexpr float SpreadRadius    = 30.0f;

        // Player buffs, put on the druid first whenever missing. All ranks of each family (the aura id is the rank's own spell id;
        // Gift of the Wild applies the Mark of the Wild rank, its own ids are listed too). Any caster's buff counts as present.
        constexpr uint32 MarkOfTheWild  = 1126;
        constexpr uint32 Thorns         = 467;
        constexpr std::array<uint32, 13> MarkOfTheWildAuras =
            { 1126, 5232, 6756, 5234, 8907, 9884, 9885, 26990, 48469, 21849, 21850, 26991, 48470 };
        constexpr std::array<uint32, 8> ThornsAuras = { 467, 782, 1075, 8914, 9756, 9910, 26992, 53307 };
    }

    // Feral cat: Shifting Power (energy below 50); Rake on the target (refresh), then on the other enemies in melee reach, but only
    // while no combo points are held (points belong to one enemy, a Rake on another one would throw them away); Rip from 2 combo
    // points while the target is above 80% health and does not carry the caster's own; Ferocious Bite at 5 combo points, or with any
    // points once the target is below 30% health; above 80 energy, Shred from behind the target and Claw from any other side
    // (0.1.37: Shred can only be cast from behind).
    namespace Cat
    {
        constexpr uint32 ShiftingPower = 1322605;
        constexpr uint32 Rake          = 1822;
        constexpr uint32 Rip           = 1079;
        constexpr uint32 FerociousBite = 1328618;
        constexpr uint32 Shred         = 5221;
        constexpr uint32 Claw          = 1082;
        constexpr uint32 CatForm       = 768;
        constexpr float SpreadRadius   = 10.0f;
        // 2026-12-15 (Teddy): AoE bleeds at 3+ enemies around the caster. Brutal Slash = Rake on all it hits,
        // Shadow Slash = Rip on all it hits (finisher), both via lua_scripts BrutalSlashRake.lua / ShadowSlashRip.lua.
        constexpr uint32 BrutalSlash    = 1500066;   // 8 yd around the caster
        constexpr uint32 ShadowSlash    = 1500065;   // 10 yd around the caster
        constexpr uint32 AoeTargets     = 3;
        constexpr float BrutalSlashRadius = 8.0f;
        constexpr float ShadowSlashRadius = 10.0f;
    }

    // Feral bear. Rage is held x10 (Maul above 350 = 35 rage). Frenzied Regeneration (caster below 30% health); Barkskin (caster below
    // 60% health); Enrage; Primal Bite; Faerie Fire on the target, then on the other enemies near it (refresh, anyone's Faerie Fire
    // counts); Lacerate on the target, then on the other enemies in melee reach, until each carries 5 stacks (and refresh); Maul
    // (rage above 35, none queued for the next swing already).
    namespace Bear
    {
        constexpr uint32 FrenziedRegeneration = 22842;
        constexpr uint32 Barkskin             = 22812;
        constexpr uint32 Enrage               = 5229;
        constexpr uint32 PrimalBite           = 1238073;
        constexpr uint32 FaerieFire           = 770;
        constexpr uint32 Lacerate             = 1328617;
        constexpr uint32 Maul                 = 6807;
        constexpr uint32 DireBearForm         = 9634;
        constexpr uint32 BearForm             = 5487;
        constexpr uint32 LacerateStacks       = 5;
        constexpr float SpreadRadius          = 10.0f;
    }

    constexpr int32 DruidRefreshMs = 2000;

    // Shapeshift form numbers (the MiscValue of the form spells' shapeshift aura in Forever's SpellEffect data)
    constexpr uint32 DruidFormCat      = 1;
    constexpr uint32 DruidFormBear     = 5;
    constexpr uint32 DruidFormDireBear = 8;
    constexpr uint32 DruidFormMoonkin  = 31;

    // The form spell when the druid knows it and could cast it from caster form (BeforeCast drops a form that refuses it), else 0.
    // The exact spell is checked, no rank is resolved: Dire Bear Form and Bear Form are two spells.
    inline uint32 DruidFormSpell(Player* caster, uint32 spellId)
    {
        return caster->HasActiveSpell(spellId) && Usable(caster, spellId, true) ? spellId : 0;
    }

    // Whether the unit carries a real (not passive) aura with any of the ids.
    template <size_t N>
    inline bool HasAnyAura(Unit const* unit, std::array<uint32, N> const& ids)
    {
        for (uint32 const id : ids)
            if (Aura const* aura = unit->GetAura(id))
                if (!aura->IsPassive())
                    return true;
        return false;
    }

    inline uint32 PickBalanceDruid(Player* caster, Unit*& target)
    {
        // Player buffs first, whenever missing: Mark of the Wild, then Thorns. The cast goes to the druid (the selection is kept by the
        // client). A form that refuses the buff is dropped in BeforeCast, the next press shifts back into Moonkin Form.
        auto missingBuff = [caster, &target](uint32 firstRank, bool present) -> uint32
        {
            if (present)
                return 0;
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            if (!caster->HasActiveSpell(spellId) || !Usable(caster, spellId, true))
                return 0;
            target = caster;
            return spellId;
        };
        if (uint32 const spellId = missingBuff(Balance::MarkOfTheWild, HasAnyAura(caster, Balance::MarkOfTheWildAuras)))
            return spellId;
        if (uint32 const spellId = missingBuff(Balance::Thorns, HasAnyAura(caster, Balance::ThornsAuras)))
            return spellId;

        // Moonkin Form: when known and not in it. Not known: the list is picked as if in caster form, the cast drops any other form.
        uint32 const form = uint32(caster->GetShapeshiftForm());
        bool const knowsMoonkin = caster->HasActiveSpell(Balance::MoonkinForm);
        if (knowsMoonkin && form != DruidFormMoonkin)
            if (uint32 const spellId = DruidFormSpell(caster, Balance::MoonkinForm))
                return spellId;
        bool const leaveForm = !knowsMoonkin && form != 0;

        auto pick = [caster, leaveForm](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId, leaveForm) ? spellId : 0;
        };
        auto buffed = [caster](uint32 spellId)
        {
            Aura const* aura = caster->GetAura(spellId);
            return aura && !aura->IsPassive();
        };

        // Insect Swarm, Moonfire: when the target does not carry the caster's own, or it is about to drop
        for (uint32 firstRank : { Balance::InsectSwarm, Balance::Moonfire })
            if (uint32 const spellId = pick(firstRank))
                if (NeedsAuraOrRefresh(caster, target, spellId, DruidRefreshMs))
                    return spellId;

        // The same two on every other enemy near the target: the cast goes to that enemy, the player's selection stays
        for (uint32 firstRank : { Balance::InsectSwarm, Balance::Moonfire })
            if (uint32 const spellId = pick(firstRank))
                if (Unit* enemy = SpreadTarget(caster, target, spellId, Balance::SpreadRadius, false,
                    [&](Unit const* unit) { return NeedsAuraOrRefresh(caster, unit, spellId, DruidRefreshMs); }))
                {
                    target = enemy;
                    return spellId;
                }

        // 3 or more enemies around the target: Hurricane, cast at the target's spot (2 s cast, 10 s cooldown)
        if (CountEnemies(caster, target, Balance::HurricaneRadius) >= Balance::HurricaneTargets)
            if (uint32 const spellId = pick(Balance::Hurricane))
                return spellId;

        // Starfire: while Eclipse is up
        if (buffed(Balance::EclipseBuff) || buffed(Balance::EclipsePassive))
            if (uint32 const spellId = pick(Balance::Starfire))
                return spellId;

        return pick(Balance::Wrath);
    }

    inline uint32 PickCatDruid(Player* caster, Unit*& target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        // Cat Form: when not in it
        if (uint32(caster->GetShapeshiftForm()) != DruidFormCat)
            return DruidFormSpell(caster, Cat::CatForm);

        int32 const energy = caster->GetPower(POWER_ENERGY);
        // Forever: player-wide combo points (points count on any target; off = points of this target only)
        int32 const comboPoints = (FOREVER_PLAYER_WIDE_COMBO_POINTS || caster->GetClassicComboTarget() == target->GetGUID()) ? caster->GetPower(POWER_COMBO_POINTS) : 0;

        // Shifting Power: below 50 energy
        if (energy < 50)
            if (uint32 const spellId = pick(Cat::ShiftingPower))
                return spellId;

        // 2026-12-15 (Teddy): 3 or more enemies around the caster -> the AoE bleeds take over from Rake/Rip.
        // Brutal Slash while any enemy in its reach lacks the caster's Rake (or it is about to drop);
        // Shadow Slash from 2 combo points while any enemy in its reach lacks the caster's Rip (or it is about to drop).
        {
            auto anyNeeds = [&](float radius, uint32 firstRank) -> bool
            {
                uint32 const auraId = caster->ResolveSupersededRank(firstRank);
                std::vector<Unit*> const units = Enemies(caster, caster, radius);
                if (units.size() < Cat::AoeTargets)
                    return false;
                for (Unit const* unit : units)
                    if (NeedsAuraOrRefresh(caster, unit, auraId, DruidRefreshMs))
                        return true;
                return false;
            };

            if (uint32 const spellId = pick(Cat::BrutalSlash))
                if (anyNeeds(Cat::BrutalSlashRadius, Cat::Rake))
                    return spellId;

            if (comboPoints >= 2)
                if (uint32 const spellId = pick(Cat::ShadowSlash))
                    if (anyNeeds(Cat::ShadowSlashRadius, Cat::Rip))
                        return spellId;
        }

        // Rake: when the target does not carry the caster's own, or it is about to drop
        if (uint32 const spellId = pick(Cat::Rake))
        {
            if (NeedsAuraOrRefresh(caster, target, spellId, DruidRefreshMs))
                return spellId;

            // then on the other enemies in melee reach, only while no combo points would be lost by it
            if (!comboPoints)
                if (Unit* enemy = SpreadTarget(caster, target, spellId, Cat::SpreadRadius, true,
                    [&](Unit const* unit) { return NeedsAuraOrRefresh(caster, unit, spellId, DruidRefreshMs); }))
                {
                    target = enemy;
                    return spellId;
                }
        }

        // Rip: from 2 combo points, while the target is above 80% health and does not carry the caster's own
        if (comboPoints >= 2 && target->GetHealthPct() > 80.0f)
            if (uint32 const spellId = pick(Cat::Rip))
                if (NeedsAuraOrRefresh(caster, target, spellId, DruidRefreshMs))
                    return spellId;

        // Ferocious Bite: at 5 combo points, or with any points once the target is below 30% health
        if (comboPoints >= 5 || (comboPoints >= 1 && target->GetHealthPct() < 30.0f))
            if (uint32 const spellId = pick(Cat::FerociousBite))
                return spellId;

        // Above 80 energy: Shred from behind the target, Claw otherwise (and when Shred is not known yet)
        if (energy > 80)
        {
            if (!target->HasInArc(float(M_PI), caster))
                if (uint32 const spellId = pick(Cat::Shred))
                    return spellId;

            if (uint32 const spellId = pick(Cat::Claw))
                return spellId;
        }

        return 0;
    }

    inline uint32 PickBearDruid(Player* caster, Unit*& target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };

        // Dire Bear Form when known, else Bear Form: when in neither
        if (uint32 const form = uint32(caster->GetShapeshiftForm()); form != DruidFormBear && form != DruidFormDireBear)
        {
            if (uint32 const spellId = DruidFormSpell(caster, Bear::DireBearForm))
                return spellId;
            return DruidFormSpell(caster, Bear::BearForm);
        }

        float const health = caster->GetHealthPct();

        // Frenzied Regeneration: caster below 30% health
        if (health < 30.0f)
            if (uint32 const spellId = pick(Bear::FrenziedRegeneration))
                if (!caster->HasAura(spellId))
                    return spellId;

        // Barkskin: caster below 60% health
        if (health < 60.0f)
            if (uint32 const spellId = pick(Bear::Barkskin))
                if (!caster->HasAura(spellId))
                    return spellId;

        // Enrage, Primal Bite: when ready
        for (uint32 firstRank : { Bear::Enrage, Bear::PrimalBite })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        // Faerie Fire: on the target, then on the other enemies near it (a unit holds one Faerie Fire, so anyone's counts)
        if (uint32 const spellId = pick(Bear::FaerieFire))
        {
            if (NeedsAuraOrRefresh(caster, target, spellId, DruidRefreshMs, true))
                return spellId;

            if (Unit* enemy = SpreadTarget(caster, target, spellId, Bear::SpreadRadius, false,
                [&](Unit const* unit) { return NeedsAuraOrRefresh(caster, unit, spellId, DruidRefreshMs, true); }))
            {
                target = enemy;
                return spellId;
            }
        }

        // Lacerate: on the target, then on the other enemies in melee reach, until each has 5 stacks of the caster's own, and again
        // when it is about to drop
        if (uint32 const spellId = pick(Bear::Lacerate))
        {
            auto needsLacerate = [&](Unit const* unit)
            {
                Aura const* aura = unit->GetAura(spellId, caster->GetGUID());
                if (aura && aura->GetStackAmount() >= Bear::LacerateStacks)
                    return NeedsAuraOrRefresh(caster, unit, spellId, DruidRefreshMs);
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
                return spellInfo && !unit->IsImmunedToSpell(spellInfo, 0xFFFFFFFFu, caster) && !unit->IsImmunedToDamage(caster, spellInfo);
            };

            if (needsLacerate(target))
                return spellId;

            if (Unit* enemy = SpreadTarget(caster, target, spellId, Bear::SpreadRadius, true, needsLacerate))
            {
                target = enemy;
                return spellId;
            }
        }

        // Maul: above 35 rage, and none queued for the next swing already
        if (caster->GetPower(POWER_RAGE) > 350 && !caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(Bear::Maul))
                return spellId;

        return 0;
    }

    // Paladin, on the universal button (2026-11-16, Teddy's lists). Spell ids as given by Teddy from Forever, all checked against
    // Forever's SpellName / SpellEffect / SpellAuraOptions data. Protection list when Protection (second tab) holds the most talent
    // points, else the Retribution list (also the default with no points spent, and for Holy).
    //
    // Retribution: Seal of the Crusader while the target lacks Judgement of the Crusader; Seal of Righteousness at 3 stacks of Echo
    // of Command; Seal of Command when not on the caster; Judgement; Hammer of Wrath (target below 20% health); Holy Strike /
    // Consecration / Divine Storm / Holy Wrath.
    // Protection: Seal of Fury when not on the caster; Holy Shield when not on the caster; Judgement; Hammer of Wrath (target below
    // 20% health); Holy Shock; Holy Strike / Consecration / Swift Judgement / Divine Storm / Holy Wrath.
    // 2026-12-01 (Teddy): Seal of the Crusader left the Protection list (it only keeps Seal of Fury up); Swift Judgement (1310994,
    // range 10 yards, Teddy changed its cooldown) joined the last row after Consecration.
    // 2026-11-30 (Teddy): Divine Storm (407778, target within 8 yards) and Holy Wrath (2812, target within 20 yards) share the last
    // row with Holy Strike and Consecration, tried in that order. Both are self-centred area spells (range Self; Divine Storm radius
    // 8, 10 s cooldown; Holy Wrath radius 20, 60 s cooldown). Holy Wrath hits every creature type on Forever (Teddy changed it from
    // Undead/Demon only), so no creature type check; rank 2 (10318) is used when known (no rank chain in data).
    //
    // A seal that was put up to be judged is kept until Judgement has used it (my addition, the list alone would swap it away again
    // on the next press): with Seal of the Crusader up and the target still without its judgement, and (Retribution) with Seal of
    // Righteousness up at 3 stacks of Echo of Command, the next seal on the list is not cast. Judgement goes first then, and while it
    // is on cooldown the rest of the list runs (Hammer of Wrath, Holy Shock, Holy Strike, Consecration).
    // Judgement of the Crusader has one spell per seal rank (the seal's third effect names it: 21082 -> 21183, 20162 -> 20188);
    // any of them on the target counts, whoever cast it. Echo of Command (1311703) is a real buff that stacks to 3 and does not run out.
    // Holy Strike is a melee strike and Consecration burns around the caster, so both wait until the target is in melee reach.
    namespace Paladin
    {
        constexpr uint32 SealOfTheCrusader    = 21082;
        constexpr uint32 SealOfRighteousness  = 20154;
        constexpr uint32 SealOfCommand        = 20375;
        constexpr uint32 SealOfFury           = 1311649;
        constexpr uint32 EchoOfCommand        = 1311703;
        constexpr uint32 Judgement            = 20271;
        constexpr uint32 HammerOfWrath        = 24275;
        constexpr uint32 HolyStrike           = 679;
        constexpr uint32 Consecration         = 26573;
        constexpr uint32 DivineStorm          = 407778;
        constexpr uint32 HammerOfTheRighteous = 407632;   // Retribution, 2+ enemies (target 6 + chain, 8 yard count)
        constexpr std::array<uint32, 2> RetConsecration = { 20116, 26573 };   // highest rank first (Teddy gave 20116)
        constexpr int32 DivineStormHolyPower  = 3;         // Retribution spends at 3 Holy Power
        constexpr float HammerOfTheRighteousRadius = 8.0f;
        constexpr uint32 HammerOfTheRighteousTargets = 2;
        constexpr uint32 SwiftJudgement       = 1310994;   // "Swift Justice" to Teddy; Protection list only
        constexpr float SwiftJudgementReach   = 10.0f;     // its range (SpellRange 7, 10 yards)
        constexpr std::array<uint32, 2> HolyWrath = { 10318, 2812 };   // highest rank first
        constexpr float DivineStormReach      = 8.0f;
        constexpr float HolyWrathReach        = 20.0f;
        constexpr uint32 HolyShield           = 20928;
        constexpr uint32 HolyShock            = 20930;
        constexpr uint32 EchoStacks           = 3;
        constexpr float HammerHealthPct       = 20.0f;
        constexpr std::array<uint32, 9> JudgementOfTheCrusader = { 21183, 20188, 20300, 20301, 20302, 20303, 25942, 25943, 456496 };
    }

    // Whether Judgement of the Crusader should be put on the target: it carries none (any rank, any caster) and is not immune to it.
    inline bool NeedsJudgementOfTheCrusader(Player* caster, Unit const* target)
    {
        for (uint32 spellId : Paladin::JudgementOfTheCrusader)
            if (target->HasAura(spellId))
                return false;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(Paladin::JudgementOfTheCrusader[0], DIFFICULTY_NONE);
        return spellInfo && !target->IsImmunedToSpell(spellInfo, 0xFFFFFFFFu, caster) && !target->IsImmunedToDamage(caster, spellInfo);
    }

    // Retribution (2026-12-09, Teddy's list, with Holy Power from hotfixes power_type 10 / chr_classes_x_power_types 267):
    //  Seals: Seal of Command is kept up while Echo of Command builds. At 3 stacks of Echo of Command, once Judgement is ready,
    //  Seal of the Crusader goes up and is judged; then Seal of Command comes back. Seal of the Crusader also goes up whenever the
    //  target lacks Judgement of the Crusader. A Crusader seal waiting for Judgement is never replaced (no flip-flop while Judgement
    //  is on cooldown).
    //  Then: Divine Storm at 3+ Holy Power (target within 8 yards) > Holy Wrath (20 yards) > Consecration (melee reach) > Judgement >
    //  Hammer of the Righteous with 2+ enemies within 8 yards of the target, else Holy Strike (melee reach).
    //  Hammer of Wrath and Seal of Righteousness are no longer in this list (Teddy's list leaves them out).
    inline uint32 PickRetPaladin(Player* caster, Unit const* target)
    {
        auto active = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) ? spellId : 0;
        };
        auto pick = [&](uint32 firstRank) -> uint32
        {
            uint32 const spellId = active(firstRank);
            return spellId && Usable(caster, spellId) ? spellId : 0;
        };

        uint32 const judgement = pick(Paladin::Judgement);   // known and ready now
        uint32 const crusader  = active(Paladin::SealOfTheCrusader);
        bool const needsCrusaderJudgement = crusader && NeedsJudgementOfTheCrusader(caster, target);
        bool const echoFull = caster->GetAuraCount(Paladin::EchoOfCommand) >= Paladin::EchoStacks;

        // Seal of the Crusader: to put Judgement of the Crusader on the target, or to judge at 3 Echo of Command stacks
        bool keepSeal = false;
        if (crusader && (needsCrusaderJudgement || echoFull))
        {
            if (caster->HasAura(crusader))
            {
                keepSeal = true;            // waits for Judgement
                if (judgement)
                    return judgement;
            }
            else if ((needsCrusaderJudgement || judgement) && Usable(caster, crusader))
                return crusader;
        }

        // Seal of Command: whenever no Crusader seal is waiting
        if (!keepSeal)
            if (uint32 const spellId = pick(Paladin::SealOfCommand))
                if (!caster->HasAura(spellId))
                    return spellId;

        float const distance = caster->GetDistance(target);
        bool const melee = caster->IsWithinMeleeRange(target);

        // Divine Storm: 3+ Holy Power, target within 8 yards
        if (distance <= Paladin::DivineStormReach && caster->GetPower(POWER_HOLY_POWER) >= Paladin::DivineStormHolyPower)
            if (uint32 const spellId = pick(Paladin::DivineStorm))
                return spellId;

        // Holy Wrath: target within 20 yards (highest known rank)
        if (distance <= Paladin::HolyWrathReach)
            for (uint32 rank : Paladin::HolyWrath)
                if (uint32 const spellId = active(rank))
                {
                    if (Usable(caster, spellId))
                        return spellId;
                    break;
                }

        // Consecration: target in melee reach (highest known rank)
        if (melee)
            for (uint32 rank : Paladin::RetConsecration)
                if (uint32 const spellId = active(rank))
                {
                    if (Usable(caster, spellId))
                        return spellId;
                    break;
                }

        // Judgement (judges Seal of Command between Crusader judgements)
        if (judgement)
            return judgement;

        // Hammer of the Righteous with 2+ enemies around the target, else Holy Strike
        if (melee)
        {
            if (CountEnemies(caster, target, Paladin::HammerOfTheRighteousRadius) >= Paladin::HammerOfTheRighteousTargets)
                if (uint32 const spellId = pick(Paladin::HammerOfTheRighteous))
                    return spellId;

            if (uint32 const spellId = pick(Paladin::HolyStrike))
                return spellId;
        }

        return 0;
    }

    inline uint32 PickPaladin(Player* caster, Unit const* target, bool protection)
    {
        if (!protection)
            return PickRetPaladin(caster, target);   // 2026-12-09 list; the Ret branches below are no longer reached

        // The active rank when the spell is known, usable or not
        auto active = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) ? spellId : 0;
        };
        // The spell to cast when it is known and usable now
        auto pick = [&](uint32 firstRank) -> uint32
        {
            uint32 const spellId = active(firstRank);
            return spellId && Usable(caster, spellId) ? spellId : 0;
        };

        // true once a seal is up that waits for Judgement: no other seal is cast over it
        bool keepSeal = false;

        // Seal of the Crusader (Retribution only since 2026-12-01): while the target lacks Judgement of the Crusader. Once the seal
        // is up, Judgement puts it there.
        if (!protection)
            if (uint32 const seal = active(Paladin::SealOfTheCrusader))
                if (NeedsJudgementOfTheCrusader(caster, target))
                {
                    if (caster->HasAura(seal))
                        keepSeal = true;
                    else if (Usable(caster, seal))
                        return seal;
                }

        if (protection)
        {
            // Seal of Fury: when not on the caster
            if (!keepSeal)
                if (uint32 const spellId = pick(Paladin::SealOfFury))
                    if (!caster->HasAura(spellId))
                        return spellId;

            // Holy Shield: when not on the caster
            if (uint32 const spellId = pick(Paladin::HolyShield))
                if (!caster->HasAura(spellId))
                    return spellId;
        }
        else
        {
            // Seal of Righteousness: at 3 stacks of Echo of Command
            if (!keepSeal && caster->GetAuraCount(Paladin::EchoOfCommand) >= Paladin::EchoStacks)
                if (uint32 const seal = active(Paladin::SealOfRighteousness))
                {
                    if (caster->HasAura(seal))
                        keepSeal = true;
                    else if (Usable(caster, seal))
                        return seal;
                }

            // Seal of Command: when not on the caster
            if (!keepSeal)
                if (uint32 const spellId = pick(Paladin::SealOfCommand))
                    if (!caster->HasAura(spellId))
                        return spellId;
        }

        // Judgement
        if (uint32 const spellId = pick(Paladin::Judgement))
            return spellId;

        // Hammer of Wrath: target below 20% health
        if (target->GetHealthPct() < Paladin::HammerHealthPct)
            if (uint32 const spellId = pick(Paladin::HammerOfWrath))
                return spellId;

        // Holy Shock (Protection list only)
        if (protection)
            if (uint32 const spellId = pick(Paladin::HolyShock))
                return spellId;

        // Last row, same priority: Holy Strike, Consecration (target in melee reach), Divine Storm (within 8 yards),
        // Holy Wrath (within 20 yards)
        if (caster->IsWithinMeleeRange(target))
            for (uint32 firstRank : { Paladin::HolyStrike, Paladin::Consecration })
                if (uint32 const spellId = pick(firstRank))
                    return spellId;

        float const distance = caster->GetDistance(target);

        // Swift Judgement (Protection list only): target within 10 yards
        if (protection && distance <= Paladin::SwiftJudgementReach)
            if (uint32 const spellId = pick(Paladin::SwiftJudgement))
                return spellId;

        if (distance <= Paladin::DivineStormReach)
            if (uint32 const spellId = pick(Paladin::DivineStorm))
                return spellId;

        if (distance <= Paladin::HolyWrathReach)
            for (uint32 rank : Paladin::HolyWrath)
                if (uint32 const spellId = active(rank))   // the highest known rank decides
                    return Usable(caster, spellId) ? spellId : 0;

        return 0;
    }


    // Enhancement shaman (2026-11-22, Teddy's list; spell ids from Teddy, checked against Forever's SpellName data). One list for single target
    // and area: with 2 or more enemies around the target Fire Nova moves up. In order:
    //  1. Weapon imbue on each wielded weapon that has no temporary enchant: Windfury Weapon when known, else Flametongue Weapon, else
    //     Rockbiter Weapon (the cast goes to the weapon, see ImbueWeapon and HandleCastSpellOpcode).
    //  2. Totems. All four slots empty and Call of the Elements known: Call of the Elements. Otherwise each empty slot gets its totem:
    //     Strength of Earth (earth), Mana Spring (water), Windfury Totem (air), fire: Magma Totem when known, else Searing Totem.
    //  3. Rage of the Farseer (major cooldown).
    //  4. Magma Totem when it is known and the fire slot holds another totem (maintained, with an enemy within 8 yards).
    //  5. AoE only: Fire Nova.
    //  6. Lightning Bolt at 5 stacks of Maelstrom Weapon; the four element strikes, whichever is ready (target in melee reach):
    //     Stormstrike (wind), Lava Lash (fire), Frost Strike (frost), Rock Slide (earth); Fire Nova as the filler (needs a fire totem up).
    // 2026-11-22: Teddy's strikes 1500043-1500045 (one rank, attack power scaled, own 8 s cooldowns) replace Flame Shock and Earth Shock.
    namespace Shaman
    {
        constexpr uint32 WindfuryWeapon     = 8232;
        constexpr uint32 FlametongueWeapon  = 8024;
        constexpr uint32 RockbiterWeapon    = 8017;
        constexpr uint32 CallOfTheElements  = 66842;
        constexpr uint32 StrengthOfEarth    = 8075;
        constexpr uint32 SearingTotem       = 2075;
        constexpr uint32 ManaSpring         = 5675;
        constexpr uint32 WindfuryTotem      = 8512;
        constexpr uint32 MagmaTotem         = 8187;
        constexpr uint32 RageOfTheFarseer   = 425336;
        constexpr uint32 FireNova           = 408341;   // rank 1, confirmed by Teddy (Wowhead player abilities)
        constexpr uint32 Stormstrike        = 17364;
        constexpr uint32 LavaLash           = 1500043;  // Teddy's strike, level 10
        constexpr uint32 FrostStrike        = 1500044;  // Teddy's strike, level 20
        constexpr uint32 RockSlide          = 1500045;  // Teddy's strike, level 30
        constexpr uint32 LightningBolt      = 403;
        constexpr uint32 MaelstromWeapon    = 408505;   // the stacking buff (408498 is the passive); spell editor shows it as the buff
        constexpr uint32 MaelstromStacks    = 5;
        constexpr uint32 AoeTargets         = 2;
        constexpr float AoeRadius           = 10.0f;
        // Totem slots (index in m_SummonSlot after SUMMON_SLOT_TOTEM)
        constexpr uint32 FireSlot = 0, EarthSlot = 1, WaterSlot = 2, AirSlot = 3;
        // Every rank of Magma Totem, to recognise the totem standing in the fire slot
        constexpr std::array<uint32, 5> MagmaRanks = { 8187, 8190, 10585, 10586, 10587 };
    }

    inline Creature* TotemInSlot(Player const* caster, uint32 slot)
    {
        ObjectGuid const guid = caster->m_SummonSlot[SUMMON_SLOT_TOTEM + slot];
        if (guid.IsEmpty())
            return nullptr;
        Creature* totem = ObjectAccessor::GetCreature(*caster, guid);
        return totem && totem->IsAlive() ? totem : nullptr;
    }

    inline bool MagmaTotemUp(Player const* caster)
    {
        Creature const* totem = TotemInSlot(caster, Shaman::FireSlot);
        if (!totem)
            return false;
        uint32 const created = totem->m_unitData->CreatedBySpell;
        return std::find(Shaman::MagmaRanks.begin(), Shaman::MagmaRanks.end(), created) != Shaman::MagmaRanks.end();
    }

    // The wielded weapon (main hand first) that has no temporary enchant, nullptr when every weapon already has one.
    inline Item* ImbueWeapon(Player const* caster)
    {
        for (uint8 slot : { EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND })
        {
            Item* item = caster->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!item || item->GetTemplate()->GetClass() != ITEM_CLASS_WEAPON)
                continue;
            if (item->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT))
                continue;
            return item;
        }
        return nullptr;
    }

    // Whether the spell enchants a weapon (the cast then needs the item as its target).
    inline bool IsWeaponImbue(SpellInfo const* spellInfo)
    {
        return spellInfo->HasEffect(SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY);
    }

    inline uint32 PickEnhancementShaman(Player* caster, Unit*& target)
    {
        auto active = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) ? spellId : 0;
        };
        auto pick = [&](uint32 firstRank) -> uint32
        {
            uint32 const spellId = active(firstRank);
            return spellId && Usable(caster, spellId) ? spellId : 0;
        };

        // 1. Weapon imbue: the best known one, on a weapon without a temporary enchant
        if (ImbueWeapon(caster))
            for (uint32 firstRank : { Shaman::WindfuryWeapon, Shaman::FlametongueWeapon, Shaman::RockbiterWeapon })
                if (active(firstRank))
                {
                    if (uint32 const spellId = pick(firstRank))
                    {
                        target = caster;
                        return spellId;
                    }
                    break; // known but not usable now: do not fall back to a weaker imbue
                }

        // 2. Totems
        bool const fireUp = TotemInSlot(caster, Shaman::FireSlot) != nullptr;
        bool const earthUp = TotemInSlot(caster, Shaman::EarthSlot) != nullptr;
        bool const waterUp = TotemInSlot(caster, Shaman::WaterSlot) != nullptr;
        bool const airUp = TotemInSlot(caster, Shaman::AirSlot) != nullptr;
        if (!fireUp && !earthUp && !waterUp && !airUp)
            if (uint32 const spellId = pick(Shaman::CallOfTheElements))
            {
                target = caster;
                return spellId;
            }
        struct TotemStep { bool up; uint32 firstRank; };
        uint32 const fireTotem = active(Shaman::MagmaTotem) ? Shaman::MagmaTotem : Shaman::SearingTotem;
        for (TotemStep const& step : { TotemStep{ earthUp, Shaman::StrengthOfEarth }, TotemStep{ fireUp, fireTotem },
            TotemStep{ waterUp, Shaman::ManaSpring }, TotemStep{ airUp, Shaman::WindfuryTotem } })
            if (!step.up)
                if (uint32 const spellId = pick(step.firstRank))
                {
                    target = caster;
                    return spellId;
                }

        // 3. Major cooldown
        if (uint32 const spellId = pick(Shaman::RageOfTheFarseer))
        {
            target = caster;
            return spellId;
        }

        // 4. Magma Totem: kept up (another fire totem, such as Searing Totem, is replaced), with an enemy close
        if (fireUp && !MagmaTotemUp(caster) && caster->GetDistance(target) <= Shaman::AoeRadius)
            if (uint32 const spellId = pick(Shaman::MagmaTotem))
            {
                target = caster;
                return spellId;
            }

        // 6. Lightning Bolt at full Maelstrom, then whichever element strike is off cooldown
        if (caster->GetAuraCount(Shaman::MaelstromWeapon) >= Shaman::MaelstromStacks)
            if (uint32 const spellId = pick(Shaman::LightningBolt))
                return spellId;

        if (caster->IsWithinMeleeRange(target))
            for (uint32 firstRank : { Shaman::Stormstrike, Shaman::LavaLash, Shaman::FrostStrike, Shaman::RockSlide })
                if (uint32 const spellId = pick(firstRank))
                    return spellId;

        return 0;
    }

    // The spell to cast at target now, 0 when the character has none. Spell ids are the first ranks, the active rank is cast.
    // target may be changed to another enemy the spell should go to (warlock and druid DoT spreading).
    inline uint32 Pick(Player* caster, Unit*& target, uint32 buttonId = 0)
    {
        if (!caster || !target)
            return 0;

        switch (caster->GetClass())
        {
            case CLASS_WARLOCK:
                // The Destruction button keeps its list. The universal button and the .sba command go by talents: Affliction (first
                // tab), Demonology (second tab), Destruction (third tab, also the default with no points spent).
                if (buttonId == SpellId)
                    return PickWarlock(caster, target);
                switch (DominantTalentTab(caster, 2))
                {
                    case 0: return PickAfflictionWarlock(caster, target);
                    case 1: return PickDemonologyWarlock(caster, target);
                    default: return PickWarlock(caster, target);
                }
            case CLASS_WARRIOR:
                // The Protection and Fury buttons pick their own list. The universal button and the .sba command go by talents: Arms
                // (first tab, also the default with no points spent), Fury (second tab), Protection (third tab).
                if (buttonId == FuryWarriorSpellId)
                    return PickFuryWarrior(caster, target);
                if (buttonId == WarriorSpellId)
                    return PickWarrior(caster, target);
                switch (DominantTalentTab(caster, 0))
                {
                    case 1: return PickFuryWarrior(caster, target);
                    case 2: return PickWarrior(caster, target);
                    default: return PickArmsWarrior(caster, target);
                }
            case CLASS_HUNTER:
                // The hunter button keeps the Marksmanship list. The universal button and the .sba command go by talents: Beast
                // Mastery (first tab, also the default with no points spent since 2026-11-20), Marksmanship (second tab), Survival (third tab).
                if (buttonId == HunterSpellId)
                    return PickHunter(caster, target);
                switch (DominantTalentTab(caster, 0))
                {
                    case 0: return PickBeastMasteryHunter(caster, target);
                    case 2: return PickSurvivalHunter(caster, target);
                    default: return PickHunter(caster, target);
                }
            case CLASS_MAGE:
                // The Arcane Fire button keeps its own list. The universal button and the .sba command go by talents: Arcane (first
                // tab), Fire (second tab), Frost (third tab, also the default with no points spent; Teddy 2026-12-03).
                if (buttonId == MageSpellId)
                    return PickMage(caster, target);
                switch (DominantTalentTab(caster, 2))
                {
                    case 0: return PickArcaneMage(caster, target);
                    case 2: return PickFrostMage(caster, target);
                    default: return PickFireMage(caster, target);
                }
            case CLASS_ROGUE: return PickRogue(caster, target);
            case CLASS_PALADIN:
                // Talents choose: Protection (second tab) the Protection list, else the Retribution list (Retribution is the default
                // with no points spent; Holy has no list of its own and uses the Retribution one).
                return PickPaladin(caster, target, DominantTalentTab(caster, 2) == 1);
            case CLASS_DRUID:
            {
                // Each druid button picks its own list. The universal button and the .sba command go by talents: Balance (first
                // tab, also the default with no points spent) the Balance list; Feral Combat the bear list while in Bear or Dire
                // Bear Form, else the cat list (cat and bear share the tab, so the form chooses). Restoration has no list: the form
                // chooses there too, Balance outside Cat and Bear Form.
                uint32 const form = uint32(caster->GetShapeshiftForm());
                bool const bearForm = form == DruidFormBear || form == DruidFormDireBear;
                if (buttonId == CatDruidSpellId)
                    return PickCatDruid(caster, target);
                if (buttonId == BearDruidSpellId)
                    return PickBearDruid(caster, target);
                if (buttonId == BalanceDruidSpellId)
                    return PickBalanceDruid(caster, target);

                uint32 const tab = DominantTalentTab(caster, 0);
                if (bearForm && tab != 0)
                    return PickBearDruid(caster, target);
                if (tab == 1 || (tab == 2 && form == DruidFormCat))
                    return PickCatDruid(caster, target);
                return PickBalanceDruid(caster, target);
            }
            case CLASS_SHAMAN:
                // Enhancement list (second tab, also the default with no points spent). Elemental and Restoration have no list.
                return DominantTalentTab(caster, 1) == 1 ? PickEnhancementShaman(caster, target) : 0;
            default: return 0;
        }
    }
}

#endif
