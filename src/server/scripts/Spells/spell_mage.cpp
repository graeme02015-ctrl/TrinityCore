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
 * Scripts for spells with SPELLFAMILY_MAGE and SPELLFAMILY_GENERIC spells used by mage players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_mage_".
 */

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "CellImpl.h"
#include "CombatManager.h"
#include "Containers.h"
#include "DB2Stores.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <any>
#include <array>
#include <cmath>

enum MageSpells
{
    SPELL_MAGE_AEGWYNNS_TECHNIQUE            = 1243507,
    SPELL_MAGE_AETHER_ATTUNEMENT             = 1243307,
    SPELL_MAGE_ALTER_TIME                    = 342245,
    SPELL_MAGE_ALTER_TIME_AURA               = 110909,
    SPELL_MAGE_ALTER_TIME_VISUAL             = 347402,
    SPELL_MAGE_AMPLIFIED_REFRACTION          = 1309793,
    SPELL_MAGE_ARCANE_121_CLASS_SET_4PC      = 1296582,
    SPELL_MAGE_ARCANE_ALTER_TIME_AURA        = 342246,
    SPELL_MAGE_ARCANE_ASSAULT                = 225119,
    SPELL_MAGE_ARCANE_BARRAGE                = 44425,
    SPELL_MAGE_ARCANE_BARRAGE_ENERGIZE       = 321529,
    SPELL_MAGE_ARCANE_CHARGE                 = 36032,
    SPELL_MAGE_ARCANE_ECHO                   = 342232,
    SPELL_MAGE_ARCANE_ECHO_TALENT            = 342231,
    SPELL_MAGE_ARCANE_FAMILIAR               = 210126,
    SPELL_MAGE_ARCANE_FAMILIAR_TALENT        = 205022,
    SPELL_MAGE_ARCANE_MISSILES               = 5143,
    SPELL_MAGE_ARCANE_MISSILES_DAMAGE        = 7268,
    SPELL_MAGE_ARCANE_ORB                    = 153626,
    SPELL_MAGE_ARCANE_ORB_DAMAGE             = 153640,
    SPELL_MAGE_ARCANE_INTELLECT              = 1459,
    SPELL_MAGE_ARCANE_PHOENIX                = 448659,
    SPELL_MAGE_ARCANE_PULSE_ECHO             = 1243460,
    SPELL_MAGE_ARCANE_PULSE_ENERGIZE         = 1295977,
    SPELL_MAGE_ARCANE_SALVO                  = 1242974,
    SPELL_MAGE_ARCANE_SALVO_TALENT           = 384452,
    SPELL_MAGE_ARCANE_SOUL                   = 451038,
    SPELL_MAGE_ARCANE_SOUL_ENERGIZE          = 453413,
    SPELL_MAGE_ARCANE_SPLINTER               = 443763,
    SPELL_MAGE_ARCANE_SURGE_BUFF             = 365362,
    SPELL_MAGE_ARCANE_SURGE_ENERGIZE         = 365265,
    SPELL_MAGE_ASHES_OF_INSPIRATION          = 1260272,
    SPELL_MAGE_ATTUNED_FAMILIAR              = 1261106,
    SPELL_MAGE_AUGURY_ABOUNDS                = 1280165,
    SPELL_MAGE_BARRIER_DIFFUSION             = 455428,
    SPELL_MAGE_BLAST_RADIUS                  = 1248016,
    SPELL_MAGE_BLAST_WAVE                    = 157981,
    SPELL_MAGE_BLAZING_BARRIER               = 235313,
    SPELL_MAGE_BLAZING_BARRIER_TRIGGER       = 235314,
    SPELL_MAGE_BLINK                         = 1953,
    SPELL_MAGE_BLIZZARD_DAMAGE               = 190357,
    SPELL_MAGE_BLIZZARD_SLOW                 = 12486,
    SPELL_MAGE_BRAINSTORM_BUFF               = 461531,
    SPELL_MAGE_BRAINSTORM_TALENT             = 461261,
    SPELL_MAGE_BRAIN_FREEZE                  = 190446,
    SPELL_MAGE_BRAIN_FREEZE_TALENT           = 190447,
    SPELL_MAGE_BURNOUT                       = 1271177,
    SPELL_MAGE_BURNOUT_DAMAGE                = 1271335,
    SPELL_MAGE_BURN_IT_ALL                   = 1254512,
    SPELL_MAGE_CAUTERIZED                    = 87024,
    SPELL_MAGE_CAUTERIZE_DOT                 = 87023,
    SPELL_MAGE_CHARGED_MISSILES              = 461251,
    SPELL_MAGE_CHILLED                       = 205708,
    SPELL_MAGE_CINDERSTORM                   = 1254024,
    SPELL_MAGE_CINDERSTORM_TALENT            = 1254865,
    SPELL_MAGE_CLEARCASTING                  = 79684,
    SPELL_MAGE_CLEARCASTING_BUFF             = 263725,
    SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS      = 449382,
    SPELL_MAGE_COMBUSTION                    = 190319,
    SPELL_MAGE_COMET_STORM_DAMAGE            = 153596,
    SPELL_MAGE_COMET_STORM_OVERRIDE          = 1247778,
    SPELL_MAGE_COMET_STORM_VISUAL            = 228601,
    SPELL_MAGE_CONE_OF_COLD                  = 120,
    SPELL_MAGE_CONE_OF_COLD_SLOW             = 212792,
    SPELL_MAGE_CONE_OF_FROST                 = 1247090,
    SPELL_MAGE_CONJURE_REFRESHMENT           = 116136,
    SPELL_MAGE_CONJURE_REFRESHMENT_TABLE     = 167145,
    SPELL_MAGE_CONTROLLED_DESTRUCTION        = 453268,
    SPELL_MAGE_CONTROLLED_DESTRUCTION_TALENT = 383669,
    SPELL_MAGE_CONTROLLED_INSTINCTS_ARCANE   = 444720,
    SPELL_MAGE_CONTROLLED_INSTINCTS_FROST    = 444487,
    SPELL_MAGE_CONTROLLED_INSTINCTS_TALENT   = 444483,
    SPELL_MAGE_CRYSTALLINE_REFRACTION        = 1247544,
    SPELL_MAGE_CUMULATIVE_POWER              = 1296930,
    SPELL_MAGE_DEEP_IMPACT                   = 1254857,
    SPELL_MAGE_DRAGONHAWK_FORM               = 32818,
    SPELL_MAGE_DUALCASTING_ADEPT             = 1248014,
    SPELL_MAGE_DUALITY                       = 1262843,
    SPELL_MAGE_DUALITY_GLACIAL_SPIKE         = 1236209,
    SPELL_MAGE_DUALITY_GLACIAL_SPIKE_DAMAGE  = 1236211,
    SPELL_MAGE_DUALITY_PYROBLAST             = 1262863,
    SPELL_MAGE_ELEMENTAL_AFFINITY            = 431067,
    SPELL_MAGE_ELEMENTAL_CONDUIT             = 1262845,
    SPELL_MAGE_ENERGIZED_BARRIERS            = 386828,
    SPELL_MAGE_ENERGIZED_FAMILIAR            = 452997,
    SPELL_MAGE_ENERGIZED_FAMILIAR_ENERGIZE   = 454020,
    SPELL_MAGE_ENLIGHTENED_AURA              = 1217242,
    SPELL_MAGE_ETHEREAL_BLINK                = 410939,
    SPELL_MAGE_EVERLASTING_FROST             = 385167,
    SPELL_MAGE_EVERWARM_SOCKS                = 320913,
    SPELL_MAGE_EXPANDED_MIND                 = 1243557,
    SPELL_MAGE_EXPLOSIVE_POTENTIAL           = 1246032,
    SPELL_MAGE_EXPLOSIVE_POTENTIAL_TALENT    = 1246030,
    SPELL_MAGE_FEVERED_INCANTATION_BUFF      = 383811,
    SPELL_MAGE_FIERY_RUSH                    = 383637,
    SPELL_MAGE_FIERY_RUSH_TALENT             = 383634,
    SPELL_MAGE_FINGERS_OF_FROST              = 44544,
    SPELL_MAGE_FINGERS_OF_FROST_TALENT       = 112965,
    SPELL_MAGE_FIREBALL                      = 133,
    SPELL_MAGE_FIRED_UP_1                    = 1257343,
    SPELL_MAGE_FIRED_UP_BUFF                 = 1257350,
    SPELL_MAGE_FIRESTARTER                   = 205026,
    SPELL_MAGE_FIRES_IRE                     = 450831,
    SPELL_MAGE_FIRE_121_CLASS_SET_2PC        = 1296583,
    SPELL_MAGE_FIRE_BLAST                    = 108853,
    SPELL_MAGE_FLAMESTRIKE                   = 2120,
    SPELL_MAGE_FLAMESTRIKE_TARGETED          = 1254851,
    SPELL_MAGE_FLAME_AND_FROST               = 431112,
    SPELL_MAGE_FLAME_PATCH_AREATRIGGER       = 205470,
    SPELL_MAGE_FLAME_PATCH_DAMAGE            = 205472,
    SPELL_MAGE_FLAME_PATCH_TALENT            = 205037,
    SPELL_MAGE_FLASH_FREEZE                  = 379993,
    SPELL_MAGE_FLASH_FREEZEBURN              = 431178,
    SPELL_MAGE_FLASH_FREEZEBURN_DAMAGE       = 1278079,
    SPELL_MAGE_FLURRY                        = 44614,
    SPELL_MAGE_FLURRY_MISSILE                = 228596,
    SPELL_MAGE_FOCUSING_CRYSTAL              = 461257,
    SPELL_MAGE_FORCE_OF_WILL                 = 444719,
    SPELL_MAGE_FRACTURED_FROST               = 378448,
    SPELL_MAGE_FREEZING                      = 1221389,
    SPELL_MAGE_FREEZING_COLD_ROOT            = 386770,
    SPELL_MAGE_FREEZING_COLD_SNARE           = 394255,
    SPELL_MAGE_FREEZING_COLD_TALENT          = 386763,
    SPELL_MAGE_FREEZING_WINDS                = 1216953,
    SPELL_MAGE_FREEZING_WINDS_DEBUFF         = 1216988,
    SPELL_MAGE_FROM_THE_ASHES                = 342344,
    SPELL_MAGE_FROSTBITE                     = 1248825,
    SPELL_MAGE_FROSTBOLT                     = 116,
    SPELL_MAGE_FROSTBOLT_DAMAGE              = 228597,
    SPELL_MAGE_FROSTFIRE_BOLT                = 431044,
    SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE         = 468655,
    SPELL_MAGE_FROSTFIRE_EMPOWERMENT         = 431177,
    SPELL_MAGE_FROSTFIRE_EMPOWERMENT_DAMAGE  = 431186,
    SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT  = 431176,
    SPELL_MAGE_FROSTFIRE_INFUSION            = 431166,
    SPELL_MAGE_FROST_121_CLASS_SET_2PC       = 1296585,
    SPELL_MAGE_FROST_121_CLASS_SET_4PC       = 1296586,
    SPELL_MAGE_FROST_NOVA                    = 122,
    SPELL_MAGE_FROST_SPLINTER                = 443722,
    SPELL_MAGE_FROZEN_ORB                    = 84714,
    SPELL_MAGE_FROZEN_ORB_DAMAGE             = 84721,
    SPELL_MAGE_FUEL_THE_FIRE                 = 416094,
    SPELL_MAGE_GIRAFFE_FORM                  = 32816,
    SPELL_MAGE_GLACIAL_ASSAULT               = 378947,
    SPELL_MAGE_GLACIAL_ASSAULT_DAMAGE        = 379029,
    SPELL_MAGE_GLACIAL_SHATTER               = 1280780,
    SPELL_MAGE_GLACIAL_SPIKE_DAMAGE          = 228600,
    SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE        = 1222865,
    SPELL_MAGE_GLACIATE                      = 1247798,
    SPELL_MAGE_GLORIOUS_INCANDESCENCE        = 449394,
    SPELL_MAGE_GLORIOUS_INCANDESCENCE_BUFF   = 451073,
    SPELL_MAGE_HAND_OF_FROST_1               = 1262935,
    SPELL_MAGE_HAND_OF_FROST_2               = 1262981,
    SPELL_MAGE_HAND_OF_FROST_3               = 1263249,
    SPELL_MAGE_HAND_OF_FROST_BUFF            = 1263263,
    SPELL_MAGE_HAND_OF_FROST_DAMAGE          = 1262769,
    SPELL_MAGE_HEATING_UP                    = 48107,
    SPELL_MAGE_HEAT_SHIMMER                  = 458964,
    SPELL_MAGE_HIGH_VOLTAGE                  = 461248,
    SPELL_MAGE_HIGH_VOLTAGE_ENERGIZE         = 461524,
    SPELL_MAGE_HOT_STREAK                    = 48108,
    SPELL_MAGE_HOT_STREAK_PASSIVE            = 195283,
    SPELL_MAGE_HYPERTHERMIA                  = 383874,
    SPELL_MAGE_HYPERTHERMIA_DAMAGE           = 1242220,
    SPELL_MAGE_ICE_BARRIER                   = 11426,
    SPELL_MAGE_ICE_BLOCK                     = 45438,
    SPELL_MAGE_ICE_COLD                      = 414658,
    SPELL_MAGE_ICE_LANCE_TRIGGER             = 228598,
    SPELL_MAGE_ICICLES                       = 205473,
    SPELL_MAGE_ICICLES_TALENT                = 1246832,
    SPELL_MAGE_IGNITE                        = 12654,
    SPELL_MAGE_IGNITE_MASTERY                = 12846,
    SPELL_MAGE_IMBUED_WARDING                = 431066,
    SPELL_MAGE_IMPROVED_BLAZING_BARRIER      = 321708,
    SPELL_MAGE_IMPROVED_REMOVE_CURSE         = 1270847,
    SPELL_MAGE_IMPROVED_SCORCH               = 383608,
    SPELL_MAGE_IMPROVED_SPELLSTEAL           = 1270827,
    SPELL_MAGE_IMPROVED_SPELLSTEAL_DEBUFF    = 1270828,
    SPELL_MAGE_INCANTATION_OF_SWIFTNESS      = 337278,
    SPELL_MAGE_INCANTERS_FLOW                = 116267,
    SPELL_MAGE_INFLAME                       = 417467,
    SPELL_MAGE_INFUSED_SPLINTERS             = 1261080,
    SPELL_MAGE_INSPIRED_INTELLECT            = 458437,
    SPELL_MAGE_INTENSIFYING_FLAME            = 416714,
    SPELL_MAGE_INTENSIFYING_FLAME_DAMAGE     = 419800,
    SPELL_MAGE_INTUITION                     = 1223797,
    SPELL_MAGE_INTUITION_TALENT              = 1223798,
    SPELL_MAGE_INVOCATION_ARCANE_PHOENIX     = 448658,
    SPELL_MAGE_ISOTHERMIC_COMET_STORM_DAMAGE = 438609,
    SPELL_MAGE_ISOTHERMIC_CORE               = 431095,
    SPELL_MAGE_ISOTHERMIC_METEOR             = 438607,
    SPELL_MAGE_LESSONS_IN_DEBILITATION       = 449627,
    SPELL_MAGE_LIVING_BOMB_EXPLOSION         = 44461,
    SPELL_MAGE_LIVING_BOMB_PERIODIC          = 217694,
    SPELL_MAGE_LOOK_AGAIN                    = 444756,
    SPELL_MAGE_MANA_ADEPT                    = 321526,
    SPELL_MAGE_MANA_BOMB                     = 457521,
    SPELL_MAGE_MANA_CASCADE_ARCANE           = 449322,
    SPELL_MAGE_MANA_CASCADE_FIRE             = 449314,
    SPELL_MAGE_MANA_CASCADE_TALENT           = 449293,
    SPELL_MAGE_MANA_SURGE                    = 37445,
    SPELL_MAGE_MASTER_OF_FLAME               = 384174,
    SPELL_MAGE_MASTER_OF_FLAME_FIREBALL      = 1217750,
    SPELL_MAGE_MELTDOWN                      = 431131,
    SPELL_MAGE_MEMORY_OF_ALAR                = 449619,
    SPELL_MAGE_MERELY_A_SETBACK_ARCANE       = 449336,
    SPELL_MAGE_MERELY_A_SETBACK_FIRE         = 1246023,
    SPELL_MAGE_MERELY_A_SETBACK_TALENT       = 449330,
    SPELL_MAGE_METEORITE                     = 449560,
    SPELL_MAGE_METEORITE_DAMAGE              = 449569,
    SPELL_MAGE_METEOR_AREATRIGGER            = 177345,
    SPELL_MAGE_METEOR_BURN_DAMAGE            = 155158,
    SPELL_MAGE_METEOR_DAMAGE                 = 351140,
    SPELL_MAGE_METEOR_MISSILE                = 153564,
    SPELL_MAGE_MIRROR_IMAGE_SUMMON           = 321686,
    SPELL_MAGE_MOLTEN_CHILL                  = 1262844,
    SPELL_MAGE_MOLTEN_CHILL_IGNITE           = 1262887,
    SPELL_MAGE_ORB_BARRAGE                   = 384858,
    SPELL_MAGE_ORB_MASTERY                   = 1243435,
    SPELL_MAGE_OVERFLOWING_ENERGY_BUFF       = 394195,
    SPELL_MAGE_OVERPOWERED_MISSILES          = 1277009,
    SPELL_MAGE_OVERPOWERED_MISSILES_TALENT   = 1244329,
    SPELL_MAGE_PERMAFROST_LANCES             = 460590,
    SPELL_MAGE_PERMAFROST_LANCES_BUFF        = 455122,
    SPELL_MAGE_PHOENIX_ARCANE_BARRAGE        = 450499,
    SPELL_MAGE_PHOENIX_ARCANE_SURGE          = 453326,
    SPELL_MAGE_PHOENIX_FLAMESTRIKE           = 450462,
    SPELL_MAGE_PHOENIX_GREATER_PYROBLAST     = 450421,
    SPELL_MAGE_PHOENIX_METEORITE             = 456137,
    SPELL_MAGE_PHOENIX_PYROBLAST             = 450461,
    SPELL_MAGE_POLISHED_FOCUS                = 1261082,
    SPELL_MAGE_PRISMATIC_BARRIER             = 235450,
    SPELL_MAGE_PRISMATIC_BOLT                = 1295924,
    SPELL_MAGE_PRISMATIC_BOLT_1              = 1295923,
    SPELL_MAGE_PRISMATIC_BOLT_2              = 1295944,
    SPELL_MAGE_PRISMATIC_BOLT_BUFF           = 1295942,
    SPELL_MAGE_PYROBLAST                     = 11366,
    SPELL_MAGE_PYROBLAST_CLEARCASTING_DRIVER = 44448,
    SPELL_MAGE_PYROCLASM                     = 269651,
    SPELL_MAGE_PYROCLASM_TALENT              = 269650,
    SPELL_MAGE_PYROCOSM                      = 1260673,
    SPELL_MAGE_PYROMANIAC                    = 451466,
    SPELL_MAGE_PYROMANIAC_FLAMESTRIKE        = 460476,
    SPELL_MAGE_PYROMANIAC_PYROBLAST          = 460475,
    SPELL_MAGE_PYROTECHNICS                  = 157644,
    SPELL_MAGE_RADIANT_SPARK_PROC_BLOCKER    = 376105,
    SPELL_MAGE_RAPID_REFREEZING              = 1310248,
    SPELL_MAGE_RAY_OF_FROST                  = 205021,
    SPELL_MAGE_RAY_OF_FROST_FINGERS_OF_FROST = 269748,
    SPELL_MAGE_REACTIVE_BARRIER              = 444827,
    SPELL_MAGE_REFLECTION_AURA               = 389714,
    SPELL_MAGE_REFLECTION_TALENT             = 1270829,
    SPELL_MAGE_REFRACTION                    = 1309787,
    SPELL_MAGE_REFRACTION_DAMAGE             = 1309786,
    SPELL_MAGE_REFRACTIVE_IMAGES             = 1309497,
    SPELL_MAGE_RESONANCE                     = 205028,
    SPELL_MAGE_REVERBERATE                   = 281482,
    SPELL_MAGE_RING_OF_FROST_DUMMY           = 91264,
    SPELL_MAGE_RING_OF_FROST_FREEZE          = 82691,
    SPELL_MAGE_RING_OF_FROST_SUMMON          = 113724,
    SPELL_MAGE_SCALD                         = 450746,
    SPELL_MAGE_SCORCH                        = 2948,
    SPELL_MAGE_SERPENT_FORM                  = 32817,
    SPELL_MAGE_SHATTER                       = 1246769,
    SPELL_MAGE_SHATTER_DAMAGE                = 1246949,
    SPELL_MAGE_SHEEP_FORM                    = 32820,
    SPELL_MAGE_SHIFTING_SHARDS               = 444675,
    SPELL_MAGE_SHIMMER                       = 212653,
    SPELL_MAGE_SIGNATURE_SPELL               = 470021,
    SPELL_MAGE_SLIPPERY_SLINGING             = 444754,
    SPELL_MAGE_SLIPPERY_SLINGING_TALENT      = 444752,
    SPELL_MAGE_SLOW                          = 31589,
    SPELL_MAGE_SLOW_BURN                     = 383967,
    SPELL_MAGE_SPELLFIRE_SALVO               = 1260616,
    SPELL_MAGE_SPELLFIRE_SPHERE              = 448604,
    SPELL_MAGE_SPELLFIRE_SPHERES             = 448601,
    SPELL_MAGE_SPELLFROST_TEACHINGS          = 444986,
    SPELL_MAGE_SPELLSTEAL                    = 30449,
    SPELL_MAGE_SPLINTERING_ORBS              = 444256,
    SPELL_MAGE_SPLINTERING_RAY_DAMAGE        = 418735,
    SPELL_MAGE_SPLINTERING_SORCERY           = 443739,
    SPELL_MAGE_SPLINTERSTORM                 = 443783,
    SPELL_MAGE_SPLINTERSTORM_BUFF            = 1247908,
    SPELL_MAGE_SPLITTING_ICE                 = 56377,
    SPELL_MAGE_SPONTANEOUS_COMBUSTION        = 451875,
    SPELL_MAGE_SQUIRREL_FORM                 = 32813,
    SPELL_MAGE_SUNFURY_EXECUTION             = 449349,
    SPELL_MAGE_SUPERNOVA                     = 157980,
    SPELL_MAGE_TEMPEST_BARRIER_ABSORB        = 382290,
    SPELL_MAGE_THERMAL_VOID                  = 1247729,
    SPELL_MAGE_THERMAL_VOID_BUFF             = 1247730,
    SPELL_MAGE_TIME_WALK                     = 1244087,
    SPELL_MAGE_TOUCH_OF_THE_MAGI_AURA        = 210824,
    SPELL_MAGE_TOUCH_OF_THE_MAGI_EXPLODE     = 210833,
    SPELL_MAGE_WHITE_OUT                     = 1281638,
    SPELL_MAGE_WILDFIRE_TALENT               = 383489,
    SPELL_MAGE_WINTERS_END                   = 1247775,
    SPELL_MAGE_WINTERS_END_DAMAGE            = 1280757,
    SPELL_MAGE_WINTERTIDE                    = 378406,
    SPELL_MAGE_WORGEN_FORM                   = 32819
};

enum MageCreatures
{
    NPC_MAGE_ARCANE_PHOENIX                      = 223453,
    NPC_MAGE_MIRROR_IMAGE                        = 31216
};

struct MageSpellModifiers
{
    float DamagePct = 100.0f;                               // effectiveness on additional targets
    bool IsAdditional = false;                              // not the spell that was cast by player
    bool BrainFreeze = false;
    bool FingersOfFrost = false;
    bool FrostfireEmpowerment = false;
    bool ThermalVoid = false;
    bool HotStreak = false;
};

// Damage of another spell that is repeated on enemies around its target
struct MageSplash
{
    ObjectGuid PrimaryTarget;
    uint32 MaxTargets = 0;                                  // 0 - unlimited
    float FullDamageTargets = 0.0f;                         // 0 - never reduced
};

// Talents that need to remember something between casts, the state is lost with the talent
// 79684 - Clearcasting
// 342344 - From the Ashes
// 448601 - Spellfire Spheres
// 451466 - Pyromaniac
// 1244329 - Overpowered Missiles
// 1257343 - Fired Up
// 1280165 - Augury Abounds
// 1296586 - Mage Frost 12.1 Class Set 4pc
class spell_mage_talent_state : public AuraScript
{
public:
    bool IsOnCooldown() const { return GameTime::Now() < _cooldownEnd; }

    // returns false if it is still on cooldown
    bool StartCooldown(Milliseconds duration)
    {
        if (IsOnCooldown())
            return false;

        _cooldownEnd = GameTime::Now() + duration;
        return true;
    }

    void Register() override
    {
    }

    uint32 Counter = 0;
    bool HasStoredProc = false;
    PseudoRandomDistributionState Rng;

private:
    TimePoint _cooldownEnd = TimePoint::min();
};

namespace Mage
{
static constexpr TriggerCastFlags BuffTriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;

static MageSpellModifiers GetModifiers(Spell const* spell)
{
    if (MageSpellModifiers const* modifiers = std::any_cast<MageSpellModifiers>(&spell->m_customArg))
        return *modifiers;

    return {};
}

static ChrSpecialization GetSpecialization(Unit const* mage)
{
    Player const* player = mage->ToPlayer();
    return player ? player->GetPrimarySpecialization() : ChrSpecialization::None;
}

// Value of a learned passive including all bonuses to it, 0 if it is not known
static SpellEffectValue GetTalentValue(Unit const* mage, uint32 spellId, SpellEffIndex effIndex)
{
    Aura const* talent = mage->GetAura(spellId);
    if (!talent || talent->GetSpellInfo()->GetEffects().size() <= size_t(effIndex))
        return 0;

    return talent->GetSpellInfo()->GetEffect(effIndex).CalcValue(mage);
}

static int32 GetTalentValueAsInt(Unit const* mage, uint32 spellId, SpellEffIndex effIndex)
{
    return int32(std::lround(GetTalentValue(mage, spellId, effIndex)));
}

static spell_mage_talent_state* GetTalentState(Unit const* mage, uint32 talentSpellId)
{
    Aura const* talent = mage->GetAura(talentSpellId);
    return talent ? talent->GetScript<spell_mage_talent_state>() : nullptr;
}

// Chance that is distributed more evenly than random numbers
static bool RollPseudoRandom(Unit const* mage, uint32 talentSpellId, SpellEffectValue chance)
{
    spell_mage_talent_state* state = GetTalentState(mage, talentSpellId);
    return state && chance > 0 && roll_chance(float(chance), state->Rng);
}

static SpellEffectValue GetSpellValue(Unit const* mage, uint32 spellId, SpellEffIndex effIndex)
{
    return sSpellMgr->AssertSpellInfo(spellId, mage->GetMap()->GetDifficultyID())->GetEffect(effIndex).CalcValue(mage);
}

static void GiveBuff(Unit* mage, uint32 spellId, int32 stacks = 1)
{
    if (stacks <= 0)
        return;

    mage->CastSpell(mage, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
    });
}

