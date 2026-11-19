/*
 * AutoGather - port of AzerothCore's mod-auto-gather to the Forever module framework.
 *
 * Players with a gathering profession automatically gather herb/ore nodes and skin corpses within range; the items go
 * straight to the bags, with the normal skill gain. Herbs, ore and corpses each have their own range setting.
 *
 * Differences from the AzerothCore original:
 *  - no PlayerScript::OnUpdate hook here: one WorldScript timer scans every player before the maps update;
 *  - nodes go through the core's own GameObject::Use and loot release (keeps the multi-open veins, respawn, quest
 *    handling), corpses through the same steps as Spell::EffectSkinning; only the loot window is replaced by
 *    Loot::AutoStore. With full bags the normal loot window opens with what is left;
 *  - the minimap auto-tracking half is not ported (no resource-tracking field accessor in this core).
 */

#include "CellImpl.h"
#include "Chat.h"
#include "Config.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Log.h"
#include "Loot.h"
#include "LootMgr.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "WorldSession.h"
#include <algorithm>
#include <shared_mutex>
#include <vector>

namespace
{
struct AutoGatherConfig
{
    bool   Enable            = true;
    bool   Announce          = true;
    float  LootRange         = 10.0f;   // fallback for the three below when they are not set
    float  HerbRange         = 10.0f;   // herb nodes
    float  MiningRange       = 10.0f;   // ore veins
    float  SkinningRange     = 10.0f;   // corpses (skinning, and corpses gathered with herbalism/mining)
    uint32 ScanIntervalMs    = 1000;
    bool   AllowInCombat     = false;
    bool   AllowWhileMounted = false;
    bool   Nodes             = true;
    bool   Skinning          = true;
    bool   IncludeBots       = false;

    void Load()
    {
        Enable            = sConfigMgr->GetBoolDefault("AutoGather.Enable", true, true);
        Announce          = sConfigMgr->GetBoolDefault("AutoGather.Announce", true, true);
        LootRange         = sConfigMgr->GetFloatDefault("AutoGather.LootRange", 10.0f, true);
        HerbRange         = sConfigMgr->GetFloatDefault("AutoGather.HerbRange", LootRange, true);
        MiningRange       = sConfigMgr->GetFloatDefault("AutoGather.MiningRange", LootRange, true);
        SkinningRange     = sConfigMgr->GetFloatDefault("AutoGather.SkinningRange", LootRange, true);
        ScanIntervalMs    = uint32(std::max(sConfigMgr->GetIntDefault("AutoGather.ScanIntervalMs", 1000, true), 100));
        AllowInCombat     = sConfigMgr->GetBoolDefault("AutoGather.AllowInCombat", false, true);
        AllowWhileMounted = sConfigMgr->GetBoolDefault("AutoGather.AllowWhileMounted", false, true);
        Nodes             = sConfigMgr->GetBoolDefault("AutoGather.Nodes", true, true);
        Skinning          = sConfigMgr->GetBoolDefault("AutoGather.Skinning", true, true);
        IncludeBots       = sConfigMgr->GetBoolDefault("AutoGather.IncludeBots", false, true);
    }

