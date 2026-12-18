/*
 * Solocraft - port of AzerothCore's mod-solocraft to the Forever module framework.
 *
 * Inside a dungeon or raid every player gets a stat (and spell power) bonus based on how many members of their group
 * are inside the same instance:
 *
 *     multiplier = instance size x class weight / group members inside   (never below 1)
 *
 * Solo in a 5-man gives x5 primary stats, two players x2.5 each, a full group nothing.
 *
 * Differences from the AzerothCore original:
 *  - no custom spell 150000 (spell_dbc does not exist here and a new spell would need client hotfixes). The bonus is a
 *    flat amount added to each primary stat (TOTAL_VALUE, the same slot gear uses) and removed by exactly that amount.
 *    A %-stat modifier would be wiped whenever any SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE aura (Blessing of Kings, ...)
 *    is applied or removed, because the core recomputes that slot from auras only.
 *  - no database table: state lives in memory (stats are not saved, so nothing has to survive a restart).
 *  - instance size comes from the map's MapDifficulty (SoD 10/20-man raids work on their own), with config overrides.
 *  - the bonus follows the group live: a world-thread check every Solocraft.TickMs re-scales players when someone
 *    enters, leaves, joins or leaves the group, and removes it outside instances. No "debuff" for over-full groups:
 *    the multiplier simply drops to 1.
 *  - a full group gets no bonus (the original gave a full 5-man group +100% stats).
 *  - XP balancing as in the original: XP x (1.04 / multiplier - 0.02), clamped to 0..1.
 */

#include "Chat.h"
#include "Config.h"
#include "DB2Stores.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "StringConvert.h"
#include "Unit.h"
#include "Util.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <string>
#include <cmath>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
struct SolocraftConfig
{
    bool   Enable            = true;
    bool   Announce          = true;
    float  StatsMult         = 100.0f;
    float  SpellMult         = 1.0f;
    uint32 DungeonSize       = 5;
    uint32 RaidSize          = 40;
    uint32 MaxLevelDiff      = 10;
    uint32 DefaultLevel      = 60;
    bool   XPBalance         = true;
    bool   FullHealthOnEntry = true;
    uint32 TickMs            = 1000;
    std::unordered_map<uint32, uint32> MapSize;
    std::unordered_set<uint32> Excluded;
    std::unordered_map<uint8, uint32> ClassWeight;

    static std::vector<std::string> SplitList(std::string const& text)
    {
        std::vector<std::string> out;
        for (std::string_view token : Trinity::Tokenize(text, ',', false))
        {
            while (!token.empty() && (token.front() == ' ' || token.front() == '"'))
                token.remove_prefix(1);
            while (!token.empty() && (token.back() == ' ' || token.back() == '"'))
                token.remove_suffix(1);
            if (!token.empty())
                out.emplace_back(token);
        }
        return out;
    }

