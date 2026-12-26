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


#include "PetBattleCombat.h"
#include "BattlePetMgr.h"
#include "DB2LoadInfo.h"
#include "DB2Store.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "Random.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_set>

namespace PetBattles
{
namespace
{
#pragma pack(push, 1)
struct TypeModifierRow { uint32 ID; int32 Unknown; int8 AttackerType; int8 DefenderType; float Modifier; };
struct AbilityStateRow { uint32 ID; uint32 BattlePetStateID; int32 Value; uint32 BattlePetAbilityID; };
#pragma pack(pop)

constexpr DB2FieldMeta AbilityTurnFields[6] =
{
    { false, FT_INT, "ID" }, { false, FT_SHORT, "BattlePetAbilityID" },
    { false, FT_BYTE, "OrderIndex" }, { false, FT_BYTE, "TurnTypeEnum" },
    { false, FT_BYTE, "EventTypeEnum" }, { false, FT_SHORT, "BattlePetVisualID" }
};
constexpr DB2LoadInfo AbilityTurnLoadInfo{ AbilityTurnFields, 6, &BattlePetAbilityTurnMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
constexpr DB2FieldMeta AbilityEffectFields[12] =
{
    { false, FT_INT, "ID" }, { false, FT_SHORT, "BattlePetAbilityTurnID" }, { false, FT_BYTE, "OrderIndex" },
    { false, FT_SHORT, "BattlePetEffectPropertiesID" }, { false, FT_SHORT, "AuraBattlePetAbilityID" }, { false, FT_SHORT, "BattlePetVisualID" },
    { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" },
    { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }, { true, FT_SHORT, "Param" }
};
constexpr DB2LoadInfo AbilityEffectLoadInfo{ AbilityEffectFields, 12, &BattlePetAbilityEffectMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
constexpr DB2FieldMeta TypeModifierFields[5] =
{
    { false, FT_INT, "ID" }, { true, FT_INT, "Unknown" }, { true, FT_BYTE, "AttackerType" },
    { true, FT_BYTE, "DefenderType" }, { false, FT_FLOAT, "Modifier" }
};
constexpr DB2LoadInfo TypeModifierLoadInfo{ TypeModifierFields, 5, &BattlePetTypeModifierMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };
constexpr DB2FieldMeta AbilityStateFields[4] =
{
    { false, FT_INT, "ID" }, { false, FT_INT, "BattlePetStateID" }, { true, FT_INT, "Value" }, { false, FT_INT, "BattlePetAbilityID" }
};
constexpr DB2LoadInfo AbilityStateLoadInfo{ AbilityStateFields, 4, &BattlePetAbilityStateMeta::Instance, HOTFIX_SEL_BATTLE_PET_ABILITY };

constexpr size_t MAX_PET_FAMILIES = 10;
constexpr size_t MAX_TEAM_PETS = 3;

using StateList = std::vector<std::pair<uint32, int32>>;
std::unordered_map<uint32, std::vector<AbilityTurnRow>> TurnsByAbility;
std::unordered_map<uint32, std::vector<AbilityEffectRow>> EffectsByTurn;
std::unordered_map<uint32, StateList> StatesByAbility;
std::unordered_map<uint32, StateList> StatesBySpecies;
std::array<std::array<float, MAX_PET_FAMILIES>, MAX_PET_FAMILIES> FamilyModifiers;

StateList const& AuraStates(uint32 abilityId)
{
    static StateList const empty;
    auto it = StatesByAbility.find(abilityId);
    return it == StatesByAbility.end() ? empty : it->second;
}

int32 AuraState(uint32 abilityId, uint32 state)
{
    int32 value = 0;
    for (auto const& [id, amount] : AuraStates(abilityId))
        if (id == state) value += amount;
    return value;
}

// BattlePetState.db2
enum PetState : uint32
{
    STATE_IS_DEAD                 = 1,
    STATE_STAT_SPEED              = 20,
    STATE_IS_POISONED             = 21,
    STATE_MOD_DAMAGE_DEALT        = 23,
    STATE_MOD_DAMAGE_TAKEN        = 24,
    STATE_MOD_SPEED               = 25,
    STATE_WAS_DAMAGED_THIS_TURN   = 28,
    STATE_UNTARGETABLE            = 29,
    STATE_LAST_HIT_TAKEN          = 31,
    STATE_LAST_HIT_DEALT          = 32,
    STATE_IS_BURNING              = 34,
    STATE_TURN_LOCK               = 35,
    STATE_SWAP_OUT_LOCK           = 36,
    STATE_CRIT_CHANCE             = 40,
    STATE_ACCURACY                = 41,
    STATE_IS_CHILLED              = 52,
    STATE_WEATHER_FIRST           = 53,
    STATE_WEATHER_LAST            = 63,
    STATE_MOD_HEALING_DEALT       = 65,
    STATE_MOD_HEALING_TAKEN       = 66,
    STATE_UNKILLABLE              = 68,
    STATE_IS_OBJECT               = 69,
    STATE_FLAT_DAMAGE_TAKEN       = 71,
    STATE_FLAT_DAMAGE_DEALT       = 72,
    STATE_DODGE                   = 73,
    STATE_BLOCKED_ATTACK_COUNT    = 74,
    STATE_IS_BLIND                = 82,
    STATE_FAMILY_DAMAGE_DEALT     = 87,
    STATE_FAMILY_ID               = 89,
    STATE_BLOCKS_BOTH_SIDES       = 123,
    STATE_DEALT_DAMAGE_THIS_ROUND = 127,
    STATE_DEALT_KILLING_BLOW      = 302,
    STATE_CRIT_DAMAGE_BONUS       = 314,
    STATE_PERIODIC_DAMAGE_TAKEN   = 202
};

// Events of triggered turns, PROC_ON_* in the client
enum AbilityEvent : uint8
{
    ABILITY_EVENT_APPLY           = 0,
    ABILITY_EVENT_DAMAGE_TAKEN    = 1,
    ABILITY_EVENT_DAMAGE_DEALT    = 2,
    ABILITY_EVENT_AURA_REMOVED    = 5,
    ABILITY_EVENT_ROUND_START     = 6,
    ABILITY_EVENT_ROUND_END       = 7,
    ABILITY_EVENT_ABILITY         = 9,
    ABILITY_EVENT_SWAP_IN         = 10,
    ABILITY_EVENT_SWAP_OUT        = 11,
    ABILITY_EVENT_ROUND_END_LATE  = 12,
    ABILITY_EVENT_NONE            = 255         // of normal turns
};

constexpr uint8 TURN_TYPE_NORMAL = 0;
constexpr uint8 TURN_TYPE_TRIGGERED = 1;
constexpr uint32 AURA_SPEED_PRIORITY = 853;     // "Server Only"
constexpr uint16 ABILITY_IN_USE = 0xFFFF;       // cooldown while the ability is being used
constexpr int32 ACCURACY_LOSS_PER_LEVEL = 2;
constexpr int32 BASE_CRIT_CHANCE = 5;
constexpr int32 CRIT_DAMAGE_BONUS = 50;

// The data repeats an effect once per pet of the team, but also once per hit of multi hit abilities.
// These are the abilities whose tooltip says that the repeated effects are for different pets.
std::unordered_set<uint32> const TeamAbilities =
{
    120, 188, 230, 252, 258, 298, 299, 319, 321, 366, 387, 404, 419, 527, 533, 539, 644, 649, 768, 774, 920, 922, 923, 964, 979, 980,
    1010, 1013, 1025, 1031, 1035, 1040, 1051, 1101, 1344, 1367, 1397, 1517, 1531, 1587, 1594, 1679, 1736, 1738, 1761, 1762, 1764, 1810,
    1954, 1956, 1966, 1989, 2064, 2086, 2087, 2089, 2104, 2229, 2248, 2292, 2293, 2303, 2309, 2312, 2346, 2347, 2348, 2351, 2356, 2364,
    2365, 2376, 2378, 2385, 2410, 2417, 2420, 2429, 2455, 2457, 2458, 2482, 2483, 2503, 2523, 2539
};
constexpr uint32 ABILITY_TYMPANIC_TANTRUM = 387;    // lists the front pet last

// Auras that stay with the team's front position when pets swap. Objects always do, these are told by their tooltip.
std::unordered_set<uint32> const FrontPositionAuras =
{
    166, 213, 231, 351, 395, 399, 401, 417, 487, 502, 512, 601, 605, 613, 623, 627, 639, 641, 682, 683, 721, 785, 911, 986, 1033, 1061,
    1092, 1628, 1918, 2063, 2100, 2235, 2256, 2290, 2357, 2359
};

// Forced swaps normally hit the opponent, these swap the user's own team.
std::unordered_set<uint32> const SelfSwapAbilities = { 1103, 1337, 1378, 1594, 1597, 1670, 1989, 2484 };
constexpr uint32 AURA_APOCALYPSE_OWN_TEAM = 682;
constexpr uint32 ABILITY_DISRUPTION = 1123;         // cleanses the enemy instead of the user

// BattlePetAbility.PetTypeEnum and BattlePetSpecies.PetTypeEnum
enum PetFamilies : int8
{
    FAMILY_HUMANOID, FAMILY_DRAGONKIN, FAMILY_FLYING, FAMILY_UNDEAD, FAMILY_CRITTER,
    FAMILY_MAGIC, FAMILY_ELEMENTAL, FAMILY_BEAST, FAMILY_AQUATIC, FAMILY_MECHANICAL
};

// BattlePetState.db2 Passive_*, by family. A species or an ability that sets one to 0 turns the passive off.
constexpr std::array<uint32, MAX_PET_FAMILIES> PassiveStates = { 44, 46, 45, 50, 42, 49, 47, 43, 51, 48 };

// The passives are described in BattlePetAbility.db2, but not when they apply.
constexpr uint32 AURA_BEAST = 237;              // +25% damage
constexpr uint32 AURA_FLYING = 239;             // +50% speed
constexpr uint32 AURA_UNDEAD = 242;             // cannot die, -25% damage, kills its holder when it ends
constexpr uint32 AURA_MECHANICAL = 244;         // shows that Failsafe was used
constexpr uint32 AURA_DRAGONKIN = 245;          // +50% damage
constexpr uint32 ABILITY_FAILSAFE = 723;
constexpr uint32 ABILITY_DAMNED = 724;
constexpr uint32 ABILITY_RECOVERY = 726;
constexpr uint32 ABILITY_MURDER_THE_INNOCENT = 2210;
constexpr double MAGIC_MAX_DAMAGE = 0.35;       // of the maximum health, per hit
constexpr double AQUATIC_PERIODIC_TAKEN = 0.5;
constexpr double AQUATIC_PERIODIC_DEALT = 1.25;

bool IsPassiveAura(uint32 abilityId)
{
    return abilityId == AURA_BEAST || abilityId == AURA_FLYING || abilityId == AURA_UNDEAD || abilityId == AURA_MECHANICAL || abilityId == AURA_DRAGONKIN;
}

// Weather effects that Elemental pets ignore.
bool IsHarmfulWeatherState(uint32 state, int32 value)
{
    switch (state)
    {
        case STATE_IS_POISONED: case STATE_IS_BURNING: case STATE_IS_CHILLED: case STATE_IS_BLIND:
            return true;
        case STATE_ACCURACY: case STATE_MOD_HEALING_TAKEN: case STATE_MOD_HEALING_DEALT: case STATE_MOD_DAMAGE_DEALT: case STATE_MOD_SPEED:
            return value < 0;
        case STATE_MOD_DAMAGE_TAKEN: case STATE_FLAT_DAMAGE_TAKEN:
            return value > 0;
        default:
            return false;
    }
}

// Attacks that hit from a distance in time or from the field are not flagged as damage over time.
bool IsDamageOverTime(AbilityEffectRow const& row)
{
    switch (row.BattlePetEffectPropertiesID)
    {
        case 24: case 179: case 62: case 68: case 363:
            return row.Param[2] == 1;
        case 29: case 169: case 96: case 170:
            return row.Param[4] == 1;
        default:
            return false;
    }
}

uint8 LastTurn(uint32 abilityId)
{
    uint8 last = 0;
    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
        if (turn.TurnTypeEnum == TURN_TYPE_NORMAL) last = std::max(last, turn.OrderIndex);
    return last;
}

int8 AbilityFamily(uint32 abilityId)
{
    BattlePetAbilityEntry const* ability = sBattlePetAbilityStore.LookupEntry(abilityId);
    return ability ? ability->PetTypeEnum : int8(-1);
}

int8 PetFamily(CombatPet const& pet)
{
    BattlePetSpeciesEntry const* species = sBattlePetSpeciesStore.LookupEntry(pet.Species);
    return species ? species->PetTypeEnum : int8(-1);
}

float FamilyModifier(uint32 abilityId, CombatPet const& target)
{
    int8 const attacker = AbilityFamily(abilityId), defender = PetFamily(target);
    if (attacker < 0 || size_t(attacker) >= MAX_PET_FAMILIES || defender < 0 || size_t(defender) >= MAX_PET_FAMILIES) return 1.0f;
    return FamilyModifiers[attacker][defender];
}

// Bonestorm and its stronger versions pay for their damage with a share of the user's health.
bool CostsHealth(uint32 abilityId) { return abilityId == 649 || abilityId == 1761 || abilityId == 1762; }

bool HasMechanicalUse(uint16 type) { return type != 22 && type != 116 && type != 136 && type != 158 && type != 159; }
}

std::vector<AbilityTurnRow> const& TurnsForAbility(uint32 abilityId)
{
    static std::vector<AbilityTurnRow> const empty;
    auto it = TurnsByAbility.find(abilityId);
    return it == TurnsByAbility.end() ? empty : it->second;
}

std::vector<AbilityEffectRow> const& EffectsForTurn(uint32 turnId)
{
    static std::vector<AbilityEffectRow> const empty;
    auto it = EffectsByTurn.find(turnId);
    return it == EffectsByTurn.end() ? empty : it->second;
}

void LoadCombatData(std::string const& path, LocaleConstant locale)
{
    for (auto& row : FamilyModifiers) row.fill(1.0f);

    DB2Storage<AbilityTurnRow> turnStore("BattlePetAbilityTurn.db2", &AbilityTurnLoadInfo);
    turnStore.Load(path, locale);
    for (AbilityTurnRow const* row : turnStore)
        if (row) TurnsByAbility[row->BattlePetAbilityID].push_back(*row);
    DB2Storage<AbilityEffectRow> effectStore("BattlePetAbilityEffect.db2", &AbilityEffectLoadInfo);
    effectStore.Load(path, locale);
    for (AbilityEffectRow const* row : effectStore)
        if (row) EffectsByTurn[row->BattlePetAbilityTurnID].push_back(*row);
    for (auto& [ability, turns] : TurnsByAbility) std::ranges::stable_sort(turns, {}, [](AbilityTurnRow const& row) { return row.OrderIndex; });
    for (auto& [turn, effects] : EffectsByTurn) std::ranges::stable_sort(effects, {}, [](AbilityEffectRow const& row) { return row.OrderIndex; });

    DB2Storage<TypeModifierRow> modifierStore("BattlePetTypeModifier.db2", &TypeModifierLoadInfo);
    modifierStore.Load(path, locale);
    for (TypeModifierRow const* row : modifierStore)
        if (row && row->AttackerType >= 0 && size_t(row->AttackerType) < MAX_PET_FAMILIES && row->DefenderType >= 0 && size_t(row->DefenderType) < MAX_PET_FAMILIES)
            FamilyModifiers[row->AttackerType][row->DefenderType] = row->Modifier;

    DB2Storage<AbilityStateRow> stateStore("BattlePetAbilityState.db2", &AbilityStateLoadInfo);
    stateStore.Load(path, locale);
    for (AbilityStateRow const* row : stateStore)
        if (row) StatesByAbility[row->BattlePetAbilityID].emplace_back(row->BattlePetStateID, row->Value);

    for (BattlePetSpeciesStateEntry const* row : sBattlePetSpeciesStateStore)
        if (row->BattlePetStateID > STATE_STAT_SPEED) // stats are already part of the pet
            StatesBySpecies[row->BattlePetSpeciesID].emplace_back(row->BattlePetStateID, row->Value);
}

// Who does what to whom while a turn's effects run.
struct CombatRound::Context
{
    uint32 Ability = 0;         // ability or aura the effects belong to
    uint16 Aura = 0;            // instance, for effects of auras
    uint8 Caster = 0;           // pet whose power and accuracy count
    uint8 Self = 0;             // target of friendly effects
    uint8 Enemy = 0;            // target of hostile effects
    double Bonus = 1.0;
    bool Periodic = false;
    bool DamageOverTime = false;
    bool Weather = false;
    bool Drain = false;         // hostile aura, its healing goes to the caster
    bool Triggered = false;     // runs in response to an event
    bool LastHit = true;
    bool OnMiss = false;        // the rest of the turn is the penalty for missing
    bool Shown = false;
    uint32 LastDamage = 0;
};

CombatRound::CombatRound(std::vector<CombatPet>& allies, uint8 activeAlly, std::vector<CombatPet>& enemies, uint8 activeEnemy, CombatState& state)
    : _teams{ &allies, &enemies }, _active{ activeAlly, activeEnemy }, _state(state)
{
    UpdatePassives();
}

CombatPet* CombatRound::Find(uint8 pboid) const
{
    if (!IsPet(pboid)) return nullptr;
    std::vector<CombatPet>& team = *_teams[SideOf(pboid)];
    uint8 const index = pboid % 3;
    return index < team.size() ? &team[index] : nullptr;
}

CombatAura* CombatRound::FindAura(uint32 instance)
{
    auto it = std::ranges::find(_state.Auras, instance, &CombatAura::Instance);
    return it == _state.Auras.end() ? nullptr : &*it;
}

// Team auras only affect the front pet.
bool CombatRound::Affects(CombatAura const& aura, uint8 pboid) const
{
    if (aura.Holder == pboid) return true;
    if (pboid != Front(SideOf(pboid))) return false;
    return aura.Holder == PBOID_WEATHER || aura.Holder == PadOf(SideOf(pboid));
}

int64 CombatRound::GetState(uint8 pboid, uint32 state) const
{
    CombatPet const* pet = Find(pboid);
    if (!pet) return 0;
    if (state == STATE_IS_DEAD) return pet->Health ? 0 : 1;
    int64 value = 0;
    if (auto it = pet->States.find(state); it != pet->States.end()) value += it->second;
    if (auto it = StatesBySpecies.find(pet->Species); it != StatesBySpecies.end())
        for (auto const& [id, amount] : it->second)
            if (id == state) value += amount;
    for (CombatAura const& aura : _state.Auras)
        if (Affects(aura, pboid))
            if (int32 const amount = AuraState(aura.Ability, state))
                if (aura.Holder != PBOID_WEATHER || !IsHarmfulWeatherState(state, amount) || !HasPassive(pboid, FAMILY_ELEMENTAL)) value += amount;
    return value;
}

int64 CombatRound::GetSpeed(uint8 pboid) const
{
    CombatPet const* pet = Find(pboid);
    if (!pet) return 0;
    return int64(pet->Speed) * std::max<int64>(0, 100 + GetState(pboid, STATE_MOD_SPEED)) / 100 + GetState(pboid, STATE_STAT_SPEED);
}

double CombatRound::AttackBonus(uint8 pboid) const
{
    CombatPet const* pet = Find(pboid);
    return pet ? 1.0 + pet->Power / 20.0 : 1.0;
}

bool CombatRound::CanSwap(uint8 side) const
{
    CombatPet const* pet = Find(Front(side));
    return !pet || !pet->Health || (!pet->MultiTurnAbility && GetState(Front(side), STATE_SWAP_OUT_LOCK) <= 0);
}

bool CombatRound::CanUseAbility(uint8 side) const
{
    CombatPet const* pet = Find(Front(side));
    return pet && pet->Health && !pet->MultiTurnAbility && GetState(Front(side), STATE_TURN_LOCK) <= 0;
}

bool CombatRound::IsUsable(uint8 side, uint32 abilityId) const
{
    CombatPet const* pet = Find(Front(side));
    return pet && std::ranges::any_of(pet->Abilities, [&](ActiveAbility const& ability) { return ability.ID == abilityId && !ability.Cooldown; });
}

int32 CombatRound::HitChance(Context const& context, uint8 target, int32 accuracy) const
{
    // Effects of auras only use the chance they list.
    if (context.Aura) return accuracy > 0 ? std::min(accuracy, 100) : 100;
    if (GetState(target, STATE_UNTARGETABLE) > 0) return 0;
    CombatPet const* caster = Find(context.Caster);
    CombatPet const* victim = Find(target);
    int64 chance = accuracy + GetState(context.Caster, STATE_ACCURACY) - GetState(target, STATE_DODGE);
    if (caster && victim) chance -= ACCURACY_LOSS_PER_LEVEL * std::max<int32>(0, int32(victim->Level) - int32(caster->Level));
    return int32(std::clamp<int64>(chance, 0, 100));
}

double CombatRound::DamageModifier(Context const& context, uint8 target, uint32& flags) const
{
    CombatPet const* victim = Find(target);
    float const family = victim ? FamilyModifier(context.Ability, *victim) : 1.0f;
    if (family > 1.0f) flags |= EVENT_FLAG_STRONG;
    else if (family < 1.0f) flags |= EVENT_FLAG_WEAK;
    int64 dealt = 100 + GetState(context.Caster, STATE_MOD_DAMAGE_DEALT);
    int8 const abilityFamily = AbilityFamily(context.Ability);
    for (CombatAura const& aura : _state.Auras)
        if (Affects(aura, context.Caster) && abilityFamily >= 0 && AuraState(aura.Ability, STATE_FAMILY_ID) == abilityFamily + 1)
            dealt += AuraState(aura.Ability, STATE_FAMILY_DAMAGE_DEALT);
    int64 const taken = 100 + GetState(target, STATE_MOD_DAMAGE_TAKEN);
    return family * std::max<int64>(0, dealt) / 100.0 * std::max<int64>(0, taken) / 100.0;
}

bool CombatRound::Damage(Context& context, uint32 effect, uint8 target, double points, int32 accuracy, int32 variance, bool fixedAmount, bool nonLethal)
{
    context.LastHit = false;
    context.LastDamage = 0;
    CombatPet* victim = Find(target);
    if (!victim || !victim->Health) return false;
    if (context.Weather && HasPassive(target, FAMILY_ELEMENTAL)) return false;

    bool const direct = !context.Aura;
    CombatEvent event;
    event.Effect = effect;
    event.Caster = context.Caster;
    event.Target = target;
    event.SourceAura = context.Aura;
    context.Shown = true;

    if (!roll_chance(HitChance(context, target, accuracy)))
    {
        event.Flags = GetState(target, STATE_DODGE) > 0 || GetState(target, STATE_UNTARGETABLE) > 0 ? EVENT_FLAG_DODGE : EVENT_FLAG_MISS;
        event.Value = victim->Health;
        if (direct || accuracy > 0) _events.push_back(event);
        return false;
    }

    if (direct)
        for (CombatAura& aura : _state.Auras)
        {
            if (aura.Blocks <= 0) continue;
            bool const ownWall = SideOf(context.Caster) != SideOf(target) && aura.Holder == PadOf(SideOf(context.Caster)) && AuraState(aura.Ability, STATE_BLOCKS_BOTH_SIDES);
            if (!Affects(aura, target) && !ownWall) continue;
            event.Flags = EVENT_FLAG_BLOCKED;
            event.Value = victim->Health;
            _events.push_back(event);
            uint32 const instance = aura.Instance;
            if (--aura.Blocks <= 0) RemoveAura(instance, false);
            return false;
        }

    double amount = points;
    if (!fixedAmount)
    {
        amount *= context.Bonus * DamageModifier(context, target, event.Flags);
        if (variance > 0) amount *= frand(200.0f - std::min(variance, 200), 200.0f + std::min(variance, 200)) / 200.0;
        if (direct)
        {
            if (roll_chance(int32(std::clamp<int64>(BASE_CRIT_CHANCE + GetState(context.Caster, STATE_CRIT_CHANCE), 0, 100))))
            {
                amount *= (100 + CRIT_DAMAGE_BONUS + GetState(context.Caster, STATE_CRIT_DAMAGE_BONUS)) / 100.0;
                event.Flags |= EVENT_FLAG_CRIT;
            }
            for (CombatAura const& aura : _state.Auras)
            {
                if (Affects(aura, context.Caster)) amount += AuraState(aura.Ability, STATE_FLAT_DAMAGE_DEALT) * aura.AttackBonus;
                if (Affects(aura, target)) amount += AuraState(aura.Ability, STATE_FLAT_DAMAGE_TAKEN) * aura.AttackBonus;
            }
        }
        else if (context.Periodic)
            for (CombatAura const& aura : _state.Auras)
                if (Affects(aura, target)) amount += AuraState(aura.Ability, STATE_PERIODIC_DAMAGE_TAKEN) * aura.AttackBonus;
    }

    bool const hostile = context.Weather || SideOf(context.Caster) != SideOf(target);
    if (context.DamageOverTime && hostile)
    {
        if (HasPassive(target, FAMILY_AQUATIC)) amount *= AQUATIC_PERIODIC_TAKEN;
        if (HasPassive(context.Caster, FAMILY_AQUATIC)) amount *= AQUATIC_PERIODIC_DEALT;
    }
    if (hostile && HasPassive(target, FAMILY_MAGIC)) amount = std::min(amount, victim->MaxHealth * MAGIC_MAX_DAMAGE);

    uint32 dealt = uint32(std::clamp(amount, 0.0, 1e9));
    if (!dealt && points > 0) event.Flags |= EVENT_FLAG_ABSORB;
    if (nonLethal || GetState(target, STATE_UNKILLABLE) > 0) dealt = std::min(dealt, victim->Health - 1);
    dealt = std::min(dealt, victim->Health);
    bool const aboveHalf = uint64(victim->Health) * 2 >= victim->MaxHealth;
    victim->Health -= dealt;
    if (dealt && SideOf(context.Caster) != SideOf(target))
    {
        if (CombatPet* caster = Find(context.Caster)) caster->States[STATE_DEALT_DAMAGE_THIS_ROUND] = 1;
        if (aboveHalf && uint64(victim->Health) * 2 < victim->MaxHealth && HasPassive(context.Caster, FAMILY_DRAGONKIN)) _reachedHalf[context.Caster] = true;
    }
    context.LastHit = true;
    context.LastDamage = dealt;
    if (!victim->Health) event.Flags |= EVENT_FLAG_SUCCESS_CHAIN;
    event.Value = victim->Health;
    _events.push_back(event);

    if (direct)
    {
        victim->States[STATE_LAST_HIT_TAKEN] = int32(dealt);
        victim->States[STATE_WAS_DAMAGED_THIS_TURN] = 1;
        if (CombatPet* caster = Find(context.Caster))
        {
            caster->States[STATE_LAST_HIT_DEALT] = int32(dealt);
            if (!victim->Health) caster->States[STATE_DEALT_KILLING_BLOW] = 1;
        }
        if (target != context.Caster)
        {
            RunAuraEvent(target, ABILITY_EVENT_DAMAGE_TAKEN, context.Caster);
            RunAuraEvent(context.Caster, ABILITY_EVENT_DAMAGE_DEALT, target);
        }
    }
    if (!victim->Health) OnDeath(target, false);
    return true;
}

void CombatRound::Heal(Context& context, uint32 effect, uint8 target, double points, int32 variance, bool fixedAmount)
{
    CombatPet* pet = Find(target);
    if (!pet || !pet->Health || points <= 0.0) return;
    double amount = points;
    if (!fixedAmount)
    {
        amount *= context.Bonus;
        if (variance > 0) amount *= frand(200.0f - std::min(variance, 200), 200.0f + std::min(variance, 200)) / 200.0;
    }
    amount *= std::max<int64>(0, 100 + GetState(context.Caster, STATE_MOD_HEALING_DEALT)) / 100.0;
    amount *= std::max<int64>(0, 100 + GetState(target, STATE_MOD_HEALING_TAKEN)) / 100.0;
    pet->Health = uint32(std::min<double>(pet->MaxHealth, pet->Health + amount));
    CombatEvent event;
    event.Effect = effect;
    event.Caster = context.Caster;
    event.Target = target;
    event.SourceAura = context.Aura;
    event.Flags = EVENT_FLAG_HEAL;
    event.Value = pet->Health;
    _events.push_back(event);
    context.Shown = true;
}

void CombatRound::Kill(Context& context, uint32 effect, uint8 target, bool bypassPassive)
{
    CombatPet* pet = Find(target);
    if (!pet || !pet->Health) return;
    pet->Health = 0;
    CombatEvent event;
    event.Effect = effect;
    event.Caster = context.Caster;
    event.Target = target;
    event.SourceAura = context.Aura;
    event.Flags = EVENT_FLAG_SUCCESS_CHAIN;
    _events.push_back(event);
    context.Shown = true;
    OnDeath(target, bypassPassive);
}

bool CombatRound::HasPassive(uint8 pboid, int8 family) const
{
    CombatPet const* pet = Find(pboid);
    if (!pet || PetFamily(*pet) != family) return false;
    uint32 const state = PassiveStates[family];
    if (auto it = pet->States.find(state); it != pet->States.end()) return it->second != 0;
    if (auto it = StatesBySpecies.find(pet->Species); it != StatesBySpecies.end())
        for (auto const& [id, value] : it->second)
            if (id == state) return value != 0;
    return true;
}

void CombatRound::ApplyPassive(uint8 pboid, uint32 abilityId, int32 remaining, uint32 effect)
{
    CombatAura aura;
    aura.Instance = _state.NextInstance;
    _state.NextInstance = _state.NextInstance >= 0x7FFF ? 1 : _state.NextInstance + 1; // sent as uint16
    aura.Ability = abilityId;
    aura.Caster = aura.Holder = pboid;
    aura.AttackBonus = AttackBonus(pboid);
    aura.Remaining = remaining;
    _state.Auras.push_back(aura);

    CombatEvent event;
    event.Type = CombatEvent::Kind::AuraApply;
    event.Effect = effect;
    event.Caster = event.Target = pboid;
    event.AuraInstance = aura.Instance;
    event.AuraAbility = abilityId;
    event.AuraRemaining = aura.Remaining;
    event.AuraTurn = aura.Turn;
    _events.push_back(event);
}

// Passives that depend on the pet's own health. Not called while effects run, because it changes the list of auras.
void CombatRound::UpdatePassives()
{
    for (uint8 pboid = 0; pboid < PBOID_ALLY_PAD; ++pboid)
    {
        CombatPet const* pet = Find(pboid);
        if (!pet || !pet->Health) continue;
        uint32 aura = 0;
        bool active = false;
        if (HasPassive(pboid, FAMILY_BEAST)) { aura = AURA_BEAST; active = uint64(pet->Health) * 2 < pet->MaxHealth; }
        else if (HasPassive(pboid, FAMILY_FLYING)) { aura = AURA_FLYING; active = uint64(pet->Health) * 2 > pet->MaxHealth; }
        else continue;
        auto found = std::ranges::find_if(_state.Auras, [&](CombatAura const& a) { return a.Ability == aura && a.Holder == pboid; });
        if (active && found == _state.Auras.end()) ApplyPassive(pboid, aura, -1);
        else if (!active && found != _state.Auras.end()) RemoveAura(found->Instance, false);
    }
}

void CombatRound::RunEndOfRoundPassives()
{
    for (uint8 pboid = 0; pboid < PBOID_ALLY_PAD; ++pboid)
    {
        if (!Alive(pboid)) continue;
        if (_reachedHalf[pboid]) ApplyPassive(pboid, AURA_DRAGONKIN, 0); // for the next round
        if (HasPassive(pboid, FAMILY_HUMANOID) && GetState(pboid, STATE_DEALT_DAMAGE_THIS_ROUND)) RunAbilityEvent(pboid, ABILITY_RECOVERY, ABILITY_EVENT_NONE);
    }
}

void CombatRound::OnDeath(uint8 pboid, bool bypassPassive)
{
    RemoveAurasOfPet(pboid);
    CombatPet* pet = Find(pboid);
    if (bypassPassive || pet->Revived) return;
    bool const undead = HasPassive(pboid, FAMILY_UNDEAD);
    if (!undead && !HasPassive(pboid, FAMILY_MECHANICAL)) return;
    pet->Revived = true;
    for (AbilityTurnRow const& turn : TurnsForAbility(undead ? ABILITY_DAMNED : ABILITY_FAILSAFE))
        for (AbilityEffectRow const& row : EffectsForTurn(turn.ID))
        {
            if (row.BattlePetEffectPropertiesID == 111)
            {
                pet->Health = std::clamp<uint32>(uint32(uint64(pet->MaxHealth) * row.Param[0] / 100), 1, pet->MaxHealth);
                CombatEvent event;
                event.Effect = row.ID;
                event.Caster = event.Target = pboid;
                event.Flags = EVENT_FLAG_HEAL;
                event.Value = pet->Health;
                _events.push_back(event);
            }
            // Undead pets get the rest of this round and the next one, or only the next one when this round is over.
            else if (row.BattlePetEffectPropertiesID == 26 && pet->Health) ApplyPassive(pboid, row.AuraBattlePetAbilityID, row.Param[2] < 0 || _beforeAuras ? row.Param[2] : row.Param[2] - 1, row.ID);
        }
}

bool CombatRound::ApplyAura(Context& context, AbilityEffectRow const& row, uint8 target, int32 accuracy, int32 duration, int32 maxAllowed, bool ticksDownFirstRound)
{
    uint32 const ability = row.AuraBattlePetAbilityID;
    if (!ability) return false;
    bool const weather = target == PBOID_WEATHER;
    uint8 holder = target;
    if (IsPet(target))
    {
        if (!Alive(target)) return false;
        if (SideOf(target) != SideOf(context.Caster) && !roll_chance(HitChance(context, target, accuracy)))
        {
            // Failing a side effect of an attack that hit is not worth a message.
            if (!context.Shown)
            {
                CombatEvent event;
                event.Effect = row.ID;
                event.Caster = context.Caster;
                event.Target = target;
                event.SourceAura = context.Aura;
                event.Flags = GetState(target, STATE_DODGE) > 0 || GetState(target, STATE_UNTARGETABLE) > 0 ? EVENT_FLAG_DODGE : EVENT_FLAG_MISS;
                event.Value = Find(target)->Health;
                _events.push_back(event);
                context.Shown = true;
            }
            return false;
        }
        if (context.Weather && HasPassive(target, FAMILY_ELEMENTAL)) return false;
        if ((context.Weather || SideOf(target) != SideOf(context.Caster)) && HasPassive(target, FAMILY_CRITTER) && (AuraState(ability, STATE_TURN_LOCK) > 0 || AuraState(ability, STATE_SWAP_OUT_LOCK) > 0))
        {
            if (!context.Shown)
            {
                CombatEvent event;
                event.Effect = row.ID;
                event.Caster = context.Caster;
                event.Target = target;
                event.SourceAura = context.Aura;
                event.Flags = EVENT_FLAG_IMMUNE;
                event.Value = Find(target)->Health;
                _events.push_back(event);
                context.Shown = true;
            }
            return false;
        }
        if (AuraState(ability, STATE_IS_OBJECT) || FrontPositionAuras.contains(ability) || row.BattlePetEffectPropertiesID == 63 || row.BattlePetEffectPropertiesID == 150)
            holder = PadOf(ability == AURA_APOCALYPSE_OWN_TEAM ? SideOf(context.Caster) : SideOf(target));
    }

    // One weather at a time. Other auras are renewed, unless they stack.
    std::vector<uint32> replaced;
    for (CombatAura const& aura : _state.Auras)
        if (aura.Holder == holder && (weather || aura.Ability == ability)) replaced.push_back(aura.Instance);
    if (!weather && maxAllowed > 1 && replaced.size() < size_t(maxAllowed)) replaced.clear();
    else if (!weather && maxAllowed > 1) replaced.resize(1);
    for (uint32 instance : replaced) RemoveAura(instance, false);

    CombatAura aura;
    aura.Instance = _state.NextInstance;
    _state.NextInstance = _state.NextInstance >= 0x7FFF ? 1 : _state.NextInstance + 1; // sent as uint16
    aura.Ability = ability;
    aura.Caster = context.Caster;
    aura.Holder = holder;
    aura.AttackBonus = context.Bonus;
    aura.Blocks = AuraState(ability, STATE_BLOCKED_ATTACK_COUNT);
    // Shields and objects without a duration last until they are used up.
    if (duration < 0 || (!duration && (aura.Blocks > 0 || AuraState(ability, STATE_IS_OBJECT)))) aura.Remaining = -1;
    else aura.Remaining = ticksDownFirstRound && duration > 0 ? duration - 1 : duration;
    _state.Auras.push_back(aura);

    if (ability != AURA_SPEED_PRIORITY)
    {
        CombatEvent event;
        event.Type = CombatEvent::Kind::AuraApply;
        event.Effect = row.ID;
        event.Caster = context.Caster;
        event.Target = holder;
        event.SourceAura = context.Aura;
        event.AuraInstance = aura.Instance;
        event.AuraAbility = ability;
        event.AuraRemaining = aura.Remaining;
        event.AuraTurn = aura.Turn;
        _events.push_back(event);
        context.Shown = true;
    }
    // A stun interrupts abilities that take several rounds.
    if (AuraState(ability, STATE_TURN_LOCK) > 0 && IsPet(holder) && SideOf(holder) != SideOf(context.Caster))
        if (CombatPet* pet = Find(holder)) pet->MultiTurnAbility = 0;
    return true;
}

void CombatRound::RemoveAura(uint32 instance, bool expired)
{
    CombatAura* found = FindAura(instance);
    if (!found) return;
    CombatAura const aura = *found;
    _state.Auras.erase(_state.Auras.begin() + (found - _state.Auras.data()));
    if (aura.Ability != AURA_SPEED_PRIORITY)
    {
        CombatEvent event;
        event.Type = CombatEvent::Kind::AuraCancel;
        event.Caster = aura.Caster;
        event.Target = aura.Holder;
        event.AuraInstance = aura.Instance;
        event.AuraAbility = aura.Ability;
        event.AuraTurn = aura.Turn;
        _events.push_back(event);
    }
    if (!expired) return;
    uint8 const holder = IsPet(aura.Holder) ? aura.Holder : Front(SideOf(aura.Holder));
    for (AbilityTurnRow const& turn : TurnsForAbility(aura.Ability))
        if (turn.TurnTypeEnum == TURN_TYPE_TRIGGERED && turn.EventTypeEnum == ABILITY_EVENT_AURA_REMOVED)
            RunAuraTurn(aura, turn, holder, Front(!SideOf(holder)), true);
}

void CombatRound::RemoveAurasOfPet(uint8 pboid)
{
    std::vector<uint32> instances;
    for (CombatAura const& aura : _state.Auras)
        if (aura.Holder == pboid) instances.push_back(aura.Instance);
    for (uint32 instance : instances) RemoveAura(instance, false);
    if (CombatPet* pet = Find(pboid)) pet->MultiTurnAbility = 0;
}

void CombatRound::RunAuraTurn(CombatAura const& aura, AbilityTurnRow const& turn, uint8 holder, uint8 other, bool triggered)
{
    if (_depth >= 4) return;
    bool const friendly = aura.Holder != PBOID_WEATHER && SideOf(aura.Caster) == SideOf(holder);
    Context context;
    context.Ability = aura.Ability;
    context.Aura = uint16(aura.Instance);
    context.Caster = aura.Caster;
    context.Self = holder;
    // A friendly aura attacks the opponent, a hostile one its holder. Weather hits whoever it is running for,
    // or the victim when it adds to an attack.
    context.Enemy = friendly || (aura.Holder == PBOID_WEATHER && triggered) ? other : holder;
    context.Bonus = aura.AttackBonus;
    context.Periodic = !triggered;
    context.Weather = aura.Holder == PBOID_WEATHER;
    context.Drain = !friendly && aura.Holder != PBOID_WEATHER;
    context.Triggered = triggered;
    context.Shown = true;
    ++_depth;
    RunEffects(context, turn);
    --_depth;
}

void CombatRound::RunAuraEvent(uint8 pboid, uint8 event, uint8 other)
{
    std::vector<uint32> instances;
    for (CombatAura const& aura : _state.Auras)
        if (Affects(aura, pboid)) instances.push_back(aura.Instance);
    for (uint32 instance : instances)
        if (CombatAura const* found = FindAura(instance))
        {
            CombatAura const aura = *found;
            for (AbilityTurnRow const& turn : TurnsForAbility(aura.Ability))
                if (turn.TurnTypeEnum == TURN_TYPE_TRIGGERED && turn.EventTypeEnum == event)
                    RunAuraTurn(aura, turn, pboid, other, true);
        }
}

void CombatRound::RunAbilityEvent(uint8 pboid, uint32 abilityId, uint8 event)
{
    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
        if ((turn.TurnTypeEnum == TURN_TYPE_TRIGGERED || event == ABILITY_EVENT_NONE) && turn.EventTypeEnum == event)
        {
            Context context;
            context.Ability = abilityId;
            context.Caster = context.Self = pboid;
            context.Enemy = Front(!SideOf(pboid));
            context.Bonus = AttackBonus(pboid);
            context.Triggered = true;
            RunEffects(context, turn);
        }
}

void CombatRound::RunEffects(Context& context, AbilityTurnRow const& turn)
{
    std::vector<AbilityEffectRow> const& effects = EffectsForTurn(turn.ID);
    for (size_t i = 0; i < effects.size(); ++i)
    {
        uint8 repeat = 0;
        for (size_t j = 0; j < i; ++j)
            if (effects[j].BattlePetEffectPropertiesID == effects[i].BattlePetEffectPropertiesID && effects[j].AuraBattlePetAbilityID == effects[i].AuraBattlePetAbilityID) ++repeat;
        if (!RunEffect(context, effects[i], repeat)) break;
    }
}

// Returns false when the rest of the turn must not run.
bool CombatRound::RunEffect(Context& context, AbilityEffectRow const& row, uint8 repeat)
{
    int16 const* const p = row.Param;
    uint16 const type = row.BattlePetEffectPropertiesID;
    uint8 self = context.Self, enemy = context.Enemy;
    context.DamageOverTime = context.Aura && IsDamageOverTime(row);
    if (!context.Aura && !context.Triggered)
    {
        self = context.Self = Front(SideOf(context.Caster)); // the user may have swapped itself out
        if (TeamAbilities.contains(context.Ability))
        {
            uint8 offset = repeat % MAX_TEAM_PETS;
            if (context.Ability == ABILITY_TYMPANIC_TANTRUM) offset = (offset + 1) % MAX_TEAM_PETS;
            self = SideOf(self) * 3 + (self % 3 + offset) % MAX_TEAM_PETS;
            enemy = SideOf(enemy) * 3 + (enemy % 3 + offset) % MAX_TEAM_PETS;
        }
    }
    CombatPet* const caster = Find(context.Caster);
    CombatPet* const victim = Find(enemy);
    auto anyState = [&](uint32 state) { return !state || GetState(enemy, state) != 0 || GetState(context.Caster, state) != 0; };
    auto hasRequiredStates = [&](int16 casterState, int16 targetState) { return (!casterState || GetState(context.Caster, casterState)) && (!targetState || GetState(enemy, targetState)); };
    auto damage = [&](double points, int32 variance = 0, bool fixedAmount = false, bool nonLethal = false) { Damage(context, row.ID, enemy, points, p[1], variance, fixedAmount, nonLethal); };
    auto aura = [&](uint8 target, int32 accuracy, int32 duration, int32 maxAllowed = 1, bool ticksDownFirstRound = false) { context.LastHit = ApplyAura(context, row, target, accuracy, duration, maxAllowed, ticksDownFirstRound); };

    switch (type)
    {
        // ---- damage ----
        case 24: case 179:
            damage(p[0]);
            break;
        case 222:
            damage(p[0], p[2]);
            break;
        case 27:    // grows with every use that hits
        case 358:
            if (caster)
            {
                if (caster->RampAbility != context.Ability) { caster->RampAbility = context.Ability; caster->RampUses = 0; }
                double points = p[0] + p[2] * caster->RampUses;
                if (p[3] > 0) points = std::min<double>(points, std::max(p[3], p[0]));
                damage(points, type == 358 ? p[5] : 0);
                if (context.LastHit && caster->RampUses < 100) ++caster->RampUses;
            }
            break;
        case 29: case 169:
            // Lightning Storm and Scorched Earth run once for each front pet.
            if (type == 169 && repeat) break;
            if (type == 169 || hasRequiredStates(p[2], p[3])) damage(p[0]);
            break;
        case 45: case 97: case 66: case 370:
        {
            int64 const speed = GetSpeed(context.Caster), other = GetSpeed(enemy);
            bool const boosted = type == 45 ? speed < other : type == 97 ? speed > other : type == 66 ? victim && uint64(victim->Health) * 4 < victim->MaxHealth : false;
            damage(p[0] * (boosted ? 1.0 + p[2] / 100.0 : 1.0));
            break;
        }
        case 59:
            if (caster && victim && caster->Health < victim->Health) damage(p[0]);
            break;
        case 65: case 226:
            damage(p[0] + (p[3] && anyState(p[3]) ? p[2] : 0));
            break;
        case 96:
            Damage(context, row.ID, enemy, p[0], hasRequiredStates(p[2], p[3]) ? 1000 : p[1], 0, false, false);
            break;
        case 141:   // split across the living enemy pets
        {
            uint8 const side = SideOf(enemy), front = _active[side];
            double const points = p[0] + (p[2] && anyState(p[2]) ? p[3] : 0);
            std::vector<uint8> targets;
            for (uint8 i = 0; i < MAX_TEAM_PETS; ++i)
                if (uint8 const pboid = side * 3 + (front + i) % MAX_TEAM_PETS; Alive(pboid)) targets.push_back(pboid);
            for (uint8 target : targets) Damage(context, row.ID, target, points / targets.size(), p[1], 0, false, false);
            break;
        }
        case 149:
            damage(p[0], 0, false, true);
            break;
        case 170:
            if (!p[2] || anyState(p[2])) damage(p[0]);
            break;
        case 384: case 385:
            if ((SideOf(context.Caster) == _firstSide) == (type == 384)) damage(p[0]);
            break;
        case 62:
        {
            // On itself for auras of its own side and for abilities that cost health.
            bool const cost = context.Aura ? context.Self != enemy : CostsHealth(context.Ability);
            uint8 const target = cost ? context.Self : enemy;
            if (CombatPet const* pet = Find(target))
            {
                if (cost) Damage(context, row.ID, target, pet->MaxHealth * p[0] / 100.0, 1000, 0, true, false);
                else damage(pet->MaxHealth * p[0] / 100.0, 0, true);
            }
            break;
        }
        case 68:
            if (caster) damage(caster->MaxHealth * p[0] / 100.0, 0, true);
            break;
        case 363:
            if (victim) damage(victim->Health * p[0] / 100.0, 0, true);
            break;
        case 197:
            damage(double(GetState(context.Caster, STATE_LAST_HIT_TAKEN)) * p[0] / 100.0, 0, true);
            break;
        case 204:
            damage(double(GetState(context.Self, STATE_LAST_HIT_TAKEN)) * p[0] / 100.0, 0, true);
            break;
        case 75: case 76: case 77:  // the first use prepares, the second one fires
        {
            auto prepared = std::ranges::find_if(_state.Auras, [&](CombatAura const& a) { return a.Ability == row.AuraBattlePetAbilityID && SideOf(a.Caster) == SideOf(context.Caster) && (a.Holder == context.Caster || !IsPet(a.Holder)); });
            if (prepared == _state.Auras.end()) { aura(context.Caster, 100, type == 77 ? p[2] : -1); break; }
            uint32 const instance = prepared->Instance;
            damage(p[0]);
            RemoveAura(instance, false);
            break;
        }
        case 86:    // lifts the target when it was hit by it the round before
        {
            damage(p[0]);
            if (!context.LastHit || !Alive(enemy)) break;
            auto primed = std::ranges::find_if(_state.Auras, [&](CombatAura const& a) { return a.Ability == uint32(p[3]) && a.Holder == enemy; });
            AbilityEffectRow lifted = row;
            if (primed == _state.Auras.end()) { lifted.AuraBattlePetAbilityID = uint16(p[3]); ApplyAura(context, lifted, enemy, 1000, p[4], 1, false); }
            else { RemoveAura(primed->Instance, false); ApplyAura(context, lifted, enemy, 1000, p[2], 1, false); }
            break;
        }
        case 135:   // the user of an ability, the holder of an aura
            if (p[2] && GetState(self, p[2])) break;
            // Sacrificing itself does not bring a pet back.
            if (context.Aura) Kill(context, row.ID, context.Self, p[4] != 0);
            else if (context.Ability == ABILITY_MURDER_THE_INNOCENT) Kill(context, row.ID, enemy, false);
            else Kill(context, row.ID, context.Caster, true);
            break;

        // ---- healing ----
        case 23:
            Heal(context, row.ID, context.Drain ? context.Caster : self, p[0], p[2], false);
            break;
        case 53: case 111: case 128:
            if (CombatPet const* pet = Find(self)) Heal(context, row.ID, self, pet->MaxHealth * p[0] / 100.0, 0, true);
            break;
        case 32:    // share of the damage just dealt
            if (context.LastHit) Heal(context, row.ID, context.Aura ? context.Caster : context.Self, (context.Triggered ? double(GetState(context.Caster, STATE_LAST_HIT_DEALT)) : context.LastDamage) * p[0] / 100.0, 0, true);
            break;
        case 44:
            Heal(context, row.ID, self, double(GetState(self, STATE_LAST_HIT_TAKEN)) * p[0] / 100.0, 0, true);
            break;
        case 100:   // pets of a family on the bench
        {
            uint8 const target = SideOf(self) * 3 + (context.Self % 3 + 1 + repeat) % MAX_TEAM_PETS;
            if (CombatPet const* pet = Find(target); pet && (!p[3] || PetFamily(*pet) + 1 == p[3])) Heal(context, row.ID, target, p[0], p[4], false);
            break;
        }
        case 104:
            if (hasRequiredStates(p[2], p[3])) Heal(context, row.ID, self, p[0], p[4], false);
            break;
        case 171:
            if (!p[2] || GetState(self, p[2])) Heal(context, row.ID, self, p[0], p[4], false);
            break;
        case 254:
            if (CombatPet const* pet = Find(self)) Heal(context, row.ID, self, p[0] * (uint64(pet->Health) * 100 < uint64(pet->MaxHealth) * p[2] ? 1.0 + p[3] / 100.0 : 1.0), p[4], false);
            break;
        case 67:    // both end up with the same health
            if (caster && victim && victim->Health && roll_chance(HitChance(context, enemy, p[0])))
            {
                uint32 const average = (caster->Health + victim->Health) / 2;
                for (uint8 pboid : { context.Caster, enemy })
                {
                    CombatPet* pet = Find(pboid);
                    pet->Health = std::max<uint32>(1, std::min(average, pet->MaxHealth));
                    CombatEvent event;
                    event.Effect = row.ID;
                    event.Caster = context.Caster;
                    event.Target = pboid;
                    event.Value = pet->Health;
                    _events.push_back(event);
                }
            }
            break;

        // ---- auras ----
        case 26: case 28: case 63:
            aura(self, 100, p[2], 1, type != 63 && p[3] == 1);
            break;
        case 150:
            aura(self, 100, -1);
            break;
        case 78:    // plants on the first use, heals for the time spent on the second
        {
            auto planted = std::ranges::find_if(_state.Auras, [&](CombatAura const& a) { return a.Ability == row.AuraBattlePetAbilityID && a.Holder == context.Caster; });
            if (planted == _state.Auras.end()) { aura(context.Caster, 100, -1); break; }
            uint32 const instance = planted->Instance;
            Heal(context, row.ID, context.Caster, p[0] * std::min<int32>(planted->Turn, p[2]), 0, false);
            RemoveAura(instance, false);
            break;
        }
        case 223:
            if (CombatPet const* pet = Find(self); pet && PetFamily(*pet) + 1 == p[3]) aura(self, 100, p[2]);
            break;
        case 248:
            if (!p[4] || GetState(context.Caster, p[4])) aura(self, 100, p[2]);
            break;
        case 137:
            if (!p[0] || GetState(self, p[0]) >= p[1]) aura(self, 100, p[2]);
            break;
        case 80: case 256:
            aura(PBOID_WEATHER, 100, p[2]);
            break;
        case 50: case 52: case 54: case 131: case 168: case 230:
            if (context.OnMiss) { aura(self, 1000, p[2]); break; }
            if (p[0] == 1 && !context.LastHit) break;
            if (type == 50 && !hasRequiredStates(p[4], p[5])) break;
            if (type == 131 && SideOf(context.Caster) != _firstSide) break;
            aura(enemy, p[1], p[2], type == 54 || type == 50 ? p[3] : 1);
            break;
        case 73: case 178: case 172:    // stuns, not on targets that are immune to them
        {
            if (p[4] == 1 && !context.LastHit) break;
            if (type != 172 && p[3] && (GetState(enemy, p[3]) != 0) == (p[0] != 0))
            {
                if (!context.Shown && victim)
                {
                    CombatEvent event;
                    event.Effect = row.ID;
                    event.Caster = context.Caster;
                    event.Target = enemy;
                    event.Flags = EVENT_FLAG_IMMUNE;
                    event.Value = victim->Health;
                    _events.push_back(event);
                }
                context.LastHit = false;
                break;
            }
            aura(enemy, type == 73 || (type == 172 && p[3] && anyState(p[3])) ? 1000 : type == 172 ? p[5] : p[1], p[2]);
            break;
        }
        case 49:    // by aura, or the aura that is running
            if (!roll_chance(int32(p[0] > 0 ? std::min<int16>(p[0], 100) : 100))) break;
            if (context.Aura && row.AuraBattlePetAbilityID == context.Ability) { RemoveAura(context.Aura, true); break; }
            for (size_t i = 0; i < _state.Auras.size(); ++i)
                if (_state.Auras[i].Ability == row.AuraBattlePetAbilityID && (_state.Auras[i].Holder == self || _state.Auras[i].Holder == PadOf(SideOf(self)))) { RemoveAura(_state.Auras[i].Instance, false); break; }
            break;
        case 85:    // objects of both teams, or the user's exclusive auras
        {
            std::vector<uint32> instances;
            for (CombatAura const& a : _state.Auras)
                if (AuraState(a.Ability, p[0]) && (p[0] == STATE_IS_OBJECT || Affects(a, enemy == self || p[0] != STATE_FLAT_DAMAGE_TAKEN ? self : enemy))) instances.push_back(a.Instance);
            for (uint32 instance : instances) RemoveAura(instance, false);
            break;
        }
        case 136:
        {
            if (repeat && !TeamAbilities.contains(context.Ability)) break;
            uint8 const target = context.Ability == ABILITY_DISRUPTION ? enemy : self;
            std::vector<uint32> instances;
            for (CombatAura const& a : _state.Auras)
                if (a.Holder != PBOID_WEATHER && Affects(a, target) && !AuraState(a.Ability, STATE_IS_OBJECT) && a.Ability != AURA_APOCALYPSE_OWN_TEAM && a.Ability != 683 && !IsPassiveAura(a.Ability)) instances.push_back(a.Instance);
            for (uint32 instance : instances) RemoveAura(instance, false);
            break;
        }

        // ---- states and conditions ----
        case 31: case 360:
            if (CombatPet* pet = Find(self)) pet->States[p[0]] = p[1];
            break;
        case 79: case 138:
            if (type == 138 && p[4] && GetState(enemy, p[4]) == p[5]) break;
            if (CombatPet* pet = Find(self))
            {
                int32& value = pet->States[p[0]];
                value += p[1];
                if (p[3] > p[2]) value = std::clamp<int32>(value, p[2], p[3]);
            }
            break;
        case 156: case 177:
            return (GetState(enemy, p[0]) != 0) == (p[1] != 0);
        case 157:
            return (GetState(self, p[0]) != 0) == (p[1] != 0);
        case 158:   // what follows needs the attack before it to hit
            return context.LastHit;
        case 194:   // what follows is for a miss
            context.OnMiss = true;
            return !context.LastHit;

        // ---- cooldowns and swaps ----
        case 129:
            if (CombatPet* pet = Find(self))
                for (ActiveAbility& ability : pet->Abilities)
                    if (ability.Cooldown == ABILITY_IN_USE) ability.Cooldown = uint16(p[0] + 1);
            break;
        case 246:
            if (CombatPet* pet = Find(self))
                for (ActiveAbility& ability : pet->Abilities)
                    if (ability.Index + 1 == p[0]) ability.Cooldown = 0;
            break;
        case 107: case 139: case 145:
            // "The user swaps" only applies while the user is still in front.
            if (context.Triggered ? context.Self == Front(SideOf(self)) : context.LastHit) ForceSwap(context.Triggered || SelfSwapAbilities.contains(context.Ability) ? SideOf(self) : SideOf(enemy), type);
            break;
        default:
            break;
    }
    return true;
}

bool CombatRound::Swap(uint8 side, uint8 slot)
{
    if (slot >= _teams[side]->size() || slot == _active[side] || !(*_teams[side])[slot].Health) return false;
    if (Alive(Front(side)))
    {
        RunAuraEvent(Front(side), ABILITY_EVENT_SWAP_OUT, Front(!side));
        Find(Front(side))->MultiTurnAbility = 0;
    }
    _active[side] = slot;
    (*_teams[side])[slot].Participated = true;
    CombatEvent event;
    event.Type = CombatEvent::Kind::Swap;
    event.Caster = event.Target = Front(side);
    _events.push_back(event);
    RunAuraEvent(Front(side), ABILITY_EVENT_SWAP_IN, Front(!side));
    return true;
}

void CombatRound::ForceSwap(uint8 side, uint16 type)
{
    if (!Alive(Front(side)) || GetState(Front(side), STATE_SWAP_OUT_LOCK) > 0) return;
    std::vector<uint8> bench;
    for (uint8 i = 0; i < _teams[side]->size(); ++i)
        if (i != _active[side] && (*_teams[side])[i].Health) bench.push_back(i);
    if (bench.empty()) return;
    auto health = [&](uint8 slot) { return (*_teams[side])[slot].Health; };
    uint8 const slot = type == 139 ? *std::ranges::min_element(bench, {}, health) : type == 145 ? *std::ranges::max_element(bench, {}, health) : bench[urand(0, uint32(bench.size() - 1))];
    if (Swap(side, slot) && !_acted[side]) _replacedBeforeActing[side] = true;
}

void CombatRound::ReplaceFrontPet(uint8 side, uint8 slot)
{
    Swap(side, slot);
    UpdatePassives();
}

void CombatRound::UseAbility(uint8 casterPboid, uint32 abilityId)
{
    CombatPet* caster = Find(casterPboid);
    uint8 turnIndex = 1;
    uint8 const last = LastTurn(abilityId);
    if (caster->MultiTurnAbility == abilityId) turnIndex = caster->MultiTurn;
    else
        for (ActiveAbility& ability : caster->Abilities)
            if (ability.ID == abilityId)
            {
                BattlePetAbilityEntry const* entry = sBattlePetAbilityStore.LookupEntry(abilityId);
                uint32 const cooldown = entry ? std::min<uint32>(entry->Cooldown, 0x7FFE) : 0;
                ability.Cooldown = ABILITY_IN_USE; // effects may lock it
                RunAuraEvent(casterPboid, ABILITY_EVENT_ABILITY, Front(!SideOf(casterPboid)));
                ability.Cooldown = std::max<uint16>(ability.Cooldown == ABILITY_IN_USE ? 0 : ability.Cooldown, uint16(cooldown ? cooldown + 1 : 0)); // the end of this round takes one off
                break;
            }
    if (caster->RampAbility != abilityId) { caster->RampAbility = 0; caster->RampUses = 0; }
    // Set before the effects run, so that a stun or swap can clear it.
    caster->MultiTurnAbility = turnIndex < last ? abilityId : 0;
    caster->MultiTurn = turnIndex + 1;

    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
        if (turn.TurnTypeEnum == TURN_TYPE_NORMAL && turn.OrderIndex == turnIndex)
        {
            Context context;
            context.Ability = abilityId;
            context.Caster = context.Self = casterPboid;
            context.Enemy = Front(!SideOf(casterPboid));
            context.Bonus = AttackBonus(casterPboid);
            RunEffects(context, turn);
        }
    if (!caster->Health) caster->MultiTurnAbility = 0;
}

void CombatRound::Act(uint8 side, CombatAction const& action, std::function<CombatEvent()> const& throwTrap)
{
    if (_acted[side]) return;
    _acted[side] = true;
    uint8 const pboid = Front(side);
    if (_replacedBeforeActing[side] || !Alive(pboid)) return;
    if (action.Type == CombatAction::Kind::Trap)
    {
        if (!Alive(Front(!side))) return;
        _events.push_back(throwTrap());
        if (_events.back().Value) if (CombatPet* pet = Find(Front(!side))) pet->Health = 0;
    }
    // Stuns may have landed after the action was chosen.
    else if (action.Type == CombatAction::Kind::Ability && GetState(pboid, STATE_TURN_LOCK) <= 0)
        UseAbility(pboid, action.Ability);
}

void CombatRound::ProcessAuras()
{
    std::vector<uint32> instances;
    for (CombatAura const& aura : _state.Auras) instances.push_back(aura.Instance);
    for (uint32 instance : instances)
    {
        CombatAura const* found = FindAura(instance);
        if (!found) continue;
        CombatAura const aura = *found;
        if (uint8 const last = LastTurn(aura.Ability))
        {
            uint8 const turnIndex = uint8((aura.Turn - 1) % last + 1);
            for (AbilityTurnRow const& turn : TurnsForAbility(aura.Ability))
                if (turn.TurnTypeEnum == TURN_TYPE_NORMAL && turn.OrderIndex == turnIndex)
                {
                    if (aura.Holder == PBOID_WEATHER)
                    {
                        for (uint8 side = 0; side < 2; ++side) RunAuraTurn(aura, turn, Front(side), Front(!side), false);
                        continue;
                    }
                    uint8 const holder = IsPet(aura.Holder) ? aura.Holder : Front(SideOf(aura.Holder));
                    RunAuraTurn(aura, turn, holder, Front(!SideOf(holder)), false);
                }
        }
        CombatAura* current = FindAura(instance);
        if (!current) continue;
        // An aura that lasts N rounds acts in the round it was applied and in N more.
        if (!current->Remaining) { RemoveAura(instance, true); continue; }
        ++current->Turn;
        if (current->Remaining > 0) --current->Remaining;
        CombatEvent event;
        event.Type = CombatEvent::Kind::AuraChange;
        event.Caster = current->Caster;
        event.Target = current->Holder;
        event.AuraInstance = instance;
        event.AuraAbility = current->Ability;
        event.AuraRemaining = current->Remaining;
        event.AuraTurn = current->Turn;
        _events.push_back(event);
    }
}

void CombatRound::Play(CombatAction ally, CombatAction enemy, std::function<CombatEvent()> const& throwTrap)
{
    CombatAction actions[2] = { ally, enemy };
    _beforeAuras = true;
    for (uint8 side = 0; side < 2; ++side)
    {
        for (CombatPet& pet : *_teams[side])
        {
            pet.States[STATE_WAS_DAMAGED_THIS_TURN] = 0;
            pet.States[STATE_DEALT_KILLING_BLOW] = 0;
            pet.States[STATE_DEALT_DAMAGE_THIS_ROUND] = 0;
        }
        // Pets that are busy with a longer ability go on with it.
        if (CombatPet const* pet = Find(Front(side)); pet && pet->Health && pet->MultiTurnAbility)
            actions[side] = { CombatAction::Kind::Ability, pet->MultiTurnAbility, 0 };
        else if (actions[side].Type == CombatAction::Kind::Swap && !CanSwap(side)) actions[side] = {};
        else if (actions[side].Type == CombatAction::Kind::Ability && !IsUsable(side, actions[side].Ability)) actions[side] = {};
    }

    // Swaps come before everything else.
    for (uint8 side = 0; side < 2; ++side)
        if (actions[side].Type == CombatAction::Kind::Swap)
        {
            Swap(side, actions[side].Slot);
            _acted[side] = true;
        }

    UpdatePassives();
    uint32 const used[2] = { actions[0].Type == CombatAction::Kind::Ability && CanUseAbility(0) ? actions[0].Ability : 0, actions[1].Type == CombatAction::Kind::Ability && CanUseAbility(1) ? actions[1].Ability : 0 };
    uint8 const users[2] = { Front(0), Front(1) };
    for (uint8 side = 0; side < 2; ++side)
    {
        // "Always goes first" is a speed bonus given here.
        if (used[side]) RunAbilityEvent(users[side], used[side], ABILITY_EVENT_ROUND_START);
        RunAuraEvent(Front(side), ABILITY_EVENT_ROUND_START, Front(!side));
    }
    int64 const allySpeed = GetSpeed(Front(0)), enemySpeed = GetSpeed(Front(1));
    _firstSide = allySpeed == enemySpeed ? uint8(urand(0, 1)) : allySpeed > enemySpeed ? 0 : 1;
    if (_acted[0]) _firstSide = 0;
    else if (_acted[1]) _firstSide = 1;

    Act(_firstSide, actions[_firstSide], throwTrap);
    UpdatePassives();
    Act(!_firstSide, actions[!_firstSide], throwTrap);
    UpdatePassives();

    for (uint8 event : { ABILITY_EVENT_ROUND_END, ABILITY_EVENT_ROUND_END_LATE })
        for (uint8 side = 0; side < 2; ++side)
        {
            if (used[side]) RunAbilityEvent(users[side], used[side], event);
            if (event == ABILITY_EVENT_ROUND_END) RunAuraEvent(Front(side), event, Front(!side));
        }
    _beforeAuras = false;
    ProcessAuras();
    RunEndOfRoundPassives();
    UpdatePassives();

    for (std::vector<CombatPet>* team : _teams)
        for (CombatPet& pet : *team)
            for (ActiveAbility& ability : pet.Abilities)
                if (ability.Cooldown) --ability.Cooldown;
}

// Rough worth of an ability in points of damage or healing per round.
double CombatRound::EstimateValue(uint8 side, uint32 abilityId) const
{
    uint8 const self = Front(side), enemy = Front(!side);
    CombatPet const& caster = *Find(self);
    CombatPet const& target = *Find(enemy);
    double const bonus = AttackBonus(self);
    bool const first = GetSpeed(self) > GetSpeed(enemy);
    Context context;
    context.Ability = abilityId;
    context.Caster = context.Self = self;
    context.Enemy = enemy;
    uint32 flags = 0;
    double const modifier = DamageModifier(context, enemy, flags);

    double value = 0.0;
    uint8 const last = std::max<uint8>(1, LastTurn(abilityId));
    for (AbilityTurnRow const& turn : TurnsForAbility(abilityId))
    {
        if (turn.TurnTypeEnum != TURN_TYPE_NORMAL) continue;
        for (AbilityEffectRow const& row : EffectsForTurn(turn.ID))
        {
            int16 const* const p = row.Param;
            uint16 const type = row.BattlePetEffectPropertiesID;
            double const hit = HitChance(context, enemy, p[1]) / 100.0;
            double const missingHealth = caster.MaxHealth - caster.Health;
            bool const hurt = uint64(caster.Health) * 2 < caster.MaxHealth;
            switch (type)
            {
                case 24: case 222: case 27: case 45: case 97: case 66: case 65: case 226: case 96: case 141: case 149: case 358: case 370: case 86:
                    value += p[0] * bonus * modifier * hit;
                    break;
                case 384: if (first) value += p[0] * bonus * modifier * hit; break;
                case 385: if (!first) value += p[0] * bonus * modifier * hit; break;
                case 75: case 76: case 77: value += p[0] * bonus * modifier * hit / 2; break;
                case 62: if (!CostsHealth(abilityId)) value += target.MaxHealth * p[0] / 100.0 * hit; break;
                case 197: value += double(GetState(self, STATE_LAST_HIT_TAKEN)) * p[0] / 100.0 * hit; break;
                case 68: if (uint64(caster.Health) * 5 < caster.MaxHealth) value += caster.MaxHealth * p[0] / 100.0 * hit; break;
                case 23: if (hurt) value += std::min(p[0] * bonus, missingHealth); break;
                case 53: if (hurt) value += std::min(caster.MaxHealth * p[0] / 100.0, missingHealth); break;
                case 44: if (hurt) value += std::min(double(GetState(self, STATE_LAST_HIT_TAKEN)) * p[0] / 100.0, missingHealth); break;
                default: break;
            }
            if (!row.AuraBattlePetAbilityID || type == 49 || type == 75 || type == 76 || type == 77 || type == 86 || !HasMechanicalUse(type)) continue;
            uint32 const auraAbility = row.AuraBattlePetAbilityID;
            if (std::ranges::any_of(_state.Auras, [&](CombatAura const& aura) { return aura.Ability == auraAbility && (Affects(aura, self) || Affects(aura, enemy)); })) continue;
            bool const friendly = type == 26 || type == 28 || type == 63 || type == 150 || type == 223 || type == 248 || type == 137 || type == 78;
            int32 const rounds = std::clamp<int32>(p[2], 0, 4) + 1;
            double auraValue = 0.0;
            for (AbilityTurnRow const& auraTurn : TurnsForAbility(auraAbility))
                for (AbilityEffectRow const& effect : EffectsForTurn(auraTurn.ID))
                {
                    double const ticks = LastTurn(auraAbility) > 1 || auraTurn.TurnTypeEnum == TURN_TYPE_TRIGGERED ? 1.0 : rounds;
                    if (effect.BattlePetEffectPropertiesID == 24 || effect.BattlePetEffectPropertiesID == 222) auraValue += effect.Param[0] * bonus * ticks;
                    else if (effect.BattlePetEffectPropertiesID == 23 && hurt) auraValue += effect.Param[0] * bonus * ticks;
                }
            if (!AuraStates(auraAbility).empty()) auraValue += 12 * bonus;
            value += auraValue * (friendly || type == 80 ? 1.0 : hit) * 0.75;
        }
    }
    return value / last;
}

CombatAction CombatRound::ChooseAction(uint8 side) const
{
    CombatAction pass;
    if (!Alive(Front(side)) || !Alive(Front(!side)) || !CanUseAbility(side)) return pass;
    // Weighted by the square of the worth, so good moves are preferred but not certain.
    std::vector<std::pair<uint32, double>> choices;
    std::vector<uint32> fallback;
    double total = 0.0;
    for (ActiveAbility const& ability : Find(Front(side))->Abilities)
    {
        if (ability.Cooldown || !sBattlePetAbilityStore.LookupEntry(ability.ID)) continue;
        double const value = EstimateValue(side, ability.ID);
        if (value <= 0.0) { fallback.push_back(ability.ID); continue; }
        choices.emplace_back(ability.ID, value * value);
        total += value * value;
    }
    if (choices.empty())
        return fallback.empty() ? pass : CombatAction{ CombatAction::Kind::Ability, fallback[urand(0, uint32(fallback.size() - 1))], 0 };
    double roll = rand_norm() * total;
    for (auto const& [ability, weight] : choices)
        if ((roll -= weight) < 0.0) return { CombatAction::Kind::Ability, ability, 0 };
    return { CombatAction::Kind::Ability, choices.back().first, 0 };
}
}