// Every application of these buffs has its own duration
static void GiveIndependentStacks(Unit* mage, uint32 spellId, int32 stacks, Optional<SpellEffectValue> amount = {})
{
    if (stacks <= 0)
        return;

    CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
    args.AddSpellMod(SPELLVALUE_AURA_STACK, stacks);
    if (amount)
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, *amount);
    mage->CastSpell(mage, spellId, args);

    if (Aura const* buff = mage->GetAura(spellId))
        mage->m_Events.AddEventAtOffset([mage, spellId, stacks]
        {
            Aura* expiring = mage->GetAura(spellId);
            if (expiring && expiring->GetStackAmount() > stacks)
                expiring->ModStackAmount(-stacks);
        }, Milliseconds(buff->GetMaxDuration()));
}

static void ExtendDuration(Aura* aura, Milliseconds duration)
{
    int32 newDuration = aura->GetDuration() + int32(duration.count());
    aura->SetMaxDuration(std::max(aura->GetMaxDuration(), newDuration));
    aura->SetDuration(newDuration);
}

template <typename Callback>
static void Schedule(Unit* mage, Unit const* target, Milliseconds delay, Callback callback)
{
    mage->m_Events.AddEventAtOffset([mage, targetGuid = target->GetGUID(), callback = std::move(callback)]() mutable
    {
        if (Unit* delayedTarget = ObjectAccessor::GetUnit(*mage, targetGuid))
            if (delayedTarget->IsAlive())
                callback(mage, delayedTarget);
    }, delay);
}

static void CastDelayed(Unit* mage, Unit const* target, uint32 spellId, Milliseconds delay, std::any customArg = {})
{
    Schedule(mage, target, delay, [spellId, customArg = std::move(customArg)](Unit* caster, Unit* delayedTarget)
    {
        caster->CastSpell(delayedTarget, spellId, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = customArg });
    });
}

// Orbs fly in a straight line in front of the mage
static void LaunchOrb(AreaTrigger* orb, float distance)
{
    if (Unit const* caster = orb->GetCaster())
        orb->SetOrientation(caster->GetOrientation());

    orb->InitSplineAlongGround(orb->GetOrientation(), distance);
}

static Unit* GetAttackTarget(Unit const* mage)
{
    if (Player const* player = mage->ToPlayer())
        if (Unit* selected = ObjectAccessor::GetUnit(*player, player->GetTarget()))
            if (selected->IsAlive() && player->IsValidAttackTarget(selected))
                return selected;

    if (Unit* victim = mage->GetVictim())
        return victim;

    // whatever was hit last
    if (Unit* lastTarget = ObjectAccessor::GetUnit(*mage, mage->GetLastDamagedTargetGuid()))
        if (lastTarget->IsAlive() && mage->IsValidAttackTarget(lastTarget))
            return lastTarget;

    return nullptr;
}

static std::vector<Unit*> GetEnemiesAround(Unit* mage, WorldObject const* center, float radius, Unit const* exclude = nullptr)
{
    std::vector<Unit*> targets;
    Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(center, mage, radius);
    Trinity::UnitListSearcher searcher(center, targets, check);
    Cell::VisitAllObjects(center, searcher, radius + EXTRA_CELL_SEARCH_RADIUS);
    std::erase_if(targets, [&](Unit* unit)
    {
        return unit == exclude || !unit->IsAlive() || !mage->IsValidAttackTarget(unit) || unit->HasBreakableByDamageCrowdControlAura()
            || !mage->IsWithinLOSInMap(unit);
    });
    return targets;
}

// Damage reduction of area spells that hit more enemies than intended
static float GetSoftCapMultiplier(size_t targets, float fullDamageTargets)
{
    if (fullDamageTargets <= 0.0f || targets <= fullDamageTargets)
        return 1.0f;

    return std::sqrt(fullDamageTargets / std::min<float>(targets, AOE_DAMAGE_TARGET_CAP));
}

static void DealSplash(Unit* mage, Unit* target, uint32 spellId, SpellEffectValue damage, uint32 maxTargets, float fullDamageTargets = 0.0f)
{
    if (damage < 1)
        return;

    mage->CastSpell(target, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } },
        .CustomArg = MageSplash{ .PrimaryTarget = target->GetGUID(), .MaxTargets = maxTargets, .FullDamageTargets = fullDamageTargets }
    });
}

// Damage that a spell would have dealt without being a critical strike
static SpellEffectValue GetNonCriticalDamage(Unit const* mage, Unit* target, SpellInfo const* spellInfo, int32 damage, bool isCrit)
{
    if (!isCrit)
        return damage;

    constexpr int32 sample = 100000;
    return SpellEffectValue(damage) * sample / Unit::SpellCriticalDamageBonus(mage, spellInfo, sample, target);
}

// Adds damage to what remains of a periodic effect. The spells used for it have rolling periods
static void ApplyResidualDamage(Unit* mage, Unit* target, uint32 spellId, SpellEffectValue damage)
{
    SpellInfo const* spellInfo = sSpellMgr->AssertSpellInfo(spellId, mage->GetMap()->GetDifficultyID());
    SpellEffectValue amount = damage / std::max<uint32>(spellInfo->GetEffect(EFFECT_0).GetPeriodicTickCount(), 1);
    if (amount <= 0)
        return;

    mage->CastSpell(target, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
    });
}

// Replaces an ability with a follow up for a short time. These auras have one effect for each version of the ability,
// the client only accepts the first effect that leads to the same follow up, so apply only the one that is needed
static void ReplaceAbility(Unit* mage, uint32 overrideAuraId, uint32 abilityId)
{
    SpellInfo const* overrideAura = sSpellMgr->GetSpellInfo(overrideAuraId, mage->GetMap()->GetDifficultyID());
    SpellInfo const* ability = sSpellMgr->GetSpellInfo(abilityId, mage->GetMap()->GetDifficultyID());
    if (!overrideAura || !ability)
        return;

    for (SpellEffectInfo const& effect : overrideAura->GetEffects())
    {
        if (!effect.IsAura(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS))
            continue;

        if (effect.MiscValue ? uint32(effect.MiscValue) != ability->Id : !ability->IsAffected(SPELLFAMILY_MAGE, effect.SpellClassMask))
            continue;

        mage->AddAura(overrideAura, 1 << effect.EffectIndex, mage);
        break;
    }
}

static void TriggerSplinter(Unit* mage, Unit* target, int32 count = 1);
static void TriggerClearcasting(Unit* mage, bool canBeDelayed = false);
static void TriggerBrainFreeze(Unit* mage, Milliseconds delay = 0ms);
static void TriggerSpellfireSphere(Unit* mage);
static void TriggerManaCascade(Unit* mage, int32 stacks = 1);
static void TriggerMeteorite(Unit* mage, Unit* target, int32 count = 1);
static void TriggerArcaneSalvo(Unit* mage, int32 stacks);
static void TriggerPyromaniac(Unit* mage, Unit const* target, uint32 spellId);
static void RollClearcasting(Unit* mage);
static void ReduceFireBlastCooldown(Unit* mage, Milliseconds duration);

// Procs of Clearcasting and Brain Freeze that are shared by all specializations
static void HandleFreeCastProc(Unit* mage)
{
    if (mage->HasAura(SPELL_MAGE_BRAINSTORM_TALENT))
        GiveBuff(mage, SPELL_MAGE_BRAINSTORM_BUFF);

    if (int32 splinters = GetTalentValueAsInt(mage, SPELL_MAGE_SHIFTING_SHARDS, EFFECT_0))
        TriggerSplinter(mage, GetAttackTarget(mage), splinters);
}

static void ApplyFreezing(Unit* mage, Unit* target, int32 stacks)
{
    if (stacks <= 0 || !target->IsAlive() || !mage->HasAura(SPELL_MAGE_SHATTER))
        return;

    mage->CastSpell(target, SPELL_MAGE_FREEZING, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
    });
}

static void TriggerIcicle(Unit* mage, int32 count = 1)
{
    if (!mage->HasAura(SPELL_MAGE_ICICLES_TALENT))
        return;

    GiveBuff(mage, SPELL_MAGE_ICICLES, count);

    Aura const* icicles = mage->GetAura(SPELL_MAGE_ICICLES);
    if (icicles && icicles->GetStackAmount() >= GetTalentValueAsInt(mage, SPELL_MAGE_ICICLES_TALENT, EFFECT_1))
        ReplaceAbility(mage, SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE, mage->HasSpell(SPELL_MAGE_FROSTFIRE_BOLT) ? SPELL_MAGE_FROSTFIRE_BOLT : SPELL_MAGE_FROSTBOLT);
}

static void SummonHandOfFrost(Unit* mage, Unit* target)
{
    mage->CastSpell(target, SPELL_MAGE_HAND_OF_FROST_DAMAGE, TRIGGERED_FULL_MASK);

    SpellEffectValue bonus = GetTalentValue(mage, SPELL_MAGE_HAND_OF_FROST_2, EFFECT_1) / 10;
    if (bonus <= 0)
        return;

    mage->CastSpell(mage, SPELL_MAGE_HAND_OF_FROST_BUFF, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides =
        {
            { SPELLVALUE_BASE_POINT0, bonus },
            { SPELLVALUE_BASE_POINT1, bonus },
            { SPELLVALUE_BASE_POINT3, bonus },
            { SPELLVALUE_BASE_POINT4, bonus }
        }
    });

    // every stack has its own duration
    if (Aura const* buff = mage->GetAura(SPELL_MAGE_HAND_OF_FROST_BUFF))
        mage->m_Events.AddEventAtOffset([mage]
        {
            if (Aura* expiring = mage->GetAura(SPELL_MAGE_HAND_OF_FROST_BUFF))
                if (expiring->GetStackAmount() > 1)
                    expiring->ModStackAmount(-1);
        }, Milliseconds(buff->GetMaxDuration()));
}

// Deals damage for every stack of Freezing and consumes them, Fingers of Frost pretends that all stacks are there
static int32 ShatterFreezing(Unit* mage, Unit* target, int32 maxStacks, bool fingersOfFrost = false)
{
    if (maxStacks <= 0 || !target->IsAlive() || !mage->HasAura(SPELL_MAGE_SHATTER))
        return 0;

    Aura* freezing = target->GetAura(SPELL_MAGE_FREEZING, mage->GetGUID());
    int32 consumedStacks = freezing && !fingersOfFrost ? std::min<int32>(freezing->GetStackAmount(), maxStacks) : 0;
    int32 shatteredStacks = fingersOfFrost ? maxStacks : consumedStacks;

    if (freezing)
    {
        if (consumedStacks < freezing->GetStackAmount())
        {
            freezing->ModStackAmount(-consumedStacks);
            freezing->RefreshDuration();
        }
        else
            freezing->Remove();
    }

    if (!shatteredStacks)
        return 0;

    mage->CastSpell(target, SPELL_MAGE_SHATTER_DAMAGE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = shatteredStacks });

    if (target->IsAlive() && mage->HasAura(SPELL_MAGE_HAND_OF_FROST_1))
    {
        SpellEffectValue chance = GetTalentValue(mage, SPELL_MAGE_HAND_OF_FROST_1, EFFECT_0);
        chance += GetTalentValue(mage, SPELL_MAGE_HAND_OF_FROST_2, EFFECT_0) / 10 * shatteredStacks;
        if (roll_chance(float(chance)))
            SummonHandOfFrost(mage, target);
    }

    if (SpellEffectValue icicleChance = GetTalentValue(mage, SPELL_MAGE_FROST_121_CLASS_SET_2PC, EFFECT_1); icicleChance > 0)
        for (int32 i = 0; i < shatteredStacks; ++i)
            if (roll_chance(float(icicleChance)))
                TriggerIcicle(mage);

    return shatteredStacks;
}

static void TriggerFingersOfFrost(Unit* mage, int32 stacks = 1)
{
    GiveBuff(mage, SPELL_MAGE_FINGERS_OF_FROST, stacks);
}

static void RollFingersOfFrost(Unit* mage, SpellEffectValue chance)
{
    if (chance > 0 && roll_chance(float(chance)))
        TriggerFingersOfFrost(mage);
}

static void TriggerBrainFreeze(Unit* mage, Milliseconds delay /*= 0ms*/)
{
    auto applyBrainFreeze = [mage]
    {
        GiveBuff(mage, SPELL_MAGE_BRAIN_FREEZE);
        if (SpellInfo const* flurry = sSpellMgr->GetSpellInfo(SPELL_MAGE_FLURRY, mage->GetMap()->GetDifficultyID()))
            mage->GetSpellHistory()->RestoreCharge(flurry->ChargeCategoryId);
    };

    // gives time to use the previous one
    if (delay > 0ms && mage->HasAura(SPELL_MAGE_BRAIN_FREEZE))
        mage->m_Events.AddEventAtOffset(std::move(applyBrainFreeze), delay);
    else
        applyBrainFreeze();

    HandleFreeCastProc(mage);
}

static void RollBrainFreeze(Unit* mage)
{
    static constexpr Milliseconds BrainFreezeRefreshDelay = 150ms;

    SpellEffectValue chance = GetTalentValue(mage, SPELL_MAGE_BRAIN_FREEZE_TALENT, EFFECT_0);
    if (chance > 0 && roll_chance(float(chance)))
        TriggerBrainFreeze(mage, BrainFreezeRefreshDelay);
}

static void TriggerFrostfireEmpowerment(Unit* mage)
{
    if (mage->HasAura(SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT))
        GiveBuff(mage, SPELL_MAGE_FROSTFIRE_EMPOWERMENT);
}

static void RollFrostfireEmpowerment(Unit* mage)
{
    SpellEffectValue chance = GetTalentValue(mage, SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_2);
    if (chance > 0 && roll_chance(float(chance)))
        TriggerFrostfireEmpowerment(mage);
}

// Frost mages leave a weaker Ignite with Molten Chill
static void ApplyMoltenChill(Unit* mage, Unit* target, SpellEffectValue damage)
{
    if (GetSpecialization(mage) != ChrSpecialization::MageFrost)
        return;

    if (SpellEffectValue pct = GetTalentValue(mage, SPELL_MAGE_MOLTEN_CHILL, EFFECT_0); pct > 0 && target->IsAlive())
        ApplyResidualDamage(mage, target, SPELL_MAGE_MOLTEN_CHILL_IGNITE, CalculatePct(damage, pct));
}

static void TriggerSplinter(Unit* mage, Unit* target, int32 count /*= 1*/)
{
    static constexpr Milliseconds SplinterInterval = 100ms;

    if (count <= 0 || !mage->HasAura(SPELL_MAGE_SPLINTERING_SORCERY))
        return;

    if (!target)
        target = GetAttackTarget(mage);

    if (!target || !target->IsAlive() || !mage->IsValidAttackTarget(target))
        return;

    SpellEffectValue additionalChance = 0;
    if (mage->HasAura(SPELL_MAGE_SPLINTERSTORM_BUFF) || mage->HasAura(SPELL_MAGE_ARCANE_SURGE_BUFF))
        additionalChance = GetTalentValue(mage, SPELL_MAGE_SPLINTERSTORM, EFFECT_1);

    uint32 spellId = GetSpecialization(mage) == ChrSpecialization::MageFrost ? SPELL_MAGE_FROST_SPLINTER : SPELL_MAGE_ARCANE_SPLINTER;
    int32 total = count;
    if (additionalChance > 0)
        for (int32 i = 0; i < count; ++i)
            if (roll_chance(float(additionalChance)))
                ++total;

    // splinters fly one after another
    for (int32 i = 0; i < total; ++i)
        CastDelayed(mage, target, spellId, SplinterInterval * i);
}
}

namespace Mage
{
static void AddArcaneCharge(Unit* mage, int32 count = 1)
{
    for (int32 i = 0; i < count; ++i)
        mage->CastSpell(mage, SPELL_MAGE_ARCANE_PULSE_ENERGIZE, TRIGGERED_FULL_MASK);
}

static void ConsumeArcaneCharge(Unit* mage)
{
    // the power only controls when the aura is gained and when it is completely removed
    if (mage->ModifyPower(POWER_ARCANE_CHARGES, -1, false) && mage->GetPower(POWER_ARCANE_CHARGES) > 0)
        mage->RemoveAuraFromStack(SPELL_MAGE_ARCANE_CHARGE);
}

static void TriggerArcaneSalvo(Unit* mage, int32 stacks)
{
    if (stacks <= 0 || !mage->HasAura(SPELL_MAGE_ARCANE_SALVO_TALENT))
        return;

    auto getStacks = [mage]() -> int32
    {
        Aura const* salvo = mage->GetAura(SPELL_MAGE_ARCANE_SALVO);
        return salvo ? salvo->GetStackAmount() : 0;
    };

    int32 oldStacks = getStacks();
    GiveBuff(mage, SPELL_MAGE_ARCANE_SALVO, stacks);

    if (!mage->HasAura(SPELL_MAGE_INTUITION_TALENT))
        return;

    if (Aura const* salvo = mage->GetAura(SPELL_MAGE_ARCANE_SALVO))
        if (salvo->GetStackAmount() > oldStacks && uint32(salvo->GetStackAmount()) >= salvo->CalcMaxStackAmount())
            GiveBuff(mage, SPELL_MAGE_INTUITION);
}

static void TriggerClearcasting(Unit* mage, bool canBeDelayed /*= false*/)
{
    static constexpr Milliseconds ClearcastingRefreshDelay = 100ms;

    if (GetSpecialization(mage) != ChrSpecialization::MageArcane)
        return;

    if (canBeDelayed && mage->HasAura(SPELL_MAGE_CLEARCASTING_BUFF))
        mage->m_Events.AddEventAtOffset([mage] { GiveBuff(mage, SPELL_MAGE_CLEARCASTING_BUFF); }, ClearcastingRefreshDelay);
    else
        GiveBuff(mage, SPELL_MAGE_CLEARCASTING_BUFF);

    HandleFreeCastProc(mage);

    if (!roll_chance(float(GetTalentValue(mage, SPELL_MAGE_OVERPOWERED_MISSILES_TALENT, EFFECT_0))))
        return;

    // does not affect Arcane Missiles that are already being channeled
    if (Spell const* channel = mage->GetCurrentSpell(CURRENT_CHANNELED_SPELL); channel && channel->GetSpellInfo()->Id == SPELL_MAGE_ARCANE_MISSILES)
    {
        if (spell_mage_talent_state* state = GetTalentState(mage, SPELL_MAGE_OVERPOWERED_MISSILES_TALENT))
            state->HasStoredProc = true;
    }
    else
        GiveBuff(mage, SPELL_MAGE_OVERPOWERED_MISSILES);
}

// Overpowered Missiles gained during the channel replace the one that was used for it
static void FinishArcaneMissiles(Unit* mage)
{
    mage->RemoveAurasDueToSpell(SPELL_MAGE_OVERPOWERED_MISSILES);

    spell_mage_talent_state* state = GetTalentState(mage, SPELL_MAGE_OVERPOWERED_MISSILES_TALENT);
    if (state && state->HasStoredProc)
    {
        state->HasStoredProc = false;
        GiveBuff(mage, SPELL_MAGE_OVERPOWERED_MISSILES);
    }
}

// Common effects of spells that arcane mages cast themselves
static void RollClearcasting(Unit* mage)
{
    if (RollPseudoRandom(mage, SPELL_MAGE_CLEARCASTING, GetTalentValue(mage, SPELL_MAGE_CLEARCASTING, EFFECT_1)))
        TriggerClearcasting(mage);
}

static void SummonArcanePhoenix(Unit* mage, Milliseconds duration)
{
    if (!mage->HasAura(SPELL_MAGE_INVOCATION_ARCANE_PHOENIX))
        return;

    mage->CastSpell(mage, SPELL_MAGE_ARCANE_PHOENIX, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_DURATION, int32(duration.count()) } }
    });
}
}

namespace Mage
{
static void ReduceFireBlastCooldown(Unit* mage, Milliseconds duration)
{
    if (duration > 0ms)
        if (SpellInfo const* fireBlast = sSpellMgr->GetSpellInfo(SPELL_MAGE_FIRE_BLAST, mage->GetMap()->GetDifficultyID()))
            mage->GetSpellHistory()->ModifyChargeRecoveryTime(fireBlast->ChargeCategoryId, -duration);
}

static void TriggerFromTheAshes(Unit* mage)
{
    static constexpr Milliseconds InternalCooldown = 100ms;

    if (spell_mage_talent_state* state = GetTalentState(mage, SPELL_MAGE_FROM_THE_ASHES))
        if (state->StartCooldown(InternalCooldown))
            ReduceFireBlastCooldown(mage, Milliseconds(std::abs(GetTalentValueAsInt(mage, SPELL_MAGE_FROM_THE_ASHES, EFFECT_0))));
}

static void HandleHotStreak(Unit* mage, bool isCrit)
{
    // Spells that were cast almost at the same time do not cancel each other
    static constexpr Milliseconds HeatingUpProtection = 200ms;

    if (!mage->HasAura(SPELL_MAGE_PYROBLAST_CLEARCASTING_DRIVER))
        return;

    Aura* heatingUp = mage->GetAura(SPELL_MAGE_HEATING_UP);
    if (!isCrit)
    {
        if (heatingUp && Milliseconds(heatingUp->GetMaxDuration() - heatingUp->GetDuration()) > HeatingUpProtection)
            heatingUp->Remove();
        return;
    }

    if (mage->HasAura(SPELL_MAGE_HOT_STREAK))
        return;

    if (heatingUp)
    {
        heatingUp->Remove();
        mage->CastSpell(mage, SPELL_MAGE_HOT_STREAK, BuffTriggerFlags);
        if (mage->HasAura(SPELL_MAGE_BRAINSTORM_TALENT))
            GiveBuff(mage, SPELL_MAGE_BRAINSTORM_BUFF);
        return;
    }

    mage->CastSpell(mage, SPELL_MAGE_HEATING_UP, BuffTriggerFlags);
    if (Aura* newHeatingUp = mage->GetAura(SPELL_MAGE_HEATING_UP))
    {
        int32 duration = int32(newHeatingUp->GetMaxDuration() * mage->m_unitData->ModCastingSpeed);
        newHeatingUp->SetMaxDuration(duration);
        newHeatingUp->SetDuration(duration);
    }
}

static void TriggerFiredUp(Unit* mage)
{
    // chance is much higher during Combustion but quickly goes down with every success, based on combat logs
    static constexpr std::array<float, 6> CombustionChances = { 89.7f, 61.6f, 37.3f, 20.1f, 10.9f, 7.28f };

    spell_mage_talent_state* state = GetTalentState(mage, SPELL_MAGE_FIRED_UP_1);
    if (!state)
        return;

    Aura* combustion = mage->GetAura(SPELL_MAGE_COMBUSTION);
    float chance = float(GetTalentValue(mage, SPELL_MAGE_FIRED_UP_1, EFFECT_0));
    if (combustion)
        chance = state->Counter < CombustionChances.size() ? CombustionChances[state->Counter] : 0.0f;

    if (!roll_chance(chance))
        return;

    GiveIndependentStacks(mage, SPELL_MAGE_FIRED_UP_BUFF, 1);
    ReduceFireBlastCooldown(mage, Milliseconds(GetTalentValueAsInt(mage, SPELL_MAGE_FIRED_UP_1, EFFECT_1)));

    if (!combustion)
        return;

    ++state->Counter;
    Milliseconds extension(GetTalentValueAsInt(mage, SPELL_MAGE_FIRED_UP_1, EFFECT_2));
    if (extension <= 0ms)
        return;

    ExtendDuration(combustion, extension);
    if (Aura* phoenix = mage->GetAura(SPELL_MAGE_ARCANE_PHOENIX))
    {
        ExtendDuration(phoenix, extension);
        for (Unit* controlled : mage->m_Controlled)
            if (controlled->GetEntry() == NPC_MAGE_ARCANE_PHOENIX)
                if (TempSummon* summon = controlled->ToTempSummon())
                    summon->ModifyTimer(extension);
    }
}

static void ConsumeHotStreak(Unit* mage)
{
    TriggerFiredUp(mage);
    TriggerSpellfireSphere(mage);
    TriggerManaCascade(mage);
}

static void TriggerCinderstorm(Unit* mage, Unit const* target)
{
    static constexpr Milliseconds CinderInterval = 200ms;

    if (!target || !roll_chance(float(GetTalentValue(mage, SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_0))))
        return;

    for (int32 i = 0; i < GetTalentValueAsInt(mage, SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_3); ++i)
        CastDelayed(mage, target, SPELL_MAGE_CINDERSTORM, CinderInterval * i);
}

static void TriggerDuality(Unit* mage, Unit* target)
{
    if (target && roll_chance(float(GetTalentValue(mage, SPELL_MAGE_DUALITY, EFFECT_0))))
        mage->CastSpell(target, SPELL_MAGE_DUALITY_GLACIAL_SPIKE, TRIGGERED_FULL_MASK);
}

static void TriggerPyromaniac(Unit* mage, Unit const* target, uint32 spellId)
{
    // chance grows with every spell that did not trigger it
    static constexpr float ChancePerAttempt = 0.605f;
    static constexpr Milliseconds InternalCooldown = 700ms;
    static constexpr Milliseconds RepeatDelay = 500ms;

    spell_mage_talent_state* state = GetTalentState(mage, SPELL_MAGE_PYROMANIAC);
    if (!state || !target || state->IsOnCooldown())
        return;

    if (!roll_chance(ChancePerAttempt * ++state->Counter))
        return;

    state->Counter = 0;
    state->StartCooldown(InternalCooldown);
    ConsumeHotStreak(mage);

    Schedule(mage, target, RepeatDelay, [spellId](Unit* caster, Unit* delayedTarget)
    {
        if (spellId == SPELL_MAGE_PYROMANIAC_FLAMESTRIKE)
            caster->CastSpell(delayedTarget->GetPosition(), spellId, TRIGGERED_FULL_MASK);
        else
            caster->CastSpell(delayedTarget, spellId, TRIGGERED_FULL_MASK);

        if (caster->HasAura(SPELL_MAGE_HYPERTHERMIA))
            GiveBuff(caster, SPELL_MAGE_HYPERTHERMIA_DAMAGE);
        if (spellId == SPELL_MAGE_PYROMANIAC_PYROBLAST)
            TriggerDuality(caster, delayedTarget);
    });
}

static bool IsFirestarterActive(Unit const* mage, Unit const* victim)
{
    SpellEffectValue health = GetTalentValue(mage, SPELL_MAGE_FIRESTARTER, EFFECT_0);
    return health > 0 && victim->GetHealthPct() >= health;
}

static bool IsScaldActive(Unit const* mage, Unit const* victim)
{
    SpellEffectValue health = GetTalentValue(mage, SPELL_MAGE_SCALD, EFFECT_2);
    return health > 0 && victim->GetHealthPct() <= health;
}

// Fireball and Frostfire Bolt
static void ModifyFireballCritChance(Unit const* mage, Unit const* victim, float& critChance)
{
    if (IsFirestarterActive(mage, victim) || IsScaldActive(mage, victim))
        critChance = 100.0f;
}

static void ModifyFireballDamage(Unit const* mage, Unit const* victim, float& pctMod)
{
    if (mage->HasAura(SPELL_MAGE_MASTER_OF_FLAME) && !mage->HasAura(SPELL_MAGE_COMBUSTION))
        AddPct(pctMod, GetSpellValue(mage, SPELL_MAGE_MASTER_OF_FLAME_FIREBALL, EFFECT_0));

    if (IsScaldActive(mage, victim))
        AddPct(pctMod, GetTalentValue(mage, SPELL_MAGE_SCALD, EFFECT_0));
}

static void ApplyControlledDestruction(Unit* mage, Unit* target)
{
    if (mage->HasAura(SPELL_MAGE_CONTROLLED_DESTRUCTION_TALENT) && target->IsAlive())
        mage->CastSpell(target, SPELL_MAGE_CONTROLLED_DESTRUCTION, TRIGGERED_FULL_MASK);
}

static void HandleFireballHit(Unit* mage, Unit* target, bool isCrit)
{
    HandleHotStreak(mage, isCrit);
    TriggerFromTheAshes(mage);
    ApplyControlledDestruction(mage, target);

    if (roll_chance(float(GetTalentValue(mage, SPELL_MAGE_PYROCOSM, EFFECT_1))))
        TriggerMeteorite(mage, target);
}

static constexpr uint32 FrostfireSchoolMask = SPELL_SCHOOL_MASK_FROST | SPELL_SCHOOL_MASK_FIRE;

static void ApplyIgnite(Unit* mage, Unit* target, SpellEffectValue damage, SpellInfo const* spellInfo, Spell const* spell)
{
    // percent of max stacks is stored with a higher precision
    static constexpr float ControlledDestructionPrecision = 0.1f;

    AuraEffect const* mastery = mage->GetAuraEffect(SPELL_MAGE_IGNITE_MASTERY, EFFECT_0);
    if (!mastery || !target->IsAlive())
        return;

    SpellEffectValue amount = CalculatePct(damage, mastery->GetAmount());

    if (mage->HasAura(SPELL_MAGE_COMBUSTION))
        AddPct(amount, GetTalentValue(mage, SPELL_MAGE_SLOW_BURN, EFFECT_1));
    else
        AddPct(amount, GetTalentValue(mage, SPELL_MAGE_MASTER_OF_FLAME, EFFECT_0));

    if (Aura const* controlledDestruction = target->GetAura(SPELL_MAGE_CONTROLLED_DESTRUCTION, mage->GetGUID()))
        AddPct(amount, controlledDestruction->GetStackAmount() * GetTalentValue(mage, SPELL_MAGE_CONTROLLED_DESTRUCTION_TALENT, EFFECT_0) * ControlledDestructionPrecision);

    if (spell && GetModifiers(spell).HotStreak)
    {
        AddPct(amount, GetSpellValue(mage, SPELL_MAGE_HOT_STREAK_PASSIVE, EFFECT_0));
        AddPct(amount, GetTalentValue(mage, SPELL_MAGE_INFLAME, EFFECT_0));
    }

    if (spellInfo->Id == SPELL_MAGE_FLAMESTRIKE || spellInfo->Id == SPELL_MAGE_FLAMESTRIKE_TARGETED)
        ApplyPct(amount, GetTalentValue(mage, SPELL_MAGE_IGNITE_MASTERY, EFFECT_3));

    if (spellInfo->Id == SPELL_MAGE_CINDERSTORM)
        ApplyPct(amount, GetTalentValue(mage, SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_4));

    if ((spellInfo->GetSchoolMask() & FrostfireSchoolMask) == FrostfireSchoolMask)
        AddPct(amount, GetTalentValue(mage, SPELL_MAGE_MOLTEN_CHILL, EFFECT_1));

    ApplyResidualDamage(mage, target, SPELL_MAGE_IGNITE, amount);
}

static SpellEffectValue GetRemainingIgniteDamage(Unit const* mage, Unit const* target)
{
    AuraEffect const* ignite = target->GetAuraEffect(SPELL_MAGE_IGNITE, EFFECT_0, mage->GetGUID());
    if (!ignite || ignite->GetPeriod() <= 0)
        return 0;

    return ignite->GetAmount() * float(ignite->GetBase()->GetDuration()) / ignite->GetPeriod();
}

static void SpreadIgnite(Unit* mage, Unit* source)
{
    static constexpr float SpreadRadius = 10.0f;

    SpellEffectValue spreadPct = GetTalentValue(mage, SPELL_MAGE_IGNITE_MASTERY, EFFECT_1);
    int32 maxTargets = GetTalentValueAsInt(mage, SPELL_MAGE_IGNITE_MASTERY, EFFECT_4);
    AuraEffect const* ignite = source->GetAuraEffect(SPELL_MAGE_IGNITE, EFFECT_0, mage->GetGUID());
    if (!ignite || spreadPct <= 0 || maxTargets <= 0)
        return;

    SpellEffectValue tickDamage = ignite->GetAmount();
    int32 duration = ignite->GetBase()->GetDuration();
    SpellEffectValue spreadDamage = CalculatePct(GetRemainingIgniteDamage(mage, source), spreadPct);

    std::vector<std::pair<SpellEffectValue, Unit*>> targets;
    for (Unit* target : GetEnemiesAround(mage, source, SpreadRadius, source))
        if (mage->IsInCombatWith(target))
            targets.emplace_back(GetRemainingIgniteDamage(mage, target), target);

    std::ranges::stable_sort(targets, std::ranges::less{}, [](std::pair<SpellEffectValue, Unit*> const& target) { return target.first; });
    if (targets.size() > size_t(maxTargets))
        targets.resize(maxTargets);

    for (auto const& [remainingDamage, target] : targets)
    {
        if (remainingDamage >= spreadDamage)
            continue;

        // replaces the previous Ignite instead of adding to it
        target->RemoveAurasDueToSpell(SPELL_MAGE_IGNITE, mage->GetGUID());
        mage->CastSpell(target, SPELL_MAGE_IGNITE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, tickDamage } }
        });

        if (Aura* spreadIgnite = target->GetAura(SPELL_MAGE_IGNITE, mage->GetGUID()))
            spreadIgnite->SetDuration(duration);
    }
}
}

