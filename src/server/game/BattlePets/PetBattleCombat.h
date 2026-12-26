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

#ifndef TRINITYCORE_PET_BATTLE_COMBAT_H
#define TRINITYCORE_PET_BATTLE_COMBAT_H

#include "Common.h"
#include "ObjectGuid.h"
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

// Combat rules of pet battles. Abilities and auras are both rows of BattlePetAbility.db2: their turns list effects, and
// the effects are executed here. Nothing in this file knows about sessions or packets, a round only produces events.
namespace PetBattles
{
#pragma pack(push, 1)
struct AbilityTurnRow { uint32 ID; uint16 BattlePetAbilityID; uint8 OrderIndex; uint8 TurnTypeEnum; uint8 EventTypeEnum; uint16 BattlePetVisualID; };
struct AbilityEffectRow { uint32 ID; uint16 BattlePetAbilityTurnID; uint8 OrderIndex; uint16 BattlePetEffectPropertiesID; uint16 AuraBattlePetAbilityID; uint16 BattlePetVisualID; int16 Param[6]; };
#pragma pack(pop)

void LoadCombatData(std::string const& path, LocaleConstant locale);
std::vector<AbilityTurnRow> const& TurnsForAbility(uint32 abilityId);
std::vector<AbilityEffectRow> const& EffectsForTurn(uint32 turnId);

// Enum.PetbattlePboid
enum Pboid : uint8
{
    PBOID_ALLY_FIRST = 0,
    PBOID_ENEMY_FIRST = 3,
    PBOID_ALLY_PAD = 6,
    PBOID_ENEMY_PAD = 7,
    PBOID_WEATHER = 8
};

// Enum.PetbattleEffectFlags
enum CombatEventFlags : uint32
{
    EVENT_FLAG_MISS          = 0x0002,
    EVENT_FLAG_CRIT          = 0x0004,
    EVENT_FLAG_BLOCKED       = 0x0008,
    EVENT_FLAG_DODGE         = 0x0010,
    EVENT_FLAG_HEAL          = 0x0020,
    EVENT_FLAG_ABSORB        = 0x0100,
    EVENT_FLAG_IMMUNE        = 0x0200,
    EVENT_FLAG_STRONG        = 0x0400,
    EVENT_FLAG_WEAK          = 0x0800,
    EVENT_FLAG_SUCCESS_CHAIN = 0x1000
};

struct ActiveAbility { uint32 ID = 0; int8 Index = 0; uint8 Pboid = 0; uint16 Cooldown = 0; };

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

    std::unordered_map<uint32, int32> States;   // BattlePetState.db2 values set by abilities, without those of auras
    uint32 MultiTurnAbility = 0;                // ability that continues by itself next round
    uint8 MultiTurn = 0;
    uint32 RampAbility = 0;
    uint8 RampUses = 0;
    bool Revived = false;                       // Undead and Mechanical pets return once per battle
};

struct CombatAura
{
    uint32 Instance = 0;
    uint32 Ability = 0;
    uint8 Caster = 0;               // pboid of a pet
    uint8 Holder = 0;               // any pboid
    double AttackBonus = 1.0;       // of the caster when it was applied
    int32 Remaining = 0;            // rounds left after this one, -1 lasts until removed
    int32 Turn = 1;
    int32 Blocks = 0;               // attacks it can still block
};

struct CombatEvent
{
    enum class Kind { Health, AuraApply, AuraCancel, AuraChange, Swap, Trap };
    Kind Type = Kind::Health;
    uint32 Effect = 0;
    uint32 Flags = 0;
    uint16 SourceAura = 0;
    uint8 Caster = 0;
    uint8 Target = 0;
    uint32 Value = 0;               // health, or whether the trap succeeded
    uint32 AuraInstance = 0;
    uint32 AuraAbility = 0;
    int32 AuraRemaining = 0;
    int32 AuraTurn = 0;
};

struct CombatAction
{
    enum class Kind { Pass, Ability, Swap, Trap, Replace };
    Kind Type = Kind::Pass;
    uint32 Ability = 0;
    uint8 Slot = 0;
};

struct CombatState { std::vector<CombatAura> Auras; uint32 NextInstance = 1; };