    void Load()
    {
        Enable            = sConfigMgr->GetBoolDefault("Solocraft.Enable", true, true);
        Announce          = sConfigMgr->GetBoolDefault("Solocraft.Announce", true, true);
        StatsMult         = std::max(sConfigMgr->GetFloatDefault("Solocraft.Stats.Mult", 100.0f, true), 0.0f);
        SpellMult         = std::max(sConfigMgr->GetFloatDefault("Solocraft.Spellpower.Mult", 1.0f, true), 0.0f);
        DungeonSize       = uint32(std::max(sConfigMgr->GetIntDefault("Solocraft.Dungeon", 5, true), 1));
        RaidSize          = uint32(std::max(sConfigMgr->GetIntDefault("Solocraft.Raid", 40, true), 1));
        MaxLevelDiff      = uint32(std::max(sConfigMgr->GetIntDefault("Solocraft.Max.Level.Diff", 10, true), 0));
        DefaultLevel      = uint32(std::max(sConfigMgr->GetIntDefault("Solocraft.Dungeon.Level", 60, true), 1));
        XPBalance         = sConfigMgr->GetBoolDefault("Solocraft.XPBal.Enabled", true, true);
        FullHealthOnEntry = sConfigMgr->GetBoolDefault("Solocraft.FullHealthOnEntry", true, true);
        TickMs            = uint32(std::max(sConfigMgr->GetIntDefault("Solocraft.TickMs", 1000, true), 100));

        MapSize.clear();
        std::vector<std::string> const mapSizes = SplitList(sConfigMgr->GetStringDefault("Solocraft.MapSize", "", true));
        for (std::string_view entry : mapSizes)
        {
            std::size_t colon = entry.find(':');
            if (colon == std::string_view::npos)
                continue;
            Optional<uint32> mapId = Trinity::StringTo<uint32>(entry.substr(0, colon));
            Optional<uint32> size = Trinity::StringTo<uint32>(entry.substr(colon + 1));
            if (mapId && size && *size > 0)
                MapSize[*mapId] = *size;
        }

        Excluded.clear();
        std::vector<std::string> const excluded = SplitList(sConfigMgr->GetStringDefault("Solocraft.Instance.Excluded", "", true));
        for (std::string_view entry : excluded)
            if (Optional<uint32> mapId = Trinity::StringTo<uint32>(entry))
                Excluded.insert(*mapId);

        auto weight = [](char const* name)
        {
            return uint32(std::clamp(sConfigMgr->GetIntDefault(name, 100, true), 0, 100));
        };
        ClassWeight =
        {
            { CLASS_WARRIOR, weight("Solocraft.WARRIOR") },
            { CLASS_PALADIN, weight("Solocraft.PALADIN") },
            { CLASS_HUNTER,  weight("Solocraft.HUNTER")  },
            { CLASS_ROGUE,   weight("Solocraft.ROGUE")   },
            { CLASS_PRIEST,  weight("Solocraft.PRIEST")  },
            { CLASS_SHAMAN,  weight("Solocraft.SHAMAN")  },
            { CLASS_MAGE,    weight("Solocraft.MAGE")    },
            { CLASS_WARLOCK, weight("Solocraft.WARLOCK") },
            { CLASS_DRUID,   weight("Solocraft.DRUID")   },
        };
    }
};

SolocraftConfig cfg;

// Instance level (classic maps, from the original module). Others use Solocraft.Dungeon.Level.
std::unordered_map<uint32, uint32> const DungeonLevels =
{
    { 33, 15 },  // Shadowfang Keep
    { 34, 22 },  // Stormwind Stockade
    { 36, 18 },  // Deadmines
    { 43, 17 },  // Wailing Caverns
    { 47, 30 },  // Razorfen Kraul
    { 48, 20 },  // Blackfathom Deeps
    { 70, 40 },  // Uldaman
    { 90, 24 },  // Gnomeregan
    { 109, 50 }, // Sunken Temple
    { 129, 40 }, // Razorfen Downs
    { 189, 35 }, // Scarlet Monastery
    { 209, 44 }, // Zul'Farrak
    { 229, 55 }, // Blackrock Spire
    { 230, 50 }, // Blackrock Depths
    { 249, 60 }, // Onyxia's Lair
    { 289, 55 }, // Scholomance
    { 309, 60 }, // Zul'Gurub
    { 329, 55 }, // Stratholme
    { 349, 48 }, // Maraudon
    { 389, 15 }, // Ragefire Chasm
    { 409, 60 }, // Molten Core
    { 429, 48 }, // Dire Maul
    { 469, 60 }, // Blackwing Lair
    { 509, 60 }, // Ruins of Ahn'Qiraj
    { 531, 60 }, // Temple of Ahn'Qiraj
    { 533, 60 }, // Naxxramas
};

// What this module has added to one player. Only touched in the world thread (tick, login, logout), except the XP
// hook, which reads xpMod from a map thread - hence the mutex.
struct PlayerState
{
    uint32 mapId = 0;
    uint32 instanceId = 0;
    float  mult = 1.0f;
    std::array<int32, MAX_STATS> stat = { };
    int32  spellPower = 0;
    float  xpMod = 1.0f;
};

std::unordered_map<ObjectGuid, PlayerState> states;
std::mutex statesLock;

bool IsBot(Player const* player)
{
    return player->GetSession() && player->GetSession()->IsBot();
}