namespace Mage
{
static void TriggerSpellfireSphere(Unit* mage)
{
    ChrSpecialization specialization = GetSpecialization(mage);
    SpellEffIndex chanceIndex = specialization == ChrSpecialization::MageFire ? EFFECT_1 : EFFECT_0;
    if (!RollPseudoRandom(mage, SPELL_MAGE_SPELLFIRE_SPHERES, GetTalentValue(mage, SPELL_MAGE_SPELLFIRE_SPHERES, chanceIndex)))
        return;

    GiveBuff(mage, SPELL_MAGE_SPELLFIRE_SPHERE);
    if (specialization == ChrSpecialization::MageFire && mage->HasAura(SPELL_MAGE_GLORIOUS_INCANDESCENCE))
        GiveBuff(mage, SPELL_MAGE_GLORIOUS_INCANDESCENCE_BUFF);
}

static void TriggerManaCascade(Unit* mage, int32 stacks /*= 1*/)
{
    if (!mage->HasAura(SPELL_MAGE_MANA_CASCADE_TALENT))
        return;

    uint32 spellId = GetSpecialization(mage) == ChrSpecialization::MageFire ? SPELL_MAGE_MANA_CASCADE_FIRE : SPELL_MAGE_MANA_CASCADE_ARCANE;
    // stored in tenths of a percent
    GiveIndependentStacks(mage, spellId, stacks, GetSpellValue(mage, spellId, EFFECT_1) / 10);
}

static void TriggerMeteorite(Unit* mage, Unit* target, int32 count /*= 1*/)
{
    static constexpr Milliseconds MeteoriteInterval = 75ms;

    if (!mage->HasAura(SPELL_MAGE_GLORIOUS_INCANDESCENCE))
        return;

    for (int32 i = 0; i < count; ++i)
        Schedule(mage, target, MeteoriteInterval * i, [](Unit* caster, Unit* meteoriteTarget)
        {
            caster->CastSpell(meteoriteTarget->GetPosition(), SPELL_MAGE_METEORITE, TRIGGERED_FULL_MASK);
        });
}

static void TriggerExplosivePotential(Unit* mage)
{
    if (mage->HasAura(SPELL_MAGE_EXPLOSIVE_POTENTIAL_TALENT))
        GiveBuff(mage, SPELL_MAGE_EXPLOSIVE_POTENTIAL);
}
}

namespace Mage
{
// Shared by all barriers. A barrier that is cast by Imbued Warding passes its effectiveness instead of an amount
static SpellEffectValue CalculateBarrierAmount(Unit const* mage, SpellEffectValue healthPct, SpellEffectValue effectiveness)
{
    SpellEffectValue amount = CalculatePct(SpellEffectValue(mage->GetMaxHealth()), healthPct);
    if (Player const* player = mage->ToPlayer())
        AddPct(amount, player->GetRatingBonusValue(CR_VERSATILITY_DAMAGE_DONE) + player->GetTotalAuraModifier(SPELL_AURA_MOD_VERSATILITY));

    if (effectiveness > 0)
        ApplyPct(amount, effectiveness);

    return amount;
}

static void ApplyReactiveBarrier(Unit const* mage, SpellEffectValue& amount)
{
    float maxBonus = float(GetTalentValue(mage, SPELL_MAGE_REACTIVE_BARRIER, EFFECT_0));
    if (maxBonus <= 0.0f || maxBonus >= 100.0f)
        return;

    // reaches the full bonus when health is as low as the bonus is high
    AddPct(amount, maxBonus * std::clamp((100.0f - mage->GetHealthPct()) / (100.0f - maxBonus), 0.0f, 1.0f));
}

static void HandleBarrierApplied(Unit* mage, SpellInfo const* barrier)
{
    if (mage->HasAura(SPELL_MAGE_ENERGIZED_BARRIERS))
        mage->RemoveAurasWithMechanic(UI64LIT(1) << MECHANIC_SNARE);

    ChrSpecialization specialization = GetSpecialization(mage);
    uint32 imbuedBarrier = 0;
    SpellEffIndex effectivenessIndex = EFFECT_0;
    if (specialization == ChrSpecialization::MageFire && barrier->Id == SPELL_MAGE_BLAZING_BARRIER)
        imbuedBarrier = SPELL_MAGE_ICE_BARRIER;
    else if (specialization == ChrSpecialization::MageFrost && barrier->Id == SPELL_MAGE_ICE_BARRIER)
    {
        imbuedBarrier = SPELL_MAGE_BLAZING_BARRIER;
        effectivenessIndex = EFFECT_1;
    }

    if (!imbuedBarrier)
        return;

    if (SpellEffectValue effectiveness = GetTalentValue(mage, SPELL_MAGE_IMBUED_WARDING, effectivenessIndex); effectiveness > 0)
        mage->CastSpell(mage, imbuedBarrier, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, effectiveness } }
        });
}

static void HandleBarrierRemoved(Unit* mage, SpellInfo const* barrier)
{
    uint32 ownBarrier = 0;
    uint32 persistingBonus = 0;
    switch (GetSpecialization(mage))
    {
        case ChrSpecialization::MageArcane:
            ownBarrier = SPELL_MAGE_PRISMATIC_BARRIER;
            persistingBonus = SPELL_MAGE_MERELY_A_SETBACK_ARCANE;
            break;
        case ChrSpecialization::MageFire:
            ownBarrier = SPELL_MAGE_BLAZING_BARRIER;
            persistingBonus = SPELL_MAGE_MERELY_A_SETBACK_FIRE;
            break;
        case ChrSpecialization::MageFrost:
            ownBarrier = SPELL_MAGE_ICE_BARRIER;
            break;
        default:
            break;
    }

    if (barrier->Id != ownBarrier)
        return;

    if (int32 cooldownReduction = GetTalentValueAsInt(mage, SPELL_MAGE_BARRIER_DIFFUSION, EFFECT_0))
        mage->GetSpellHistory()->ModifyChargeRecoveryTime(barrier->ChargeCategoryId, -Milliseconds(cooldownReduction));

    if (persistingBonus && mage->IsAlive() && mage->HasAura(SPELL_MAGE_MERELY_A_SETBACK_TALENT))
        mage->CastSpell(mage, persistingBonus, TRIGGERED_FULL_MASK);
}

static void DealBlazingBarrierDamage(ProcEventInfo const& eventInfo)
{
    if (!eventInfo.GetDamageInfo())
        return;

    Unit* mage = eventInfo.GetDamageInfo()->GetVictim();
    Unit* attacker = eventInfo.GetDamageInfo()->GetAttacker();
    if (mage && attacker)
        mage->CastSpell(attacker, SPELL_MAGE_BLAZING_BARRIER_TRIGGER, TRIGGERED_FULL_MASK);
}
}

// 127140 - Alter Time Active
// 342247 - Alter Time Active
class spell_mage_alter_time_active : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_ALTER_TIME_AURA,
            SPELL_MAGE_ARCANE_ALTER_TIME_AURA,
        });
    }

    void RemoveAlterTimeAura(SpellEffIndex /*effIndex*/)
    {
        Unit* unit = GetCaster();
        unit->RemoveAura(SPELL_MAGE_ALTER_TIME_AURA, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
        unit->RemoveAura(SPELL_MAGE_ARCANE_ALTER_TIME_AURA, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_alter_time_active::RemoveAlterTimeAura, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 110909 - Alter Time Aura
// 342246 - Alter Time Aura
class spell_mage_alter_time_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_ALTER_TIME_VISUAL,
            SPELL_MAGE_TIME_WALK,
            SPELL_MAGE_BLINK,
            SPELL_MAGE_SHIMMER,
            SPELL_MAGE_SLIPPERY_SLINGING
        });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* unit = GetTarget();
        _health = unit->GetHealth();
        _pos = unit->GetPosition();

        if (SpellEffectValue speed = Mage::GetTalentValue(unit, SPELL_MAGE_SLIPPERY_SLINGING_TALENT, EFFECT_0); speed > 0)
            unit->CastSpell(unit, SPELL_MAGE_SLIPPERY_SLINGING, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, speed } }
            });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* unit = GetTarget();
        unit->RemoveAurasDueToSpell(SPELL_MAGE_SLIPPERY_SLINGING);

        if (unit->GetDistance(_pos) <= 100.0f && GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
        {
            unit->SetHealth(_health);
            unit->NearTeleportTo(_pos);

            if (unit->HasAura(SPELL_MAGE_TIME_WALK))
                for (uint32 blinkSpellId : { SPELL_MAGE_BLINK, SPELL_MAGE_SHIMMER })
                    unit->GetSpellHistory()->ResetCharges(sSpellMgr->AssertSpellInfo(blinkSpellId, GetCastDifficulty())->ChargeCategoryId);

            unit->CastSpell(unit, SPELL_MAGE_ALTER_TIME_VISUAL);
        }
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_mage_alter_time_aura::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_alter_time_aura::AfterRemove, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }

private:
    uint64 _health = 0;
    Position _pos;
};

// 44425 - Arcane Barrage
class spell_mage_arcane_barrage : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_ARCANE_BARRAGE_ENERGIZE,
            SPELL_MAGE_ARCANE_ORB,
            SPELL_MAGE_ARCANE_SALVO,
            SPELL_MAGE_ARCANE_SOUL_ENERGIZE,
            SPELL_MAGE_INTUITION,
            SPELL_MAGE_PRISMATIC_BOLT_BUFF,
            SPELL_MAGE_TOUCH_OF_THE_MAGI_AURA
        }) && ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_1 },
            { SPELL_MAGE_ARCANE_SOUL, EFFECT_1 },
            { SPELL_MAGE_GLORIOUS_INCANDESCENCE, EFFECT_5 },
            { SPELL_MAGE_POLISHED_FOCUS, EFFECT_1 },
            { SPELL_MAGE_SUNFURY_EXECUTION, EFFECT_1 }
        });
    }

    int32 GetSalvoStacks() const
    {
        Aura const* salvo = GetCaster()->GetAura(SPELL_MAGE_ARCANE_SALVO);
        return salvo ? salvo->GetStackAmount() : 0;
    }

    void HandleOnCast()
    {
        // The orb is launched first and its stack of Arcane Salvo already counts for this spell
        _initialSalvoStacks = GetSalvoStacks();
        if (roll_chance(float(_initialSalvoStacks * Mage::GetTalentValue(GetCaster(), SPELL_MAGE_ORB_BARRAGE, EFFECT_0))))
            GetCaster()->CastSpell(GetCaster()->GetPosition(), SPELL_MAGE_ARCANE_ORB, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .CustomArg = MageSpellModifiers{ .IsAdditional = true }
            });

        _salvoStacks = GetSalvoStacks();
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit* mage = GetCaster();
        if (victim != GetExplTargetUnit())
            ApplyPct(pctMod, GetEffectInfo(EFFECT_1).CalcValue(mage));

        AddPct(pctMod, Mage::GetTalentValue(mage, SPELL_MAGE_RESONANCE, EFFECT_0) * std::max<int64>(GetUnitTargetCountForEffect(EFFECT_0) - 1, 0));

        if (victim->HasAura(SPELL_MAGE_TOUCH_OF_THE_MAGI_AURA, mage->GetGUID()))
            AddPct(pctMod, Mage::GetTalentValue(mage, SPELL_MAGE_SUNFURY_EXECUTION, EFFECT_1));
    }

    void ConsumeArcaneCharges() const
    {
        Unit* mage = GetCaster();
        if (int32 arcaneCharges = -mage->ModifyPower(POWER_ARCANE_CHARGES, -mage->GetMaxPower(POWER_ARCANE_CHARGES), false))
            if (SpellEffectValue manaAdept = Mage::GetTalentValue(mage, SPELL_MAGE_MANA_ADEPT, EFFECT_0); manaAdept > 0)
                mage->CastSpell(mage, SPELL_MAGE_ARCANE_BARRAGE_ENERGIZE, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_FULL_MASK,
                    .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, arcaneCharges * manaAdept / 100 } }
                });
    }

    void ConsumeArcaneSalvo() const
    {
        Unit* mage = GetCaster();
        mage->RemoveAurasDueToSpell(SPELL_MAGE_INTUITION);

        if (roll_chance(float(_salvoStacks * Mage::GetTalentValue(mage, SPELL_MAGE_PRISMATIC_BOLT_1, EFFECT_0))))
            Mage::GiveBuff(mage, SPELL_MAGE_PRISMATIC_BOLT_BUFF);

        if (Aura const* arcaneSoul = mage->GetAura(SPELL_MAGE_ARCANE_SOUL))
        {
            Mage::TriggerClearcasting(mage, true);
            mage->CastSpell(mage, SPELL_MAGE_ARCANE_SOUL_ENERGIZE, TRIGGERED_FULL_MASK);
            Mage::TriggerArcaneSalvo(mage, arcaneSoul->GetEffect(EFFECT_1)->GetAmountAsInt());
        }
        else
            mage->RemoveAurasDueToSpell(SPELL_MAGE_ARCANE_SALVO);

        if (int32 stacksPerSplinter = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FORCE_OF_WILL, EFFECT_0))
            Mage::TriggerSplinter(mage, GetExplTargetUnit(), _salvoStacks / stacksPerSplinter);

        if (int32 requiredStacks = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_POLISHED_FOCUS, EFFECT_0); requiredStacks && _initialSalvoStacks >= requiredStacks)
            Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_POLISHED_FOCUS, EFFECT_1));
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        ConsumeArcaneCharges();
        ConsumeArcaneSalvo();

        Mage::RollClearcasting(mage);
        Mage::TriggerSpellfireSphere(mage);
        Mage::TriggerManaCascade(mage);
    }

    void HandleHit() const
    {
        if (GetHitUnit() != GetExplTargetUnit() || !_salvoStacks)
            return;

        // one more than promised by the tooltip
        if (int32 stacksPerMeteorite = Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_GLORIOUS_INCANDESCENCE, EFFECT_3))
            Mage::TriggerMeteorite(GetCaster(), GetHitUnit(),
                (_salvoStacks / stacksPerMeteorite + 1) * Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_GLORIOUS_INCANDESCENCE, EFFECT_5));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_arcane_barrage::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_mage_arcane_barrage::CalculateDamage);
        AfterCast += SpellCastFn(spell_mage_arcane_barrage::HandleAfterCast);
        AfterHit += SpellHitFn(spell_mage_arcane_barrage::HandleHit);
    }

    int32 _initialSalvoStacks = 0;
    int32 _salvoStacks = 0;
};

// 30451 - Arcane Blast
// 1295924 - Prismatic Bolt
class spell_mage_arcane_blast : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_PRISMATIC_BOLT, SPELL_MAGE_PRISMATIC_BOLT_BUFF, SPELL_MAGE_CUMULATIVE_POWER })
            && ValidateSpellEffect({ { SPELL_MAGE_EXPANDED_MIND, EFFECT_2 }, { SPELL_MAGE_PRISMATIC_BOLT_2, EFFECT_0 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        mage->RemoveAurasDueToSpell(SPELL_MAGE_CUMULATIVE_POWER);

        if (GetSpellInfo()->Id == SPELL_MAGE_PRISMATIC_BOLT)
        {
            mage->RemoveAurasDueToSpell(SPELL_MAGE_PRISMATIC_BOLT_BUFF);
            Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_EXPANDED_MIND, EFFECT_2));
            if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_PRISMATIC_BOLT_2, EFFECT_0))))
                Mage::TriggerClearcasting(mage);
        }
        else
        {
            Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_EXPANDED_MIND, EFFECT_0));
            Mage::TriggerSplinter(mage, GetExplTargetUnit());
            Mage::RollClearcasting(mage);
        }

        Mage::TriggerSpellfireSphere(mage);
        Mage::TriggerManaCascade(mage);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_arcane_blast::HandleAfterCast);
    }
};

// 195302 - Arcane Charge
class spell_mage_arcane_charge_clear : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_CHARGE });
    }

    void RemoveArcaneCharge(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->RemoveAurasDueToSpell(SPELL_MAGE_ARCANE_CHARGE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_arcane_charge_clear::RemoveArcaneCharge, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1449 - Arcane Explosion
class spell_mage_arcane_explosion : public SpellScript
{
    void PreventSecondCharge(SpellEffIndex effIndex)
    {
        // no longer granted by any talent
        PreventHitDefaultEffect(effIndex);
    }

    void HandleAfterCast() const
    {
        Mage::RollClearcasting(GetCaster());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_arcane_explosion::PreventSecondCharge, EFFECT_2, SPELL_EFFECT_ENERGIZE);
        AfterCast += SpellCastFn(spell_mage_arcane_explosion::HandleAfterCast);
    }
};

// 210126 - Arcane Familiar
class ArcaneFamiliarEvent : public BasicEvent
{
public:
    static constexpr float Period = 3000.0f;
    static constexpr Milliseconds AdditionalCastInterval = 75ms;

    ArcaneFamiliarEvent(Unit* mage, Trinity::unique_weak_ptr<Aura> familiar) : _mage(mage), _familiar(std::move(familiar)) { }

    Milliseconds GetInterval() const
    {
        return Milliseconds(int32(Period * _mage->m_unitData->ModCastingSpeed));
    }

    bool Execute(uint64 time, uint32 /*diff*/) override
    {
        Trinity::unique_strong_ref_ptr<Aura> familiar = _familiar.lock();
        if (!familiar || familiar->IsRemoved())
            return true;

        if (_mage->IsInCombat())
            Attack();

        _mage->m_Events.AddEvent(this, Milliseconds(time) + std::max<Milliseconds>(GetInterval(), 100ms));
        return false;
    }

private:
    void Attack() const
    {
        Unit* target = Mage::GetAttackTarget(_mage);
        if (!target || !_mage->IsInCombatWith(target))
            return;

        int32 casts = 1;
        if (_mage->HasAura(SPELL_MAGE_ARCANE_SURGE_BUFF))
            casts = std::max(casts, Mage::GetTalentValueAsInt(_mage, SPELL_MAGE_ENERGIZED_FAMILIAR, EFFECT_0));

        for (int32 i = 0; i < casts; ++i)
            Mage::CastDelayed(_mage, target, SPELL_MAGE_ARCANE_ASSAULT, AdditionalCastInterval * i);
    }

    Unit* _mage;
    Trinity::unique_weak_ptr<Aura> _familiar;
};

class spell_mage_arcane_familiar : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_ASSAULT, SPELL_MAGE_ARCANE_SURGE_BUFF, SPELL_MAGE_ENERGIZED_FAMILIAR });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* mage = GetTarget();
        ArcaneFamiliarEvent* event = new ArcaneFamiliarEvent(mage, GetAura()->GetWeakPtr());
        mage->m_Events.AddEventAtOffset(event, event->GetInterval());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mage_arcane_familiar::HandleApply, EFFECT_0, SPELL_AURA_MOD_MAX_POWER_PCT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 225119 - Arcane Assault
class spell_mage_arcane_familiar_assault : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ENERGIZED_FAMILIAR_ENERGIZE })
            && ValidateSpellEffect({ { SPELL_MAGE_ENERGIZED_FAMILIAR, EFFECT_1 }, { SPELL_MAGE_ATTUNED_FAMILIAR, EFFECT_0 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_ENERGIZED_FAMILIAR, EFFECT_1))))
            mage->CastSpell(mage, SPELL_MAGE_ENERGIZED_FAMILIAR_ENERGIZE, TRIGGERED_FULL_MASK);

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_ATTUNED_FAMILIAR, EFFECT_0))))
            Mage::TriggerSplinter(mage, GetExplTargetUnit());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_arcane_familiar_assault::HandleAfterCast);
    }
};

// 1459 - Arcane Intellect
class spell_mage_arcane_intellect : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_FAMILIAR_TALENT, SPELL_MAGE_ARCANE_FAMILIAR });
    }

    void HandleAfterCast() const
    {
        if (GetCaster()->HasAura(SPELL_MAGE_ARCANE_FAMILIAR_TALENT))
            GetCaster()->CastSpell(GetCaster(), SPELL_MAGE_ARCANE_FAMILIAR, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_arcane_intellect::HandleAfterCast);
    }
};

// 1459 - Arcane Intellect
class spell_mage_arcane_intellect_bonus : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_INSPIRED_INTELLECT, EFFECT_0 } });
    }

    void CalculateIntellect(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        // Inspired Intellect only improves the mage's own buff
        if (GetUnitOwner()->GetGUID() == GetCasterGUID())
            amount += Mage::GetTalentValue(GetUnitOwner(), SPELL_MAGE_INSPIRED_INTELLECT, EFFECT_0);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_arcane_intellect_bonus::CalculateIntellect, EFFECT_0, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE);
    }
};

// 458437 - Inspired Intellect
class spell_mage_inspired_intellect : public AuraScript
{
    void UpdateArcaneIntellect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Aura* arcaneIntellect = GetTarget()->GetAura(SPELL_MAGE_ARCANE_INTELLECT, GetTarget()->GetGUID()))
            arcaneIntellect->RecalculateAmountOfEffects();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mage_inspired_intellect::UpdateArcaneIntellect, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_inspired_intellect::UpdateArcaneIntellect, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 5143 - Arcane Missiles
