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
 * Scripts for spells with SPELLFAMILY_WARRIOR and SPELLFAMILY_GENERIC spells used by warrior players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_warr_".
 */

#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "CellImpl.h"
#include "Containers.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "Group.h"
#include "Map.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellScript.h"
#include "TaskScheduler.h"

enum WarriorSpells
{
    SPELL_WARRIOR_ALWAYS_ANGRY                            = 280270,
    SPELL_WARRIOR_ARMS_12_1_CLASS_SET_2PC                 = 1296643,
    SPELL_WARRIOR_ARTERIAL_BLEED                          = 440995,
    SPELL_WARRIOR_AVATAR                                  = 107574,
    SPELL_WARRIOR_AVATAR_OF_THE_STORM                     = 437134,
    SPELL_WARRIOR_BATTLEFIELD_COMMANDER                   = 424742,
    SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_BUFF             = 386397,
    SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_COOLDOWN         = 456447,
    SPELL_WARRIOR_BATTLE_STANCE                           = 386164,
    SPELL_WARRIOR_BERSERK                                 = 1269349,
    SPELL_WARRIOR_BERSERKER_STANCE                        = 386196,
    SPELL_WARRIOR_BEST_SERVED_COLD                        = 202560,
    SPELL_WARRIOR_BLADESTORM                              = 227847,
    SPELL_WARRIOR_BLADESTORM_PERIODIC_WHIRLWIND           = 50622,
    SPELL_WARRIOR_BLADESTORM_SLAYER                       = 446035,
    SPELL_WARRIOR_BLOODBATH                               = 335096,
    SPELL_WARRIOR_BLOODBATH_BLEED                         = 113344,
    SPELL_WARRIOR_BLOODLETTING                            = 383154,
    SPELL_WARRIOR_BLOODSURGE_ENERGIZE                     = 384362,
    SPELL_WARRIOR_BLOODTHIRST                             = 23881,
    SPELL_WARRIOR_BLOODTHIRST_HEAL                        = 117313,
    SPELL_WARRIOR_BLOOD_AND_THUNDER                       = 384277,
    SPELL_WARRIOR_BLOODY_REBUKE                           = 1300690,
    SPELL_WARRIOR_BONESHAKER                              = 429639,
    SPELL_WARRIOR_BONESHAKER_SLOW                         = 458480,
    SPELL_WARRIOR_BOUNDING_STRIDE                         = 202164,
    SPELL_WARRIOR_BOUNDING_STRIDE_AURA                    = 202163,
    SPELL_WARRIOR_BROAD_STROKES                           = 1261049,
    SPELL_WARRIOR_BRUTAL_FINISH_BUFF                      = 446918,
    SPELL_WARRIOR_BRUTAL_FINISH_TALENT                    = 446085,
    SPELL_WARRIOR_BRUTE_FORCE                             = 1261046,
    SPELL_WARRIOR_BURST_OF_POWER_BUFF                     = 437121,
    SPELL_WARRIOR_CAPACITANCE                             = 1270724,
    SPELL_WARRIOR_CARVING_BLADES                          = 1300463,
    SPELL_WARRIOR_CELERITOUS_CONCLUSION                   = 1270710,
    SPELL_WARRIOR_CELERITOUS_CONCLUSION_CRIT              = 1270846,
    SPELL_WARRIOR_CELERITOUS_CONCLUSION_HASTE             = 1270843,
    SPELL_WARRIOR_CHAMPIONS_LEAP_JUMP                     = 1271982,
    SPELL_WARRIOR_CHAMPIONS_SPEAR_AREATRIGGER             = 376081,
    SPELL_WARRIOR_CHAMPIONS_SPEAR_CHAIN_VISUAL            = 376085,
    SPELL_WARRIOR_CHAMPIONS_SPEAR_DAMAGE                  = 376080,
    SPELL_WARRIOR_CHAMPIONS_SPEAR_PULL                    = 376084,
    SPELL_WARRIOR_CHARGE                                  = 100,
    SPELL_WARRIOR_CHARGE_DROP_FIRE_PERIODIC               = 126661,
    SPELL_WARRIOR_CHARGE_EFFECT                           = 198337,
    SPELL_WARRIOR_CHARGE_ROOT_EFFECT                      = 105771,
    SPELL_WARRIOR_CLEAVE                                  = 845,
    SPELL_WARRIOR_COLD_STEEL_HOT_BLOOD_TALENT             = 383959,
    SPELL_WARRIOR_COLLATERAL_DAMAGE                       = 334779,
    SPELL_WARRIOR_COLLATERAL_DAMAGE_BUFF                  = 334783,
    SPELL_WARRIOR_COLOSSAL_MIGHT_BUFF                     = 440989,
    SPELL_WARRIOR_COLOSSUS_SMASH                          = 167105,
    SPELL_WARRIOR_COLOSSUS_SMASH_AURA                     = 208086,
    SPELL_WARRIOR_CONCUSSIVE_SLAM                         = 1300660,
    SPELL_WARRIOR_CRASHING_THUNDER                        = 436707,
    SPELL_WARRIOR_CRITICAL_THINKING_ENERGIZE              = 392776,
    SPELL_WARRIOR_CRUSHING_COMBO_BUFF                     = 1261189,
    SPELL_WARRIOR_CULLING_CYCLONE                         = 444778,
    SPELL_WARRIOR_DEATH_DRIVE                             = 444770,
    SPELL_WARRIOR_DEATH_DRIVE_HEAL                        = 445630,
    SPELL_WARRIOR_DECIMATOR                               = 1270704,
    SPELL_WARRIOR_DEEP_WOUNDS                             = 262115,
    SPELL_WARRIOR_DEFT_EXPERIENCE                         = 383295,
    SPELL_WARRIOR_DEMOLISH_FINAL                          = 440888,
    SPELL_WARRIOR_DEMOLISH_FIRST                          = 440884,
    SPELL_WARRIOR_DEMOLISH_SECOND                         = 440886,
    SPELL_WARRIOR_DEMORALIZING_SHOUT                      = 1160,
    SPELL_WARRIOR_DEVASTATING_FOCUS                       = 1264330,
    SPELL_WARRIOR_DEVASTATING_FOCUS_DEBUFF                = 1277983,
    SPELL_WARRIOR_DEVASTATOR                              = 236279,
    SPELL_WARRIOR_DOMINANCE_OF_THE_COLOSSUS               = 429636,
    SPELL_WARRIOR_DREADNAUGHT                             = 262150,
    SPELL_WARRIOR_DREADNAUGHT_DAMAGE                      = 315961,
    SPELL_WARRIOR_EARTHQUAKER                             = 440992,
    SPELL_WARRIOR_EARTHQUAKER_KNOCK_UP                    = 441668,
    SPELL_WARRIOR_ENRAGE                                  = 184362,
    SPELL_WARRIOR_EXECUTE                                 = 20647,
    SPELL_WARRIOR_EXECUTE_DAMAGE                          = 260798,
    SPELL_WARRIOR_EXECUTIONER                             = 445584,
    SPELL_WARRIOR_FATAL_MARK                              = 383704,
    SPELL_WARRIOR_FATAL_MARK_DAMAGE                       = 383706,
    SPELL_WARRIOR_FEARLESS                                = 1271925,
    SPELL_WARRIOR_FERVOR_OF_BATTLE                        = 202316,
    SPELL_WARRIOR_FIERCE_FOLLOWTHROUGH_BUFF               = 458689,
    SPELL_WARRIOR_FLASHING_SKIES                          = 437079,
    SPELL_WARRIOR_FRENZIED_ENRAGE                         = 383848,
    SPELL_WARRIOR_FRESH_MEAT_DEBUFF                       = 316044,
    SPELL_WARRIOR_FRESH_MEAT_TALENT                       = 215568,
    SPELL_WARRIOR_FROTHING_BERSERKER_ENERGIZE             = 392793,
    SPELL_WARRIOR_FUELED_BY_VIOLENCE_HEAL                 = 383104,
    SPELL_WARRIOR_FURY_12_1_CLASS_SET_2PC                 = 1296645,
    SPELL_WARRIOR_FURY_12_1_CLASS_SET_4PC                 = 1296646,
    SPELL_WARRIOR_GLYPH_OF_THE_BLAZING_TRAIL              = 123779,
    SPELL_WARRIOR_GROUND_CURRENT                          = 436148,
    SPELL_WARRIOR_GROUND_CURRENT_DAMAGE                   = 460670,
    SPELL_WARRIOR_GUSHING_WOUND                           = 385042,
    SPELL_WARRIOR_HACK_AND_SLASH_BUFF                     = 383873,
    SPELL_WARRIOR_HEAVY_HANDED                            = 1235088,
    SPELL_WARRIOR_HEAVY_REPERCUSSIONS                     = 203177,
    SPELL_WARRIOR_HEROIC_LEAP                             = 6544,
    SPELL_WARRIOR_HEROIC_MIGHT                            = 1292058,
    SPELL_WARRIOR_HEROIC_MIGHT_TALENT                     = 1269307,
    SPELL_WARRIOR_HEROIC_STRIKE                           = 1269383,
    SPELL_WARRIOR_IGNORE_PAIN                             = 190456,
    SPELL_WARRIOR_IMMINENT_DEMISE                         = 444769,
    SPELL_WARRIOR_IMMINENT_DEMISE_BUFF                    = 445606,
    SPELL_WARRIOR_IMPENDING_VICTORY                       = 202168,
    SPELL_WARRIOR_IMPENDING_VICTORY_HEAL                  = 202166,
    SPELL_WARRIOR_IMPENETRABLE_WALL                       = 384072,
    SPELL_WARRIOR_IMPROVED_EXECUTE_ARMS                   = 316405,
    SPELL_WARRIOR_IMPROVED_RAGING_BLOW                    = 383854,
    SPELL_WARRIOR_IMPROVED_WHIRLWIND                      = 12950,
    SPELL_WARRIOR_INDOMITABLE_HEAL                        = 316643,
    SPELL_WARRIOR_INTERVENE_AURA                          = 147833,
    SPELL_WARRIOR_INTERVENE_CHARGE                        = 316531,
    SPELL_WARRIOR_INTIMIDATING_SHOUT_MENACE_AOE           = 316595,
    SPELL_WARRIOR_INTO_THE_FRAY_BUFF                      = 202602,
    SPELL_WARRIOR_INVIGORATING_FURY                       = 385174,
    SPELL_WARRIOR_INVIGORATING_FURY_TALENT                = 383468,
    SPELL_WARRIOR_IN_FOR_THE_KILL                         = 248621,
    SPELL_WARRIOR_IN_FOR_THE_KILL_HASTE                   = 248622,
    SPELL_WARRIOR_JAVELINEER                              = 1271948,
    SPELL_WARRIOR_JAVELINEER_COOLDOWN                     = 1277108,
    SPELL_WARRIOR_JAVELINEER_SILENCE                      = 1277104,
    SPELL_WARRIOR_JUST_WARMING_UP                         = 1261048,
    SPELL_WARRIOR_KILL_OR_BE_KILLED_COOLDOWN              = 1265598,
    SPELL_WARRIOR_KILL_OR_BE_KILLED_FULFILLED             = 1265645,
    SPELL_WARRIOR_KILL_OR_BE_KILLED_INSTAKILL             = 1265646,
    SPELL_WARRIOR_KILL_OR_BE_KILLED_PROC                  = 1265600,
    SPELL_WARRIOR_KILL_OR_BE_KILLED_TARGET                = 1265641,
    SPELL_WARRIOR_LIGHTNING_STRIKE                        = 435791,
    SPELL_WARRIOR_LIGHTNING_STRIKES                       = 434969,
    SPELL_WARRIOR_MASS_EXECUTION                          = 1273075,
    SPELL_WARRIOR_MASTER_OF_WARFARE_DAMAGE_TALENT         = 1269306,
    SPELL_WARRIOR_MASTER_OF_WARFARE_PROC                  = 1269391,
    SPELL_WARRIOR_MEAT_CLEAVER_TALENT                     = 280392,
    SPELL_WARRIOR_MORTAL_STRIKE                           = 12294,
    SPELL_WARRIOR_MORTAL_WOUNDS                           = 115804,
    SPELL_WARRIOR_ONE_AGAINST_MANY                        = 429637,
    SPELL_WARRIOR_OPPORTUNIST                             = 444774,
    SPELL_WARRIOR_OPPORTUNIST_BUFF                        = 456120,
    SPELL_WARRIOR_OVERPOWER                               = 7384,
    SPELL_WARRIOR_OVERPOWERING_FINISH                     = 400205,
    SPELL_WARRIOR_OVERWHELMED                             = 445836,
    SPELL_WARRIOR_OVERWHELMING_BLADES                     = 444772,
    SPELL_WARRIOR_PHALANX_BUFF                            = 1278009,
    SPELL_WARRIOR_PHALANX_DAMAGE_REDUCTION                = 1292071,
    SPELL_WARRIOR_PHALANX_TALENT_3                        = 1269313,
    SPELL_WARRIOR_PHALANX_WAVE                            = 1270116,
    SPELL_WARRIOR_POWERFUL_ENRAGE                         = 440277,
    SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_2PC           = 1296647,
    SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_4PC           = 1296648,
    SPELL_WARRIOR_RALLYING_CRY                            = 97463,
    SPELL_WARRIOR_RAMPAGE_FIRST_HIT                       = 184707,
    SPELL_WARRIOR_RAMPAGING_BERSERKER_RECKLESSNESS_TALENT = 1269309,
    SPELL_WARRIOR_RAMPAGING_BERSERKER_STACKS_TALENT       = 1269310,
    SPELL_WARRIOR_RAMPAGING_RUIN                          = 1265357,
    SPELL_WARRIOR_RAVAGED                                 = 1299405,
    SPELL_WARRIOR_RAVAGER                                 = 228920,
    SPELL_WARRIOR_RAVAGER_DAMAGE                          = 156287,
    SPELL_WARRIOR_RAVAGER_ENERGIZE                        = 334934,
    SPELL_WARRIOR_REAP_THE_STORM                          = 444775,
    SPELL_WARRIOR_REAP_THE_STORM_DAMAGE                   = 446005,
    SPELL_WARRIOR_RECKLESSNESS                            = 1719,
    SPELL_WARRIOR_RECKLESS_ABANDON                        = 396749,
    SPELL_WARRIOR_RELENTLESS_PURSUIT                      = 444776,
    SPELL_WARRIOR_RELENTLESS_PURSUIT_COOLDOWN             = 458386,
    SPELL_WARRIOR_RELENTLESS_PURSUIT_FREEDOM              = 446040,
    SPELL_WARRIOR_RELENTLESS_PURSUIT_SPEED                = 446044,
    SPELL_WARRIOR_REND                                    = 772,
    SPELL_WARRIOR_REND_AURA                               = 388539,
    SPELL_WARRIOR_REVENGE                                 = 6572,
    SPELL_WARRIOR_REVENGE_FREE                            = 5302,
    SPELL_WARRIOR_RUMBLING_EARTH                          = 275339,
    SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH                  = 458245,
    SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER               = 202147,
    SPELL_WARRIOR_SEEING_RED                              = 386486,
    SPELL_WARRIOR_SHIELD_BLOCK_AURA                       = 132404,
    SPELL_WARRIOR_SHIELD_CHARGE_EFFECT                    = 385953,
    SPELL_WARRIOR_SHIELD_SLAM                             = 23922,
    SPELL_WARRIOR_SHIELD_SLAM_MARKER                      = 224324,
    SPELL_WARRIOR_SHIELD_WALL                             = 871,
    SPELL_WARRIOR_SHOCKWAVE_STUN                          = 132168,
    SPELL_WARRIOR_SHOW_NO_MERCY                           = 444771,
    SPELL_WARRIOR_SLAM                                    = 1464,
    SPELL_WARRIOR_SLAUGHTERING_STRIKES                    = 388004,
    SPELL_WARRIOR_SLAUGHTERING_STRIKES_BUFF               = 393931,
    SPELL_WARRIOR_SLAYERS_STRIKE                          = 445579,
    SPELL_WARRIOR_STANCE_MASTERY                          = 1280961,
    SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS                  = 434970,
    SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_BUFF             = 437152,
    SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_HEAL             = 456303,
    SPELL_WARRIOR_STOICISM                                = 70845,
    SPELL_WARRIOR_STORM_BOLTS                             = 436162,
    SPELL_WARRIOR_STORM_BOLT_STUN                         = 132169,
    SPELL_WARRIOR_STORM_OF_BLOOD                          = 1299025,
    SPELL_WARRIOR_STORM_SHIELD                            = 438597,
    SPELL_WARRIOR_STORM_SHIELD_ABSORB                     = 438598,
    SPELL_WARRIOR_STORM_SURGE                             = 275336,
    SPELL_WARRIOR_SUDDEN_DEATH                            = 29725,
    SPELL_WARRIOR_SUDDEN_DEATH_BUFF                       = 52437,
    SPELL_WARRIOR_SUDDEN_DEATH_BUFF_FURY                  = 280776,
    SPELL_WARRIOR_SURGE_OF_ADRENALINE_PROC                = 1265560,
    SPELL_WARRIOR_SURGE_OF_ADRENALINE_TALENT              = 1265359,
    SPELL_WARRIOR_SWEEPING_STRIKES                        = 260708,
    SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_1         = 12723,
    SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_2         = 26654,
    SPELL_WARRIOR_TACTICAL_EDGE                           = 1261051,
    SPELL_WARRIOR_TACTICIAN_ACTION_BUTTON_GLOW            = 199854,
    SPELL_WARRIOR_TAUNT                                   = 355,
    SPELL_WARRIOR_THUNDERLORD                             = 385840,
    SPELL_WARRIOR_THUNDER_BLAST                           = 435615,
    SPELL_WARRIOR_THUNDER_BLAST_DAMAGE                    = 435222,
    SPELL_WARRIOR_THUNDER_CLAP                            = 6343,
    SPELL_WARRIOR_THUNDER_CLAP_SLOW                       = 435203,
    SPELL_WARRIOR_TIDE_OF_BATTLE                          = 429641,
    SPELL_WARRIOR_TOUGH_AS_NAILS_DAMAGE                   = 385890,
    SPELL_WARRIOR_TRAUMA_EFFECT                           = 215537,
    SPELL_WARRIOR_UNHINGED                                = 386628,
    SPELL_WARRIOR_UNRELENTING_ONSLAUGHT                   = 444780,
    SPELL_WARRIOR_VENGEFUL_SHIELD                         = 1300681,
    SPELL_WARRIOR_VICIOUS_AGILITY                         = 444777,
    SPELL_WARRIOR_VICIOUS_CONTEMPT                        = 383885,
    SPELL_WARRIOR_VICTORIOUS                              = 32216,
    SPELL_WARRIOR_VICTORY_RUSH_HEAL                       = 118779,
    SPELL_WARRIOR_VIOLENT_EUPHORIA                        = 1270717,
    SPELL_WARRIOR_VIOLENT_EUPHORIA_BUFF                   = 1270731,
    SPELL_WARRIOR_VIOLENT_OUTBURST_BUFF                   = 386478,
    SPELL_WARRIOR_WARBREAKER                              = 262161,
    SPELL_WARRIOR_WARRIORS_WRATH                          = 21887,
    SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA                   = 85739,
    SPELL_WARRIOR_WHIRLWIND_ENERGIZE                      = 280715,
    SPELL_WARRIOR_WINDING_UP                              = 1300670,
    SPELL_WARRIOR_WRATH_AND_FURY                          = 392936,
    SPELL_WARRIOR_WRECKED                                 = 447513,
};

enum WarriorMisc
{
    SPELL_VISUAL_BLAZING_CHARGE = 26423,
    SPELL_VISUAL_RAVAGER        = 36990
};

enum WarriorSpellLabels
{
    SPELL_LABEL_THUNDER_BLAST   = 3159
};

static CastSpellExtraArgs MakeTriggeredArgs(Spell const* triggeringSpell)
{
    return CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY,
        .TriggeringSpell = triggeringSpell
    };
}

static void CastTriggered(Unit* caster, Unit* target, uint32 spellId, Spell const* triggeringSpell = nullptr)
{
    caster->CastSpell(target, spellId, MakeTriggeredArgs(triggeringSpell));
}

// spells with only cone or area targets do not keep their selected target
static Unit* GetPrimaryTarget(Unit const* caster)
{
    if (Unit* victim = caster->GetVictim())
        return victim;

    Unit* selected = ObjectAccessor::GetUnit(*caster, caster->GetTarget());
    return selected && caster->IsValidAttackTarget(selected) ? selected : nullptr;
}

// marks Ravager spells that were cast by Whirling Blade, the value is its duration
struct WhirlingBladeCast
{
    int32 Duration;
};

static void RavagerStrike(Unit* caster, Position const& position, Optional<WhirlingBladeCast> const& whirlingBlade = {})
{
    CastSpellExtraArgs args = MakeTriggeredArgs(nullptr);
    if (whirlingBlade)
        args.SetCustomArg(*whirlingBlade);

    caster->CastSpell(position, SPELL_WARRIOR_RAVAGER_DAMAGE, args);
    caster->SendPlaySpellVisual(position, SPELL_VISUAL_RAVAGER, 0, 0, 0.0f, true);
}

static void CastRavaged(Unit* caster, Unit* target, Spell const* ravager)
{
    CastSpellExtraArgs args = MakeTriggeredArgs(ravager);
    if (WhirlingBladeCast const* whirlingBlade = std::any_cast<WhirlingBladeCast>(&ravager->m_customArg))
    {
        // never shortens the debuff of a longer Ravager
        if (Aura const* ravaged = target->GetAura(SPELL_WARRIOR_RAVAGED, caster->GetGUID()))
            if (ravaged->GetDuration() > whirlingBlade->Duration)
                return;

        args.AddSpellMod(SPELLVALUE_DURATION, whirlingBlade->Duration);
    }

    caster->CastSpell(target, SPELL_WARRIOR_RAVAGED, args);
}

// a new Shield Block adds its duration to one that is still active
static void CastShieldBlock(Unit* caster, Spell const* triggeringSpell)
{
    int32 remaining = 0;
    if (Aura const* shieldBlock = caster->GetAura(SPELL_WARRIOR_SHIELD_BLOCK_AURA))
        remaining = std::max(shieldBlock->GetDuration(), 0);

    CastTriggered(caster, caster, SPELL_WARRIOR_SHIELD_BLOCK_AURA, triggeringSpell);

    if (remaining)
    {
        if (Aura* shieldBlock = caster->GetAura(SPELL_WARRIOR_SHIELD_BLOCK_AURA))
        {
            shieldBlock->SetMaxDuration(shieldBlock->GetMaxDuration() + remaining);
            shieldBlock->SetDuration(shieldBlock->GetMaxDuration());
        }
    }
}

