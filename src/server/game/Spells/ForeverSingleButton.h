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
#include "SpellMgr.h"

// Forever single button: one button that stands for the next spell of a fixed priority list. Spell 1500000 (hotfix rows only,
// it never casts itself) is swapped for the picked spell when the client asks to cast it (WorldSession::HandleCastSpellOpcode),
// and ".sba" casts the picked spell at the selected unit. Either way the picked spell casts as if its own button was pressed.
namespace ForeverSingleButton
{
    constexpr uint32 SpellId = 1500000;

    // The spell to cast at target now, 0 when the character has none. Spell ids are the first ranks, the active rank is cast.
    inline uint32 Pick(Player* caster, Unit const* target)
    {
        if (!caster || !target || caster->GetClass() != CLASS_WARLOCK)
            return 0;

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

        // Shadowburn, Conflagrate: when off cooldown
        for (uint32 firstRank : { 17877u, 1293817u })
            if (uint32 const spellId = active(firstRank))
                if (ready(spellId))
                    return spellId;

        // Incinerate, else Shadow Bolt
        for (uint32 firstRank : { 412758u, 686u })
            if (uint32 const spellId = active(firstRank))
                return spellId;

        return 0;
    }
}

#endif
