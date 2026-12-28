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

/*
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "npc_pet_hun_".
 */

#include "ScriptMgr.h"
#include "CombatManager.h"
#include "Containers.h"
#include "CreatureAIImpl.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "TemporarySummon.h"
#include "Timer.h"

enum HunterSpells
{
    SPELL_HUNTER_BEAR_DAMAGE_BONUS          = 1225858,
    SPELL_HUNTER_BEAST_CLEAVE               = 118455,
    SPELL_HUNTER_BESTIAL_WRATH              = 19574,
    SPELL_HUNTER_BESTIAL_WRATH_DIRE_BEAST   = 1235388,
    SPELL_HUNTER_CRIPPLING_POISON           = 30981, // Viper
    SPELL_HUNTER_DARK_MINION_SHOOT          = 1264357,
    SPELL_HUNTER_DEADLY_POISON_PASSIVE      = 34657, // Venomous Snake
    SPELL_HUNTER_DIRE_CLEAVE                = 1217524,
    SPELL_HUNTER_DIRE_FRENZY                = 385810,
    SPELL_HUNTER_MIND_NUMBING_POISON        = 25810, // Viper
    SPELL_HUNTER_PET_DAMAGE_BONUS           = 1284992,
    SPELL_HUNTER_RAVENOUS_LEAP              = 459753,
    SPELL_HUNTER_REND_FLESH                 = 471999,
    SPELL_HUNTER_WILDSPEAKER                = 1232739
};

enum HunterCreatures
{
    NPC_HUNTER_VIPER                        = 19921,
    NPC_DARK_HOUND                          = 225190,
    NPC_FENRYR                              = 228224,
    NPC_HOWL_BEAR                           = 234018
};

// 62005 - Dire Beast
// 110063 - Dire Beast
// 225190 - Dark Hound
// 228224 - Fenryr
// 228226 - Hati
// 234018 - Bear (Howl of the Pack Leader)
struct npc_pet_hunter_dire_beast : public ScriptedAI
{
    npc_pet_hunter_dire_beast(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCorpseDelay(0);
        if (me->GetEntry() == NPC_DARK_HOUND)
            me->SetMeleeDamageSchool(SPELL_SCHOOL_SHADOW);
    }

    void JustAppeared() override
    {
        // already on the way to its target
        if (!me->GetVictim())
            ScriptedAI::JustAppeared();
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Unit* hunter = summoner->ToUnit();
        if (!hunter)
            return;

        ApplyBonuses(hunter);

        Unit* target = SelectTarget();
        if (!target)
            return;

        AttackStart(target);

        switch (me->GetEntry())
        {
            case NPC_FENRYR:
                me->CastSpell(target, SPELL_HUNTER_RAVENOUS_LEAP, TRIGGERED_FULL_MASK);
                break;
            case NPC_HOWL_BEAR:
                me->CastSpell(target->GetPosition(), SPELL_HUNTER_REND_FLESH, TRIGGERED_FULL_MASK);
                break;
            default:
                break;
        }
    }

    void ApplyBonuses(Unit* hunter)
    {
        if (me->GetEntry() == NPC_HOWL_BEAR)
            me->CastSpell(me, SPELL_HUNTER_BEAR_DAMAGE_BONUS, TRIGGERED_FULL_MASK);

        // damage bonus granted by specialization
        me->CastSpell(me, SPELL_HUNTER_PET_DAMAGE_BONUS, TRIGGERED_FULL_MASK);
        if (AuraEffect const* direFrenzy = hunter->GetAuraEffect(SPELL_HUNTER_DIRE_FRENZY, EFFECT_1))
        {
            if (AuraEffect* damageBonus = me->GetAuraEffect(SPELL_HUNTER_PET_DAMAGE_BONUS, EFFECT_0))
            {
                SpellEffectValue amount = 100 + damageBonus->GetAmount();
                AddPct(amount, direFrenzy->GetAmount());
                damageBonus->ChangeAmount(amount - 100);
            }
        }

        if (AuraEffect const* direCleave = hunter->GetAuraEffect(SPELL_HUNTER_DIRE_CLEAVE, EFFECT_1))
        {
            CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
            args.AddSpellMod(SPELLVALUE_DURATION, direCleave->GetAmountAsInt());
            me->CastSpell(me, SPELL_HUNTER_BEAST_CLEAVE, args);
        }

        if (Aura const* bestialWrath = hunter->GetAura(SPELL_HUNTER_BESTIAL_WRATH))
        {
            if (hunter->HasAura(SPELL_HUNTER_WILDSPEAKER))
            {
                CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
                args.AddSpellMod(SPELLVALUE_DURATION, bestialWrath->GetDuration());
                me->CastSpell(me, SPELL_HUNTER_BESTIAL_WRATH_DIRE_BEAST, args);
            }
        }
    }

    bool CanFight(Unit const* target) const
    {
        return target && target->IsAlive() && me->IsValidAttackTarget(target) && !target->HasBreakableByDamageCrowdControlAura();
    }

    Unit* SelectTarget() const
    {
        Unit* hunter = me->GetOwner();
        if (!hunter)
            return nullptr;

        if (Player const* player = hunter->ToPlayer())
        {
            if (Unit* selected = ObjectAccessor::GetUnit(*player, player->GetTarget()))
                if (CanFight(selected) && hunter->IsInCombatWith(selected))
                    return selected;

            if (Pet const* pet = player->GetPet())
                if (CanFight(pet->GetVictim()))
                    return pet->GetVictim();
        }

        if (CanFight(hunter->GetVictim()))
            return hunter->GetVictim();

        Unit* nearest = nullptr;
        for (auto const& [guid, combatRef] : hunter->GetCombatManager().GetPvECombatRefs())
        {
            Unit* enemy = combatRef->GetOther(hunter);
            if (CanFight(enemy) && (!nearest || me->GetDistanceOrder(enemy, nearest)))
                nearest = enemy;
        }

        return nearest;
    }