static void CastReapTheStorm(Unit* caster, Spell const* triggeringSpell)
{
    // 444775 has an internal cooldown
    if (caster->GetSpellHistory()->HasCooldown(SPELL_WARRIOR_REAP_THE_STORM_DAMAGE))
        return;

    CastTriggered(caster, caster, SPELL_WARRIOR_REAP_THE_STORM_DAMAGE, triggeringSpell);
    caster->GetSpellHistory()->AddCooldown(SPELL_WARRIOR_REAP_THE_STORM_DAMAGE, 0, 500ms);
}

static void ApplyWhirlwindCleaveAura(Player* caster, Difficulty difficulty, Spell const* triggeringSpell)
{
    SpellInfo const* whirlwindCleaveAuraInfo = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA, difficulty);
    int32 stackAmount = static_cast<int32>(whirlwindCleaveAuraInfo->StackAmount);
    caster->ApplySpellMod(whirlwindCleaveAuraInfo, SpellModOp::MaxAuraStacks, stackAmount);

    caster->CastSpell(nullptr, SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
        .TriggeringSpell = triggeringSpell,
        .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stackAmount } }
    });
}

// 376081 - Champion's Spear
struct at_warr_champions_spear : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        _scheduler.Schedule(1s, [this](TaskContext task)
        {
            if (Unit* caster = at->GetCaster())
            {
                for (ObjectGuid const& guid : at->GetInsideUnits())
                {
                    Unit* unit = ObjectAccessor::GetUnit(*at, guid);
                    if (!unit || !unit->HasAura(SPELL_WARRIOR_CHAMPIONS_SPEAR_DAMAGE, caster->GetGUID()))
                        continue;

                    unit->CastSpell(at->GetPosition(), SPELL_WARRIOR_CHAMPIONS_SPEAR_PULL, MakeTriggeredArgs(nullptr));
                    unit->CastSpell(at->GetPosition(), SPELL_WARRIOR_CHAMPIONS_SPEAR_CHAIN_VISUAL, MakeTriggeredArgs(nullptr));
                }
            }

            task.Repeat(1s);
        });
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 152278 - Anger Management
class spell_warr_anger_management_proc : public AuraScript
{
    static bool ValidateProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo, ChrSpecialization spec)
    {
        if (aurEff->GetAmountAsInt() == 0)
            return false;

        Player const* player = eventInfo.GetActor()->ToPlayer();
        if (!player)
            return false;

        Spell const* procSpell = eventInfo.GetProcSpell();
        if (!procSpell)
            return false;

        if (procSpell->GetPowerTypeCostAmount(POWER_RAGE) <= 0)
            return false;

        return player->GetPrimarySpecialization() == spec;
    }

    static bool CheckArmsProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        if (!ValidateProc(aurEff, eventInfo, ChrSpecialization::WarriorArms))
            return false;

        // exclude non-attacks such as Ignore Pain
        if (!eventInfo.GetSpellInfo()->IsAffected(SPELLFAMILY_WARRIOR, { 0x100, 0x0, 0x0, 0x0 }))
            return false;

        return true;
    }

    static bool CheckFuryProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        return ValidateProc(aurEff, eventInfo, ChrSpecialization::WarriorFury);
    }

    static bool CheckProtectionProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        return ValidateProc(aurEff, eventInfo, ChrSpecialization::WarriorProtection);
    }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_WARRIOR_COLOSSUS_SMASH,
            SPELL_WARRIOR_RECKLESSNESS,
            SPELL_WARRIOR_AVATAR,
            SPELL_WARRIOR_SHIELD_WALL
        });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo, std::span<int32 const> spellIds) const
    {
        int32 rageCost = *eventInfo.GetProcSpell()->GetPowerTypeCostAmount(POWER_RAGE) / 10; // db values are 10x the actual rage cost
        SpellEffectValue multiplier  = static_cast<float>(rageCost) / aurEff->GetAmount();
        Milliseconds cooldownMod = -duration_cast<Milliseconds>(multiplier * CooldownReduction);

        for (int32 spellId : spellIds)
            GetTarget()->GetSpellHistory()->ModifyCooldown(spellId, cooldownMod);
    }

    void OnProcArms(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        HandleProc(aurEff, eventInfo, ArmsSpellIds);
    }

    void OnProcFury(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        HandleProc(aurEff, eventInfo, FurySpellIds);
    }

    void OnProcProtection(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        HandleProc(aurEff, eventInfo, ProtectionSpellIds);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_anger_management_proc::CheckArmsProc, EFFECT_0, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_anger_management_proc::CheckProtectionProc, EFFECT_1, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_anger_management_proc::CheckFuryProc, EFFECT_2, SPELL_AURA_DUMMY);

        OnEffectProc += AuraEffectProcFn(spell_warr_anger_management_proc::OnProcArms, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_warr_anger_management_proc::OnProcProtection, EFFECT_1, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_warr_anger_management_proc::OnProcFury, EFFECT_2, SPELL_AURA_DUMMY);
    }

    static constexpr FloatMilliseconds CooldownReduction = 1s;
    static constexpr std::array<int32, 2> ArmsSpellIds = { SPELL_WARRIOR_AVATAR, SPELL_WARRIOR_COLOSSUS_SMASH };
    static constexpr std::array<int32, 2> FurySpellIds = { SPELL_WARRIOR_AVATAR, SPELL_WARRIOR_RECKLESSNESS };
    static constexpr std::array<int32, 2> ProtectionSpellIds = { SPELL_WARRIOR_AVATAR, SPELL_WARRIOR_SHIELD_WALL };
};

// 384124 - Armored to the Teeth
class spell_warr_armored_to_the_teeth : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    void CalculateStrength(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* owner = GetUnitOwner()->ToPlayer();
        if (!owner)
            return;

        SpellEffIndex const pctIndex = owner->GetPrimarySpecialization() == ChrSpecialization::WarriorProtection ? EFFECT_2 : EFFECT_1;
        amount = CalculatePct(SpellEffectValue(owner->GetArmor()), GetEffectInfo(pctIndex).CalcValue(owner));
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (AuraEffect* strength = GetEffect(EFFECT_0))
            strength->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_armored_to_the_teeth::CalculateStrength, EFFECT_0, SPELL_AURA_MOD_STAT);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_armored_to_the_teeth::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1296643 - Warrior Arms 12.1 Class Set 2pc (attached to 1464 - Slam, 1269383 - Heroic Strike)
class spell_warr_arms_12_1_class_set_2pc : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_ARMS_12_1_CLASS_SET_2PC, SPELL_WARRIOR_CONCUSSIVE_SLAM });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_ARMS_12_1_CLASS_SET_2PC);
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        if (GetHitUnit() == GetExplTargetUnit())
            CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_CONCUSSIVE_SLAM, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_arms_12_1_class_set_2pc::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1296644 - Warrior Arms 12.1 Class Set 4pc (attached to 1464 - Slam, 1269383 - Heroic Strike)
class spell_warr_arms_12_1_class_set_4pc : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_WINDING_UP });
    }

    void ConsumeWindingUp() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_WARRIOR_WINDING_UP);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_arms_12_1_class_set_4pc::ConsumeWindingUp);
    }
};

// 392536 - Ashen Juggernaut
class spell_warr_ashen_juggernaut : public AuraScript
{
    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        // should only proc on primary target
        return eventInfo.GetActionTarget() == eventInfo.GetProcSpell()->m_targets.GetUnitTarget();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_ashen_juggernaut::CheckProc);
    }
};

// 107574 - Avatar
class spell_warr_avatar : public SpellScript
{
    // each specialization has its own additional effect
    template <ChrSpecialization Specialization>
    void CheckSpecialization(WorldObject*& target) const
    {
        if (Player const* player = GetCaster()->ToPlayer(); player && player->GetPrimarySpecialization() != Specialization)
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_avatar::CheckSpecialization<ChrSpecialization::WarriorArms>, EFFECT_5, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_avatar::CheckSpecialization<ChrSpecialization::WarriorFury>, EFFECT_6, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_avatar::CheckSpecialization<ChrSpecialization::WarriorProtection>, EFFECT_7, TARGET_UNIT_CASTER);
    }
};

// 437134 - Avatar of the Storm (attached to 107574 - Avatar)
class spell_warr_avatar_of_the_storm : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_AVATAR_OF_THE_STORM, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_THUNDER_BLAST, SPELL_WARRIOR_THUNDER_CLAP, SPELL_WARRIOR_THUNDER_BLAST_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_AVATAR_OF_THE_STORM, EFFECT_0);
    }

    void HandleThunderBlast() const
    {
        // not when Avatar was granted by a Lightning Strike
        if (GetSpell()->IsTriggered())
            return;

        Unit* caster = GetCaster();
        if (AuraEffect const* charges = caster->GetAuraEffect(SPELL_WARRIOR_AVATAR_OF_THE_STORM, EFFECT_0))
            caster->CastSpell(caster, SPELL_WARRIOR_THUNDER_BLAST, MakeTriggeredArgs(GetSpell())
                .AddSpellMod(SPELLVALUE_AURA_STACK, charges->GetAmountAsInt()));

        caster->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_THUNDER_CLAP, true);
        caster->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_THUNDER_BLAST_DAMAGE, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_avatar_of_the_storm::HandleThunderBlast);
    }
};

// 386394 - Battle-Scarred Veteran
class spell_warr_battle_scarred_veteran : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_BUFF, SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_COOLDOWN });
    }

    static void CalculateAbsorb(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1; // never used up
    }

    void HandleAbsorb(AuraEffect const* aurEff, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;

        Unit* target = GetTarget();
        if (target->HasAura(SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_COOLDOWN)
            || !target->HealthBelowPctDamaged(GetEffectInfo(EFFECT_0).CalcValue(), dmgInfo.GetDamage())
            || dmgInfo.GetDamage() >= target->GetHealth())
            return;

        target->CastSpell(target, SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_BUFF, aurEff);
        target->CastSpell(target, SPELL_WARRIOR_BATTLE_SCARRED_VETERAN_COOLDOWN, aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_battle_scarred_veteran::CalculateAbsorb, EFFECT_1, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_warr_battle_scarred_veteran::HandleAbsorb, EFFECT_1);
    }
};

// 424742 - Battlefield Commander (attached to 6673 - Battle Shout)
class spell_warr_battle_shout : public AuraScript
{
    void CalculateAttackPower(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        // only the warrior who casts it gets more attack power
        Unit const* caster = GetCaster();
        if (!caster || caster != GetUnitOwner())
            return;

        if (AuraEffect const* battlefieldCommander = caster->GetAuraEffect(SPELL_WARRIOR_BATTLEFIELD_COMMANDER, EFFECT_5))
            amount += battlefieldCommander->GetAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_battle_shout::CalculateAttackPower, EFFECT_0, SPELL_AURA_MOD_ATTACK_POWER_PCT);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_battle_shout::CalculateAttackPower, EFFECT_1, SPELL_AURA_MOD_RANGED_ATTACK_POWER_PCT);
    }
};

// 1280961 - Stance Mastery (attached to 386164 - Battle Stance)
class spell_warr_battle_stance : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_WARRIOR_STANCE_MASTERY))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_battle_stance::CalculateAmount, EFFECT_3, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 386630 - Battlelord
class spell_warr_battlelord : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_MORTAL_STRIKE });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        GetTarget()->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_MORTAL_STRIKE, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_battlelord::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 1280961 - Stance Mastery (attached to 386196 - Berserker Stance)
class spell_warr_berserker_stance : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_WARRIOR_STANCE_MASTERY))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_berserker_stance::CalculateAmount, EFFECT_5, SPELL_AURA_ANY);
    }
};

// 227847, 446035 - Bladestorm
class spell_warr_bladestorm : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_UNHINGED, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_IMMINENT_DEMISE_BUFF, SPELL_WARRIOR_VIOLENT_EUPHORIA, SPELL_WARRIOR_VIOLENT_EUPHORIA_BUFF,
                SPELL_WARRIOR_MORTAL_STRIKE, SPELL_WARRIOR_BLOODTHIRST, SPELL_WARRIOR_BLOODBATH, SPELL_WARRIOR_RECKLESSNESS, SPELL_WARRIOR_RECKLESS_ABANDON });
    }

    void CalculatePeriod(AuraEffect const* /*aurEff*/, bool& /*isPeriodic*/, int32& period) const
    {
        // Imminent Demise adds strikes without changing the duration
        Unit const* caster = GetUnitOwner();
        Aura const* imminentDemise = caster->GetAura(SPELL_WARRIOR_IMMINENT_DEMISE_BUFF);
        if (!imminentDemise || period <= 0 || GetMaxDuration() <= 0)
            return;

        // haste shortens both duration and period afterwards
        float const strikes = float(GetMaxDuration()) / period;
        period = int32(period * strikes / (strikes + imminentDemise->GetStackAmount()));
    }

    void HandleUnhinged(AuraEffect const* aurEff) const
    {
        Unit* caster = GetTarget();
        AuraEffect const* unhinged = caster->GetAuraEffect(SPELL_WARRIOR_UNHINGED, EFFECT_0);
        if (!unhinged || unhinged->GetAmountAsInt() <= 0 || (aurEff->GetTickNumber() - 1) % unhinged->GetAmountAsInt() != 0)
            return;

        Unit* target = GetPrimaryTarget(caster);
        if (!target || !target->IsAlive() || !caster->IsWithinMeleeRange(target))
            target = caster->SelectNearbyTarget(nullptr, 8.0f);
        if (!target)
            return;

        uint32 spellId = SPELL_WARRIOR_MORTAL_STRIKE;
        if (Player const* player = caster->ToPlayer(); player && player->GetPrimarySpecialization() == ChrSpecialization::WarriorFury)
            spellId = caster->HasAura(SPELL_WARRIOR_RECKLESSNESS) && caster->HasAura(SPELL_WARRIOR_RECKLESS_ABANDON) ? SPELL_WARRIOR_BLOODBATH : SPELL_WARRIOR_BLOODTHIRST;

        // Bladestorm disables all abilities, that check is part of the caster aura state checks
        CastSpellExtraArgs args = MakeTriggeredArgs(nullptr);
        args.TriggerFlags |= TRIGGERED_IGNORE_CASTER_AURASTATE;
        caster->CastSpell(target, spellId, args);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* caster = GetTarget();
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_IMMINENT_DEMISE_BUFF);

        if (caster->IsAlive() && caster->HasAura(SPELL_WARRIOR_VIOLENT_EUPHORIA))
            CastTriggered(caster, caster, SPELL_WARRIOR_VIOLENT_EUPHORIA_BUFF);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_warr_bladestorm::CalculatePeriod, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_bladestorm::HandleUnhinged, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_bladestorm::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 335096 - Bloodbath
class spell_warr_bloodbath : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BLOODBATH_BLEED });
    }

    void HandleBleed(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (target != GetExplTargetUnit())
            return;

        // a new Bloodbath extends the bleed instead of replacing it
        if (Aura* bleed = target->GetAura(SPELL_WARRIOR_BLOODBATH_BLEED, caster->GetGUID()))
        {
            int32 const extension = bleed->GetSpellInfo()->GetMaxDuration();
            bleed->SetMaxDuration(bleed->GetMaxDuration() + extension);
            bleed->SetDuration(bleed->GetDuration() + extension);
            return;
        }

        CastTriggered(caster, target, SPELL_WARRIOR_BLOODBATH_BLEED, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_bloodbath::HandleBleed, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 383154 - Bloodletting (attached to 12294 - Mortal Strike)
class spell_warr_bloodletting : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_BLOODLETTING, EFFECT_2 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_REND_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_BLOODLETTING, EFFECT_2);
    }

    void HandleRend(SpellEffIndex /*effIndex*/) const
    {
        AuraEffect const* healthPct = GetCaster()->GetAuraEffect(SPELL_WARRIOR_BLOODLETTING, EFFECT_2);
        if (healthPct && GetHitUnit()->HealthBelowPct(healthPct->GetAmount()))
            CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_REND_AURA, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_bloodletting::HandleRend, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 384361 - Bloodsurge
class spell_warr_bloodsurge : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BLOODSURGE_ENERGIZE });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* caster = GetTarget();
        float rends = 0.0f;
        auto work = [&rends, warrior = caster->GetGUID()](Unit const* target)
        {
            if (target->HasAuraEffect(SPELL_WARRIOR_REND_AURA, EFFECT_0, warrior))
                rends += 1.0f;
        };
        Trinity::UnitWorker worker(caster, work);
        Cell::VisitAllObjects(caster, worker, 50.0f);

        SpellEffectValue chance = std::sqrt(rends) * aurEff->GetAmount();
        if (!roll_chance(chance))
            return;

        caster->CastSpell(caster, SPELL_WARRIOR_BLOODSURGE_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_bloodsurge::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 23881 - Bloodthirst
// 335096 - Bloodbath
class spell_warr_bloodthirst : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BLOODTHIRST_HEAL });
    }

    void CastHeal(SpellEffIndex /*effIndex*/) const
    {
        if (GetHitUnit() != GetExplTargetUnit())
            return;

        GetCaster()->CastSpell(GetCaster(), SPELL_WARRIOR_BLOODTHIRST_HEAL, CastSpellExtraArgsInit
        {
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_bloodthirst::CastHeal, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 23881 - Bloodthirst
// 335096 - Bloodbath
class spell_warr_bloodthirst_enrage : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FRESH_MEAT_TALENT, SPELL_WARRIOR_FRESH_MEAT_DEBUFF })
            && ValidateSpellEffect({{ spellInfo->Id, EFFECT_2 }});
    }

    enum class EnrageResult
    {
        No,
        Yes,
        FreshMeat
    };

    EnrageResult CheckEnrageProc() const
    {
        Unit const* caster = GetCaster();
        Unit const* hitUnit = GetHitUnit();

        if (hitUnit != GetExplTargetUnit())
            return EnrageResult::No;

        if (caster->HasAura(SPELL_WARRIOR_FRESH_MEAT_TALENT))
            if (!hitUnit->HasAura(SPELL_WARRIOR_FRESH_MEAT_DEBUFF, caster->GetGUID()))
                return EnrageResult::FreshMeat;

        if (roll_chance(GetEffectInfo(EFFECT_2).CalcValue(caster)))
            return EnrageResult::Yes;

        return EnrageResult::No;
    }

    void Enrage(SpellEffIndex /*effIndex*/) const
    {
        EnrageResult procResult = CheckEnrageProc();
        if (procResult == EnrageResult::No)
            return;

        Unit* caster = GetCaster();

        caster->CastSpell(nullptr, SPELL_WARRIOR_ENRAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        // Fresh Meat talent handling
        if (procResult == EnrageResult::FreshMeat)
            caster->CastSpell(GetHitUnit(), SPELL_WARRIOR_FRESH_MEAT_DEBUFF, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
            });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_bloodthirst_enrage::Enrage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 429639 - Boneshaker (attached to 132168 - Shockwave)
class spell_warr_boneshaker : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BONESHAKER, SPELL_WARRIOR_BONESHAKER_SLOW });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* caster = GetCaster();
        if (caster && caster->HasAura(SPELL_WARRIOR_BONESHAKER) && GetTarget()->IsAlive())
            CastTriggered(caster, GetTarget(), SPELL_WARRIOR_BONESHAKER_SLOW);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_boneshaker::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 446085 - Brutal Finish (attached to 446035 - Bladestorm)
class spell_warr_brutal_finish : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BRUTAL_FINISH_TALENT, SPELL_WARRIOR_BRUTAL_FINISH_BUFF });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_WARRIOR_BRUTAL_FINISH_TALENT);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* caster = GetTarget();
        caster->CastSpell(caster, SPELL_WARRIOR_BRUTAL_FINISH_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_brutal_finish::HandleEffectRemove, EFFECT_2, SPELL_AURA_DISABLE_CASTING_EXCEPT_ABILITIES, AURA_EFFECT_HANDLE_REAL);
    }
};

// 384036 - Brutal Vitality
class spell_warr_brutal_vitality : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_IGNORE_PAIN, EFFECT_3 } });
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        _damageAmount += CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount());
    }

    void HandleDummyTick(AuraEffect const* /*aurEff*/)
    {
        if (_damageAmount == 0)
            return;

        Unit const* target = GetTarget();

        // stored up for the next Ignore Pain while none is active
        uint64 const ignorePainCap = target->CountPctFromMaxHealth(sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_IGNORE_PAIN, GetCastDifficulty())->GetEffect(EFFECT_3).CalcValue());
        _damageAmount = std::min<uint64>(_damageAmount, CalculatePct(ignorePainCap, GetEffectInfo(EFFECT_1).CalcValue()));

        AuraEffect* ignorePainAura = target->GetAuraEffect(SPELL_WARRIOR_IGNORE_PAIN, EFFECT_0);
        if (!ignorePainAura)
            return;

        ignorePainAura->ChangeAmount(std::max<SpellEffectValue>(ignorePainAura->GetAmount(), std::min<SpellEffectValue>(ignorePainAura->GetAmount() + _damageAmount, ignorePainCap)));
        _damageAmount = 0;
    }

    void Register() override
    {
        AfterEffectProc += AuraEffectProcFn(spell_warr_brutal_vitality::HandleProc, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_brutal_vitality::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    uint64 _damageAmount = 0;
};

// 437118 - Burst of Power
class spell_warr_burst_of_power : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BURST_OF_POWER_BUFF });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_WARRIOR_LIGHTNING_STRIKE;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_WARRIOR_BURST_OF_POWER_BUFF, CastSpellExtraArgs(aurEff)
            .AddSpellMod(SPELLVALUE_AURA_STACK, aurEff->GetAmountAsInt()));
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_burst_of_power::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_burst_of_power::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 437121 - Burst of Power
class spell_warr_burst_of_power_buff : public AuraScript
{
    static void HandleProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        if (SpellInfo const* spellInfo = eventInfo.GetSpellInfo())
            eventInfo.GetActor()->GetSpellHistory()->ResetCooldown(spellInfo->Id, true);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_warr_burst_of_power_buff::HandleProc);
    }
};

// 1270724 - Capacitance (attached to 435222 - Thunder Blast)
class spell_warr_capacitance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_CAPACITANCE, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_AVATAR });
    }

    void ExtendAvatar() const
    {
        AuraEffect const* extension = GetCaster()->GetAuraEffect(SPELL_WARRIOR_CAPACITANCE, EFFECT_0);
        Aura* avatar = GetCaster()->GetAura(SPELL_WARRIOR_AVATAR);
        if (!extension || !avatar)
            return;

        int32 const duration = avatar->GetDuration() + extension->GetAmountAsInt();
        avatar->SetMaxDuration(std::max(avatar->GetMaxDuration(), duration));
        avatar->SetDuration(duration);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_capacitance::ExtendAvatar);
    }
};