uint32 InstanceSize(Map const* map)
{
    auto itr = cfg.MapSize.find(map->GetId());
    if (itr != cfg.MapSize.end())
        return itr->second;

    if (MapDifficultyEntry const* difficulty = map->GetMapDifficulty())
        if (difficulty->MaxPlayers > 0)
            return uint32(difficulty->MaxPlayers);

    return map->IsRaid() ? cfg.RaidSize : cfg.DungeonSize;
}

uint32 InstanceLevel(Map const* map)
{
    auto itr = DungeonLevels.find(map->GetId());
    return itr != DungeonLevels.end() ? itr->second : cfg.DefaultLevel;
}

// Group members (bots included) in this very instance; at least 1 (the player).
uint32 MembersInside(Player* player, Map const* map)
{
    Group const* group = player->GetGroup();
    if (!group)
        return 1;

    uint32 count = 0;
    for (Group::MemberSlot const& slot : group->GetMemberSlots())
        if (Player* member = ObjectAccessor::GetPlayer(map, slot.guid))
            if (member->IsInWorld())
                ++count;

    return std::max<uint32>(count, 1);
}

bool UsesSpellPower(Player const* player)
{
    return player->GetPowerType() == POWER_MANA || player->GetClass() == CLASS_DRUID;
}

void RemoveBonus(Player* player, PlayerState& state)
{
    for (uint8 i = STAT_STRENGTH; i < MAX_STATS; ++i)
    {
        if (state.stat[i])
            player->HandleStatFlatModifier(UnitMods(UNIT_MOD_STAT_START + i), TOTAL_VALUE, float(state.stat[i]), false);
        state.stat[i] = 0;
    }

    if (state.spellPower)
        player->ApplySpellPowerBonus(state.spellPower, false);
    state.spellPower = 0;
    state.mult = 1.0f;
    state.xpMod = 1.0f;
}

void ApplyBonus(Player* player, PlayerState& state, float mult, bool firstEntry)
{
    float healthPct = player->GetHealthPct();

    float extra = (mult - 1.0f) * cfg.StatsMult / 100.0f;
    for (uint8 i = STAT_STRENGTH; i < MAX_STATS; ++i)
    {
        int32 amount = int32(std::lround(player->GetStat(Stats(i)) * extra));
        if (amount > 0)
        {
            player->HandleStatFlatModifier(UnitMods(UNIT_MOD_STAT_START + i), TOTAL_VALUE, float(amount), true);
            state.stat[i] = amount;
        }
    }

    if (cfg.SpellMult > 0.0f && UsesSpellPower(player))
    {
        int32 gear = std::max({ int32(player->GetBaseSpellPowerBonus()), player->GetClassicSpellDamageDoneBonus(),
            player->GetClassicSpellHealingDoneBonus() });
        int32 amount = int32(std::lround(gear * (mult - 1.0f) * cfg.SpellMult));
        if (amount > 0)
        {
            player->ApplySpellPowerBonus(amount, true);
            state.spellPower = amount;
        }
    }

    state.mult = mult;
    state.xpMod = cfg.XPBalance ? std::clamp(std::round((1.04f / mult - 0.02f) * 100.0f) / 100.0f, 0.0f, 1.0f) : 1.0f;

    if (!player->IsAlive())
        return;

    if (firstEntry && cfg.FullHealthOnEntry)
    {
        player->SetFullHealth();
        if (player->GetMaxPower(POWER_MANA) > 0)
            player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));
    }
    else
        player->SetHealth(std::max<uint64>(CalculatePct(player->GetMaxHealth(), healthPct), 1));
}

void Announce(Player* player, Map const* map, PlayerState const& state, uint32 size, uint32 inside, bool overLevel)
{
    if (!cfg.Announce || IsBot(player))
        return;

    ChatHandler handler(player->GetSession());
    if (overLevel)
        handler.PSendSysMessage("|cffFF0000[Solocraft]|r |cffFF8000%s: no bonus, your level is above %u for this instance.|r",
            map->GetMapName(), InstanceLevel(map) + cfg.MaxLevelDiff);
    else if (state.mult > 1.0f)
        handler.PSendSysMessage("|cffFF0000[Solocraft]|r |cffFF8000%s (%u-player, %u inside): stats x%.2f, spell power +%d, XP %u%%.|r",
            map->GetMapName(), size, inside, 1.0f + (state.mult - 1.0f) * cfg.StatsMult / 100.0f, state.spellPower,
            uint32(std::lround(state.xpMod * 100.0f)));
    else
        handler.PSendSysMessage("|cffFF0000[Solocraft]|r |cffFF8000%s (%u-player, %u inside): full group, no bonus.|r",
            map->GetMapName(), size, inside);
}

