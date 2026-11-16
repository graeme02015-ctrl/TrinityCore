/*
 * AutoFish - port of AzerothCore's mod-autofish to the Forever module framework.
 *
 * Once a player has cast Fishing, the server clicks the bobber when it splashes, puts the catch straight into the
 * bags and casts Fishing again.
 *
 * Differences from the AzerothCore original:
 *  - no bobber entry list: the bobber is found through the player's own Fishing channel (any fishing spell/rank);
 *  - the recast uses the same spell the player cast, as a normal cast by default (needs the fishing pole, stops when
 *    the player moves, mounts or enters combat);
 *  - the catch goes through the core's own GameObject::Use and loot release (skill gain, fishing pools, "fish got
 *    away" all unchanged); only the loot window is replaced by Loot::AutoStore. With full bags the normal loot
 *    window stays open and the recast stops.
 */

#include "Chat.h"
#include "Config.h"
#include "GameObject.h"
#include "Item.h"
#include "Log.h"
#include "Loot.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "WorldSession.h"
#include <algorithm>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

namespace
{
struct AutoFishConfig
{
    bool   Enable          = true;
    bool   Announce        = true;
    uint32 TickMs          = 200;
    bool   AutoLoot        = true;
    bool   AutoRecast      = true;
    uint32 RecastDelayMs   = 500;
    bool   RecastTriggered = false;
    uint32 RequiredItemId  = 0;
    uint32 RequiredEquipId = 0;

    void Load()
    {
        Enable          = sConfigMgr->GetBoolDefault("AutoFish.Enable", true, true);
        Announce        = sConfigMgr->GetBoolDefault("AutoFish.Announce", true, true);
        TickMs          = uint32(std::max(sConfigMgr->GetIntDefault("AutoFish.TickMs", 200, true), 50));
        AutoLoot        = sConfigMgr->GetBoolDefault("AutoFish.AutoLoot", true, true);
        AutoRecast      = sConfigMgr->GetBoolDefault("AutoFish.AutoRecast", true, true);
        RecastDelayMs   = uint32(std::max(sConfigMgr->GetIntDefault("AutoFish.RecastDelayMs", 500, true), 0));
        RecastTriggered = sConfigMgr->GetBoolDefault("AutoFish.RecastTriggered", false, true);
        RequiredItemId  = uint32(std::max(sConfigMgr->GetIntDefault("AutoFish.RequiredItemId", 0, true), 0));
        RequiredEquipId = uint32(std::max(sConfigMgr->GetIntDefault("AutoFish.RequiredEquipId", 0, true), 0));
    }
};

AutoFishConfig cfg;

struct PendingRecast
{
    uint32 SpellId;
    uint32 Timer;
};

std::unordered_map<ObjectGuid, PendingRecast> recasts;

bool RequirementMet(Player const* player)
{
    if (cfg.RequiredItemId && !player->HasItemCount(cfg.RequiredItemId, 1, false))
        return false;

    if (cfg.RequiredEquipId)
    {
        bool equipped = false;
        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END && !equipped; ++slot)
            if (Item const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                equipped = item->GetEntry() == cfg.RequiredEquipId;

        if (!equipped)
            return false;
    }

    return true;
}

// The player's bobber, if they are fishing and it has splashed
GameObject* GetReadyBobber(Player* player, uint32& fishingSpellId)
{
    Spell const* channel = player->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!channel)
        return nullptr;

    fishingSpellId = channel->GetSpellInfo()->Id;
    GameObject* bobber = player->GetGameObject(fishingSpellId);
    if (!bobber || bobber->GetGoType() != GAMEOBJECT_TYPE_FISHINGNODE)
        return nullptr;

    if (bobber->GetOwnerGUID() != player->GetGUID() || bobber->getLootState() != GO_READY)
        return nullptr;

    return bobber;
}

void ScanPlayer(Player* player)
{
    if (!player->IsInWorld() || !player->IsAlive() || player->GetSession()->IsBot())
        return;

    uint32 fishingSpellId = 0;
    GameObject* bobber = GetReadyBobber(player, fishingSpellId);
    if (!bobber || !RequirementMet(player))
        return;

    // The click on the bobber: catch roll, skill gain, fills the loot and opens the loot window (bobber or fishing pool)
    bobber->Use(player);

    if (cfg.AutoLoot)
    {
        // Bags instead of the loot window. DoLootRelease changes the view, so walk a copy.
        std::vector<Loot*> open;
        for (auto const& [lootGuid, loot] : player->GetAELootView())
            if (loot && loot->GetOwnerGUID().IsGameObject())
                open.push_back(loot);

        for (Loot* loot : open)
        {
            loot->AutoStore(player, NULL_BAG, NULL_SLOT);
            if (loot->isLooted())
                player->GetSession()->DoLootRelease(loot); // closes the window and removes the bobber. May free loot.
        }
    }

    // Recast only when nothing is left waiting in a loot window (bags full, or auto loot off)
    if (cfg.AutoRecast && player->GetAELootView().empty())
        recasts[player->GetGUID()] = { fishingSpellId, cfg.RecastDelayMs };
}

void UpdateRecasts(uint32 diff)
{
    for (auto itr = recasts.begin(); itr != recasts.end();)
    {
        if (itr->second.Timer > diff)
        {
            itr->second.Timer -= diff;
            ++itr;
            continue;
        }

        Player* player = ObjectAccessor::FindConnectedPlayer(itr->first);
        if (player && player->IsInWorld() && player->IsAlive() && !player->IsInCombat() && !player->isMoving()
            && !player->IsMounted() && !player->GetCurrentSpell(CURRENT_CHANNELED_SPELL) && RequirementMet(player))
            player->CastSpell(player, itr->second.SpellId, cfg.RecastTriggered);

        itr = recasts.erase(itr);
    }
}

class auto_fish_world : public WorldScript
{
public:
    auto_fish_world() : WorldScript("auto_fish_world") { }

    void OnConfigLoad(bool /*reload*/) override { cfg.Load(); }

    void OnWorldInitialized() override
    {
        cfg.Load();
        TC_LOG_INFO("server.loading", "[startup] AutoFish module: {} (check every {} ms, recast {})",
            cfg.Enable ? "on" : "off", cfg.TickMs, cfg.AutoRecast ? "on" : "off");
    }

    // World thread, before the maps update: nothing else is touching map objects now
    void OnBeforeMapsUpdate(uint32 diff) override
    {
        if (!cfg.Enable)
            return;

        UpdateRecasts(diff);

        _timer += diff;
        if (_timer < cfg.TickMs)
            return;
        _timer = 0;

        _players.clear();
        {
            std::shared_lock<std::shared_mutex> lock(*HashMapHolder<Player>::GetLock());
            for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
                _players.push_back(player);
        }

        for (Player* player : _players)
            ScanPlayer(player);
    }

private:
    uint32 _timer = 0;
    std::vector<Player*> _players;
};

class auto_fish_player : public PlayerScript
{
public:
    auto_fish_player() : PlayerScript("auto_fish_player") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!cfg.Enable || !cfg.Announce || player->GetSession()->IsBot())
            return;

        ChatHandler(player->GetSession()).SendSysMessage(
            "|cff00ff00[Auto-Fish]|r Module active. Cast Fishing once; the catch is looted and the line recast automatically. Move to stop.");
    }

    void OnLogout(Player* player) override { recasts.erase(player->GetGUID()); }
};
}

void AddSC_auto_fish()
{
    new auto_fish_world();
    new auto_fish_player();
}