// 1300463 - Carving Blades (attached to 199667 - Whirlwind, 44949 - Whirlwind Off-Hand, 199852 - Whirlwind, 199851 - Whirlwind Off-Hand)
class spell_warr_carving_blades : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_CARVING_BLADES, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_CARVING_BLADES, EFFECT_1);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_CARVING_BLADES);
        if (talent && GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex) <= talent->GetEffect(EFFECT_1)->GetAmountAsInt())
            AddPct(pctMod, talent->GetEffect(EFFECT_0)->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_carving_blades::CalculateDamage);
    }
};

// 1271980 - Champion's Spear (leap to the spear)
class spell_warr_champions_leap : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_CHAMPIONS_SPEAR_AREATRIGGER, SPELL_WARRIOR_CHAMPIONS_LEAP_JUMP });
    }

    SpellCastResult CheckSpear() const
    {
        return GetCaster()->GetAreaTrigger(SPELL_WARRIOR_CHAMPIONS_SPEAR_AREATRIGGER) ? SPELL_CAST_OK : SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
    }

    void HandleLeap() const
    {
        Unit* caster = GetCaster();
        if (AreaTrigger const* spear = caster->GetAreaTrigger(SPELL_WARRIOR_CHAMPIONS_SPEAR_AREATRIGGER))
            caster->CastSpell(spear->GetPosition(), SPELL_WARRIOR_CHAMPIONS_LEAP_JUMP, MakeTriggeredArgs(GetSpell()));
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_warr_champions_leap::CheckSpear);
        AfterCast += SpellCastFn(spell_warr_champions_leap::HandleLeap);
    }
};

// 100 - Charge
class spell_warr_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_CHARGE_EFFECT });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_CHARGE_EFFECT, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_charge::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 126661 - Warrior Charge Drop Fire Periodic
class spell_warr_charge_drop_fire_periodic : public AuraScript
{
    void DropFireVisual(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        if (target->IsSplineEnabled())
        {
            Movement::Location from = target->movespline->ComputePosition();
            Movement::Location to = target->movespline->ComputePosition(aurEff->GetPeriod());

            int32 fireCount = std::lround((to - from).length());

            for (int32 i = 0; i < fireCount; ++i)
            {
                int32 timeOffset = i * aurEff->GetPeriod() / fireCount;
                Movement::Location loc = target->movespline->ComputePosition(timeOffset);
                target->SendPlaySpellVisual(Position(loc.x, loc.y, loc.z), SPELL_VISUAL_BLAZING_CHARGE, 0, 0, 1.f, true);
            }
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_charge_drop_fire_periodic::DropFireVisual, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 198337 - Charge Effect
class spell_warr_charge_effect : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_WARRIOR_CHARGE_ROOT_EFFECT,
            SPELL_WARRIOR_CHARGE_DROP_FIRE_PERIODIC
        });
    }

    void HandleCharge(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();

        CastSpellExtraArgs const args = CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY,
            .TriggeringSpell = GetSpell()
        };

        if (caster->HasAura(SPELL_WARRIOR_GLYPH_OF_THE_BLAZING_TRAIL))
            caster->CastSpell(target, SPELL_WARRIOR_CHARGE_DROP_FIRE_PERIODIC, args);

        caster->CastSpell(target, SPELL_WARRIOR_CHARGE_ROOT_EFFECT, args);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_warr_charge_effect::HandleCharge, EFFECT_0, SPELL_EFFECT_CHARGE);
    }
};

// 444776 - Relentless Pursuit, 444777 - Vicious Agility (attached to 100 - Charge)
class spell_warr_charge_slayer : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_VICIOUS_AGILITY, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_HEROIC_LEAP, SPELL_WARRIOR_RELENTLESS_PURSUIT, SPELL_WARRIOR_RELENTLESS_PURSUIT_SPEED,
                SPELL_WARRIOR_RELENTLESS_PURSUIT_FREEDOM, SPELL_WARRIOR_RELENTLESS_PURSUIT_COOLDOWN });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (AuraEffect const* viciousAgility = caster->GetAuraEffect(SPELL_WARRIOR_VICIOUS_AGILITY, EFFECT_1))
            caster->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_HEROIC_LEAP, -Seconds(viciousAgility->GetAmountAsInt()));

        if (!caster->HasAura(SPELL_WARRIOR_RELENTLESS_PURSUIT))
            return;

        CastTriggered(caster, caster, SPELL_WARRIOR_RELENTLESS_PURSUIT_SPEED, GetSpell());
        if (!caster->HasAura(SPELL_WARRIOR_RELENTLESS_PURSUIT_COOLDOWN))
        {
            caster->RemoveMovementImpairingAuras(true);
            CastTriggered(caster, caster, SPELL_WARRIOR_RELENTLESS_PURSUIT_FREEDOM, GetSpell());
            CastTriggered(caster, caster, SPELL_WARRIOR_RELENTLESS_PURSUIT_COOLDOWN, GetSpell());
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_charge_slayer::HandleAfterCast);
    }
};

// 772 - Rend (attached to 845 - Cleave)
class spell_warr_cleave_rend : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_REND, SPELL_WARRIOR_REND_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasSpell(SPELL_WARRIOR_REND);
    }

    void HandleRend(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_REND_AURA, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_cleave_rend::HandleRend, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 23881 - Bloodthirst
// 335096 - Bloodbath
class spell_warr_cold_steel_hot_blood_bloodthirst : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_GUSHING_WOUND, SPELL_WARRIOR_COLD_STEEL_HOT_BLOOD_TALENT });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_COLD_STEEL_HOT_BLOOD_TALENT);
    }

    void CastGushingWound(SpellEffIndex /*effIndex*/) const
    {
        if (!IsHitCrit())
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_GUSHING_WOUND, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
            });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_cold_steel_hot_blood_bloodthirst::CastGushingWound, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 334779 - Collateral Damage (attached to 1680 - Whirlwind)
class spell_warr_collateral_damage_whirlwind : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_COLLATERAL_DAMAGE_BUFF);
    }

    void RemoveBuff() const
    {
        // the last of the three hits happens 400ms after the cast
        Unit* caster = GetCaster();
        caster->m_Events.AddEventAtOffset([caster] { caster->RemoveAurasDueToSpell(SPELL_WARRIOR_COLLATERAL_DAMAGE_BUFF); }, 500ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_collateral_damage_whirlwind::RemoveBuff);
    }
};

// 429634 - Colossal Might
class spell_warr_colossal_might : public AuraScript
{
    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!spellInfo || !eventInfo.GetProcSpell())
            return false;

        // area attacks have to hit enough targets
        if (spellInfo->Id == SPELL_WARRIOR_CLEAVE || spellInfo->Id == SPELL_WARRIOR_REVENGE)
            return eventInfo.GetProcSpell()->GetUnitTargetCountForEffect(EFFECT_0) >= GetEffect(EFFECT_0)->GetAmountAsInt();

        return true;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_colossal_might::CheckProc);
    }
};

// 440989 - Colossal Might
class spell_warr_colossal_might_buff : public AuraScript
{
    void CalculateArterialBleed(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_WARRIOR_ARTERIAL_BLEED))
            amount = 0;
    }

    template <ChrSpecialization Spec>
    void CalculateTideOfBattle(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* owner = GetUnitOwner()->ToPlayer();
        if (!owner || owner->GetPrimarySpecialization() != Spec || !owner->HasAura(SPELL_WARRIOR_TIDE_OF_BATTLE))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_colossal_might_buff::CalculateArterialBleed, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_colossal_might_buff::CalculateTideOfBattle<ChrSpecialization::WarriorArms>, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_colossal_might_buff::CalculateTideOfBattle<ChrSpecialization::WarriorProtection>, EFFECT_3, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 167105 - Colossus Smash
// 262161 - Warbreaker
class spell_warr_colossus_smash : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_COLOSSUS_SMASH_AURA, SPELL_WARRIOR_IN_FOR_THE_KILL, SPELL_WARRIOR_IN_FOR_THE_KILL_HASTE })
            && ValidateSpellEffect({ { SPELL_WARRIOR_IN_FOR_THE_KILL, EFFECT_2 }, { SPELL_WARRIOR_JUST_WARMING_UP, EFFECT_0 }, { SPELL_WARRIOR_BROAD_STROKES, EFFECT_0 }, { SPELL_WARRIOR_TACTICAL_EDGE, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_HEROIC_MIGHT, SPELL_WARRIOR_SWEEPING_STRIKES, SPELL_WARRIOR_SUDDEN_DEATH_BUFF });
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        Unit* caster = GetCaster();

        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_COLOSSUS_SMASH_AURA, true);

        if (caster->HasAura(SPELL_WARRIOR_IN_FOR_THE_KILL))
        {
            if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARRIOR_IN_FOR_THE_KILL, DIFFICULTY_NONE))
            {
                if (target->HealthBelowPct(spellInfo->GetEffect(EFFECT_2).CalcValue(caster)))
                    _bonusHaste = true;
            }
        }
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        if (AuraEffect const* rage = caster->GetAuraEffect(SPELL_WARRIOR_JUST_WARMING_UP, EFFECT_0))
            caster->EnergizeBySpell(caster, GetSpellInfo(), rage->GetAmountAsInt(), POWER_RAGE);

        if (AuraEffect const* broadStrokes = caster->GetAuraEffect(SPELL_WARRIOR_BROAD_STROKES, EFFECT_0))
        {
            CastSpellExtraArgs args = MakeTriggeredArgs(GetSpell());
            args.SetCustomArg(broadStrokes->GetAmountAsInt());
            caster->CastSpell(caster, SPELL_WARRIOR_SWEEPING_STRIKES, args);
        }

        if (AuraEffect const* tacticalEdge = caster->GetAuraEffect(SPELL_WARRIOR_TACTICAL_EDGE, EFFECT_0))
            caster->CastSpell(caster, SPELL_WARRIOR_SUDDEN_DEATH_BUFF, MakeTriggeredArgs(GetSpell())
                .AddSpellMod(SPELLVALUE_AURA_STACK, tacticalEdge->GetAmountAsInt()));

        // used up by the debuffs that were just applied
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_HEROIC_MIGHT);

        if (!caster->HasAura(SPELL_WARRIOR_IN_FOR_THE_KILL))
            return;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARRIOR_IN_FOR_THE_KILL, DIFFICULTY_NONE);
        if (!spellInfo)
            return;

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellBP0(spellInfo->GetEffect(EFFECT_0).CalcValue(caster));
        if (_bonusHaste)
            args.AddSpellBP0(spellInfo->GetEffect(EFFECT_1).CalcValue(caster));
        caster->CastSpell(caster, SPELL_WARRIOR_IN_FOR_THE_KILL_HASTE, args);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_warr_colossus_smash::HandleHit);
        AfterCast += SpellCastFn(spell_warr_colossus_smash::HandleAfterCast);
    }

private:
    bool _bonusHaste = false;
};

// 1300660 - Concussive Slam
class spell_warr_concussive_slam : public SpellScript
{
    void ExcludeMainTarget(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_concussive_slam::ExcludeMainTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 436707 - Crashing Thunder (attached to 6343 - Thunder Clap, 435222 - Thunder Blast)
class spell_warr_crashing_thunder : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_CRASHING_THUNDER, SPELL_WARRIOR_IMPROVED_WHIRLWIND, SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA });
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->HasAura(SPELL_WARRIOR_CRASHING_THUNDER) && GetCaster()->HasAura(SPELL_WARRIOR_IMPROVED_WHIRLWIND);
    }

    void HandleCleaveAura() const
    {
        if (GetUnitTargetCountForEffect(EFFECT_0) > 0)
            ApplyWhirlwindCleaveAura(GetCaster()->ToPlayer(), GetCastDifficulty(), GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_crashing_thunder::HandleCleaveAura);
    }
};

// 436707 - Crashing Thunder
class spell_warr_crashing_thunder_talent : public AuraScript
{
    // no Rage cost, Rage generation and Barbaric Training for Thunder Clap are only for Fury
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* player = GetUnitOwner()->ToPlayer();
        if (!player || player->GetPrimarySpecialization() != ChrSpecialization::WarriorFury)
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_crashing_thunder_talent::CalculateAmount, EFFECT_4, SPELL_AURA_ADD_FLAT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_crashing_thunder_talent::CalculateAmount, EFFECT_5, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_crashing_thunder_talent::CalculateAmount, EFFECT_6, SPELL_AURA_ADD_FLAT_MODIFIER_BY_SPELL_LABEL);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_crashing_thunder_talent::CalculateAmount, EFFECT_7, SPELL_AURA_ADD_FLAT_MODIFIER_BY_SPELL_LABEL);
    }
};

// 389306 - Critical Thinking
class spell_warr_critical_thinking : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_CRITICAL_THINKING_ENERGIZE });
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        if (Optional<int32> rageCost = eventInfo.GetProcSpell()->GetPowerTypeCostAmount(POWER_RAGE))
            GetTarget()->CastSpell(nullptr, SPELL_WARRIOR_CRITICAL_THINKING_ENERGIZE, CastSpellExtraArgs(TRIGGERED_FULL_MASK)
                .AddSpellBP0(CalculatePct(*rageCost, aurEff->GetAmount())));
    }

    void Register() override
    {
        AfterEffectProc += AuraEffectProcFn(spell_warr_critical_thinking::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 1261056 - Crushing Combo
class spell_warr_crushing_combo : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_CRUSHING_COMBO_BUFF });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/)
    {
        PreventDefaultAction();

        int32 const stacks = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_CRUSHING_COMBO_BUFF, GetCastDifficulty())->StackAmount;
        GetTarget()->CastSpell(GetTarget(), SPELL_WARRIOR_CRUSHING_COMBO_BUFF, MakeTriggeredArgs(nullptr)
            .AddSpellMod(SPELLVALUE_AURA_STACK, stacks));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_crushing_combo::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 444778 - Culling Cyclone (attached to 50622 - Bladestorm, 95738 - Bladestorm Off-Hand)
class spell_warr_culling_cyclone : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_CULLING_CYCLONE, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_CULLING_CYCLONE, EFFECT_0);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        int64 const targets = std::max<int64>(GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex), 1);
        if (AuraEffect const* bonus = GetCaster()->GetAuraEffect(SPELL_WARRIOR_CULLING_CYCLONE, EFFECT_0))
            AddPct(pctMod, bonus->GetAmount() / targets);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_culling_cyclone::CalculateDamage);
    }
};

// 1261062 - Mortal Wounds
class spell_warr_deep_wounds_crit : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_DEEP_WOUNDS });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        // shares its family flags with Slam
        return eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id != SPELL_WARRIOR_CONCUSSIVE_SLAM;
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        CastTriggered(GetTarget(), eventInfo.GetActionTarget(), SPELL_WARRIOR_DEEP_WOUNDS, eventInfo.GetProcSpell());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_deep_wounds_crit::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_deep_wounds_crit::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1280961 - Stance Mastery (attached to 386208 - Defensive Stance)
class spell_warr_defensive_stance : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_5 } });
    }

    // Protection deals full damage
    void CalculateDamageDone(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (Player const* player = GetUnitOwner()->ToPlayer(); player && player->GetPrimarySpecialization() == ChrSpecialization::WarriorProtection)
            amount = 0;
    }

    static void CalculateAbsorb(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1; // never used up
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;

        Unit const* target = GetTarget();
        if (!target->HasAura(SPELL_WARRIOR_STANCE_MASTERY))
            return;

        if (dmgInfo.GetDamage() >= target->CountPctFromMaxHealth(GetEffectInfo(EFFECT_4).CalcValue()))
            absorbAmount = CalculatePct(dmgInfo.GetDamage(), GetEffectInfo(EFFECT_5).CalcValue());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_defensive_stance::CalculateDamageDone, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_defensive_stance::CalculateAbsorb, EFFECT_3, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_warr_defensive_stance::HandleAbsorb, EFFECT_3);
    }
};

// 383295 - Deft Experience (attached to 23881 - Bloodthirst)
// 383295 - Deft Experience (attached to 335096 - Bloodbath)
class spell_warr_deft_experience : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_DEFT_EXPERIENCE, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_DEFT_EXPERIENCE);
    }

    void HandleDeftExperience(SpellEffIndex /*effIndex*/) const
    {
        if (GetHitUnit() != GetExplTargetUnit())
            return;

        Unit const* caster = GetCaster();
        if (Aura* enrageAura = caster->GetAura(SPELL_WARRIOR_ENRAGE))
            if (AuraEffect const* aurEff = caster->GetAuraEffect(SPELL_WARRIOR_DEFT_EXPERIENCE, EFFECT_1))
                enrageAura->SetDuration(enrageAura->GetDuration() + (aurEff->GetAmountAsInt() * (IsHitCrit() ? 2 : 1)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_deft_experience::HandleDeftExperience, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 436358 - Demolish
class spell_warr_demolish : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_DEMOLISH_FIRST, SPELL_WARRIOR_DEMOLISH_SECOND, SPELL_WARRIOR_DEMOLISH_FINAL, SPELL_WARRIOR_COLOSSAL_MIGHT_BUFF,
            SPELL_WARRIOR_CELERITOUS_CONCLUSION, SPELL_WARRIOR_CELERITOUS_CONCLUSION_HASTE, SPELL_WARRIOR_CELERITOUS_CONCLUSION_CRIT });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        // strikes happen after 1/8 and 3/8 of the channel and right before its end
        uint32 const tick = aurEff->GetTickNumber();
        uint32 const totalTicks = aurEff->GetTotalTicks();
        if (_strikes == 0 && tick * 8 >= totalTicks)
            Strike(caster, SPELL_WARRIOR_DEMOLISH_FIRST);
        else if (_strikes == 1 && tick * 8 >= totalTicks * 3)
            Strike(caster, SPELL_WARRIOR_DEMOLISH_SECOND);
        else if (_strikes == 2 && tick + 1 >= totalTicks)
        {
            Strike(caster, SPELL_WARRIOR_DEMOLISH_FINAL);

            caster->RemoveAurasDueToSpell(SPELL_WARRIOR_COLOSSAL_MIGHT_BUFF);
            if (caster->HasAura(SPELL_WARRIOR_CELERITOUS_CONCLUSION))
            {
                CastTriggered(caster, caster, SPELL_WARRIOR_CELERITOUS_CONCLUSION_HASTE);
                CastTriggered(caster, caster, SPELL_WARRIOR_CELERITOUS_CONCLUSION_CRIT);
            }
        }
    }

    void Strike(Unit* caster, uint32 spellId)
    {
        ++_strikes;

        // Demolish disables other abilities while it is channeled
        CastSpellExtraArgs args = MakeTriggeredArgs(nullptr);
        args.TriggerFlags |= TRIGGERED_IGNORE_CASTER_AURASTATE;
        caster->CastSpell(GetTarget(), spellId, args);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_demolish::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

    uint32 _strikes = 0;
};

// 440884, 440886, 440888 - Demolish
class spell_warr_demolish_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_DOMINANCE_OF_THE_COLOSSUS, SPELL_WARRIOR_WRECKED, SPELL_WARRIOR_COLOSSAL_MIGHT_BUFF, SPELL_WARRIOR_DECIMATOR, SPELL_WARRIOR_DEEP_WOUNDS });
    }

    void HandleHit() const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target->IsAlive())
            return;

        if (caster->HasAura(SPELL_WARRIOR_DOMINANCE_OF_THE_COLOSSUS))
        {
            if (Aura const* colossalMight = caster->GetAura(SPELL_WARRIOR_COLOSSAL_MIGHT_BUFF))
            {
                target->RemoveAurasDueToSpell(SPELL_WARRIOR_WRECKED, caster->GetGUID());
                caster->CastSpell(target, SPELL_WARRIOR_WRECKED, MakeTriggeredArgs(GetSpell())
                    .AddSpellMod(SPELLVALUE_AURA_STACK, colossalMight->GetStackAmount()));
            }
        }

        if (GetSpellInfo()->Id == SPELL_WARRIOR_DEMOLISH_FINAL && caster->HasAura(SPELL_WARRIOR_DECIMATOR))
            CastTriggered(caster, target, SPELL_WARRIOR_DEEP_WOUNDS, GetSpell());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warr_demolish_damage::HandleHit);
    }
};

// 1264330 - Devastating Focus (attached to 236282 - Devastator)
class spell_warr_devastating_focus : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_DEVASTATING_FOCUS, SPELL_WARRIOR_DEVASTATING_FOCUS_DEBUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_DEVASTATING_FOCUS);
    }

    void HandleDebuff(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_DEVASTATING_FOCUS_DEBUFF, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_devastating_focus::HandleDebuff, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 236279 - Devastator
class spell_warr_devastator : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } }) && ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_SLAM, SPELL_WARRIOR_SHIELD_SLAM_MARKER });
    }

    void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        if (GetTarget()->GetSpellHistory()->HasCooldown(SPELL_WARRIOR_SHIELD_SLAM))
        {
            if (roll_chance(GetEffectInfo(EFFECT_1).CalcValue()))
            {
                GetTarget()->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_SHIELD_SLAM, true);
                GetTarget()->CastSpell(GetTarget(), SPELL_WARRIOR_SHIELD_SLAM_MARKER, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
            }
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_devastator::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 262150 - Dreadnaught (attached to 7384 - Overpower)
class spell_warr_dreadnaught : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_DREADNAUGHT, SPELL_WARRIOR_DREADNAUGHT_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_DREADNAUGHT);
    }

    void HandleWave(SpellEffIndex /*effIndex*/) const
    {
        CastSpellExtraArgs args = MakeTriggeredArgs(GetSpell());
        args.SetCustomArg(GetHitUnit()->GetGUID());
        GetCaster()->CastSpell(GetHitUnit()->GetPosition(), SPELL_WARRIOR_DREADNAUGHT_DAMAGE, args);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_dreadnaught::HandleWave, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 315961 - Dreadnaught
class spell_warr_dreadnaught_damage : public SpellScript
{
    // since 12.1 the wave does not damage the target that was struck by Overpower
    void RemoveOverpowerTarget(std::list<WorldObject*>& targets) const
    {
        if (ObjectGuid const* overpowerTarget = std::any_cast<ObjectGuid>(&GetSpell()->m_customArg))
            std::erase_if(targets, [&](WorldObject const* target) { return target->GetGUID() == *overpowerTarget; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_dreadnaught_damage::RemoveOverpowerTarget, EFFECT_0, TARGET_UNIT_RECT_CASTER_TO_DEST_ENEMY);
    }
};

// 440992 - Earthquaker (attached to 46968 - Shockwave)
class spell_warr_earthquaker : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_EARTHQUAKER, SPELL_WARRIOR_EARTHQUAKER_KNOCK_UP });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_EARTHQUAKER);
    }

    void HandleKnockUp(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_EARTHQUAKER_KNOCK_UP, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_earthquaker::HandleKnockUp, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 184361 - Enrage
class spell_warr_enrage_proc : public AuraScript
{
    static bool CheckRampageProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!spellInfo || !spellInfo->IsAffected(SPELLFAMILY_WARRIOR, { 0x0, 0x0, 0x0, 0x8000000 }))  // Rampage
            return false;

        return true;
    }

    void HandleProc(ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();

        Unit* auraTarget = GetTarget();

        auraTarget->CastSpell(nullptr, SPELL_WARRIOR_ENRAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_enrage_proc::CheckRampageProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnProc += AuraProcFn(spell_warr_enrage_proc::HandleProc);
    }
};

