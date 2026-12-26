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

#ifndef TRINITYCORE_PLAYER_BOTS_H
#define TRINITYCORE_PLAYER_BOTS_H

#include "Define.h"

class Creature;
class Player;

// Custom NPC bots: creatures with fixed entries, summoned by a spell that has the same id as the creature entry
namespace PlayerBots
{
struct BotInfo
{
    uint32 Entry;
    uint8 Class;            // class shown in the party frames
    uint8 Role;             // lfg::LfgRoles shown in the party frames
};

inline constexpr uint32 SPELL_BOT_MENU = 9000092;

// Returns nullptr if the creature is not a bot
BotInfo const* GetBotInfo(uint32 entry);

// Returns the bot info if the creature is a living bot owned by the player
BotInfo const* GetActiveBot(Player const* player, Creature const* creature);

// Keeps the player's group, and their bots after a teleport, in step with the bots they have summoned
void Update(Player* player);
}

#endif // TRINITYCORE_PLAYER_BOTS_H