class spell_mage_arcane_missiles : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CLEARCASTING_BUFF });
    }

    void HandleBeforeCast()
    {
        // Channel time is adjusted to a whole number of waves
        Player* mage = GetCaster()->ToPlayer();
        if (!mage)
            return;

        int32 duration = GetSpellInfo()->GetDuration();
        mage->ApplySpellMod(GetSpellInfo(), SpellModOp::Duration, duration, GetSpell());
        mage->ModSpellDurationTime(GetSpellInfo(), duration, GetSpell());

        int32 period = GetEffectInfo(EFFECT_0).ApplyAuraPeriod;
        mage->ApplySpellMod(GetSpellInfo(), SpellModOp::Period, period, GetSpell());
        mage->ModSpellDurationTime(GetSpellInfo(), period, GetSpell());
        if (period <= 0)
            return;

        int32 waves = std::max<int32>(std::lround(float(duration) / period), 1);
        GetSpell()->SetSpellValue({ SPELLVALUE_DURATION, waves * period + waves / 2 });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        mage->RemoveAuraFromStack(SPELL_MAGE_CLEARCASTING_BUFF);
        Mage::RollClearcasting(mage);
        Mage::TriggerSpellfireSphere(mage);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_mage_arcane_missiles::HandleBeforeCast);
        AfterCast += SpellCastFn(spell_mage_arcane_missiles::HandleAfterCast);
    }
};

class spell_mage_arcane_missiles_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_ARCANE_MISSILES_DAMAGE,
            SPELL_MAGE_CUMULATIVE_POWER,
            SPELL_MAGE_ARCANE_121_CLASS_SET_4PC,
            SPELL_MAGE_HIGH_VOLTAGE_ENERGIZE,
            SPELL_MAGE_SPELLFIRE_SALVO
        }) && ValidateSpellEffect
        ({
            { SPELL_MAGE_ARCANE_SALVO_TALENT, EFFECT_1 },
            { SPELL_MAGE_CHARGED_MISSILES, EFFECT_0 },
            { SPELL_MAGE_FOCUSING_CRYSTAL, EFFECT_1 },
            { SPELL_MAGE_HIGH_VOLTAGE, EFFECT_0 },
            { SPELL_MAGE_OVERPOWERED_MISSILES_TALENT, EFFECT_1 },
            { SPELL_MAGE_PYROCOSM, EFFECT_0 }
        });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Unit* mage = GetCaster();
        if (!mage)
            return;

        SpellEffectValue chargedMissiles = Mage::GetTalentValue(mage, SPELL_MAGE_CHARGED_MISSILES, EFFECT_0);
        MageSpellModifiers modifiers;
        if (chargedMissiles > 0 && mage->GetPower(POWER_ARCANE_CHARGES) > 0)
            AddPct(modifiers.DamagePct, chargedMissiles);

        mage->CastSpell(GetTarget(), SPELL_MAGE_ARCANE_MISSILES_DAMAGE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = modifiers });

        if (mage->HasAura(SPELL_MAGE_ARCANE_121_CLASS_SET_4PC))
            Mage::GiveBuff(mage, SPELL_MAGE_CUMULATIVE_POWER);

        int32 salvo = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_ARCANE_SALVO_TALENT, EFFECT_1);
        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_FOCUSING_CRYSTAL, EFFECT_0))))
            salvo += Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FOCUSING_CRYSTAL, EFFECT_1);

        if (mage->HasAura(SPELL_MAGE_OVERPOWERED_MISSILES))
        {
            salvo += Mage::GetTalentValueAsInt(mage, SPELL_MAGE_OVERPOWERED_MISSILES_TALENT, EFFECT_1);
            if (mage->HasAura(SPELL_MAGE_SPELLFIRE_SALVO))
                ++salvo;
        }

        Mage::TriggerArcaneSalvo(mage, salvo);

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_HIGH_VOLTAGE, EFFECT_0))))
            mage->CastSpell(mage, SPELL_MAGE_HIGH_VOLTAGE_ENERGIZE, TRIGGERED_FULL_MASK);

        if (chargedMissiles > 0 && mage->GetPower(POWER_ARCANE_CHARGES) > 0)
            Mage::ConsumeArcaneCharge(mage);

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_PYROCOSM, EFFECT_0))))
            Mage::TriggerMeteorite(mage, GetTarget());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Unit* mage = GetCaster())
            Mage::FinishArcaneMissiles(mage);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_arcane_missiles_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_arcane_missiles_aura::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 7268 - Arcane Missiles
class spell_mage_arcane_missiles_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_AETHER_ATTUNEMENT, EFFECT_1 }, { SPELL_MAGE_OVERPOWERED_MISSILES, EFFECT_1 } });
    }

    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        Unit* mage = GetCaster();
        int32 maxTargets = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_AETHER_ATTUNEMENT, EFFECT_1);
        if (AuraEffect const* overpowered = mage->GetAuraEffect(SPELL_MAGE_OVERPOWERED_MISSILES, EFFECT_1))
            maxTargets += overpowered->GetAmountAsInt();

        targets.remove(GetExplTargetUnit());
        if (targets.size() > size_t(std::max(maxTargets, 0)))
            Trinity::Containers::RandomResize(targets, std::max(maxTargets, 0));
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, Mage::GetModifiers(GetSpell()).DamagePct);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_arcane_missiles_damage::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_mage_arcane_missiles_damage::CalculateDamage);
    }
};

// 153626 - Arcane Orb
class spell_mage_arcane_orb : public SpellScript
{
    static constexpr Milliseconds OrbInterval = 150ms;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_ORB_DAMAGE }) && ValidateSpellEffect({ { SPELL_MAGE_ORB_MASTERY, EFFECT_1 }, { SPELL_MAGE_EXPANDED_MIND, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_EXPANDED_MIND, EFFECT_1));

        if (Mage::GetModifiers(GetSpell()).IsAdditional)
            return;

        Mage::RollClearcasting(mage);

        MageSpellModifiers modifiers = { .DamagePct = float(Mage::GetTalentValue(mage, SPELL_MAGE_ORB_MASTERY, EFFECT_1)), .IsAdditional = true };
        for (int32 i = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_ORB_MASTERY, EFFECT_0); i > 0; --i)
            mage->m_Events.AddEventAtOffset([mage, modifiers]
            {
                mage->CastSpell(mage->GetPosition(), SPELL_MAGE_ARCANE_ORB, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = modifiers });
            }, OrbInterval * i);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_arcane_orb::HandleAfterCast);
    }
};

// 153626 - Arcane Orb
// Id - 1612
struct at_mage_arcane_orb : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    static constexpr float LaunchDistance = 50.0f;

    void OnInitialize() override
    {
        Mage::LaunchOrb(at, LaunchDistance);
    }

    void OnCreate(Spell const* creatingSpell) override
    {
        if (creatingSpell)
            _modifiers = Mage::GetModifiers(creatingSpell);
    }

    void OnUnitEnter(Unit* unit) override
    {
        Unit* mage = at->GetCaster();
        if (!mage || !mage->IsValidAttackTarget(unit))
            return;

        mage->CastSpell(unit, SPELL_MAGE_ARCANE_ORB_DAMAGE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = _modifiers });

        int32 splinters = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPLINTERING_ORBS, EFFECT_3);
        if (splinters > 0 && _splinters < Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPLINTERING_ORBS, EFFECT_0))
        {
            _splinters += splinters;
            Mage::TriggerSplinter(mage, unit, splinters);
        }
    }

private:
    MageSpellModifiers _modifiers;
    int32 _splinters = 0;
};

// 153640 - Arcane Orb
class spell_mage_arcane_orb_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, Mage::GetModifiers(GetSpell()).DamagePct);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_mage_arcane_orb_damage::CalculateDamage);
    }
};

// 448659 - Arcane Phoenix
class spell_mage_arcane_phoenix : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_SPELLFIRE_SPHERE, SPELL_MAGE_ARCANE_SOUL, SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS })
            && ValidateSpellEffect({ { SPELL_MAGE_MEMORY_OF_ALAR, EFFECT_1 }, { SPELL_MAGE_ASHES_OF_INSPIRATION, EFFECT_1 } });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* mage = GetTarget();

        // consumes all spheres to cast more powerful spells
        if (mage->HasAura(SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS))
        {
            if (Aura const* spheres = mage->GetAura(SPELL_MAGE_SPELLFIRE_SPHERE))
                _exceptionalSpells = spheres->GetStackAmount();

            mage->RemoveAurasDueToSpell(SPELL_MAGE_SPELLFIRE_SPHERE);
        }

        // stays as long as this aura, its duration depends on the spell that summons it and can be extended
        if (Creature* phoenix = FindPhoenix())
            if (TempSummon* summon = phoenix->ToTempSummon())
                summon->SetTempSummonType(TEMPSUMMON_MANUAL_DESPAWN);

        StealSpell();
        CastRandomSpell();
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        CastRandomSpell();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Creature* phoenix = FindPhoenix())
            phoenix->DespawnOrUnsummon();

        Unit* mage = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            StealSpell();

        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || Mage::GetSpecialization(mage) != ChrSpecialization::MageArcane)
            return;

        // Hyperthermia of fire mages is triggered by Combustion
        if (int32 duration = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_MEMORY_OF_ALAR, EFFECT_0))
            mage->CastSpell(mage, SPELL_MAGE_ARCANE_SOUL, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
            });
    }

    Creature* FindPhoenix() const
    {
        for (Unit* controlled : GetTarget()->m_Controlled)
            if (controlled->GetEntry() == NPC_MAGE_ARCANE_PHOENIX)
                return controlled->ToCreature();

        return nullptr;
    }

    // Lessons in Debilitation, prefers the target of the mage
    void StealSpell() const
    {
        static constexpr float StealRange = 40.0f;

        Unit* mage = GetTarget();
        if (!mage->HasAura(SPELL_MAGE_LESSONS_IN_DEBILITATION))
            return;

        std::vector<Unit*> targets = Mage::GetEnemiesAround(mage, mage, StealRange);
        std::erase_if(targets, [&](Unit const* target)
        {
            if (!mage->IsInCombatWith(target))
                return true;

            DispelChargesList stealable;
            target->GetDispellableAuraList(mage, SpellInfo::GetDispelMask(DISPEL_MAGIC), stealable);
            return std::ranges::none_of(stealable, [](DispelableAura const& aura) { return !aura.GetAura()->GetSpellInfo()->HasAttribute(SPELL_ATTR4_CANNOT_BE_STOLEN); });
        });

        if (targets.empty())
            return;

        auto selected = std::ranges::find(targets, mage->GetTarget(), [](Unit const* target) { return target->GetGUID(); });
        mage->CastSpell(selected != targets.end() ? *selected : targets.front(), SPELL_MAGE_SPELLSTEAL, TRIGGERED_FULL_MASK);
    }

    void CastRandomSpell()
    {
        static constexpr std::array<uint32, 2> SingleTargetSpells = { SPELL_MAGE_PHOENIX_ARCANE_BARRAGE, SPELL_MAGE_PHOENIX_PYROBLAST };
        static constexpr std::array<uint32, 3> AreaSpells = { SPELL_MAGE_PHOENIX_ARCANE_BARRAGE, SPELL_MAGE_PHOENIX_FLAMESTRIKE, SPELL_MAGE_PHOENIX_METEORITE };
        static constexpr std::array<uint32, 3> ExceptionalSpells = { SPELL_MAGE_PHOENIX_ARCANE_SURGE, SPELL_MAGE_PHOENIX_GREATER_PYROBLAST, SPELL_MAGE_PHOENIX_METEORITE };
        static constexpr float AttackRange = 40.0f;
        static constexpr int32 ExceptionalMeteorites = 4;
        static constexpr Milliseconds MeteoriteInterval = 75ms;

        Unit* mage = GetTarget();
        Creature* phoenix = FindPhoenix();
        if (!phoenix)
            return;

        std::vector<Unit*> targets = Mage::GetEnemiesAround(mage, mage, AttackRange);
        std::erase_if(targets, [&](Unit const* target) { return !mage->IsInCombatWith(target); });
        if (targets.empty())
        {
            Unit* target = Mage::GetAttackTarget(mage);
            if (!target)
                return;

            targets.push_back(target);
        }

        bool exceptional = _castCount++ % 2 == 1 && _exceptionalSpells > 0;
        uint32 spellId = 0;
        if (exceptional)
        {
            --_exceptionalSpells;
            spellId = Trinity::Containers::SelectRandomContainerElement(ExceptionalSpells);
        }
        else if (targets.size() > 1)
            spellId = Trinity::Containers::SelectRandomContainerElement(AreaSpells);
        else
            spellId = Trinity::Containers::SelectRandomContainerElement(SingleTargetSpells);

        Unit* target = Trinity::Containers::SelectRandomContainerElement(targets);
        if (spellId == SPELL_MAGE_PHOENIX_METEORITE)
        {
            for (int32 i = 0; i < (exceptional ? ExceptionalMeteorites : 1); ++i)
                Mage::Schedule(phoenix, target, MeteoriteInterval * i, [](Unit* caster, Unit* meteoriteTarget)
                {
                    caster->CastSpell(meteoriteTarget->GetPosition(), SPELL_MAGE_PHOENIX_METEORITE, TRIGGERED_FULL_MASK);
                });
        }
        else if (spellId == SPELL_MAGE_PHOENIX_FLAMESTRIKE)
            phoenix->CastSpell(target->GetPosition(), spellId, TRIGGERED_FULL_MASK);
        else
            phoenix->CastSpell(target, spellId, TRIGGERED_FULL_MASK);

        if (mage->HasAura(SPELL_MAGE_ASHES_OF_INSPIRATION))
        {
            int32 stacks = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_ASHES_OF_INSPIRATION, EFFECT_0);
            if (exceptional)
                stacks += Mage::GetTalentValueAsInt(mage, SPELL_MAGE_ASHES_OF_INSPIRATION, EFFECT_1);
            Mage::TriggerManaCascade(mage, stacks);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mage_arcane_phoenix::HandleApply, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_arcane_phoenix::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_arcane_phoenix::HandleRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    uint32 _castCount = 0;
    int32 _exceptionalSpells = 0;
};

// 1241462 - Arcane Pulse
// 1243460 - Arcane Pulse (Reverberate)
class spell_mage_arcane_pulse : public SpellScript
{
    static constexpr Milliseconds ReverberateDelay = 500ms;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_PULSE_ECHO, SPELL_MAGE_ARCANE_PULSE_ENERGIZE, SPELL_MAGE_CUMULATIVE_POWER })
            && ValidateSpellEffect({ { SPELL_MAGE_REVERBERATE, EFFECT_0 }, { SPELL_MAGE_EXPANDED_MIND, EFFECT_0 } });
    }

    void SelectTarget(std::list<WorldObject*>& targets)
    {
        // additional effects are directed towards one of targets
        if (!targets.empty())
            _randomTarget = Trinity::Containers::SelectRandomContainerElement(targets)->GetGUID();

        _targetCount = targets.size();
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        Mage::AddArcaneCharge(mage, std::min<int32>(_targetCount, mage->GetMaxPower(POWER_ARCANE_CHARGES)));

        // the echo benefits from Cumulative Power but does not consume it
        if (GetSpellInfo()->Id == SPELL_MAGE_ARCANE_PULSE_ECHO)
            return;

        mage->RemoveAurasDueToSpell(SPELL_MAGE_CUMULATIVE_POWER);
        Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_EXPANDED_MIND, EFFECT_0));

        if (Unit* target = ObjectAccessor::GetUnit(*mage, _randomTarget))
        {
            Mage::TriggerSplinter(mage, target);
            if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_REVERBERATE, EFFECT_0))))
                Mage::CastDelayed(mage, target, SPELL_MAGE_ARCANE_PULSE_ECHO, ReverberateDelay);
        }

        Mage::RollClearcasting(mage);
        Mage::TriggerSpellfireSphere(mage);
        Mage::TriggerManaCascade(mage);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_arcane_pulse::SelectTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_mage_arcane_pulse::HandleAfterCast);
    }

    ObjectGuid _randomTarget;
    size_t _targetCount = 0;
};

// 365350 - Arcane Surge
class spell_mage_arcane_surge : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ARCANE_SURGE_BUFF, SPELL_MAGE_ARCANE_SURGE_ENERGIZE, SPELL_MAGE_ARCANE_PHOENIX })
            && ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_1 },
            { SPELL_MAGE_MANA_BOMB, EFFECT_0 },
            { SPELL_MAGE_SPELLFIRE_SPHERE, EFFECT_2 },
            { SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS, EFFECT_0 },
            { SPELL_MAGE_SPLINTERSTORM, EFFECT_0 }
        });
    }

    void SnapshotMana()
    {
        _manaPct = GetCaster()->GetPowerPct(POWER_MANA);
    }

    void HandleOnCast()
    {
        Unit* mage = GetCaster();
        Mage::TriggerSplinter(mage, GetExplTargetUnit(), Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPLINTERSTORM, EFFECT_0));

        Aura const* spheres = mage->GetAura(SPELL_MAGE_SPELLFIRE_SPHERE);
        int32 sphereCount = spheres ? spheres->GetStackAmount() : 0;

        int32 duration = sSpellMgr->AssertSpellInfo(SPELL_MAGE_ARCANE_SURGE_BUFF, GetCastDifficulty())->GetDuration();
        if (sphereCount)
            duration += sphereCount * int32(std::lround(Mage::GetSpellValue(mage, SPELL_MAGE_SPELLFIRE_SPHERE, EFFECT_2)));

        SpellEffectValue damageBonus = Mage::GetSpellValue(mage, SPELL_MAGE_ARCANE_SURGE_BUFF, EFFECT_0)
            + sphereCount * Mage::GetTalentValue(mage, SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS, EFFECT_0);

        mage->CastSpell(mage, SPELL_MAGE_ARCANE_SURGE_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides =
            {
                { SPELLVALUE_DURATION, duration },
                { SPELLVALUE_BASE_POINT0, damageBonus },
                { SPELLVALUE_BASE_POINT1, damageBonus }
            }
        });

        Mage::TriggerClearcasting(mage);
        Mage::SummonArcanePhoenix(mage, Milliseconds(duration));
        Mage::TriggerSpellfireSphere(mage);
        Mage::TriggerExplosivePotential(mage);
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        SpellEffectValue maxMultiplier = GetEffectInfo(EFFECT_1).CalcValue(GetCaster());
        AddPct(maxMultiplier, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_MANA_BOMB, EFFECT_0));
        pctMod *= 1.0f + CalculatePct(float(maxMultiplier) - 1.0f, _manaPct);
    }

    void HandleHit() const
    {
        if (GetHitUnit() == GetExplTargetUnit())
            GetCaster()->CastSpell(GetCaster(), SPELL_MAGE_ARCANE_SURGE_ENERGIZE, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_mage_arcane_surge::SnapshotMana);
        OnCast += SpellCastFn(spell_mage_arcane_surge::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_mage_arcane_surge::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_arcane_surge::HandleHit);
    }

    float _manaPct = 0.0f;
};

// 235313 - Blazing Barrier
class spell_mage_blazing_barrier : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_BLAZING_BARRIER_TRIGGER }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        amount = Mage::CalculateBarrierAmount(GetUnitOwner(), GetEffectInfo(EFFECT_1).CalcValue(GetCaster()), amount);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierApplied(GetTarget(), GetSpellInfo());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierRemoved(GetTarget(), GetSpellInfo());
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& /*dmgInfo*/, uint32& absorbAmount) const
    {
        SpellEffectValue healPct = Mage::GetTalentValue(GetTarget(), SPELL_MAGE_IMPROVED_BLAZING_BARRIER, EFFECT_0);
        if (healPct <= 0)
            return;

        HealInfo healInfo(GetTarget(), GetTarget(), uint32(CalculatePct(SpellEffectValue(absorbAmount), healPct)), GetSpellInfo(), GetSpellInfo()->GetSchoolMask());
        Unit::DealHeal(healInfo);
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Mage::DealBlazingBarrierDamage(eventInfo);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_blazing_barrier::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        AfterEffectApply += AuraEffectApplyFn(spell_mage_blazing_barrier::HandleApply, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_blazing_barrier::HandleRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        AfterEffectAbsorb += AuraEffectAbsorbFn(spell_mage_blazing_barrier::HandleAbsorb, EFFECT_0);
        OnProc += AuraProcFn(spell_mage_blazing_barrier::HandleProc);
    }
};

// 1953 - Blink
// 212653 - Shimmer
class spell_mage_blink : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_BLAST_WAVE,
            SPELL_MAGE_EXPLOSIVE_POTENTIAL,
            SPELL_MAGE_LOOK_AGAIN,
            SPELL_MAGE_MIRROR_IMAGE_SUMMON,
            SPELL_MAGE_REFLECTION_AURA,
            SPELL_MAGE_REFLECTION_TALENT
        });
    }

    // Everything here happens at the position that mage is about to leave
    void HandleOnCast() const
    {
        Unit* mage = GetCaster();
        if (mage->HasAura(SPELL_MAGE_EXPLOSIVE_POTENTIAL))
            mage->CastSpell(mage, SPELL_MAGE_BLAST_WAVE, TRIGGERED_FULL_MASK);

        if (mage->IsInCombat() && mage->HasAura(SPELL_MAGE_LOOK_AGAIN))
            mage->CastSpell(mage->GetPosition(), SPELL_MAGE_MIRROR_IMAGE_SUMMON, TRIGGERED_FULL_MASK);

        if (mage->HasAura(SPELL_MAGE_REFLECTION_TALENT))
        {
            mage->RemoveAurasDueToSpell(SPELL_MAGE_REFLECTION_AURA);
            Mage::ReplaceAbility(mage, SPELL_MAGE_REFLECTION_AURA, GetSpellInfo()->Id);
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_blink::HandleOnCast);
    }
};

// 190356 - Blizzard
// 1248829 - Blizzard
// 4658 - AreaTrigger Create Properties
struct areatrigger_mage_blizzard : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    static constexpr Milliseconds TICK_PERIOD = 1s;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        // haste makes it end sooner instead of dealing more damage
        float haste = caster->m_unitData->ModCastingSpeed;
        at->SetDuration(int32(at->GetDuration() * haste));

        Milliseconds period = std::max(Milliseconds(int32(TICK_PERIOD.count() * haste)), 1ms);
        _scheduler.Schedule(0s, [this, period](TaskContext& task)
        {
            if (Unit* mage = at->GetCaster())
                mage->CastSpell(at->GetPosition(), SPELL_MAGE_BLIZZARD_DAMAGE, TRIGGERED_FULL_MASK);

            task.Repeat(period);
        });
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 190357 - Blizzard (Damage)
class spell_mage_blizzard_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_BLIZZARD_SLOW, SPELL_MAGE_FREEZING_WINDS, SPELL_MAGE_FREEZING_WINDS_DEBUFF });
    }

    void HandleHit() const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_BLIZZARD_SLOW, Mage::BuffTriggerFlags);

        if (GetCaster()->HasAura(SPELL_MAGE_FREEZING_WINDS))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_FREEZING_WINDS_DEBUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_blizzard_damage::HandleHit);
    }
};

// 198063 - Burning Determination
class spell_mage_burning_determination : public AuraScript
{
    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (SpellInfo const* spellInfo = eventInfo.GetSpellInfo())
            if (spellInfo->GetAllEffectsMechanicMask() & ((1 << MECHANIC_INTERRUPT) | (1 << MECHANIC_SILENCE)))
                return true;

        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_burning_determination::CheckProc);
    }
};

// 86949 - Cauterize
class spell_mage_cauterize : public SpellScript
{
    void SuppressSpeedBuff(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_mage_cauterize::SuppressSpeedBuff, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

class spell_mage_cauterize_AuraScript : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } }) && ValidateSpellInfo
        ({
            SPELL_MAGE_CAUTERIZE_DOT,
            SPELL_MAGE_CAUTERIZED,
            SPELL_MAGE_FROST_NOVA,
            spellInfo->GetEffect(EFFECT_2).TriggerSpell
        });
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        AuraEffect const* effect1 = GetEffect(EFFECT_1);
        if (!effect1 ||
            !GetTargetApplication()->HasEffect(EFFECT_1) ||
            dmgInfo.GetDamage() < GetTarget()->GetHealth() ||
            dmgInfo.GetDamage() > GetTarget()->GetMaxHealth() * 2 ||
            GetTarget()->HasAura(SPELL_MAGE_CAUTERIZED))
        {
            absorbAmount = 0;
            return;
        }

        PreventDefaultAction();
        Unit* mage = GetTarget();
        mage->SetHealth(mage->CountPctFromMaxHealth(effect1->GetAmount()));
        mage->CastSpell(mage, GetEffectInfo(EFFECT_2).TriggerSpell, TRIGGERED_FULL_MASK);
        if (!mage->HasAura(SPELL_MAGE_MERELY_A_SETBACK_TALENT))
            mage->CastSpell(mage, SPELL_MAGE_CAUTERIZE_DOT, TRIGGERED_FULL_MASK);
        mage->CastSpell(mage, SPELL_MAGE_CAUTERIZED, TRIGGERED_FULL_MASK);

        // Flame and Frost
        if (int32 maxCooldownMinutes = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FLAME_AND_FROST, EFFECT_0))
        {
            uint32 maxCooldown = Minutes(maxCooldownMinutes) / 1ms;
            mage->GetSpellHistory()->ResetCooldowns([&](SpellHistory::CooldownEntry const& cooldown)
            {
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(cooldown.SpellId, GetCastDifficulty());
                return spellInfo && spellInfo->SpellFamilyName == SPELLFAMILY_MAGE && spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_FROST
                    && std::max(spellInfo->RecoveryTime, spellInfo->CategoryRecoveryTime) < maxCooldown;
            }, true);
            mage->GetSpellHistory()->ResetCharges(sSpellMgr->AssertSpellInfo(SPELL_MAGE_FROST_NOVA, GetCastDifficulty())->ChargeCategoryId);
        }
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbOverkillFn(spell_mage_cauterize_AuraScript::HandleAbsorb, EFFECT_0);
    }
};

// 1254024 - Cinderstorm
class spell_mage_cinderstorm : public SpellScript
{
    static constexpr float SpreadRadius = 10.0f;
    static constexpr int32 SpreadEffectiveness = 2;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_IGNITE, SPELL_MAGE_IGNITE_MASTERY }) && ValidateSpellEffect({ { SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_4 } });
    }

    void HandleHit() const
    {
        // Also applies Ignite to another enemy
        Unit* mage = GetCaster();
        std::vector<Unit*> targets = Mage::GetEnemiesAround(mage, GetHitUnit(), SpreadRadius, GetHitUnit());
        std::erase_if(targets, [&](Unit const* target) { return !mage->IsInCombatWith(target); });
        Trinity::Containers::RandomResize(targets, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_2));
        for (Unit* target : targets)
            Mage::ApplyIgnite(mage, target, SpellEffectValue(GetHitDamage()) * SpreadEffectiveness, GetSpellInfo(), GetSpell());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_cinderstorm::HandleHit);
    }
};

