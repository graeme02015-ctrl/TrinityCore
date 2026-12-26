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

#include "PlayerBots.h"
#include "Creature.h"
#include "Group.h"
#include "GroupMgr.h"
#include "LFG.h"
#include "Map.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace PlayerBots
{
namespace
{
constexpr BotInfo Bots[] =
{
    { 9000093, CLASS_PRIEST,  lfg::PLAYER_ROLE_HEALER },
    { 9000094, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000095, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000200, CLASS_PRIEST,  lfg::PLAYER_ROLE_HEALER },
    { 9000201, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000202, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000203, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
    { 9000204, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
    { 9000205, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000206, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000207, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000208, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000209, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
    { 9000210, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000211, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000212, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000213, CLASS_MAGE,    lfg::PLAYER_ROLE_DAMAGE },
    { 9000214, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000215, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000216, CLASS_HUNTER,  lfg::PLAYER_ROLE_DAMAGE },
    { 9000217, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
    { 9000218, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
    { 9000219, CLASS_PRIEST,  lfg::PLAYER_ROLE_HEALER },
    { 9100174, CLASS_WARRIOR, lfg::PLAYER_ROLE_TANK   },
};

// Pets that belong to the bots
constexpr uint32 BotPets[] = { 9000096, 9000220, 9000221, 9000222, 9000223, 9000224, 9000225 };

struct SyncState
{
    std::vector<uint32> SavedBots;
    std::size_t LastCount = 0;
    uint32 LastMapId = 0;
    bool WasTeleporting = false;
    bool HadGroup = false;
    bool PendingRespawn = false;
};

// Players are updated by several map threads, so finding or adding an entry needs the lock.
// References stay valid, and an entry is only used by the update of its own player.
SyncState& GetSyncState(ObjectGuid const& guid)
{
    static std::mutex lock;
    static std::unordered_map<ObjectGuid, SyncState> states;

    std::scoped_lock guard(lock);
    return states[guid];
}

std::vector<uint32> CollectActiveBots(Player const* player)
{
    std::vector<uint32> bots;
    for (Unit const* controlled : player->m_Controlled)
        if (controlled)
            if (Creature const* creature = controlled->ToCreature())
                if (GetActiveBot(player, creature))
                    bots.push_back(creature->GetEntry());

    return bots;
}

void Despawn(Player* player)
{
    std::vector<TempSummon*> summons;       // UnSummon changes m_Controlled
    for (Unit* controlled : player->m_Controlled)
        if (controlled && controlled->IsCreature() && controlled->IsSummon())
            if (GetBotInfo(controlled->GetEntry()) || std::ranges::find(BotPets, controlled->GetEntry()) != std::ranges::end(BotPets))
                summons.push_back(controlled->ToTempSummon());

    for (TempSummon* summon : summons)
        summon->UnSummon();
}

void UpdateGroup(Player* player, std::size_t botCount, SyncState& state)
{
    if (!player->GetGroup() && botCount)
    {
        Group* newGroup = new Group();
        if (newGroup->Create(player))
            sGroupMgr->AddGroup(newGroup);
        else
            delete newGroup;
    }

    Group* group = player->GetGroup();
    if (!group)
        return;

    state.HadGroup = true;

    if (!group->isLFGGroup())
    {
        if (botCount >= MAX_GROUP_SIZE && !group->isRaidGroup())
            group->ConvertToRaid();
        else if (group->isRaidGroup() && group->GetMembersCount() + botCount <= MAX_GROUP_SIZE)
            group->ConvertToGroup();
    }

    group->SendUpdate();
}
}

BotInfo const* GetBotInfo(uint32 entry)
{
    auto itr = std::ranges::find(Bots, entry, &BotInfo::Entry);
    return itr != std::ranges::end(Bots) ? &*itr : nullptr;
}

BotInfo const* GetActiveBot(Player const* player, Creature const* creature)
{
    if (!creature->IsAlive() || creature->GetOwnerGUID() != player->GetGUID())
        return nullptr;

    return GetBotInfo(creature->GetEntry());
}

void Update(Player* player)
{
    SyncState& state = GetSyncState(player->GetGUID());

    if (player->IsBeingTeleported())
    {
        if (!state.WasTeleporting)
        {
            // Bots do not follow through a teleport: remember them, and summon them again on arrival
            state.SavedBots = CollectActiveBots(player);
            state.PendingRespawn = !state.SavedBots.empty() && player->GetGroup();
            Despawn(player);
        }

        state.WasTeleporting = true;
        return;
    }

    std::vector<uint32> activeBots = CollectActiveBots(player);
    Group* group = player->GetGroup();

    // Leaving the group dismisses the bots
    if (state.HadGroup && !group)
    {
        state.HadGroup = false;
        state.PendingRespawn = false;
        state.SavedBots.clear();
        Despawn(player);
        activeBots.clear();
    }

    if (player->GetMapId() != state.LastMapId || state.WasTeleporting)
    {
        state.LastMapId = player->GetMapId();
        state.WasTeleporting = false;
        if (group && !state.SavedBots.empty())
        {
            Despawn(player);
            activeBots.clear();
            state.LastCount = 0;
            state.PendingRespawn = true;
        }
        else
        {
            state.SavedBots.clear();
            state.PendingRespawn = false;
        }
    }

    if (state.PendingRespawn)
    {
        if (player->IsInFlight() || !player->GetMap()->IsGridLoaded(player->GetPositionX(), player->GetPositionY()))
            return;

        state.PendingRespawn = false;
        if (group)
        {
            for (uint32 spellId : state.SavedBots)
                player->CastSpell(player, spellId, true);

            activeBots = CollectActiveBots(player);
            group->SendUpdate();
        }
    }

    if (activeBots.size() != state.LastCount)
    {
        state.LastCount = activeBots.size();
        state.SavedBots = std::move(activeBots);
        UpdateGroup(player, state.LastCount, state);
    }
}
}
