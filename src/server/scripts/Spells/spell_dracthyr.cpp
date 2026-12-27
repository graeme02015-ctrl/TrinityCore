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
 * Scripts for the racial abilities of dracthyr: Soar, Visage, Chosen Identity and Battle Visage.
 *
 * Forms work like the ones of worgen: the client shows the dracthyr model while Altered Form (97709) is applied
 * and the visage (ChrRaces::UnalteredVisualRaceID) while it is not. The display id has to match the form.
 */

#include "ScriptMgr.h"
#include "EventProcessor.h"
#include "MovementInfo.h"
#include "MoveSpline.h"
#include "Player.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <cmath>

enum DracthyrSpells
{
    SPELL_DRACTHYR_ALTERED_FORM             = 97709,
    SPELL_DRACTHYR_BATTLE_VISAGE            = 1289789,
    SPELL_DRACTHYR_CHOSEN_IDENTITY          = 360022,
    SPELL_DRACTHYR_CHOSEN_IDENTITY_PERIODIC = 403617,
    SPELL_DRACTHYR_FLIGHT_STYLE_STEADY      = 404468,
    SPELL_DRACTHYR_HOVER                    = 358267,
    SPELL_DRACTHYR_OLD_FLIGHT               = 57403,
    SPELL_DRACTHYR_OLD_FLIGHT_SPEED         = 40121,
    SPELL_DRACTHYR_SKYRIDING_ENERGY         = 372773,
    SPELL_DRACTHYR_SOAR                     = 369536,
    SPELL_DRACTHYR_SOAR_SKYRIDING           = 430747,
    SPELL_DRACTHYR_SOAR_STEADY_FLIGHT       = 441313,
    SPELL_DRACTHYR_VISAGE_AURA              = 372014
};

namespace
{
constexpr float SOAR_LAUNCH_SPEED = 25.0f;
constexpr Milliseconds SOAR_MOUNT_DELAY = 500ms;        // still moving up, about 10 yards above ground
constexpr float SOAR_IMPULSE_FORWARD = 20.0f;
constexpr float SOAR_IMPULSE_UP = 30.0f;
constexpr Milliseconds SOAR_IMPULSE_INTERVAL = 300ms;
constexpr uint32 SOAR_MAX_IMPULSES = 3;
constexpr Milliseconds SOAR_UPDATE_INTERVAL = 250ms;
constexpr Milliseconds SOAR_LAUNCH_TIMEOUT = 3s;

bool IsDracthyr(Unit const* unit)
{
    return unit->IsPlayer() && (unit->GetRace() == RACE_DRACTHYR_ALLIANCE || unit->GetRace() == RACE_DRACTHYR_HORDE);
}

bool IsInVisage(Unit const* unit)
{
    return !unit->HasAura(SPELL_DRACTHYR_ALTERED_FORM);
}

// Player::InitDisplayIds selects the model that belongs to the current form
void UpdateFormDisplay(Unit* unit)
{
    if (Player* player = unit->ToPlayer(); player && IsDracthyr(player))
    {
        player->InitDisplayIds();
        player->RestoreDisplayId(player->IsMounted());
    }
}

void AssumeDracthyrForm(Unit* unit)
{
    // the regeneration aura is also applied to party members, remove only our own
    unit->RemoveAurasDueToSpell(SPELL_DRACTHYR_VISAGE_AURA, unit->GetGUID());

    // Basepoints 1 for this aura control whether to trigger transform transition animation or not.
    if (IsInVisage(unit))
        unit->CastSpell(unit, SPELL_DRACTHYR_ALTERED_FORM, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_BASE_POINT0, 1));

    UpdateFormDisplay(unit);
}

void AssumeVisage(Unit* unit)
{
    unit->RemoveAurasDueToSpell(SPELL_DRACTHYR_ALTERED_FORM);

    if (!unit->HasAura(SPELL_DRACTHYR_VISAGE_AURA, unit->GetGUID()))
        unit->CastSpell(unit, SPELL_DRACTHYR_VISAGE_AURA, TRIGGERED_FULL_MASK);

    UpdateFormDisplay(unit);
}

// Dracthyr form can't be left while one of its abilities is in use
bool IsUsingDracthyrForm(Unit const* unit)
{
    return unit->HasUnitState(UNIT_STATE_CASTING)
        || unit->HasAura(SPELL_DRACTHYR_SOAR)
        || unit->HasAura(SPELL_DRACTHYR_HOVER)
        || !unit->movespline->Finalized();
}