class CombatRound
{
public:
    CombatRound(std::vector<CombatPet>& allies, uint8 activeAlly, std::vector<CombatPet>& enemies, uint8 activeEnemy, CombatState& state);

    // Picks the action of a computer controlled side.
    CombatAction ChooseAction(uint8 side) const;

    // Plays the round. throwTrap resolves a trap thrown by the allied side and returns whether the target was caught.
    void Play(CombatAction ally, CombatAction enemy, std::function<CombatEvent()> const& throwTrap);

    // Replaces a defeated front pet between rounds.
    void ReplaceFrontPet(uint8 side, uint8 slot);

    bool CanSwap(uint8 side) const;
    bool CanUseAbility(uint8 side) const;
    bool IsUsable(uint8 side, uint32 abilityId) const;

    uint8 GetActive(uint8 side) const { return _active[side]; }
    std::vector<CombatEvent> const& GetEvents() const { return _events; }

    int64 GetState(uint8 pboid, uint32 state) const;
    int64 GetSpeed(uint8 pboid) const;

private:
    struct Context;

    static constexpr uint8 SideOf(uint8 pboid) { return pboid < PBOID_ENEMY_FIRST || pboid == PBOID_ALLY_PAD ? 0 : 1; }
    static constexpr uint8 PadOf(uint8 side) { return side ? PBOID_ENEMY_PAD : PBOID_ALLY_PAD; }
    static constexpr bool IsPet(uint8 pboid) { return pboid < PBOID_ALLY_PAD; }
    uint8 Front(uint8 side) const { return side * 3 + _active[side]; }
    CombatPet* Find(uint8 pboid) const;
    bool Alive(uint8 pboid) const { CombatPet const* pet = Find(pboid); return pet && pet->Health; }
    double AttackBonus(uint8 pboid) const;
    bool Affects(CombatAura const& aura, uint8 pboid) const;
    CombatAura* FindAura(uint32 instance);

    void Act(uint8 side, CombatAction const& action, std::function<CombatEvent()> const& throwTrap);
    void UseAbility(uint8 caster, uint32 abilityId);
    void RunAbilityEvent(uint8 pboid, uint32 abilityId, uint8 event);
    void RunAuraEvent(uint8 pboid, uint8 event, uint8 other);
    void RunAuraTurn(CombatAura const& aura, AbilityTurnRow const& turn, uint8 holder, uint8 other, bool triggered);
    void RunEffects(Context& context, AbilityTurnRow const& turn);
    bool RunEffect(Context& context, AbilityEffectRow const& row, uint8 repeat);
    void ProcessAuras();

    int32 HitChance(Context const& context, uint8 target, int32 accuracy) const;
    double DamageModifier(Context const& context, uint8 target, uint32& flags) const;
    bool Damage(Context& context, uint32 effect, uint8 target, double points, int32 accuracy, int32 variance, bool fixedAmount, bool nonLethal);
    void Heal(Context& context, uint32 effect, uint8 target, double points, int32 variance, bool fixedAmount);
    bool ApplyAura(Context& context, AbilityEffectRow const& row, uint8 target, int32 accuracy, int32 duration, int32 maxAllowed, bool ticksDownFirstRound);
    void RemoveAura(uint32 instance, bool expired);
    void RemoveAurasOfPet(uint8 pboid);
    void Kill(Context& context, uint32 effect, uint8 target, bool bypassPassive);
    bool HasPassive(uint8 pboid, int8 family) const;
    void ApplyPassive(uint8 pboid, uint32 abilityId, int32 remaining, uint32 effect = 0);
    void UpdatePassives();
    void RunEndOfRoundPassives();
    void OnDeath(uint8 pboid, bool bypassPassive);
    bool Swap(uint8 side, uint8 slot);
    void ForceSwap(uint8 side, uint16 type);
    double EstimateValue(uint8 side, uint32 abilityId) const;

    std::vector<CombatPet>* _teams[2];
    uint8 _active[2];
    CombatState& _state;
    std::vector<CombatEvent> _events;
    bool _acted[2] = { false, false };
    bool _replacedBeforeActing[2] = { false, false };
    bool _reachedHalf[6] = { };         // Dragonkin pets that brought a target below half health
    bool _beforeAuras = false;          // the auras of this round have yet to act
    uint8 _firstSide = 0;
    uint8 _depth = 0;
};
}

#endif