// 163201 - Execute (Arms, Protection)
// 281000 - Massacre
// 330334 - Condemn (Venthyr) (Arms)
// 317349 - Condemn (Venthyr) (Protection)
class spell_warr_execute : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({
            { SPELL_WARRIOR_SUDDEN_DEATH, EFFECT_0 },
            { spellInfo->Id, EFFECT_0 }
        }) && ValidateSpellInfo({
            SPELL_WARRIOR_SUDDEN_DEATH_BUFF,
            spellInfo->GetEffect(EFFECT_0).TriggerSpell
        });
    }

    Optional<int32> GetSuddenDeathRageCost() const
    {
        if (Aura* suddenDeathAura = GetCaster()->GetAura(SPELL_WARRIOR_SUDDEN_DEATH_BUFF))
            if (GetSpell()->m_appliedMods.contains(suddenDeathAura))
                if (AuraEffect const* suddenDeathTalentAura = GetCaster()->GetAuraEffect(SPELL_WARRIOR_SUDDEN_DEATH, EFFECT_0))
                    return suddenDeathTalentAura->GetAmountAsInt() * 10;

        return {};
    }

    std::pair<int32, int32> GetRageCost() const
    {
        for (SpellPowerEntry const* powerCost : GetSpellInfo()->PowerCosts)
            if (powerCost->PowerType == POWER_RAGE)
                return { powerCost->ManaCost, powerCost->OptionalCost };

        return { 0, 0 };
    }

    void HandleExecuteCast(SpellEffIndex spellEffIndex)
    {
        PreventHitDefaultEffect(spellEffIndex);

        // Can't use SpellInfo::CalcPowerCost here since Sudden Death modifies the costs so it's free.
        auto [baseCost, optionalCost] = GetRageCost();
        int32 rageSpent = GetSpell()->GetPowerTypeCostAmount(POWER_RAGE).value_or(0);

        GetCaster()->CastSpell(GetHitUnit(), GetEffectInfo(spellEffIndex).TriggerSpell, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .CustomArg = TriggerArgs{
                .BaseRageCost = baseCost,
                .OptionalRageCost = optionalCost,
                .DamageRageSpent = GetSuddenDeathRageCost().value_or(rageSpent),
                .RefundRage = CalculatePct(rageSpent, GetEffectInfo(EFFECT_1).CalcValueAsInt()),
                .SuddenDeath = GetCaster()->HasAura(SPELL_WARRIOR_SUDDEN_DEATH_BUFF)
            }
        });
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_warr_execute::HandleExecuteCast, EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL);
    }

public:
    struct TriggerArgs
    {
        int32 BaseRageCost = 0;
        int32 OptionalRageCost = 0;
        int32 DamageRageSpent = 0;
        int32 RefundRage = 0;
        bool SuddenDeath = false;
    };
};

// 260798 - Execute (Arms, Protection)
// 317483 - Condemn (Venthyr) (Arms, Protection)
class spell_warr_execute_damage : public SpellScript
{
    void CalculateExecuteDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32 const& /*damageOrHealing*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        spell_warr_execute::TriggerArgs const* triggerArgs = std::any_cast<spell_warr_execute::TriggerArgs>(&GetSpell()->m_customArg);
        if (!triggerArgs)
            return;

        if (triggerArgs->OptionalRageCost <= 0)
            return;

        pctMod *= (static_cast<float>(triggerArgs->DamageRageSpent - triggerArgs->BaseRageCost) / static_cast<float>(triggerArgs->OptionalRageCost) + 1.0f);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_execute_damage::CalculateExecuteDamage);
    }
};

// 444770 - Death Drive (attached to 260798 - Execute, 280849 - Execute, 163558 - Execute Off-Hand)
class spell_warr_execute_death_drive : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_DEATH_DRIVE, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_DEATH_DRIVE_HEAL });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_DEATH_DRIVE, EFFECT_0);
    }

    void HandleHeal() const
    {
        spell_warr_execute::TriggerArgs const* triggerArgs = std::any_cast<spell_warr_execute::TriggerArgs>(&GetSpell()->m_customArg);
        if (!triggerArgs || !triggerArgs->SuddenDeath || GetHitDamage() <= 0)
            return;

        Unit* caster = GetCaster();
        if (AuraEffect const* healPct = caster->GetAuraEffect(SPELL_WARRIOR_DEATH_DRIVE, EFFECT_0))
            caster->CastSpell(caster, SPELL_WARRIOR_DEATH_DRIVE_HEAL, MakeTriggeredArgs(GetSpell())
                .AddSpellBP0(CalculatePct(SpellEffectValue(GetHitDamage()), healPct->GetAmount())));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warr_execute_death_drive::HandleHeal);
    }
};

// 260798 - Execute -> 316405 (Improved Execute (Arms))
class spell_warr_execute_refund_rage : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_IMPROVED_EXECUTE_ARMS);
    }

    void DetermineKillStatus(DamageInfo const& damageInfo, uint32& /*resistAmount*/, int32& /*absorbAmount*/) const
    {
        bool killed = damageInfo.GetDamage() >= damageInfo.GetVictim()->GetHealth();
        if (killed)
            return;

        spell_warr_execute::TriggerArgs const* triggerArgs = std::any_cast<spell_warr_execute::TriggerArgs>(&GetSpell()->m_customArg);
        if (!triggerArgs)
            return;

        GetCaster()->ModifyPower(POWER_RAGE, triggerArgs->RefundRage, false);
    }

    void Register() override
    {
        // abuse OnCalculateResistAbsorb to determine if this spell will kill target or not (its still not perfect - happens before absorbs are applied)
        OnCalculateResistAbsorb += SpellOnResistAbsorbCalculateFn(spell_warr_execute_refund_rage::DetermineKillStatus);
    }
};

// 52437, 280776 - Sudden Death (attached to 163201, 281000, 5308, 280735 - Execute)
class spell_warr_execute_sudden_death : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_IMMINENT_DEMISE, EFFECT_1 }, { SPELL_WARRIOR_UNRELENTING_ONSLAUGHT, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_SUDDEN_DEATH_BUFF, SPELL_WARRIOR_SUDDEN_DEATH_BUFF_FURY, SPELL_WARRIOR_IMMINENT_DEMISE_BUFF,
                SPELL_WARRIOR_EXECUTIONER, SPELL_WARRIOR_OVERWHELMED, SPELL_WARRIOR_BLADESTORM, SPELL_WARRIOR_BLADESTORM_SLAYER });
    }

    void CheckSuddenDeath()
    {
        _suddenDeath = GetCaster()->HasAura(SPELL_WARRIOR_SUDDEN_DEATH_BUFF) || GetCaster()->HasAura(SPELL_WARRIOR_SUDDEN_DEATH_BUFF_FURY);
    }

    void HandleFuryStrikes(SpellEffIndex effIndex)
    {
        if (!_suddenDeath || GetEffectInfo(effIndex).TriggerSpell == SPELL_WARRIOR_EXECUTE_DAMAGE)
            return;

        // tell the strikes that they were made with Sudden Death
        PreventHitDefaultEffect(effIndex);

        // like Spell::EffectTriggerSpell, the strikes must not reach the client before this spell itself does
        Unit* caster = GetCaster();
        caster->m_Events.AddEventAtOffset([caster, targetGuid = GetHitUnit()->GetGUID(), castId = GetSpell()->m_castId, spellId = GetEffectInfo(effIndex).TriggerSpell]
        {
            Unit* target = ObjectAccessor::GetUnit(*caster, targetGuid);
            if (!target)
                return;

            CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
            args.SetOriginalCastId(castId);
            args.SetCustomArg(spell_warr_execute::TriggerArgs{ .SuddenDeath = true });
            caster->CastSpell(target, spellId, args);
        }, 0ms);
    }

    void HandleAfterCast() const
    {
        if (!_suddenDeath)
            return;

        Unit* caster = GetCaster();
        if (Aura const* imminentDemise = caster->GetAura(SPELL_WARRIOR_IMMINENT_DEMISE))
        {
            CastTriggered(caster, caster, SPELL_WARRIOR_IMMINENT_DEMISE_BUFF, GetSpell());
            if (caster->HasAura(SPELL_WARRIOR_REAP_THE_STORM) && roll_chance(imminentDemise->GetEffect(EFFECT_1)->GetAmount()))
                CastReapTheStorm(caster, GetSpell());
        }

        Aura const* unrelentingOnslaught = caster->GetAura(SPELL_WARRIOR_UNRELENTING_ONSLAUGHT);
        Aura const* executioner = caster->GetAura(SPELL_WARRIOR_EXECUTIONER);
        if (unrelentingOnslaught && executioner)
        {
            int32 const stacks = executioner->GetStackAmount();
            Seconds const reduction(unrelentingOnslaught->GetEffect(EFFECT_0)->GetAmountAsInt() * stacks);
            // both Bladestorms share their charges
            caster->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_BLADESTORM_SLAYER, -reduction);
            if (sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_BLADESTORM, GetCastDifficulty())->ChargeCategoryId != sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_BLADESTORM_SLAYER, GetCastDifficulty())->ChargeCategoryId)
                caster->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_BLADESTORM, -reduction);

            if (Unit* target = GetExplTargetUnit())
                if (target->IsAlive())
                    caster->CastSpell(target, SPELL_WARRIOR_OVERWHELMED, MakeTriggeredArgs(GetSpell())
                        .AddSpellMod(SPELLVALUE_AURA_STACK, unrelentingOnslaught->GetEffect(EFFECT_1)->GetAmountAsInt() * stacks));
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_execute_sudden_death::CheckSuddenDeath);
        OnEffectLaunchTarget += SpellEffectFn(spell_warr_execute_sudden_death::HandleFuryStrikes, EFFECT_ALL, SPELL_EFFECT_TRIGGER_SPELL);
        AfterCast += SpellCastFn(spell_warr_execute_sudden_death::HandleAfterCast);
    }

    bool _suddenDeath = false;
};

// 445584 - Executioner
class spell_warr_executioner : public AuraScript
{
    void CalculateShowNoMercy(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_WARRIOR_SHOW_NO_MERCY))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_executioner::CalculateShowNoMercy, EFFECT_1, SPELL_AURA_ADD_FLAT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_executioner::CalculateShowNoMercy, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 383703 - Fatality (attached to 260798 - Execute)
class spell_warr_fatality : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FATAL_MARK, SPELL_WARRIOR_FATAL_MARK_DAMAGE });
    }

    void HandleFatalMark() const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        Aura* fatalMark = target->GetAura(SPELL_WARRIOR_FATAL_MARK, caster->GetGUID());
        if (!fatalMark)
            return;

        int32 const stacks = fatalMark->GetStackAmount();
        fatalMark->Remove();

        CastSpellExtraArgs args = MakeTriggeredArgs(GetSpell());
        args.SetCustomArg(stacks);
        caster->CastSpell(target, SPELL_WARRIOR_FATAL_MARK_DAMAGE, args);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warr_fatality::HandleFatalMark);
    }
};

// 383706 - Fatal Mark
class spell_warr_fatality_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (int32 const* stacks = std::any_cast<int32>(&GetSpell()->m_customArg))
            pctMod *= *stacks;
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_fatality_damage::CalculateDamage);
    }
};

// 1271925 - Fearless (attached to 18499 - Berserker Rage, 384100 - Berserker Shout)
class spell_warr_fearless : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_FEARLESS);
    }

    void RemoveImpairingAuras() const
    {
        GetCaster()->RemoveMovementImpairingAuras(true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_fearless::RemoveImpairingAuras);
    }
};

// 202316 - Fervor of Battle (attached to 845 - Cleave, 199658 - Whirlwind)
class spell_warr_fervor_of_battle : public SpellScript
{
public:
    struct FreeSlam { };

    // costs no Rage and is not an ability used by the player
    static bool IsFreeSlam(Spell const* spell)
    {
        return spell && spell->m_customArg.type() == typeid(FreeSlam);
    }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_FERVOR_OF_BATTLE, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_SLAM, SPELL_WARRIOR_HEROIC_STRIKE, SPELL_WARRIOR_MASTER_OF_WARFARE_PROC });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_FERVOR_OF_BATTLE, EFFECT_0);
    }

    void SaveFirstTarget()
    {
        if (_firstTarget.IsEmpty())
            _firstTarget = GetHitUnit()->GetGUID();
    }

    void CastSlam() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* minTargets = caster->GetAuraEffect(SPELL_WARRIOR_FERVOR_OF_BATTLE, EFFECT_0);
        if (!minTargets || GetUnitTargetCountForEffect(EFFECT_0) < minTargets->GetAmountAsInt())
            return;

        Unit* target = GetPrimaryTarget(caster);
        if (!target || !caster->IsWithinMeleeRange(target))
            target = ObjectAccessor::GetUnit(*caster, _firstTarget);

        if (!target || !target->IsAlive())
            return;

        CastSpellExtraArgs args = MakeTriggeredArgs(GetSpell());
        args.SetCustomArg(FreeSlam());
        caster->CastSpell(target, caster->HasAura(SPELL_WARRIOR_MASTER_OF_WARFARE_PROC) ? SPELL_WARRIOR_HEROIC_STRIKE : SPELL_WARRIOR_SLAM, args);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warr_fervor_of_battle::SaveFirstTarget);
        AfterCast += SpellCastFn(spell_warr_fervor_of_battle::CastSlam);
    }

    ObjectGuid _firstTarget;
};

// 202316 - Fervor of Battle (attached to 1464 - Slam, 1269383 - Heroic Strike)
class spell_warr_fervor_of_battle_slam : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (GetSpell()->m_customArg.type() != typeid(spell_warr_fervor_of_battle::FreeSlam))
            return;

        if (AuraEffect const* bonus = GetCaster()->GetAuraEffect(SPELL_WARRIOR_FERVOR_OF_BATTLE, EFFECT_1))
            AddPct(pctMod, bonus->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_fervor_of_battle_slam::CalculateDamage);
    }
};

// 444773 - Fierce Followthrough
class spell_warr_fierce_followthrough : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FIERCE_FOLLOWTHROUGH_BUFF });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/)
    {
        PreventDefaultAction();

        // the ability that crits first has to use up the previous buff
        Unit* target = GetTarget();
        target->m_Events.AddEventAtOffset([target] { CastTriggered(target, target, SPELL_WARRIOR_FIERCE_FOLLOWTHROUGH_BUFF); }, 1ms);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_fierce_followthrough::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 383848 - Frenzied Enrage (attached to 184362 - Enrage)
class spell_warr_frenzied_enrage : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FRENZIED_ENRAGE })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && spellInfo->GetEffect(EFFECT_0).IsAura(SPELL_AURA_MOD_MELEE_RANGED_CASTING_HASTE)
            && spellInfo->GetEffect(EFFECT_1).IsAura(SPELL_AURA_MOD_INCREASE_SPEED);
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_WARRIOR_FRENZIED_ENRAGE);
    }

    static void HandleFrenziedEnrage(SpellScript const&, WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_frenzied_enrage::HandleFrenziedEnrage, EFFECT_0, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_frenzied_enrage::HandleFrenziedEnrage, EFFECT_1, TARGET_UNIT_CASTER);
    }
};

// 392792 - Frothing Berserker
class spell_warr_frothing_berserker : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FROTHING_BERSERKER_ENERGIZE });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        Spell const* procSpell = eventInfo.GetProcSpell();
        return procSpell && procSpell->GetPowerTypeCostAmount(POWER_RAGE) > 0;
    }

    template <ChrSpecialization Spec>
    static bool CheckSpecialization(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetActor()->IsPlayer() && eventInfo.GetActor()->ToPlayer()->GetPrimarySpecialization() == Spec;
    }

    static void HandleProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        Unit* target = eventInfo.GetActor();
        Spell const* procSpell = eventInfo.GetProcSpell();
        int32 spentRage = *procSpell->GetPowerTypeCostAmount(POWER_RAGE);
        target->CastSpell(target, SPELL_WARRIOR_FROTHING_BERSERKER_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = procSpell,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, static_cast<SpellEffectValue>(CalculatePct(spentRage, aurEff->GetAmount())) } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_frothing_berserker::CheckProc);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_frothing_berserker::CheckSpecialization<ChrSpecialization::WarriorArms>, EFFECT_0, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_frothing_berserker::CheckSpecialization<ChrSpecialization::WarriorFury>, EFFECT_1, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_frothing_berserker::CheckSpecialization<ChrSpecialization::WarriorProtection>, EFFECT_2, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_warr_frothing_berserker::HandleProc, EFFECT_ALL, SPELL_AURA_DUMMY);
    }
};

// 460670 - Lightning Strike Ground Current
class spell_warr_ground_current : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_ground_current::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 383877 - Hack and Slash
class spell_warr_hack_and_slash : public AuraScript
{
    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        // all four strikes share their family flags, only the first one is allowed to proc
        return eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_WARRIOR_RAMPAGE_FIRST_HIT;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_hack_and_slash::CheckProc);
    }
};

// 1235088 - Heavy Handed (attached to 260798 - Execute)
class spell_warr_heavy_handed : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_HEAVY_HANDED, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_HEAVY_HANDED, EFFECT_1);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (GetUnitTargetIndexForEffect(victim->GetGUID(), spellEffectInfo.EffectIndex) == 0)
            return;

        if (AuraEffect const* secondaryDamage = GetCaster()->GetAuraEffect(SPELL_WARRIOR_HEAVY_HANDED, EFFECT_1))
            ApplyPct(pctMod, secondaryDamage->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_heavy_handed::CalculateDamage);
    }
};

// 203177 - Heavy Repercussions (attached to 23922 - Shield Slam)
class spell_warr_heavy_repercussions : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_HEAVY_REPERCUSSIONS, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_BLOCK_AURA });
    }

    void ExtendShieldBlock() const
    {
        AuraEffect const* extension = GetCaster()->GetAuraEffect(SPELL_WARRIOR_HEAVY_REPERCUSSIONS, EFFECT_0);
        Aura* shieldBlock = GetCaster()->GetAura(SPELL_WARRIOR_SHIELD_BLOCK_AURA);
        if (!extension || !shieldBlock)
            return;

        int32 const duration = shieldBlock->GetDuration() + extension->GetAmountAsInt() * 10; // 100 = 1 second
        shieldBlock->SetMaxDuration(std::max(shieldBlock->GetMaxDuration(), duration));
        shieldBlock->SetDuration(duration);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_heavy_repercussions::ExtendShieldBlock);
    }
};

// 1269383 - Heroic Strike
class spell_warr_heroic_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_MASTER_OF_WARFARE_PROC, SPELL_WARRIOR_HEROIC_MIGHT_TALENT, SPELL_WARRIOR_HEROIC_MIGHT });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_MASTER_OF_WARFARE_PROC);

        if (caster->HasAura(SPELL_WARRIOR_HEROIC_MIGHT_TALENT))
            CastTriggered(caster, caster, SPELL_WARRIOR_HEROIC_MIGHT, GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_heroic_strike::HandleAfterCast);
    }
};

// 190456 - Ignore Pain (Protection)
// 1277297 - Ignore Pain (Arms, Fury)
class spell_warr_ignore_pain : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalculateAbsorb(AuraEffect const* aurEff, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;

        // Protection adds the remaining amount to the new one, up to 30% of maximum health
        if (GetSpellInfo()->GetEffects().size() <= EFFECT_3)
            return;

        amount += std::max<SpellEffectValue>(aurEff->GetAmount(), 0.0);

        SpellEffectValue const capPct = GetEffectInfo(EFFECT_3).CalcValue();
        if (capPct > 0.0)
            amount = std::min<SpellEffectValue>(amount, GetUnitOwner()->CountPctFromMaxHealth(capPct));
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        // only a part of every hit is ignored
        absorbAmount = std::min<uint32>(absorbAmount, CalculatePct(dmgInfo.GetDamage(), GetEffectInfo(EFFECT_1).CalcValue()));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_ignore_pain::CalculateAbsorb, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_warr_ignore_pain::HandleAbsorb, EFFECT_0);
    }
};

// 384072 - Impenetrable Wall (attached to 23922 - Shield Slam)
class spell_warr_impenetrable_wall : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_IMPENETRABLE_WALL, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_WALL });
    }

    void ReduceCooldown() const
    {
        if (AuraEffect const* reduction = GetCaster()->GetAuraEffect(SPELL_WARRIOR_IMPENETRABLE_WALL, EFFECT_0))
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_SHIELD_WALL, -Seconds(reduction->GetAmountAsInt()));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_impenetrable_wall::ReduceCooldown);
    }
};

// 202095 - Indomitable
class spell_warr_indomitable : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INDOMITABLE_HEAL })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        Spell const* procSpell = eventInfo.GetProcSpell();
        return procSpell && procSpell->GetPowerTypeCostAmount(POWER_RAGE).value_or(0) > 0;
    }

    void HandleProc(ProcEventInfo const& eventInfo)
    {
        int32 const threshold = GetEffect(EFFECT_1)->GetAmountAsInt();
        if (threshold <= 0)
            return;

        _rageSpent += *eventInfo.GetProcSpell()->GetPowerTypeCostAmount(POWER_RAGE);
        int32 const heals = _rageSpent / threshold;
        _rageSpent %= threshold;
        if (heals)
            GetTarget()->CastSpell(GetTarget(), SPELL_WARRIOR_INDOMITABLE_HEAL, MakeTriggeredArgs(nullptr)
                .AddSpellBP0(heals * GetEffect(EFFECT_0)->GetAmount() / 10.0));
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_indomitable::CheckProc);
        OnProc += AuraProcFn(spell_warr_indomitable::HandleProc);
    }

    int32 _rageSpent = 0;
};