// 235219 - Cold Snap
class spell_mage_cold_snap : public SpellScript
{
    static constexpr std::array<uint32, 5> SpellsToReset =
    {
        SPELL_MAGE_CONE_OF_COLD,
        SPELL_MAGE_FROST_NOVA,
        SPELL_MAGE_ICE_BARRIER,
        SPELL_MAGE_ICE_BLOCK,
        SPELL_MAGE_ICE_COLD
    };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(SpellsToReset);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        for (uint32 spellId : SpellsToReset)
        {
            if (uint32 chargeCategoryId = sSpellMgr->AssertSpellInfo(spellId, GetCastDifficulty())->ChargeCategoryId)
                GetCaster()->GetSpellHistory()->ResetCharges(chargeCategoryId);
            GetCaster()->GetSpellHistory()->ResetCooldown(spellId, true);
        }
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_cold_snap::HandleDummy, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 190319 - Combustion
class spell_mage_combustion : public AuraScript
{
    static constexpr float BurnoutRadius = 60.0f;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_ARCANE_PHOENIX,
            SPELL_MAGE_BURNOUT_DAMAGE,
            SPELL_MAGE_FIERY_RUSH,
            SPELL_MAGE_FIRE_BLAST,
            SPELL_MAGE_HYPERTHERMIA,
            SPELL_MAGE_SLOW_BURN,
            SPELL_MAGE_BURN_IT_ALL
        }) && ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_4 },
            { SPELL_MAGE_SPELLFIRE_SPHERE, EFFECT_2 },
            { SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS, EFFECT_1 },
            { SPELL_MAGE_MEMORY_OF_ALAR, EFFECT_1 }
        });
    }

    bool Load() override
    {
        if (!GetCaster() || !GetCaster()->IsPlayer())
            return false;

        if (Aura const* spheres = GetCaster()->GetAura(SPELL_MAGE_SPELLFIRE_SPHERE))
            _spheres = spheres->GetStackAmount();
        return true;
    }

    void CalculateMasteryBonus(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* mage = GetUnitOwner()->ToPlayer();
        amount = CalculatePct(SpellEffectValue(mage->m_activePlayerData->CombatRatings[CR_CRIT_SPELL]), Mage::GetTalentValue(mage, SPELL_MAGE_SLOW_BURN, EFFECT_0));
    }

    void CalculateDamageBonus(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        Player const* mage = GetUnitOwner()->ToPlayer();
        amount += _spheres * Mage::GetTalentValue(mage, SPELL_MAGE_CODEX_OF_THE_SUNSTRIDERS, EFFECT_1);
        if (_damageBonusEnabled)
            amount += CalculatePct(SpellEffectValue(mage->m_activePlayerData->SpellCritPercentage), Mage::GetTalentValue(mage, SPELL_MAGE_BURN_IT_ALL, EFFECT_0));
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* mage = GetTarget();
        if (_spheres)
            Mage::ExtendDuration(GetAura(), Milliseconds(_spheres * int32(std::lround(Mage::GetSpellValue(mage, SPELL_MAGE_SPELLFIRE_SPHERE, EFFECT_2)))));

        if (mage->HasAura(SPELL_MAGE_FIERY_RUSH_TALENT))
            mage->CastSpell(mage, SPELL_MAGE_FIERY_RUSH, TRIGGERED_FULL_MASK);

        if (spell_mage_talent_state* firedUp = Mage::GetTalentState(mage, SPELL_MAGE_FIRED_UP_1))
            firedUp->Counter = 0;

        uint32 chargeCategory = sSpellMgr->AssertSpellInfo(SPELL_MAGE_FIRE_BLAST, GetCastDifficulty())->ChargeCategoryId;
        for (int32 i = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPONTANEOUS_COMBUSTION, EFFECT_0); i > 0; --i)
            mage->GetSpellHistory()->RestoreCharge(chargeCategory);

        Mage::SummonArcanePhoenix(mage, Milliseconds(GetDuration()));
        Mage::TriggerExplosivePotential(mage);
        UpdateFiresIre(mage);
    }

    static void UpdateFiresIre(Unit* mage)
    {
        if (AuraEffect* firesIre = mage->GetAuraEffect(SPELL_MAGE_FIRES_IRE, EFFECT_1))
            firesIre->RecalculateAmount();
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        _damageBonusEnabled = true;
        for (SpellEffIndex effIndex : { EFFECT_1, EFFECT_2, EFFECT_3 })
            if (AuraEffect* effect = GetEffect(effIndex))
                effect->RecalculateAmount();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* mage = GetTarget();
        mage->RemoveAurasDueToSpell(SPELL_MAGE_FIERY_RUSH);
        UpdateFiresIre(mage);

        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (SpellEffectValue burnoutPct = Mage::GetTalentValue(mage, SPELL_MAGE_BURNOUT, EFFECT_0); burnoutPct > 0)
        {
            for (Unit* target : Mage::GetEnemiesAround(mage, mage, BurnoutRadius))
            {
                SpellEffectValue damage = CalculatePct(Mage::GetRemainingIgniteDamage(mage, target), burnoutPct);
                if (damage >= 1)
                    mage->CastSpell(target, SPELL_MAGE_BURNOUT_DAMAGE, CastSpellExtraArgsInit{
                        .TriggerFlags = TRIGGERED_FULL_MASK,
                        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
                    });
            }
        }

        if (int32 duration = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_MEMORY_OF_ALAR, EFFECT_1))
            mage->CastSpell(mage, SPELL_MAGE_HYPERTHERMIA, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
            });
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_combustion::CalculateMasteryBonus, EFFECT_1, SPELL_AURA_MOD_RATING);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_combustion::CalculateDamageBonus, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_combustion::CalculateDamageBonus, EFFECT_3, SPELL_AURA_ADD_PCT_MODIFIER);
        AfterEffectApply += AuraEffectApplyFn(spell_mage_combustion::HandleApply, EFFECT_4, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_combustion::HandlePeriodic, EFFECT_4, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_combustion::HandleRemove, EFFECT_4, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    int32 _spheres = 0;
    bool _damageBonusEnabled = false;
};

class CometStormEvent : public BasicEvent
{
public:
    static constexpr uint8 Comets = 7;
    static constexpr Milliseconds Interval = 200ms;

    CometStormEvent(Unit* caster, ObjectGuid originalCastId, Position const& dest) : _caster(caster), _originalCastId(originalCastId), _dest(dest), _count(0) { }

    bool Execute(uint64 time, uint32 /*diff*/) override
    {
        Position destPosition = {_dest.GetPositionX() + frand(-3.0f, 3.0f), _dest.GetPositionY() + frand(-3.0f, 3.0f), _dest.GetPositionZ()};
        _caster->CastSpell(destPosition, SPELL_MAGE_COMET_STORM_VISUAL,
            CastSpellExtraArgs(TRIGGERED_IGNORE_CAST_IN_PROGRESS).SetOriginalCastId(_originalCastId));
        ++_count;

        if (_count >= Comets)
            return true;

        _caster->m_Events.AddEvent(this, Milliseconds(time) + Interval);
        return false;
    }

private:
    Unit* _caster;
    ObjectGuid _originalCastId;
    Position _dest;
    uint8 _count;
};

// 153595 - Comet Storm (launch)
class spell_mage_comet_storm : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_COMET_STORM_VISUAL, SPELL_MAGE_COMET_STORM_OVERRIDE, SPELL_MAGE_ISOTHERMIC_CORE, SPELL_MAGE_METEOR_AREATRIGGER });
    }

    void EffectHit(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->m_Events.AddEventAtOffset(new CometStormEvent(GetCaster(), GetSpell()->m_castId, *GetHitDest()), 1ms);

        if (GetCaster()->HasAura(SPELL_MAGE_ISOTHERMIC_CORE))
            GetCaster()->CastSpell(*GetHitDest(), SPELL_MAGE_METEOR_AREATRIGGER, TRIGGERED_FULL_MASK);
    }

    void HandleAfterCast() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_MAGE_COMET_STORM_OVERRIDE);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_comet_storm::EffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(spell_mage_comet_storm::HandleAfterCast);
    }
};

// 228601 - Comet Storm (damage)
class spell_mage_comet_storm_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_COMET_STORM_DAMAGE, SPELL_MAGE_ISOTHERMIC_COMET_STORM_DAMAGE });
    }

    void HandleEffectHitTarget(SpellEffIndex /*effIndex*/)
    {
        // Isothermic Core of fire mages
        uint32 spellId = Mage::GetSpecialization(GetCaster()) == ChrSpecialization::MageFire ? SPELL_MAGE_ISOTHERMIC_COMET_STORM_DAMAGE : SPELL_MAGE_COMET_STORM_DAMAGE;
        GetCaster()->CastSpell(*GetHitDest(), spellId,
            CastSpellExtraArgs(TRIGGERED_IGNORE_CAST_IN_PROGRESS).SetOriginalCastId(GetSpell()->m_originalCastId));
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_comet_storm_damage::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 153596 - Comet Storm (damage)
// 438607 - Meteor (Isothermic Core)
class spell_mage_comet_storm_shatter : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_SHATTER, EFFECT_4 } })
            && ValidateSpellInfo({ SPELL_MAGE_FREEZING, SPELL_MAGE_SHATTER_DAMAGE, SPELL_MAGE_ELEMENTAL_CONDUIT });
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        if (GetSpellInfo()->Id == SPELL_MAGE_ISOTHERMIC_METEOR && mage->HasAura(SPELL_MAGE_ELEMENTAL_CONDUIT))
            Mage::ApplyMoltenChill(mage, GetHitUnit(), GetHitDamage());

        Mage::ShatterFreezing(mage, GetHitUnit(), Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SHATTER, EFFECT_4));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_comet_storm_shatter::HandleHit);
    }
};

// 120 - Cone of Cold
class spell_mage_cone_of_cold : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CONE_OF_COLD_SLOW, SPELL_MAGE_FREEZING_COLD_TALENT, SPELL_MAGE_FREEZING_COLD_ROOT });
    }

    void HandleSlow(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), GetCaster()->HasAura(SPELL_MAGE_FREEZING_COLD_TALENT) ? SPELL_MAGE_FREEZING_COLD_ROOT : SPELL_MAGE_CONE_OF_COLD_SLOW, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_cone_of_cold::HandleSlow, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1247090 - Cone of Frost (attached to 120 - Cone of Cold and 157997 - Ice Nova)
class spell_mage_cone_of_frost : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_CONE_OF_FROST, EFFECT_1 } }) && ValidateSpellInfo({ SPELL_MAGE_FREEZING });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_MAGE_CONE_OF_FROST);
    }

    void HandleHit()
    {
        if (_targets++ < Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_CONE_OF_FROST, EFFECT_1))
            Mage::ApplyFreezing(GetCaster(), GetHitUnit(), Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_CONE_OF_FROST, EFFECT_0));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_cone_of_frost::HandleHit);
    }

    int32 _targets = 0;
};

// 190336 - Conjure Refreshment
class spell_mage_conjure_refreshment : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_CONJURE_REFRESHMENT,
            SPELL_MAGE_CONJURE_REFRESHMENT_TABLE
        });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Player* caster = GetCaster()->ToPlayer())
        {
            Group* group = caster->GetGroup();
            if (group)
                caster->CastSpell(caster, SPELL_MAGE_CONJURE_REFRESHMENT_TABLE, true);
            else
                caster->CastSpell(caster, SPELL_MAGE_CONJURE_REFRESHMENT, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_conjure_refreshment::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1247025 - Deep Shatter
class spell_mage_deep_shatter : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (Player const* player = GetUnitOwner()->ToPlayer())
            amount = CalculatePct(SpellEffectValue(player->m_activePlayerData->SpellCritPercentage), GetEffectInfo(EFFECT_0).CalcValue(player));
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (AuraEffect* critDamage = GetEffect(EFFECT_1))
            critDamage->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_deep_shatter::CalculateAmount, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_deep_shatter::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1236209 - Glacial Spike
class spell_mage_duality_glacial_spike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_DUALITY_GLACIAL_SPIKE_DAMAGE });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_DUALITY_GLACIAL_SPIKE_DAMAGE, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_duality_glacial_spike::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1262863 - Pyroblast (Duality)
class spell_mage_duality_pyroblast : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ELEMENTAL_CONDUIT, SPELL_MAGE_MOLTEN_CHILL_IGNITE });
    }

    void HandleHit() const
    {
        if (GetCaster()->HasAura(SPELL_MAGE_ELEMENTAL_CONDUIT))
            Mage::ApplyMoltenChill(GetCaster(), GetHitUnit(), GetHitDamage());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_duality_pyroblast::HandleHit);
    }
};

// 321387 - Enlightened
class spell_mage_enlightened : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ENLIGHTENED_AURA });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_ENLIGHTENED_AURA, TRIGGERED_FULL_MASK);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_MAGE_ENLIGHTENED_AURA);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mage_enlightened::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_enlightened::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1217242 - Enlightened
class spell_mage_enlightened_aura : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_4 } });
    }

    void CalculateDamageBonus(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = CalculatePct(GetEffectInfo(EFFECT_1).CalcValue(GetUnitOwner()), GetUnitOwner()->GetPowerPct(POWER_MANA));
    }

    void CalculateManaRegenBonus(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = CalculatePct(GetEffectInfo(EFFECT_2).CalcValue(GetUnitOwner()), 100.0f - GetUnitOwner()->GetPowerPct(POWER_MANA));
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        for (SpellEffIndex effIndex : { EFFECT_3, EFFECT_4 })
            if (AuraEffect* effect = GetEffect(effIndex))
                effect->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_enlightened_aura::CalculateDamageBonus, EFFECT_3, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_enlightened_aura::CalculateManaRegenBonus, EFFECT_4, SPELL_AURA_MOD_POWER_REGEN_PERCENT);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_enlightened_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 410939 - Ethereal Blink
class spell_mage_ethereal_blink : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_BLINK, SPELL_MAGE_SHIMMER });
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& procInfo)
    {
        PreventDefaultAction();

        // this proc only works for players because teleport relocation happens after an ACK
        GetTarget()->CastSpell(*procInfo.GetProcSpell()->m_targets.GetDst(), aurEff->GetSpellEffectInfo().TriggerSpell, CastSpellExtraArgs(aurEff)
            .SetTriggeringSpell(procInfo.GetProcSpell())
            .SetCustomArg(GetTarget()->GetPosition()));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_ethereal_blink::HandleProc, EFFECT_1, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 410941 - Ethereal Blink
class spell_mage_ethereal_blink_triggered : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_BLINK, SPELL_MAGE_SHIMMER, SPELL_MAGE_SLOW })
            && ValidateSpellEffect({ { SPELL_MAGE_ETHEREAL_BLINK, EFFECT_3 } });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Position const* src = std::any_cast<Position>(&GetSpell()->m_customArg);
        WorldLocation const* dst = GetExplTargetDest();
        if (!src || !dst)
        {
            targets.clear();
            return;
        }

        targets.remove_if([&](WorldObject* target)
        {
            return !target->IsInBetween(*src, *dst, (target->GetCombatReach() + GetCaster()->GetCombatReach()) / 2.0f);
        });

        AuraEffect const* reductionEffect = GetCaster()->GetAuraEffect(SPELL_MAGE_ETHEREAL_BLINK, EFFECT_2);
        if (!reductionEffect)
            return;

        FloatSeconds reduction = FloatSeconds(reductionEffect->GetAmount()) * targets.size();

        if (AuraEffect const* cap = GetCaster()->GetAuraEffect(SPELL_MAGE_ETHEREAL_BLINK, EFFECT_3))
            if (reduction > FloatSeconds(cap->GetAmount()))
                reduction = FloatSeconds(cap->GetAmount());

        if (reduction > 0s)
        {
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_MAGE_BLINK, -duration_cast<SpellHistory::Duration>(reduction));
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_MAGE_SHIMMER, -duration_cast<SpellHistory::Duration>(reduction));
        }
    }

    void TriggerSlow(SpellEffIndex /*effIndex*/)
    {
        SpellEffectValue effectivenessPct = 100;
        if (AuraEffect const* effectivenessEffect = GetCaster()->GetAuraEffect(SPELL_MAGE_ETHEREAL_BLINK, EFFECT_1))
            effectivenessPct = effectivenessEffect->GetAmount();

        SpellEffectValue slowPct = sSpellMgr->AssertSpellInfo(SPELL_MAGE_SLOW, DIFFICULTY_NONE)->GetEffect(EFFECT_0).CalcBaseValue(GetCaster(), GetHitUnit(), 0, -1);
        ApplyPct(slowPct, effectivenessPct);

        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_SLOW, CastSpellExtraArgs(GetSpell())
            .AddSpellMod(SPELLVALUE_BASE_POINT0, slowPct));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_ethereal_blink_triggered::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_mage_ethereal_blink_triggered::TriggerSlow, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 12051 - Evocation
class spell_mage_evocation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_SLIPPERY_SLINGING, SPELL_MAGE_SLIPPERY_SLINGING_TALENT });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* mage = GetTarget();
        if (SpellEffectValue speed = Mage::GetTalentValue(mage, SPELL_MAGE_SLIPPERY_SLINGING_TALENT, EFFECT_0); speed > 0)
            mage->CastSpell(mage, SPELL_MAGE_SLIPPERY_SLINGING, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, speed } }
            });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_MAGE_SLIPPERY_SLINGING);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mage_evocation::HandleApply, EFFECT_0, SPELL_AURA_MOD_POWER_REGEN_PERCENT, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_evocation::HandleRemove, EFFECT_0, SPELL_AURA_MOD_POWER_REGEN_PERCENT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 383810 - Fevered Incantation
class spell_mage_fevered_incantation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FEVERED_INCANTATION_BUFF });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        return damageInfo && damageInfo->GetDamage() && damageInfo->GetDamageType() == SPELL_DIRECT_DAMAGE;
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        Unit* mage = GetTarget();
        if (eventInfo.GetHitMask() & PROC_HIT_CRITICAL)
            mage->CastSpell(mage, SPELL_MAGE_FEVERED_INCANTATION_BUFF, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, GetEffectInfo(EFFECT_0).CalcValue(mage) } }
            });
        else
            mage->RemoveAurasDueToSpell(SPELL_MAGE_FEVERED_INCANTATION_BUFF);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_fevered_incantation::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_mage_fevered_incantation::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 108853 - Fire Blast
class spell_mage_fire_blast : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_IGNITE, SPELL_MAGE_GLORIOUS_INCANDESCENCE_BUFF })
            && ValidateSpellEffect({ { SPELL_MAGE_IGNITE_MASTERY, EFFECT_4 }, { SPELL_MAGE_GLORIOUS_INCANDESCENCE, EFFECT_0 } });
    }

    void CalcCritChance(Unit const* /*victim*/, float& critChance) const
    {
        critChance = 100.0f;
    }

    void HandleBeforeHit(SpellMissInfo missInfo) const
    {
        if (missInfo == SPELL_MISS_NONE)
            Mage::SpreadIgnite(GetCaster(), GetHitUnit());
    }

    void HandleAfterHit() const
    {
        Mage::HandleHotStreak(GetCaster(), IsHitCrit());
        Mage::TriggerFromTheAshes(GetCaster());
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        Mage::RollFrostfireEmpowerment(mage);

        if (mage->HasAura(SPELL_MAGE_GLORIOUS_INCANDESCENCE_BUFF))
        {
            mage->RemoveAurasDueToSpell(SPELL_MAGE_GLORIOUS_INCANDESCENCE_BUFF);
            if (Unit* target = GetExplTargetUnit())
                Mage::TriggerMeteorite(mage, target, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_GLORIOUS_INCANDESCENCE, EFFECT_0));
        }
    }

    void Register() override
    {
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_mage_fire_blast::CalcCritChance);
        BeforeHit += BeforeSpellHitFn(spell_mage_fire_blast::HandleBeforeHit);
        AfterHit += SpellHitFn(spell_mage_fire_blast::HandleAfterHit);
        AfterCast += SpellCastFn(spell_mage_fire_blast::HandleAfterCast);
    }
};

// 133 - Fireball
class spell_mage_fireball : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_SCALD, EFFECT_2 }, { SPELL_MAGE_FIRESTARTER, EFFECT_0 }, { SPELL_MAGE_PYROCOSM, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_MAGE_MASTER_OF_FLAME_FIREBALL });
    }

    void CalcCritChance(Unit const* victim, float& critChance) const
    {
        Mage::ModifyFireballCritChance(GetCaster(), victim, critChance);
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Mage::ModifyFireballDamage(GetCaster(), victim, pctMod);
    }

    void HandleAfterHit() const
    {
        Mage::HandleFireballHit(GetCaster(), GetHitUnit(), IsHitCrit());
    }

    void HandleAfterCast() const
    {
        Mage::RollFrostfireEmpowerment(GetCaster());
    }

    void Register() override
    {
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_mage_fireball::CalcCritChance);
        CalcDamage += SpellCalcDamageFn(spell_mage_fireball::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_fireball::HandleAfterHit);
        AfterCast += SpellCastFn(spell_mage_fireball::HandleAfterCast);
    }
};

// 450831 - Fire's Ire
class spell_mage_fires_ire : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && ValidateSpellInfo({ SPELL_MAGE_COMBUSTION });
    }

    void CalculateCritDamage(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        // stored in thousandths of a percent and only active during Combustion
        canBeRecalculated = true;
        AuraEffect const* critDamage = GetEffect(EFFECT_2);
        amount = critDamage && GetUnitOwner()->HasAura(SPELL_MAGE_COMBUSTION) ? critDamage->GetAmount() / 1000 : 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_fires_ire::CalculateCritDamage, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 321712 - Pyroblast
class spell_mage_firestarter_dots : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FIRESTARTER });
    }

    void CalcCritChance(AuraEffect const* /*aurEff*/, Unit const* victim, float& critChance)
    {
        if (AuraEffect const* aurEff = GetCaster()->GetAuraEffect(SPELL_MAGE_FIRESTARTER, EFFECT_0))
            if (victim->GetHealthPct() >= aurEff->GetAmount())
                critChance = 100.0f;
    }

    void Register() override
    {
        DoEffectCalcCritChance += AuraEffectCalcCritChanceFn(spell_mage_firestarter_dots::CalcCritChance, EFFECT_ALL, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 205037 - Flame Patch (attached to 2120 - Flamestrike)
class spell_mage_flame_patch : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FLAME_PATCH_TALENT, SPELL_MAGE_FLAME_PATCH_AREATRIGGER });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_MAGE_FLAME_PATCH_TALENT);
    }

    void HandleFlamePatch() const
    {
        GetCaster()->CastSpell(GetExplTargetDest()->GetPosition(), SPELL_MAGE_FLAME_PATCH_AREATRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_flame_patch::HandleFlamePatch);
    }
};

// 205470 - Flame Patch
// Id - 6122
struct at_mage_flame_patch : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        _scheduler.Schedule(1s, [this](TaskContext& task)
        {
            if (Unit* caster = at->GetCaster())
                caster->CastSpell(at->GetPosition(), SPELL_MAGE_FLAME_PATCH_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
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

// 44614 - Flurry
class spell_mage_flurry : public SpellScript
{
    static constexpr Milliseconds MissileInterval = 400ms;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FLURRY_MISSILE, SPELL_MAGE_BRAIN_FREEZE, SPELL_MAGE_THERMAL_VOID, SPELL_MAGE_THERMAL_VOID_BUFF })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_4 }, { SPELL_MAGE_SPLITTING_ICE, EFFECT_1 } });
    }

    void HandleOnCast()
    {
        _brainFreeze = GetCaster()->HasAura(SPELL_MAGE_BRAIN_FREEZE);
    }

    void PreventDefaultMissile(SpellEffIndex effIndex)
    {
        // launched below, the number of missiles depends on talents
        PreventHitDefaultEffect(effIndex);
    }

    void HandleLaunch(SpellEffIndex /*effIndex*/)
    {
        MageSpellModifiers modifiers = { .BrainFreeze = _brainFreeze };
        for (int32 i = GetUnitTargetIndexForEffect(GetHitUnit()->GetGUID(), EFFECT_0); i > 0; --i)
            ApplyPct(modifiers.DamagePct, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_SPLITTING_ICE, EFFECT_1));

        int32 missiles = GetEffectInfo().CalcValueAsInt(GetCaster());
        for (int32 i = 0; i < missiles; ++i)
            Mage::CastDelayed(GetCaster(), GetHitUnit(), SPELL_MAGE_FLURRY_MISSILE, MissileInterval * i, modifiers);
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (_brainFreeze)
        {
            mage->RemoveAurasDueToSpell(SPELL_MAGE_BRAIN_FREEZE);
            if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_THERMAL_VOID, EFFECT_0))))
                Mage::GiveBuff(mage, SPELL_MAGE_THERMAL_VOID_BUFF);
        }

        Mage::RollFrostfireEmpowerment(mage);
        Mage::TriggerSplinter(mage, GetExplTargetUnit());
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_flurry::HandleOnCast);
        OnEffectLaunchTarget += SpellEffectFn(spell_mage_flurry::HandleLaunch, EFFECT_0, SPELL_EFFECT_DUMMY);
        OnEffectLaunchTarget += SpellEffectFn(spell_mage_flurry::PreventDefaultMissile, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_mage_flurry::PreventDefaultMissile, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_mage_flurry::PreventDefaultMissile, EFFECT_3, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_mage_flurry::PreventDefaultMissile, EFFECT_4, SPELL_EFFECT_TRIGGER_SPELL);
        AfterCast += SpellCastFn(spell_mage_flurry::HandleAfterCast);
    }

    bool _brainFreeze = false;
};

// 228354 - Flurry (damage)
class spell_mage_flurry_damage : public SpellScript
{
    static constexpr Milliseconds GlacialAssaultDelay = 1s;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FREEZING, SPELL_MAGE_GLACIAL_ASSAULT_DAMAGE })
            && ValidateSpellEffect({ { SPELL_MAGE_SHATTER, EFFECT_1 }, { SPELL_MAGE_BRAIN_FREEZE, EFFECT_1 }, { SPELL_MAGE_GLACIAL_ASSAULT, EFFECT_0 } });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        MageSpellModifiers modifiers = Mage::GetModifiers(GetSpell());
        ApplyPct(pctMod, modifiers.DamagePct);
        if (modifiers.BrainFreeze)
            AddPct(pctMod, Mage::GetSpellValue(GetCaster(), SPELL_MAGE_BRAIN_FREEZE, EFFECT_1));
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        Unit* target = GetHitUnit();
        Mage::ApplyFreezing(mage, target, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SHATTER, EFFECT_1));
        Mage::ApplyMoltenChill(mage, target, GetHitDamage());

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_GLACIAL_ASSAULT, EFFECT_0))))
            Mage::CastDelayed(mage, target, SPELL_MAGE_GLACIAL_ASSAULT_DAMAGE, GlacialAssaultDelay);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_mage_flurry_damage::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_flurry_damage::HandleHit);
    }
};

// 1221389 - Freezing
class spell_mage_freezing : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_WINTERS_END, SPELL_MAGE_WINTERS_END_DAMAGE });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            return;

        if (Unit* mage = GetCaster())
            if (mage->HasAura(SPELL_MAGE_WINTERS_END))
                mage->CastSpell(GetTarget(), SPELL_MAGE_WINTERS_END_DAMAGE, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_FULL_MASK,
                    .CustomArg = int32(GetStackAmount())
                });
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_mage_freezing::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 122 - Frost Nova
// 386770 - Freezing Cold
class spell_mage_freezing_cold : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FREEZING_COLD_TALENT, SPELL_MAGE_FREEZING_COLD_SNARE });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        AuraRemoveMode removeMode = GetTargetApplication()->GetRemoveMode();
        if (removeMode != AURA_REMOVE_BY_EXPIRE && removeMode != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        Unit* mage = GetCaster();
        if (mage && mage->HasAura(SPELL_MAGE_FREEZING_COLD_TALENT))
            mage->CastSpell(GetTarget(), SPELL_MAGE_FREEZING_COLD_SNARE, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_freezing_cold::HandleRemove, EFFECT_FIRST_FOUND, SPELL_AURA_MOD_ROOT_2, AURA_EFFECT_HANDLE_REAL);
    }
};

