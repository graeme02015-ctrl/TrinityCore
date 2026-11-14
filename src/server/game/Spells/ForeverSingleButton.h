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

#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Pet.h"
#include "Player.h"
#include "SharedDefines.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

// Forever single button: one button that stands for the next spell of a fixed priority list. Spells 1500000 (Destruction warlock),
// 1500001 (Protection warrior), 1500002 (Hunter), 1500003 (Arcane Fire mage) and 1500004 (Rogue) (hotfix rows only, they never cast themselves) are swapped for the picked spell when the client
// asks to cast them (WorldSession::HandleCastSpellOpcode), and ".sba" casts the picked spell at the selected unit. Either way the
// picked spell casts as if its own button was pressed. The list is chosen by the character's class.
// 2026-11-14: the buttons sit on real, unused client test spells. The client only counts a learned spell as known (and shows it in
// the spellbook) when the spell ID exists in its own data, so the first IDs (1500000-1500005, hotfix rows only) never appeared there.
// Hotfix rows rename the test spells and replace their effect, see ALL_CHANGES.sql section 6.
namespace ForeverSingleButton
{
    constexpr uint32 SpellId = 6747;            // Destruction warlock button (client test spell "Test Combo")
    constexpr uint32 WarriorSpellId = 6748;     // Protection warrior button ("Test Finishing")

    constexpr uint32 HunterSpellId = 448;       // Hunter button ("Editor test spell 2")

    constexpr uint32 MageSpellId = 260;         // Arcane Fire mage button ("Charm (TEST)")

    constexpr uint32 RogueSpellId = 18209;     // Rogue button ("Test Grow")

    constexpr uint32 FuryWarriorSpellId = 18210;  // Fury warrior button ("Test Shrink")

    inline bool IsButton(uint32 spellId)
    {
        return spellId == SpellId || spellId == WarriorSpellId || spellId == HunterSpellId || spellId == MageSpellId || spellId == RogueSpellId || spellId == FuryWarriorSpellId;
    }

    // A press while a channel runs (Volley) does nothing, so the button never cuts the channel short.
    inline bool Channeling(Player const* caster) { return caster->GetCurrentSpell(CURRENT_CHANNELED_SPELL) != nullptr; }

    // Whether the spell is aimed at a spot on the ground. The button then casts it at the target's position, no circle to place.
    inline bool IsGroundSpell(SpellInfo const* spellInfo) { return (spellInfo->GetExplicitTargetMask() & TARGET_FLAG_DEST_LOCATION) != 0; }