// 1244091 - Interpose
class spell_warr_interpose : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    static void CalculateAbsorb(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1; // placeholder effect, without this the first hit would remove the aura
    }

    void HandleSplit(AuraEffect const* /*aurEff*/, DamageInfo const& /*dmgInfo*/, uint32 const& splitAmount)
    {
        Unit const* caster = GetCaster();
        if (!caster)
            return;

        _redirectedDamage += splitAmount;
        if (_redirectedDamage >= caster->CountPctFromMaxHealth(GetEffectInfo(EFFECT_2).CalcValue()))
            SetDuration(1); // removing it here would destroy the effect that is being processed
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_interpose::CalculateAbsorb, EFFECT_1, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectSplit += AuraEffectSplitFn(spell_warr_interpose::HandleSplit, EFFECT_0);
    }

    uint64 _redirectedDamage = 0;
};

// 202603 - Into the Fray
class spell_warr_into_the_fray : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INTO_THE_FRAY_BUFF });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* target = GetTarget();

        int32 nearbyUnits = 0;
        float const radius = aurEff->GetAmount();
        auto work = [&nearbyUnits, target, radius](Unit const* unit)
        {
            if (unit == target || !unit->IsAlive() || unit->IsCritter() || unit->IsTotem() || !target->IsWithinDistInMap(unit, radius))
                return;

            if (target->IsValidAttackTarget(unit) || (target->IsFriendlyTo(unit) && unit->IsControlledByPlayer()))
                ++nearbyUnits;
        };
        Trinity::UnitWorker worker(target, work);
        Cell::VisitAllObjects(target, worker, radius);

        int32 const stacks = std::min<int32>(nearbyUnits, sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_INTO_THE_FRAY_BUFF, GetCastDifficulty())->StackAmount);
        Aura* buff = target->GetAura(SPELL_WARRIOR_INTO_THE_FRAY_BUFF);
        if (!stacks)
        {
            if (buff)
                buff->Remove();
        }
        else if (!buff)
            target->CastSpell(target, SPELL_WARRIOR_INTO_THE_FRAY_BUFF, CastSpellExtraArgs(aurEff).AddSpellMod(SPELLVALUE_AURA_STACK, stacks));
        else if (buff->GetStackAmount() != stacks)
            buff->SetStackAmount(stacks);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_WARRIOR_INTO_THE_FRAY_BUFF);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_into_the_fray::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_into_the_fray::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 438590 - Keep Your Feet on the Ground
class spell_warr_keep_your_feet_on_the_ground : public AuraScript
{
    static bool CheckProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        return spellInfo->HasLabel(SPELL_LABEL_THUNDER_BLAST);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_keep_your_feet_on_the_ground::CheckProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 436148 - Ground Current, 437134 - Avatar of the Storm (attached to 435791 - Lightning Strike)
class spell_warr_lightning_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_AVATAR_OF_THE_STORM, EFFECT_3 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_GROUND_CURRENT, SPELL_WARRIOR_GROUND_CURRENT_DAMAGE, SPELL_WARRIOR_AVATAR });
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        if (caster->HasAura(SPELL_WARRIOR_GROUND_CURRENT))
            CastTriggered(caster, GetHitUnit(), SPELL_WARRIOR_GROUND_CURRENT_DAMAGE, GetSpell());

        Aura const* avatarOfTheStorm = caster->GetAura(SPELL_WARRIOR_AVATAR_OF_THE_STORM);
        if (avatarOfTheStorm && !caster->HasAura(SPELL_WARRIOR_AVATAR) && roll_chance(avatarOfTheStorm->GetEffect(EFFECT_1)->GetAmount()))
        {
            // EFFECT_3 modifies the duration, but not for Fury
            SpellInfo const* talentInfo = avatarOfTheStorm->GetSpellInfo();
            int32 duration = talentInfo->GetEffect(EFFECT_2).CalcValueAsInt();
            if (Player const* player = caster->ToPlayer(); !player || player->GetPrimarySpecialization() != ChrSpecialization::WarriorFury)
                duration += talentInfo->GetEffect(EFFECT_3).CalcValueAsInt();

            caster->CastSpell(caster, SPELL_WARRIOR_AVATAR, MakeTriggeredArgs(GetSpell())
                .AddSpellMod(SPELLVALUE_DURATION, duration * IN_MILLISECONDS));
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_lightning_strike::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 434969 - Lightning Strikes, 437079 - Flashing Skies, attached to the following spells:
// 6343 - Thunder Clap, 435222 - Thunder Blast, 6572 - Revenge, 85288 - Raging Blow, 335097 - Crushing Blow, 163201, 281000, 5308, 280735 - Execute
class spell_warr_lightning_strikes : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_LIGHTNING_STRIKES, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_LIGHTNING_STRIKE, SPELL_WARRIOR_FLASHING_SKIES, SPELL_WARRIOR_AVATAR });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_LIGHTNING_STRIKES, EFFECT_1);
    }

    void SaveTarget()
    {
        if (GetHitUnit() != GetCaster())
            _targets.push_back(GetHitUnit()->GetGUID());
    }

    void HandleLightning() const
    {
        if (_targets.empty())
            return;

        Unit* caster = GetCaster();
        if (Aura const* talent = caster->GetAura(SPELL_WARRIOR_LIGHTNING_STRIKES))
        {
            SpellEffectValue chance = talent->GetEffect(EFFECT_0)->GetAmount();
            if (caster->HasAura(SPELL_WARRIOR_AVATAR))
                AddPct(chance, talent->GetEffect(EFFECT_1)->GetAmount());

            if (roll_chance(chance))
                CastLightning(caster);
        }

        if (GetSpellInfo()->Id == SPELL_WARRIOR_THUNDER_BLAST_DAMAGE && caster->HasAura(SPELL_WARRIOR_FLASHING_SKIES))
            CastLightning(caster);
    }

    void CastLightning(Unit* caster) const
    {
        Unit* target = ObjectAccessor::GetUnit(*caster, Trinity::Containers::SelectRandomContainerElement(_targets));
        if (target && target->IsAlive())
            CastTriggered(caster, target, SPELL_WARRIOR_LIGHTNING_STRIKE, GetSpell());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warr_lightning_strikes::SaveTarget);
        AfterCast += SpellCastFn(spell_warr_lightning_strikes::HandleLightning);
    }

    std::vector<ObjectGuid> _targets;
};

// 1273075 - Mass Execution (attached to 845 - Cleave, 199658 - Whirlwind, 199850 - Whirlwind, 411547 - Whirlwind)
class spell_warr_mass_execution : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_MASS_EXECUTION, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_MASS_EXECUTION, EFFECT_1);
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_MASS_EXECUTION);
        if (talent && victim->HealthBelowPct(talent->GetEffect(EFFECT_1)->GetAmount()))
            AddPct(pctMod, talent->GetEffect(EFFECT_0)->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_mass_execution::CalculateDamage);
    }
};

// 1269314 - Master of Warfare
class spell_warr_master_of_warfare : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_MASTER_OF_WARFARE_PROC });
    }

    bool CheckProc(ProcEventInfo const& eventInfo)
    {
        if (GetTarget()->HasAura(SPELL_WARRIOR_MASTER_OF_WARFARE_PROC) || spell_warr_fervor_of_battle::IsFreeSlam(eventInfo.GetProcSpell()))
            return false;

        // The chance is not in the spell data. It grows with every failed attempt and averages 15%
        if (!roll_chance(3.2221f * ++_attempts))
            return false;

        _attempts = 0;
        return true;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_master_of_warfare::CheckProc);
    }

    uint32 _attempts = 0;
};

// 1269394 - Master of Warfare
class spell_warr_master_of_warfare_buff : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_MASTER_OF_WARFARE_DAMAGE_TALENT, EFFECT_1 } });
    }

    template <SpellEffIndex TalentEffect>
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = 0;
        if (AuraEffect const* talent = GetUnitOwner()->GetAuraEffect(SPELL_WARRIOR_MASTER_OF_WARFARE_DAMAGE_TALENT, TalentEffect))
            amount = talent->GetAmount() / 10.0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_master_of_warfare_buff::CalculateAmount<EFFECT_0>, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_master_of_warfare_buff::CalculateAmount<EFFECT_1>, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 385059 - Odyn's Fury
class spell_warr_odyns_fury : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_ENRAGE });
    }

    void HandleEnrage() const
    {
        CastTriggered(GetCaster(), GetCaster(), SPELL_WARRIOR_ENRAGE, GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_odyns_fury::HandleEnrage);
    }
};

// 429637 - One Against Many (attached to 46968 - Shockwave, 845 - Cleave, 199658, 199850, 411547 - Whirlwind, 6572 - Revenge)
class spell_warr_one_against_many : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_ONE_AGAINST_MANY, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_ONE_AGAINST_MANY, EFFECT_1);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_ONE_AGAINST_MANY);
        if (!talent)
            return;

        int64 const targets = std::min<int64>(GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex), talent->GetEffect(EFFECT_1)->GetAmountAsInt());
        AddPct(pctMod, talent->GetEffect(EFFECT_0)->GetAmount() * targets);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_one_against_many::CalculateDamage);
    }
};

// 400205 - Overpowering Finish (attached to 7384 - Overpower)
class spell_warr_overpowering_finish : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_OVERPOWERING_FINISH, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_OVERPOWERING_FINISH);
    }

    void CalculateDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_OVERPOWERING_FINISH);
        if (!talent)
            return;

        AuraEffect const* healthPct = talent->GetEffect(EFFECT_1);
        if (!healthPct || !victim->HealthBelowPct(healthPct->GetAmount()))
            return;

        if (AuraEffect const* dmgIncrease = talent->GetEffect(EFFECT_0))
            AddPct(pctMod, dmgIncrease->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_overpowering_finish::CalculateDamage);
    }
};

// 444775 - Reap the Storm (attached to 446005 - Reap the Storm)
// 444772 - Overwhelming Blades (attached to 50622 - Bladestorm)
class spell_warr_overwhelmed : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_OVERWHELMING_BLADES, SPELL_WARRIOR_OVERWHELMED });
    }

    bool Load() override
    {
        return GetSpellInfo()->Id == SPELL_WARRIOR_REAP_THE_STORM_DAMAGE || GetCaster()->HasAura(SPELL_WARRIOR_OVERWHELMING_BLADES);
    }

    void HandleDebuff(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_OVERWHELMED, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_overwhelmed::HandleDebuff, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 382551 - Pain and Gain (heal)
class spell_warr_pain_and_gain_heal : public SpellScript
{
    static void CalculateHeal(SpellScript const&, SpellEffectInfo const& /*effInfo*/, Unit const* /*victim*/, int32& /*healing*/, int32& /*flatMod*/, float& pctMod)
    {
        pctMod *= 0.1f;
    }

    void Register() override
    {
        CalcHealing += SpellCalcDamageFn(spell_warr_pain_and_gain_heal::CalculateHeal);
    }
};

// 1278009 - Phalanx (attached to 23922 - Shield Slam)
class spell_warr_phalanx : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_PHALANX_BUFF, SPELL_WARRIOR_PHALANX_WAVE });
    }

    void CheckBuff()
    {
        _hasBuff = GetCaster()->HasAura(SPELL_WARRIOR_PHALANX_BUFF);
    }

    void CastWave() const
    {
        if (!_hasBuff)
            return;

        if (Unit* target = GetExplTargetUnit())
            CastTriggered(GetCaster(), target, SPELL_WARRIOR_PHALANX_WAVE, GetSpell());
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_phalanx::CheckBuff);
        AfterCast += SpellCastFn(spell_warr_phalanx::CastWave);
    }

    bool _hasBuff = false;
};

// 1270116 - Phalanx
class spell_warr_phalanx_wave : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_PHALANX_DAMAGE_REDUCTION, SPELL_WARRIOR_PHALANX_TALENT_3 });
    }

    void HandleDebuff(SpellEffIndex /*effIndex*/) const
    {
        if (GetCaster()->HasAura(SPELL_WARRIOR_PHALANX_TALENT_3))
            CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_PHALANX_DAMAGE_REDUCTION, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_phalanx_wave::HandleDebuff, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 440277 - Powerful Enrage (attached to 184362 - Enrage)
class spell_warr_powerful_enrage : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_POWERFUL_ENRAGE })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_5 } })
            && spellInfo->GetEffect(EFFECT_4).IsAura(SPELL_AURA_MASTERY)
            && spellInfo->GetEffect(EFFECT_5).IsAura(SPELL_AURA_MOD_LEECH);
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_WARRIOR_POWERFUL_ENRAGE);
    }

    static void HandlePowerfulEnrage(SpellScript const&, WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_powerful_enrage::HandlePowerfulEnrage, EFFECT_4, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_powerful_enrage::HandlePowerfulEnrage, EFFECT_5, TARGET_UNIT_CASTER);
    }
};

// 383103  - Fueled by Violence
class spell_warr_fueled_by_violence : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_FUELED_BY_VIOLENCE_HEAL });
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        _nextHealAmount += CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), GetEffectInfo(EFFECT_0).CalcValue(GetTarget()));
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (_nextHealAmount == 0)
            return;

        Unit* target = GetTarget();
        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellBP0(_nextHealAmount);

        target->CastSpell(target, SPELL_WARRIOR_FUELED_BY_VIOLENCE_HEAL, args);
        _nextHealAmount = 0;
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_warr_fueled_by_violence::HandleProc);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_fueled_by_violence::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    uint32 _nextHealAmount = 0;
};

// 6544 - Heroic leap
class spell_warr_heroic_leap : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_TAUNT, SPELL_WARRIOR_CHARGE });
    }

    SpellCastResult CheckElevation() const
    {
        if (WorldLocation const* dest = GetExplTargetDest())
        {
            if (GetCaster()->HasUnitMovementFlag(MOVEMENTFLAG_ROOT))
                return SPELL_FAILED_ROOTED;

            if (GetCaster()->GetMap()->Instanceable())
            {
                float range = GetSpellInfo()->GetMaxRange(true, GetCaster()) * 1.5f;

                PathGenerator generatedPath(GetCaster());
                generatedPath.SetPathLengthLimit(range);

                bool result = generatedPath.CalculatePath(dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ(), false);
                if (generatedPath.GetPathType() & PATHFIND_SHORT)
                    return SPELL_FAILED_OUT_OF_RANGE;

                if (!result || generatedPath.GetPathType() & PATHFIND_NOPATH)
                    return SPELL_FAILED_NOPATH;
            }
            else if (dest->GetPositionZ() > GetCaster()->GetPositionZ() + 4.0f)
                return SPELL_FAILED_NOPATH;

            return SPELL_CAST_OK;
        }

        return SPELL_FAILED_NO_VALID_TARGETS;
    }

    void HandleCast() const
    {
        if (Player* playerCaster = GetCaster()->ToPlayer())
            if (playerCaster->GetPrimarySpecialization() == ChrSpecialization::WarriorProtection)
                playerCaster->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_TAUNT, true);

        if (AuraEffect const* viciousAgility = GetCaster()->GetAuraEffect(SPELL_WARRIOR_VICIOUS_AGILITY, EFFECT_0))
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_CHARGE, -Seconds(viciousAgility->GetAmountAsInt()));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_heroic_leap::HandleCast);
        OnCheckCast += SpellCheckCastFn(spell_warr_heroic_leap::CheckElevation);
    }
};

// 52174 - Heroic Leap (Damage)
class spell_warr_heroic_leap_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_WARRIOR_BOUNDING_STRIDE_AURA,
            SPELL_WARRIOR_BOUNDING_STRIDE
        });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_BOUNDING_STRIDE_AURA);
    }

    void HandleCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_WARRIOR_BOUNDING_STRIDE, CastSpellExtraArgsInit{
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_heroic_leap_damage::HandleCast);
    }
};

// 202168 - Impending Victory
class spell_warr_impending_victory : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_IMPENDING_VICTORY_HEAL });
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_WARRIOR_IMPENDING_VICTORY_HEAL, true);
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_VICTORIOUS);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_impending_victory::HandleAfterCast);
    }
};

// 12950 - Improved Whirlwind (attached to 190411 - Whirlwind)
class spell_warr_improved_whirlwind : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_IMPROVED_WHIRLWIND, SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 }, { SPELL_WARRIOR_WHIRLWIND_ENERGIZE, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_IMPROVED_WHIRLWIND);
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        int64 const targetsHit = GetUnitTargetCountForEffect(EFFECT_0);
        if (!targetsHit)
            return;

        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        int32 const ragePerTarget = GetEffectValueAsInt();
        int32 const baseRage = GetEffectInfo(EFFECT_0).CalcValueAsInt();
        int32 const maxRage = baseRage + (ragePerTarget * GetEffectInfo(EFFECT_2).CalcValueAsInt());
        int32 const rageGained = std::min<int32>(baseRage + (targetsHit * ragePerTarget), maxRage);

        caster->CastSpell(nullptr, SPELL_WARRIOR_WHIRLWIND_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = {{ SPELLVALUE_BASE_POINT0, SpellEffectValue(rageGained * 10) } }
        });

        ApplyWhirlwindCleaveAura(caster, GetCastDifficulty(), GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_improved_whirlwind::HandleHit, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

/**
 * 85739 - Whirlwind Cleave aura, attached to the following spells:
 *
 * 1464 - Slam
 * 1715 - Hamstring
 * 23881 - Bloodthirst
 * 23922 - Shield Slam
 * 34428 - Victory Rush
 * 85384 - Raging Blow
 * 96103 - Raging Blow
 * 100130 - Furious Slash
 * 163558 - Execute Off-Hand
 * 184707 - Rampage
 * 184709 - Rampage
 * 201363 - Rampage
 * 201364 - Rampage
 * 202168 - Impending Victory
 * 218617 - Rampage
 * 260798 - Execute
 * 280772 - Siegebreaker
 * 280849 - Execute
 * 317483 - Condemn (Venthyr)
 * 317488 - Condemn (Venthyr)
 * 317489 - Condemn Off-Hand (Venthyr)
 * 335096 - Bloodbath
 * 335098 - Crushing Blow
 * 335100 - Crushing Blow
 * 394062 - Rend
 * 394063 - Rend
 * 396718 - Onslaught
 * 463815 - Arms Execute FX Test
 * 463816 - Fury Execute FX Test
 * 463817 - Fury Execute Off-Hand FX Test
 * 1269383 - Heroic Strike
 */
class spell_warr_improved_whirlwind_cleave : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA, EFFECT_1 } })
            && spellInfo->IsAffected(SPELLFAMILY_WARRIOR, sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA, DIFFICULTY_NONE)->GetEffect(EFFECT_0).SpellClassMask);
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        int32 const targetIndex = GetUnitTargetIndexForEffect(victim->GetGUID(), spellEffectInfo.EffectIndex);
        if (targetIndex == 0)
            return; // nothing to do, it's the first target

        if (AuraEffect const* damageEffect = GetCaster()->GetAuraEffect(SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA, EFFECT_1))
            ApplyPct(pctMod, damageEffect->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_improved_whirlwind_cleave::CalculateDamage);
    }
};

// 3411 - Intervene
class spell_warr_intervene : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INTERVENE_CHARGE });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        uint32 spellId = SPELL_WARRIOR_INTERVENE_CHARGE;
        if (caster->IsWithinCombatRange(target, 3.0f))
            spellId = SPELL_WARRIOR_INTERVENE_AURA;

        caster->CastSpell(target, spellId, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_intervene::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 316531 - Intervene (charge)
class spell_warr_intervene_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INTERVENE_AURA });
    }

    void HandleAura(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_INTERVENE_AURA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_intervene_charge::HandleAura, EFFECT_0, SPELL_EFFECT_CHARGE);
    }
};

// 5246 - Intimidating Shout
class spell_warr_intimidating_shout : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& unitList) const
    {
        unitList.remove(GetExplTargetWorldObject());
    }

    static void ClearTargets(SpellScript const&, std::list<WorldObject*>& unitList)
    {
        // This is used in effect 3, which is an AOE Root effect.
        // This doesn't seem to be a thing anymore, so we clear the targets list here.
        unitList.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_intimidating_shout::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_intimidating_shout::ClearTargets, EFFECT_3, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 316594 - Intimidating Shout (Menace Talent, knock back -> root)
class spell_warr_intimidating_shout_menace_knock_back : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INTIMIDATING_SHOUT_MENACE_AOE });
    }

    void FilterTargets(std::list<WorldObject*>& unitList) const
    {
        unitList.remove(GetExplTargetWorldObject());
    }

    void HandleRoot(SpellEffIndex /*effIndex*/) const
    {
        CastSpellExtraArgs args = CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        };

        GetCaster()->m_Events.AddEventAtOffset([caster = GetCaster(), targetGUID = GetHitUnit()->GetGUID(), castArgs = std::move(args)]()
        {
            if (Unit* targetUnit = ObjectAccessor::GetUnit(*caster, targetGUID))
                caster->CastSpell(targetUnit, SPELL_WARRIOR_INTIMIDATING_SHOUT_MENACE_AOE, castArgs);
        }, 500ms);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_intimidating_shout_menace_knock_back::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_warr_intimidating_shout_menace_knock_back::HandleRoot, EFFECT_0, SPELL_EFFECT_KNOCK_BACK);
    }
};

// 385174 - Invigorating Fury (attached to 184364 - Enraged Regeneration)
class spell_warr_invigorating_fury : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_INVIGORATING_FURY, SPELL_WARRIOR_INVIGORATING_FURY_TALENT });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_INVIGORATING_FURY_TALENT);
    }

    void CastHeal() const
    {
        GetCaster()->CastSpell(nullptr, SPELL_WARRIOR_INVIGORATING_FURY, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_invigorating_fury::CastHeal);
    }
};

// 70844 - Item - Warrior T10 Protection 4P Bonus
class spell_warr_item_t10_prot_4p_bonus : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_STOICISM })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = eventInfo.GetActionTarget();
        SpellEffectValue bp0 = CalculatePct(target->GetMaxHealth(), GetEffectInfo(EFFECT_1).CalcValue());
        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellBP0(bp0);
        target->CastSpell(nullptr, SPELL_WARRIOR_STOICISM, args);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_warr_item_t10_prot_4p_bonus::HandleProc);
    }
};