    // search radius for nodes: the larger of the two node ranges (each node is then checked against its own range)
    float NodeSearchRange() const { return std::max(HerbRange, MiningRange); }
};

AutoGatherConfig cfg;

// range for a node gathered with this skill; 0 or less switches that type off
float NodeRangeForSkill(SkillType skill)
{
    return skill == SKILL_HERBALISM ? cfg.HerbRange : cfg.MiningRange;
}

// ---------------------------------------------------------------------------------------------------------------------
// Nodes (herbs, ore veins)
// ---------------------------------------------------------------------------------------------------------------------

bool IsGatherLockType(int32 lockType)
{
    switch (lockType)
    {
        case LOCKTYPE_HERBALISM:
        case LOCKTYPE_ELUSIVE_HERBALISM:
        case LOCKTYPE_CLASSIC_HERBALISM:
        case LOCKTYPE_MINING:
        case LOCKTYPE_MINING_2:
        case LOCKTYPE_ELUSIVE_MINING:
        case LOCKTYPE_CLASSIC_MINING:
            return true;
        default:
            return false;
    }
}

// The herbalism/mining lock case of the node this player has the skill for (same test as Spell::CanOpenLock)
bool GetGatherInfo(GameObject const* go, Player const* player, SkillType& skillId, uint32& reqSkill)
{
    uint32 lockId = go->GetGOInfo()->GetLockId();
    if (!lockId)
        return false;

    LockEntry const* lock = sLockStore.LookupEntry(lockId);
    if (!lock)
        return false;

    for (std::size_t i = 0; i < MAX_LOCK_CASE; ++i)
    {
        if (lock->Type[i] != LOCK_KEY_SKILL || !IsGatherLockType(lock->Index[i]))
            continue;

        SkillType skill = SkillByLockType(LockType(lock->Index[i]));
        if (skill == SKILL_NONE)
            continue;

        if (player->GetSkillValue(skill) < lock->Skill[i])
            continue;

        skillId = skill;
        reqSkill = lock->Skill[i];
        return true;
    }

    return false;
}

bool IsGatherableNode(GameObject const* go, Player const* player)
{
    if (go->GetGoType() != GAMEOBJECT_TYPE_CHEST)
        return false;

    if (!go->isSpawned() || go->getLootState() != GO_READY)
        return false;

    if (go->HasFlag(GameObjectFlags(GO_FLAG_IN_USE | GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND)))
        return false;

    SkillType skillId = SKILL_NONE;
    uint32 reqSkill = 0;
    if (!GetGatherInfo(go, player, skillId, reqSkill))
        return false;

    // herbs and ore have their own range (AutoGather.HerbRange / AutoGather.MiningRange)
    float range = NodeRangeForSkill(skillId);
    return range > 0.0f && player->IsWithinDist(go, range, false);
}

struct GatherableNodeInRange
{
    Player const* player;