    // Called just before the picked spell is cast: a channel (Volley) first stops Auto Shot, whose shots would cut the channel short.
    // The hunter list starts Auto Shot again on the first press after the channel.
    inline void BeforeCast(Player* caster, SpellInfo const* spellInfo)
    {
        if (spellInfo->IsChanneled() && caster->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL))
            caster->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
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
    // never picks a spell the cast would refuse for one of these.
    inline bool Usable(Player* caster, uint32 spellId)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE);
        if (!spellInfo || !caster->GetSpellHistory()->IsReady(spellInfo))
            return false;

        if (spellInfo->CheckShapeshift(caster->GetShapeshiftForm()) != SPELL_CAST_OK)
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

    // Protection warrior. Rage is held x10 (Shield Slam 200 = 20 rage). Revenge and Shield Block need Defensive Stance (Rend and Thunder Clap
    // also work in Battle Stance), the button never changes stance: out of it they are skipped and the rest of the list runs.
    // Order: Revenge, Heroic Strike (rage above 50), Demoralizing Shout, Rend (each when the target lacks the caster's own),
    // Shield Block, Thunder Clap, Shield Slam.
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

        // Revenge
        if (uint32 const spellId = pick(6572u))
            return spellId;

        // Heroic Strike: above 50 rage, and none queued for the next swing already
        if (rage > 500 && !caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            if (uint32 const spellId = pick(78u))
                return spellId;

        // Demoralizing Shout, Rend: when the target does not carry the caster's own
        for (uint32 firstRank : { 1160u, 772u })
            if (uint32 const spellId = pick(firstRank))
                if (NeedsAura(caster, target, spellId))
                    return spellId;

        // Shield Block, Thunder Clap, Shield Slam
        for (uint32 firstRank : { 2565u, 6343u, 23922u })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
    }

    // Fury warrior. Rage is held x10 (Cleave 650 = 65 rage). The button never changes stance: Usable() skips what the current stance refuses
    // (Overpower and Execute are Battle Stance spells, Recklessness and Whirlwind Berserker Stance ones in classic) and the list runs on.
    // Order: Battle Shout (not on self), Recklessness, Death Wish, Sunder Armor (rage above 80, target under 5 stacks of it from anyone),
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
        constexpr uint32 SunderStacks = 5;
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
        if (uint32 const spellId = pick(Fury::BattleShout))
            if (!caster->HasAura(spellId))
                return spellId;

        // Recklessness, Death Wish: when ready
        for (uint32 firstRank : { Fury::Recklessness, Fury::DeathWish })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        // Sunder Armor: above 80 rage, until the target has 5 stacks. Sunder from different players does not stack separately, so the
        // stacks are counted whoever cast them (GetAuraCount sums the applications of the spell id on the unit, from any caster).
        if (rage > 800)
            if (uint32 const spellId = pick(Fury::SunderArmor))
                if (target->GetAuraCount(spellId) < Fury::SunderStacks)
                    if (SpellInfo const* sunderInfo = sSpellMgr->GetSpellInfo(spellId, DIFFICULTY_NONE))
                        if (!target->IsImmunedToSpell(sunderInfo, 0xFFFFFFFFu, caster) && !target->IsImmunedToDamage(caster, sunderInfo))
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

        // Cleave: above 65 rage, and none queued for the next swing already
        if (rage > 650 && !caster->GetCurrentSpell(CURRENT_MELEE_SPELL))
            for (uint32 firstRank : { Fury::Cleave, Fury::CleaveFirst })
                if (uint32 const spellId = pick(firstRank))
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

    // Hunter. First ranks (given by Teddy from Forever).
    // Order: Hunter's Mark (target lacks it), then with 2 or more enemies around the target Multi-Shot when ready, else Volley at the
    // target (Auto Shot is stopped for the channel and started again after it); otherwise Serpent Sting (target lacks the caster's own), Arcane Shot, Aimed Shot, Sniper Shot.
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
        constexpr float AreaRadius    = 8.0f;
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

        // Hunter's Mark: when the target carries none (anyone's, a target holds one mark)
        if (uint32 const spellId = pick(Hunter::HuntersMark))
            if (NeedsAura(caster, target, spellId, true))
                return spellId;

        // 2 or more enemies: Multi-Shot when ready, else Volley
        bool const area = CountEnemies(caster, target, Hunter::AreaRadius) >= 2;
        uint32 const multiShot = area ? pick(Hunter::MultiShot) : 0;
        if (area && !multiShot)
            if (uint32 const spellId = pick(Hunter::Volley))
                return spellId;

        // Auto Shot: started when it is not running (a Volley stops it, see BeforeCast). It has no global cooldown.
        if (!caster->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL) && caster->HasActiveSpell(Hunter::AutoShot))
            return Hunter::AutoShot;

        if (multiShot)
            return multiShot;

        // Serpent Sting: when the target does not carry the caster's own
        if (uint32 const spellId = pick(Hunter::SerpentSting))
            if (NeedsAura(caster, target, spellId))
                return spellId;

        for (uint32 firstRank : { Hunter::ArcaneShot, Hunter::AimedShot, Hunter::SniperShot })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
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

    // Rogue. First ranks (given by Teddy from Forever, all five present in Forever's SpellCooldowns export).
    // Order: Blade Flurry (when its buff is not up), Slice and Dice (2 or more combo points and its buff not up), Riposte (after a parry,
    // its caster aura state, checked by Usable), Eviscerate (5 combo
    // points, or any points with the target at 30% health or lower), Shank (energy below 60), Sinister Strike.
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
    }

    inline uint32 PickRogue(Player* caster, Unit const* target)
    {
        auto pick = [caster](uint32 firstRank) -> uint32
        {
            uint32 const spellId = caster->ResolveSupersededRank(firstRank);
            return caster->HasActiveSpell(spellId) && Usable(caster, spellId) ? spellId : 0;
        };
        int32 const comboPoints = caster->GetClassicComboTarget() == target->GetGUID() ? caster->GetPower(POWER_COMBO_POINTS) : 0;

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

        return pick(Rogue::Backstab);
    }

    // The spell to cast at target now, 0 when the character has none. Spell ids are the first ranks, the active rank is cast.
    // target may be changed to another enemy the spell should go to (warlock DoT spreading).
    inline uint32 Pick(Player* caster, Unit*& target, uint32 buttonId = 0)
    {
        if (!caster || !target)
            return 0;

        switch (caster->GetClass())
        {
            case CLASS_WARLOCK: return PickWarlock(caster, target);
            case CLASS_WARRIOR:
                // The Fury button picks the Fury list. Without a button (the .sba command) the Fury list is used when the warrior knows the Fury
                // button and not the Protection one, else the Protection list.
                if (buttonId == FuryWarriorSpellId || (!buttonId && caster->HasSpell(FuryWarriorSpellId) && !caster->HasSpell(WarriorSpellId)))
                    return PickFuryWarrior(caster, target);
                return PickWarrior(caster, target);
            case CLASS_HUNTER: return PickHunter(caster, target);
            case CLASS_MAGE: return PickMage(caster, target);
            case CLASS_ROGUE: return PickRogue(caster, target);
            default: return 0;
        }
    }
}

#endif