// 394255 - Freezing Cold
class spell_mage_freezing_cold_snare : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = -std::abs(amount);
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        AuraEffect* snare = GetEffect(EFFECT_0);
        if (!snare || GetMaxDuration() <= 0)
            return;

        snare->ChangeAmount(-std::abs(snare->GetBaseAmount()) * GetDuration() / GetMaxDuration());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_freezing_cold_snare::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_freezing_cold_snare::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 116 - Frostbolt
// 431044 - Frostfire Bolt
class spell_mage_frostbolt : public SpellScript
{
    // allows two spells to benefit from the same charge
    static constexpr Milliseconds EmpowermentConsumeDelay = 15ms;

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FROSTFIRE_BOLT, SPELL_MAGE_FROSTFIRE_EMPOWERMENT, SPELL_MAGE_FINGERS_OF_FROST, SPELL_MAGE_BRAIN_FREEZE })
            && ValidateSpellEffect({ { SPELL_MAGE_SPLITTING_ICE, EFFECT_1 } });
    }

    void HandleOnCast()
    {
        if (GetSpellInfo()->Id != SPELL_MAGE_FROSTFIRE_BOLT || !GetCaster()->HasAura(SPELL_MAGE_FROSTFIRE_EMPOWERMENT))
            return;

        _empowered = true;
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        // passed on to damage spell
        MageSpellModifiers modifiers = { .FrostfireEmpowerment = _empowered };
        if (GetHitUnit() != GetExplTargetUnit())
            ApplyPct(modifiers.DamagePct, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_SPLITTING_ICE, EFFECT_1));

        GetSpell()->m_customArg = modifiers;
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (_empowered)
            mage->m_Events.AddEventAtOffset([mage] { mage->RemoveAuraFromStack(SPELL_MAGE_FROSTFIRE_EMPOWERMENT); }, EmpowermentConsumeDelay);

        Mage::RollFingersOfFrost(mage, Mage::GetTalentValue(mage, SPELL_MAGE_FINGERS_OF_FROST_TALENT, EFFECT_0));
        Mage::RollBrainFreeze(mage);
        if (GetSpellInfo()->Id == SPELL_MAGE_FROSTFIRE_BOLT)
            Mage::RollFrostfireEmpowerment(mage);

        if (Mage::GetSpecialization(mage) == ChrSpecialization::MageFrost)
            Mage::TriggerSplinter(mage, GetExplTargetUnit());
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_frostbolt::HandleOnCast);
        OnEffectHitTarget += SpellEffectFn(spell_mage_frostbolt::HandleHitTarget, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
        AfterCast += SpellCastFn(spell_mage_frostbolt::HandleAfterCast);
    }

    bool _empowered = false;
};

// 228597 - Frostbolt
// 468655 - Frostfire Bolt
class spell_mage_frostbolt_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CHILLED, SPELL_MAGE_FREEZING, SPELL_MAGE_FROSTBITE, SPELL_MAGE_FROSTFIRE_EMPOWERMENT_DAMAGE })
            && ValidateSpellEffect
        ({
            { SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_4 },
            { SPELL_MAGE_FROSTFIRE_EMPOWERMENT, EFFECT_2 },
            { SPELL_MAGE_SPLITTING_ICE, EFFECT_1 }
        });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        MageSpellModifiers modifiers = Mage::GetModifiers(GetSpell());
        ApplyPct(pctMod, modifiers.DamagePct);

        if (modifiers.FrostfireEmpowerment)
            AddPct(pctMod, Mage::GetSpellValue(GetCaster(), SPELL_MAGE_FROSTFIRE_EMPOWERMENT, EFFECT_2));

        if (IsFireSpell())
            Mage::ModifyFireballDamage(GetCaster(), victim, pctMod);
    }

    void CalculateCritChance(Unit const* victim, float& critChance) const
    {
        if (IsFireSpell())
            Mage::ModifyFireballCritChance(GetCaster(), victim, critChance);
    }

    // Frostfire Bolt replaces Fireball for fire mages
    bool IsFireSpell() const
    {
        return GetSpellInfo()->Id == SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE && Mage::GetSpecialization(GetCaster()) == ChrSpecialization::MageFire;
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        Unit* target = GetHitUnit();
        if (IsFireSpell())
            Mage::HandleFireballHit(mage, target, IsHitCrit());

        mage->CastSpell(target, SPELL_MAGE_CHILLED, Mage::BuffTriggerFlags);

        int32 freezing = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SHATTER, EFFECT_0);
        if (IsHitCrit())
            freezing += Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FROSTBITE, EFFECT_0);
        Mage::ApplyFreezing(mage, target, freezing);

        if (GetSpellInfo()->Id == SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE)
            Mage::ApplyMoltenChill(mage, target, GetHitDamage());

        if (Mage::GetModifiers(GetSpell()).FrostfireEmpowerment)
        {
            SpellEffectValue splashPct = Mage::GetTalentValue(mage, SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_1);
            // the primary target counts towards the limit
            float fullDamageTargets = float(Mage::GetTalentValue(mage, SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_4));
            Mage::DealSplash(mage, target, SPELL_MAGE_FROSTFIRE_EMPOWERMENT_DAMAGE,
                CalculatePct(Mage::GetNonCriticalDamage(mage, target, GetSpellInfo(), GetHitDamage(), IsHitCrit()), splashPct), 0, fullDamageTargets);
        }
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_mage_frostbolt_damage::CalculateDamage);
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_mage_frostbolt_damage::CalculateCritChance);
        AfterHit += SpellHitFn(spell_mage_frostbolt_damage::HandleHit);
    }
};

// 431186 - Frostfire Empowerment
class spell_mage_frostfire_empowerment_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_3 } }) && ValidateSpellInfo({ SPELL_MAGE_FREEZING });
    }

    void HandleHit() const
    {
        Mage::ApplyFreezing(GetCaster(), GetHitUnit(), Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_FROSTFIRE_EMPOWERMENT_TALENT, EFFECT_3));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_frostfire_empowerment_damage::HandleHit);
    }
};

// 431067 - Elemental Affinity
// 431166 - Frostfire Infusion
// 431178 - Flash Freezeburn
// 1248014 - Dualcasting Adept
// 1248016 - Blast Radius
class spell_mage_frostfire_talent : public AuraScript
{
    // These talents have different effects for fire and frost mages
    static bool IsUsedBy(uint32 spellId, SpellEffIndex effIndex, ChrSpecialization specialization)
    {
        bool isFire = specialization == ChrSpecialization::MageFire;
        switch (spellId)
        {
            case SPELL_MAGE_ELEMENTAL_AFFINITY:
                return isFire == (effIndex != EFFECT_2);
            case SPELL_MAGE_FROSTFIRE_INFUSION:
            case SPELL_MAGE_DUALCASTING_ADEPT:
                return isFire ? effIndex != EFFECT_0 : effIndex != EFFECT_1;
            case SPELL_MAGE_BLAST_RADIUS:
                return isFire == (effIndex >= EFFECT_2);
            case SPELL_MAGE_FLASH_FREEZEBURN:
                return isFire == (effIndex >= EFFECT_3);
            default:
                return true;
        }
    }

    void CalculateAmount(AuraEffect const* aurEff, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!IsUsedBy(GetId(), aurEff->GetEffIndex(), Mage::GetSpecialization(GetUnitOwner())))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_frostfire_talent::CalculateAmount, EFFECT_ALL, SPELL_AURA_ANY);
    }
};

// 84714 - Frozen Orb
class spell_mage_frozen_orb : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_PERMAFROST_LANCES, SPELL_MAGE_PERMAFROST_LANCES_BUFF, SPELL_MAGE_BRAIN_FREEZE, SPELL_MAGE_FINGERS_OF_FROST })
            && ValidateSpellEffect({ { SPELL_MAGE_WINTERTIDE, EFFECT_0 }, { SPELL_MAGE_EVERLASTING_FROST, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (mage->HasAura(SPELL_MAGE_PERMAFROST_LANCES))
            Mage::GiveBuff(mage, SPELL_MAGE_PERMAFROST_LANCES_BUFF);

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_WINTERTIDE, EFFECT_0))))
            Mage::TriggerBrainFreeze(mage);

        Mage::TriggerFingersOfFrost(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_EVERLASTING_FROST, EFFECT_0));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_frozen_orb::HandleAfterCast);
    }
};

// 84714 - Frozen Orb
// Id - 8661
struct at_mage_frozen_orb : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    static constexpr Milliseconds TickPeriod = 500ms;
    static constexpr int32 MaxTicks = 30;
    static constexpr int32 TicksBeforePursuit = 2;
    static constexpr float PursuitSpeed = 6.0f;
    static constexpr float PursuitSlowdownDistance = 8.0f;
    static constexpr float LaunchDistance = 40.0f;

    void OnInitialize() override
    {
        Mage::LaunchOrb(at, LaunchDistance);
    }

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        if (Unit* caster = at->GetCaster())
            if (Unit* target = Mage::GetAttackTarget(caster))
                _target = target->GetGUID();

        _scheduler.Schedule(TickPeriod, [this](TaskContext& task)
        {
            Tick();
            if (_ticks < MaxTicks)
                task.Repeat(TickPeriod);
        });
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    void OnRemove() override
    {
        // the last one happens at the same time when the orb disappears
        if (_ticks == MaxTicks - 1)
            Tick();
    }

private:
    void Tick()
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        if (_ticks++ >= TicksBeforePursuit)
            Pursue(caster);

        caster->CastSpell(at->GetPosition(), SPELL_MAGE_FROZEN_ORB_DAMAGE, TRIGGERED_FULL_MASK);

        if (_ticks <= Mage::GetTalentValueAsInt(caster, SPELL_MAGE_SPLINTERING_ORBS, EFFECT_5))
            Mage::TriggerSplinter(caster, Mage::GetAttackTarget(caster), Mage::GetTalentValueAsInt(caster, SPELL_MAGE_SPLINTERING_ORBS, EFFECT_4));
    }

    void Pursue(Unit* caster)
    {
        Unit* target = ObjectAccessor::GetUnit(*at, _target);
        if (!target || !target->IsAlive())
        {
            target = Mage::GetAttackTarget(caster);
            if (!target)
                return;

            _target = target->GetGUID();
        }

        float distance = at->GetExactDist2d(target);
        if (distance < 1.0f)
            return;

        // catches up with distant targets, then moves slowly through them
        Optional<float> speed;
        if (distance <= PursuitSlowdownDistance)
            speed = PursuitSpeed;

        if (!target->IsFlying())
        {
            at->InitSplineAlongGround(at->GetAbsoluteAngle(target), distance, speed, false);
            return;
        }

        std::array<G3D::Vector3, 2> path =
        {{
            { at->GetPositionX(), at->GetPositionY(), at->GetPositionZ() },
            { target->GetPositionX(), target->GetPositionY(), target->GetPositionZ() }
        }};
        at->InitSplines(path, speed, false);
    }

    TaskScheduler _scheduler;
    ObjectGuid _target;
    int32 _ticks = 0;
};

// 84721 - Frozen Orb
class spell_mage_frozen_orb_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CHILLED, SPELL_MAGE_FINGERS_OF_FROST }) && ValidateSpellEffect({ { SPELL_MAGE_EVERLASTING_FROST, EFFECT_1 } });
    }

    void HandleHit()
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_CHILLED, Mage::BuffTriggerFlags);

        // only once for all targets
        if (std::exchange(_hit, true))
            return;

        Mage::RollFingersOfFrost(GetCaster(), Mage::GetTalentValue(GetCaster(), SPELL_MAGE_EVERLASTING_FROST, EFFECT_1));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_frozen_orb_damage::HandleHit);
    }

    bool _hit = false;
};

// 379029 - Glacial Assault
class spell_mage_glacial_assault : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_GLACIAL_ASSAULT, EFFECT_1 } }) && ValidateSpellInfo({ SPELL_MAGE_FREEZING });
    }

    void HandleHit() const
    {
        Mage::ApplyFreezing(GetCaster(), GetHitUnit(), Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_GLACIAL_ASSAULT, EFFECT_1));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_glacial_assault::HandleHit);
    }
};

// 199786 - Glacial Spike
class spell_mage_glacial_spike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_GLACIAL_SPIKE_DAMAGE,
            SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE,
            SPELL_MAGE_ICICLES,
            SPELL_MAGE_DUALITY,
            SPELL_MAGE_DUALITY_PYROBLAST,
            SPELL_MAGE_FLASH_FREEZEBURN,
            SPELL_MAGE_RAPID_REFREEZING
        }) && ValidateSpellEffect({ { SPELL_MAGE_FLASH_FREEZE, EFFECT_0 }, { SPELL_MAGE_SIGNATURE_SPELL, EFFECT_1 }, { SPELL_MAGE_SPLITTING_ICE, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        mage->RemoveAurasDueToSpell(SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE);
        mage->RemoveAurasDueToSpell(SPELL_MAGE_ICICLES);

        Mage::RollBrainFreeze(mage);
        Mage::RollFingersOfFrost(mage, Mage::GetTalentValue(mage, SPELL_MAGE_FLASH_FREEZE, EFFECT_0));
        Mage::RollFingersOfFrost(mage, Mage::GetTalentValue(mage, SPELL_MAGE_FINGERS_OF_FROST_TALENT, EFFECT_0));

        TriggerRapidRefreezing(mage);

        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        Mage::TriggerSplinter(mage, target);
        Mage::TriggerSplinter(mage, target, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SIGNATURE_SPELL, EFFECT_1));

        if (mage->HasAura(SPELL_MAGE_DUALITY))
            mage->CastSpell(target, SPELL_MAGE_DUALITY_PYROBLAST, TRIGGERED_FULL_MASK);

        if (mage->HasAura(SPELL_MAGE_FLASH_FREEZEBURN))
            Mage::TriggerFrostfireEmpowerment(mage);
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        MageSpellModifiers modifiers;
        if (GetHitUnit() != GetExplTargetUnit())
            ApplyPct(modifiers.DamagePct, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_SPLITTING_ICE, EFFECT_1));

        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_GLACIAL_SPIKE_DAMAGE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = modifiers });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_glacial_spike::HandleAfterCast);
        OnEffectHitTarget += SpellEffectFn(spell_mage_glacial_spike::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

private:
    static void TriggerRapidRefreezing(Unit* mage)
    {
        // starts high and grows slowly with every Glacial Spike that did not trigger it
        static constexpr float BaseChance = 20.0f;
        static constexpr float ChancePerAttempt = 2.0116f;

        spell_mage_talent_state* state = Mage::GetTalentState(mage, SPELL_MAGE_FROST_121_CLASS_SET_4PC);
        if (!state)
            return;

        if (roll_chance(BaseChance + ChancePerAttempt * state->Counter++))
        {
            state->Counter = 0;
            mage->CastSpell(mage, SPELL_MAGE_RAPID_REFREEZING, TRIGGERED_FULL_MASK);
        }
    }
};

// 228600 - Glacial Spike
class spell_mage_glacial_spike_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FREEZING, SPELL_MAGE_FROSTBITE, SPELL_MAGE_GLACIAL_SHATTER, SPELL_MAGE_FLASH_FREEZEBURN_DAMAGE })
            && ValidateSpellEffect({ { SPELL_MAGE_SHATTER, EFFECT_2 }, { SPELL_MAGE_FLASH_FREEZEBURN, EFFECT_2 } });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, Mage::GetModifiers(GetSpell()).DamagePct);
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        Unit* target = GetHitUnit();
        int32 shatteredStacks = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_GLACIAL_SHATTER, EFFECT_0);
        if (!shatteredStacks)
        {
            int32 freezing = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SHATTER, EFFECT_2);
            if (IsHitCrit())
                freezing += Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FROSTBITE, EFFECT_0);
            Mage::ApplyFreezing(mage, target, freezing);
        }

        if (SpellEffectValue splashPct = Mage::GetTalentValue(mage, SPELL_MAGE_FLASH_FREEZEBURN, EFFECT_1); splashPct > 0)
            Mage::DealSplash(mage, target, SPELL_MAGE_FLASH_FREEZEBURN_DAMAGE, CalculatePct(SpellEffectValue(GetHitDamage()), splashPct),
                Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FLASH_FREEZEBURN, EFFECT_2));

        Mage::ShatterFreezing(mage, target, shatteredStacks);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_mage_glacial_spike_damage::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_glacial_spike_damage::HandleHit);
    }
};

// 1262769 - Hand of Frost
class spell_mage_hand_of_frost_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_HAND_OF_FROST_1, EFFECT_1 } }) && ValidateSpellInfo({ SPELL_MAGE_FREEZING });
    }

    void HandleHit() const
    {
        Mage::ApplyFreezing(GetCaster(), GetHitUnit(), Mage::GetTalentValueAsInt(GetCaster(), SPELL_MAGE_HAND_OF_FROST_1, EFFECT_1));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_hand_of_frost_damage::HandleHit);
    }
};

// 457735 - Heat Shimmer
class spell_mage_heat_shimmer : public AuraScript
{
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_HEAT_SHIMMER, SPELL_MAGE_SCORCH });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        Spell const* currentSpell = eventInfo.GetActor()->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        return !currentSpell || currentSpell->GetSpellInfo()->Id != SPELL_MAGE_SCORCH;
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActor(), SPELL_MAGE_HEAT_SHIMMER, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_heat_shimmer::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_mage_heat_shimmer::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 11366 - Pyroblast
// 2120 - Flamestrike
// 1254851 - Flamestrike
class spell_mage_hot_streak_spells : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_CONTROLLED_DESTRUCTION,
            SPELL_MAGE_HOT_STREAK,
            SPELL_MAGE_HYPERTHERMIA,
            SPELL_MAGE_HYPERTHERMIA_DAMAGE,
            SPELL_MAGE_PYROCLASM,
            SPELL_MAGE_FIRE_121_CLASS_SET_2PC,
            SPELL_MAGE_PYROMANIAC_FLAMESTRIKE,
            SPELL_MAGE_PYROMANIAC_PYROBLAST
        }) && ValidateSpellEffect
        ({
            { SPELL_MAGE_PYROCLASM_TALENT, EFFECT_0 },
            { SPELL_MAGE_FUEL_THE_FIRE, EFFECT_2 },
            { SPELL_MAGE_CINDERSTORM_TALENT, EFFECT_4 },
            { SPELL_MAGE_DUALITY, EFFECT_0 }
        });
    }

    bool IsFlamestrike() const
    {
        return GetSpellInfo()->Id != SPELL_MAGE_PYROBLAST;
    }

    void HandleOnCast()
    {
        Unit* mage = GetCaster();
        bool isInstant = GetSpell()->GetCastTime() <= 0;

        _modifiers.HotStreak = isInstant && mage->HasAura(SPELL_MAGE_HOT_STREAK);
        GetSpell()->m_customArg = _modifiers;

        // only affects spells that are not instant
        if (!isInstant)
            if (AuraEffect const* pyroclasm = mage->GetAuraEffect(SPELL_MAGE_PYROCLASM, EFFECT_0))
                _pyroclasmPct = pyroclasm->GetAmount();
    }

    void CalcCritChance(Unit const* victim, float& critChance) const
    {
        if (_pyroclasmPct > 0 && GetCaster()->HasAura(SPELL_MAGE_FIRE_121_CLASS_SET_2PC))
            critChance = 100.0f;
        else if (!IsFlamestrike() && Mage::IsFirestarterActive(GetCaster(), victim))
            critChance = 100.0f;
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        AddPct(pctMod, _pyroclasmPct);

        if (IsFlamestrike())
        {
            Unit* mage = GetCaster();
            int64 targets = std::min<int64>(GetUnitTargetCountForEffect(EFFECT_0), Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FUEL_THE_FIRE, EFFECT_2));
            AddPct(pctMod, targets * Mage::GetTalentValue(mage, SPELL_MAGE_FUEL_THE_FIRE, EFFECT_1));
        }
    }

    void HandleAfterHit()
    {
        Unit* mage = GetCaster();
        Mage::ApplyControlledDestruction(mage, GetHitUnit());

        // One of targets decides if Flamestrike contributes to Hot Streak
        if (std::exchange(_hit, true))
            return;

        if (IsFlamestrike())
            _flamestrikeCrit = IsHitCrit() && mage->HasAura(SPELL_MAGE_FUEL_THE_FIRE);
        else
        {
            Mage::HandleHotStreak(mage, IsHitCrit());
            Mage::TriggerFromTheAshes(mage);
        }
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            target = Mage::GetAttackTarget(mage);

        Mage::TriggerCinderstorm(mage, target);

        if (_pyroclasmPct > 0)
            mage->RemoveAuraFromStack(SPELL_MAGE_PYROCLASM);

        if (_modifiers.HotStreak)
        {
            mage->RemoveAurasDueToSpell(SPELL_MAGE_HOT_STREAK);
            if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_PYROCLASM_TALENT, EFFECT_0))))
                Mage::GiveBuff(mage, SPELL_MAGE_PYROCLASM);

            Mage::ConsumeHotStreak(mage);
        }

        Mage::TriggerPyromaniac(mage, target, IsFlamestrike() ? SPELL_MAGE_PYROMANIAC_FLAMESTRIKE : SPELL_MAGE_PYROMANIAC_PYROBLAST);

        if (mage->HasAura(SPELL_MAGE_HYPERTHERMIA))
            Mage::GiveBuff(mage, SPELL_MAGE_HYPERTHERMIA_DAMAGE);

        if (!IsFlamestrike())
            Mage::TriggerDuality(mage, target);
        else if (_hit)
            // hits before Hot Streak is consumed
            Mage::HandleHotStreak(mage, _flamestrikeCrit);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_hot_streak_spells::HandleOnCast);
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_mage_hot_streak_spells::CalcCritChance);
        CalcDamage += SpellCalcDamageFn(spell_mage_hot_streak_spells::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_hot_streak_spells::HandleAfterHit);
        AfterCast += SpellCastFn(spell_mage_hot_streak_spells::HandleAfterCast);
    }

    MageSpellModifiers _modifiers;
    SpellEffectValue _pyroclasmPct = 0;
    bool _hit = false;
    bool _flamestrikeCrit = false;
};

// 386737 - Hyper Impact
class spell_mage_hyper_impact : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_SUPERNOVA });
    }

    void HandleProc(AuraEffect* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_MAGE_SUPERNOVA, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_hyper_impact::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 383874 - Hyperthermia
class spell_mage_hyperthermia : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_HYPERTHERMIA_DAMAGE });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_MAGE_HYPERTHERMIA_DAMAGE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_hyperthermia::HandleRemove, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }
};

// 11426 - Ice Barrier
class spell_mage_ice_barrier : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CHILLED }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        amount = Mage::CalculateBarrierAmount(GetUnitOwner(), GetEffectInfo(EFFECT_1).CalcValue(GetCaster()), amount);
        Mage::ApplyReactiveBarrier(GetUnitOwner(), amount);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierApplied(GetTarget(), GetSpellInfo());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierRemoved(GetTarget(), GetSpellInfo());
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        if (!eventInfo.GetDamageInfo())
            return;

        Unit* caster = eventInfo.GetDamageInfo()->GetVictim();
        Unit* target = eventInfo.GetDamageInfo()->GetAttacker();

        if (caster && target)
            caster->CastSpell(target, SPELL_MAGE_CHILLED, true);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_ice_barrier::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        AfterEffectApply += AuraEffectApplyFn(spell_mage_ice_barrier::HandleApply, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ice_barrier::HandleRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        OnProc += AuraProcFn(spell_mage_ice_barrier::HandleProc);
    }
};

// 45438 - Ice Block
// 414658 - Ice Cold
class spell_mage_ice_block : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_EVERWARM_SOCKS, SPELL_MAGE_MELTDOWN, SPELL_MAGE_FLAME_AND_FROST });
    }

    bool CanMove() const
    {
        return GetSpellInfo()->Id == SPELL_MAGE_ICE_COLD || GetCaster()->HasAura(SPELL_MAGE_EVERWARM_SOCKS) || GetCaster()->HasAura(SPELL_MAGE_MELTDOWN);
    }

    void PreventStun(WorldObject*& target)
    {
        if (CanMove())
            target = nullptr;
    }

    void PreventIceBlockEffects(WorldObject*& target)
    {
        if (GetSpellInfo()->Id == SPELL_MAGE_ICE_COLD)
            target = nullptr;
    }

    void PreventSpeedLimit(WorldObject*& target)
    {
        if (GetSpellInfo()->Id == SPELL_MAGE_ICE_COLD || !CanMove())
            target = nullptr;
    }

    void PreventEverwarmSocks(WorldObject*& target)
    {
        if (!GetCaster()->HasAura(SPELL_MAGE_EVERWARM_SOCKS))
            target = nullptr;
    }

    void HandleFlameAndFrost() const
    {
        Unit* mage = GetCaster();
        if (!mage->HasAura(SPELL_MAGE_FLAME_AND_FROST) || Mage::GetSpecialization(mage) != ChrSpecialization::MageFrost)
            return;

        mage->GetSpellHistory()->ResetCooldowns([&](SpellHistory::CooldownEntry const& cooldown)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(cooldown.SpellId, GetCastDifficulty());
            return spellInfo && spellInfo->SpellFamilyName == SPELLFAMILY_MAGE && spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE;
        }, true);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_mage_ice_block::PreventStun, EFFECT_0, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_mage_ice_block::PreventIceBlockEffects, EFFECT_4, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_mage_ice_block::PreventSpeedLimit, EFFECT_5, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_mage_ice_block::PreventEverwarmSocks, EFFECT_6, TARGET_UNIT_CASTER);
        AfterCast += SpellCastFn(spell_mage_ice_block::HandleFlameAndFrost);
    }
};

class spell_mage_ice_block_aura : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* mage = GetTarget();
        if (mage->IsAlive() && mage->HasAura(SPELL_MAGE_MELTDOWN))
            mage->CastSpell(mage, SPELL_MAGE_BLAZING_BARRIER, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ice_block_aura::HandleRemove, EFFECT_3, SPELL_AURA_OBS_MOD_HEALTH, AURA_EFFECT_HANDLE_REAL);
    }
};