// World thread: brings one player's bonus in line with where they are and who is with them.
void UpdatePlayer(Player* player)
{
    if (!player->IsInWorld() || player->IsBeingTeleported())
        return;

    Map* map = player->GetMap();
    bool scaled = cfg.Enable && map && map->IsDungeon() && !cfg.Excluded.count(map->GetId());

    std::lock_guard<std::mutex> lock(statesLock);
    auto itr = states.find(player->GetGUID());

    if (!scaled)
    {
        if (itr != states.end())
        {
            RemoveBonus(player, itr->second);
            states.erase(itr);
        }
        return;
    }

    uint32 size = InstanceSize(map);
    uint32 inside = MembersInside(player, map);
    bool overLevel = player->GetLevel() > InstanceLevel(map) + cfg.MaxLevelDiff;

    float mult = 1.0f;
    if (!overLevel)
    {
        auto weight = cfg.ClassWeight.find(player->GetClass());
        float classPct = weight != cfg.ClassWeight.end() ? float(weight->second) : 100.0f;
        mult = std::max(1.0f, std::round(float(size) * classPct / 100.0f / float(inside) * 100.0f) / 100.0f);
    }

    bool firstEntry = itr == states.end() || itr->second.mapId != map->GetId() || itr->second.instanceId != map->GetInstanceId();
    if (!firstEntry && std::fabs(itr->second.mult - mult) < 0.001f)
        return;

    PlayerState& state = states[player->GetGUID()];
    RemoveBonus(player, state);
    state.mapId = map->GetId();
    state.instanceId = map->GetInstanceId();
    if (mult > 1.0f)
        ApplyBonus(player, state, mult, firstEntry);

    Announce(player, map, state, size, inside, overLevel);
}

class solocraft_world : public WorldScript
{
public:
    solocraft_world() : WorldScript("solocraft_world") { }

    void OnConfigLoad(bool /*reload*/) override { cfg.Load(); }

    void OnWorldInitialized() override
    {
        cfg.Load();
        TC_LOG_INFO("server.loading", "[startup] Solocraft module: {} (stats {}%, spell power x{}, XP balance {})",
            cfg.Enable ? "on" : "off", cfg.StatsMult, cfg.SpellMult, cfg.XPBalance ? "on" : "off");
    }

    // World thread, before the maps update: nothing else is touching map objects now
    void OnBeforeMapsUpdate(uint32 diff) override
    {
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
            UpdatePlayer(player);
    }

private:
    uint32 _timer = 0;
    std::vector<Player*> _players;
};

class solocraft_player : public PlayerScript
{
public:
    solocraft_player() : PlayerScript("solocraft_player") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (cfg.Enable && cfg.Announce && !IsBot(player))
            ChatHandler(player->GetSession()).SendSysMessage(
                "This server is running the |cff4CFF00Solocraft|r module: dungeon and raid stats scale with your group size.");
    }

    void OnLogout(Player* player) override
    {
        // The bonus lives only on this Player object (stats are not saved), so just forget it.
        std::lock_guard<std::mutex> lock(statesLock);
        states.erase(player->GetGUID());
    }

    void OnGiveXP(Player* player, uint32& amount, Unit* /*victim*/) override
    {
        if (!cfg.Enable || !cfg.XPBalance)
            return;

        std::lock_guard<std::mutex> lock(statesLock);
        auto itr = states.find(player->GetGUID());
        if (itr != states.end() && itr->second.mult > 1.0f)
            amount = uint32(amount * itr->second.xpMod);
    }
};
}

void AddSC_solocraft()
{
    new solocraft_world();
    new solocraft_player();
}