void RemoveSoarMount(Unit* unit)
{
    unit->RemoveAurasDueToSpell(SPELL_DRACTHYR_SOAR_SKYRIDING);
    unit->RemoveAurasDueToSpell(SPELL_DRACTHYR_SOAR_STEADY_FLIGHT);
}

bool HasSoarMount(Unit const* unit)
{
    return unit->HasAura(SPELL_DRACTHYR_SOAR_SKYRIDING) || unit->HasAura(SPELL_DRACTHYR_SOAR_STEADY_FLIGHT);
}

// Follows Soar from the start of its cast until the caster lands or dismounts
class SoarFlightEvent : public BasicEvent
{
public:
    SoarFlightEvent(Player* player, bool startedInVisage) : _player(player), _startedInVisage(startedInVisage) { }

    bool Execute(uint64 /*e_time*/, uint32 /*p_time*/) override
    {
        if (IsCastingSoar())
            return Reschedule();

        if (!_player->HasAura(SPELL_DRACTHYR_SOAR))
        {
            RemoveSoarMount(_player);
            if (_player->IsAlive() && (_startedInVisage || _player->HasAura(SPELL_DRACTHYR_BATTLE_VISAGE)))
                AssumeVisage(_player);

            return true;
        }

        _flightTime += SOAR_UPDATE_INTERVAL;

        if (HasSoarMount(_player))
            _mounted = true;

        if (_player->HasUnitMovementFlag(MOVEMENTFLAG_FLYING | MOVEMENTFLAG_ADV_FLYING | MOVEMENTFLAG_FALLING | MOVEMENTFLAG_FALLING_FAR))
        {
            _airborne = true;
            _groundedUpdates = 0;
        }
        else if (_airborne)
            ++_groundedUpdates;

        bool dismounted = _mounted && !HasSoarMount(_player);
        bool landed = _groundedUpdates >= 2;
        bool launchFailed = _flightTime >= SOAR_LAUNCH_TIMEOUT && (!_airborne || !_mounted);
        if (dismounted || landed || launchFailed)
            _player->RemoveAurasDueToSpell(SPELL_DRACTHYR_SOAR);

        return Reschedule();
    }

private:
    bool IsCastingSoar() const
    {
        Spell const* spell = _player->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        return spell && spell->GetSpellInfo()->Id == SPELL_DRACTHYR_SOAR;
    }

    bool Reschedule()
    {
        _player->m_Events.AddEventAtOffset(this, SOAR_UPDATE_INTERVAL);
        return false;
    }

    Player* _player;
    bool _startedInVisage;
    bool _mounted = false;
    bool _airborne = false;
    uint32 _groundedUpdates = 0;
    Milliseconds _flightTime = 0ms;
};

// Mounts the caster in the air and pushes until the client reports that it started skyriding
// A push sent on the ground is lost if the client did not finish applying the mount yet
class SoarLaunchEvent : public BasicEvent
{
public:
    explicit SoarLaunchEvent(Player* player) : _player(player) { }

    bool Execute(uint64 /*e_time*/, uint32 /*p_time*/) override
    {
        if (!_player->HasAura(SPELL_DRACTHYR_SOAR))
            return true;

        if (!_mounted)
        {
            _mounted = true;
            if (_player->HasAura(SPELL_DRACTHYR_FLIGHT_STYLE_STEADY))
            {
                _player->CastSpell(_player, SPELL_DRACTHYR_SOAR_STEADY_FLIGHT, TRIGGERED_FULL_MASK);
                return true;
            }

            _player->CastSpell(_player, SPELL_DRACTHYR_SOAR_SKYRIDING, TRIGGERED_FULL_MASK);
            if (!_player->HasAura(SPELL_DRACTHYR_SOAR_SKYRIDING))
                return true;

            // characters without flight training don't get these from the mount aura
            if (!_player->GetFlightCapabilityID())
                _player->SetFlightCapabilityID(1, true);

            _player->SetCanFly(true);
            _player->SetCanAdvFly(true);
            _player->SetCanDoubleJump(true);
            if (!_player->HasAura(SPELL_DRACTHYR_SKYRIDING_ENERGY))
                _player->CastSpell(_player, SPELL_DRACTHYR_SKYRIDING_ENERGY, TRIGGERED_FULL_MASK);

            _player->m_Events.AddEventAtOffset(this, 100ms);
            return false;
        }

        if (!_player->HasAura(SPELL_DRACTHYR_SOAR_SKYRIDING))
            return true;

        if (_impulses && _player->HasUnitMovementFlag(MOVEMENTFLAG_ADV_FLYING))
            return true;

        float orientation = _player->GetOrientation();
        _player->AddMoveImpulse(Position(SOAR_IMPULSE_FORWARD * std::cos(orientation), SOAR_IMPULSE_FORWARD * std::sin(orientation), SOAR_IMPULSE_UP));
        if (++_impulses >= SOAR_MAX_IMPULSES)
            return true;

        _player->m_Events.AddEventAtOffset(this, SOAR_IMPULSE_INTERVAL);
        return false;
    }

private:
    Player* _player;
    bool _mounted = false;
    uint32 _impulses = 0;
};