// 30455 - Ice Lance
class spell_mage_ice_lance : public SpellScript
{
    static constexpr float FracturedFrostRadius = 10.0f;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ICE_LANCE_TRIGGER, SPELL_MAGE_FINGERS_OF_FROST, SPELL_MAGE_THERMAL_VOID_BUFF, SPELL_MAGE_FREEZING })
            && ValidateSpellEffect({ { SPELL_MAGE_FRACTURED_FROST, EFFECT_1 } });
    }

    void HandleOnCast()
    {
        if (GetSpell()->m_customArg.has_value())
        {
            _modifiers = Mage::GetModifiers(GetSpell());
            return;
        }

        _modifiers.FingersOfFrost = GetCaster()->HasAura(SPELL_MAGE_FINGERS_OF_FROST);
        _modifiers.ThermalVoid = GetCaster()->HasAura(SPELL_MAGE_THERMAL_VOID_BUFF);
    }

    void HandleAfterCast() const
    {
        if (_modifiers.IsAdditional)
            return;

        Unit* mage = GetCaster();
        if (_modifiers.FingersOfFrost)
            mage->RemoveAuraFromStack(SPELL_MAGE_FINGERS_OF_FROST);
        if (_modifiers.ThermalVoid)
            mage->RemoveAurasDueToSpell(SPELL_MAGE_THERMAL_VOID_BUFF);

        Unit* target = GetExplTargetUnit();
        int32 additionalTargets = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FRACTURED_FROST, EFFECT_0);
        if (!target || additionalTargets <= 0)
            return;

        std::vector<Unit*> targets = Mage::GetEnemiesAround(mage, target, FracturedFrostRadius, target);
        std::ranges::stable_sort(targets, std::ranges::greater{}, [&](Unit const* unit) -> int32
        {
            Aura const* freezing = unit->GetAura(SPELL_MAGE_FREEZING, mage->GetGUID());
            return freezing ? freezing->GetStackAmount() : 0;
        });
        if (targets.size() > size_t(additionalTargets))
            targets.resize(additionalTargets);

        MageSpellModifiers modifiers = _modifiers;
        modifiers.IsAdditional = true;
        for (Unit* additionalTarget : targets)
        {
            ApplyPct(modifiers.DamagePct, Mage::GetTalentValue(mage, SPELL_MAGE_FRACTURED_FROST, EFFECT_1));
            mage->CastSpell(additionalTarget, GetSpellInfo()->Id, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = modifiers });
        }
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_ICE_LANCE_TRIGGER, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = _modifiers });
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_ice_lance::HandleOnCast);
        AfterCast += SpellCastFn(spell_mage_ice_lance::HandleAfterCast);
        OnEffectHitTarget += SpellEffectFn(spell_mage_ice_lance::HandleHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }

    MageSpellModifiers _modifiers;
};

// 228598 - Ice Lance
class spell_mage_ice_lance_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FREEZING, SPELL_MAGE_SHATTER_DAMAGE, SPELL_MAGE_FROZEN_ORB, SPELL_MAGE_RAY_OF_FROST }) && ValidateSpellEffect
        ({
            { SPELL_MAGE_SHATTER, EFFECT_3 },
            { SPELL_MAGE_FORCE_OF_WILL, EFFECT_2 },
            { SPELL_MAGE_WHITE_OUT, EFFECT_1 },
            { SPELL_MAGE_GLACIATE, EFFECT_1 }
        });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, Mage::GetModifiers(GetSpell()).DamagePct);
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        MageSpellModifiers modifiers = Mage::GetModifiers(GetSpell());

        int32 maxStacks = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SHATTER, EFFECT_3);
        if (modifiers.ThermalVoid)
            maxStacks *= 2;

        int32 shatteredStacks = Mage::ShatterFreezing(mage, GetHitUnit(), maxStacks, modifiers.FingersOfFrost);

        if (!modifiers.IsAdditional)
            if (int32 stacksPerSplinter = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_FORCE_OF_WILL, EFFECT_2))
                Mage::TriggerSplinter(mage, GetHitUnit(), shatteredStacks / stacksPerSplinter);

        int32 whiteOut = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_WHITE_OUT, EFFECT_0) + shatteredStacks * Mage::GetTalentValueAsInt(mage, SPELL_MAGE_WHITE_OUT, EFFECT_1);
        if (whiteOut > 0)
            mage->GetSpellHistory()->ModifyCooldown(SPELL_MAGE_FROZEN_ORB, -Milliseconds(whiteOut));

        if (int32 glaciate = shatteredStacks * Mage::GetTalentValueAsInt(mage, SPELL_MAGE_GLACIATE, EFFECT_1))
            mage->GetSpellHistory()->ModifyChargeRecoveryTime(sSpellMgr->AssertSpellInfo(SPELL_MAGE_RAY_OF_FROST, GetCastDifficulty())->ChargeCategoryId, -Milliseconds(glaciate));
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_mage_ice_lance_damage::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_ice_lance_damage::HandleHit);
    }
};

// 1246832 - Icicles
class spell_mage_icicles : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ICICLES, SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Unit* mage = GetTarget();
        if (mage->IsInCombat())
            Mage::TriggerIcicle(mage);

        // never reapplied, has to adjust to current haste by itself
        if (AuraEffect* periodic = GetEffect(EFFECT_0))
            periodic->CalculatePeriodic(mage, false);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_icicles::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 12846 - Mastery: Ignite
class spell_mage_ignite : public AuraScript
{
    static constexpr std::array<uint32, 16> IgniteSpells =
    {
        SPELL_MAGE_CINDERSTORM,
        SPELL_MAGE_FIRE_BLAST,
        SPELL_MAGE_FIREBALL,
        SPELL_MAGE_FLAMESTRIKE,
        SPELL_MAGE_FLAMESTRIKE_TARGETED,
        SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE,
        SPELL_MAGE_FROSTFIRE_EMPOWERMENT_DAMAGE,
        SPELL_MAGE_ISOTHERMIC_COMET_STORM_DAMAGE,
        SPELL_MAGE_METEOR_BURN_DAMAGE,
        SPELL_MAGE_METEOR_DAMAGE,
        SPELL_MAGE_METEORITE_DAMAGE,
        SPELL_MAGE_PYROBLAST,
        SPELL_MAGE_PYROMANIAC_FLAMESTRIKE,
        SPELL_MAGE_PYROMANIAC_PYROBLAST,
        SPELL_MAGE_SCORCH,
        SPELL_MAGE_DUALITY_GLACIAL_SPIKE_DAMAGE
    };

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_COMBUSTION,
            SPELL_MAGE_CONTROLLED_DESTRUCTION,
            SPELL_MAGE_ELEMENTAL_CONDUIT,
            SPELL_MAGE_FLAMESTRIKE,
            SPELL_MAGE_HOT_STREAK_PASSIVE,
            SPELL_MAGE_INFLAME
        }) && ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_4 },
            { SPELL_MAGE_IGNITE, EFFECT_0 },
            { SPELL_MAGE_SLOW_BURN, EFFECT_1 },
            { SPELL_MAGE_MOLTEN_CHILL, EFFECT_1 }
        }) && sSpellMgr->AssertSpellInfo(SPELL_MAGE_IGNITE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!damageInfo || !damageInfo->GetDamage() || !spellInfo || !std::ranges::contains(IgniteSpells, spellInfo->Id))
            return false;

        switch (spellInfo->Id)
        {
            case SPELL_MAGE_ISOTHERMIC_COMET_STORM_DAMAGE:
            case SPELL_MAGE_DUALITY_GLACIAL_SPIKE_DAMAGE:
                return GetTarget()->HasAura(SPELL_MAGE_ELEMENTAL_CONDUIT);
            case SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE:
                // only the direct part
                return damageInfo->GetDamageType() == SPELL_DIRECT_DAMAGE;
            default:
                return true;
        }
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();
        Mage::ApplyIgnite(GetTarget(), eventInfo.GetActionTarget(), eventInfo.GetDamageInfo()->GetDamage(), eventInfo.GetSpellInfo(), eventInfo.GetProcSpell());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_ignite::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_mage_ignite::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 12654 - Ignite
class spell_mage_ignite_periodic : public AuraScript
{
    static constexpr float SearchRadius = 50.0f;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_INTENSIFYING_FLAME_DAMAGE }) && ValidateSpellEffect({ { SPELL_MAGE_INTENSIFYING_FLAME, EFFECT_1 } });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* mage = GetCaster();
        if (!mage)
            return;

        int32 maxIgnites = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_INTENSIFYING_FLAME, EFFECT_0);
        if (maxIgnites <= 0)
            return;

        std::vector<Unit*> targets = Mage::GetEnemiesAround(mage, mage, SearchRadius);
        if (std::ranges::count_if(targets, [&](Unit const* target) { return target->HasAura(SPELL_MAGE_IGNITE, mage->GetGUID()); }) > maxIgnites)
            return;

        SpellEffectValue damage = CalculatePct(aurEff->GetAmount(), Mage::GetTalentValue(mage, SPELL_MAGE_INTENSIFYING_FLAME, EFFECT_1));
        if (damage >= 1)
            mage->CastSpell(GetTarget(), SPELL_MAGE_INTENSIFYING_FLAME_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
            });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_ignite_periodic::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 37447 - Improved Mana Gems
// 61062 - Improved Mana Gems
class spell_mage_imp_mana_gems : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_MANA_SURGE });
    }

    void HandleProc(AuraEffect* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        eventInfo.GetActor()->CastSpell(nullptr, SPELL_MAGE_MANA_SURGE, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_imp_mana_gems::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 383604 - Improved Scorch
class spell_mage_improved_scorch : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_IMPROVED_SCORCH, SPELL_MAGE_HEAT_SHIMMER });
    }

    static bool CheckProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetActionTarget()->HealthBelowPct(aurEff->GetAmount()) || eventInfo.GetActor()->HasAura(SPELL_MAGE_HEAT_SHIMMER);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_MAGE_IMPROVED_SCORCH, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_mage_improved_scorch::CheckProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_mage_improved_scorch::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 382293 - Incantation of Swiftness
class spell_mage_incantation_of_swiftness : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_INCANTATION_OF_SWIFTNESS });
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_INCANTATION_OF_SWIFTNESS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, aurEff->GetAmount() } }
        });
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_incantation_of_swiftness::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1463 - Incanter's Flow
class spell_mage_incanters_flow : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_INCANTERS_FLOW });
    }

    void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
    {
        // Incanter's flow should not cycle out of combat
        if (!GetTarget()->IsInCombat())
            return;

        if (Aura* aura = GetTarget()->GetAura(SPELL_MAGE_INCANTERS_FLOW))
        {
            uint32 stacks = aura->GetStackAmount();

            // Force always to values between 1 and 5
            if ((modifier == -1 && stacks == 1) || (modifier == 1 && stacks == 5))
            {
                modifier *= -1;
                return;
            }

            aura->ModStackAmount(modifier);
        }
        else
            GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_INCANTERS_FLOW, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_incanters_flow::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    int8 modifier = 1;
};

// 44457 - Living Bomb
class spell_mage_living_bomb : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_LIVING_BOMB_PERIODIC });
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_LIVING_BOMB_PERIODIC, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_BASE_POINT2, 1));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_living_bomb::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 44461 - Living Bomb
class spell_mage_living_bomb_explosion : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->NeedsExplicitUnitTarget() && ValidateSpellInfo({ SPELL_MAGE_LIVING_BOMB_PERIODIC });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void HandleSpread(SpellEffIndex /*effIndex*/)
    {
        if (GetSpellValue()->EffectBasePoints[EFFECT_0] > 0)
            GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_LIVING_BOMB_PERIODIC, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_BASE_POINT2, 0));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_living_bomb_explosion::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_mage_living_bomb_explosion::HandleSpread, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 217694 - Living Bomb
class spell_mage_living_bomb_periodic : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_LIVING_BOMB_EXPLOSION });
    }

    void AfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_MAGE_LIVING_BOMB_EXPLOSION, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellMod(SPELLVALUE_BASE_POINT0, aurEff->GetAmount()));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_living_bomb_periodic::AfterRemove, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1246023 - Merely a Setback
class spell_mage_merely_a_setback : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_BLAZING_BARRIER_TRIGGER });
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Mage::DealBlazingBarrierDamage(eventInfo);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_mage_merely_a_setback::HandleProc);
    }
};

// 153561 - Meteor
class spell_mage_meteor : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_METEOR_AREATRIGGER,
            SPELL_MAGE_FLASH_FREEZEBURN,
            SPELL_MAGE_ISOTHERMIC_CORE,
            SPELL_MAGE_PYROCLASM,
            SPELL_MAGE_PYROCLASM_TALENT,
            SPELL_MAGE_SUNFURY_EXECUTION
        });
    }

    void EffectHit(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(*GetHitDest(), SPELL_MAGE_METEOR_AREATRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        if (GetCaster()->HasAura(SPELL_MAGE_ISOTHERMIC_CORE))
            GetCaster()->m_Events.AddEventAtOffset(new CometStormEvent(GetCaster(), GetSpell()->m_castId, *GetHitDest()), 1ms);
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (mage->HasAura(SPELL_MAGE_FLASH_FREEZEBURN))
            Mage::TriggerFrostfireEmpowerment(mage);
        if (mage->HasAura(SPELL_MAGE_PYROCLASM_TALENT) && mage->HasAura(SPELL_MAGE_SUNFURY_EXECUTION))
            Mage::GiveBuff(mage, SPELL_MAGE_PYROCLASM);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_meteor::EffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(spell_mage_meteor::HandleAfterCast);
    }
};

// 177345 - Meteor
// Id - 3467
struct at_mage_meteor : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        // Falls faster with haste, the last second is travel time of the missile
        static constexpr int32 MeteorDelay = 3000;
        static constexpr int32 MissileTime = 1000;
        if (Unit* caster = at->GetCaster())
            at->SetDuration(std::max(int32(MeteorDelay * caster->m_unitData->ModCastingSpeed) - MissileTime, 1));
    }

    void OnRemove() override
    {
        if (Unit* caster = at->GetCaster())
            caster->CastSpell(at->GetPosition(), SPELL_MAGE_METEOR_MISSILE, TRIGGERED_FULL_MASK);
    }
};

// 175396 - Meteor Burn
// Id - 1712
struct at_mage_meteor_burn : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
            if (caster->IsValidAttackTarget(unit))
                caster->CastSpell(unit, SPELL_MAGE_METEOR_BURN_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(SPELL_MAGE_METEOR_BURN_DAMAGE, at->GetCasterGuid());
    }
};

// 351140 - Meteor
class spell_mage_meteor_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_DEEP_IMPACT });
    }

    void FindPrimaryTarget(std::list<WorldObject*>& targets)
    {
        if (targets.empty() || !GetExplTargetDest())
            return;

        _primaryTarget = (*std::ranges::min_element(targets, std::ranges::less{}, [&](WorldObject const* target)
        {
            return target->GetExactDist2dSq(*GetExplTargetDest());
        }))->GetGUID();
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (victim->GetGUID() == _primaryTarget)
            AddPct(pctMod, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_DEEP_IMPACT, EFFECT_0));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_meteor_damage::FindPrimaryTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_mage_meteor_damage::CalculateDamage);
    }

    ObjectGuid _primaryTarget;
};

// 153564 - Meteor
class spell_mage_meteor_missile : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ISOTHERMIC_METEOR });
    }

    // Isothermic Core of frost mages uses another damage spell
    void ReplaceDamage(SpellEffIndex effIndex)
    {
        if (Mage::GetSpecialization(GetCaster()) != ChrSpecialization::MageFrost)
            return;

        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(*GetHitDest(), SPELL_MAGE_ISOTHERMIC_METEOR, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_mage_meteor_missile::ReplaceDamage, EFFECT_2, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 449569 - Meteorite
class spell_mage_meteorite : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_PYROCOSM, EFFECT_4 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (Mage::GetSpecialization(mage) == ChrSpecialization::MageFire)
            Mage::ReduceFireBlastCooldown(mage, Milliseconds(Mage::GetTalentValueAsInt(mage, SPELL_MAGE_PYROCOSM, EFFECT_3)));
        else if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_PYROCOSM, EFFECT_4))))
            Mage::TriggerClearcasting(mage);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_meteorite::HandleAfterCast);
    }
};

// 55342 - Mirror Image
class spell_mage_mirror_image : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_MIRROR_IMAGE_SUMMON });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        for (int32 i = 0; i < GetEffectValueAsInt(); ++i)
            GetCaster()->CastSpell(GetCaster()->GetPosition(), SPELL_MAGE_MIRROR_IMAGE_SUMMON, TRIGGERED_FULL_MASK);

        if (GetCaster()->HasAura(SPELL_MAGE_REFRACTIVE_IMAGES))
            GetCaster()->CastSpell(GetCaster(), SPELL_MAGE_AMPLIFIED_REFRACTION, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_mirror_image::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

class spell_mage_mirror_image_aura : public AuraScript
{
    static std::vector<Unit*> GetImages(Unit const* mage)
    {
        std::vector<Unit*> images;
        for (Unit* controlled : mage->m_Controlled)
            if (controlled->GetEntry() == NPC_MAGE_MIRROR_IMAGE && controlled->IsAlive())
                images.push_back(controlled);

        return images;
    }

    void HandleProc(ProcEventInfo& /*eventInfo*/)
    {
        // Taking direct damage dissipates an image
        std::vector<Unit*> images = GetImages(GetTarget());
        if (!images.empty())
        {
            if (Creature* image = Trinity::Containers::SelectRandomContainerElement(images)->ToCreature())
                image->DespawnOrUnsummon();
        }

        if (images.size() <= 1)
            Remove();
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_mage_mirror_image_aura::HandleProc);
    }
};

// 390218 - Overflowing Energy
class spell_mage_overflowing_energy : public AuraScript
{
    static constexpr std::array<uint32, 5> AffectedSpells =
    {
        SPELL_MAGE_ARCANE_BARRAGE,
        SPELL_MAGE_FIREBALL,
        SPELL_MAGE_FROSTBOLT_DAMAGE,
        SPELL_MAGE_FROSTFIRE_BOLT_DAMAGE,
        SPELL_MAGE_GLACIAL_SPIKE_DAMAGE
    };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_OVERFLOWING_ENERGY_BUFF });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetSpellInfo() && std::ranges::contains(AffectedSpells, eventInfo.GetSpellInfo()->Id)
            && eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetDamage() && eventInfo.GetDamageInfo()->GetDamageType() == SPELL_DIRECT_DAMAGE;
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        if (eventInfo.GetHitMask() & PROC_HIT_CRITICAL)
            GetTarget()->RemoveAurasDueToSpell(SPELL_MAGE_OVERFLOWING_ENERGY_BUFF);
        else
            GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_OVERFLOWING_ENERGY_BUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_overflowing_energy::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_mage_overflowing_energy::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

enum SilvermoonPolymorph
{
    NPC_AUROSALIA       = 18744
};

/// @todo move out of here and rename - not a mage spell
// 32826 - Polymorph (Visual)
class spell_mage_polymorph_visual : public SpellScript
{
    static const uint32 PolymorhForms[6];

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(PolymorhForms);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetCaster()->FindNearestCreature(NPC_AUROSALIA, 30.0f))
            if (target->GetTypeId() == TYPEID_UNIT)
                target->CastSpell(target, PolymorhForms[urand(0, 5)], true);
    }

    void Register() override
    {
        // add dummy effect spell handler to Polymorph visual
        OnEffectHitTarget += SpellEffectFn(spell_mage_polymorph_visual::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

uint32 const spell_mage_polymorph_visual::PolymorhForms[6] =
{
    SPELL_MAGE_SQUIRREL_FORM,
    SPELL_MAGE_GIRAFFE_FORM,
    SPELL_MAGE_SERPENT_FORM,
    SPELL_MAGE_DRAGONHAWK_FORM,
    SPELL_MAGE_WORGEN_FORM,
    SPELL_MAGE_SHEEP_FORM
};

// 235450 - Prismatic Barrier
class spell_mage_prismatic_barrier : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        amount = Mage::CalculateBarrierAmount(GetUnitOwner(), GetEffectInfo(EFFECT_1).CalcValue(GetCaster()), amount);
        Mage::ApplyReactiveBarrier(GetUnitOwner(), amount);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierApplied(GetTarget(), GetSpellInfo());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Mage::HandleBarrierRemoved(GetTarget(), GetSpellInfo());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_prismatic_barrier::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        AfterEffectApply += AuraEffectApplyFn(spell_mage_prismatic_barrier::HandleApply, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_prismatic_barrier::HandleRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1295939 - Prismatic Bolt
class spell_mage_prismatic_bolt_area : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetUnit());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_prismatic_bolt_area::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 157642 - Pyrotechnics
class spell_mage_pyrotechnics : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_PYROTECHNICS });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& procInfo)
    {
        if (procInfo.GetHitMask() & PROC_HIT_CRITICAL)
        {
            PreventDefaultAction();
            procInfo.GetActor()->RemoveAurasDueToSpell(SPELL_MAGE_PYROTECHNICS);
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_pyrotechnics::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 376103 - Radiant Spark
class spell_mage_radiant_spark : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_RADIANT_SPARK_PROC_BLOCKER });
    }

    bool CheckProc(AuraEffect const* /*aurEff*/, ProcEventInfo& procInfo)
    {
        return !procInfo.GetActor()->HasAura(SPELL_MAGE_RADIANT_SPARK_PROC_BLOCKER, GetCasterGUID());
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& procInfo)
    {
        Aura* vulnerability = procInfo.GetActionTarget()->GetAura(aurEff->GetSpellEffectInfo().TriggerSpell, GetCasterGUID());
        if (vulnerability && vulnerability->GetStackAmount() == vulnerability->CalcMaxStackAmount())
        {
            PreventDefaultAction();
            vulnerability->Remove();
            procInfo.GetActor()->CastSpell(procInfo.GetActor(), SPELL_MAGE_RADIANT_SPARK_PROC_BLOCKER, true);
        }
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_mage_radiant_spark::CheckProc, EFFECT_2, SPELL_AURA_PROC_TRIGGER_SPELL);
        OnEffectProc += AuraEffectProcFn(spell_mage_radiant_spark::HandleProc, EFFECT_2, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 1310248 - Rapid Refreezing
class spell_mage_rapid_refreezing : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ICICLES, SPELL_MAGE_GLACIAL_SPIKE_OVERRIDE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Mage::TriggerIcicle(GetTarget());
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_rapid_refreezing::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 205021 - Ray of Frost
class spell_mage_ray_of_frost : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_MAGE_CRYSTALLINE_REFRACTION,
            SPELL_MAGE_RAY_OF_FROST_FINGERS_OF_FROST,
            SPELL_MAGE_SPLINTERSTORM,
            SPELL_MAGE_SPLINTERSTORM_BUFF
        });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (mage->HasAura(SPELL_MAGE_CRYSTALLINE_REFRACTION))
            mage->CastSpell(mage, SPELL_MAGE_RAY_OF_FROST_FINGERS_OF_FROST, TRIGGERED_FULL_MASK);
        if (mage->HasAura(SPELL_MAGE_SPLINTERSTORM))
            Mage::GiveBuff(mage, SPELL_MAGE_SPLINTERSTORM_BUFF);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_ray_of_frost::HandleAfterCast);
    }
};

class spell_mage_ray_of_frost_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FREEZING, SPELL_MAGE_RAY_OF_FROST_FINGERS_OF_FROST, SPELL_MAGE_HAND_OF_FROST_DAMAGE })
            && ValidateSpellEffect({ { SPELL_MAGE_HAND_OF_FROST_3, EFFECT_0 }, { SPELL_MAGE_SPLINTERSTORM, EFFECT_2 } });
    }

    void HandleEffectPeriodic(AuraEffect const* aurEff) const
    {
        Unit* mage = GetCaster();
        if (!mage)
            return;

        Unit* target = GetTarget();
        Mage::ApplyFreezing(mage, target, 1);
        Mage::TriggerSplinter(mage, target, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPLINTERSTORM, EFFECT_2));

        if (int32 hands = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_HAND_OF_FROST_3, EFFECT_0))
        {
            uint32 ticksPerHand = std::max<uint32>(aurEff->GetTotalTicks() / hands, 1);
            if ((aurEff->GetTickNumber() - 1) % ticksPerHand == 0)
                Mage::SummonHandOfFrost(mage, target);
        }
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // the last tick of its own is still to come if the channel was finished
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            if (Unit* caster = GetCaster())
                caster->RemoveAurasDueToSpell(SPELL_MAGE_RAY_OF_FROST_FINGERS_OF_FROST);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_ray_of_frost_aura::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ray_of_frost_aura::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 389713 - Reflection
class spell_mage_reflection : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_REFLECTION_AURA });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const;

    void Register() override;
};

// 389714 - Reflection
class spell_mage_reflection_aura : public AuraScript
{
public:
    Position const& GetReturnPosition() const { return _position; }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        _position = GetTarget()->GetPosition();
    }

    void Register() override
    {
        // only one of them is applied
        OnEffectApply += AuraEffectApplyFn(spell_mage_reflection_aura::HandleApply, EFFECT_1, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
        OnEffectApply += AuraEffectApplyFn(spell_mage_reflection_aura::HandleApply, EFFECT_2, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }

private:
    Position _position;
};

void spell_mage_reflection::HandleDummy(SpellEffIndex /*effIndex*/) const
{
    static constexpr float MaxDistance = 100.0f;

    Unit* mage = GetCaster();
    Aura* reflection = mage->GetAura(SPELL_MAGE_REFLECTION_AURA);
    if (!reflection)
        return;

    if (spell_mage_reflection_aura const* script = reflection->GetScript<spell_mage_reflection_aura>())
        if (mage->GetDistance(script->GetReturnPosition()) <= MaxDistance)
            mage->NearTeleportTo(script->GetReturnPosition());

    reflection->Remove();
}

void spell_mage_reflection::Register()
{
    OnEffectHit += SpellEffectFn(spell_mage_reflection::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
}

// 1309786 - Refraction
class spell_mage_refraction : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_REFRACTION, EFFECT_1 } });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        if (AuraEffect* remaining = GetTarget()->GetAuraEffect(SPELL_MAGE_REFRACTION, EFFECT_1))
            remaining->ChangeAmount(std::max<SpellEffectValue>(remaining->GetAmount() - aurEff->GetAmount(), 0));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_refraction::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 1309497 - Refractive Images
class spell_mage_refractive_images : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_REFRACTION_DAMAGE }) && ValidateSpellEffect({ { SPELL_MAGE_REFRACTION, EFFECT_1 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        amount = -1;                                        // never runs out
        canBeRecalculated = false;
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;
        if (dmgInfo.GetSpellInfo() && dmgInfo.GetSpellInfo()->Id == SPELL_MAGE_REFRACTION_DAMAGE)
            return;

        Unit* mage = GetTarget();
        absorbAmount = uint32(CalculatePct(SpellEffectValue(dmgInfo.GetDamage()), GetEffectInfo(EFFECT_0).CalcValue(mage)));
        if (!absorbAmount)
            return;

        static constexpr int32 TickInterval = 1000;

        SpellEffectValue total = absorbAmount;
        if (AuraEffect const* remaining = mage->GetAuraEffect(SPELL_MAGE_REFRACTION, EFFECT_1))
            total += remaining->GetAmount();

        int32 duration = sSpellMgr->AssertSpellInfo(SPELL_MAGE_REFRACTION, GetCastDifficulty())->GetDuration();
        SpellEffectValue tickAmount = total * TickInterval / std::max(duration, TickInterval);
        mage->CastSpell(mage, SPELL_MAGE_REFRACTION, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, tickAmount }, { SPELLVALUE_BASE_POINT1, total } }
        });
        mage->CastSpell(mage, SPELL_MAGE_REFRACTION_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, tickAmount }, { SPELLVALUE_DURATION, duration } }
        });
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_refractive_images::CalculateAmount, EFFECT_2, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_mage_refractive_images::HandleAbsorb, EFFECT_2);
    }
};

// 475 - Remove Curse
class spell_mage_remove_curse : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_IMPROVED_REMOVE_CURSE });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        if (mage->HasAura(SPELL_MAGE_IMPROVED_REMOVE_CURSE) && GetExplTargetUnit() != mage)
            mage->CastSpell(mage, GetSpellInfo()->Id, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_remove_curse::HandleAfterCast);
    }
};

