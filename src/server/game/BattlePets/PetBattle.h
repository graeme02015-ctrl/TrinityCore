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

#ifndef TRINITYCORE_PET_BATTLE_H
#define TRINITYCORE_PET_BATTLE_H

#include "Define.h"

class Creature;
class Player;
class WorldPacket;
class WorldSession;
struct GossipMenuItem;

// Custom: pet battles against wild pets and trainers
namespace PetBattles
{
// Loads the ability data from the DB2 files
void Initialize();

void HandleRequestWild(WorldSession* session, WorldPacket const& packet);
void HandleRequestUpdate(WorldSession* session, WorldPacket const& packet);
void HandleInput(WorldSession* session, WorldPacket const& packet);
void HandleReplaceFrontPet(WorldSession* session, WorldPacket const& packet);
void HandleExit(WorldSession* session, WorldPacket const& packet);

// Whether a gossip option challenges a pet battle trainer
bool IsTrainerChallenge(uint32 creatureEntry, uint32 menuId, GossipMenuItem const& option);
bool StartTrainerBattle(WorldSession* session, Creature* trainer);

// Heals the battle pets and gives credit for the quests that teach it
void HealPets(Player* player);

// Ends the battle that the player is in, if any
void Abandon(Player* player);
}

#endif // TRINITYCORE_PET_BATTLE_H