// Returns players with Battle Visage to their visage when the draconic spell is finished
class BattleVisageReturnEvent : public BasicEvent
{
public:
    explicit BattleVisageReturnEvent(Player* player) : _player(player) { }

    bool Execute(uint64 /*e_time*/, uint32 /*p_time*/) override
    {
        if (!_player->HasAura(SPELL_DRACTHYR_BATTLE_VISAGE) || IsInVisage(_player))
            return true;

        if (!_player->IsAlive() || IsUsingDracthyrForm(_player))
        {
            _player->m_Events.AddEventAtOffset(this, 500ms);
            return false;
        }

        AssumeVisage(_player);
        return true;
    }

private:
    Player* _player;
};
}

// 351239 - Visage
class spell_dracthyr_visage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRACTHYR_ALTERED_FORM, SPELL_DRACTHYR_VISAGE_AURA });
    }

    SpellCastResult CheckCast()
    {
        if (!IsDracthyr(GetCaster()) || GetCaster()->HasAura(SPELL_DRACTHYR_SOAR))
        {
            SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_CANT_TRANSFORM);
            return SPELL_FAILED_CUSTOM_ERROR;
        }

        return SPELL_CAST_OK;
    }

    void HandleTransform() const
    {
        Unit* caster = GetCaster();
        if (IsInVisage(caster))
            AssumeDracthyrForm(caster);
        else
            AssumeVisage(caster);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dracthyr_visage::CheckCast);
        AfterCast += SpellCastFn(spell_dracthyr_visage::HandleTransform);
    }
};

// 372014 - Visage
class spell_dracthyr_visage_aura : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        // only increases out of combat regeneration
        if (GetTarget()->IsInCombat())
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dracthyr_visage_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_OBS_MOD_HEALTH);
    }
};

// 360022 - Chosen Identity
class spell_dracthyr_chosen_identity : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRACTHYR_CHOSEN_IDENTITY_PERIODIC });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_DRACTHYR_CHOSEN_IDENTITY_PERIODIC, TRIGGERED_FULL_MASK);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DRACTHYR_CHOSEN_IDENTITY_PERIODIC);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dracthyr_chosen_identity::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dracthyr_chosen_identity::OnRemove, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }
};

// 403617 - Chosen Identity
class spell_dracthyr_chosen_identity_periodic : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRACTHYR_ALTERED_FORM, SPELL_DRACTHYR_VISAGE_AURA });
    }

    // Only react to entering and leaving combat, the player is free to switch forms at any other time
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (target->IsInCombat())
        {
            // evokers transform when they cast draconic spells instead
            if (!_wasInCombat && target->GetClass() != CLASS_EVOKER)
                AssumeDracthyrForm(target);

            _wasInCombat = true;
        }
        else if (_wasInCombat && target->IsAlive() && !IsUsingDracthyrForm(target))
        {
            AssumeVisage(target);
            _wasInCombat = false;
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dracthyr_chosen_identity_periodic::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

    bool _wasInCombat = false;
};

// 1289789 - Battle Visage
class spell_dracthyr_battle_visage : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRACTHYR_ALTERED_FORM, SPELL_DRACTHYR_VISAGE_AURA });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Player* player = GetTarget()->ToPlayer())
            player->m_Events.AddEventAtOffset(new BattleVisageReturnEvent(player), 1ms);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dracthyr_battle_visage::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }
};

// 369536 - Soar
class spell_dracthyr_soar : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRACTHYR_SOAR_SKYRIDING, SPELL_DRACTHYR_SOAR_STEADY_FLIGHT, SPELL_DRACTHYR_SKYRIDING_ENERGY });
    }

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (!caster->IsPlayer())
            return SPELL_FAILED_DONT_REPORT;

        if (caster->IsInCombat())
            return SPELL_FAILED_AFFECTING_COMBAT;

        if (caster->IsMounted())
            return SPELL_FAILED_NOT_MOUNTED;

        return SPELL_CAST_OK;
    }

    void OnPrecast() override
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        bool startedInVisage = IsDracthyr(player) && IsInVisage(player);
        if (startedInVisage)
            AssumeDracthyrForm(player);

        player->m_Events.AddEventAtOffset(new SoarFlightEvent(player, startedInVisage), SOAR_UPDATE_INTERVAL);
    }

    void HandleLaunch() const
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || !player->HasAura(SPELL_DRACTHYR_SOAR))
            return;

        player->KnockbackFrom(player->GetPosition(), 0.0f, SOAR_LAUNCH_SPEED);
        player->m_Events.AddEventAtOffset(new SoarLaunchEvent(player), SOAR_MOUNT_DELAY);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dracthyr_soar::CheckCast);
        AfterCast += SpellCastFn(spell_dracthyr_soar::HandleLaunch);
    }
};

