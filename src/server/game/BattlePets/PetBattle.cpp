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

#include "PetBattle.h"
#include "AchievementMgr.h"
#include "BaseEntity.h"
#include "BattlePetMgr.h"
#include "BattlePetPackets.h"
#include "ChatPackets.h"
#include "Common.h"
#include "Creature.h"
#include "DB2LoadInfo.h"
#include "DB2Store.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "GossipDef.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "Random.h"
#include "SceneObject.h"
#include "TemporarySummon.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace PetBattles
{
static constexpr uint32 SPELL_REVIVE_BATTLE_PETS = 133994;

struct TrainerPetLink { uint32 TrainerEntry; uint32 SpeciesID; };
static constexpr TrainerPetLink TrainerPetLinks[] = {
    { 66819, 980 },
    { 66819, 981 },
    { 66819, 982 },
    { 85519, 1475 },
    { 85519, 1476 },
    { 85519, 1477 },
    { 66815, 983 },
    { 66815, 984 },
    { 66815, 985 },
    { 66822, 986 },
    { 66822, 987 },
    { 66822, 988 },
    { 66824, 989 },
    { 66824, 990 },
    { 66824, 991 },
    { 66741, 1010 },
    { 66741, 1011 },
    { 66741, 1012 },
    { 87123, 1557 },
    { 87123, 1558 },
    { 87123, 1559 },
    { 83837, 1424 },
    { 83837, 1444 },
    { 83837, 1443 },
    { 66557, 962 },
    { 66557, 963 },
    { 66557, 964 },
    { 66734, 995 },
    { 66734, 996 },
    { 66734, 997 },
    { 66636, 968 },
    { 66636, 969 },
    { 66636, 970 },
    { 87125, 1562 },
    { 87125, 1561 },
    { 87125, 1560 },
    { 66442, 921 },
    { 66442, 922 },
    { 66442, 923 },
    { 66466, 927 },
    { 66466, 928 },
    { 66466, 929 },
    { 66635, 965 },
    { 66635, 966 },
    { 66635, 967 },
    { 66550, 950 },
    { 66550, 951 },
    { 66550, 952 },
    { 66675, 977 },
    { 66675, 978 },
    { 66675, 979 },
    { 64330, 873 },
    { 64330, 872 },
    { 66738, 1001 },
    { 66738, 1002 },
    { 66738, 1003 },
    { 68464, 1136 },
    { 68464, 1135 },
    { 68464, 1140 },
    { 87110, 1556 },
    { 87110, 1554 },
    { 87110, 1555 },
    { 66639, 974 },
    { 66639, 975 },
    { 66639, 976 },
    { 66638, 971 },
    { 66638, 972 },
    { 66638, 973 },
    { 87124, 1549 },
    { 87124, 1548 },
    { 87124, 1547 },
    { 66515, 937 },
    { 66515, 938 },
    { 66515, 939 },
    { 66553, 959 },
    { 66553, 960 },
    { 66553, 961 },
    { 66739, 1007 },
    { 66739, 1008 },
    { 66739, 1009 },
    { 66522, 947 },
    { 66522, 948 },
    { 66522, 949 },
    { 66730, 992 },
    { 66730, 993 },
    { 66730, 994 },
    { 66352, 904 },
    { 66352, 905 },
    { 66352, 906 },
    { 66126, 889 },
    { 66126, 890 },
    { 66512, 934 },
    { 66512, 935 },
    { 66512, 936 },
    { 66412, 924 },
    { 66412, 925 },
    { 66412, 926 },
    { 67370, 1066 },
    { 67370, 1067 },
    { 67370, 1065 },
    { 66551, 953 },
    { 66551, 954 },
    { 66551, 955 },
    { 66518, 941 },
    { 66518, 942 },
    { 66518, 943 },
    { 68463, 1130 },
    { 68463, 1131 },
    { 68463, 1139 },
    { 66372, 900 },
    { 66372, 901 },
    { 66372, 902 },
    { 65651, 877 },
    { 65651, 878 },
    { 65651, 879 },
    { 66552, 956 },
    { 66552, 957 },
    { 66552, 958 },
    { 87122, 1553 },
    { 87122, 1552 },
    { 87122, 1550 },
    { 68462, 1132 },
    { 68462, 1133 },
    { 68462, 1138 },
    { 65656, 886 },
    { 65656, 887 },
    { 65656, 888 },
    { 63194, 885 },
    { 63194, 883 },
    { 63194, 884 },
    { 66520, 944 },
    { 66520, 945 },
    { 66520, 946 },
    { 66478, 931 },
    { 66478, 932 },
    { 66478, 933 },
    { 66452, 915 },
    { 66452, 916 },
    { 66452, 917 },
    { 66436, 911 },
    { 66436, 912 },
    { 66436, 913 },
    { 65648, 874 },
    { 65648, 875 },
    { 65648, 876 },
    { 68465, 1134 },
    { 68465, 1137 },
    { 68465, 1141 },
    { 66135, 891 },
    { 66135, 892 },
    { 66135, 893 },
    { 66422, 907 },
    { 66422, 908 },
    { 66422, 909 },
    { 66136, 894 },
    { 66136, 895 },
    { 66136, 896 },
    { 66733, 998 },
    { 66733, 999 },
    { 66733, 1000 },
    { 66918, 1004 },
    { 66918, 1005 },
    { 66918, 1006 },
    { 66137, 897 },
    { 66137, 898 },
    { 66137, 899 },
    { 65655, 880 },
    { 65655, 881 },
    { 65655, 882 },
    { 140315, 2205 },
    { 140315, 2203 },
    { 140315, 2204 },
};
static std::unordered_map<uint32, std::vector<uint32>> TrainerSpecies;
static void LoadTrainerSpecies()
{
    TrainerSpecies.clear();
    for (TrainerPetLink const& link : TrainerPetLinks)
        if (BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(link.SpeciesID))
            TrainerSpecies[link.TrainerEntry].push_back(species->ID);
}

bool IsTrainerChallenge(uint32 creatureEntry, uint32 menuId, GossipMenuItem const& option)
{
    // Darkmoon Faire: Jeremy Feasel and Christoph VonFeasel
    if (creatureEntry == 67370 || creatureEntry == 85519)
        return true;

    if (GossipMenuItemsAddon const* addon = sObjectMgr->GetGossipMenuItemAddon(menuId, option.OrderIndex))
        if (addon->DefaultAction == GossipOptionDefaultAction::GossipBeginsPetBattle)
            return true;

    static constexpr uint32 TrainerMenus[] =
    {
        14660, 14812, 14814, 14946, 14949, 14984, 14987, 15019, 15020, 15023, 15024, 15025,
        15028, 15029, 15035, 15045, 15047, 15050, 15068, 15090, 15172, 15328, 15329, 16967
    };

    if (std::ranges::find(TrainerMenus, menuId) == std::ranges::end(TrainerMenus))
        return false;

    return TrainerSpecies.contains(creatureEntry)
        || option.OptionText.find("pet battle") != std::string::npos
        || option.OptionText.find("pet fight") != std::string::npos
        || option.OptionText.find("combat de mascottes") != std::string::npos;
}

void HealPets(Player* player)
{
    static constexpr std::pair<uint32, uint32> QuestCredits[] =
    {
        { 31309, 64320 }, { 31549, 65020 }, { 31553, 65041 }, { 31568, 65179 },
        { 31572, 65180 }, { 31574, 65184 }, { 31577, 65193 }, { 31580, 65198 },
        { 31583, 65199 }, { 31586, 65200 }, { 31589, 65212 }, { 31592, 65214 }
    };

    player->CastSpell(player, SPELL_REVIVE_BATTLE_PETS, TRIGGERED_IGNORE_CAST_TIME);
    for (auto const& [questId, creditEntry] : QuestCredits)
        if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(creditEntry);
}

namespace
{
struct ActiveAbility { uint32 ID = 0; int8 Index = 0; uint8 Pboid = 0; uint16 Cooldown = 0; };
struct SpeciesAbility { uint32 ID = 0; uint16 AbilityID = 0; uint8 RequiredLevel = 1; uint8 Slot = 0; };
struct SpeciesAbilityRow { uint32 ID; uint16 BattlePetAbilityID; uint8 RequiredLevel; uint8 SlotEnum; uint32 BattlePetSpeciesID; };
#pragma pack(push, 1)
struct AbilityTurnRow { uint32 ID; uint16 BattlePetAbilityID; uint8 OrderIndex; uint8 TurnTypeEnum; uint8 EventTypeEnum; uint16 BattlePetVisualID; };
struct AbilityEffectRow { uint32 ID; uint16 BattlePetAbilityTurnID; uint8 OrderIndex; uint16 BattlePetEffectPropertiesID; uint16 AuraBattlePetAbilityID; uint16 BattlePetVisualID; int16 Param[6]; };
struct TypeModifierRow { uint32 ID; int32 Unknown; int8 AttackerType; int8 DefenderType; float Modifier; };
#pragma pack(pop)
static constexpr DB2FieldMeta AbilityTurnFields[6] =
{
    { false, FT_INT, "ID" }, { false, FT_SHORT, "BattlePetAbilityID" },
    { false, FT_BYTE, "OrderIndex" }, { false, FT_BYTE, "TurnTypeEnum" },
    { false, FT_BYTE, "EventTypeEnum" }, { false, FT_SHORT, "BattlePetVisualID" }
};
static constexpr DB2LoadInfo AbilityTurnLoadInfo{ AbilityTurnFields, 6, &BattlePetAbilityTurnMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
static constexpr DB2FieldMeta AbilityEffectFields[12] =
{
    { false, FT_INT, "ID" }, { false, FT_SHORT, "BattlePetAbilityTurnID" }, { false, FT_BYTE, "OrderIndex" },
    { false, FT_SHORT, "BattlePetEffectPropertiesID" }, { false, FT_SHORT, "AuraBattlePetAbilityID" }, { false, FT_SHORT, "BattlePetVisualID" },
    { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" },
    { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }
};
static constexpr DB2LoadInfo AbilityEffectLoadInfo{ AbilityEffectFields, 12, &BattlePetAbilityEffectMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
static constexpr DB2FieldMeta TypeModifierFields[5] =
{
    { false, FT_INT, "ID" }, { true, FT_INT, "Unknown" }, { true, FT_BYTE, "AttackerType" },
    { true, FT_BYTE, "DefenderType" }, { false, FT_FLOAT, "Modifier" }
};
static constexpr DB2LoadInfo TypeModifierLoadInfo{ TypeModifierFields, 5, &BattlePetTypeModifierMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
static constexpr size_t MAX_PET_FAMILIES = 10;
static std::array<std::array<float, MAX_PET_FAMILIES>, MAX_PET_FAMILIES> FamilyModifiers = []
{
    std::array<std::array<float, MAX_PET_FAMILIES>, MAX_PET_FAMILIES> neutral;
    for (auto& row : neutral) row.fill(1.0f);
    return neutral;
}();
std::vector<AbilityTurnRow> AbilityTurns;
std::vector<AbilityEffectRow> AbilityEffects;
static std::unordered_map<uint32, std::vector<AbilityTurnRow>> TurnsByAbility;
static std::unordered_map<uint32, std::vector<AbilityEffectRow>> EffectsByTurn;
static std::vector<AbilityTurnRow> const& TurnsForAbility(uint32 id)
{
    static std::vector<AbilityTurnRow> const empty;
    auto it = TurnsByAbility.find(id);
    return it == TurnsByAbility.end() ? empty : it->second;
}
static std::vector<AbilityEffectRow> const& EffectsForTurn(uint32 id)
{
    static std::vector<AbilityEffectRow> const empty;
    auto it = EffectsByTurn.find(id);
    return it == EffectsByTurn.end() ? empty : it->second;
}
static constexpr DB2FieldMeta SpeciesAbilityFields[5] =
{
    { false, FT_INT, "ID" },
    { false, FT_SHORT, "BattlePetAbilityID" },
    { false, FT_BYTE, "RequiredLevel" },
    { true, FT_BYTE, "SlotEnum" },
    { false, FT_INT, "BattlePetSpeciesID" }
};
static constexpr DB2LoadInfo SpeciesAbilityLoadInfo{ SpeciesAbilityFields, 5, &BattlePetSpeciesXAbilityMeta::Instance, HOTFIX_SEL_BATTLE_PET_SPECIES_STATE };
std::unordered_map<uint32, std::vector<SpeciesAbility>> SpeciesAbilities;
bool AbilitiesLoaded = false;
std::once_flag AbilitiesOnce;
bool LoadSpeciesAbilities()
{
    std::call_once(AbilitiesOnce, []()
    {
        LocaleConstant locale = sWorld->GetDefaultDbcLocale();
        if (locale >= TOTAL_LOCALES || locale == LOCALE_none)
        {
            return;
        }
        try
        {
            DB2Storage<SpeciesAbilityRow> store("BattlePetSpeciesXAbility.db2", &SpeciesAbilityLoadInfo);
            std::string path = sWorld->GetDataPath() + "dbc/" + localeNames[locale] + "/";
            store.Load(path, locale);
            DB2Storage<AbilityTurnRow> turnStore("BattlePetAbilityTurn.db2", &AbilityTurnLoadInfo);
            turnStore.Load(path, locale);
            for (AbilityTurnRow const* row : turnStore) if (row) AbilityTurns.push_back(*row);
            DB2Storage<AbilityEffectRow> effectStore("BattlePetAbilityEffect.db2", &AbilityEffectLoadInfo);
            effectStore.Load(path, locale);
            for (AbilityEffectRow const* row : effectStore) if (row) AbilityEffects.push_back(*row);
            for (auto const& row : AbilityTurns) TurnsByAbility[row.BattlePetAbilityID].push_back(row);
            for (auto const& row : AbilityEffects) EffectsByTurn[row.BattlePetAbilityTurnID].push_back(row);
            for (auto& [ability, turns] : TurnsByAbility) std::ranges::stable_sort(turns, {}, &AbilityTurnRow::OrderIndex);
            for (auto& [turn, effects] : EffectsByTurn) std::ranges::stable_sort(effects, {}, &AbilityEffectRow::OrderIndex);
            DB2Storage<TypeModifierRow> modifierStore("BattlePetTypeModifier.db2", &TypeModifierLoadInfo);
            modifierStore.Load(path, locale);
            for (TypeModifierRow const* row : modifierStore)
                if (row && row->AttackerType >= 0 && size_t(row->AttackerType) < MAX_PET_FAMILIES && row->DefenderType >= 0 && size_t(row->DefenderType) < MAX_PET_FAMILIES)
                    FamilyModifiers[row->AttackerType][row->DefenderType] = row->Modifier;
            for (SpeciesAbilityRow const* row : store)
                if (row && row->BattlePetSpeciesID && row->BattlePetAbilityID && row->SlotEnum < 3)
                    SpeciesAbilities[row->BattlePetSpeciesID].push_back({ row->ID, row->BattlePetAbilityID, row->RequiredLevel, row->SlotEnum });
            for (auto& [species, abilities] : SpeciesAbilities)
                std::ranges::sort(abilities, [](auto const& a, auto const& b) { return a.Slot != b.Slot ? a.Slot < b.Slot : a.RequiredLevel < b.RequiredLevel; });
            AbilitiesLoaded = true;
        }
        catch (std::exception const& e)
        {
            TC_LOG_ERROR("server.loading", "Pet battle abilities could not be loaded, pets will have no attacks: {}", e.what());
            SpeciesAbilities.clear();
        }
    });
    return AbilitiesLoaded;
}
std::vector<ActiveAbility> GetAbilities(uint32 species, uint16 petFlags, uint16 petLevel, uint8 pboid)
{
    std::vector<ActiveAbility> result;
    if (!AbilitiesLoaded) return result;
    auto it = SpeciesAbilities.find(species);
    if (it == SpeciesAbilities.end()) return result;
    for (uint8 slot = 0; slot < 3; ++slot)
    {
        std::vector<SpeciesAbility const*> choices;
        for (SpeciesAbility const& ability : it->second) if (ability.Slot == slot && ability.RequiredLevel <= petLevel) choices.push_back(&ability);
        if (choices.empty()) continue;
        uint8 selected = (petFlags & (uint16(0x10) << slot)) ? 1 : 0;
        if (selected >= choices.size()) selected = 0;
        result.push_back({ choices[selected]->AbilityID, int8(slot), pboid });
    }
    return result;
}
std::unordered_map<uint64, ObjectGuid> ActiveScenes;
std::unordered_map<uint64, ObjectGuid> ActiveWilds;
std::unordered_map<uint64, WorldPacket> PendingUpdates;
std::mutex UpdateMutex;
struct CombatPet
{
    ObjectGuid Guid;
    uint32 Species = 0;
    uint32 Collar = 0;
    uint32 Display = 0;
    uint16 Level = 1;
    uint16 XP = 0;
    uint32 Health = 1;
    uint32 MaxHealth = 1;
    uint32 Power = 1;
    uint32 Speed = 1;
    uint32 LastHitTaken = 0;
    uint32 NpcTeamMemberID = 0;
    uint8 Quality = 0;
    uint16 PetFlags = 0;
    uint16 Breed = 3;
    uint16 StatusFlags = 0;
    int8 Slot = 0;
    uint8 Pboid = 0;
    std::vector<ActiveAbility> Abilities;
    std::string Name;
    bool Participated = false;
    bool XpAwarded = false;
};
struct DuelState { CombatPet ally, foe; std::vector<CombatPet> playerTeam; std::vector<CombatPet> trainerTeam; ObjectGuid trainerGuid; uint8 activeSlot = 0; uint8 trainerActiveSlot = 0; int32 turn = 0; WorldPacket lastRoundReply; ObjectGuid sceneGuid; uint32 trapAbility = 0; uint8 trapFailures = 0; bool captured = false; bool finished = false; bool xpAwarded = false; bool trainerBattle = false; uint32 trainerEntry = 0; };
static std::unordered_map<uint64, DuelState> Duels;

// ---- Combat rules ----
// Values are BattlePetEffectProperties.db2 IDs; Param[1] is the accuracy of nearly all of them.
enum AbilityEffectType : uint16
{
    EFFECT_HEAL_PERCENT             = 53,
    EFFECT_DAMAGE_PERCENT           = 62,
    EFFECT_MODIFY_STATE             = 79,
    EFFECT_AURA_FROM_STATE          = 172,   // accuracy is Param[5]
    EFFECT_AURA_STATE_NO_ACCURACY   = 73,
    EFFECT_AURA_STATE_NO_ACCURACY_2 = 137,
    EFFECT_DAMAGE_LAST_HIT_TAKEN    = 197,
    EFFECT_DAMAGE_VARIANCE          = 222,
    EFFECT_DAMAGE_IF_FIRST          = 384,
    EFFECT_DAMAGE_IF_LAST           = 385
};
enum CombatEventFlags : uint32
{
    EVENT_FLAG_MISS   = 0x0002,
    EVENT_FLAG_STRONG = 0x0400,
    EVENT_FLAG_WEAK   = 0x0800,
    EVENT_FLAG_KILLED = 0x1000
};
static constexpr uint8 TURN_TYPE_TRIGGERED = 1;
static constexpr uint8 TURN_EVENT_ROUND_START = 6;
static constexpr uint32 AURA_ALWAYS_FIRST = 853;
static constexpr int32 ACCURACY_LOSS_PER_LEVEL = 2;

struct Hit { uint32 ability = 0; uint32 effect = 0, base = 0; uint16 type = 0; int16 variance = 0; int16 accuracy = 100; bool heal = false; bool aura = false; uint16 auraAbility = 0; uint8 auraDuration = 0; bool auraSelf = false; bool OnSelf() const { return heal || auraSelf; } };

static Hit LookupHit(uint32 abilityId, bool actsFirst)
{
    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
    {
        if (turn.TurnTypeEnum != 0) continue;
        for (AbilityEffectRow const& row : EffectsForTurn(turn.ID))
        {
            uint16 const type = row.BattlePetEffectPropertiesID;
            Hit hit;
            hit.ability = abilityId;
            hit.effect = row.ID;
            hit.type = type;
            hit.accuracy = row.Param[1];
            hit.heal = type == 23 || type == 32 || type == 44 || type == EFFECT_HEAL_PERCENT || type == 61 || type == 100 || type == 104 || type == 171;
            if (!hit.heal && row.AuraBattlePetAbilityID && row.Param[2] > 0 && type != EFFECT_DAMAGE_IF_FIRST && type != EFFECT_DAMAGE_IF_LAST)
            {
                hit.aura = true;
                hit.auraAbility = row.AuraBattlePetAbilityID;
                hit.auraDuration = uint8(std::min<int16>(row.Param[2], 255));
                hit.auraSelf = type == 26 || type == 28 || type == 63 || type == 72 || type == 78 || type == 80;
                if (type == EFFECT_AURA_FROM_STATE) hit.accuracy = row.Param[5];
                else if (type == EFFECT_AURA_STATE_NO_ACCURACY || type == EFFECT_AURA_STATE_NO_ACCURACY_2) hit.accuracy = 100;
                return hit;
            }
            bool const damage = type == 24 || type == 27 || type == 29 || type == 59 || type == EFFECT_DAMAGE_PERCENT || type == 65 || type == 66 || type == 96 || type == 149
                || type == 169 || type == 170 || type == 179 || type == EFFECT_DAMAGE_LAST_HIT_TAKEN || type == 204 || type == EFFECT_DAMAGE_VARIANCE || type == 226
                || (type == EFFECT_DAMAGE_IF_FIRST && actsFirst) || (type == EFFECT_DAMAGE_IF_LAST && !actsFirst);
            if (!hit.heal && !damage) continue;
            hit.base = uint32(std::max<int16>(0, row.Param[0]));
            if (type == EFFECT_DAMAGE_VARIANCE) hit.variance = std::clamp<int16>(row.Param[2], 0, 200);
            return hit;
        }
    }
    return {};
}

// "This ability always goes first" is a round-start turn that raises the caster's speed, directly or through an aura.
// Moves that only go first in some weather check the weather before that, so they are not matched.
static bool AlwaysGoesFirst(uint32 abilityId)
{
    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
    {
        if (turn.TurnTypeEnum != TURN_TYPE_TRIGGERED || turn.EventTypeEnum != TURN_EVENT_ROUND_START) continue;
        std::vector<AbilityEffectRow> const& effects = EffectsForTurn(turn.ID);
        if (effects.empty()) continue;
        AbilityEffectRow const& first = effects.front();
        if (first.AuraBattlePetAbilityID == AURA_ALWAYS_FIRST) return true;
        if (first.BattlePetEffectPropertiesID == EFFECT_MODIFY_STATE && first.Param[0] == int16(BattlePets::STATE_STAT_SPEED) && first.Param[1] > 0) return true;
    }
    return false;
}

static bool ActsFirst(CombatPet const& pet, uint32 petAbility, CombatPet const& opponent, uint32 opponentAbility)
{
    bool const priority = AlwaysGoesFirst(petAbility), opponentPriority = AlwaysGoesFirst(opponentAbility);
    if (priority != opponentPriority) return priority;
    if (pet.Speed != opponent.Speed) return pet.Speed > opponent.Speed;
    return roll_chance(50);
}

static float FamilyModifier(Hit const& hit, CombatPet const& target)
{
    // Moves defined by a share of health or of an earlier hit are not typed damage.
    if (hit.heal || hit.aura || hit.type == EFFECT_DAMAGE_PERCENT || hit.type == EFFECT_DAMAGE_LAST_HIT_TAKEN) return 1.0f;
    BattlePetAbilityEntry const* ability = sBattlePetAbilityStore.LookupEntry(hit.ability);
    BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(target.Species);
    if (!ability || !species || ability->PetTypeEnum < 0 || size_t(ability->PetTypeEnum) >= MAX_PET_FAMILIES || species->PetTypeEnum < 0 || size_t(species->PetTypeEnum) >= MAX_PET_FAMILIES) return 1.0f;
    return FamilyModifiers[ability->PetTypeEnum][species->PetTypeEnum];
}

static int32 HitChance(Hit const& hit, CombatPet const& caster, CombatPet const& target)
{
    if (hit.OnSelf()) return 100;
    return std::clamp<int32>(int32(hit.accuracy) - ACCURACY_LOSS_PER_LEVEL * std::max<int32>(0, int32(target.Level) - int32(caster.Level)), 0, 100);
}

// Average amount; the caller applies the variance.
static uint32 HitAmount(Hit const& hit, CombatPet const& caster, CombatPet const& target)
{
    if (hit.type == EFFECT_DAMAGE_PERCENT || hit.type == EFFECT_HEAL_PERCENT) return uint32(uint64(target.MaxHealth) * hit.base / 100);
    if (hit.type == EFFECT_DAMAGE_LAST_HIT_TAKEN) return uint32(uint64(caster.LastHitTaken) * hit.base / 100);
    return uint32(double(hit.base) * (100 + uint64(caster.Power) * 5) / 100 * FamilyModifier(hit, target));
}

// Weighted pick among the abilities that are off cooldown. Attacks weigh by their expected damage, so strong families and
// accurate moves are preferred but not certain; heals are considered below half health.
static ActiveAbility* ChooseEnemyAbility(CombatPet& foe, CombatPet const& target)
{
    std::vector<std::pair<ActiveAbility*, double>> choices;
    std::vector<ActiveAbility*> fallback;
    double total = 0.0;
    for (ActiveAbility& ability : foe.Abilities)
    {
        if (ability.Cooldown) continue;
        Hit const hit = LookupHit(ability.ID, AlwaysGoesFirst(ability.ID) || foe.Speed > target.Speed);
        if (!hit.effect) continue;
        double value = 0.0;
        if (hit.heal)
        {
            if (uint64(foe.Health) * 2 < foe.MaxHealth) value = std::min<uint32>(HitAmount(hit, foe, foe), foe.MaxHealth - foe.Health);
        }
        else if (!hit.aura) value = std::min<uint32>(HitAmount(hit, foe, target), target.Health) * HitChance(hit, foe, target) / 100.0;
        if (value <= 0.0) { fallback.push_back(&ability); continue; }
        choices.emplace_back(&ability, value * value);
        total += value * value;
    }
    if (choices.empty()) return fallback.empty() ? nullptr : fallback[urand(0, uint32(fallback.size() - 1))];
    double roll = rand_norm() * total;
    for (auto const& [ability, weight] : choices)
        if ((roll -= weight) < 0.0) return ability;
    return choices.back().first;
}

struct StrikeResult { Hit hit; uint32 flags = 0; uint32 targetHealth = 0; bool happened = false; };

static StrikeResult Strike(CombatPet& caster, CombatPet& opponent, uint32 abilityId, bool actsFirst)
{
    StrikeResult result;
    result.hit = LookupHit(abilityId, actsFirst);
    Hit const& hit = result.hit;
    for (ActiveAbility& ability : caster.Abilities)
        if (ability.ID == abilityId)
            if (BattlePetAbilityEntry const* entry = sBattlePetAbilityStore.LookupEntry(abilityId))
                ability.Cooldown = uint16(std::min<uint32>(entry->Cooldown, 0x7FFE) + (entry->Cooldown ? 1 : 0)); // the end of this round takes one off
    if (!hit.effect) return result;
    result.happened = true;
    CombatPet& target = hit.OnSelf() ? caster : opponent;
    if (!roll_chance(HitChance(hit, caster, target)))
        result.flags |= EVENT_FLAG_MISS;
    else if (!hit.aura)
    {
        uint32 amount = HitAmount(hit, caster, target);
        if (hit.variance) amount = uint32(uint64(amount) * urand(200 - hit.variance, 200 + hit.variance) / 200);
        if (hit.heal) target.Health = std::min(target.MaxHealth, target.Health + amount);
        else
        {
            float const modifier = FamilyModifier(hit, target);
            if (modifier > 1.0f) result.flags |= EVENT_FLAG_STRONG;
            else if (modifier < 1.0f) result.flags |= EVENT_FLAG_WEAK;
            target.LastHitTaken = std::min(target.Health, amount);
            target.Health -= target.LastHitTaken;
        }
    }
    result.targetHealth = target.Health;
    return result;
}

static void TickCooldowns(CombatPet& pet)
{
    for (ActiveAbility& ability : pet.Abilities)
        if (ability.Cooldown) --ability.Cooldown;
}

struct PetMessageTemplates { char const* Xp; char const* XpAndLevel; char const* GenericPet; };
static PetMessageTemplates GetPetMessageTemplates(LocaleConstant locale)
{
    switch (locale)
    {
        case LOCALE_deDE: return { "Dein {pet} hat {xp} XP erhalten.", "Dein {pet} hat {xp} XP erhalten und Stufe {level} erreicht.", "Kampfhaustier" };
        case LOCALE_esES: return { "Tu {pet} ha ganado {xp} p. de experiencia.", "Tu {pet} ha ganado {xp} p. de experiencia y ha alcanzado el nivel {level}.", "mascota" };
        case LOCALE_esMX: return { "Tu {pet} obtuvo {xp} p. de experiencia.", "Tu {pet} obtuvo {xp} p. de experiencia y alcanz\xC3\xB3 el nivel {level}.", "mascota" };
        case LOCALE_frFR: return { "Votre {pet} a gagn\xC3\xA9 {xp} XP.", "Votre {pet} a gagn\xC3\xA9 {xp} XP et est pass\xC3\xA9 au niveau {level}.", "mascotte" };
        case LOCALE_itIT: return { "Il tuo {pet} ha guadagnato {xp} XP.", "Il tuo {pet} ha guadagnato {xp} XP e ha raggiunto il livello {level}.", "mascotte" };
        case LOCALE_koKR: return { "\xEB\x8B\xB9\xEC\x8B\xA0\xEC\x9D\x98 {pet}\xEA\xB0\x80 {xp}\xEC\x9D\x98 \xEA\xB2\xBD\xED\x97\x98\xEC\xB9\x98\xEB\xA5\xBC \xED\x9A\x8D\xEB\x93\x9D\xED\x96\x88\xEC\x8A\xB5\xEB\x8B\x88\xEB\x8B\xA4.", "\xEB\x8B\xB9\xEC\x8B\xA0\xEC\x9D\x98 {pet}\xEA\xB0\x80 {xp}\xEC\x9D\x98 \xEA\xB2\xBD\xED\x97\x98\xEC\xB9\x98\xEB\xA5\xBC \xED\x9A\x8D\xEB\x93\x9D\xED\x96\x88\xEC\x8A\xB5\xEB\x8B\x88\xEB\x8B\xA4. {level}\xEB\xA0\x88\xEB\xB2\xA8\xEC\x97\x90 \xEB\x8F\x84\xEB\x8B\xAC\xED\x96\x88\xEC\x8A\xB5\xEB\x8B\x88\xEB\x8B\xA4.", "\xEC\x95\xA0\xEC\x99\x84\xEB\x8F\x99\xEB\xAC\xBC" };
        case LOCALE_ptBR: return { "Seu {pet} ganhou {xp} XP.", "Seu {pet} ganhou {xp} XP e alcan\xC3\xA7ou o n\xC3\xADvel {level}.", "mascote" };
        case LOCALE_ruRU: return { "\xD0\x92\xD0\xB0\xD1\x88 {pet} \xD0\xBF\xD0\xBE\xD0\xBB\xD1\x83\xD1\x87\xD0\xB8\xD0\xBB {xp} \xD0\xBE\xD0\xBF\xD1\x8B\xD1\x82\xD0\xB0.", "\xD0\x92\xD0\xB0\xD1\x88 {pet} \xD0\xBF\xD0\xBE\xD0\xBB\xD1\x83\xD1\x87\xD0\xB8\xD0\xBB {xp} \xD0\xBE\xD0\xBF\xD1\x8B\xD1\x82\xD0\xB0 \xD0\xB8 \xD0\xB4\xD0\xBE\xD1\x81\xD1\x82\xD0\xB8\xD0\xB3 {level}\xD0\xB3\xD0\xBE \xD1\x83\xD1\x80\xD0\xBE\xD0\xB2\xD0\xBD\xD1\x8F.", "\xD0\xBF\xD0\xB8\xD1\x82\xD0\xBE\xD0\xBC\xD0\xB5\x86" };
        case LOCALE_zhCN: return { "\xE4\xBD\xA0\xE7\x9A\x84{pet}\xE8\x8E\xB7\xE5\xBE\x97\xE4\xBA\x86{xp}\xE7\x82\xB9\xE7\xBB\x8F\xE9\xAA\x8C\xE5\x80\xBC\xE3\x80\x82", "\xE4\xBD\xA0\xE7\x9A\x84{pet}\xE8\x8E\xB7\xE5\xBE\x97\xE4\xBA\x86{xp}\xE7\x82\xB9\xE7\xBB\x8F\xE9\xAA\x8C\xE5\x80\xBC\xEF\xBC\x8C\xE5\x8D\x87\xE5\x88\xB0{level}\xE7\xBA\xA7\xE3\x80\x82", "\xE5\xAE\xA0\xE7\x89\xA9" };
        case LOCALE_zhTW: return { "\xE4\xBD\xA0\xE7\x9A\x84{pet}\xE7\x8D\xB2\xE5\xBE\x97\xE4\xBA\x86{xp}\xE9\xBB\x9E\xE7\xB6\x93\xE9\xA9\x97\xE5\x80\xBC\xE3\x80\x82", "\xE4\xBD\xA0\xE7\x9A\x84{pet}\xE7\x8D\xB2\xE5\xBE\x97\xE4\xBA\x86{xp}\xE9\xBB\x9E\xE7\xB6\x93\xE9\xA9\x97\xE5\x80\xBC\xEF\xBC\x8C\xE5\x8D\x87\xE5\x88\xB0{level}\xE7\xB4\x9A\xE3\x80\x82", "\xE5\xAF\xB5\xE7\x89\xA9" };
        case LOCALE_enUS:
        default: return { "Your {pet} gained {xp} XP.", "Your {pet} gained {xp} XP and reached level {level}.", "pet" };
    }
}
static std::string ReplaceMessageToken(std::string text, std::string const& token, std::string const& value)
{
    size_t position = 0;
    while ((position = text.find(token, position)) != std::string::npos)
    {
        text.replace(position, token.size(), value);
        position += value.size();
    }
    return text;
}
static std::string GetPetDisplayName(CombatPet const& pet, LocaleConstant locale, char const* fallback)
{
    if (pet.Name.size() != 0) return pet.Name;
    BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(pet.Species);
    if (species)
        if (CreatureTemplate const* creature = sObjectMgr->GetCreatureTemplate(species->CreatureID))
        {
            if (CreatureLocale const* localized = sObjectMgr->GetCreatureLocale(species->CreatureID))
            {
                size_t const localeIndex = size_t(locale);
                if (localeIndex < localized->Name.size() && localized->Name[localeIndex].size() != 0) return localized->Name[localeIndex];
            }
            if (creature->Name.size() != 0) return creature->Name;
        }
    return fallback;
}
static std::string GetPetIconMarkup(CombatPet const& pet)
{
    BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(pet.Species);
    if (species == nullptr) return {};
    if (species->IconFileDataID <= 0) return {};
    return "|T" + std::to_string(species->IconFileDataID) + ":16:16|t ";
}
static void QueuePetXpAnnouncement(WorldSession* session, CombatPet const& pet, uint32 xp, uint16 oldLevel, uint16 newLevel, std::vector<std::string>& announcements)
{
    if (session == nullptr) return;
    LocaleConstant const locale = session->GetSessionDbLocaleIndex();
    PetMessageTemplates const messages = GetPetMessageTemplates(locale);
    std::string const petName = GetPetDisplayName(pet, locale, messages.GenericPet);
    std::string const petNameWithIcon = GetPetIconMarkup(pet) + petName;
    bool const leveledUp = newLevel > oldLevel;
    std::string message = ReplaceMessageToken(leveledUp ? messages.XpAndLevel : messages.Xp, "{pet}", petNameWithIcon);
    message = ReplaceMessageToken(message, "{xp}", std::to_string(xp));
    if (leveledUp) message = ReplaceMessageToken(message, "{level}", std::to_string(newLevel));
    announcements.push_back(message);
}
static void SendPetBattleLogMessage(WorldSession* session, std::string const& message)
{
    if (!session) return;
    Player* player = session->GetPlayer();
    if (!player) return;
    WorldPackets::Chat::Chat packet;
    packet.Initialize(CHAT_MSG_PET_BATTLE_COMBAT_LOG, LANG_UNIVERSAL, nullptr, nullptr, message);
    session->SendPacket(packet.Write());
}
static void SendPetBattleGeneralMessage(WorldSession* session, std::string const& message)
{
    if (!session) return;
    Player* player = session->GetPlayer();
    if (!player) return;
    WorldPackets::Chat::Chat packet;
    packet.Initialize(CHAT_MSG_SYSTEM, LANG_UNIVERSAL, nullptr, nullptr, message);
    session->SendPacket(packet.Write());
}
void WritePet(WorldPacket& data, CombatPet const& pet)
{
    data << pet.Guid << int32(pet.Species) << int32(pet.Display) << int32(pet.Collar);
    data << int16(pet.Level) << int16(pet.XP);
    data << int32(pet.Health) << int32(pet.MaxHealth) << int32(pet.Power) << int32(pet.Speed);
    data << uint32(pet.NpcTeamMemberID) << uint8(pet.Quality) << uint16(pet.StatusFlags) << int8(pet.Slot);
    data << uint32(pet.Abilities.size()) << uint32(0) << uint32(5); // active abilities, auras, states
    for (ActiveAbility const& ability : pet.Abilities) data << int32(ability.ID) << int16(0) << int16(0) << int8(ability.Index) << ability.Pboid;
data << int32(BattlePets::STATE_STAT_POWER) << int32(pet.Power * 100);
data << int32(BattlePets::STATE_STAT_STAMINA) << int32((pet.MaxHealth > 100 ? pet.MaxHealth - 100 : 0) * 20);
data << int32(BattlePets::STATE_STAT_SPEED) << int32(pet.Speed * 100);
data << int32(40) << int32(5);
data << int32(41) << int32(100);
    std::string name = pet.Name.substr(0, 127);
    data.WriteBits(name.size(), 7);
    data.FlushBits();
    data.WriteString(name);
}
void WriteTeam(WorldPacket& data, ObjectGuid const& owner, std::vector<CombatPet> const& pets, uint8 inputFlags, uint32 trapAbility = 0, uint8 trapStatus = 0)
{
    data << owner << int32(trapAbility) << int32(trapStatus) << uint16(30) << int8(0) << inputFlags;
    data.WriteBits(pets.size(), 2);
    data.FlushBits();
    for (CombatPet const& pet : pets)
        WritePet(data, pet);
}
}
void Initialize() { LoadSpeciesAbilities(); LoadTrainerSpecies(); }

bool StartTrainerBattle(WorldSession* session, Creature* trainer)
{
    if (!session || !trainer)
        return false;

    auto team = TrainerSpecies.find(trainer->GetEntry());
    if (team == TrainerSpecies.end() || team->second.empty())
        return false;

    Player* player = session->GetPlayer();
    if (!player || !player->IsInWorld())
        return true;

    float const centerX = (player->GetPositionX() + trainer->GetPositionX()) * 0.5f;
    float const centerY = (player->GetPositionY() + trainer->GetPositionY()) * 0.5f;
    float const centerZ = (player->GetPositionZ() + trainer->GetPositionZ()) * 0.5f;
    float const facing = player->GetAbsoluteAngle(trainer);
    float const dx = std::cos(facing);
    float const dy = std::sin(facing);
    float const distance = player->GetExactDist(trainer);
    float const separation = distance < 8.0f ? 5.0f : distance * 0.5f;
    float const playerZ = distance < 8.0f ? centerZ : player->GetPositionZ();
    float const trainerZ = distance < 8.0f ? centerZ : trainer->GetPositionZ();

    // Reuse the wild battle request, in the format that the client sends
    WorldPacket request(CMSG_PET_BATTLE_REQUEST_WILD, 64, CONNECTION_TYPE_REALM);
    request << uint32(CMSG_PET_BATTLE_REQUEST_WILD) << trainer->GetGUID() << int32(0);
    request << centerX << centerY << centerZ << facing;
    request << float(centerX - dx * separation) << float(centerY - dy * separation) << playerZ;
    request << float(centerX + dx * separation) << float(centerY + dy * separation) << trainerZ;
    HandleRequestWild(session, request);
    return true;
}

static CombatPet MakeTrainerBattlePet(uint32 speciesId, uint16 level, uint8 slot, LocaleConstant locale)
{
    CombatPet pet;
    BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(speciesId);
    if (!species)
        return pet;

    pet.Guid = ObjectGuid::Empty;
    pet.Species = speciesId;
    pet.Level = std::clamp<uint16>(level, 1, 25);
    pet.Pboid = 2;
    pet.Slot = int8(slot);
    uint16 const breed = BattlePets::BattlePetMgr::RollPetBreed(speciesId);
    pet.Breed = breed;
    pet.Quality = uint8(BattlePets::BattlePetMgr::GetDefaultPetQuality(speciesId));

    float stamina = 0.0f, power = 0.0f, speed = 0.0f, qualityMultiplier = 1.0f;
    bool haveBreedState = false;
    for (BattlePetBreedStateEntry const* state : sBattlePetBreedStateStore)
    {
        if (state->BattlePetBreedID != breed)
            continue;
        haveBreedState = true;
        switch (BattlePets::BattlePetState(state->BattlePetStateID))
        {
            case BattlePets::STATE_STAT_STAMINA: stamina += state->Value; break;
            case BattlePets::STATE_STAT_POWER: power += state->Value; break;
            case BattlePets::STATE_STAT_SPEED: speed += state->Value; break;
            default: break;
        }
    }
    for (BattlePetSpeciesStateEntry const* state : sBattlePetSpeciesStateStore)
    {
        if (state->BattlePetSpeciesID != speciesId)
            continue;
        switch (BattlePets::BattlePetState(state->BattlePetStateID))
        {
            case BattlePets::STATE_STAT_STAMINA: stamina += state->Value; break;
            case BattlePets::STATE_STAT_POWER: power += state->Value; break;
            case BattlePets::STATE_STAT_SPEED: speed += state->Value; break;
            default: break;
        }
    }
    for (BattlePetBreedQualityEntry const* quality : sBattlePetBreedQualityStore)
        if (quality->QualityEnum == pet.Quality)
        {
            qualityMultiplier = quality->StateMultiplier;
            break;
        }
    if (!haveBreedState)
        return {};

    float const levelScale = float(pet.Level) * qualityMultiplier;
    pet.MaxHealth = uint32(std::round(stamina * levelScale / 20.0f)) + 100;
    pet.Health = pet.MaxHealth;
    pet.Power = std::max<uint32>(1, uint32(std::round(power * levelScale / 100.0f)));
    pet.Speed = std::max<uint32>(1, uint32(std::round(speed * levelScale / 100.0f)));
    pet.Display = BattlePets::BattlePetMgr::SelectPetDisplay(species);
    if (!pet.Display)
        if (CreatureTemplate const* petTemplate = sObjectMgr->GetCreatureTemplate(species->CreatureID))
            if (CreatureModel const* model = petTemplate->GetRandomValidModel())
                pet.Display = model->CreatureDisplayID;
    pet.Name = GetPetDisplayName(pet, locale, "Pet");
    pet.Abilities = GetAbilities(speciesId, 0, pet.Level, pet.Pboid);
    return pet;
}
void HandleRequestWild(WorldSession* session, WorldPacket const& incoming)
{
    if (!session || incoming.GetOpcode() != CMSG_PET_BATTLE_REQUEST_WILD)
        return;
    Player* player = session->GetPlayer();
    if (!player || !player->IsInWorld())
        return;
    WorldPacket request(incoming);
    request.rpos(sizeof(uint32)); // the stored buffer includes the 4-byte opcode
    ObjectGuid wildGuid;
    request >> wildGuid;
    int32 locationResult = 0;
    request >> locationResult;
    float locationValues[10] = {};
    for (float& value : locationValues) request >> value;
    Creature* wild = ObjectAccessor::GetCreature(*player, wildGuid);
    bool trainerBattle = wild && TrainerSpecies.contains(wild->GetEntry()); if (!wild || !wild->IsInWorld() || (!wild->GetWildBattlePetLevel() && !trainerBattle))
    {
        return;
    }
    auto trainerSpecies = TrainerSpecies.find(wild->GetEntry()); BattlePetSpeciesEntry const* species = trainerBattle ? (trainerSpecies != TrainerSpecies.end() && !trainerSpecies->second.empty() ? sBattlePetSpeciesStore.LookupEntry(trainerSpecies->second.front()) : nullptr) : BattlePets::BattlePetMgr::GetBattlePetSpeciesByCreature(wild->GetEntry());
    if (!species)
    {
        return;
    }
    if (!trainerBattle && player->GetExactDist(wild) > 6.0f)
        return;
    std::vector<CombatPet> playerPets;
    for (WorldPackets::BattlePet::BattlePetSlot const& slot : session->GetBattlePetMgr()->GetSlots())
    {
        WorldPackets::BattlePet::BattlePet const& pet = slot.Pet;
        if (slot.Locked || pet.Guid.IsEmpty() || !pet.Species)
            continue;
        BattlePets::BattlePet* stored = session->GetBattlePetMgr()->GetPet(pet.Guid);
        if (!stored)
            continue;
        WorldPackets::BattlePet::BattlePet const& journalPet = stored->PacketInfo;
        bool duplicateGuid = false;
        for (CombatPet const& selected : playerPets)
            if (selected.Guid == journalPet.Guid)
            {
                duplicateGuid = true;
                break;
            }
        if (duplicateGuid)
        {
            continue;
        }
        CombatPet state;
        state.Guid = journalPet.Guid;
        state.Species = journalPet.Species;
        state.Collar = slot.CollarID;
        state.Display = journalPet.DisplayID;
        state.Level = std::max<uint16>(1, journalPet.Level);
        state.XP = journalPet.Exp;
        state.MaxHealth = std::max<uint32>(1, journalPet.MaxHealth);
        state.Health = std::min(journalPet.Health, state.MaxHealth);
        // Keep zero-health pets in the roster: TrinityCore also retains KO slots for battle and final packets.
        state.Power = std::max<uint32>(1, journalPet.Power);
        state.Speed = std::max<uint32>(1, journalPet.Speed);
        state.Quality = journalPet.Quality;
        state.PetFlags = journalPet.Flags;
        state.Pboid = 1;
        state.Abilities = GetAbilities(state.Species, state.PetFlags, state.Level, state.Pboid);
        state.Slot = int8(playerPets.size());
        state.Participated = playerPets.empty();
        state.Name = journalPet.Name;
        playerPets.push_back(std::move(state));
        if (playerPets.size() == 3)
            break;
    }
    bool hasLivingPet = false;
    for (CombatPet const& pet : playerPets)
        if (pet.Health) { hasLivingPet = true; break; }
    if (playerPets.empty() || !hasLivingPet)
    {
        return;
    }
    // choose a living starting pet.
    if (!playerPets.front().Health)
    {
        for (size_t i = 1; i < playerPets.size(); ++i)
            if (playerPets[i].Health)
            {
                std::swap(playerPets[0], playerPets[i]);
                break;
            }
    }
    for (size_t i = 0; i < playerPets.size(); ++i)
    {
        playerPets[i].Slot = int8(i);
        playerPets[i].Participated = (i == 0);
    }
    CombatPet wildPet;
    wildPet.Guid = trainerBattle ? ObjectGuid::Empty : wild->GetGUID();
    wildPet.Species = species->ID;
    wildPet.Pboid = 2;
    wildPet.Display = trainerBattle ? BattlePets::BattlePetMgr::SelectPetDisplay(species) : wild->GetDisplayId(); if (trainerBattle && !wildPet.Display) if (CreatureTemplate const* petTemplate = sObjectMgr->GetCreatureTemplate(species->CreatureID)) if (CreatureModel const* model = petTemplate->GetRandomValidModel()) wildPet.Display = model->CreatureDisplayID;
    uint16 highestLevel = 1;
    for (CombatPet const& pet : playerPets)
        highestLevel = std::max(highestLevel, pet.Level);
    wildPet.Level = trainerBattle ? highestLevel : uint16(std::min<uint32>(25, std::max<uint32>(1, wild->GetWildBattlePetLevel())));
    wildPet.Abilities = GetAbilities(wildPet.Species, 0, wildPet.Level, wildPet.Pboid);
    uint16 const wildBreed = BattlePets::BattlePetMgr::RollPetBreed(wildPet.Species);
    wildPet.Breed = wildBreed;
uint32 const wildQualityRoll = urand(1, 100);
BattlePetBreedQualityEntry const* rolledWildQuality = nullptr;
for (BattlePetBreedQualityEntry const* quality : sBattlePetBreedQualityStore)
    if (quality->MaxQualityRoll >= 0 && uint32(quality->MaxQualityRoll) >= wildQualityRoll && (!rolledWildQuality || quality->MaxQualityRoll < rolledWildQuality->MaxQualityRoll))
        rolledWildQuality = quality;
wildPet.Quality = rolledWildQuality ? rolledWildQuality->QualityEnum : uint8(BattlePets::BattlePetMgr::GetDefaultPetQuality(wildPet.Species));
    float stamina = 0.0f, power = 0.0f, speed = 0.0f, qualityMultiplier = 1.0f;
    bool haveWildBreedState = false;
    for (BattlePetBreedStateEntry const* state : sBattlePetBreedStateStore)
    {
        if (state->BattlePetBreedID != wildBreed) continue;
        haveWildBreedState = true;
        switch (BattlePets::BattlePetState(state->BattlePetStateID))
        {
            case BattlePets::STATE_STAT_STAMINA: stamina += state->Value; break;
            case BattlePets::STATE_STAT_POWER: power += state->Value; break;
            case BattlePets::STATE_STAT_SPEED: speed += state->Value; break;
            default: break;
        }
    }
    for (BattlePetSpeciesStateEntry const* state : sBattlePetSpeciesStateStore)
    {
        if (state->BattlePetSpeciesID != wildPet.Species) continue;
        switch (BattlePets::BattlePetState(state->BattlePetStateID))
        {
            case BattlePets::STATE_STAT_STAMINA: stamina += state->Value; break;
            case BattlePets::STATE_STAT_POWER: power += state->Value; break;
            case BattlePets::STATE_STAT_SPEED: speed += state->Value; break;
            default: break;
        }
    }
    for (BattlePetBreedQualityEntry const* quality : sBattlePetBreedQualityStore)
        if (quality->QualityEnum == wildPet.Quality) { qualityMultiplier = quality->StateMultiplier; break; }
    if (!haveWildBreedState)
    {
        return;
    }
    float const levelScale = float(wildPet.Level) * qualityMultiplier;
    wildPet.MaxHealth = uint32(std::round(stamina * levelScale / 20.0f)) + 100;
    wildPet.Health = wildPet.MaxHealth;
    wildPet.Power = std::max<uint32>(1, uint32(std::round(power * levelScale / 100.0f)));
    wildPet.Speed = std::max<uint32>(1, uint32(std::round(speed * levelScale / 100.0f)));
    LocaleConstant petLocale = session->GetSessionDbLocaleIndex();
    wildPet.Name = trainerBattle ? GetPetDisplayName(wildPet, petLocale, "Pet") : wild->GetNameForLocaleIdx(petLocale);
    std::vector<CombatPet> trainerPets;
    if (trainerBattle)
    {
        for (size_t trainerPetIndex = 0; trainerPetIndex < trainerSpecies->second.size() && trainerPets.size() < 3; ++trainerPetIndex)
        {
            CombatPet trainerPet = MakeTrainerBattlePet(trainerSpecies->second[trainerPetIndex], wildPet.Level, uint8(trainerPets.size()), petLocale);
            if (!trainerPet.Species)
                continue;
            trainerPets.push_back(std::move(trainerPet));
        }
        if (trainerPets.empty())
            return;
        wildPet = trainerPets.front();
    }
    else
    {
        wildPet.Slot = 0;
        trainerPets.push_back(wildPet);
    }
    uint32 trapAbility = 0;
    uint8 trapStatus = 5;
    if (!trainerBattle)
    if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr(); mgr)
    {
        BattlePetSpeciesEntry const* wildSpecies = sBattlePetSpeciesStore.LookupEntry(wildPet.Species);
        if (wildSpecies && wildSpecies->GetFlags().HasFlag(BattlePetSpeciesFlags::Capturable) && !mgr->HasMaxPetCount(wildSpecies, player->GetGUID()))
        {
            uint8 trapLevel = uint8(std::clamp<int>(mgr->GetTrapLevel(), 1, 3));
            if (player->HasAchieved(6581)) trapLevel = 3; // Pro Pet Crew: Pristine Trap
            else if (player->HasAchieved(6556)) trapLevel = 2; // Going to Need More Traps: Strong Trap
            constexpr uint32 officialTrapAbilities[] = { 427, 77, 135 };
            uint32 const candidate = officialTrapAbilities[trapLevel - 1];
            for (AbilityTurnRow const& turn : TurnsForAbility(candidate))
                if (turn.BattlePetAbilityID == candidate)
                    for (AbilityEffectRow const& effect : EffectsForTurn(turn.ID))
                        if (effect.BattlePetAbilityTurnID == turn.ID && effect.BattlePetEffectPropertiesID == 25) { trapAbility = candidate; break; }
        }
    }
    if (trapAbility) trapStatus = wildPet.Health && uint64(wildPet.Health) * 100 <= uint64(wildPet.MaxHealth) * 35 ? 1 : 4;
    Map* map = player->GetMap();
    if (!map)
        return;
    uint64 const playerKey = player->GetGUID().GetCounter();
    {
        std::lock_guard<std::mutex> startLock(UpdateMutex);
        auto existingScene = ActiveScenes.find(playerKey);
        if (existingScene != ActiveScenes.end())
        {
            auto existingDuel = Duels.find(playerKey);
            if (existingDuel != Duels.end() && !existingDuel->second.finished) return;
            ActiveScenes.erase(existingScene);
            ActiveWilds.erase(playerKey);
        }
        ActiveScenes.emplace(playerKey, ObjectGuid());
    }
    WorldPacket location(SMSG_PET_BATTLE_FINALIZE_LOCATION, 44, CONNECTION_TYPE_REALM);
    location << int32(locationResult);
    for (float value : locationValues) location << value;
    session->SendPacket(&location);
    SceneObject* scene = new SceneObject();
    ObjectGuid::LowType lowGuid = map->GenerateLowGuid<HighGuid::SceneObject>();
    player->SetFacingToObject(wild);
    Position battleCenter(locationValues[0], locationValues[1], locationValues[2], locationValues[3]);
    if (!scene->Create(lowGuid, SceneType::PetBattle, 0, 0, map, player, battleCenter, player->GetGUID()))
    {
        delete scene;
        { std::lock_guard<std::mutex> startLock(UpdateMutex); ActiveScenes.erase(playerKey); }
        return;
    }
    if (trainerBattle) static_cast<BaseEntity const*>(wild)->DestroyForPlayer(player);
    { std::lock_guard<std::mutex> lock(UpdateMutex); uint64 playerKey = player->GetGUID().GetCounter(); ActiveScenes[playerKey] = scene->GetGUID(); ActiveWilds[playerKey] = trainerBattle ? ObjectGuid::Empty : wild->GetGUID(); }
    player->SetControlled(true, UNIT_STATE_ROOT);
    player->SetUnitFlag(UnitFlags(UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC));
    if (!trainerBattle) wild->SetControlled(true, UNIT_STATE_ROOT);
    if (!trainerBattle) wild->SendOutOfRangeForPlayer(player);
    WorldPacket response(SMSG_SCENE_OBJECT_PET_BATTLE_INITIAL_UPDATE, 1024, CONNECTION_TYPE_REALM);
    response << scene->GetGUID();
    size_t fullUpdateOffset = response.wpos();
    WriteTeam(response, player->GetGUID(), playerPets, 6, trapAbility, trapStatus);
        WriteTeam(response, ObjectGuid::Empty, trainerPets, 6, 0, 2);
    for (uint8 i = 0; i < 3; ++i)
        response << uint32(0) << uint32(0);
    response << uint16(30) << uint16(30) << int32(0);
    response << uint32(trainerBattle ? wild->GetEntry() : 0) << uint32(trainerBattle ? wild->GetDisplayId() : 0);
    response << int8(1) << uint8(0) << wild->GetGUID();
    response.WriteBit(false);
    response.WriteBit(true);
    response.FlushBits();
    { std::lock_guard<std::mutex> duelLock(UpdateMutex); DuelState trainerDuelState; trainerDuelState.ally = playerPets.front(); trainerDuelState.foe = wildPet; trainerDuelState.playerTeam = playerPets; trainerDuelState.trainerTeam = trainerPets; trainerDuelState.activeSlot = 0; trainerDuelState.trainerActiveSlot = 0; trainerDuelState.turn = 0; trainerDuelState.sceneGuid = scene->GetGUID(); trainerDuelState.trapAbility = trapAbility; trainerDuelState.trainerBattle = trainerBattle; trainerDuelState.trainerEntry = trainerBattle ? wild->GetEntry() : 0; trainerDuelState.trainerGuid = trainerBattle ? wild->GetGUID() : ObjectGuid::Empty; Duels.insert_or_assign(player->GetGUID().GetCounter(), std::move(trainerDuelState)); }
    WorldPacket standardUpdate(SMSG_PET_BATTLE_INITIAL_UPDATE, response.size() - fullUpdateOffset, CONNECTION_TYPE_REALM);
    standardUpdate.append(response.data() + fullUpdateOffset, response.size() - fullUpdateOffset);
    { std::lock_guard<std::mutex> lock(UpdateMutex); PendingUpdates.erase(player->GetGUID().GetCounter()); }
    // Sent once, through SMSG_PET_BATTLE_INITIAL_UPDATE.
    WorldPacket firstRound(SMSG_SCENE_OBJECT_PET_BATTLE_FIRST_ROUND, 64, CONNECTION_TYPE_REALM);
    firstRound << scene->GetGUID();
    size_t const roundOffset = firstRound.wpos();
    firstRound << int32(0) << int8(2) << uint32(2);
    firstRound << uint8(0) << int8(trapStatus) << uint16(0);
    firstRound << uint8(0) << int8(2) << uint16(0);
    uint32 openingCooldowns = 0;
    for (CombatPet const& pet : playerPets) openingCooldowns += uint32(pet.Abilities.size());
    for (CombatPet const& pet : trainerPets) openingCooldowns += uint32(pet.Abilities.size());
    firstRound << openingCooldowns;
    firstRound << uint32(0) << uint32(0) << uint16(0) << uint16(1) << int32(4) << int32(0) << uint8(0) << int32(1);
    firstRound.WriteBits(0, 4); firstRound.FlushBits(); firstRound << int32(0);
    firstRound << uint32(0) << uint32(0) << uint16(0) << uint16(2) << int32(4) << int32(3) << uint8(0) << int32(1);
    firstRound.WriteBits(0, 4); firstRound.FlushBits(); firstRound << int32(3);
    for (CombatPet const& pet : playerPets)
        for (ActiveAbility const& ability : pet.Abilities) firstRound << int32(ability.ID) << int16(0) << int16(0) << int8(ability.Index) << uint8(pet.Slot);
    for (CombatPet const& pet : trainerPets) for (ActiveAbility const& ability : pet.Abilities) firstRound << int32(ability.ID) << int16(0) << int16(0) << int8(ability.Index) << uint8(3 + pet.Slot);
    firstRound.WriteBits(0, 3);
firstRound.FlushBits();
    // Sent once, through SMSG_PET_BATTLE_FIRST_ROUND.
    session->SendPacket(&standardUpdate);
    WorldPacket opening(SMSG_PET_BATTLE_FIRST_ROUND, 32, CONNECTION_TYPE_REALM);
    opening.append(firstRound.data() + roundOffset, firstRound.size() - roundOffset);
    session->SendPacket(&opening);
}

void HandleRequestUpdate(WorldSession* session, WorldPacket const& incoming)
{
    if (!session || incoming.GetOpcode() != CMSG_PET_BATTLE_REQUEST_UPDATE) return;
    Player* player = session->GetPlayer();
    if (!player) return;
    WorldPacket request(incoming);
    request.rpos(sizeof(uint32));
    ObjectGuid targetGuid;
    request >> targetGuid;
    bool canceled = request.ReadBit();
    WorldPacket cached;
    bool haveCached = false;
    {
        std::lock_guard<std::mutex> lock(UpdateMutex);
        auto it = PendingUpdates.find(player->GetGUID().GetCounter());
        if (canceled)
            PendingUpdates.erase(player->GetGUID().GetCounter());
        else if (it != PendingUpdates.end())
        {
            cached = it->second;
            PendingUpdates.erase(it);
            haveCached = true;
        }
    }
    if (haveCached)
    {
        session->SendPacket(&cached);
        WorldPacket firstRound(SMSG_PET_BATTLE_FIRST_ROUND, 16, CONNECTION_TYPE_REALM);
        firstRound << int32(1) << int8(2) << int32(0); // round 1, in progress, no effects
        for (uint8 side = 0; side < 2; ++side)
            firstRound << uint8(side == 0 ? 0 : 1) << int8(0) << uint16(0); // player can choose an action
        firstRound << int32(0); // no cooldown entries
        firstRound.WriteBits(0, 3);
        firstRound.FlushBits();
        session->SendPacket(&firstRound);
    }
}

void HandleExit(WorldSession* session, WorldPacket const& incoming)
{
    if (!session) return;
    if (incoming.GetOpcode() != CMSG_PET_BATTLE_QUIT_NOTIFY && incoming.GetOpcode() != CMSG_PET_BATTLE_FINAL_NOTIFY) return;
    Player* player = session->GetPlayer();
    if (!player) return;
    uint64 playerKey = player->GetGUID().GetCounter();
    if (incoming.GetOpcode() == CMSG_PET_BATTLE_FINAL_NOTIFY)
    {
        std::lock_guard<std::mutex> exitGuard(UpdateMutex);
        auto activeScene = ActiveScenes.find(playerKey);
        auto activeDuel = Duels.find(playerKey);
        if (activeScene == ActiveScenes.end() || activeScene->second.IsEmpty())
        {
            // only ignore a late ack when no hidden trainer needs restoration.
            if (activeDuel == Duels.end() || !activeDuel->second.trainerBattle) return;
        }
        if (activeDuel != Duels.end() && !activeDuel->second.finished && activeScene != ActiveScenes.end() && !activeScene->second.IsEmpty())
        {
            return;
        }
    }
    ObjectGuid sceneGuid;
    ObjectGuid wildGuid;
    DuelState completedDuel;
    bool hasDuel = false;
    bool hasBattle = false;
    {
        std::lock_guard<std::mutex> lock(UpdateMutex);
        auto it = ActiveScenes.find(playerKey);
        if (it != ActiveScenes.end())
        {
            sceneGuid = it->second;
            hasBattle = true;
            it->second = ObjectGuid(); // keep the start reservation until health is committed
        }
        auto wildIt = ActiveWilds.find(playerKey);
        if (wildIt != ActiveWilds.end())
        {
            wildGuid = wildIt->second;
            ActiveWilds.erase(wildIt);
        }
        PendingUpdates.erase(playerKey);
        auto duelIt = Duels.find(playerKey);
        if (duelIt != Duels.end()) { completedDuel = duelIt->second; hasDuel = true; hasBattle = true; Duels.erase(duelIt); }
    }

    // The client can send this at any time: only release the player from the control that a battle put on them
    if (!hasBattle)
        return;

    player->SetControlled(false, UNIT_STATE_ROOT);
    player->RemoveUnitFlag(UnitFlags(UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC));
    if (sceneGuid.IsEmpty())
    {
        // recover trainer visibility even when the scene was already cleared.
        if (hasDuel && completedDuel.trainerBattle && !completedDuel.trainerGuid.IsEmpty())
            if (Creature* trainer = ObjectAccessor::GetCreature(*player, completedDuel.trainerGuid))
                {
                    player->m_clientGUIDs.erase(trainer->GetGUID());
                    player->UpdateVisibilityOf(trainer);
                }
        {
            std::lock_guard<std::mutex> releaseGuard(UpdateMutex);
            auto closingScene = ActiveScenes.find(playerKey);
            if (closingScene != ActiveScenes.end() && closingScene->second.IsEmpty()) ActiveScenes.erase(closingScene);
        }
        if (!wildGuid.IsEmpty())
            if (Creature* wild = ObjectAccessor::GetCreature(*player, wildGuid))
            {
                wild->SetControlled(false, UNIT_STATE_ROOT);
                wild->SendUpdateToPlayer(player);
            }
        return;
    }
    if (hasDuel)
    {
        if (completedDuel.activeSlot < completedDuel.playerTeam.size())
            completedDuel.playerTeam[completedDuel.activeSlot] = completedDuel.ally;
        if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr(); mgr)
            for (CombatPet const& combatPet : completedDuel.playerTeam)
                if (BattlePets::BattlePet* pet = mgr->GetPet(combatPet.Guid))
                {
                    pet->PacketInfo.Health = std::min(combatPet.Health, pet->PacketInfo.MaxHealth);
                    if (pet->SaveInfo != BattlePets::BATTLE_PET_NEW) pet->SaveInfo = BattlePets::BATTLE_PET_CHANGED;
                    std::array<std::reference_wrapper<BattlePets::BattlePet const>, 1> updates = { *pet };
                    mgr->SendUpdates(updates, false);
                }
    }
    if (incoming.GetOpcode() == CMSG_PET_BATTLE_QUIT_NOTIFY && hasDuel && !(completedDuel.ally.Health && !completedDuel.foe.Health))
    {
        WorldPacket abandonedRound(SMSG_PET_BATTLE_FINAL_ROUND, 96, CONNECTION_TYPE_REALM);
        abandonedRound.WriteBit(true);
        abandonedRound.WriteBit(false);
        abandonedRound.WriteBit(false);
        abandonedRound.WriteBit(false);
        abandonedRound.FlushBits();
        if (completedDuel.activeSlot < completedDuel.playerTeam.size())
            completedDuel.playerTeam[completedDuel.activeSlot] = completedDuel.ally;
        abandonedRound << int32(0) << int32(0) << int32(completedDuel.playerTeam.size() + 1);
        auto writeAbandonedPet = [&](CombatPet const& pet, uint8 index)
        {
            abandonedRound << pet.Guid << pet.Level << pet.XP << int32(pet.Health) << int32(pet.MaxHealth) << pet.Level << index;
            abandonedRound.WriteBit(false);
            abandonedRound.WriteBit(index == completedDuel.activeSlot);
            abandonedRound.WriteBit(false);
            abandonedRound.WriteBit(false);
            abandonedRound.FlushBits();
        };
        for (CombatPet const& pet : completedDuel.playerTeam)
            writeAbandonedPet(pet, uint8(pet.Slot));
        writeAbandonedPet(completedDuel.foe, 3);
        session->SendPacket(&abandonedRound);
    }
    WorldPacket battleFinished(SMSG_PET_BATTLE_FINISHED, 0, CONNECTION_TYPE_REALM);
    session->SendPacket(&battleFinished);
    if (Map* map = player->GetMap())
        if (SceneObject* scene = map->GetSceneObject(sceneGuid))
            scene->Remove();
    if (hasDuel && !completedDuel.trainerBattle && !wildGuid.IsEmpty())
        if (Creature* wild = ObjectAccessor::GetCreature(*player, wildGuid))
        {
            wild->DespawnOrUnsummon(Milliseconds(0), Seconds(120));
        }
    if (completedDuel.trainerBattle && !completedDuel.trainerGuid.IsEmpty())
        if (Creature* trainer = ObjectAccessor::GetCreature(*player, completedDuel.trainerGuid))
            {
                player->m_clientGUIDs.erase(trainer->GetGUID());
                player->UpdateVisibilityOf(trainer);
            }
    // allow a new battle only after pet health is committed.
    {
        std::lock_guard<std::mutex> releaseGuard(UpdateMutex);
        auto closingScene = ActiveScenes.find(playerKey);
        if (closingScene != ActiveScenes.end() && closingScene->second.IsEmpty()) ActiveScenes.erase(closingScene);
    }
}
void HandleInput(WorldSession* session, WorldPacket const& incoming)
{
    std::vector<std::string> xpAnnouncements;
    if (!session || incoming.GetOpcode() != CMSG_PET_BATTLE_INPUT)
        return;
    WorldPacket request(incoming);
    if (incoming.size() != 23 && incoming.size() != 19) return;
    request.rpos(0);
    uint32 opcode = 0, moveType = 0;
    if (incoming.size() == 23)
    {
        request >> opcode;
        if (opcode != uint32(incoming.GetOpcode())) return;
    }
    int8 slot = -1;
    int32 abilityID = 0, round = 0;
    request >> moveType >> slot;
    uint32 debugFlags = 0; uint8 interrupted = 0; request >> debugFlags >> interrupted;
    request >> abilityID >> round; request.ReadBit(); if (interrupted) return;
    Player* owner = session->GetPlayer();
    if (!owner || (moveType != 4 && round < 0) || moveType < 1 || moveType > 4) return;
    uint64 key = owner->GetGUID().GetCounter();
    std::unique_lock<std::mutex> guard(UpdateMutex);
    auto it = Duels.find(key);
    if (it == Duels.end() || it->second.finished) return;
    auto& duel = it->second;
    uint8 foeCombatIndex = duel.trainerBattle ? uint8(3 + duel.trainerActiveSlot) : 3;
    PendingUpdates.erase(key);
    if (moveType == 4)
    {
        duel.finished = true;
        guard.unlock();
        WorldPacket forfeit(CMSG_PET_BATTLE_QUIT_NOTIFY, 0, CONNECTION_TYPE_REALM);
        HandleExit(session, forfeit);
        return;
    }
    if (round != duel.turn) return;
    if (!duel.foe.Health) { return; }
    if (!duel.ally.Health && moveType != 2) { return; }
    bool switchAttempt = moveType == 2 && slot >= 0 && size_t(slot) < duel.playerTeam.size() && uint8(slot) != duel.activeSlot;
    bool forcedReplacement = switchAttempt && !duel.ally.Health;
    // The enemy commits before a swap resolves, as it would in retail.
    uint32 replyAbility = 0;
    if (!forcedReplacement)
        if (ActiveAbility const* choice = ChooseEnemyAbility(duel.foe, duel.ally)) replyAbility = choice->ID;
    if (switchAttempt)
    {
        if (slot < 0 || size_t(slot) >= duel.playerTeam.size()) { return; }
        if (uint8(slot) == duel.activeSlot) { return; }
        if (!duel.playerTeam[uint8(slot)].Health) { return; }
        if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr())
            if (BattlePets::BattlePet* stored = mgr->GetPet(duel.ally.Guid))
            {
                stored->PacketInfo.Health = duel.ally.Health;
                if (stored->SaveInfo != BattlePets::BATTLE_PET_NEW) stored->SaveInfo = BattlePets::BATTLE_PET_CHANGED;
                // journal updates are sent after the duel.
            }
        duel.playerTeam[duel.activeSlot] = duel.ally;
        duel.ally = duel.playerTeam[uint8(slot)];
        duel.ally.Participated = true;
        duel.activeSlot = uint8(slot);
    }
    bool pass = moveType == 2 && (slot < 0 || uint8(slot) == duel.activeSlot) && abilityID == 0 && duel.ally.Health;
    bool captureAttempt = moveType == 3;
    if (duel.trainerBattle && captureAttempt) return;
    bool learned = false;
    for (auto const& entry : duel.ally.Abilities)
        if (entry.ID == uint32(abilityID))
        {
            learned = true;
            // The client disables these buttons. Play the round as a pass so a stale request cannot stall the battle.
            if (moveType == 1 && entry.Cooldown) pass = true;
        }
    if (!switchAttempt && !pass && !captureAttempt && (moveType != 1 || !learned)) return;
    bool const playerActs = !pass && !switchAttempt;
    bool const playerFirst = switchAttempt || ActsFirst(duel.ally, playerActs && !captureAttempt ? uint32(abilityID) : 0, duel.foe, replyAbility);
    StrikeResult attack, reply;
    uint32 captureEffectID = 0;
    bool captureSucceeded = false;
    bool captureThrown = false;
    auto throwTrap = [&]()
    {
        captureThrown = true;
        for (AbilityTurnRow const& turn : TurnsForAbility(duel.trapAbility))
            if (turn.BattlePetAbilityID == duel.trapAbility)
                for (AbilityEffectRow const& effectRow : EffectsForTurn(turn.ID))
                    if (effectRow.BattlePetAbilityTurnID == turn.ID && effectRow.BattlePetEffectPropertiesID == 25)
                    {
                        captureEffectID = effectRow.ID;
                        int64 chance = effectRow.Param[0] + int64(duel.trapFailures) * effectRow.Param[1];
                        captureSucceeded = roll_chance(int32(std::clamp<int64>(chance, 0, 100)));
                        break;
                    }
        if (captureSucceeded) {
            duel.captured = true;
            if (uint64(duel.foe.Health) * 100 < uint64(duel.foe.MaxHealth) * 5)
                if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(6571))
                    owner->CompletedAchievement(achievement);
            duel.foe.Health = 0;
        }
        else ++duel.trapFailures;
    };
    // A pet knocked out before its turn does not act.
    auto playerTurn = [&]()
    {
        if (!playerActs || !duel.ally.Health) return;
        if (captureAttempt) throwTrap();
        else attack = Strike(duel.ally, duel.foe, uint32(abilityID), playerFirst);
    };
    auto enemyTurn = [&]()
    {
        if (forcedReplacement || !replyAbility || !duel.foe.Health) return;
        reply = Strike(duel.foe, duel.ally, replyAbility, !playerFirst);
    };
    if (playerFirst) { playerTurn(); if (duel.foe.Health) enemyTurn(); }
    else { enemyTurn(); if (duel.foe.Health) playerTurn(); }
    if (!forcedReplacement)
    {
        // Pets on the bench recover too. The active pets are copies, written back to their teams below.
        TickCooldowns(duel.ally);
        TickCooldowns(duel.foe);
        for (CombatPet& pet : duel.playerTeam) if (pet.Slot != int8(duel.activeSlot)) TickCooldowns(pet);
        for (size_t i = 0; i < duel.trainerTeam.size(); ++i) if (i != duel.trainerActiveSlot) TickCooldowns(duel.trainerTeam[i]);
    }
    bool trainerSwitch = false;
    if (duel.trainerBattle && duel.trainerActiveSlot < duel.trainerTeam.size())
    {
        duel.trainerTeam[duel.trainerActiveSlot] = duel.foe;
        if (!duel.foe.Health)
            for (size_t nextSlot = 0; nextSlot < duel.trainerTeam.size(); ++nextSlot)
                if (duel.trainerTeam[nextSlot].Health)
                {
                    duel.trainerActiveSlot = uint8(nextSlot);
                    duel.foe = duel.trainerTeam[nextSlot];
                    duel.trainerTeam[nextSlot].Participated = true;
                    duel.foe.Participated = true;
                    trainerSwitch = true;
                    break;
                }
    }
    duel.playerTeam[duel.activeSlot] = duel.ally;
    bool noPlayerPetsAlive = std::none_of(duel.playerTeam.begin(), duel.playerTeam.end(), [](CombatPet const& pet) { return pet.Health != 0; });
    bool noTrainerPetsAlive = duel.trainerBattle && std::none_of(duel.trainerTeam.begin(), duel.trainerTeam.end(), [](CombatPet const& pet) { return pet.Health != 0; });
    bool done = noPlayerPetsAlive || (duel.trainerBattle ? noTrainerPetsAlive : !duel.foe.Health);
    duel.finished = done;
    WorldPacket result(SMSG_SCENE_OBJECT_PET_BATTLE_ROUND_RESULT, 112, CONNECTION_TYPE_REALM);
    result << duel.sceneGuid;
    size_t const sceneOffset = result.wpos();
    result << (round + (forcedReplacement ? 0 : 1)) << int8(!done && !duel.ally.Health ? 3 : 2) << uint32(int(attack.happened) + int(reply.happened) + int(captureThrown) + int(switchAttempt) + int(trainerSwitch));
    for (uint8 side = 0; side < 2; ++side)
        result << uint8(side == 0 ? (duel.ally.Health ? 0 : 9) : (duel.foe.Health ? 0 : 9)) << int8(side == 0 ? (duel.trapAbility && !done ? (duel.foe.Health && uint64(duel.foe.Health) * 100 <= uint64(duel.foe.MaxHealth) * 35 ? 1 : 4) : 0) : 2) << uint16(0);
    uint32 cooldownCount = uint32(duel.foe.Abilities.size());
    for (CombatPet const& pet : duel.playerTeam)
        cooldownCount += uint32(pet.Abilities.size());
    result << cooldownCount;
    std::vector<uint8> defeated;
    auto effect = [&](StrikeResult const& strike, uint16 sequence, uint8 caster, uint8 opponent) {
        Hit const& hit = strike.hit;
        uint8 const target = hit.OnSelf() ? caster : opponent;
        if (hit.aura && !(strike.flags & EVENT_FLAG_MISS)) { result << hit.effect << uint32(0) << uint16(0) << sequence; result << int32(1) << int32(caster) << uint8(1) << int32(1); result.WriteBits(1, 4); result.FlushBits(); result << int32(target) << int32(hit.effect) << int32(hit.auraAbility) << int32(hit.auraDuration) << int32(1); return; }
        // A miss reports the unchanged health.
        uint32 const hp = strike.targetHealth;
        result << hit.effect << uint32(strike.flags | (hp == 0 ? uint32(EVENT_FLAG_KILLED) : 0)) << uint16(0) << sequence;
        result << int32(0) << int32(caster) << uint8(1) << int32(1);
        result.WriteBits(3, 4);
        result.FlushBits();
        result << int32(target) << int32(hp);
        if (hp == 0 && std::find(defeated.begin(), defeated.end(), target) == defeated.end())
            defeated.push_back(target);
    };
    auto captureEvent = [&](uint16 sequence)
    {
        result << captureEffectID << uint32(captureSucceeded ? 0 : 2) << uint16(0) << sequence;
        result << int32(5) << int32(duel.activeSlot) << uint8(1) << int32(1);
        result.WriteBits(4, 4); result.FlushBits();
        result << int32(3) << int32(captureSucceeded);
    };
    uint16 sequence = 0;
    if (switchAttempt)
    {
        uint8 front = duel.activeSlot;
        result << uint32(0) << uint32(0) << uint16(0) << ++sequence;
        result << int32(4) << int32(front) << uint8(0) << int32(1);
        result.WriteBits(0, 4);
        result.FlushBits();
        result << int32(front);
    }
    auto writePlayerTurn = [&]()
    {
        if (captureThrown) captureEvent(++sequence);
        if (attack.happened) effect(attack, ++sequence, uint8(duel.activeSlot), foeCombatIndex);
    };
    if (playerFirst) writePlayerTurn();
    if (reply.happened) effect(reply, ++sequence, foeCombatIndex, uint8(duel.activeSlot));
    if (!playerFirst) writePlayerTurn();
    if (trainerSwitch)
    {
        uint8 const newFoeIndex = uint8(3 + duel.trainerActiveSlot);
        result << uint32(0) << uint32(0) << uint16(0) << ++sequence;
        result << int32(4) << int32(newFoeIndex) << uint8(0) << int32(1);
        result.WriteBits(0, 4);
        result.FlushBits();
        result << int32(newFoeIndex);
    }
    for (CombatPet const& pet : duel.playerTeam)
        for (ActiveAbility const& ability : pet.Abilities) result << int32(ability.ID) << int16(ability.Cooldown) << int16(0) << int8(ability.Index) << uint8(pet.Slot);
    for (ActiveAbility const& ability : duel.foe.Abilities) result << int32(ability.ID) << int16(ability.Cooldown) << int16(0) << int8(ability.Index) << uint8(3 + duel.trainerActiveSlot);
    result.WriteBits(defeated.size(), 3);
    result.FlushBits();
    for (uint8 defeatedPet : defeated) result << defeatedPet;
    struct FinalPetOffset { ObjectGuid Guid; size_t Offset; };
    std::vector<FinalPetOffset> finalPetFieldOffsets;
    WorldPacket finalData(SMSG_SCENE_OBJECT_PET_BATTLE_FINAL_ROUND, 100, CONNECTION_TYPE_REALM);
    finalData << duel.sceneGuid;
    size_t const finalOffset = finalData.wpos();
    if (done && !noPlayerPetsAlive && (duel.trainerBattle ? noTrainerPetsAlive : !duel.foe.Health))
        if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr(); mgr && mgr->HasJournalLock())
            if (BattlePets::BattlePet* pet = mgr->GetPet(duel.ally.Guid))
            {
                int32 const levelDifference = int32(duel.foe.Level) - int32(duel.ally.Level);
                duel.xpAwarded = pet->PacketInfo.Level < BattlePets::MAX_BATTLE_PET_LEVEL && levelDifference >= -5 && levelDifference <= 4;
            }
    if (done)
    {
        finalData.WriteBit(false); // not abandoned
        finalData.WriteBit(false); // reference format: no optional battle result payload
        finalData.WriteBit(!noPlayerPetsAlive && (duel.trainerBattle ? noTrainerPetsAlive : !duel.foe.Health)); // player won
        finalData.WriteBit(noPlayerPetsAlive); // player lost
        finalData.FlushBits();
        if (duel.activeSlot < duel.playerTeam.size()) duel.playerTeam[duel.activeSlot] = duel.ally;
        bool const playerWon = !noPlayerPetsAlive && (duel.trainerBattle ? noTrainerPetsAlive : !duel.foe.Health);
        if (playerWon)
        {
            if (Player* player = session->GetPlayer())
            {
                player->UpdateCriteria(CriteriaType::WinPetBattle);
                if (duel.trainerBattle)
                {
                    player->KilledMonsterCredit(duel.trainerEntry);
                    player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_WINPETBATTLEAGAINSTNPC, int32(duel.trainerEntry), 1);
                    player->UpdateCriteria(CriteriaType::WinPetBattle, duel.trainerEntry); // Only this trainer's criteria-tree leaf.
                    if (duel.trainerEntry == 66520) { player->KilledMonsterCredit(66495); player->KilledMonsterCredit(66496); player->KilledMonsterCredit(66497); }
                }
                else player->KilledMonsterCredit(65355);
                bool hasLevelThreePet = false;
                for (CombatPet const& teamPet : duel.playerTeam)
                    if (teamPet.Level >= 3) { hasLevelThreePet = true; break; }
                if (hasLevelThreePet) player->KilledMonsterCredit(65876);
            }
        }
        for (CombatPet& participant : duel.playerTeam)
        {
            int32 const levelDifference = int32(duel.foe.Level) - int32(participant.Level);
            participant.XpAwarded = playerWon && participant.Participated && participant.Level < BattlePets::MAX_BATTLE_PET_LEVEL && levelDifference >= -5 && levelDifference <= 4;
        }
        finalData << int32(0) << int32(0) << int32(duel.playerTeam.size() + (duel.trainerBattle ? duel.trainerTeam.size() : 1));
        auto writePet = [&](CombatPet const& pet, uint8 index)
        {
            finalData << pet.Guid;
            size_t const fieldsOffset = finalData.wpos();
            finalData << pet.Level << pet.XP << int32(pet.Health) << int32(pet.MaxHealth) << pet.Level << index;
            finalPetFieldOffsets.push_back({ pet.Guid, fieldsOffset });
            finalData.WriteBit(duel.captured && duel.ally.Health && !duel.foe.Health && index == 3);
            finalData.WriteBit(pet.Participated);
            finalData.WriteBit(false);
            finalData.WriteBit(pet.XpAwarded); // client progress bar
            finalData.FlushBits();
        };
        for (CombatPet const& participant : duel.playerTeam) writePet(participant, uint8(participant.Slot));
        if (duel.trainerBattle) for (CombatPet const& trainerPet : duel.trainerTeam) writePet(trainerPet, uint8(3 + trainerPet.Slot)); else writePet(duel.foe, 3);
    }
    if (!forcedReplacement) ++duel.turn;
    // report the KO in the round and the switch after selection.
    WorldPacket standardRoundResult((forcedReplacement || trainerSwitch) ? SMSG_PET_BATTLE_REPLACEMENTS_MADE : SMSG_PET_BATTLE_ROUND_RESULT, result.size() - sceneOffset, CONNECTION_TYPE_REALM);
    standardRoundResult.append(result.data() + sceneOffset, result.size() - sceneOffset);
    // snapshot combat health without sending journal packets mid-battle.
    duel.lastRoundReply = standardRoundResult;
    std::vector<CombatPet> journalHealthSnapshot = duel.playerTeam;
    if (duel.activeSlot < journalHealthSnapshot.size()) journalHealthSnapshot[duel.activeSlot] = duel.ally;
    guard.unlock();
    session->SendPacket(&standardRoundResult);
    if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr(); mgr)
        for (CombatPet const& combatPet : journalHealthSnapshot)
            if (BattlePets::BattlePet* stored = mgr->GetPet(combatPet.Guid))
            {
                stored->PacketInfo.Health = std::min(combatPet.Health, stored->PacketInfo.MaxHealth);
                if (stored->SaveInfo != BattlePets::BATTLE_PET_NEW) stored->SaveInfo = BattlePets::BATTLE_PET_CHANGED;
            }
    // publish journal HP after the attack impact animation.
    if (!done)
    {
    if (Player* syncOwner = session->GetPlayer())
    {
        ObjectGuid syncOwnerGuid = syncOwner->GetGUID();
        ObjectGuid syncSceneGuid = duel.sceneGuid;
        std::vector<ObjectGuid> syncPetGuids;
        for (CombatPet const& combatPet : journalHealthSnapshot) syncPetGuids.push_back(combatPet.Guid);
        syncOwner->m_Events.AddEventAtOffset([syncOwnerGuid, syncSceneGuid, syncPetGuids = std::move(syncPetGuids)]()
        {
            if (Player* onlineOwner = ObjectAccessor::FindPlayer(syncOwnerGuid))
            {
                bool sceneStillActive = false;
                {
                    std::lock_guard<std::mutex> sceneGuard(UpdateMutex);
                    auto activeScene = ActiveScenes.find(syncOwnerGuid.GetCounter());
                    sceneStillActive = activeScene != ActiveScenes.end() && activeScene->second == syncSceneGuid;
                }
                if (!sceneStillActive) return;
                if (WorldSession* onlineSession = onlineOwner->GetSession())
                    if (BattlePets::BattlePetMgr* mgr = onlineSession->GetBattlePetMgr(); mgr)
                        for (ObjectGuid petGuid : syncPetGuids)
                            if (BattlePets::BattlePet* stored = mgr->GetPet(petGuid))
                            {
                                std::array<std::reference_wrapper<BattlePets::BattlePet const>, 1> updates = { *stored };
                                mgr->SendUpdates(updates, false);
                            }
            }
        }, Milliseconds(2500));
    }
    }
    if (done)
    {
        if (BattlePets::BattlePetMgr* mgr = session->GetBattlePetMgr(); mgr)
        {
            std::vector<ObjectGuid> xpUpdatedPetGuids;
            if (BattlePets::BattlePet* pet = mgr->GetPet(duel.ally.Guid))
            {
                // Award XP to every pet that actually entered the battle, including pets later switched out.
                if (duel.ally.Health && !duel.foe.Health && mgr->HasJournalLock())
                    for (CombatPet const& participant : duel.playerTeam)
                        if (participant.XpAwarded)
                            if (BattlePets::BattlePet* participantPet = mgr->GetPet(participant.Guid))
                            {
                                int32 const levelDifference = int32(duel.foe.Level) - int32(participant.Level);
                                uint32 const xp = (uint32(participant.Level) + 9) * uint32(std::max<int32>(1, levelDifference + 5));
                                uint16 const oldLevel = participantPet->PacketInfo.Level;
                                mgr->GrantBattlePetExperience(participant.Guid, uint16(xp), BattlePets::BattlePetXpSource::PetBattle);
                                // GrantBattlePetExperience already sends the journal update.
                                if (BattlePets::BattlePet* updatedPet = mgr->GetPet(participant.Guid))
                                {
                                    if (updatedPet->PacketInfo.Level == participant.Level)
                                        updatedPet->PacketInfo.Health = participant.Health < updatedPet->PacketInfo.MaxHealth ? participant.Health : updatedPet->PacketInfo.MaxHealth;
                                    xpUpdatedPetGuids.push_back(participant.Guid);
                                    for (CombatPet& combatState : duel.playerTeam)
                                        if (combatState.Guid == participant.Guid)
                                        {
                                            combatState.Level = updatedPet->PacketInfo.Level;
                                            combatState.XP = updatedPet->PacketInfo.Exp;
                                            combatState.Health = updatedPet->PacketInfo.Health;
                                            combatState.MaxHealth = updatedPet->PacketInfo.MaxHealth;
                                            if (combatState.Guid == duel.ally.Guid) duel.ally = combatState;
                                            break;
                                        }
                                    for (FinalPetOffset const& fields : finalPetFieldOffsets)
                                        if (fields.Guid == participant.Guid)
                                        {
                                            finalData.put(fields.Offset, updatedPet->PacketInfo.Level);
                                            finalData.put(fields.Offset + sizeof(uint16), updatedPet->PacketInfo.Exp);
                                            finalData.put(fields.Offset + sizeof(uint16) * 2, int32(updatedPet->PacketInfo.Health));
                                            finalData.put(fields.Offset + sizeof(uint16) * 2 + sizeof(int32), int32(updatedPet->PacketInfo.MaxHealth));
                                            finalData.put(fields.Offset + sizeof(uint16) * 2 + sizeof(int32) * 2, updatedPet->PacketInfo.Level);
                                            break;
                                        }
                                }
                                if (oldLevel < 3 && participantPet->PacketInfo.Level >= 3)
                                    if (Player* questPlayer = session->GetPlayer()) questPlayer->KilledMonsterCredit(65876);
                                QueuePetXpAnnouncement(session, participant, xp, oldLevel, participantPet->PacketInfo.Level, xpAnnouncements);
                                if (!xpAnnouncements.empty())
                                    if (Player* recipient = session->GetPlayer())
                                    {
                                        ObjectGuid recipientGuid = recipient->GetGUID();
                                        std::string journalMessage = xpAnnouncements.back();
                                        recipient->m_Events.AddEventAtOffset([recipientGuid, journalMessage = std::move(journalMessage)]()
                                        {
                                            if (Player* onlineRecipient = ObjectAccessor::FindPlayer(recipientGuid))
                                                if (WorldSession* recipientSession = onlineRecipient->GetSession())
                                                    SendPetBattleLogMessage(recipientSession, journalMessage);
                                        }, Milliseconds(8000));
                                    }
                                duel.xpAwarded = true;
                            }
                pet->PacketInfo.Health = duel.ally.Health;
                if (pet->SaveInfo != BattlePets::BATTLE_PET_NEW)
                    pet->SaveInfo = BattlePets::BATTLE_PET_CHANGED;
                if (std::find(xpUpdatedPetGuids.begin(), xpUpdatedPetGuids.end(), pet->PacketInfo.Guid) == xpUpdatedPetGuids.end())
                {
                    std::array<std::reference_wrapper<BattlePets::BattlePet const>, 1> updates = { *pet };
                    mgr->SendUpdates(updates, false);
                }
                if (!duel.ally.Health) mgr->DismissPet();
            }
            // persist bench health only after the battle round is over.
            for (CombatPet const& combatPet : duel.playerTeam)
                if (combatPet.Guid != duel.ally.Guid)
                    if (BattlePets::BattlePet* stored = mgr->GetPet(combatPet.Guid))
                    {
                        stored->PacketInfo.Health = combatPet.Health;
                        if (stored->SaveInfo != BattlePets::BATTLE_PET_NEW)
                            stored->SaveInfo = BattlePets::BATTLE_PET_CHANGED;
                        if (std::find(xpUpdatedPetGuids.begin(), xpUpdatedPetGuids.end(), stored->PacketInfo.Guid) == xpUpdatedPetGuids.end())
                        {
                        std::array<std::reference_wrapper<BattlePets::BattlePet const>, 1> updates = { *stored };
                        mgr->SendUpdates(updates, false);
                        }
                    }
            if (Player* owner = session->GetPlayer())
                if (Creature* summoned = owner->GetSummonedBattlePet())
                    for (CombatPet const& combatPet : duel.playerTeam)
                        if (combatPet.Guid == summoned->GetBattlePetCompanionGUID() && !combatPet.Health)
                            mgr->DismissPet();
        }
        WorldPacket standardFinalRound(SMSG_PET_BATTLE_FINAL_ROUND, finalData.size() - finalOffset, CONNECTION_TYPE_REALM);
        standardFinalRound.append(finalData.data() + finalOffset, finalData.size() - finalOffset);
        // The end is sent once, without the SceneObject header.
        session->SendPacket(&standardFinalRound);
        // wait for the capture animation before sending the pet-added toast.
        if (duel.captured && duel.ally.Health && !duel.foe.Health)
            if (Player* owner = session->GetPlayer())
                    if (sBattlePetSpeciesStore.LookupEntry(duel.foe.Species))
                    {
                        ObjectGuid ownerGuid = owner->GetGUID();
                        uint32 speciesId = duel.foe.Species;
                        uint32 displayId = duel.foe.Display;
                        uint16 breedId = duel.foe.Breed;
                        BattlePets::BattlePetBreedQuality quality = BattlePets::BattlePetBreedQuality(duel.foe.Quality);
                        uint16 petLevel = duel.foe.Level;
                        owner->m_Events.AddEventAtOffset([ownerGuid, speciesId, displayId, breedId, quality, petLevel]()
                        {
                            if (Player* onlineOwner = ObjectAccessor::FindPlayer(ownerGuid))
                                if (WorldSession* ownerSession = onlineOwner->GetSession())
                                    if (BattlePets::BattlePetMgr* ownerMgr = ownerSession->GetBattlePetMgr(); ownerMgr)
                                        if (BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(speciesId))
                                        {
                                            uint8 const ownedBefore = ownerMgr->GetPetCount(species, ownerGuid);
                                            ownerMgr->AddPet(speciesId, displayId, breedId, quality, petLevel);
                                            if (ownerMgr->GetPetCount(species, ownerGuid) > ownedBefore)
                                            {
                                                onlineOwner->KilledMonsterCredit(65356);
                                                onlineOwner->UpdateCriteria(CriteriaType::AccountObtainPetThroughBattle, speciesId);
                                                onlineOwner->UpdateCriteria(CriteriaType::PlayerObtainPetThroughBattle, speciesId);
                                                if (quality == BattlePets::BattlePetBreedQuality::Rare) onlineOwner->UpdateCriteria(CriteriaType::AccountObtainPetThroughBattle, 21238);
                                                uint32 captureAchievementId = quality == BattlePets::BattlePetBreedQuality::Rare ? 7462 : quality == BattlePets::BattlePetBreedQuality::Uncommon ? 7465 : 0;
                                                if (captureAchievementId)
                                                    if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(captureAchievementId))
                                                        onlineOwner->CompletedAchievement(achievement);
                                            }
                                        }
                        }, Milliseconds(4000));
                    }
        // Repost rewards to the general chat log ten seconds after the battle ends.
        if (!xpAnnouncements.empty())
            if (Player* recipient = session->GetPlayer())
            {
                ObjectGuid recipientGuid = recipient->GetGUID();
                std::vector<std::string> delayedAnnouncements = xpAnnouncements;
                recipient->m_Events.AddEventAtOffset([recipientGuid, delayedAnnouncements = std::move(delayedAnnouncements)]()
                {
                    if (Player* onlineRecipient = ObjectAccessor::FindPlayer(recipientGuid))
                        if (WorldSession* recipientSession = onlineRecipient->GetSession())
                            for (std::string const& message : delayedAnnouncements)
                                SendPetBattleGeneralMessage(recipientSession, message);
                }, Milliseconds(10000));
            }
    }
}
void HandleReplaceFrontPet(WorldSession* session, WorldPacket const& incoming)
{
    if (!session || incoming.GetOpcode() != CMSG_PET_BATTLE_REPLACE_FRONT_PET)
        return;
    WorldPacket request(incoming);
    uint32 prefix = incoming.size() >= sizeof(uint32) ? uint32(incoming[0]) | (uint32(incoming[1]) << 8) | (uint32(incoming[2]) << 16) | (uint32(incoming[3]) << 24) : 0;
    size_t offset = prefix == incoming.GetOpcode() ? sizeof(uint32) : 0;
    if (incoming.size() <= offset)
        return;
    request.rpos(offset);
    int8 frontPet = -1;
    request >> frontPet;
    if (frontPet < 0 || frontPet > 2)
        return;
    Player* player = session->GetPlayer();
    if (!player)
        return;
    int32 round = -1;
    {
        std::lock_guard<std::mutex> lock(UpdateMutex);
        auto it = Duels.find(player->GetGUID().GetCounter());
        if (it == Duels.end() || it->second.finished)
            return;
        if (it->second.ally.Health)
        {
            return;
        }
        round = it->second.turn;
    }
    WorldPacket input(CMSG_PET_BATTLE_INPUT, 19, CONNECTION_TYPE_REALM);
    input << uint32(2) << int8(frontPet) << uint32(0) << uint8(0) << int32(0) << int32(round);
    input.WriteBit(false);
    input.FlushBits();
    HandleInput(session, input);
}

void Abandon(Player* player)
{
    {
        std::lock_guard<std::mutex> lock(UpdateMutex);
        uint64 const playerKey = player->GetGUID().GetCounter();
        if (!ActiveScenes.contains(playerKey) && !Duels.contains(playerKey))
            return;
    }

    WorldPacket quit(CMSG_PET_BATTLE_QUIT_NOTIFY, 0, CONNECTION_TYPE_REALM);
    HandleExit(player->GetSession(), quit);
}
}