// 1265361 - Kill or Be Killed
class spell_warr_kill_or_be_killed : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_KILL_OR_BE_KILLED_COOLDOWN, SPELL_WARRIOR_KILL_OR_BE_KILLED_PROC, SPELL_WARRIOR_KILL_OR_BE_KILLED_TARGET });
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        Unit* target = GetTarget();

        if (target->HasAura(SPELL_WARRIOR_KILL_OR_BE_KILLED_PROC))
            return;

        if (target->HasAura(SPELL_WARRIOR_KILL_OR_BE_KILLED_COOLDOWN))
        {
            absorbAmount = 0;
            return;
        }

        CastSpellExtraArgs castArgs = CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        };

        SpellCastResult result = target->CastSpell(dmgInfo.GetAttacker(), SPELL_WARRIOR_KILL_OR_BE_KILLED_TARGET, castArgs);
        if (result != SPELL_FAILED_SUCCESS)
        {
            absorbAmount = 0;
            return;
        }

        target->CastSpell(nullptr, SPELL_WARRIOR_KILL_OR_BE_KILLED_PROC, castArgs);

        target->CastSpell(nullptr, SPELL_WARRIOR_KILL_OR_BE_KILLED_COOLDOWN, castArgs);
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbOverkillFn(spell_warr_kill_or_be_killed::HandleAbsorb, EFFECT_0);
    }
};

// 1265641 - Kill or Be Killed (target)
class spell_warr_kill_or_be_killed_target : public AuraScript
{
    static void HandleProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& /*procEvent*/)
    {
        Unit* caster = aurEff->GetCaster();
        if (!caster || !caster->IsAlive())
            return;

        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_KILL_OR_BE_KILLED_PROC);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_kill_or_be_killed_target::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1265600 - Kill or Be Killed (warrior)
class spell_warr_kill_or_be_killed_warrior : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_KILL_OR_BE_KILLED_FULFILLED, SPELL_WARRIOR_KILL_OR_BE_KILLED_INSTAKILL });
    }

    void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        switch (GetTargetApplication()->GetRemoveMode())
        {
            case AURA_REMOVE_BY_EXPIRE:
                target->CastSpell(nullptr, SPELL_WARRIOR_KILL_OR_BE_KILLED_INSTAKILL, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
                });
                break;
            case AURA_REMOVE_BY_DEFAULT:
                target->CastSpell(nullptr, SPELL_WARRIOR_KILL_OR_BE_KILLED_FULFILLED, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
                });

                if (target->HealthBelowPct(aurEff->GetAmount()))
                    target->SetHealth(target->CountPctFromMaxHealth(aurEff->GetAmount()));
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_kill_or_be_killed_warrior::OnRemove, EFFECT_4, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 280392 - Meat Cleaver (attached to 199667 - Whirlwind, 44949 - Whirlwind Off-Hand, 199852 - Whirlwind, 199851 - Whirlwind Off-Hand)
class spell_warr_meat_cleaver_damage_bonus : public SpellScript
{
protected:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({{ SPELL_WARRIOR_MEAT_CLEAVER_TALENT, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_MEAT_CLEAVER_TALENT);
    }

    void HandleDamageBonus(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit const* caster = GetCaster();
        Aura const* meatCleaver = caster->GetAura(SPELL_WARRIOR_MEAT_CLEAVER_TALENT);
        if (!meatCleaver)
            return;

        AuraEffect const* minTargetCount = meatCleaver->GetEffect(EFFECT_1);
        if (!minTargetCount)
            return;

        int64 const targetCount = GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex);

        if (targetCount < minTargetCount->GetAmountAsInt())
            return;

        if (AuraEffect const* aurEff = meatCleaver->GetEffect(EFFECT_0))
            AddPct(pctMod, aurEff->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_meat_cleaver_damage_bonus::HandleDamageBonus);
    }
};

// 280392 - Meat Cleaver (attached to 6343 - Thunder Clap)
// 280392 - Meat Cleaver (attached to 435222 - Thunder Blast)
class spell_warr_meat_cleaver_damage_bonus_thunder_clap : public spell_warr_meat_cleaver_damage_bonus
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return spell_warr_meat_cleaver_damage_bonus::Validate(spellInfo)
            && ValidateSpellInfo({ SPELL_WARRIOR_CRASHING_THUNDER });
    }

    bool Load() override
    {
        return spell_warr_meat_cleaver_damage_bonus::Load()
            && GetCaster()->HasAura(SPELL_WARRIOR_CRASHING_THUNDER);
    }
};

// 12294 - Mortal Strike
class spell_warr_mortal_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_MORTAL_WOUNDS });
    }

    void HandleMortalWounds(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_MORTAL_WOUNDS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_mortal_strike::HandleMortalWounds, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1296647 - Warrior Protection 12.1 Class Set 2pc
// 1296648 - Warrior Protection 12.1 Class Set 4pc
// (attached to 6572 - Revenge)
class spell_warr_protection_12_1_class_set_revenge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_REVENGE_FREE, SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_2PC, SPELL_WARRIOR_VENGEFUL_SHIELD,
            SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_4PC, SPELL_WARRIOR_BLOODY_REBUKE });
    }

    void CheckFreeRevenge()
    {
        if (Aura* freeRevenge = GetCaster()->GetAura(SPELL_WARRIOR_REVENGE_FREE))
            _isFree = GetSpell()->m_appliedMods.contains(freeRevenge);
    }

    void HandleBleed(SpellEffIndex /*effIndex*/) const
    {
        if (_isFree && GetCaster()->HasAura(SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_4PC))
            CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_BLOODY_REBUKE, GetSpell());
    }

    void HandleVengefulShield() const
    {
        if (_isFree && GetCaster()->HasAura(SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_2PC))
            CastTriggered(GetCaster(), GetCaster(), SPELL_WARRIOR_VENGEFUL_SHIELD, GetSpell());
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_protection_12_1_class_set_revenge::CheckFreeRevenge);
        OnEffectHitTarget += SpellEffectFn(spell_warr_protection_12_1_class_set_revenge::HandleBleed, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_warr_protection_12_1_class_set_revenge::HandleVengefulShield);
    }

    bool _isFree = false;
};

// 1296648 - Warrior Protection 12.1 Class Set 4pc (attached to 156287 - Ravager)
class spell_warr_protection_12_1_class_set_ravager : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_4PC, SPELL_WARRIOR_BLOODY_REBUKE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_PROTECTION_12_1_CLASS_SET_4PC);
    }

    void HandleBleed(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_BLOODY_REBUKE, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_protection_12_1_class_set_ravager::HandleBleed, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1300681 - Vengeful Shield (attached to 23922 - Shield Slam)
class spell_warr_protection_12_1_class_set_shield_slam : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_VENGEFUL_SHIELD });
    }

    void ConsumeVengefulShield() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_WARRIOR_VENGEFUL_SHIELD);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_protection_12_1_class_set_shield_slam::ConsumeVengefulShield);
    }
};

// 383873 - Hack and Slash, 456120 - Opportunist (attached to 85288 - Raging Blow, 335097 - Crushing Blow)
class spell_warr_raging_blow_consume_buffs : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_HACK_AND_SLASH_BUFF, SPELL_WARRIOR_OPPORTUNIST_BUFF });
    }

    void ConsumeBuffs() const
    {
        // both strikes happen after the cast is finished (50ms and 100ms)
        Unit* caster = GetCaster();
        caster->m_Events.AddEventAtOffset([caster]
        {
            caster->RemoveAurasDueToSpell(SPELL_WARRIOR_HACK_AND_SLASH_BUFF);
            caster->RemoveAuraFromStack(SPELL_WARRIOR_OPPORTUNIST_BUFF);
        }, 150ms);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_raging_blow_consume_buffs::ConsumeBuffs);
    }
};

// 383854 - Improved Raging Blow (attached to 85288 - Raging Blow, 335097 - Crushing Blow)
// 392936 - Wrath and Fury (attached to 85288 - Raging Blow, 335097 - Crushing Blow)
class spell_warr_raging_blow_cooldown_reset : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_IMPROVED_RAGING_BLOW, SPELL_WARRIOR_SURGE_OF_ADRENALINE_TALENT, SPELL_WARRIOR_ALWAYS_ANGRY })
            && ValidateSpellEffect({{ SPELL_WARRIOR_WRATH_AND_FURY, EFFECT_0 }});
    }

    bool Load() override
    {
        Unit const* caster = GetCaster();
        return caster->HasAura(SPELL_WARRIOR_IMPROVED_RAGING_BLOW)
            || caster->HasAuraEffect(SPELL_WARRIOR_WRATH_AND_FURY, EFFECT_0)
            || caster->HasAura(SPELL_WARRIOR_SURGE_OF_ADRENALINE_TALENT);
    }

    void HandleResetCooldown(SpellEffIndex /*effIndex*/) const
    {
        // it is currently impossible to have Wrath and Fury without having Improved Raging Blow, but we will check it anyway
        Unit* caster = GetCaster();
        SpellEffectValue value = 0;
        if (caster->HasAura(SPELL_WARRIOR_IMPROVED_RAGING_BLOW))
            value = GetEffectValue();

        if (caster->HasAura(SPELL_WARRIOR_ENRAGE))
            if (AuraEffect const* auraEffect = caster->GetAuraEffect(SPELL_WARRIOR_WRATH_AND_FURY, EFFECT_0))
                value += auraEffect->GetAmount();

        if (roll_chance(value))
        {
            caster->CastSpell(nullptr, SPELL_WARRIOR_ALWAYS_ANGRY, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
            });
            caster->GetSpellHistory()->RestoreCharge(GetSpellInfo()->ChargeCategoryId);

            // both strikes of this Raging Blow have to be made before the next one is improved
            if (caster->HasAura(SPELL_WARRIOR_OPPORTUNIST))
                caster->m_Events.AddEventAtOffset([caster] { CastTriggered(caster, caster, SPELL_WARRIOR_OPPORTUNIST_BUFF); }, 200ms);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_raging_blow_cooldown_reset::HandleResetCooldown, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 97462 - Rallying Cry
class spell_warr_rallying_cry : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RALLYING_CRY });
    }

    bool Load() override
    {
        return GetCaster()->GetTypeId() ==  TYPEID_PLAYER;
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        SpellEffectValue healthPct = GetEffectValue();

        // stronger outside of raids
        Group const* group = GetCaster()->ToPlayer()->GetGroup();
        if ((!group || !group->isRaidGroup()) && GetSpellInfo()->GetEffects().size() > EFFECT_1)
            AddPct(healthPct, GetEffectInfo(EFFECT_1).CalcValue());

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, SpellEffectValue(GetHitUnit()->CountPctFromMaxHealth(healthPct)));

        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_RALLYING_CRY, args);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_rallying_cry::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1265357 - Rampaging Ruin (attached to 184367 - Rampage)
class spell_warr_rampaging_ruin : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RAMPAGING_RUIN, SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA });
    }

    void HandleAreaDamage(SpellEffIndex effIndex)
    {
        Unit const* caster = GetCaster();
        if (!caster->HasAura(SPELL_WARRIOR_RAMPAGING_RUIN) || !caster->HasAura(SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA))
            PreventHitDefaultEffect(effIndex);
    }

    // Improved Whirlwind also matches this spell, but only its strikes are allowed to hit additional targets
    // otherwise every additional target gets its own full set of strikes
    void PreventExtraTargets(std::list<WorldObject*>& targets) const
    {
        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_rampaging_ruin::PreventExtraTargets, EFFECT_ALL, TARGET_UNIT_TARGET_ENEMY);
        OnEffectLaunch += SpellEffectFn(spell_warr_rampaging_ruin::HandleAreaDamage, EFFECT_5, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_warr_rampaging_ruin::HandleAreaDamage, EFFECT_5, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 228920 - Ravager
class spell_warr_ravager_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RAVAGER_DAMAGE });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        _enemy = GetTarget()->GetTarget();
        _position = GetTarget()->GetPosition();
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* caster = GetTarget();

        // stays with its target and moves on to the nearest enemy when that one is gone
        Unit* enemy = ObjectAccessor::GetUnit(*caster, _enemy);
        if (!enemy || !IsValidEnemy(caster, enemy))
        {
            enemy = nullptr;
            std::vector<Unit*> enemies;
            auto work = [&enemies, caster](Unit* unit)
            {
                if (IsValidEnemy(caster, unit) && (unit->IsInCombatWith(caster) || unit->IsThreatenedBy(caster)))
                    enemies.push_back(unit);
            };
            Trinity::UnitWorker worker(caster, work);
            Cell::VisitAllObjects(caster, worker, ChaseRange);

            if (!enemies.empty())
                enemy = *std::ranges::min_element(enemies, {}, [this](Unit const* unit) { return unit->GetExactDistSq(_position); });
        }

        if (enemy)
        {
            _enemy = enemy->GetGUID();
            _position = enemy->GetPosition();
        }

        RavagerStrike(caster, _position);
    }

    static bool IsValidEnemy(Unit const* caster, Unit const* enemy)
    {
        return enemy->IsAlive() && enemy->IsInMap(caster) && caster->IsWithinDist(enemy, ChaseRange) && caster->IsValidAttackTarget(enemy);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_warr_ravager_aura::HandleApply, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_ravager_aura::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }

    static constexpr float ChaseRange = 40.0f;

    ObjectGuid _enemy;
    Position _position;
};

// 228920 - Ravager
class spell_warr_ravager : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RAVAGED });
    }

    bool Load() override
    {
        return std::any_cast<WhirlingBladeCast>(&GetSpell()->m_customArg) != nullptr;
    }

    // Whirling Blade runs beside a Ravager cast by the player, so it must not touch that aura
    void PreventAura(WorldObject*& target)
    {
        target = nullptr;
    }

    void HandleRavaged(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        CastRavaged(GetCaster(), GetHitUnit(), GetSpell());
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_ravager::PreventAura, EFFECT_1, TARGET_UNIT_CASTER);
        OnEffectHitTarget += SpellEffectFn(spell_warr_ravager::HandleRavaged, EFFECT_2, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 156287 - Ravager
class spell_warr_ravager_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RAVAGED, SPELL_WARRIOR_RAVAGER_ENERGIZE });
    }

    void HandleRavaged(SpellEffIndex /*effIndex*/) const
    {
        CastRavaged(GetCaster(), GetHitUnit(), GetSpell());
    }

    void HandleRage() const
    {
        Player const* caster = GetCaster()->ToPlayer();
        if (caster && caster->GetPrimarySpecialization() == ChrSpecialization::WarriorProtection && GetUnitTargetCountForEffect(EFFECT_0) > 0)
            CastTriggered(GetCaster(), GetCaster(), SPELL_WARRIOR_RAVAGER_ENERGIZE, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_ravager_damage::HandleRavaged, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_warr_ravager_damage::HandleRage);
    }
};

// 444775 - Reap the Storm (attached to 845 - Cleave, 201363 - Rampage)
class spell_warr_reap_the_storm : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_REAP_THE_STORM, EFFECT_3 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_REAP_THE_STORM_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_REAP_THE_STORM, EFFECT_3);
    }

    void HandleAfterCast() const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_REAP_THE_STORM);
        if (!talent || GetUnitTargetCountForEffect(EFFECT_0) < talent->GetEffect(EFFECT_1)->GetAmountAsInt())
            return;

        SpellEffIndex const chanceIndex = GetSpellInfo()->Id == SPELL_WARRIOR_CLEAVE ? EFFECT_2 : EFFECT_3;
        if (roll_chance(talent->GetEffect(chanceIndex)->GetAmount()))
            CastReapTheStorm(GetCaster(), GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_reap_the_storm::HandleAfterCast);
    }
};

// 1719 - Recklessness
class spell_warr_recklessness : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_RAMPAGING_BERSERKER_STACKS_TALENT, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_RECKLESS_ABANDON, SPELL_WARRIOR_BERSERK });
    }

    void HandleRecklessAbandon(WorldObject*& target) const
    {
        if (!GetCaster()->HasAura(SPELL_WARRIOR_RECKLESS_ABANDON))
            target = nullptr;
    }

    void HandleBerserk() const
    {
        Unit* caster = GetCaster();
        if (AuraEffect const* berserkStacks = caster->GetAuraEffect(SPELL_WARRIOR_RAMPAGING_BERSERKER_STACKS_TALENT, EFFECT_1))
            caster->CastSpell(caster, SPELL_WARRIOR_BERSERK, MakeTriggeredArgs(GetSpell())
                .AddSpellMod(SPELLVALUE_AURA_STACK, berserkStacks->GetAmountAsInt()));
    }

    void ResetClassSetBonuses() const;

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_recklessness::HandleRecklessAbandon, EFFECT_10, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_recklessness::HandleRecklessAbandon, EFFECT_11, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_recklessness::HandleRecklessAbandon, EFFECT_12, TARGET_UNIT_CASTER);
        AfterCast += SpellCastFn(spell_warr_recklessness::HandleBerserk);
        AfterCast += SpellCastFn(spell_warr_recklessness::ResetClassSetBonuses);
    }
};

class spell_warr_recklessness_aura : public AuraScript
{
public:
    // 1296645 - Warrior Fury 12.1 Class Set 2pc
    void ExtendDuration(Milliseconds extension, uint8 maxExtensions)
    {
        if (_extensions >= maxExtensions)
            return;

        ++_extensions;
        SetDuration(GetDuration() + extension.count());
        if (GetDuration() > GetMaxDuration())
            SetMaxDuration(GetDuration());
    }

    // 1296646 - Warrior Fury 12.1 Class Set 4pc
    void IncreaseCritChance(uint8 maxIncreases)
    {
        if (_critChanceIncreases >= maxIncreases)
            return;

        ++_critChanceIncreases;
        GetEffect(EFFECT_3)->RecalculateAmount();
    }

    void ResetClassSetBonuses()
    {
        _extensions = 0;
        if (std::exchange(_critChanceIncreases, 0))
            GetEffect(EFFECT_3)->RecalculateAmount();
    }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_RAMPAGING_BERSERKER_RECKLESSNESS_TALENT, EFFECT_1 }, { SPELL_WARRIOR_FURY_12_1_CLASS_SET_4PC, EFFECT_1 } });
    }

    void CalculateCritChance(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = true;
        if (AuraEffect const* critChanceIncrease = GetUnitOwner()->GetAuraEffect(SPELL_WARRIOR_FURY_12_1_CLASS_SET_4PC, EFFECT_1))
            amount += critChanceIncrease->GetAmount() * _critChanceIncreases;
    }

    template <SpellEffIndex TalentEffect>
    void CalculateRampageBonus(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = 0;
        if (AuraEffect const* talent = GetUnitOwner()->GetAuraEffect(SPELL_WARRIOR_RAMPAGING_BERSERKER_RECKLESSNESS_TALENT, TalentEffect))
            amount = talent->GetAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_recklessness_aura::CalculateRampageBonus<EFFECT_0>, EFFECT_13, SPELL_AURA_ADD_FLAT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_recklessness_aura::CalculateRampageBonus<EFFECT_1>, EFFECT_14, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_recklessness_aura::CalculateCritChance, EFFECT_3, SPELL_AURA_ADD_FLAT_MODIFIER);
    }

    uint8 _extensions = 0;
    uint8 _critChanceIncreases = 0;
};

void spell_warr_recklessness::ResetClassSetBonuses() const
{
    // effects that trigger Recklessness only extend it
    if (GetSpell()->IsTriggered())
        return;

    if (Aura* recklessness = GetCaster()->GetAura(SPELL_WARRIOR_RECKLESSNESS))
        if (spell_warr_recklessness_aura* script = recklessness->GetScript<spell_warr_recklessness_aura>())
            script->ResetClassSetBonuses();
}

// 1296645 - Warrior Fury 12.1 Class Set 2pc (attached to 85288 - Raging Blow, 335097 - Crushing Blow)
class spell_warr_fury_12_1_class_set_2pc : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RECKLESSNESS })
            && ValidateSpellEffect({ { SPELL_WARRIOR_FURY_12_1_CLASS_SET_2PC, EFFECT_2 } });
    }

    void ExtendRecklessness() const
    {
        Unit* caster = GetCaster();
        Aura const* classSet = caster->GetAura(SPELL_WARRIOR_FURY_12_1_CLASS_SET_2PC);
        if (!classSet)
            return;

        if (Aura* recklessness = caster->GetAura(SPELL_WARRIOR_RECKLESSNESS))
            if (spell_warr_recklessness_aura* script = recklessness->GetScript<spell_warr_recklessness_aura>())
                script->ExtendDuration(Milliseconds(classSet->GetEffect(EFFECT_1)->GetAmountAsInt()), classSet->GetEffect(EFFECT_2)->GetAmountAsInt());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_fury_12_1_class_set_2pc::ExtendRecklessness);
    }
};

// 1296646 - Warrior Fury 12.1 Class Set 4pc (attached to 23881 - Bloodthirst, 335096 - Bloodbath)
class spell_warr_fury_12_1_class_set_4pc : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RECKLESSNESS })
            && ValidateSpellEffect({ { SPELL_WARRIOR_FURY_12_1_CLASS_SET_4PC, EFFECT_2 } });
    }

    void IncreaseRecklessnessCritChance() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* maxIncreases = caster->GetAuraEffect(SPELL_WARRIOR_FURY_12_1_CLASS_SET_4PC, EFFECT_2);
        if (!maxIncreases)
            return;

        if (Aura* recklessness = caster->GetAura(SPELL_WARRIOR_RECKLESSNESS))
            if (spell_warr_recklessness_aura* script = recklessness->GetScript<spell_warr_recklessness_aura>())
                script->IncreaseCritChance(maxIncreases->GetAmountAsInt());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_fury_12_1_class_set_4pc::IncreaseRecklessnessCritChance);
    }
};

// 772 - Rend
class spell_warr_rend : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_REND_AURA });
    }

    void HandleBleed(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_REND_AURA, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_rend::HandleBleed, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 5301 - Revenge Trigger
class spell_warr_revenge_trigger : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_REVENGE_FREE })
            && ValidateSpellEffect({ { SPELL_WARRIOR_BEST_SERVED_COLD, EFFECT_2 } });
    }

    static bool IsTriggeringAttack(Unit const* warrior, ProcEventInfo const& eventInfo)
    {
        // auto attacks that hit, or dodged and parried attacks of others
        if (eventInfo.GetActor() == warrior)
            return (eventInfo.GetHitMask() & (PROC_HIT_NORMAL | PROC_HIT_CRITICAL | PROC_HIT_BLOCK | PROC_HIT_ABSORB)) != 0;

        return (eventInfo.GetHitMask() & (PROC_HIT_DODGE | PROC_HIT_PARRY)) != 0;
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        Unit* warrior = GetTarget();
        if (!IsTriggeringAttack(warrior, eventInfo))
            return false;

        AuraEffect const* bestServedCold = warrior->GetAuraEffect(SPELL_WARRIOR_BEST_SERVED_COLD, EFFECT_2);
        if (!bestServedCold)
            return true;

        // Best Served Cold: roll the additional chance here, the normal chance is rolled by the core afterwards
        Aura* trigger = GetAura();
        float chance = trigger->CalcPPMProcChance(warrior);
        if (chance >= 100.0f || !roll_chance(CalculatePct(chance, float(bestServedCold->GetAmount())) / (100.0f - chance) * 100.0f))
            return true;

        TimePoint now = GameTime::Now();
        if (SpellProcEntry const* procEntry = sSpellMgr->GetSpellProcEntry(GetSpellInfo()))
            trigger->AddProcCooldown(procEntry, now);
        trigger->SetLastProcAttemptTime(now);
        trigger->SetLastProcSuccessTime(now);
        warrior->CastSpell(warrior, SPELL_WARRIOR_REVENGE_FREE, TRIGGERED_FULL_MASK);
        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_revenge_trigger::CheckProc);
    }
};