// 136511 - Ring of Frost
class spell_mage_ring_of_frost : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_RING_OF_FROST_SUMMON, SPELL_MAGE_RING_OF_FROST_FREEZE })
            && ValidateSpellEffect({ { SPELL_MAGE_RING_OF_FROST_SUMMON, EFFECT_0 } });
    }

    void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
    {
        if (TempSummon* ringOfFrost = GetRingOfFrostMinion())
            GetTarget()->CastSpell(ringOfFrost->GetPosition(), SPELL_MAGE_RING_OF_FROST_FREEZE, true);
    }

    void Apply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        std::list<TempSummon*> minions;
        GetTarget()->GetAllMinionsByEntry(minions, sSpellMgr->AssertSpellInfo(SPELL_MAGE_RING_OF_FROST_SUMMON, GetCastDifficulty())->GetEffect(EFFECT_0).MiscValue);

        // Get the last summoned RoF, save it and despawn older ones
        for (TempSummon* summon : minions)
        {
            if (TempSummon* ringOfFrost = GetRingOfFrostMinion())
            {
                if (summon->GetTimer() > ringOfFrost->GetTimer())
                {
                    ringOfFrost->DespawnOrUnsummon();
                    _ringOfFrostGUID = summon->GetGUID();
                }
                else
                    summon->DespawnOrUnsummon();
            }
            else
                _ringOfFrostGUID = summon->GetGUID();
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_ring_of_frost::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectApply += AuraEffectApplyFn(spell_mage_ring_of_frost::Apply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }

private:
    TempSummon* GetRingOfFrostMinion() const
    {
        if (Creature* creature = ObjectAccessor::GetCreature(*GetOwner(), _ringOfFrostGUID))
            return creature->ToTempSummon();
        return nullptr;
    }

    ObjectGuid _ringOfFrostGUID;
};

// 82691 - Ring of Frost (freeze efect)
class spell_mage_ring_of_frost_freeze : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_RING_OF_FROST_SUMMON, SPELL_MAGE_RING_OF_FROST_FREEZE })
            && ValidateSpellEffect({ { SPELL_MAGE_RING_OF_FROST_SUMMON, EFFECT_2 } });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        WorldLocation const* dest = GetExplTargetDest();
        SpellEffectInfo const& spellEffectInfo = sSpellMgr->AssertSpellInfo(SPELL_MAGE_RING_OF_FROST_SUMMON, GetCastDifficulty())->GetEffect(EFFECT_2);
        SpellRange radius = {
            .Min = spellEffectInfo.CalcRadius(nullptr, SpellTargetIndex::TargetA).Max,
            .Max = spellEffectInfo.CalcRadius(nullptr, SpellTargetIndex::TargetB).Max
        };

        targets.remove_if([dest, radius](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            if (!unit)
                return true;
            return unit->HasAura(SPELL_MAGE_RING_OF_FROST_DUMMY) || unit->HasAura(SPELL_MAGE_RING_OF_FROST_FREEZE) || !unit->IsInRange3d(dest, radius.Min, radius.Max);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_ring_of_frost_freeze::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class spell_mage_ring_of_frost_freeze_AuraScript : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_RING_OF_FROST_DUMMY });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            if (GetCaster())
                GetCaster()->CastSpell(GetTarget(), SPELL_MAGE_RING_OF_FROST_DUMMY, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ring_of_frost_freeze_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 2948 - Scorch
class spell_mage_scorch : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_HEAT_SHIMMER }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 }, { SPELL_MAGE_SCALD, EFFECT_1 } });
    }

    void HandleOnCast()
    {
        _heatShimmer = GetCaster()->HasAura(SPELL_MAGE_HEAT_SHIMMER);
    }

    bool IsExecuteActive(Unit const* victim) const
    {
        return _heatShimmer || victim->GetHealthPct() <= GetEffectInfo(EFFECT_1).CalcValue(GetCaster());
    }

    void CalcCritChance(Unit const* victim, float& critChance) const
    {
        if (IsExecuteActive(victim))
            critChance = 100.0f;
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (IsExecuteActive(victim))
            AddPct(pctMod, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_SCALD, EFFECT_1));
    }

    void HandleAfterHit() const
    {
        Mage::HandleHotStreak(GetCaster(), IsHitCrit());
        Mage::TriggerFromTheAshes(GetCaster());
        if (_heatShimmer)
            GetCaster()->RemoveAurasDueToSpell(SPELL_MAGE_HEAT_SHIMMER);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_scorch::HandleOnCast);
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_mage_scorch::CalcCritChance);
        CalcDamage += SpellCalcDamageFn(spell_mage_scorch::CalculateDamage);
        AfterHit += SpellHitFn(spell_mage_scorch::HandleAfterHit);
    }

    bool _heatShimmer = false;
};

// 1246949 - Shatter
class spell_mage_shatter_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_FROSTBITE, EFFECT_1 }, { SPELL_MAGE_FREEZING_WINDS, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_MAGE_FREEZING_WINDS_DEBUFF });
    }

    void FilterAreaTargets(std::list<WorldObject*>& targets)
    {
        // only the enemy itself is hit without Frostbite
        if (!GetCaster()->HasAura(SPELL_MAGE_FROSTBITE))
            targets.clear();

        targets.remove(GetExplTargetUnit());

        // the primary target counts too
        _areaMultiplier = Mage::GetSoftCapMultiplier(targets.size() + 1, float(Mage::GetTalentValue(GetCaster(), SPELL_MAGE_FROSTBITE, EFFECT_1)));
        if (GetExplTargetUnit() && GetExplTargetUnit()->HasAura(SPELL_MAGE_FREEZING_WINDS_DEBUFF, GetCaster()->GetGUID()))
            AddPct(_areaMultiplier, Mage::GetTalentValue(GetCaster(), SPELL_MAGE_FREEZING_WINDS, EFFECT_0));
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (int32 const* stacks = std::any_cast<int32>(&GetSpell()->m_customArg))
            pctMod *= *stacks;

        if (spellEffectInfo.EffectIndex == EFFECT_1)
            pctMod *= _areaMultiplier;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_shatter_damage::FilterAreaTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_mage_shatter_damage::CalculateDamage);
    }

    float _areaMultiplier = 1.0f;
};

// 30449 - Spellsteal
class spell_mage_spellsteal : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_IMPROVED_SPELLSTEAL, SPELL_MAGE_IMPROVED_SPELLSTEAL_DEBUFF });
    }

    void HandleHit() const
    {
        if (!GetSpell()->IsTriggered() && GetCaster()->HasAura(SPELL_MAGE_IMPROVED_SPELLSTEAL))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGE_IMPROVED_SPELLSTEAL_DEBUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_spellsteal::HandleHit);
    }
};

// 1270828 - Spellsteal
class spell_mage_spellsteal_repeat : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_SPELLSTEAL });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            if (Unit* mage = GetCaster())
                mage->CastSpell(GetTarget(), SPELL_MAGE_SPELLSTEAL, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_spellsteal_repeat::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 418735 - Splintering Ray
// 431186 - Frostfire Empowerment
// 444487 - Controlled Instincts
// 444720 - Controlled Instincts
// 1278079 - Flash Freezeburn
class spell_mage_splash : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        MageSplash const* splash = std::any_cast<MageSplash>(&GetSpell()->m_customArg);
        if (!splash)
            return;

        targets.remove_if([&](WorldObject const* target) { return target->GetGUID() == splash->PrimaryTarget; });

        if (splash->MaxTargets)
            Trinity::Containers::RandomResize(targets, splash->MaxTargets);

        _multiplier = Mage::GetSoftCapMultiplier(targets.size() + 1, splash->FullDamageTargets);
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        pctMod *= _multiplier;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_splash::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_mage_splash::CalculateDamage);
    }

    float _multiplier = 1.0f;
};

// 443722 - Frost Splinter
// 443763 - Arcane Splinter
class spell_mage_splinter : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_CONTROLLED_INSTINCTS_ARCANE, SPELL_MAGE_CONTROLLED_INSTINCTS_FROST, SPELL_MAGE_ARCANE_ORB, SPELL_MAGE_FROZEN_ORB })
            && ValidateSpellEffect
        ({
            { SPELL_MAGE_CONTROLLED_INSTINCTS_TALENT, EFFECT_4 },
            { SPELL_MAGE_INFUSED_SPLINTERS, EFFECT_3 },
            { SPELL_MAGE_SPELLFROST_TEACHINGS, EFFECT_1 },
            { SPELL_MAGE_AUGURY_ABOUNDS, EFFECT_1 }
        });
    }

    void HandleOnCast() const
    {
        static constexpr Milliseconds InternalCooldown = 500ms;
        static constexpr Milliseconds BurstDelay = 100ms;

        Unit* mage = GetCaster();
        spell_mage_talent_state* augury = Mage::GetTalentState(mage, SPELL_MAGE_AUGURY_ABOUNDS);
        if (!augury || !augury->StartCooldown(InternalCooldown))
            return;

        if (Mage::RollPseudoRandom(mage, SPELL_MAGE_AUGURY_ABOUNDS, Mage::GetTalentValue(mage, SPELL_MAGE_AUGURY_ABOUNDS, EFFECT_0)))
            mage->m_Events.AddEventAtOffset([mage]
            {
                Mage::TriggerSplinter(mage, nullptr, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_AUGURY_ABOUNDS, EFFECT_1));
            }, BurstDelay);
    }

    void HandleHit() const
    {
        Unit* mage = GetCaster();
        Unit* target = GetHitUnit();
        bool isFrost = Mage::GetSpecialization(mage) == ChrSpecialization::MageFrost;

        if (SpellEffectValue splashPct = Mage::GetTalentValue(mage, SPELL_MAGE_CONTROLLED_INSTINCTS_TALENT, isFrost ? EFFECT_3 : EFFECT_0); splashPct > 0)
            Mage::DealSplash(mage, target, isFrost ? SPELL_MAGE_CONTROLLED_INSTINCTS_FROST : SPELL_MAGE_CONTROLLED_INSTINCTS_ARCANE,
                CalculatePct(SpellEffectValue(GetHitDamage()), splashPct), Mage::GetTalentValueAsInt(mage, SPELL_MAGE_CONTROLLED_INSTINCTS_TALENT, EFFECT_4));

        if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_INFUSED_SPLINTERS, isFrost ? EFFECT_1 : EFFECT_0))))
        {
            if (isFrost)
                Mage::ApplyFreezing(mage, target, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_INFUSED_SPLINTERS, EFFECT_3));
            else
                Mage::TriggerArcaneSalvo(mage, Mage::GetTalentValueAsInt(mage, SPELL_MAGE_INFUSED_SPLINTERS, EFFECT_2));
        }

        if (int32 cooldownReduction = Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SPELLFROST_TEACHINGS, isFrost ? EFFECT_1 : EFFECT_0))
        {
            SpellInfo const* orb = sSpellMgr->AssertSpellInfo(isFrost ? SPELL_MAGE_FROZEN_ORB : SPELL_MAGE_ARCANE_ORB, GetCastDifficulty());
            if (orb->ChargeCategoryId)
                mage->GetSpellHistory()->ModifyChargeRecoveryTime(orb->ChargeCategoryId, -Milliseconds(cooldownReduction));
            else
                mage->GetSpellHistory()->ModifyCooldown(orb, -Milliseconds(cooldownReduction));
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_splinter::HandleOnCast);
        AfterHit += SpellHitFn(spell_mage_splinter::HandleHit);
    }
};

// 418733 - Splintering Ray
class spell_mage_splintering_ray : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_SPLINTERING_RAY_DAMAGE }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        return eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_MAGE_RAY_OF_FROST && eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetDamage();
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Mage::DealSplash(GetTarget(), eventInfo.GetActionTarget(), SPELL_MAGE_SPLINTERING_RAY_DAMAGE,
            CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount()), GetEffect(EFFECT_1)->GetAmountAsInt());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_mage_splintering_ray::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_mage_splintering_ray::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 157980 - Supernova
class spell_mage_supernova : public SpellScript
{
    void HandleOnCast() const
    {
        Mage::RollClearcasting(GetCaster());
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        if (GetExplTargetUnit() == GetHitUnit())
        {
            int32 damage = GetHitDamage();
            AddPct(damage, GetEffectInfo(EFFECT_0).CalcValue(GetCaster()));
            SetHitDamage(damage);
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_supernova::HandleOnCast);
        OnEffectHitTarget += SpellEffectFn(spell_mage_supernova::HandleDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 382289 - Tempest Barrier
class spell_mage_tempest_barrier : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_TEMPEST_BARRIER_ABSORB });
    }

    void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        SpellEffectValue amount = CalculatePct(target->GetMaxHealth(), aurEff->GetAmount());
        target->CastSpell(target, SPELL_MAGE_TEMPEST_BARRIER_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_mage_tempest_barrier::HandleEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 1244092 - Temporal Realignment
class spell_mage_temporal_realignment : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_ALTER_TIME });
    }

    SpellCastResult CheckCooldown()
    {
        SpellInfo const* alterTime = sSpellMgr->AssertSpellInfo(SPELL_MAGE_ALTER_TIME, GetCastDifficulty());
        return GetCaster()->GetSpellHistory()->HasCooldown(alterTime) ? SPELL_FAILED_DONT_REPORT : SPELL_CAST_OK;
    }

    void HandleAfterCast() const
    {
        GetCaster()->GetSpellHistory()->StartCooldown(sSpellMgr->AssertSpellInfo(SPELL_MAGE_ALTER_TIME, GetCastDifficulty()), 0);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_mage_temporal_realignment::CheckCooldown);
        AfterCast += SpellCastFn(spell_mage_temporal_realignment::HandleAfterCast);
    }
};

// 321507 - Touch of the Magi
class spell_mage_touch_of_the_magi : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_AEGWYNNS_TECHNIQUE }) && ValidateSpellEffect({ { SPELL_MAGE_SIGNATURE_SPELL, EFFECT_0 } });
    }

    void HandleAfterCast() const
    {
        Unit* mage = GetCaster();
        Mage::TriggerSplinter(mage, GetExplTargetUnit(), Mage::GetTalentValueAsInt(mage, SPELL_MAGE_SIGNATURE_SPELL, EFFECT_0));
        if (mage->HasAura(SPELL_MAGE_AEGWYNNS_TECHNIQUE))
            Mage::TriggerClearcasting(mage);

        Mage::RollClearcasting(mage);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_touch_of_the_magi::HandleAfterCast);
    }
};

// 210824 - Touch of the Magi (Aura)
class spell_mage_touch_of_the_magi_aura : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_TOUCH_OF_THE_MAGI_EXPLODE, SPELL_MAGE_ARCANE_ECHO_TALENT, SPELL_MAGE_ARCANE_ECHO })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    // 321507 triggers this aura with a value, which is only meant for the accumulated damage
    void CalcDamageTaken(AuraEffect const* aurEff, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = aurEff->GetSpellEffectInfo().CalcValue(GetCaster());
    }

    bool CheckCaster(ProcEventInfo const& eventInfo) const
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        return damageInfo && damageInfo->GetDamage() && damageInfo->GetAttacker() && damageInfo->GetAttacker()->GetGUID() == GetCasterGUID();
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        _damage += eventInfo.GetDamageInfo()->GetDamage();

        Unit* mage = GetCaster();
        if (!mage || !mage->HasAura(SPELL_MAGE_ARCANE_ECHO_TALENT) || !eventInfo.GetSpellInfo() || eventInfo.GetSpellInfo()->Id == SPELL_MAGE_ARCANE_ECHO
            || eventInfo.GetDamageInfo()->GetDamageType() != SPELL_DIRECT_DAMAGE)
            return;

        mage->CastSpell(GetTarget(), SPELL_MAGE_ARCANE_ECHO, TRIGGERED_FULL_MASK);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        SpellEffectValue damage = CalculatePct(_damage, GetEffectInfo(EFFECT_2).CalcValue(GetCaster()));
        if (damage < 1 || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_MAGE_TOUCH_OF_THE_MAGI_EXPLODE, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
            });
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_touch_of_the_magi_aura::CalcDamageTaken, EFFECT_1, SPELL_AURA_MOD_SCHOOL_MASK_DAMAGE_FROM_CASTER);
        DoCheckProc += AuraCheckProcFn(spell_mage_touch_of_the_magi_aura::CheckCaster);
        OnEffectProc += AuraEffectProcFn(spell_mage_touch_of_the_magi_aura::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_touch_of_the_magi_aura::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    SpellEffectValue _damage = 0;
};

// 33395 Water Elemental's Freeze
class spell_mage_water_elemental_freeze : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGE_FINGERS_OF_FROST });
    }

    void HandleImprovedFreeze()
    {
        Unit* owner = GetCaster()->GetOwner();
        if (!owner || !owner->HasAura(SPELL_MAGE_FINGERS_OF_FROST_TALENT))
            return;

        Mage::TriggerFingersOfFrost(owner);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_mage_water_elemental_freeze::HandleImprovedFreeze);
    }
};

// 31707 - Waterbolt
class spell_mage_waterbolt : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_ATTUNED_FAMILIAR, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        if (Unit* mage = GetCaster()->GetOwner())
            if (roll_chance(float(Mage::GetTalentValue(mage, SPELL_MAGE_ATTUNED_FAMILIAR, EFFECT_1))))
                Mage::TriggerSplinter(mage, GetExplTargetUnit());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_waterbolt::HandleAfterCast);
    }
};

// 383493 - Wildfire
// 383492 - Wildfire
class spell_mage_wildfire_crit : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_WILDFIRE_TALENT, _effIndex } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        AuraEffect const* wildfireCritEffect = caster->GetAuraEffect(SPELL_MAGE_WILDFIRE_TALENT, _effIndex);
        if (!wildfireCritEffect)
            return;

        canBeRecalculated = false;
        amount = wildfireCritEffect->GetAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_wildfire_crit::CalculateAmount, EFFECT_0, _auraType);
    }

    AuraType _auraType;
    SpellEffIndex _effIndex;

public:
    explicit spell_mage_wildfire_crit(AuraType auraType, SpellEffIndex effIndex) : _auraType(auraType), _effIndex(effIndex) { }
};

// 1280757 - Winter's End
class spell_mage_winters_end : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_MAGE_WINTERS_END, EFFECT_0 } });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove(GetExplTargetUnit());
        _multiplier = Mage::GetSoftCapMultiplier(targets.size(), float(Mage::GetTalentValue(GetCaster(), SPELL_MAGE_WINTERS_END, EFFECT_0)));
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        pctMod *= _multiplier;
        if (int32 const* stacks = std::any_cast<int32>(&GetSpell()->m_customArg))
            pctMod *= *stacks;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_winters_end::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_mage_winters_end::CalculateDamage);
    }

    float _multiplier = 1.0f;
};

void AddSC_mage_spell_scripts()
{
    RegisterSpellScript(spell_mage_alter_time_active);
    RegisterSpellScript(spell_mage_alter_time_aura);
    RegisterSpellScript(spell_mage_arcane_barrage);
    RegisterSpellScript(spell_mage_arcane_blast);
    RegisterSpellScript(spell_mage_arcane_charge_clear);
    RegisterSpellScript(spell_mage_arcane_explosion);
    RegisterSpellScript(spell_mage_arcane_familiar);
    RegisterSpellScript(spell_mage_arcane_familiar_assault);
    RegisterSpellScript(spell_mage_arcane_intellect);
    RegisterSpellScript(spell_mage_arcane_intellect_bonus);
    RegisterSpellAndAuraScriptPair(spell_mage_arcane_missiles, spell_mage_arcane_missiles_aura);
    RegisterSpellScript(spell_mage_arcane_missiles_damage);
    RegisterSpellScript(spell_mage_arcane_orb);
    RegisterAreaTriggerAI(at_mage_arcane_orb);
    RegisterSpellScript(spell_mage_arcane_orb_damage);
    RegisterSpellScript(spell_mage_arcane_phoenix);
    RegisterSpellScript(spell_mage_arcane_pulse);
    RegisterSpellScript(spell_mage_arcane_surge);
    RegisterSpellScript(spell_mage_blazing_barrier);
    RegisterSpellScript(spell_mage_blink);
    RegisterAreaTriggerAI(areatrigger_mage_blizzard);
    RegisterSpellScript(spell_mage_blizzard_damage);
    RegisterSpellScript(spell_mage_burning_determination);
    RegisterSpellAndAuraScriptPair(spell_mage_cauterize, spell_mage_cauterize_AuraScript);
    RegisterSpellScript(spell_mage_cinderstorm);
    RegisterSpellScript(spell_mage_cold_snap);
    RegisterSpellScript(spell_mage_combustion);
    RegisterSpellScript(spell_mage_comet_storm);
    RegisterSpellScript(spell_mage_comet_storm_damage);
    RegisterSpellScript(spell_mage_comet_storm_shatter);
    RegisterSpellScript(spell_mage_cone_of_cold);
    RegisterSpellScript(spell_mage_cone_of_frost);
    RegisterSpellScript(spell_mage_conjure_refreshment);
    RegisterSpellScript(spell_mage_deep_shatter);
    RegisterSpellScript(spell_mage_duality_glacial_spike);
    RegisterSpellScript(spell_mage_duality_pyroblast);
    RegisterSpellScript(spell_mage_enlightened);
    RegisterSpellScript(spell_mage_enlightened_aura);
    RegisterSpellScript(spell_mage_ethereal_blink);
    RegisterSpellScript(spell_mage_ethereal_blink_triggered);
    RegisterSpellScript(spell_mage_evocation);
    RegisterSpellScript(spell_mage_fevered_incantation);
    RegisterSpellScript(spell_mage_fire_blast);
    RegisterSpellScript(spell_mage_fireball);
    RegisterSpellScript(spell_mage_fires_ire);
    RegisterSpellScript(spell_mage_firestarter_dots);
    RegisterSpellScript(spell_mage_flame_patch);
    RegisterAreaTriggerAI(at_mage_flame_patch);
    RegisterSpellScript(spell_mage_flurry);
    RegisterSpellScript(spell_mage_flurry_damage);
    RegisterSpellScript(spell_mage_freezing);
    RegisterSpellScript(spell_mage_freezing_cold);
    RegisterSpellScript(spell_mage_freezing_cold_snare);
    RegisterSpellScript(spell_mage_frostbolt);
    RegisterSpellScript(spell_mage_frostbolt_damage);
    RegisterSpellScript(spell_mage_frostfire_empowerment_damage);
    RegisterSpellScript(spell_mage_frostfire_talent);
    RegisterSpellScript(spell_mage_frozen_orb);
    RegisterAreaTriggerAI(at_mage_frozen_orb);
    RegisterSpellScript(spell_mage_frozen_orb_damage);
    RegisterSpellScript(spell_mage_glacial_assault);
    RegisterSpellScript(spell_mage_glacial_spike);
    RegisterSpellScript(spell_mage_glacial_spike_damage);
    RegisterSpellScript(spell_mage_hand_of_frost_damage);
    RegisterSpellScript(spell_mage_heat_shimmer);
    RegisterSpellScript(spell_mage_hot_streak_spells);
    RegisterSpellScript(spell_mage_hyper_impact);
    RegisterSpellScript(spell_mage_hyperthermia);
    RegisterSpellScript(spell_mage_ice_barrier);
    RegisterSpellAndAuraScriptPair(spell_mage_ice_block, spell_mage_ice_block_aura);
    RegisterSpellScript(spell_mage_ice_lance);
    RegisterSpellScript(spell_mage_ice_lance_damage);
    RegisterSpellScript(spell_mage_icicles);
    RegisterSpellScript(spell_mage_ignite);
    RegisterSpellScript(spell_mage_ignite_periodic);
    RegisterSpellScript(spell_mage_imp_mana_gems);
    RegisterSpellScript(spell_mage_improved_scorch);
    RegisterSpellScript(spell_mage_incantation_of_swiftness);
    RegisterSpellScript(spell_mage_incanters_flow);
    RegisterSpellScript(spell_mage_inspired_intellect);
    RegisterSpellScript(spell_mage_living_bomb);
    RegisterSpellScript(spell_mage_living_bomb_explosion);
    RegisterSpellScript(spell_mage_living_bomb_periodic);
    RegisterSpellScript(spell_mage_merely_a_setback);
    RegisterSpellScript(spell_mage_meteor);
    RegisterAreaTriggerAI(at_mage_meteor);
    RegisterAreaTriggerAI(at_mage_meteor_burn);
    RegisterSpellScript(spell_mage_meteor_damage);
    RegisterSpellScript(spell_mage_meteor_missile);
    RegisterSpellScript(spell_mage_meteorite);
    RegisterSpellAndAuraScriptPair(spell_mage_mirror_image, spell_mage_mirror_image_aura);
    RegisterSpellScript(spell_mage_overflowing_energy);
    RegisterSpellScript(spell_mage_polymorph_visual);
    RegisterSpellScript(spell_mage_prismatic_barrier);
    RegisterSpellScript(spell_mage_prismatic_bolt_area);
    RegisterSpellScript(spell_mage_pyrotechnics);
    RegisterSpellScript(spell_mage_radiant_spark);
    RegisterSpellScript(spell_mage_rapid_refreezing);
    RegisterSpellAndAuraScriptPair(spell_mage_ray_of_frost, spell_mage_ray_of_frost_aura);
    RegisterSpellScript(spell_mage_reflection);
    RegisterSpellScript(spell_mage_reflection_aura);
    RegisterSpellScript(spell_mage_refraction);
    RegisterSpellScript(spell_mage_refractive_images);
    RegisterSpellScript(spell_mage_remove_curse);
    RegisterSpellScript(spell_mage_ring_of_frost);
    RegisterSpellAndAuraScriptPair(spell_mage_ring_of_frost_freeze, spell_mage_ring_of_frost_freeze_AuraScript);
    RegisterSpellScript(spell_mage_scorch);
    RegisterSpellScript(spell_mage_shatter_damage);
    RegisterSpellScript(spell_mage_spellsteal);
    RegisterSpellScript(spell_mage_spellsteal_repeat);
    RegisterSpellScript(spell_mage_splash);
    RegisterSpellScript(spell_mage_splinter);
    RegisterSpellScript(spell_mage_splintering_ray);
    RegisterSpellScript(spell_mage_supernova);
    RegisterSpellScript(spell_mage_talent_state);
    RegisterSpellScript(spell_mage_tempest_barrier);
    RegisterSpellScript(spell_mage_temporal_realignment);
    RegisterSpellScript(spell_mage_touch_of_the_magi);
    RegisterSpellScript(spell_mage_touch_of_the_magi_aura);
    RegisterSpellScript(spell_mage_water_elemental_freeze);
    RegisterSpellScript(spell_mage_waterbolt);
    RegisterSpellScript(spell_mage_winters_end);
    RegisterSpellScriptWithArgs(spell_mage_wildfire_crit, "spell_mage_wildfire_area_crit", SPELL_AURA_MOD_CRIT_PCT, EFFECT_3);
    RegisterSpellScriptWithArgs(spell_mage_wildfire_crit, "spell_mage_wildfire_caster_crit", SPELL_AURA_ADD_PCT_MODIFIER, EFFECT_2);
}
