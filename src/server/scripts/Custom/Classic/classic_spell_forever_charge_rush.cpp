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

// Forever: warrior Charge (ranks 100, 6178, 11578) works like Demon Hunter Fel Rush.
//
// The hotfix in Hotfix_Charge_FelRush.sql turns Charge's effect 0 into "charge to a location 20 yd in front of you"
// (SPELL_EFFECT_CHARGE_DEST 149, TARGET_DEST_CASTER_FRONT_LEAP 55, radius 20 yd) and empties effect 2 (the stun trigger),
// so the client lets you press Charge with or without a target.
//
// This script then decides where the dash goes:
//  - you have a living enemy selected, 8-25 yd away (Charge's normal range), in line of sight and reachable on foot:
//    the dash goes to that enemy, and on arrival it is stunned (Charge Stun 7922) and you start auto attack;
//  - otherwise: you dash 20 yd straight ahead (stopping at walls), like Fel Rush.
// Rage (effect 1) is given either way. The "only out of combat" rule of Charge is unchanged (it is in the spell's data).
//
// Needs the world DB rows in World_Charge_FelRush_Script.sql (spell_script_names).

#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

enum ForeverChargeRush : uint32
{
    SPELL_FOREVER_CHARGE_STUN = 7922
};

static constexpr float FOREVER_CHARGE_MIN_RANGE = 8.0f;
static constexpr float FOREVER_CHARGE_MAX_RANGE = 25.0f;

// 100, 6178, 11578 - Charge
class spell_forever_charge_rush : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FOREVER_CHARGE_STUN });
    }

    SpellCastResult CheckRoot()
    {
        if (Unit* caster = GetCaster()->ToUnit())
            if (caster->HasUnitState(UNIT_STATE_ROOT))
                return SPELL_FAILED_ROOTED;
        return SPELL_CAST_OK;
    }

    // The enemy to charge at, or nullptr for a plain forward dash.
    Unit* FindChargeTarget(Unit* caster) const
    {
        Unit* target = GetExplTargetUnit();
        if (!target || target == caster)
            if (Player* player = caster->ToPlayer())
                target = player->GetSelectedUnit();
        if (!target || target == caster)
            target = caster->GetVictim();

        if (!target || target == caster || !target->IsAlive() || !caster->IsValidAttackTarget(target))
            return nullptr;

        // same distance rule as the old Charge (8-25 yd, measured between the edges of the two characters)
        float const dist = caster->GetDistance(target);
        if (dist < FOREVER_CHARGE_MIN_RANGE || dist > FOREVER_CHARGE_MAX_RANGE)
            return nullptr;

        if (!caster->IsWithinLOSInMap(target))
            return nullptr;

        return target;
    }

    void SelectDestination(SpellDestination& dest)
    {
        Unit* caster = GetCaster()->ToUnit();
        if (!caster)
            return;

        Unit* target = FindChargeTarget(caster);
        if (!target)
            return; // keep the 20 yd forward dash the spell data picked

        // stop at the edge of the target, on the side facing us (same as the normal Charge effect)
        Position pos = target->GetFirstCollisionPosition(target->GetCombatReach(), target->GetRelativeAngle(caster));

        // only charge if the target can be reached on foot without a long detour, otherwise dash forward
        PathGenerator path(caster);
        path.SetSlopeCoefficient(0.0f);
        bool const result = path.CalculatePath(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), false);
        if (!result || (path.GetPathType() & (PATHFIND_NOPATH | PATHFIND_SHORT | PATHFIND_INCOMPLETE)))
            return;
        if (path.GetPathLength() > FOREVER_CHARGE_MAX_RANGE * 1.5f)
            return;

        dest.Relocate(pos);
        _target = target->GetGUID();
    }

    // runs when the dash arrives (the charge effect delays the hit until the movement ends)
    void HandleArrival(SpellEffIndex /*effIndex*/)
    {
        if (_target.IsEmpty())
            return;

        Unit* caster = GetCaster()->ToUnit();
        if (!caster)
            return;

        Unit* target = ObjectAccessor::GetUnit(*caster, _target);
        if (!target || !target->IsAlive() || !caster->IsValidAttackTarget(target))
            return;

        caster->SetFacingToObject(target);
        caster->CastSpell(target, SPELL_FOREVER_CHARGE_STUN, CastSpellExtraArgs(TRIGGERED_FULL_MASK).SetTriggeringSpell(GetSpell()));
        caster->Attack(target, true);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_forever_charge_rush::CheckRoot);
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_forever_charge_rush::SelectDestination, EFFECT_0, TARGET_DEST_CASTER_FRONT_LEAP);
        OnEffectHit += SpellEffectFn(spell_forever_charge_rush::HandleArrival, EFFECT_0, SPELL_EFFECT_CHARGE_DEST);
    }

    ObjectGuid _target;
};

void AddSC_classic_spell_forever_charge_rush()
{
    RegisterSpellScript(spell_forever_charge_rush);
}