    bool operator()(GameObject const* go) const { return IsGatherableNode(go, player); }
};

// WorldSession::DoLootRelease only finishes a gameobject (despawn for respawn, or reopen a multi-open vein) when the player is
// within the node's own interaction distance (go->IsWithinDistInMap(player), about 5 yd from the model). Auto gather reaches
// further (AutoGather.LootRange), so from farther away the loot was taken but the node stayed GO_ACTIVATED with empty loot
// until someone opened it by hand ("no loot", then despawn). Do the same node steps DoLootRelease does, without the range test.
void FinishEmptiedNode(Player* player, GameObject* go)
{
    // DoLootRelease already did it (in range): the node is GO_JUST_DEACTIVATED, or GO_READY again for a reopened vein
    if (go->getLootState() != GO_ACTIVATED)
        return;

    // someone else's personal loot on this node is still there: leave it, as DoLootRelease does
    if (!go->IsFullyLooted())
        return;

    // Classic 1.60: mining veins can be looted several times before they despawn
    if (go->TryReopenChest())
        return;

    go->SetLootState(GO_JUST_DEACTIVATED);
    go->OnLootRelease(player);
}

bool AutoGatherNode(Player* player, GameObject* go)
{
    if (!IsGatherableNode(go, player) || !go->IsLootAllowedFor(player))
        return false;

    SkillType skillId = SKILL_NONE;
    uint32 reqSkill = 0;
    if (!GetGatherInfo(go, player, skillId, reqSkill))
        return false;

    // What Spell::EffectOpenLock does once the gathering cast lands: open the node (fills its loot, sends the loot window)...
    go->Use(player, true);

    // ...and one skill gain per player until the node respawns
    if (uint32 pureSkillValue = player->GetPureSkillValue(skillId))
    {
        if (!go->IsInSkillupList(player->GetGUID()))
        {
            player->UpdateGatherSkill(skillId, pureSkillValue, reqSkill, 1, go);
            go->AddToSkillupList(player->GetGUID());
        }
    }

    Loot* loot = go->GetLootForPlayer(player);
    if (!loot)
        return true;

    // Bags instead of the loot window. If something does not fit (or there is money), the window Use() opened stays up.
    loot->AutoStore(player, NULL_BAG, NULL_SLOT);
    if (loot->isLooted())
    {
        player->GetSession()->DoLootRelease(loot); // closes the window; despawns the node or reopens a multi-open vein. May free loot.
        FinishEmptiedNode(player, go);
    }

    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// Corpses
// ---------------------------------------------------------------------------------------------------------------------

// Same conditions as the SPELL_EFFECT_SKINNING case of Spell::CheckCast, plus "has the profession"
bool IsSkinnableCorpse(Creature const* creature, Player const* player, float range)
{
    if (creature->IsAlive() || !creature->HasUnitFlag(UNIT_FLAG_SKINNABLE))
        return false;

    CreatureDifficulty const* difficulty = creature->GetCreatureDifficulty();
    if (!difficulty || !difficulty->SkinLootID)
        return false;

    if (!player->GetSkillValue(difficulty->GetRequiredLootSkill()))
        return false;

    if (!player->IsWithinDist(creature, range, false))
        return false;

    // normal loot first; and not skinned by this player already
    Loot const* loot = creature->GetLootForPlayer(player);
    if (loot && (!loot->isLooted() || loot->loot_type == LOOT_SKINNING))
        return false;

    return true;
}

struct SkinnableCorpseInRange
{
    Player const* player;
    float range;

    bool operator()(Creature const* creature) const { return IsSkinnableCorpse(creature, player, range); }
};

// The skill a corpse of this level is "red" at; copied from Spell::EffectSkinning
int32 SkinningReqValue(int32 targetLevel)
{
    if (targetLevel <= 10)
        return 1;
    if (targetLevel < 20)
        return (targetLevel - 10) * 10;
    if (targetLevel <= 73)
        return targetLevel * 5;
    if (targetLevel < 80)
        return targetLevel * 10 - 365;
    if (targetLevel <= 84)
        return targetLevel * 5 + 35;
    if (targetLevel <= 87)
        return targetLevel * 15 - 805;
    if (targetLevel <= 92)
        return (targetLevel - 62) * 20;
    if (targetLevel <= 104)
        return targetLevel * 5 + 175;
    if (targetLevel <= 107)
        return targetLevel * 15 - 905;
    if (targetLevel <= 112)
        return (targetLevel - 72) * 20;
    if (targetLevel <= 122)
        return (targetLevel - 32) * 10;
    return 900;
}

bool AutoSkinCreature(Player* player, Creature* creature)
{
    if (!IsSkinnableCorpse(creature, player, cfg.SkinningRange))
        return false;

    CreatureDifficulty const* difficulty = creature->GetCreatureDifficulty();
    uint32 skill = difficulty->GetRequiredLootSkill();
    int32 targetLevel = creature->GetLevelForTarget(player);

    // Spell::EffectSkinning, without the SendLoot
    creature->SetUnitFlag3(UNIT_FLAG3_ALREADY_SKINNED);
    creature->SetDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
    Loot* loot = new Loot(creature->GetMap(), creature->GetGUID(), LOOT_SKINNING, nullptr);
    creature->m_personalLoot[player->GetGUID()].reset(loot);
    loot->FillLoot(difficulty->SkinLootID, LootTemplates_Skinning, player, true);

    if (skill == SKILL_SKINNING)
    {
        ContentTuningEntry const* contentTuning = sContentTuningStore.LookupEntry(creature->GetContentTuning());
        if (uint32 skinningSkill = player->GetProfessionSkillForExp(skill, contentTuning ? contentTuning->ExpansionID : 0))
            if (uint32 pureSkillValue = player->GetPureSkillValue(skinningSkill))
                player->UpdateGatherSkill(skinningSkill, pureSkillValue, SkinningReqValue(targetLevel), creature->IsElite() ? 2 : 1);
    }

    loot->AutoStore(player, NULL_BAG, NULL_SLOT);
    if (loot->isLooted())
        player->GetSession()->DoLootRelease(loot);  // starts the corpse decay, as closing the skinning window does
    else
        player->SendLoot(*loot);                    // bags full: show what is left

    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// Scan
// ---------------------------------------------------------------------------------------------------------------------

void ScanPlayer(Player* player)
{
    if (!player->IsInWorld() || player->IsBeingTeleported() || !player->IsAlive())
        return;

    if (!cfg.IncludeBots && player->GetSession()->IsBot())
        return;

    if (!cfg.AllowInCombat && player->IsInCombat())
        return;

    if (!cfg.AllowWhileMounted && player->IsMounted())
        return;

    if (player->IsFlying() || player->IsInFlight() || player->GetVehicle())
        return;

    if (player->IsNonMeleeSpellCast(false))
        return;

    if (player->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_CONFUSED | UNIT_STATE_FLEEING))
        return;

    // a loot window is open: leave it alone (also covers the "bags full" window this module left up)
    if (!player->GetLootGUID().IsEmpty())
        return;

    bool hasHerbalism = player->GetSkillValue(SKILL_HERBALISM) > 0;
    bool hasMining    = player->GetSkillValue(SKILL_MINING) > 0;
    bool hasSkinning  = player->GetSkillValue(SKILL_SKINNING) > 0;
    if (!hasHerbalism && !hasMining && !hasSkinning)
        return;

    if (cfg.Nodes && (hasHerbalism || hasMining) && cfg.NodeSearchRange() > 0.0f)
    {
        std::vector<GameObject*> nodes;
        GatherableNodeInRange check{ player };
        Trinity::GameObjectListSearcher searcher(player, nodes, check);
        Cell::VisitAllObjects(player, searcher, cfg.NodeSearchRange());

        for (GameObject* go : nodes)
            if (AutoGatherNode(player, go))
                return;                             // one thing per scan
    }

    // some corpses are "skinned" with herbalism or mining, so any gathering skill gets here
    if (cfg.Skinning && cfg.SkinningRange > 0.0f)
    {
        std::vector<Creature*> corpses;
        SkinnableCorpseInRange check{ player, cfg.SkinningRange };
        Trinity::CreatureListSearcher searcher(player, corpses, check);
        Cell::VisitAllObjects(player, searcher, cfg.SkinningRange);

        for (Creature* creature : corpses)
            if (AutoSkinCreature(player, creature))
                return;
    }
}

class auto_gather_world : public WorldScript
{
public:
    auto_gather_world() : WorldScript("auto_gather_world") { }

    void OnConfigLoad(bool /*reload*/) override { cfg.Load(); }

    void OnWorldInitialized() override
    {
        cfg.Load();
        TC_LOG_INFO("server.loading", "[startup] AutoGather module: {} (herbs {} yd, mining {} yd, skinning {} yd, every {} ms)",
            cfg.Enable ? "on" : "off", cfg.HerbRange, cfg.MiningRange, cfg.SkinningRange, cfg.ScanIntervalMs);
    }

    // World thread, before the maps update: nothing else is touching map objects now
    void OnBeforeMapsUpdate(uint32 diff) override
    {
        if (!cfg.Enable)
            return;

        _timer += diff;
        if (_timer < cfg.ScanIntervalMs)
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

class auto_gather_player : public PlayerScript
{
public:
    auto_gather_player() : PlayerScript("auto_gather_player") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!cfg.Enable || !cfg.Announce || player->GetSession()->IsBot())
            return;

        ChatHandler(player->GetSession()).SendSysMessage(
            "|cff00ff00[Auto-Gather]|r Module active. Gathering nodes and skinnable creatures nearby are collected automatically.");
    }
};
}

void AddSC_auto_gather()
{
    new auto_gather_world();
    new auto_gather_player();
}