// 369536 - Soar
class spell_dracthyr_soar_aura : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        // Value 1 makes the client display the skyriding description
        amount = GetUnitOwner()->HasAura(SPELL_DRACTHYR_FLIGHT_STYLE_STEADY) ? 0 : 1;
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        RemoveSoarMount(GetTarget());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dracthyr_soar_aura::CalculateAmount, EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dracthyr_soar_aura::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class player_dracthyr_forms : public PlayerScript
{
public:
    player_dracthyr_forms() : PlayerScript("player_dracthyr_forms") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!IsDracthyr(player))
            return;

        // flights are not continued after login
        player->RemoveAurasDueToSpell(SPELL_DRACTHYR_SOAR);
        RemoveSoarMount(player);
        // leftovers of the generic flight buffs Soar was linked to before it had a script, would allow flying forever
        player->RemoveAurasDueToSpell(SPELL_DRACTHYR_OLD_FLIGHT);
        player->RemoveAurasDueToSpell(SPELL_DRACTHYR_OLD_FLIGHT_SPEED);
        UpdateVisageAura(player);
        // auras are loaded after the display id
        UpdateFormDisplay(player);
    }

    void OnMapChanged(Player* player) override
    {
        if (IsDracthyr(player))
            UpdateVisageAura(player);
    }

    void OnSpellCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        if (player->GetClass() != CLASS_EVOKER || spell->IsTriggered() || !IsDracthyr(player))
            return;

        bool hasBattleVisage = player->HasAura(SPELL_DRACTHYR_BATTLE_VISAGE);
        if (!RequiresDracthyrForm(player, spell->GetSpellInfo(), hasBattleVisage))
            return;

        if (!IsInVisage(player))
            return;

        AssumeDracthyrForm(player);
        if (hasBattleVisage)
            player->m_Events.AddEventAtOffset(new BattleVisageReturnEvent(player), 1500ms);
    }

private:
    // removed every time the player leaves a map
    static void UpdateVisageAura(Player* player)
    {
        if (IsInVisage(player) && !player->HasAura(SPELL_DRACTHYR_VISAGE_AURA, player->GetGUID()))
            player->CastSpell(player, SPELL_DRACTHYR_VISAGE_AURA, TRIGGERED_FULL_MASK);
    }

    static bool RequiresDracthyrForm(Player const* player, SpellInfo const* spellInfo, bool hasBattleVisage)
    {
        switch (spellInfo->Id)
        {
            case 403631: // Breath of Eons
            case 442204: // Breath of Eons
            case 357210: // Deep Breath
            case 433874: // Deep Breath
            case 355936: // Dream Breath
            case 382614: // Dream Breath
            case 359816: // Dream Flight
            case 359073: // Eternity Surge
            case 382411: // Eternity Surge
            case 357208: // Fire Breath
            case 382266: // Fire Breath
            case SPELL_DRACTHYR_HOVER:
            case 370665: // Rescue
            case 406732: // Spatial Paradox
            case 396286: // Upheaval
            case 408092: // Upheaval
            case 360995: // Verdant Embrace
            case 374227: // Zephyr
                return true;
            default:
                break;
        }

        // without Battle Visage every evoker ability used for fighting transforms, utility spells can be cast in both forms
        return !hasBattleVisage && spellInfo->SpellFamilyName == SPELLFAMILY_EVOKER && (player->IsInCombat() || !spellInfo->IsPositive());
    }
};

void AddSC_dracthyr_spell_scripts()
{
    RegisterSpellScript(spell_dracthyr_visage);
    RegisterSpellScript(spell_dracthyr_visage_aura);
    RegisterSpellScript(spell_dracthyr_chosen_identity);
    RegisterSpellScript(spell_dracthyr_chosen_identity_periodic);
    RegisterSpellScript(spell_dracthyr_battle_visage);
    RegisterSpellAndAuraScriptPair(spell_dracthyr_soar, spell_dracthyr_soar_aura);
    new player_dracthyr_forms();
}
