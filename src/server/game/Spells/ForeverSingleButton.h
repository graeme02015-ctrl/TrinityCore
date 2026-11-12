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

#include "Player.h"
#include "SharedDefines.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

// Forever single button: one button that stands for the next spell of a fixed priority list. Spells 1500000 (Destruction warlock)
// and 1500001 (Protection warrior) (hotfix rows only, they never cast themselves) are swapped for the picked spell when the client
// asks to cast them (WorldSession::HandleCastSpellOpcode), and ".sba" casts the picked spell at the selected unit. Either way the
// picked spell casts as if its own button was pressed. The list is chosen by the character's class.
namespace ForeverSingleButton
{
    constexpr uint32 SpellId = 1500000;         // Destruction warlock button
    constexpr uint32 WarriorSpellId = 1500001;  // Protection warrior button

    inline bool IsButton(uint32 spellId) { return spellId == SpellId || spellId == WarriorSpellId; }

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

    // Destruction warlock.
    inline uint32 PickWarlock(Player* caster, Unit const* target)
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
                if (!target->HasAura(spellId, caster->GetGUID()))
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
                if (!target->HasAura(spellId, caster->GetGUID()))
                    return spellId;

        // Shield Block, Thunder Clap, Shield Slam
        for (uint32 firstRank : { 2565u, 6343u, 23922u })
            if (uint32 const spellId = pick(firstRank))
                return spellId;

        return 0;
    }

    // The spell to cast at target now, 0 when the character has none. Spell ids are the first ranks, the active rank is cast.
    inline uint32 Pick(Player* caster, Unit const* target)
    {
        if (!caster || !target)
            return 0;

        switch (caster->GetClass())
        {
            case CLASS_WARLOCK: return PickWarlock(caster, target);
            case CLASS_WARRIOR: return PickWarrior(caster, target);
            default: return 0;
        }
    }
}

#endif