// 275339 - (attached to 46968 - Shockwave)
class spell_warr_rumbling_earth : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_RUMBLING_EARTH, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_RUMBLING_EARTH);
    }

    void HandleCooldownReduction(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Aura const* rumblingEarth = caster->GetAura(SPELL_WARRIOR_RUMBLING_EARTH);
        if (!rumblingEarth)
            return;

        AuraEffect const* minTargetCount = rumblingEarth->GetEffect(EFFECT_0);
        AuraEffect const* cooldownReduction = rumblingEarth->GetEffect(EFFECT_1);
        if (!minTargetCount || !cooldownReduction)
            return;

        if (GetUnitTargetCountForEffect(EFFECT_0) >= minTargetCount->GetAmountAsInt())
            GetCaster()->GetSpellHistory()->ModifyCooldown(GetSpellInfo()->Id, -duration_cast<Milliseconds>(FloatSeconds(cooldownReduction->GetAmount())));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_rumbling_earth::HandleCooldownReduction, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 29838 - Second Wind
class spell_warr_second_wind : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER })
            && ValidateSpellEffect({ { SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH, EFFECT_3 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        return damageInfo && (damageInfo->GetDamage() || damageInfo->GetAbsorb());
    }

    void HandleProc(ProcEventInfo const& /*eventInfo*/)
    {
        _lastDamageTaken = GameTime::Now();
        GetTarget()->RemoveAurasDueToSpell(SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER);
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* target = GetTarget();
        if (!target->IsAlive())
            return;

        if (GameTime::Now() - _lastDamageTaken >= Milliseconds(aurEff->GetAmountAsInt()) && !target->HasAura(SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER))
            target->CastSpell(target, SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER, aurEff);

        SpellInfo const* lowHealthInfo = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH, GetCastDifficulty());
        SpellEffectValue const healthLimit = lowHealthInfo->GetEffect(EFFECT_1).CalcValue();
        if (healthLimit <= 0.0 || !target->HealthBelowPct(healthLimit))
        {
            target->RemoveAurasDueToSpell(SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH);
            return;
        }

        // the closer to death, the higher the healing
        SpellEffectValue const minHeal = lowHealthInfo->GetEffect(EFFECT_2).CalcValue();
        SpellEffectValue const maxHeal = lowHealthInfo->GetEffect(EFFECT_3).CalcValue();
        SpellEffectValue const heal = minHeal + (maxHeal - minHeal) * (1.0 - target->GetHealthPct() / healthLimit);

        if (AuraEffect* lowHealthHeal = target->GetAuraEffect(SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH, EFFECT_0))
            lowHealthHeal->ChangeAmount(heal);
        else
            target->CastSpell(target, SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH, CastSpellExtraArgs(aurEff).AddSpellBP0(heal));
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_WARRIOR_SECOND_WIND_OUT_OF_DANGER);
        GetTarget()->RemoveAurasDueToSpell(SPELL_WARRIOR_SECOND_WIND_LOW_HEALTH);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_second_wind::CheckProc);
        OnProc += AuraProcFn(spell_warr_second_wind::HandleProc);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_warr_second_wind::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_second_wind::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    TimePoint _lastDamageTaken = GameTime::Now();
};

// 458245 - Second Wind
class spell_warr_second_wind_low_health : public AuraScript
{
    static void CalculateAbsorb(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1; // placeholder effects, without this the first hit would remove the aura
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_second_wind_low_health::CalculateAbsorb, EFFECT_4, SPELL_AURA_SCHOOL_ABSORB);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_second_wind_low_health::CalculateAbsorb, EFFECT_5, SPELL_AURA_SCHOOL_ABSORB);
    }
};

// 394352 - Shattering Throw
// 394354 - Wrecking Throw
class spell_warr_shattering_throw_damage : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_JAVELINEER_SILENCE, SPELL_WARRIOR_JAVELINEER_COOLDOWN });
    }

    void PreventAbsorbOnlyDamage(SpellEffIndex effIndex)
    {
        // this effect only damages absorb shields, see HandleHit
        PreventHitDefaultEffect(effIndex);
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();

        float absorbDamage = CalculatePct(float(GetHitDamage()), float(GetEffectInfo(EFFECT_2).CalcValue(caster)));
        while (absorbDamage > 0.0f)
        {
            Unit::AuraEffectList const& absorbs = target->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB);
            auto itr = std::ranges::find_if(absorbs, [&](AuraEffect const* absorb)
            {
                return absorb->GetAmount() > 0 && (absorb->GetMiscValue() & GetSpellInfo()->SchoolMask);
            });
            if (itr == absorbs.end())
                break;

            AuraEffect* absorb = *itr;
            float const amount = absorb->GetAmount();
            if (amount > absorbDamage)
                absorb->ChangeAmount(amount - absorbDamage);
            else
                absorb->GetBase()->Remove(AURA_REMOVE_BY_ENEMY_SPELL);

            absorbDamage -= amount;
        }

        if (caster->HasAura(SPELL_WARRIOR_JAVELINEER) && !target->GetCharmerOrOwnerPlayerOrPlayerItself() && !target->HasAura(SPELL_WARRIOR_JAVELINEER_COOLDOWN))
        {
            CastTriggered(caster, target, SPELL_WARRIOR_JAVELINEER_SILENCE, GetSpell());
            CastTriggered(caster, target, SPELL_WARRIOR_JAVELINEER_COOLDOWN, GetSpell());
        }
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_warr_shattering_throw_damage::PreventAbsorbOnlyDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_warr_shattering_throw_damage::HandleHit, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 2565 - Shield Block
class spell_warr_shield_block : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_BLOCK_AURA });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/)
    {
        CastShieldBlock(GetCaster(), GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_shield_block::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 385952 - Shield Charge
class spell_warr_shield_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_CHARGE_EFFECT, SPELL_WARRIOR_SHIELD_BLOCK_AURA });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_SHIELD_CHARGE_EFFECT, true);
        CastShieldBlock(GetCaster(), GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_shield_charge::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 46968 - Shockwave
class spell_warr_shockwave : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SHOCKWAVE_STUN });
    }

    void HandleStun(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_SHOCKWAVE_STUN, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_shockwave::HandleStun, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 444767 - Slayer's Dominance
class spell_warr_slayers_dominance : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 }, { SPELL_WARRIOR_IMMINENT_DEMISE, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_SLAYERS_STRIKE, SPELL_WARRIOR_SUDDEN_DEATH_BUFF, SPELL_WARRIOR_CLEAVE });
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        Unit* target = GetTarget();
        Unit const* victim = eventInfo.GetActionTarget();
        if (!victim || victim == target)
            return false;

        // Cleave can proc from all targets, everything else only from the primary target
        if (!eventInfo.GetSpellInfo() || eventInfo.GetSpellInfo()->Id != SPELL_WARRIOR_CLEAVE)
        {
            Unit const* primaryTarget = eventInfo.GetProcSpell() ? eventInfo.GetProcSpell()->m_targets.GetUnitTarget() : nullptr;
            if (!primaryTarget)
                primaryTarget = GetPrimaryTarget(target);

            if (victim != primaryTarget)
                return false;
        }

        Player const* player = target->ToPlayer();
        bool const isArms = player && player->GetPrimarySpecialization() == ChrSpecialization::WarriorArms;
        return roll_chance(GetEffect(isArms ? EFFECT_1 : EFFECT_0)->GetAmount());
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        CastTriggered(target, eventInfo.GetActionTarget(), SPELL_WARRIOR_SLAYERS_STRIKE);

        if (AuraEffect const* imminentDemise = target->GetAuraEffect(SPELL_WARRIOR_IMMINENT_DEMISE, EFFECT_0))
        {
            if (++_strikes >= imminentDemise->GetAmountAsInt())
            {
                _strikes = 0;
                CastTriggered(target, target, SPELL_WARRIOR_SUDDEN_DEATH_BUFF);
            }
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_slayers_dominance::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_slayers_dominance::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }

    int32 _strikes = 0;
};

// 456270 - Snap Induction
class spell_warr_snap_induction : public AuraScript
{
    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        return spellInfo && (spellInfo->Id == SPELL_WARRIOR_DEMORALIZING_SHOUT || spellInfo->Id == SPELL_WARRIOR_RECKLESSNESS);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_snap_induction::CheckProc);
    }
};

// 1235023 - Spellbreaker
class spell_warr_spellbreaker : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    static void CalculateAbsorb(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1; // never used up
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;
        if (roll_chance(GetEffectInfo(EFFECT_1).CalcValue()))
            absorbAmount = CalculatePct(dmgInfo.GetDamage(), GetEffectInfo(EFFECT_2).CalcValue());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_spellbreaker::CalculateAbsorb, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_warr_spellbreaker::HandleAbsorb, EFFECT_0);
    }
};

// 1280961 - Stance Mastery
class spell_warr_stance_mastery : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_BATTLE_STANCE, EFFECT_3 }, { SPELL_WARRIOR_BERSERKER_STANCE, EFFECT_5 } });
    }

    void RefreshStances(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        if (AuraEffect* battleStance = target->GetAuraEffect(SPELL_WARRIOR_BATTLE_STANCE, EFFECT_3))
            battleStance->RecalculateAmount();

        if (AuraEffect* berserkerStance = target->GetAuraEffect(SPELL_WARRIOR_BERSERKER_STANCE, EFFECT_5))
            berserkerStance->RecalculateAmount();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_warr_stance_mastery::RefreshStances, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_stance_mastery::RefreshStances, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 437152 - Steadfast as the Peaks
class spell_warr_steadfast_as_the_peaks : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_HEAL });
    }

    void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE && aurEff->GetAmount() > 0)
            GetTarget()->CastSpell(GetTarget(), SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_HEAL, MakeTriggeredArgs(nullptr)
                .AddSpellBP0(aurEff->GetAmount()));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_warr_steadfast_as_the_peaks::HandleRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 434970 - Steadfast as the Peaks (attached to 118779 - Victory Rush, 202166 - Impending Victory)
class spell_warr_steadfast_as_the_peaks_heal : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_BUFF, EFFECT_2 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS);
    }

    void SaveOverheal()
    {
        Unit const* target = GetHitUnit();
        _overheal = std::max<int64>(int64(GetHitHeal()) - int64(target->GetMaxHealth() - target->GetHealth()), 0);
    }

    void HandleBuff() const
    {
        SpellEffectValue const healthPct = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_BUFF, GetCastDifficulty())->GetEffect(EFFECT_2).CalcValue();
        GetCaster()->CastSpell(GetCaster(), SPELL_WARRIOR_STEADFAST_AS_THE_PEAKS_BUFF, MakeTriggeredArgs(GetSpell())
            .AddSpellMod(SPELLVALUE_BASE_POINT0, healthPct)
            .AddSpellMod(SPELLVALUE_BASE_POINT1, SpellEffectValue(_overheal)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_warr_steadfast_as_the_peaks_heal::SaveOverheal);
        AfterHit += SpellHitFn(spell_warr_steadfast_as_the_peaks_heal::HandleBuff);
    }

    int64 _overheal = 0;
};

// 107570 - Storm Bolt
class spell_warr_storm_bolt : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_STORM_BOLT_STUN });
    }

    void HandleOnHit(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_STORM_BOLT_STUN, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_storm_bolt::HandleOnHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 107570 - Storm Bolt
class spell_warr_storm_bolts: public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_STORM_BOLTS });
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_WARRIOR_STORM_BOLTS);
    }

    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.clear();

        if (Unit* target = GetExplTargetUnit())
            targets.push_back(target);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_storm_bolts::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 1299025 - Storm of Blood (attached to 199667 - Whirlwind)
class spell_warr_storm_of_blood : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_STORM_OF_BLOOD, SPELL_WARRIOR_REND_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_STORM_OF_BLOOD);
    }

    void HandleRend(SpellEffIndex /*effIndex*/) const
    {
        CastTriggered(GetCaster(), GetHitUnit(), SPELL_WARRIOR_REND_AURA, GetSpell());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_storm_of_blood::HandleRend, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 438597 - Storm Shield (attached to 3411 - Intervene)
class spell_warr_storm_shield : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_STORM_SHIELD, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_STORM_SHIELD_ABSORB });
    }

    void HandleShield(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        if (AuraEffect const* armorMultiplier = caster->GetAuraEffect(SPELL_WARRIOR_STORM_SHIELD, EFFECT_0))
            caster->CastSpell(GetHitUnit(), SPELL_WARRIOR_STORM_SHIELD_ABSORB, MakeTriggeredArgs(GetSpell())
                .AddSpellBP0(armorMultiplier->GetAmount() * caster->GetArmor()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_storm_shield::HandleShield, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 275336 - Storm Surge (attached to 107574 - Avatar)
class spell_warr_storm_surge : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_WARRIOR_STORM_SURGE))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_storm_surge::CalculateAmount, EFFECT_8, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_storm_surge::CalculateAmount, EFFECT_9, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 384041 - Strategist
class spell_warr_strategist : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SHIELD_SLAM, SPELL_WARRIOR_SHIELD_SLAM_MARKER })
            && ValidateSpellEffect({ { SPELL_WARRIOR_DEVASTATOR, EFFECT_1 } });
    }

    bool CheckProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*procEvent*/) const
    {
        return roll_chance(sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_DEVASTATOR, GetCastDifficulty())->GetEffect(EFFECT_1).CalcValue());
    }

    void HandleCooldown(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*procEvent*/) const
    {
        Unit* caster = GetTarget();
        caster->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_SHIELD_SLAM, true);
        caster->CastSpell(caster, SPELL_WARRIOR_SHIELD_SLAM_MARKER, TRIGGERED_IGNORE_CAST_IN_PROGRESS);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_strategist::CheckProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_warr_strategist::HandleCooldown, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 29725 - Sudden Death
class spell_warr_sudden_death : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SUDDEN_DEATH_BUFF });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_WARRIOR_SUDDEN_DEATH_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_sudden_death::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1265359 - Surge of Adrenaline (talent) - attached to 280270 (Always Angry)
class spell_warr_surge_of_adrenaline : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SURGE_OF_ADRENALINE_PROC, SPELL_WARRIOR_SURGE_OF_ADRENALINE_TALENT });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_SURGE_OF_ADRENALINE_TALENT);
    }

    void TriggerBuff() const
    {
        GetCaster()->CastSpell(nullptr, SPELL_WARRIOR_SURGE_OF_ADRENALINE_PROC, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_surge_of_adrenaline::TriggerBuff);
    }
};

// 12328, 18765, 35429 - Sweeping Strikes
class spell_warr_sweeping_strikes : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_1, SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_2 });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        _procTarget = eventInfo.GetActor()->SelectNearbyTarget(eventInfo.GetActionTarget());
        return _procTarget != nullptr;
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        if (DamageInfo* damageInfo = eventInfo.GetDamageInfo())
        {
            SpellInfo const* spellInfo = damageInfo->GetSpellInfo();
            if (spellInfo && (spellInfo->Id == SPELL_WARRIOR_BLADESTORM_PERIODIC_WHIRLWIND || (spellInfo->Id == SPELL_WARRIOR_EXECUTE && !_procTarget->HasAuraState(AURA_STATE_WOUNDED_20_PERCENT))))
            {
                // If triggered by Execute (while target is not under 20% hp) or Bladestorm deals normalized weapon damage
                GetTarget()->CastSpell(_procTarget, SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_2, aurEff);
            }
            else
            {
                CastSpellExtraArgs args(aurEff);
                args.AddSpellMod(SPELLVALUE_BASE_POINT0, damageInfo->GetDamage());
                GetTarget()->CastSpell(_procTarget, SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK_1, args);
            }
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_sweeping_strikes::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_sweeping_strikes::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

    Unit* _procTarget = nullptr;
};

// 260708 - Sweeping Strikes
class spell_warr_sweeping_strikes_aura_stacks : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_3 } });
    }

    void SetStacks() const
    {
        // Broad Strokes grants its own number of stacks
        int32 stacks = GetEffectInfo(EFFECT_3).CalcValueAsInt(GetCaster());
        if (int32 const* grantedStacks = std::any_cast<int32>(&GetSpell()->m_customArg))
            stacks = *grantedStacks;

        GetSpell()->SetSpellValue({ SPELLVALUE_AURA_STACK, stacks });
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_sweeping_strikes_aura_stacks::SetStacks);
    }
};

/**
 * 260708 - Sweeping Strikes, attached to the following spells:
 *
 * 772 - Rend
 * 1464 - Slam
 * 1715 - Hamstring
 * 7384 - Overpower
 * 12294 - Mortal Strike
 * 34428 - Victory Rush
 * 202168 - Impending Victory
 * 260798 - Execute
 * 440884 - Demolish
 * 440886 - Demolish
 * 1269383 - Heroic Strike
 */
class spell_warr_sweeping_strikes_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_SWEEPING_STRIKES, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_COLLATERAL_DAMAGE, SPELL_WARRIOR_COLLATERAL_DAMAGE_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_SWEEPING_STRIKES, EFFECT_1);
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (GetUnitTargetIndexForEffect(victim->GetGUID(), spellEffectInfo.EffectIndex) == 0)
            return;

        if (AuraEffect const* secondaryDamage = GetCaster()->GetAuraEffect(SPELL_WARRIOR_SWEEPING_STRIKES, EFFECT_1))
            ApplyPct(pctMod, secondaryDamage->GetAmount());
    }

    void HandleCollateralDamage(SpellEffIndex effIndex) const
    {
        if (GetUnitTargetIndexForEffect(GetHitUnit()->GetGUID(), effIndex) != 1)
            return;

        Unit* caster = GetCaster();
        if (caster->HasAura(SPELL_WARRIOR_COLLATERAL_DAMAGE))
            CastTriggered(caster, caster, SPELL_WARRIOR_COLLATERAL_DAMAGE_BUFF, GetSpell());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_sweeping_strikes_damage::CalculateDamage);
        OnEffectHitTarget += SpellEffectFn(spell_warr_sweeping_strikes_damage::HandleCollateralDamage, EFFECT_FIRST_FOUND, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 184783 - Tactician
class spell_warr_tactician : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_OVERPOWER, SPELL_WARRIOR_TACTICIAN_ACTION_BUTTON_GLOW })
            && sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_OVERPOWER, DIFFICULTY_NONE)->ChargeCategoryId;
    }

    static bool CheckEffectProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        SpellInfo const* procSpell = eventInfo.GetSpellInfo();
        if (!procSpell || spell_warr_fervor_of_battle::IsFreeSlam(eventInfo.GetProcSpell()))
            return false;

        if (!procSpell->CalcPowerCost(POWER_RAGE, false, eventInfo.GetActor(), SpellSchoolMask(procSpell->SchoolMask)))
            return false;

        SpellEffectValue chance = aurEff->GetAmount();
        if ((procSpell->Id == SPELL_WARRIOR_SLAM || procSpell->Id == SPELL_WARRIOR_HEROIC_STRIKE) && eventInfo.GetActor()->HasAura(SPELL_WARRIOR_BRUTE_FORCE))
            chance += 10; // only in the tooltip

        return roll_chance(chance);
    }

    static void HandleProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        Unit* caster = eventInfo.GetActor();
        if (caster->HasAura(SPELL_WARRIOR_OPPORTUNIST))
            CastTriggered(caster, caster, SPELL_WARRIOR_OPPORTUNIST_BUFF, eventInfo.GetProcSpell());

        SpellInfo const* overpowerInfo = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_OVERPOWER, DIFFICULTY_NONE);
        caster->GetSpellHistory()->RestoreCharge(overpowerInfo->ChargeCategoryId);
        caster->CastSpell(caster, SPELL_WARRIOR_TACTICIAN_ACTION_BUTTON_GLOW, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell(),
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_tactician::CheckEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        OnEffectProc += AuraEffectProcFn(spell_warr_tactician::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 388933 - Tenderize
class spell_warr_tenderize : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_ENRAGE, SPELL_WARRIOR_SLAUGHTERING_STRIKES_BUFF, SPELL_WARRIOR_SLAUGHTERING_STRIKES });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        GetTarget()->CastSpell(nullptr, SPELL_WARRIOR_ENRAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* target = GetTarget();
        if (!target->HasAura(SPELL_WARRIOR_SLAUGHTERING_STRIKES))
            return;

        target->CastSpell(nullptr, SPELL_WARRIOR_SLAUGHTERING_STRIKES_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell(),
            .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, aurEff->GetAmountAsInt() } }
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_warr_tenderize::HandleProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_tenderize::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 435607 - Thunder Blast
class spell_warr_thunder_blast : public SpellScript
{
    // the damage and Rage bonus of Thunder Blast is not used by Fury
    void PreventDefaultTargetObject(WorldObject*& target) const
    {
        if (Player const* player = GetCaster()->ToPlayer(); !player || player->GetPrimarySpecialization() == ChrSpecialization::WarriorFury)
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_thunder_blast::PreventDefaultTargetObject, EFFECT_1, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_warr_thunder_blast::PreventDefaultTargetObject, EFFECT_2, TARGET_UNIT_CASTER);
    }
};