    // they never give up while they are here
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _targetCheckTimer.Update(diff);
        if (!_targetCheckTimer.Passed())
            return;

        _targetCheckTimer.Reset(200ms);

        if (CanFight(me->GetVictim()))
            return;

        if (Unit* target = SelectTarget())
            AttackStart(target);
        else if (me->GetVictim() || !me->HasUnitState(UNIT_STATE_FOLLOW))
        {
            me->AttackStop();
            if (Unit* hunter = me->GetOwner())
                me->GetMotionMaster()->MoveFollow(hunter, PET_FOLLOW_DIST, me->GetFollowAngle());
        }
    }

protected:
    TimeTracker _targetCheckTimer = 200ms;
};

// 255153 - Dark Minion
struct npc_pet_hunter_dark_minion : public npc_pet_hunter_dire_beast
{
    npc_pet_hunter_dark_minion(Creature* creature) : npc_pet_hunter_dire_beast(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetCanMelee(false);
        _shootTimer.Reset(randtime(1s, 1500ms));
        if (Unit* target = SelectTarget())
            AttackStart(target);
    }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 35.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        npc_pet_hunter_dire_beast::UpdateAI(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _shootTimer.Update(diff);
        if (!_shootTimer.Passed() || !CanFight(me->GetVictim()))
            return;

        // the next arrow follows a moment after this one is fired
        if (me->CastSpell(me->GetVictim(), SPELL_HUNTER_DARK_MINION_SHOOT, false) == SPELL_CAST_OK)
            _shootTimer.Reset(randtime(350ms, 650ms));
        else
            _shootTimer.Reset(500ms);
    }

private:
    TimeTracker _shootTimer = 1250ms;
};

struct npc_pet_hunter_snake_trap : public ScriptedAI
{
    npc_pet_hunter_snake_trap(Creature* creature) : ScriptedAI(creature), _isViper(false), _spellTimer(0) { }

    void JustEngagedWith(Unit* /*who*/) override { }

    void JustAppeared() override
    {
        _isViper = me->GetEntry() == NPC_HUNTER_VIPER ? true : false;

        me->SetMaxHealth(uint32(107 * (me->GetLevel() - 40) * 0.025f));
        // Add delta to make them not all hit the same time
        me->SetBaseAttackTime(BASE_ATTACK, me->GetBaseAttackTime(BASE_ATTACK) + urandms(0,6));

        if (!_isViper && !me->HasAura(SPELL_HUNTER_DEADLY_POISON_PASSIVE))
            DoCast(me, SPELL_HUNTER_DEADLY_POISON_PASSIVE, true);
    }

    // Redefined for random target selection:
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (me->GetVictim() && me->GetVictim()->HasBreakableByDamageCrowdControlAura())
        { // don't break cc
            me->GetThreatManager().ClearFixate();
            me->InterruptNonMeleeSpells(false);
            me->AttackStop();
            return;
        }

        if (me->IsSummon() && !me->GetThreatManager().GetFixateTarget())
        { // find new target
            Unit* summoner = me->ToTempSummon()->GetSummonerUnit();

            std::vector<Unit*> targets;

            auto addTargetIfValid = [this, &targets, summoner](CombatReference* ref) mutable
            {
                Unit* enemy = ref->GetOther(summoner);
                if (!enemy->HasBreakableByDamageCrowdControlAura() && me->CanCreatureAttack(enemy) && me->IsWithinDistInMap(enemy, me->GetAttackDistance(enemy)))
                    targets.push_back(enemy);
            };

            for (std::pair<ObjectGuid const, PvPCombatReference*> const& pair : summoner->GetCombatManager().GetPvPCombatRefs())
                addTargetIfValid(pair.second);

            if (targets.empty())
                for (std::pair<ObjectGuid const, CombatReference*> const& pair : summoner->GetCombatManager().GetPvECombatRefs())
                    addTargetIfValid(pair.second);

            for (Unit* target : targets)
                me->EngageWithTarget(target);

            if (!targets.empty())
            {
                Unit* target = Trinity::Containers::SelectRandomContainerElement(targets);
                me->GetThreatManager().FixateTarget(target);
            }
        }

        if (!UpdateVictim())
            return;

        // Viper
        if (_isViper)
        {
            if (_spellTimer <= diff)
            {
                if (!urand(0, 2)) // 33% chance to cast
                    DoCastVictim(RAND(SPELL_HUNTER_MIND_NUMBING_POISON, SPELL_HUNTER_CRIPPLING_POISON));

                _spellTimer = 3000;
            }
            else
                _spellTimer -= diff;
        }
    }

private:
    bool _isViper;
    uint32 _spellTimer;
};

// 234170 - Wyvern (Howl of the Pack Leader)
struct npc_pet_hunter_wyvern : public ScriptedAI
{
    npc_pet_hunter_wyvern(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        // only watches over the hunter, its damage bonus is a spell of the hunter
        me->SetReactState(REACT_PASSIVE);
        me->SetUninteractible(true);
        me->SetImmuneToAll(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 /*diff*/) override { }
};

void AddSC_hunter_pet_scripts()
{
    RegisterCreatureAI(npc_pet_hunter_dire_beast);
    RegisterCreatureAI(npc_pet_hunter_dark_minion);
    RegisterCreatureAI(npc_pet_hunter_snake_trap);
    RegisterCreatureAI(npc_pet_hunter_wyvern);
}