class spell_warr_thunder_blast_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_THUNDER_BLAST });
    }

    static bool CheckProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/)
    {
        return roll_chance(aurEff->GetAmount());
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(nullptr, SPELL_WARRIOR_THUNDER_BLAST, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
        });
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_warr_thunder_blast_aura::CheckProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_warr_thunder_blast_aura::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 6343 - Thunder Clap
// 435222 - Thunder Blast
class spell_warr_thunder_clap : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_THUNDER_CLAP_SLOW });
    }

    void HandleSlow(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_THUNDER_CLAP_SLOW, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_thunder_clap::HandleSlow, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 384277 - Blood and Thunder, 1299025 - Storm of Blood (attached to 6343 - Thunder Clap, 435222 - Thunder Blast)
class spell_warr_thunder_clap_rend : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_BLOOD_AND_THUNDER, SPELL_WARRIOR_STORM_OF_BLOOD, SPELL_WARRIOR_CRASHING_THUNDER, SPELL_WARRIOR_REND_AURA });
    }

    bool Load() override
    {
        Unit const* caster = GetCaster();
        return caster->HasAura(SPELL_WARRIOR_BLOOD_AND_THUNDER)
            || (caster->HasAura(SPELL_WARRIOR_STORM_OF_BLOOD) && caster->HasAura(SPELL_WARRIOR_CRASHING_THUNDER));
    }

    void HandleRend(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_REND_AURA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warr_thunder_clap_rend::HandleRend, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 385840 - Thunderlord (attached to 6343 - Thunder Clap, 435222 - Thunder Blast)
class spell_warr_thunderlord : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_THUNDERLORD, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_WARRIOR_DEMORALIZING_SHOUT });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_WARRIOR_THUNDERLORD, EFFECT_1);
    }

    void HandleCooldown() const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_WARRIOR_THUNDERLORD);
        if (!talent)
            return;

        int64 const targets = std::min<int64>(GetUnitTargetCountForEffect(EFFECT_0), talent->GetEffect(EFFECT_1)->GetAmountAsInt());
        if (targets > 0)
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_WARRIOR_DEMORALIZING_SHOUT, -Milliseconds(targets * talent->GetEffect(EFFECT_0)->GetAmountAsInt()));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_thunderlord::HandleCooldown);
    }
};

// 394329 - Titanic Rage
class spell_warr_titanic_rage : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_WHIRLWIND_CLEAVE_AURA });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        Player* target = GetTarget()->ToPlayer();
        if (!target)
            return;

        target->CastSpell(nullptr, SPELL_WARRIOR_ENRAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });

        ApplyWhirlwindCleaveAura(target, GetCastDifficulty(), nullptr);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_warr_titanic_rage::HandleProc);
    }
};

// 385888 - Tough as Nails
class spell_warr_tough_as_nails : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_TOUGH_AS_NAILS_DAMAGE });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        CastTriggered(GetTarget(), eventInfo.GetActor(), SPELL_WARRIOR_TOUGH_AS_NAILS_DAMAGE);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_tough_as_nails::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 215538 - Trauma
class spell_warr_trauma : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_TRAUMA_EFFECT, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_TRAUMA_EFFECT, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        //Get 25% of damage from the spell casted (Slam & Whirlwind) plus Remaining Damage from Aura
        SpellEffectValue damage = CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount()) / sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_TRAUMA_EFFECT, GetCastDifficulty())->GetEffect(EFFECT_0).GetPeriodicTickCount();
        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, damage);
        GetCaster()->CastSpell(target, SPELL_WARRIOR_TRAUMA_EFFECT, args);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_trauma::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 28845 - Cheat Death
class spell_warr_t3_prot_8p_bonus : public AuraScript
{
    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (eventInfo.GetActionTarget()->HealthBelowPct(20))
            return true;

        DamageInfo* damageInfo = eventInfo.GetDamageInfo();
        if (damageInfo && damageInfo->GetDamage())
            if (GetTarget()->HealthBelowPctDamaged(20, damageInfo->GetDamage()))
                return true;

        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_t3_prot_8p_bonus::CheckProc);
    }
};

// 389603 - Unbridled Ferocity
class spell_warr_unbridled_ferocity : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RECKLESSNESS })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && spellInfo->GetEffect(EFFECT_0).IsAura(SPELL_AURA_DUMMY)
            && spellInfo->GetEffect(EFFECT_1).IsAura(SPELL_AURA_DUMMY);
    }

    void HandleProc(ProcEventInfo& /*eventInfo*/) const
    {
        int32 durationMs = GetEffect(EFFECT_1)->GetAmountAsInt();

        GetTarget()->CastSpell(nullptr, SPELL_WARRIOR_RECKLESSNESS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD,
            .SpellValueOverrides = { { SPELLVALUE_DURATION, durationMs } }
        });
    }

    bool CheckProc(ProcEventInfo& /*eventInfo*/) const
    {
        return roll_chance(GetEffect(EFFECT_0)->GetAmount());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_unbridled_ferocity::CheckProc);
        OnProc += AuraProcFn(spell_warr_unbridled_ferocity::HandleProc);
    }
};

// 440993 - Veteran Vitality
class spell_warr_veteran_vitality : public AuraScript
{
    bool CheckProc(ProcEventInfo const& /*eventInfo*/) const
    {
        return GetTarget()->IsAlive() && GetTarget()->HealthBelowPct(GetEffect(EFFECT_0)->GetAmount());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_veteran_vitality::CheckProc);
    }
};

// 383885 - Vicious Contempt (attached to 23881 - Bloodthirst)
// 383885 - Vicious Contempt (attached to 335096 - Bloodbath)
class spell_warr_vicious_contempt : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_WARRIOR_VICIOUS_CONTEMPT, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_WARRIOR_VICIOUS_CONTEMPT);
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (!victim->HasAuraState(AURA_STATE_WOUNDED_35_PERCENT))
            return;

        if (AuraEffect const* aurEff = GetCaster()->GetAuraEffect(SPELL_WARRIOR_VICIOUS_CONTEMPT, EFFECT_0))
            AddPct(pctMod, aurEff->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_warr_vicious_contempt::CalculateDamage);
    }
};

// 32215 - Victorious State
class spell_warr_victorious_state : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_IMPENDING_VICTORY });
    }

    void HandleOnProc(AuraEffect* /*aurEff*/, ProcEventInfo& procInfo)
    {
        if (procInfo.GetActor()->GetTypeId() == TYPEID_PLAYER && procInfo.GetActor()->ToPlayer()->GetPrimarySpecialization() == ChrSpecialization::WarriorFury)
            PreventDefaultAction();

        procInfo.GetActor()->GetSpellHistory()->ResetCooldown(SPELL_WARRIOR_IMPENDING_VICTORY, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_victorious_state::HandleOnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 34428 - Victory Rush
class spell_warr_victory_rush : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_WARRIOR_VICTORIOUS,
            SPELL_WARRIOR_VICTORY_RUSH_HEAL
        });
    }

    void HandleHeal()
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_WARRIOR_VICTORY_RUSH_HEAL, true);
        caster->RemoveAurasDueToSpell(SPELL_WARRIOR_VICTORIOUS);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_warr_victory_rush::HandleHeal);
    }
};

// 386477 - Violent Outburst
class spell_warr_violent_outburst : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_SEEING_RED, SPELL_WARRIOR_VIOLENT_OUTBURST_BUFF });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        Spell const* procSpell = eventInfo.GetProcSpell();
        return procSpell && procSpell->GetPowerTypeCostAmount(POWER_RAGE).value_or(0) > 0;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        Unit* target = GetTarget();
        int32 const threshold = aurEff->GetAmountAsInt();
        if (threshold <= 0)
            return;

        _rageSpent += *eventInfo.GetProcSpell()->GetPowerTypeCostAmount(POWER_RAGE) / 10; // power costs are 10x the displayed value
        if (_rageSpent >= threshold)
        {
            _rageSpent -= threshold;
            target->RemoveAurasDueToSpell(SPELL_WARRIOR_SEEING_RED);
            target->CastSpell(target, SPELL_WARRIOR_VIOLENT_OUTBURST_BUFF, MakeTriggeredArgs(nullptr));
        }

        // Seeing Red shows the progress in percent
        int32 const progress = std::clamp(_rageSpent * 100 / threshold, 0, 99);
        if (!progress)
            return;

        if (Aura* seeingRed = target->GetAura(SPELL_WARRIOR_SEEING_RED))
        {
            seeingRed->SetStackAmount(progress);
            seeingRed->RefreshDuration();
        }
        else
            target->CastSpell(target, SPELL_WARRIOR_SEEING_RED, MakeTriggeredArgs(nullptr).AddSpellMod(SPELLVALUE_AURA_STACK, progress));
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_warr_violent_outburst::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_warr_violent_outburst::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

    int32 _rageSpent = 0;
};

// 386478 - Violent Outburst (attached to 23922 - Shield Slam)
class spell_warr_violent_outburst_shield_slam : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_VIOLENT_OUTBURST_BUFF, SPELL_WARRIOR_IGNORE_PAIN });
    }

    void CheckBuff()
    {
        _hasBuff = GetCaster()->HasAura(SPELL_WARRIOR_VIOLENT_OUTBURST_BUFF);
    }

    void HandleIgnorePain() const
    {
        if (_hasBuff)
            CastTriggered(GetCaster(), GetCaster(), SPELL_WARRIOR_IGNORE_PAIN, GetSpell());
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_warr_violent_outburst_shield_slam::CheckBuff);
        AfterCast += SpellCastFn(spell_warr_violent_outburst_shield_slam::HandleIgnorePain);
    }

    bool _hasBuff = false;
};

// 262231 - War Machine
class spell_warr_war_machine : public AuraScript
{
    template <ChrSpecialization Spec>
    void CalculateRage(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* owner = GetUnitOwner()->ToPlayer();
        if (!owner || owner->GetPrimarySpecialization() != Spec)
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_war_machine::CalculateRage<ChrSpecialization::WarriorArms>, EFFECT_1, SPELL_AURA_ANY);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_war_machine::CalculateRage<ChrSpecialization::WarriorFury>, EFFECT_2, SPELL_AURA_ANY);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_war_machine::CalculateRage<ChrSpecialization::WarriorProtection>, EFFECT_3, SPELL_AURA_ANY);
    }
};

// 21977 - Warrior's Wrath
class spell_warr_warriors_wrath : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_WARRIORS_WRATH });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_WARRIOR_WARRIORS_WRATH, true);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_warr_warriors_wrath::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1235113 - Whirling Blade
class spell_warr_whirling_blade : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WARRIOR_RAVAGER_DAMAGE })
            && ValidateSpellEffect({ { SPELL_WARRIOR_RAVAGER, EFFECT_1 } });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* caster = GetTarget();
        int32 const period = sSpellMgr->AssertSpellInfo(SPELL_WARRIOR_RAVAGER, GetCastDifficulty())->GetEffect(EFFECT_1).ApplyAuraPeriod;
        if (period <= 0)
            return;

        WhirlingBladeCast const whirlingBlade{ .Duration = aurEff->GetAmountAsInt() };

        CastSpellExtraArgs args = MakeTriggeredArgs(nullptr);
        args.SetCustomArg(whirlingBlade);
        caster->CastSpell(eventInfo.GetActionTarget(), SPELL_WARRIOR_RAVAGER, args);

        for (int32 delay = period; delay <= whirlingBlade.Duration; delay += period)
        {
            caster->m_Events.AddEventAtOffset([caster, whirlingBlade, enemyGuid = eventInfo.GetActionTarget()->GetGUID(), position = eventInfo.GetActionTarget()->GetPosition()]
            {
                Unit const* enemy = ObjectAccessor::GetUnit(*caster, enemyGuid);
                RavagerStrike(caster, enemy ? enemy->GetPosition() : position, whirlingBlade);
            }, Milliseconds(delay));
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_warr_whirling_blade::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 447513 - Wrecked
class spell_warr_wrecked : public AuraScript
{
    static void CalculateDamageMods(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount /= 10.0; // see tooltip
    }

    static void CalculateCritDamage(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = 0; // not mentioned by any current talent
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_wrecked::CalculateDamageMods, EFFECT_0, SPELL_AURA_ANY);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_wrecked::CalculateDamageMods, EFFECT_1, SPELL_AURA_ANY);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_wrecked::CalculateCritDamage, EFFECT_2, SPELL_AURA_ANY);
    }
};

void AddSC_warrior_spell_scripts()
{
    RegisterAreaTriggerAI(at_warr_champions_spear);
    RegisterSpellScript(spell_warr_anger_management_proc);
    RegisterSpellScript(spell_warr_armored_to_the_teeth);
    RegisterSpellScript(spell_warr_arms_12_1_class_set_2pc);
    RegisterSpellScript(spell_warr_arms_12_1_class_set_4pc);
    RegisterSpellScript(spell_warr_ashen_juggernaut);
    RegisterSpellScript(spell_warr_avatar);
    RegisterSpellScript(spell_warr_avatar_of_the_storm);
    RegisterSpellScript(spell_warr_battle_scarred_veteran);
    RegisterSpellScript(spell_warr_battle_shout);
    RegisterSpellScript(spell_warr_battle_stance);
    RegisterSpellScript(spell_warr_battlelord);
    RegisterSpellScript(spell_warr_berserker_stance);
    RegisterSpellScript(spell_warr_bladestorm);
    RegisterSpellScript(spell_warr_bloodbath);
    RegisterSpellScript(spell_warr_bloodletting);
    RegisterSpellScript(spell_warr_bloodsurge);
    RegisterSpellScript(spell_warr_bloodthirst);
    RegisterSpellScript(spell_warr_bloodthirst_enrage);
    RegisterSpellScript(spell_warr_boneshaker);
    RegisterSpellScript(spell_warr_brutal_finish);
    RegisterSpellScript(spell_warr_brutal_vitality);
    RegisterSpellScript(spell_warr_burst_of_power);
    RegisterSpellScript(spell_warr_burst_of_power_buff);
    RegisterSpellScript(spell_warr_capacitance);
    RegisterSpellScript(spell_warr_carving_blades);
    RegisterSpellScript(spell_warr_champions_leap);
    RegisterSpellScript(spell_warr_charge);
    RegisterSpellScript(spell_warr_charge_drop_fire_periodic);
    RegisterSpellScript(spell_warr_charge_effect);
    RegisterSpellScript(spell_warr_charge_slayer);
    RegisterSpellScript(spell_warr_cleave_rend);
    RegisterSpellScript(spell_warr_cold_steel_hot_blood_bloodthirst);
    RegisterSpellScript(spell_warr_collateral_damage_whirlwind);
    RegisterSpellScript(spell_warr_colossal_might);
    RegisterSpellScript(spell_warr_colossal_might_buff);
    RegisterSpellScript(spell_warr_colossus_smash);
    RegisterSpellScript(spell_warr_concussive_slam);
    RegisterSpellScript(spell_warr_crashing_thunder);
    RegisterSpellScript(spell_warr_crashing_thunder_talent);
    RegisterSpellScript(spell_warr_critical_thinking);
    RegisterSpellScript(spell_warr_crushing_combo);
    RegisterSpellScript(spell_warr_culling_cyclone);
    RegisterSpellScript(spell_warr_deep_wounds_crit);
    RegisterSpellScript(spell_warr_defensive_stance);
    RegisterSpellScript(spell_warr_deft_experience);
    RegisterSpellScript(spell_warr_demolish);
    RegisterSpellScript(spell_warr_demolish_damage);
    RegisterSpellScript(spell_warr_devastating_focus);
    RegisterSpellScript(spell_warr_devastator);
    RegisterSpellScript(spell_warr_dreadnaught);
    RegisterSpellScript(spell_warr_dreadnaught_damage);
    RegisterSpellScript(spell_warr_earthquaker);
    RegisterSpellScript(spell_warr_enrage_proc);
    RegisterSpellScript(spell_warr_execute);
    RegisterSpellScript(spell_warr_execute_damage);
    RegisterSpellScript(spell_warr_execute_death_drive);
    RegisterSpellScript(spell_warr_execute_refund_rage);
    RegisterSpellScript(spell_warr_execute_sudden_death);
    RegisterSpellScript(spell_warr_executioner);
    RegisterSpellScript(spell_warr_fatality);
    RegisterSpellScript(spell_warr_fatality_damage);
    RegisterSpellScript(spell_warr_fearless);
    RegisterSpellScript(spell_warr_fervor_of_battle);
    RegisterSpellScript(spell_warr_fervor_of_battle_slam);
    RegisterSpellScript(spell_warr_fierce_followthrough);
    RegisterSpellScript(spell_warr_frenzied_enrage);
    RegisterSpellScript(spell_warr_frothing_berserker);
    RegisterSpellScript(spell_warr_fueled_by_violence);
    RegisterSpellScript(spell_warr_fury_12_1_class_set_2pc);
    RegisterSpellScript(spell_warr_fury_12_1_class_set_4pc);
    RegisterSpellScript(spell_warr_ground_current);
    RegisterSpellScript(spell_warr_hack_and_slash);
    RegisterSpellScript(spell_warr_heavy_handed);
    RegisterSpellScript(spell_warr_heavy_repercussions);
    RegisterSpellScript(spell_warr_heroic_leap);
    RegisterSpellScript(spell_warr_heroic_leap_damage);
    RegisterSpellScript(spell_warr_heroic_strike);
    RegisterSpellScript(spell_warr_ignore_pain);
    RegisterSpellScript(spell_warr_impending_victory);
    RegisterSpellScript(spell_warr_impenetrable_wall);
    RegisterSpellScript(spell_warr_improved_whirlwind);
    RegisterSpellScript(spell_warr_improved_whirlwind_cleave);
    RegisterSpellScript(spell_warr_indomitable);
    RegisterSpellScript(spell_warr_interpose);
    RegisterSpellScript(spell_warr_intervene);
    RegisterSpellScript(spell_warr_intervene_charge);
    RegisterSpellScript(spell_warr_intimidating_shout);
    RegisterSpellScript(spell_warr_intimidating_shout_menace_knock_back);
    RegisterSpellScript(spell_warr_into_the_fray);
    RegisterSpellScript(spell_warr_invigorating_fury);
    RegisterSpellScript(spell_warr_item_t10_prot_4p_bonus);
    RegisterSpellScript(spell_warr_keep_your_feet_on_the_ground);
    RegisterSpellScript(spell_warr_kill_or_be_killed);
    RegisterSpellScript(spell_warr_kill_or_be_killed_target);
    RegisterSpellScript(spell_warr_kill_or_be_killed_warrior);
    RegisterSpellScript(spell_warr_lightning_strike);
    RegisterSpellScript(spell_warr_lightning_strikes);
    RegisterSpellScript(spell_warr_mass_execution);
    RegisterSpellScript(spell_warr_master_of_warfare);
    RegisterSpellScript(spell_warr_master_of_warfare_buff);
    RegisterSpellScript(spell_warr_meat_cleaver_damage_bonus);
    RegisterSpellScript(spell_warr_meat_cleaver_damage_bonus_thunder_clap);
    RegisterSpellScript(spell_warr_mortal_strike);
    RegisterSpellScript(spell_warr_odyns_fury);
    RegisterSpellScript(spell_warr_one_against_many);
    RegisterSpellScript(spell_warr_overpowering_finish);
    RegisterSpellScript(spell_warr_overwhelmed);
    RegisterSpellScript(spell_warr_pain_and_gain_heal);
    RegisterSpellScript(spell_warr_phalanx);
    RegisterSpellScript(spell_warr_phalanx_wave);
    RegisterSpellScript(spell_warr_powerful_enrage);
    RegisterSpellScript(spell_warr_protection_12_1_class_set_ravager);
    RegisterSpellScript(spell_warr_protection_12_1_class_set_revenge);
    RegisterSpellScript(spell_warr_protection_12_1_class_set_shield_slam);
    RegisterSpellScript(spell_warr_raging_blow_consume_buffs);
    RegisterSpellScript(spell_warr_raging_blow_cooldown_reset);
    RegisterSpellScript(spell_warr_rallying_cry);
    RegisterSpellScript(spell_warr_rampaging_ruin);
    RegisterSpellAndAuraScriptPair(spell_warr_ravager, spell_warr_ravager_aura);
    RegisterSpellScript(spell_warr_ravager_damage);
    RegisterSpellScript(spell_warr_reap_the_storm);
    RegisterSpellAndAuraScriptPair(spell_warr_recklessness, spell_warr_recklessness_aura);
    RegisterSpellScript(spell_warr_rend);
    RegisterSpellScript(spell_warr_revenge_trigger);
    RegisterSpellScript(spell_warr_rumbling_earth);
    RegisterSpellScript(spell_warr_second_wind);
    RegisterSpellScript(spell_warr_second_wind_low_health);
    RegisterSpellScript(spell_warr_shattering_throw_damage);
    RegisterSpellScript(spell_warr_shield_block);
    RegisterSpellScript(spell_warr_shield_charge);
    RegisterSpellScript(spell_warr_shockwave);
    RegisterSpellScript(spell_warr_slayers_dominance);
    RegisterSpellScript(spell_warr_snap_induction);
    RegisterSpellScript(spell_warr_spellbreaker);
    RegisterSpellScript(spell_warr_stance_mastery);
    RegisterSpellScript(spell_warr_steadfast_as_the_peaks);
    RegisterSpellScript(spell_warr_steadfast_as_the_peaks_heal);
    RegisterSpellScript(spell_warr_storm_bolt);
    RegisterSpellScript(spell_warr_storm_bolts);
    RegisterSpellScript(spell_warr_storm_of_blood);
    RegisterSpellScript(spell_warr_storm_shield);
    RegisterSpellScript(spell_warr_storm_surge);
    RegisterSpellScript(spell_warr_strategist);
    RegisterSpellScript(spell_warr_sudden_death);
    RegisterSpellScript(spell_warr_surge_of_adrenaline);
    RegisterSpellScript(spell_warr_sweeping_strikes);
    RegisterSpellScript(spell_warr_sweeping_strikes_aura_stacks);
    RegisterSpellScript(spell_warr_sweeping_strikes_damage);
    RegisterSpellScript(spell_warr_t3_prot_8p_bonus);
    RegisterSpellScript(spell_warr_tactician);
    RegisterSpellScript(spell_warr_tenderize);
    RegisterSpellAndAuraScriptPair(spell_warr_thunder_blast, spell_warr_thunder_blast_aura);
    RegisterSpellScript(spell_warr_thunder_clap);
    RegisterSpellScript(spell_warr_thunder_clap_rend);
    RegisterSpellScript(spell_warr_thunderlord);
    RegisterSpellScript(spell_warr_titanic_rage);
    RegisterSpellScript(spell_warr_tough_as_nails);
    RegisterSpellScript(spell_warr_trauma);
    RegisterSpellScript(spell_warr_unbridled_ferocity);
    RegisterSpellScript(spell_warr_veteran_vitality);
    RegisterSpellScript(spell_warr_vicious_contempt);
    RegisterSpellScript(spell_warr_victorious_state);
    RegisterSpellScript(spell_warr_victory_rush);
    RegisterSpellScript(spell_warr_violent_outburst);
    RegisterSpellScript(spell_warr_violent_outburst_shield_slam);
    RegisterSpellScript(spell_warr_war_machine);
    RegisterSpellScript(spell_warr_warriors_wrath);
    RegisterSpellScript(spell_warr_whirling_blade);
    RegisterSpellScript(spell_warr_wrecked);
}
