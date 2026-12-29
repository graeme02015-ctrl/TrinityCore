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
 * Scripts for spells with SPELLFAMILY_ROGUE and SPELLFAMILY_GENERIC spells used by rogue players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_rog_".
 */

#include "AreaTrigger.h"
#include "CellImpl.h"
#include "CombatManager.h"
#include "Containers.h"
#include "DB2Stores.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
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
#include <any>
#include <array>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

enum RogueSpells
{
    SPELL_ROGUE_ACE_UP_YOUR_SLEEVE                 = 381828,
    SPELL_ROGUE_ACE_UP_YOUR_SLEEVE_ENERGIZE        = 394120,
    SPELL_ROGUE_ACROBATIC_STRIKES                  = 455143,
    SPELL_ROGUE_ACROBATIC_STRIKES_BUFF             = 455144,
    SPELL_ROGUE_ADRENALINE_RUSH                    = 13750,
    SPELL_ROGUE_AIRBORNE_IRRITANT                  = 200733,
    SPELL_ROGUE_AMBUSH                             = 8676,
    SPELL_ROGUE_AMBUSH_OVERRIDE                    = 430023,
    SPELL_ROGUE_AMPLIFYING_POISON                  = 381664,
    SPELL_ROGUE_AMPLIFYING_POISON_DEBUFF           = 383414,
    SPELL_ROGUE_ANCIENT_ARTS_1                     = 1268932,
    SPELL_ROGUE_ANCIENT_ARTS_2                     = 1268936,
    SPELL_ROGUE_ANCIENT_ARTS_3                     = 1268939,
    SPELL_ROGUE_ANCIENT_ARTS_BUFF                  = 1269163,
    SPELL_ROGUE_ATROPHIC_POISON                    = 381637,
    SPELL_ROGUE_ATROPHIC_POISON_DEBUFF             = 392388,
    SPELL_ROGUE_AUDACITY                           = 381845,
    SPELL_ROGUE_AUDACITY_BUFF                      = 386270,
    SPELL_ROGUE_BACKSTAB                           = 53,
    SPELL_ROGUE_BACKSTAB_CLONE                     = 1269209,
    SPELL_ROGUE_BETWEEN_THE_EYES                   = 315341,
    SPELL_ROGUE_BLACKJACK                          = 394119,
    SPELL_ROGUE_BLACKJACK_TALENT                   = 379005,
    SPELL_ROGUE_BLACK_POWDER                       = 319175,
    SPELL_ROGUE_BLACK_POWDER_CLONE                 = 1269565,
    SPELL_ROGUE_BLACK_POWDER_SHADOW                = 319190,
    SPELL_ROGUE_BLADE_FLURRY                       = 13877,
    SPELL_ROGUE_BLADE_FLURRY_CLEAVE                = 22482,
    SPELL_ROGUE_BLADE_FLURRY_INSTANT               = 331850,
    SPELL_ROGUE_BLADE_FLURRY_INSTANT_DEFT          = 429951,
    SPELL_ROGUE_BLADE_RUSH                         = 271877,
    SPELL_ROGUE_BLADE_RUSH_CHARGE                  = 271878,
    SPELL_ROGUE_BLADE_RUSH_DAMAGE                  = 271881,
    SPELL_ROGUE_BLADE_RUSH_ENERGIZE                = 271896,
    SPELL_ROGUE_BLINDSIDE                          = 328085,
    SPELL_ROGUE_BLINDSIDE_BUFF                     = 121153,
    SPELL_ROGUE_BLIND_AREA                         = 427773,
    SPELL_ROGUE_CAUSTIC_SPATTER                    = 421975,
    SPELL_ROGUE_CAUSTIC_SPATTER_DAMAGE             = 421979,
    SPELL_ROGUE_CAUSTIC_SPATTER_DEBUFF             = 421976,
    SPELL_ROGUE_CHEATED_DEATH                      = 45181,
    SPELL_ROGUE_CHEATING_DEATH                     = 45182,
    SPELL_ROGUE_CHEAT_DEATH_DUMMY                  = 31231,
    SPELL_ROGUE_CHOSENS_REVELRY                    = 1249201,
    SPELL_ROGUE_CHOSENS_REVELRY_HEAL               = 1249202,
    SPELL_ROGUE_CLEVER_COMBATANT                   = 1276679,
    SPELL_ROGUE_CLOAKED_IN_SHADOWS                 = 382515,
    SPELL_ROGUE_CLOAKED_IN_SHADOWS_ABSORB          = 386165,
    SPELL_ROGUE_CLOUD_COVER                        = 441429,
    SPELL_ROGUE_CLOUD_COVER_AREA                   = 441587,
    SPELL_ROGUE_CLOUD_COVER_BUFF                   = 441640,
    SPELL_ROGUE_COLD_BLOOD                         = 1264297,
    SPELL_ROGUE_COLD_BLOODED_KILLER                = 382245,
    SPELL_ROGUE_COMBO_POINT                        = 139546,
    SPELL_ROGUE_CONTROLLED_CHAOS                   = 1276816,
    SPELL_ROGUE_COUP_DE_GRACE                      = 441776,
    SPELL_ROGUE_COUP_DE_GRACE_1                    = 462140,
    SPELL_ROGUE_COUP_DE_GRACE_2                    = 462239,
    SPELL_ROGUE_COUP_DE_GRACE_3                    = 462240,
    SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_DISPATCH    = 462127,
    SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_EVISCERATE  = 462128,
    SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1             = 462244,
    SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2             = 462247,
    SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3             = 462248,
    SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_1           = 462241,
    SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2           = 462242,
    SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3           = 462243,
    SPELL_ROGUE_COUP_DE_GRACE_TALENT               = 441423,
    SPELL_ROGUE_CRIMSON_TEMPEST                    = 1247227,
    SPELL_ROGUE_CRIMSON_VIAL                       = 185311,
    SPELL_ROGUE_CRIPPLING_POISON                   = 3408,
    SPELL_ROGUE_CRIPPLING_POISON_DEBUFF            = 3409,
    SPELL_ROGUE_CUT_TO_THE_CHASE                   = 51667,
    SPELL_ROGUE_DANCING_STEEL                      = 272026,
    SPELL_ROGUE_DANSE_MACABRE                      = 382528,
    SPELL_ROGUE_DANSE_MACABRE_BUFF                 = 393969,
    SPELL_ROGUE_DARKEST_NIGHT                      = 457058,
    SPELL_ROGUE_DARKEST_NIGHT_BUFF                 = 457280,
    SPELL_ROGUE_DARK_BREW                          = 382504,
    SPELL_ROGUE_DASHING_SCOUNDREL                  = 381797,
    SPELL_ROGUE_DEADLY_POISON                      = 2823,
    SPELL_ROGUE_DEADLY_POISON_DOT                  = 2818,
    SPELL_ROGUE_DEADLY_POISON_INSTANT              = 113780,
    SPELL_ROGUE_DEADLY_PURSUIT                     = 1259612,
    SPELL_ROGUE_DEADLY_PURSUIT_BUFF                = 1259613,
    SPELL_ROGUE_DEADLY_PURSUIT_RECOVERY            = 1259614,
    SPELL_ROGUE_DEAL_FATE                          = 454419,
    SPELL_ROGUE_DEAL_FATE_ENERGIZE                 = 454421,
    SPELL_ROGUE_DEATHMARK                          = 360194,
    SPELL_ROGUE_DEATHSTALKERS_MARK                 = 457052,
    SPELL_ROGUE_DEATHSTALKERS_MARK_DAMAGE          = 457157,
    SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF          = 457129,
    SPELL_ROGUE_DEATHSTALKERS_MARK_MASS_CASUALTY   = 1273061,
    SPELL_ROGUE_DEATHS_ARRIVAL                     = 454433,
    SPELL_ROGUE_DEATHS_ARRIVAL_BUFF                = 457333,
    SPELL_ROGUE_DEATHS_ARRIVAL_BUFF_OUTLAW         = 457343,
    SPELL_ROGUE_DEEPER_DAGGERS                     = 382517,
    SPELL_ROGUE_DEFT_MANEUVERS                     = 381878,
    SPELL_ROGUE_DELIVERED_DOOM                     = 1249194,
    SPELL_ROGUE_DESTINY_DEFINED                    = 454435,
    SPELL_ROGUE_DEVIOUS_DISTRACTIONS               = 441263,
    SPELL_ROGUE_DISORIENTING_STRIKES               = 441274,
    SPELL_ROGUE_DISPATCH                           = 2098,
    SPELL_ROGUE_DOOMBLADE                          = 381673,
    SPELL_ROGUE_DOOMBLADE_BLEED                    = 394021,
    SPELL_ROGUE_DRAGON_TEMPERED_BLADES             = 381801,
    SPELL_ROGUE_ECHOING_REPRIMAND                  = 470669,
    SPELL_ROGUE_ECHOING_REPRIMAND_BUFF             = 470671,
    SPELL_ROGUE_ECHOING_REPRIMAND_DAMAGE           = 470672,
    SPELL_ROGUE_EDGE_CASE                          = 453457,
    SPELL_ROGUE_ENVENOM                            = 32645,
    SPELL_ROGUE_ESCALATING_BLADE                   = 441786,
    SPELL_ROGUE_EVISCERATE                         = 196819,
    SPELL_ROGUE_EVISCERATE_CLONE                   = 1269205,
    SPELL_ROGUE_EVISCERATE_SHADOW                  = 328082,
    SPELL_ROGUE_EXHILARATING_EXECUTION             = 428486,
    SPELL_ROGUE_EXHILARATING_EXECUTION_ABSORB      = 428488,
    SPELL_ROGUE_FADE_TO_NOTHING                    = 382514,
    SPELL_ROGUE_FADE_TO_NOTHING_BUFF               = 386237,
    SPELL_ROGUE_FANG_STRIKE                        = 1301405,
    SPELL_ROGUE_FAN_OF_KNIVES                      = 51723,
    SPELL_ROGUE_FAN_THE_HAMMER                     = 381846,
    SPELL_ROGUE_FATAL_FLOURISH                     = 35551,
    SPELL_ROGUE_FATAL_FLOURISH_ENERGIZE            = 35546,
    SPELL_ROGUE_FATEBOUND_COIN_FLIPS               = 1249093,
    SPELL_ROGUE_FATEBOUND_COIN_HEADS               = 452923,
    SPELL_ROGUE_FATEBOUND_COIN_TAILS               = 452917,
    SPELL_ROGUE_FATEBOUND_COIN_TAILS_DAMAGE        = 452538,
    SPELL_ROGUE_FAZED                              = 441224,
    SPELL_ROGUE_FIND_WEAKNESS                      = 91023,
    SPELL_ROGUE_FIND_WEAKNESS_BUFF                 = 1264521,
    SPELL_ROGUE_FINISH_THE_JOB                     = 1249809,
    SPELL_ROGUE_FINISH_THE_JOB_BUFF                = 1249810,
    SPELL_ROGUE_FIRST_DANCE_BUFF                   = 470678,
    SPELL_ROGUE_FIRST_DANCE_PREPARE                = 470677,
    SPELL_ROGUE_FLASHING_STEEL                     = 1276630,
    SPELL_ROGUE_FLAWLESS_FORM                      = 441321,
    SPELL_ROGUE_FLAWLESS_FORM_BUFF                 = 441326,
    SPELL_ROGUE_FLICKERING_STEEL                   = 1259492,
    SPELL_ROGUE_FLICKERING_STEEL_ENERGIZE          = 1259493,
    SPELL_ROGUE_FLYING_DAGGERS                     = 381631,
    SPELL_ROGUE_FOLLOW_THE_BLOOD                   = 457068,
    SPELL_ROGUE_FORCED_INDUCTION                   = 470668,
    SPELL_ROGUE_GARROTE                            = 703,
    SPELL_ROGUE_GARROTE_SILENCE                    = 1330,
    SPELL_ROGUE_GLOOMBLADE                         = 200758,
    SPELL_ROGUE_GLOOMBLADE_CLONE                   = 1269214,
    SPELL_ROGUE_GOREMAWS_BITE                      = 426591,
    SPELL_ROGUE_GOREMAWS_BITE_CLONE                = 1269217,
    SPELL_ROGUE_GOREMAWS_BITE_DAMAGE               = 426592,
    SPELL_ROGUE_GOREMAWS_BITE_DOT                  = 426593,
    SPELL_ROGUE_GOREMAWS_BITE_FINISHER             = 1309309,
    SPELL_ROGUE_GOREMAWS_BITE_MARKER               = 1309274,
    SPELL_ROGUE_GRAPPLING_HOOK                     = 195457,
    SPELL_ROGUE_GRAVEDIGGER_1                      = 1265861,
    SPELL_ROGUE_GRAVEDIGGER_2                      = 1265862,
    SPELL_ROGUE_GRAVEDIGGER_3                      = 1265863,
    SPELL_ROGUE_GRAVEDIGGER_BUFF                   = 1265935,
    SPELL_ROGUE_GRAVEDIGGER_ENERGIZE               = 1279356,
    SPELL_ROGUE_HAND_OF_FATE                       = 452536,
    SPELL_ROGUE_HIDDEN_OPPORTUNITY                 = 383281,
    SPELL_ROGUE_HONOR_AMONG_THIEVES_ENERGIZE       = 51699,
    SPELL_ROGUE_HUNT_THEM_DOWN                     = 457054,
    SPELL_ROGUE_HUNT_THEM_DOWN_DAMAGE              = 457193,
    SPELL_ROGUE_IMPLACABLE_1                       = 1265385,
    SPELL_ROGUE_IMPLACABLE_3                       = 1265387,
    SPELL_ROGUE_IMPLACABLE_ENERGIZE                = 1298870,
    SPELL_ROGUE_IMPLACABLE_STRIKES                 = 1265787,
    SPELL_ROGUE_IMPLACABLE_STRIKES_NATURE          = 1265794,
    SPELL_ROGUE_IMPLACABLE_STRIKES_PHYSICAL        = 1265795,
    SPELL_ROGUE_IMPROVED_ADRENALINE_RUSH           = 395422,
    SPELL_ROGUE_IMPROVED_ADRENALINE_RUSH_ENERGIZE  = 395424,
    SPELL_ROGUE_IMPROVED_BACKSTAB                  = 319949,
    SPELL_ROGUE_IMPROVED_GARROTE                   = 381632,
    SPELL_ROGUE_IMPROVED_GARROTE_AFTER_STEALTH     = 392401,
    SPELL_ROGUE_IMPROVED_GARROTE_STEALTH           = 392403,
    SPELL_ROGUE_IMPROVED_SHIV                      = 319032,
    SPELL_ROGUE_IMPROVED_SHURIKEN_STORM            = 319951,
    SPELL_ROGUE_INEXORABLE_MARCH                   = 454432,
    SPELL_ROGUE_INSPIRING_STRIKE                   = 1250036,
    SPELL_ROGUE_INSTANT_POISON                     = 315584,
    SPELL_ROGUE_INSTANT_POISON_DAMAGE              = 315585,
    SPELL_ROGUE_INTENT_TO_KILL                     = 381630,
    SPELL_ROGUE_INTERNAL_BLEEDING                  = 381627,
    SPELL_ROGUE_INTERNAL_BLEEDING_DOT              = 381628,
    SPELL_ROGUE_IRON_WIRE                          = 196861,
    SPELL_ROGUE_IRON_WIRE_DAMAGE_REDUCTION         = 256148,
    SPELL_ROGUE_KEEP_IT_ROLLING                    = 381989,
    SPELL_ROGUE_KILLING_SPREE                      = 51690,
    SPELL_ROGUE_KILLING_SPREE_ENERGIZE             = 1235074,
    SPELL_ROGUE_KILLING_SPREE_MAIN_HAND            = 57841,
    SPELL_ROGUE_KILLING_SPREE_OFF_HAND             = 57842,
    SPELL_ROGUE_KINGSBANE                          = 385627,
    SPELL_ROGUE_KINGSBANE_BUFF                     = 394095,
    SPELL_ROGUE_LASHE_MACABRE                      = 1264397,
    SPELL_ROGUE_LEECHING_POISON_AURA               = 108211,
    SPELL_ROGUE_LEECHING_POISON_TALENT             = 280716,
    SPELL_ROGUE_LETHAL_DOSE                        = 381640,
    SPELL_ROGUE_LINGERING_DARKNESS                 = 457056,
    SPELL_ROGUE_LINGERING_DARKNESS_BUFF            = 457273,
    SPELL_ROGUE_LINGERING_SHADOW                   = 382524,
    SPELL_ROGUE_LINGERING_SHADOW_BUFF              = 385960,
    SPELL_ROGUE_LINGERING_SHADOW_DAMAGE            = 386081,
    SPELL_ROGUE_LOADED_DICE                        = 256170,
    SPELL_ROGUE_LOADED_DICE_BUFF                   = 256171,
    SPELL_ROGUE_LUCKY_COIN                         = 1248970,
    SPELL_ROGUE_LUCKY_COIN_BUFF                    = 1248971,
    SPELL_ROGUE_MAIN_GAUCHE                        = 86392,
    SPELL_ROGUE_MASS_CASUALTY                      = 1273035,
    SPELL_ROGUE_MASTERY_EXECUTIONER                = 76808,
    SPELL_ROGUE_MASTERY_MAIN_GAUCHE                = 76806,
    SPELL_ROGUE_MASTERY_POTENT_ASSASSIN            = 76803,
    SPELL_ROGUE_MASTER_OF_SHADOWS                  = 196976,
    SPELL_ROGUE_MASTER_OF_SHADOWS_ENERGIZE         = 196980,
    SPELL_ROGUE_MEAN_STREAK                        = 453428,
    SPELL_ROGUE_MOMENTUM_OF_DESPAIR                = 457067,
    SPELL_ROGUE_MOMENTUM_OF_DESPAIR_BUFF           = 457115,
    SPELL_ROGUE_MUTILATE                           = 1329,
    SPELL_ROGUE_MUTILATE_MAIN_HAND                 = 5374,
    SPELL_ROGUE_MUTILATE_OFF_HAND                  = 27576,
    SPELL_ROGUE_NEGOTIABLE_CONTRACT                = 1292996,
    SPELL_ROGUE_NIGHT_TERRORS                      = 277953,
    SPELL_ROGUE_NIMBLE_FLURRY                      = 441367,
    SPELL_ROGUE_NIMBLE_FLURRY_DAMAGE               = 459497,
    SPELL_ROGUE_NUMBING_POISON                     = 5761,
    SPELL_ROGUE_NUMBING_POISON_DEBUFF              = 5760,
    SPELL_ROGUE_OPPORTUNITY                        = 279876,
    SPELL_ROGUE_OPPORTUNITY_BUFF                   = 195627,
    SPELL_ROGUE_OVERFLOWING_PURSE                  = 1249190,
    SPELL_ROGUE_PALMED_BULLETS                     = 1265931,
    SPELL_ROGUE_PERFORATED_VEINS                   = 382518,
    SPELL_ROGUE_PISTOL_SHOT                        = 185763,
    SPELL_ROGUE_PLANNED_EXECUTION                  = 382508,
    SPELL_ROGUE_POISONED_KNIFE                     = 185565,
    SPELL_ROGUE_POISONERS_DRIVE                    = 1250318,
    SPELL_ROGUE_POISONERS_DRIVE_ENERGIZE           = 1250319,
    SPELL_ROGUE_POISON_BOMB                        = 255544,
    SPELL_ROGUE_POISON_BOMB_DAMAGE                 = 255546,
    SPELL_ROGUE_POISON_BOMB_DRIVER                 = 255545,
    SPELL_ROGUE_POTENT_POWDER                      = 1265952,
    SPELL_ROGUE_PREMEDITATION                      = 343160,
    SPELL_ROGUE_PREMEDITATION_BUFF                 = 343173,
    SPELL_ROGUE_PREY_ON_THE_WEAK                   = 255909,
    SPELL_ROGUE_PREY_ON_THE_WEAK_TALENT            = 131511,
    SPELL_ROGUE_QUICK_DRAW                         = 196938,
    SPELL_ROGUE_QUICK_DRAW_ENERGIZE                = 1254567,
    SPELL_ROGUE_QUIETUS_CELERIS                    = 1273017,
    SPELL_ROGUE_RAVENHOLDT_MINT                    = 1276809,
    SPELL_ROGUE_RECUPERATOR                        = 378996,
    SPELL_ROGUE_RECUPERATOR_HEAL                   = 426605,
    SPELL_ROGUE_REGICIDES_REWARD                   = 1250325,
    SPELL_ROGUE_REGICIDES_REWARD_BUFF              = 1250331,
    SPELL_ROGUE_RELENTLESS_STRIKES                 = 58423,
    SPELL_ROGUE_RELENTLESS_STRIKES_ENERGIZE        = 98440,
    SPELL_ROGUE_RESTLESS_BLADES                    = 79096,
    SPELL_ROGUE_ROLL_THE_BONES                     = 1214909,
    SPELL_ROGUE_ROLL_THE_BONES_1                   = 1214933,
    SPELL_ROGUE_ROLL_THE_BONES_2                   = 1214934,
    SPELL_ROGUE_ROLL_THE_BONES_3                   = 1214935,
    SPELL_ROGUE_ROLL_THE_BONES_4                   = 1214937,
    SPELL_ROGUE_RUPTURE                            = 1943,
    SPELL_ROGUE_RUSH_TO_THE_INEVITABLE             = 1249204,
    SPELL_ROGUE_RUTHLESSNESS                       = 14161,
    SPELL_ROGUE_SANCTUARY                          = 98877,
    SPELL_ROGUE_SANGUINE_VIAL                      = 1293135,
    SPELL_ROGUE_SANGUINE_VIAL_BUFF                 = 1293138,
    SPELL_ROGUE_SANGUINE_VIAL_HEAL                 = 1293149,
    SPELL_ROGUE_SCENT_OF_BLOOD                     = 381799,
    SPELL_ROGUE_SCENT_OF_BLOOD_BUFF                = 394080,
    SPELL_ROGUE_SCOUNDREL_STRIKE                   = 1265918,
    SPELL_ROGUE_SEAL_FATE                          = 14190,
    SPELL_ROGUE_SEAL_FATE_ENERGIZE                 = 14189,
    SPELL_ROGUE_SECONDARY_POISONING                = 1250141,
    SPELL_ROGUE_SECONDARY_POISONING_DAMAGE         = 1250216,
    SPELL_ROGUE_SECRET_TECHNIQUE                   = 280719,
    SPELL_ROGUE_SECRET_TECHNIQUE_ANCIENT_CLONE     = 1269560,
    SPELL_ROGUE_SECRET_TECHNIQUE_CLONE             = 282449,
    SPELL_ROGUE_SECRET_TECHNIQUE_PLAYER            = 280720,
    SPELL_ROGUE_SHADEWALKER                        = 457057,
    SPELL_ROGUE_SHADOWCRAFT                        = 426594,
    SPELL_ROGUE_SHADOWED_FINISHERS                 = 382511,
    SPELL_ROGUE_SHADOWSTEP                         = 36554,
    SPELL_ROGUE_SHADOWSTRIKE                       = 185438,
    SPELL_ROGUE_SHADOWSTRIKE_CLONE                 = 1269336,
    SPELL_ROGUE_SHADOWSTRIKE_STEALTH_BONUS         = 245623,
    SPELL_ROGUE_SHADOWS_GRASP                      = 206760,
    SPELL_ROGUE_SHADOW_BLADES                      = 121471,
    SPELL_ROGUE_SHADOW_BLADES_DAMAGE               = 279043,
    SPELL_ROGUE_SHADOW_DANCE                       = 185313,
    SPELL_ROGUE_SHADOW_DANCE_STANCE                = 185422,
    SPELL_ROGUE_SHADOW_FOCUS                       = 108209,
    SPELL_ROGUE_SHADOW_FOCUS_EFFECT                = 112942,
    SPELL_ROGUE_SHADOW_TECHNIQUES                  = 196912,
    SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF             = 196911,
    SPELL_ROGUE_SHIV                               = 5938,
    SPELL_ROGUE_SHIV_NATURE_DAMAGE                 = 319504,
    SPELL_ROGUE_SHOT_IN_THE_DARK                   = 257505,
    SPELL_ROGUE_SHOT_IN_THE_DARK_BUFF              = 257506,
    SPELL_ROGUE_SHROUDED_SUFFOCATION               = 385478,
    SPELL_ROGUE_SHURIKEN_STORM                     = 197835,
    SPELL_ROGUE_SHURIKEN_STORM_CLONE               = 1269340,
    SPELL_ROGUE_SHURIKEN_STORM_ENERGIZE            = 212743,
    SPELL_ROGUE_SHURIKEN_STORM_STEALTH_BONUS       = 1279401,
    SPELL_ROGUE_SHURIKEN_TORNADO                   = 1264764,
    SPELL_ROGUE_SHURIKEN_TOSS                      = 114014,
    SPELL_ROGUE_SHURIKEN_TOSS_CLONE                = 1269343,
    SPELL_ROGUE_SILENT_STORM                       = 385722,
    SPELL_ROGUE_SILENT_STORM_BUFF                  = 385727,
    SPELL_ROGUE_SINGULAR_FOCUS                     = 457055,
    SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE              = 457236,
    SPELL_ROGUE_SINISTER_STRIKE                    = 193315,
    SPELL_ROGUE_SINISTER_STRIKE_EXTRA              = 197834,
    SPELL_ROGUE_SLEIGHT_OF_HAND                    = 381839,
    SPELL_ROGUE_SLICE_AND_DICE                     = 315496,
    SPELL_ROGUE_SOOTHING_DARKNESS_HEAL             = 393971,
    SPELL_ROGUE_SOOTHING_DARKNESS_TALENT           = 393970,
    SPELL_ROGUE_SPRINT                             = 2983,
    SPELL_ROGUE_STEALTH                            = 1784,
    SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA            = 158188,
    SPELL_ROGUE_STEALTH_STEALTH_AURA               = 158185,
    SPELL_ROGUE_STEALTH_SUBTERFUGE                 = 115191,
    SPELL_ROGUE_SUBTERFUGE                         = 108208,
    SPELL_ROGUE_SUBTERFUGE_BUFF                    = 115192,
    SPELL_ROGUE_SUDDEN_DEMISE                      = 423136,
    SPELL_ROGUE_SUPERCHARGER                       = 470347,
    SPELL_ROGUE_SWIFT_SLASHER                      = 381988,
    SPELL_ROGUE_SYMBOLIC_VICTORY                   = 457062,
    SPELL_ROGUE_SYMBOLIC_VICTORY_BUFF              = 457167,
    SPELL_ROGUE_SYSTEMIC_FAILURE                   = 381652,
    SPELL_ROGUE_TERRIFYING_PACE                    = 428387,
    SPELL_ROGUE_TERRIFYING_PACE_BUFF               = 428389,
    SPELL_ROGUE_THE_ROTTEN                         = 382015,
    SPELL_ROGUE_THE_ROTTEN_BUFF                    = 394203,
    SPELL_ROGUE_THROWN_PRECISION                   = 381629,
    SPELL_ROGUE_TIER_SET_ASSASSINATION_2PC         = 1296590,
    SPELL_ROGUE_TIER_SET_ASSASSINATION_4PC         = 1296591,
    SPELL_ROGUE_TIER_SET_OUTLAW_4PC                = 1296589,
    SPELL_ROGUE_TIER_SET_SUBTLETY_4PC              = 1296593,
    SPELL_ROGUE_TRICKS_OF_THE_TRADE                = 57934,
    SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC           = 59628,
    SPELL_ROGUE_TURN_THE_TABLES_BUFF               = 198027,
    SPELL_ROGUE_UNSEEN_BLADE                       = 441146,
    SPELL_ROGUE_UNSEEN_BLADE_COOLDOWN              = 459485,
    SPELL_ROGUE_UNSEEN_BLADE_DAMAGE                = 441144,
    SPELL_ROGUE_UNSHAKEABLE_DRIVE                  = 1248774,
    SPELL_ROGUE_UNSHAKEABLE_DRIVE_BUFF             = 1248775,
    SPELL_ROGUE_VANISH                             = 1856,
    SPELL_ROGUE_VANISH_AURA                        = 11327,
    SPELL_ROGUE_VEILTOUCHED                        = 382017,
    SPELL_ROGUE_VENOMOUS_WOUNDS                    = 79134,
    SPELL_ROGUE_WARNING_SIGNS                      = 426555,
    SPELL_ROGUE_WEAPONMASTER                       = 193537,
    SPELL_ROGUE_WOUND_POISON                       = 8679,
    SPELL_ROGUE_WOUND_POISON_DEBUFF                = 8680,
    SPELL_ROGUE_ZERO_IN                            = 1259485,
    SPELL_ROGUE_ZERO_IN_BUFF                       = 1259486,
    SPELL_ROGUE_ZOLDYCK_RECIPE                     = 381798,
};

// Passed along with a cast, also to everything that is triggered by it
struct RogueSpellModifiers
{
    int32 ComboPoints = 0;                                  // that were spent
    int32 EffectiveComboPoints = 0;                         // including bonuses that count as spent combo points
    float DamageMultiplier = 1.0f;
    bool DarkestNight = false;                              // always a critical strike
    bool IsSecondary = false;                               // attacks of shadow clones and other copies
    bool IsFree = false;                                    // did not spend its combo points
    bool IsStealthed = false;                               // at the time of the cast
};

static constexpr std::array<uint32, 7> SuperchargedComboPoints = { 470398, 470406, 470409, 470412, 470414, 470415, 470416 };

static constexpr std::array<std::pair<uint32 /*weaponPoison*/, uint32 /*triggeredPoisonSpell*/>, 7> PoisonAuraToDebuff
{{
    { SPELL_ROGUE_WOUND_POISON,      SPELL_ROGUE_WOUND_POISON_DEBUFF      },
    { SPELL_ROGUE_DEADLY_POISON,     SPELL_ROGUE_DEADLY_POISON_DOT        },
    { SPELL_ROGUE_AMPLIFYING_POISON, SPELL_ROGUE_AMPLIFYING_POISON_DEBUFF },
    { SPELL_ROGUE_CRIPPLING_POISON,  SPELL_ROGUE_CRIPPLING_POISON_DEBUFF  },
    { SPELL_ROGUE_NUMBING_POISON,    SPELL_ROGUE_NUMBING_POISON_DEBUFF    },
    { SPELL_ROGUE_INSTANT_POISON,    SPELL_ROGUE_INSTANT_POISON_DAMAGE    },
    { SPELL_ROGUE_ATROPHIC_POISON,   SPELL_ROGUE_ATROPHIC_POISON_DEBUFF   }
}};

static constexpr bool IsLethalPoison(uint32 spellId)
{
    switch (spellId)
    {
        case SPELL_ROGUE_DEADLY_POISON:
        case SPELL_ROGUE_WOUND_POISON:
        case SPELL_ROGUE_INSTANT_POISON:
        case SPELL_ROGUE_AMPLIFYING_POISON:
            return true;
        default:
            return false;
    }
}

// What happens when a spell hits, not all of it can be found in spell data
enum class RogueSpellTraits : uint32
{
    None            = 0x000,
    WeaponPoison    = 0x001,                                // can apply poisons
    MainGauche      = 0x002,
    BladeFlurry     = 0x004,
    FatalFlourish   = 0x008,
    ComboPoint      = 0x010,                                // critical strikes count as attacks that generate combo points
    SealFate        = 0x020,
    DealFate        = 0x040,
    NoShadowBlades  = 0x080,
    NimbleFlurry    = 0x100
};

DEFINE_ENUM_FLAG(RogueSpellTraits);

static constexpr EnumFlag<RogueSpellTraits> GetSpellTraits(uint32 spellId)
{
    using enum RogueSpellTraits;
    switch (spellId)
    {
        case 0:                                             // auto attacks
            return EnumFlag(WeaponPoison) | BladeFlurry | NimbleFlurry;
        case SPELL_ROGUE_AMBUSH:
        case SPELL_ROGUE_AMBUSH_OVERRIDE:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry | ComboPoint | SealFate | DealFate;
        case SPELL_ROGUE_SINISTER_STRIKE:
        case SPELL_ROGUE_SINISTER_STRIKE_EXTRA:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry | ComboPoint;
        case SPELL_ROGUE_DISPATCH:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry;
        case SPELL_ROGUE_BETWEEN_THE_EYES:
        case SPELL_ROGUE_SCOUNDREL_STRIKE:
            return EnumFlag(WeaponPoison) | BladeFlurry;
        case SPELL_ROGUE_PISTOL_SHOT:
            return EnumFlag(WeaponPoison) | BladeFlurry | FatalFlourish | ComboPoint;
        case SPELL_ROGUE_MAIN_GAUCHE:
            return EnumFlag(WeaponPoison) | BladeFlurry | FatalFlourish;
        case SPELL_ROGUE_KILLING_SPREE_MAIN_HAND:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry;
        case SPELL_ROGUE_KILLING_SPREE_OFF_HAND:
            return EnumFlag(WeaponPoison) | BladeFlurry;
        case SPELL_ROGUE_BLADE_RUSH_DAMAGE:
            return EnumFlag(WeaponPoison) | MainGauche;
        case SPELL_ROGUE_BLADE_FLURRY_INSTANT:
        case SPELL_ROGUE_BLADE_FLURRY_INSTANT_DEFT:
        case SPELL_ROGUE_BLADE_FLURRY_CLEAVE:
            return WeaponPoison;
        case SPELL_ROGUE_SHIV:
            return EnumFlag(WeaponPoison) | BladeFlurry | FatalFlourish | ComboPoint | SealFate;
        case SPELL_ROGUE_UNSEEN_BLADE_DAMAGE:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry | NimbleFlurry;
        case SPELL_ROGUE_COUP_DE_GRACE_1:
        case SPELL_ROGUE_COUP_DE_GRACE_2:
        case SPELL_ROGUE_COUP_DE_GRACE_3:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_1:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3:
            return EnumFlag(WeaponPoison) | MainGauche | BladeFlurry | NimbleFlurry;
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3:
            return EnumFlag(WeaponPoison) | NimbleFlurry;
        case SPELL_ROGUE_FATEBOUND_COIN_TAILS_DAMAGE:
            return EnumFlag(WeaponPoison) | BladeFlurry | SealFate;
        case SPELL_ROGUE_MUTILATE_MAIN_HAND:
        case SPELL_ROGUE_MUTILATE_OFF_HAND:
        case SPELL_ROGUE_FAN_OF_KNIVES:
            return EnumFlag(WeaponPoison) | ComboPoint | SealFate | DealFate;
        case SPELL_ROGUE_KINGSBANE:
            return EnumFlag(ComboPoint) | SealFate;
        case SPELL_ROGUE_CRIMSON_TEMPEST:
            return EnumFlag(WeaponPoison) | ComboPoint | SealFate;
        case SPELL_ROGUE_IMPLACABLE_STRIKES_PHYSICAL:       // always applies the lethal poisons, handled there
        case SPELL_ROGUE_POISONED_KNIFE:                    // always applies poisons, handled there
        case SPELL_ROGUE_GOREMAWS_BITE_DAMAGE:
            return ComboPoint;
        case SPELL_ROGUE_BACKSTAB:
        case SPELL_ROGUE_GLOOMBLADE:
        case SPELL_ROGUE_SHADOWSTRIKE:
        case SPELL_ROGUE_SHURIKEN_STORM:
        case SPELL_ROGUE_SHURIKEN_TOSS:
        case SPELL_ROGUE_BACKSTAB_CLONE:
        case SPELL_ROGUE_GLOOMBLADE_CLONE:
        case SPELL_ROGUE_SHADOWSTRIKE_CLONE:
        case SPELL_ROGUE_SHURIKEN_STORM_CLONE:
        case SPELL_ROGUE_SHURIKEN_TOSS_CLONE:
        case SPELL_ROGUE_GOREMAWS_BITE_CLONE:
            return EnumFlag(WeaponPoison) | ComboPoint;
        case SPELL_ROGUE_ENVENOM:
        case SPELL_ROGUE_EVISCERATE:
        case SPELL_ROGUE_EVISCERATE_CLONE:
        case SPELL_ROGUE_EVISCERATE_SHADOW:
        case SPELL_ROGUE_BLACK_POWDER:
        case SPELL_ROGUE_ECHOING_REPRIMAND_DAMAGE:
            return WeaponPoison;
        case SPELL_ROGUE_SHADOW_BLADES_DAMAGE:
        case SPELL_ROGUE_LINGERING_SHADOW_DAMAGE:
        case SPELL_ROGUE_LASHE_MACABRE:
        case SPELL_ROGUE_NIMBLE_FLURRY_DAMAGE:
        case SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE:
        case SPELL_ROGUE_GOREMAWS_BITE_FINISHER:
            return NoShadowBlades;
        default:
            return None;
    }
}

// Applied to every rogue together with the specialization, keeps track of everything that depends on more than one spell
class spell_rog_specialization : public AuraScript
{
    void HandleProc(ProcEventInfo& eventInfo);
    void HandleKill(Unit* victim);
    void HandleVenomousWounds(Unit* target, uint32 bleedId);
    void HandleSuddenDemise(Unit* target, SpellInfo const* spellInfo);

    void Register() override
    {
        OnProc += AuraProcFn(spell_rog_specialization::HandleProc);
    }

public:
    // returns false if it is still on cooldown
    static bool StartCooldown(TimePoint& cooldownEnd, Milliseconds duration)
    {
        if (GameTime::Now() < cooldownEnd)
            return false;

        cooldownEnd = GameTime::Now() + duration;
        return true;
    }

    // Assassination
    float VenomousWoundsEnergy = 0.0f;

    // Outlaw
    int32 DeadlyPursuitComboPoints = 0;
    PseudoRandomDistributionState OpportunityRng;

    // Subtlety
    int32 ShadowTechniquesCounter = 0;
    TimePoint ShadowTechniquesCooldown = TimePoint::min();
    TimePoint DanseMacabreCooldown = TimePoint::min();
    std::unordered_set<uint32> DanseMacabreSpells;
    std::unordered_map<ObjectGuid, TimePoint> WeaponmasterCooldowns;

    // Shared
    TimePoint ColdBloodCooldown = TimePoint::min();

    // Fatebound
    TimePoint DealFateCooldown = TimePoint::min();
    bool LastCoinWasHeads = false;

    // Deathstalker
    ObjectGuid MarkedTarget;

    // Trickster
    TimePoint UnseenBladeCooldown = TimePoint::min();
    TimePoint FlickerstrikeCooldown = TimePoint::min();
    int32 DisorientingStrikes = 0;
};

namespace Rogue
{
static spell_rog_specialization* GetState(Unit const* rogue)
{
    for (uint32 passive : { 137035, 137036, 137037 })
        if (Aura const* specialization = rogue->GetAura(passive))
            return specialization->GetScript<spell_rog_specialization>();

    return nullptr;
}

static RogueSpellModifiers GetModifiers(Spell const* spell)
{
    if (RogueSpellModifiers const* modifiers = std::any_cast<RogueSpellModifiers>(&spell->m_customArg))
        return *modifiers;

    return {};
}

static ChrSpecialization GetSpecialization(Unit const* rogue)
{
    Player const* player = rogue->ToPlayer();
    return player ? player->GetPrimarySpecialization() : ChrSpecialization::None;
}

// Value of a learned passive including all bonuses to it, 0 if it is not known
static SpellEffectValue GetTalentValue(Unit const* rogue, uint32 spellId, SpellEffIndex effIndex)
{
    Aura const* talent = rogue->GetAura(spellId);
    if (!talent || talent->GetSpellInfo()->GetEffects().size() <= size_t(effIndex))
        return 0;

    return talent->GetSpellInfo()->GetEffect(effIndex).CalcValue(rogue);
}

static int32 GetTalentValueAsInt(Unit const* rogue, uint32 spellId, SpellEffIndex effIndex)
{
    return int32(std::lround(GetTalentValue(rogue, spellId, effIndex)));
}

static SpellEffectValue GetSpellValue(Unit const* rogue, uint32 spellId, SpellEffIndex effIndex)
{
    return sSpellMgr->AssertSpellInfo(spellId, rogue->GetMap()->GetDifficultyID())->GetEffect(effIndex).CalcValue(rogue);
}

static void GiveBuff(Unit* rogue, uint32 spellId, int32 stacks = 1)
{
    if (stacks <= 0)
        return;

    rogue->CastSpell(rogue, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
    });
}

// Every application of these buffs has its own duration
static void GiveIndependentStacks(Unit* rogue, uint32 spellId, int32 stacks, Optional<SpellEffectValue> amount = {})
{
    if (stacks <= 0)
        return;

    CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
    args.AddSpellMod(SPELLVALUE_AURA_STACK, stacks);
    if (amount)
        args.AddSpellMod(SPELLVALUE_BASE_POINT0, *amount);
    rogue->CastSpell(rogue, spellId, args);

    if (Aura const* buff = rogue->GetAura(spellId))
        rogue->m_Events.AddEventAtOffset([rogue, spellId, stacks]
        {
            Aura* expiring = rogue->GetAura(spellId);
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
static void Schedule(Unit* rogue, Unit const* target, Milliseconds delay, Callback callback)
{
    rogue->m_Events.AddEventAtOffset([rogue, targetGuid = target->GetGUID(), callback = std::move(callback)]() mutable
    {
        if (Unit* delayedTarget = ObjectAccessor::GetUnit(*rogue, targetGuid))
            if (delayedTarget->IsAlive())
                callback(rogue, delayedTarget);
    }, delay);
}

static void CastDelayed(Unit* rogue, Unit const* target, uint32 spellId, Milliseconds delay, std::any customArg = {})
{
    Schedule(rogue, target, delay, [spellId, customArg = std::move(customArg)](Unit* caster, Unit* delayedTarget)
    {
        caster->CastSpell(delayedTarget, spellId, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = customArg });
    });
}
static Unit* GetAttackTarget(Unit const* rogue)
{
    if (Player const* player = rogue->ToPlayer())
        if (Unit* selected = ObjectAccessor::GetUnit(*player, player->GetTarget()))
            if (selected->IsAlive() && player->IsValidAttackTarget(selected))
                return selected;

    if (Unit* victim = rogue->GetVictim())
        return victim;

    // whatever was hit last
    if (Unit* lastTarget = ObjectAccessor::GetUnit(*rogue, rogue->GetLastDamagedTargetGuid()))
        if (lastTarget->IsAlive() && rogue->IsValidAttackTarget(lastTarget))
            return lastTarget;

    return nullptr;
}

static std::vector<Unit*> GetEnemiesAround(Unit* rogue, WorldObject const* center, float radius, Unit const* exclude = nullptr)
{
    std::vector<Unit*> targets;
    Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(center, rogue, radius);
    Trinity::UnitListSearcher searcher(center, targets, check);
    Cell::VisitAllObjects(center, searcher, radius + EXTRA_CELL_SEARCH_RADIUS);
    std::erase_if(targets, [&](Unit* unit)
    {
        return unit == exclude || !unit->IsAlive() || !rogue->IsValidAttackTarget(unit) || unit->HasBreakableByDamageCrowdControlAura()
            || !rogue->IsWithinLOSInMap(unit);
    });
    return targets;
}
static float GetSoftCapMultiplier(size_t targets, float fullDamageTargets)
{
    if (fullDamageTargets <= 0.0f || targets <= fullDamageTargets)
        return 1.0f;

    return std::sqrt(fullDamageTargets / std::min<float>(targets, AOE_DAMAGE_TARGET_CAP));
}
static SpellEffectValue GetNonCriticalDamage(Unit const* rogue, Unit* target, SpellInfo const* spellInfo, int32 damage, bool isCrit)
{
    if (!isCrit)
        return damage;

    constexpr int32 sample = 100000;
    return SpellEffectValue(damage) * sample / Unit::SpellCriticalDamageBonus(rogue, spellInfo, sample, target);
}

// Adds damage to what remains of a periodic effect. The spells used for it have rolling periods
static void ApplyResidualDamage(Unit* rogue, Unit* target, uint32 spellId, SpellEffectValue damage)
{
    SpellInfo const* spellInfo = sSpellMgr->AssertSpellInfo(spellId, rogue->GetMap()->GetDifficultyID());
    SpellEffectValue amount = damage / std::max<uint32>(spellInfo->GetEffect(EFFECT_0).GetPeriodicTickCount(), 1);
    if (amount <= 0)
        return;

    rogue->CastSpell(target, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
    });
}

// Replaces an ability with a follow up for a short time. These auras have one effect for each version of the ability,
// the client only accepts the first effect that leads to the same follow up, so apply only the one that is needed
static void ReplaceAbility(Unit* rogue, uint32 overrideAuraId, uint32 abilityId)
{
    SpellInfo const* overrideAura = sSpellMgr->GetSpellInfo(overrideAuraId, rogue->GetMap()->GetDifficultyID());
    SpellInfo const* ability = sSpellMgr->GetSpellInfo(abilityId, rogue->GetMap()->GetDifficultyID());
    if (!overrideAura || !ability)
        return;

    for (SpellEffectInfo const& effect : overrideAura->GetEffects())
    {
        if (!effect.IsAura(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS))
            continue;

        if (effect.MiscValue ? uint32(effect.MiscValue) != ability->Id : !ability->IsAffected(SPELLFAMILY_ROGUE, effect.SpellClassMask))
            continue;

        rogue->AddAura(overrideAura, 1 << effect.EffectIndex, rogue);
        break;
    }
}

static SpellInfo const* GetSpellInfo(WorldObject const* object, uint32 spellId)
{
    return sSpellMgr->AssertSpellInfo(spellId, object->GetMap()->GetDifficultyID());
}

static void GiveEnergy(Unit* rogue, uint32 spellId, int32 amount)
{
    if (amount > 0)
        rogue->EnergizeBySpell(rogue, GetSpellInfo(rogue, spellId), amount, POWER_ENERGY);
}

static void GiveComboPoints(Unit* rogue, uint32 spellId, int32 amount)
{
    if (amount > 0)
        rogue->EnergizeBySpell(rogue, GetSpellInfo(rogue, spellId), amount, POWER_COMBO_POINTS);
}

static int32 GetComboPoints(Unit const* rogue) { return rogue->GetPower(POWER_COMBO_POINTS); }
static int32 GetMaxComboPoints(Unit const* rogue) { return rogue->GetMaxPower(POWER_COMBO_POINTS); }

static void CastDamage(Unit* rogue, Unit* target, uint32 spellId, SpellEffectValue damage, std::any customArg = {})
{
    if (damage < 1)
        return;

    rogue->CastSpell(target, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } },
        .CustomArg = std::move(customArg)
    });
}

static void CastTriggered(Unit* rogue, Unit* target, uint32 spellId, std::any customArg = {})
{
    rogue->CastSpell(target, spellId, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = std::move(customArg) });
}

static void RemoveStacks(Unit* unit, uint32 spellId, int32 stacks = 1, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    if (Aura* aura = unit->GetAura(spellId, casterGuid))
        aura->ModStackAmount(-stacks);
}

static int32 GetStacks(Unit const* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    Aura const* aura = unit->GetAura(spellId, casterGuid);
    return aura ? aura->GetStackAmount() : 0;
}

// Runs after the current spell is done, also after it hit its targets and gave its combo points
template <typename Callback>
static void RunLater(Unit* rogue, Milliseconds delay, Callback callback)
{
    rogue->m_Events.AddEventAtOffset([rogue, callback = std::move(callback)]() mutable { callback(rogue); }, delay);
}

static void RemoveBuffLater(Unit* rogue, uint32 spellId, Milliseconds delay, int32 stacks = 0)
{
    if (rogue->HasAura(spellId))
        RunLater(rogue, delay, [spellId, stacks](Unit* caster)
        {
            if (stacks)
                RemoveStacks(caster, spellId, stacks);
            else
                caster->RemoveAurasDueToSpell(spellId);
        });
}

static bool HasShadowDance(Unit const* rogue)
{
    return rogue->HasAura(SPELL_ROGUE_SHADOW_DANCE);
}

// Stealth and everything that allows to use abilities as if stealthed
static bool IsStealthed(Unit const* rogue, bool includeShadowDance = true)
{
    for (uint32 spellId : { SPELL_ROGUE_STEALTH, SPELL_ROGUE_STEALTH_SUBTERFUGE, SPELL_ROGUE_VANISH_AURA, SPELL_ROGUE_SUBTERFUGE_BUFF })
        if (rogue->HasAura(spellId))
            return true;

    return includeShadowDance && HasShadowDance(rogue);
}

static bool IsAffectedByModifiersOf(SpellInfo const* buff, SpellInfo const* spellInfo)
{
    for (SpellEffectInfo const& effect : buff->GetEffects())
    {
        if (effect.IsAura(SPELL_AURA_ADD_PCT_MODIFIER) || effect.IsAura(SPELL_AURA_ADD_FLAT_MODIFIER))
            if (spellInfo->IsAffected(buff->SpellFamilyName, effect.SpellClassMask) && effect.SpellClassMask)
                return true;

        if (effect.IsAura(SPELL_AURA_ADD_PCT_MODIFIER_BY_SPELL_LABEL) || effect.IsAura(SPELL_AURA_ADD_FLAT_MODIFIER_BY_SPELL_LABEL))
            if (spellInfo->HasLabel(effect.MiscValueB))
                return true;
    }
    return false;
}

static bool IsAffectedByModifiersOf(Unit const* rogue, uint32 buffId, SpellInfo const* spellInfo)
{
    return IsAffectedByModifiersOf(GetSpellInfo(rogue, buffId), spellInfo);
}

// Bleeds, poisons and Deathmark of the rogue
static int32 GetBleedCount(Unit const* rogue, Unit const* target)
{
    int32 count = 0;
    for (uint32 bleed : { SPELL_ROGUE_GARROTE, SPELL_ROGUE_RUPTURE, SPELL_ROGUE_INTERNAL_BLEEDING_DOT, SPELL_ROGUE_DOOMBLADE_BLEED, SPELL_ROGUE_DEATHMARK })
        count += target->HasAura(bleed, rogue->GetGUID()) ? 1 : 0;
    return count;
}

static int32 GetLethalPoisonCount(Unit const* rogue, Unit const* target)
{
    int32 count = 0;
    for (uint32 poison : { SPELL_ROGUE_DEADLY_POISON_DOT, SPELL_ROGUE_WOUND_POISON_DEBUFF, SPELL_ROGUE_AMPLIFYING_POISON_DEBUFF })
        count += target->HasAura(poison, rogue->GetGUID()) ? 1 : 0;
    return count;
}

static bool IsPoisoned(Unit const* rogue, Unit const* target)
{
    for (auto const& [_, poison] : PoisonAuraToDebuff)
        if (target->HasAura(poison, rogue->GetGUID()))
            return true;

    return target->HasAura(SPELL_ROGUE_KINGSBANE, rogue->GetGUID());
}

// Bonuses that depend on the target and are not part of the spell data
static float GetTargetDamageMultiplier(Unit const* rogue, Unit const* target, SpellInfo const* spellInfo, bool periodic)
{
    float multiplier = 1.0f;
    if (GetSpecialization(rogue) != ChrSpecialization::RogueAssassination)
        return multiplier;

    SpellInfo const* mastery = GetSpellInfo(rogue, SPELL_ROGUE_MASTERY_POTENT_ASSASSIN);
    bool isTails = spellInfo->Id == SPELL_ROGUE_FATEBOUND_COIN_TAILS_DAMAGE;
    bool isPoisonOrBleed = isTails
        || (spellInfo->Id != SPELL_ROGUE_ENVENOM && spellInfo->Id != SPELL_ROGUE_IMPLACABLE_STRIKES_NATURE
            && (spellInfo->IsAffected(SPELLFAMILY_ROGUE, mastery->GetEffect(EFFECT_0).SpellClassMask) || spellInfo->IsAffected(SPELLFAMILY_ROGUE, mastery->GetEffect(EFFECT_1).SpellClassMask)));

    if (isPoisonOrBleed)
        if (SpellEffectValue lethalDose = GetTalentValue(rogue, SPELL_ROGUE_LETHAL_DOSE, EFFECT_0))
            AddPct(multiplier, lethalDose * (GetBleedCount(rogue, target) + GetLethalPoisonCount(rogue, target)));

    if (SpellEffectValue zoldyck = GetTalentValue(rogue, SPELL_ROGUE_ZOLDYCK_RECIPE, EFFECT_0))
        if (target->HealthBelowPct(GetTalentValueAsInt(rogue, SPELL_ROGUE_ZOLDYCK_RECIPE, EFFECT_1)))
            if (isPoisonOrBleed || spellInfo->Id == SPELL_ROGUE_ENVENOM
                || (spellInfo->Id != SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE && (spellInfo->HasLabel(2694) || spellInfo->HasLabel(3936))))
                AddPct(multiplier, zoldyck);

    return multiplier;
}

/* Poisons */

static void CastPoison(Unit* rogue, Unit* target, uint32 weaponPoison)
{
    auto itr = std::ranges::find(PoisonAuraToDebuff, weaponPoison, &std::pair<uint32, uint32>::first);
    if (itr == PoisonAuraToDebuff.end())
        return;

    CastTriggered(rogue, target, itr->second);
    if (IsLethalPoison(weaponPoison) && target->HasAura(SPELL_ROGUE_KINGSBANE, rogue->GetGUID()))
        GiveBuff(rogue, SPELL_ROGUE_KINGSBANE_BUFF);
}

// The chance was already checked
static void ApplyWeaponPoison(Unit* rogue, Unit* target, uint32 weaponPoison, bool isGuaranteed, bool isSingleTarget)
{
    CastPoison(rogue, target, weaponPoison);

    if (!isGuaranteed && IsLethalPoison(weaponPoison) && target->HasAura(SPELL_ROGUE_DEATHMARK, rogue->GetGUID()))
        CastPoison(rogue, target, weaponPoison);

    if (weaponPoison == SPELL_ROGUE_WOUND_POISON && rogue->HasAura(SPELL_ROGUE_TIER_SET_ASSASSINATION_4PC))
        CastPoison(rogue, target, weaponPoison);

    if (isSingleTarget && roll_chance(GetTalentValue(rogue, SPELL_ROGUE_SECONDARY_POISONING, EFFECT_0)))
    {
        std::vector<Unit*> targets = GetEnemiesAround(rogue, target, 8.0f, target);
        if (!targets.empty())
        {
            Unit* secondTarget = Trinity::Containers::SelectRandomContainerElement(targets);
            CastTriggered(rogue, secondTarget, SPELL_ROGUE_SECONDARY_POISONING_DAMAGE);
            CastPoison(rogue, secondTarget, weaponPoison);
        }
    }
}

// Removes the oldest poisons of the same kind when there are too many
static void LimitWeaponPoisons(Unit* rogue, uint32 newPoison)
{
    std::vector<Aura*> others;
    for (auto const& [weaponPoison, _] : PoisonAuraToDebuff)
        if (weaponPoison != newPoison && IsLethalPoison(weaponPoison) == IsLethalPoison(newPoison))
            if (Aura* poison = rogue->GetAura(weaponPoison))
                others.push_back(poison);

    std::ranges::sort(others, {}, &Aura::GetApplyTime);
    int32 allowed = GetTalentValueAsInt(rogue, SPELL_ROGUE_DRAGON_TEMPERED_BLADES, EFFECT_0);
    for (int32 i = 0; i < int32(others.size()) - allowed; ++i)
        others[i]->Remove();
}

// For attacks that always apply poisons
static void ApplyAllWeaponPoisons(Unit* rogue, Unit* target, bool lethalOnly, bool isSingleTarget)
{
    for (auto const& [weaponPoison, _] : PoisonAuraToDebuff)
        if (rogue->HasAura(weaponPoison) && (!lethalOnly || IsLethalPoison(weaponPoison)))
            ApplyWeaponPoison(rogue, target, weaponPoison, true, isSingleTarget);
}

/* Supercharger */

static bool ConsumeSuperchargedComboPoint(Unit* rogue)
{
    for (auto itr = SuperchargedComboPoints.rbegin(); itr != SuperchargedComboPoints.rend(); ++itr)
    {
        if (!rogue->HasAura(*itr))
            continue;

        rogue->RemoveAurasDueToSpell(*itr);
        if (rogue->HasAura(SPELL_ROGUE_ECHOING_REPRIMAND))
            GiveBuff(rogue, SPELL_ROGUE_ECHOING_REPRIMAND_BUFF);
        return true;
    }
    return false;
}

static void SuperchargeComboPoints(Unit* rogue)
{
    int32 count = GetTalentValueAsInt(rogue, SPELL_ROGUE_SUPERCHARGER, EFFECT_0);
    for (uint32 spellId : SuperchargedComboPoints)
    {
        if (count <= 0)
            break;

        if (rogue->HasAura(spellId))
            continue;

        GiveBuff(rogue, spellId);
        --count;
    }
}

static void TriggerEchoingReprimand(Unit* rogue, Unit* target)
{
    if (!rogue->HasAura(SPELL_ROGUE_ECHOING_REPRIMAND_BUFF))
        return;

    rogue->RemoveAurasDueToSpell(SPELL_ROGUE_ECHOING_REPRIMAND_BUFF);
    CastDelayed(rogue, target, SPELL_ROGUE_ECHOING_REPRIMAND_DAMAGE, 1ms);
}

static void TriggerCutToTheChase(Unit* rogue, int32 comboPoints)
{
    int32 seconds = GetTalentValueAsInt(rogue, SPELL_ROGUE_CUT_TO_THE_CHASE, EFFECT_0) * comboPoints;
    if (seconds <= 0)
        return;

    if (Aura* sliceAndDice = rogue->GetAura(SPELL_ROGUE_SLICE_AND_DICE))
    {
        int32 maxDuration = int32((GetMaxComboPoints(rogue) + 1) * 6000 * 1.3f);
        int32 newDuration = std::max(sliceAndDice->GetDuration(), std::min(sliceAndDice->GetDuration() + seconds * IN_MILLISECONDS, maxDuration));
        sliceAndDice->SetMaxDuration(std::max(sliceAndDice->GetMaxDuration(), newDuration));
        sliceAndDice->SetDuration(newDuration);
    }
    else
        rogue->CastSpell(rogue, SPELL_ROGUE_SLICE_AND_DICE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_DURATION, seconds * IN_MILLISECONDS } }
        });
}

static EnumFlag<RogueSpellTraits> GetTraits(uint32 spellId, bool isPeriodic)
{
    if (!isPeriodic)
        return GetSpellTraits(spellId);

    return spellId == SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE ? RogueSpellTraits::NoShadowBlades : RogueSpellTraits::None;
}

// Bonuses to Shadow damage are included in what is copied from other schools
static float GetShadowDamageMultiplier(Unit const* rogue)
{
    float multiplier = 1.0f;
    AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_DEEPER_DAGGERS, EFFECT_0));
    AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_VEILTOUCHED, EFFECT_0));
    AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_DARK_BREW, EFFECT_1));
    AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_ANCIENT_ARTS_2, EFFECT_1));
    return multiplier;
}

static Item const* GetWeapon(Unit const* rogue, WeaponAttackType attackType)
{
    Player const* player = rogue->ToPlayer();
    return player ? player->GetWeaponForAttack(attackType, true) : nullptr;
}

static bool HasDagger(Unit const* rogue, WeaponAttackType attackType)
{
    Item const* weapon = GetWeapon(rogue, attackType);
    return weapon && weapon->GetTemplate()->GetSubClass() == ITEM_SUBCLASS_WEAPON_DAGGER;
}

// in seconds, without haste
static float GetWeaponSpeed(Unit const* rogue, WeaponAttackType attackType)
{
    Item const* weapon = GetWeapon(rogue, attackType);
    return weapon ? weapon->GetTemplate()->GetDelay() / float(IN_MILLISECONDS) : 0.0f;
}

static float GetHasteMultiplier(Unit const* rogue)
{
    return 1.0f / rogue->m_unitData->ModHaste;
}
}

namespace Rogue
{
/* Deathstalker */

static Unit* GetMarkedTarget(Unit const* rogue)
{
    spell_rog_specialization const* state = GetState(rogue);
    if (!state || state->MarkedTarget.IsEmpty())
        return nullptr;

    Unit* target = ObjectAccessor::GetUnit(*rogue, state->MarkedTarget);
    return target && target->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID()) ? target : nullptr;
}

static void ConsumeDeathstalkersMark(Unit* rogue, Unit* target, uint32 finisherId)
{
    RemoveStacks(target, SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, 1, rogue->GetGUID());

    if (rogue->HasAura(SPELL_ROGUE_UNSHAKEABLE_DRIVE))
        GiveBuff(rogue, SPELL_ROGUE_UNSHAKEABLE_DRIVE_BUFF);

    bool isLastStack = !target->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID());

    CastTriggered(rogue, target, SPELL_ROGUE_DEATHSTALKERS_MARK_DAMAGE);
    if (rogue->HasAura(SPELL_ROGUE_MASS_CASUALTY))
        if (finisherId == SPELL_ROGUE_BLACK_POWDER || GetSpecialization(rogue) == ChrSpecialization::RogueAssassination)
            CastTriggered(rogue, target, SPELL_ROGUE_DEATHSTALKERS_MARK_MASS_CASUALTY, target->GetGUID());

    if (int32 reduction = GetTalentValueAsInt(rogue, SPELL_ROGUE_SHADEWALKER, EFFECT_0))
        rogue->GetSpellHistory()->ModifyChargeRecoveryTime(GetSpellInfo(rogue, SPELL_ROGUE_SHADOWSTEP)->ChargeCategoryId, Milliseconds(reduction));

    if (isLastStack && rogue->HasAura(SPELL_ROGUE_DARKEST_NIGHT))
        RunLater(rogue, 1ms, [](Unit* caster) { CastTriggered(caster, caster, SPELL_ROGUE_DARKEST_NIGHT_BUFF); });
}

static void ApplyDeathstalkersMark(Unit* rogue, Unit* target, int32 stacks)
{
    spell_rog_specialization* state = GetState(rogue);
    if (!state || !rogue->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK) || GetMarkedTarget(rogue))
        return;

    rogue->CastSpell(target, SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
    });
    state->MarkedTarget = target->GetGUID();

    if (SpellEffectValue chance = GetTalentValue(rogue, SPELL_ROGUE_QUIETUS_CELERIS, EFFECT_0))
        if (roll_chance(100.0f * float(chance / GetTalentValue(rogue, SPELL_ROGUE_QUIETUS_CELERIS, EFFECT_1))))
            ConsumeDeathstalkersMark(rogue, target, 0);
}

static void TriggerDeathstalkersMark(Unit* rogue, Unit* target, SpellInfo const* finisher, RogueSpellModifiers const& modifiers)
{
    if (!rogue->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK))
        return;

    if (rogue->HasAura(SPELL_ROGUE_DARKEST_NIGHT_BUFF))
    {
        if (modifiers.DarkestNight)
        {
            ApplyDeathstalkersMark(rogue, target, GetSpellValue(rogue, SPELL_ROGUE_DARKEST_NIGHT_BUFF, EFFECT_2));
            RemoveBuffLater(rogue, SPELL_ROGUE_DARKEST_NIGHT_BUFF, 1ms);
        }
        return;
    }

    if (modifiers.EffectiveComboPoints >= GetTalentValueAsInt(rogue, SPELL_ROGUE_DEATHSTALKERS_MARK, EFFECT_1)
        && target->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID()))
        ConsumeDeathstalkersMark(rogue, target, finisher->Id);
}

/* Fatebound */

enum class FateboundCoin { Heads, Tails, Edge };

static void FlipFateboundCoin(Unit* rogue, Unit* target, FateboundCoin coin, Milliseconds delay)
{
    RunLater(rogue, delay, [coin, targetGuid = target->GetGUID()](Unit* caster)
    {
        if (coin != FateboundCoin::Tails)
        {
            GiveBuff(caster, SPELL_ROGUE_FATEBOUND_COIN_HEADS);
            if (coin == FateboundCoin::Heads)
                caster->RemoveAurasDueToSpell(SPELL_ROGUE_FATEBOUND_COIN_TAILS);
        }
        if (coin != FateboundCoin::Heads)
        {
            Unit* coinTarget = ObjectAccessor::GetUnit(*caster, targetGuid);
            if (!coinTarget || !coinTarget->IsAlive())
                coinTarget = GetAttackTarget(caster);
            if (coinTarget)
                CastTriggered(caster, coinTarget, SPELL_ROGUE_FATEBOUND_COIN_TAILS_DAMAGE);

            // the attack is calculated before the streak of the other face ends
            RunLater(caster, 1ms, [coin](Unit* flipper)
            {
                GiveBuff(flipper, SPELL_ROGUE_FATEBOUND_COIN_TAILS);
                if (coin == FateboundCoin::Tails)
                    flipper->RemoveAurasDueToSpell(SPELL_ROGUE_FATEBOUND_COIN_HEADS);
            });
        }

        if (caster->HasAura(SPELL_ROGUE_CHOSENS_REVELRY))
            CastTriggered(caster, caster, SPELL_ROGUE_CHOSENS_REVELRY_HEAL);
    });

    if (rogue->HasAura(SPELL_ROGUE_RUSH_TO_THE_INEVITABLE))
    {
        bool isAssassination = GetSpecialization(rogue) == ChrSpecialization::RogueAssassination;
        SpellEffIndex effIndex = coin == FateboundCoin::Edge ? (isAssassination ? EFFECT_2 : EFFECT_3) : (isAssassination ? EFFECT_0 : EFFECT_1);
        GiveEnergy(rogue, SPELL_ROGUE_RUSH_TO_THE_INEVITABLE, GetTalentValueAsInt(rogue, SPELL_ROGUE_RUSH_TO_THE_INEVITABLE, effIndex));
    }

    if (rogue->HasAura(SPELL_ROGUE_LUCKY_COIN) && !rogue->HasAura(SPELL_ROGUE_LUCKY_COIN_BUFF))
    {
        GiveBuff(rogue, SPELL_ROGUE_FATEBOUND_COIN_FLIPS);
        if (GetStacks(rogue, SPELL_ROGUE_FATEBOUND_COIN_FLIPS) >= GetTalentValueAsInt(rogue, SPELL_ROGUE_LUCKY_COIN, EFFECT_0))
            RunLater(rogue, 1200ms, [](Unit* caster)
            {
                if (!caster->HasAura(SPELL_ROGUE_FATEBOUND_COIN_FLIPS))
                    return;

                caster->RemoveAurasDueToSpell(SPELL_ROGUE_FATEBOUND_COIN_FLIPS);
                GiveBuff(caster, SPELL_ROGUE_LUCKY_COIN_BUFF);
            });
    }
}

static void TriggerHandOfFate(Unit* rogue, Unit* target, RogueSpellModifiers const& modifiers, bool isBiased, Milliseconds delay = 1ms)
{
    if (!rogue->HasAura(SPELL_ROGUE_HAND_OF_FATE) || modifiers.EffectiveComboPoints < GetTalentValueAsInt(rogue, SPELL_ROGUE_HAND_OF_FATE, EFFECT_0))
        return;

    int32 heads = GetStacks(rogue, SPELL_ROGUE_FATEBOUND_COIN_HEADS);
    int32 tails = GetStacks(rogue, SPELL_ROGUE_FATEBOUND_COIN_TAILS);
    bool isHeads;
    if (heads == tails)
        isHeads = roll_chance(50.0f);
    else
    {
        float matchChance = 1.0f;
        if (isBiased)
            matchChance += GetTalentValue(rogue, SPELL_ROGUE_MEAN_STREAK, EFFECT_0) / 100.0f;
        matchChance += GetTalentValue(rogue, SPELL_ROGUE_DESTINY_DEFINED, EFFECT_2) / 100.0f;
        if (rogue->HasAura(SPELL_ROGUE_LUCKY_COIN_BUFF))
            matchChance += GetSpellValue(rogue, SPELL_ROGUE_LUCKY_COIN_BUFF, EFFECT_4) / 100.0f;

        bool isMatch = roll_chance(50.0f * matchChance);
        isHeads = isMatch == (heads > tails);
    }

    FateboundCoin coin = isHeads ? FateboundCoin::Heads : FateboundCoin::Tails;
    FlipFateboundCoin(rogue, target, coin, delay);

    // breaking a long streak
    if (int32 streak = GetTalentValueAsInt(rogue, SPELL_ROGUE_CONTROLLED_CHAOS, EFFECT_0))
        if ((isHeads && tails >= streak) || (!isHeads && heads >= streak))
            FlipFateboundCoin(rogue, target, coin, delay + 250ms);
}

static void TriggerOverflowingPurse(Unit* rogue, Unit* target, RogueSpellModifiers const& modifiers)
{
    SpellEffIndex effIndex = GetSpecialization(rogue) == ChrSpecialization::RogueAssassination ? EFFECT_2 : EFFECT_1;
    if (!roll_chance(GetTalentValue(rogue, SPELL_ROGUE_OVERFLOWING_PURSE, effIndex)))
        return;

    for (int32 i = 1; i < GetTalentValueAsInt(rogue, SPELL_ROGUE_OVERFLOWING_PURSE, EFFECT_0); ++i)
        TriggerHandOfFate(rogue, target, modifiers, true, 200ms * i);
}

static void TriggerEdgeCase(Unit* rogue, Unit* target)
{
    if (rogue->HasAura(SPELL_ROGUE_EDGE_CASE))
        FlipFateboundCoin(rogue, target, FateboundCoin::Edge, 1ms);
}

/* Trickster */

static bool IsCloudCoverActive(Unit const* rogue)
{
    return rogue->HasAura(SPELL_ROGUE_CLOUD_COVER_BUFF);
}

static void ApplyFazed(Unit* rogue, Unit* target)
{
    if (!rogue->HasAura(SPELL_ROGUE_UNSEEN_BLADE))
        return;

    CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
    if (IsCloudCoverActive(rogue))
        args.AddSpellMod(SPELLVALUE_DURATION, GetSpellInfo(rogue, SPELL_ROGUE_CLOUD_COVER_AREA)->GetDuration());
    rogue->CastSpell(target, SPELL_ROGUE_FAZED, args);
}

static void ActivateCloudCover(Unit* rogue)
{
    if (!rogue->HasAura(SPELL_ROGUE_CLOUD_COVER))
        return;

    int32 duration = GetSpellInfo(rogue, SPELL_ROGUE_CLOUD_COVER_AREA)->GetDuration()
        + GetTalentValueAsInt(rogue, SPELL_ROGUE_CLOUD_COVER, GetSpecialization(rogue) == ChrSpecialization::RogueOutlaw ? EFFECT_0 : EFFECT_1);

    rogue->CastSpell(rogue, SPELL_ROGUE_CLOUD_COVER_AREA, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
    });
    rogue->CastSpell(rogue, SPELL_ROGUE_CLOUD_COVER_BUFF, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
    });
}

static void GiveFlawlessForm(Unit* rogue, int32 stacks = 1)
{
    if (rogue->HasAura(SPELL_ROGUE_FLAWLESS_FORM))
        GiveIndependentStacks(rogue, SPELL_ROGUE_FLAWLESS_FORM_BUFF, stacks);
}

static void TriggerUnseenBlade(Unit* rogue, Unit* target)
{
    spell_rog_specialization* state = GetState(rogue);
    if (!state || !rogue->HasAura(SPELL_ROGUE_UNSEEN_BLADE) || GameTime::Now() < state->UnseenBladeCooldown)
        return;

    if (state->DisorientingStrikes > 0)
        --state->DisorientingStrikes;
    else
    {
        if (rogue->HasAura(SPELL_ROGUE_UNSEEN_BLADE_COOLDOWN))
            return;

        GiveBuff(rogue, SPELL_ROGUE_UNSEEN_BLADE_COOLDOWN);
    }

    state->UnseenBladeCooldown = GameTime::Now() + 750ms;
    CastDelayed(rogue, target, SPELL_ROGUE_UNSEEN_BLADE_DAMAGE, 1ms);
    if (roll_chance(GetTalentValue(rogue, SPELL_ROGUE_FLASHING_STEEL, EFFECT_1)))
        CastDelayed(rogue, target, SPELL_ROGUE_UNSEEN_BLADE_DAMAGE, 200ms);
}

/* Stealth */

static void EnterStealth(Unit* rogue, bool isVanishOrShadowDance)
{
    struct StealthBonus { uint32 TalentId; uint32 BuffId; };
    static constexpr std::array<StealthBonus, 5> bonuses =
    {{
        { SPELL_ROGUE_IMPROVED_GARROTE, SPELL_ROGUE_IMPROVED_GARROTE_STEALTH },
        { SPELL_ROGUE_PREMEDITATION,    SPELL_ROGUE_PREMEDITATION_BUFF       },
        { SPELL_ROGUE_SILENT_STORM,     SPELL_ROGUE_SILENT_STORM_BUFF        },
        { SPELL_ROGUE_SHADOW_FOCUS,     SPELL_ROGUE_SHADOW_FOCUS_EFFECT      },
        { SPELL_ROGUE_FADE_TO_NOTHING,  SPELL_ROGUE_FADE_TO_NOTHING_BUFF     }
    }};

    rogue->RemoveAurasDueToSpell(SPELL_ROGUE_IMPROVED_GARROTE_AFTER_STEALTH);
    for (StealthBonus const& bonus : bonuses)
        if (rogue->HasAura(bonus.TalentId))
            GiveBuff(rogue, bonus.BuffId);

    if (isVanishOrShadowDance && rogue->HasAura(SPELL_ROGUE_SHOT_IN_THE_DARK))
        GiveBuff(rogue, SPELL_ROGUE_SHOT_IN_THE_DARK_BUFF);

    if (rogue->IsInCombat() && rogue->HasAura(SPELL_ROGUE_MASTER_OF_SHADOWS))
        CastTriggered(rogue, rogue, SPELL_ROGUE_MASTER_OF_SHADOWS_ENERGIZE);
}

// Checks what remains, there can be more than one source of stealth
static void LeaveStealth(Unit* rogue)
{
    // the ability that ends stealth still benefits from it
    RunLater(rogue, 2ms, [](Unit* caster)
    {
        if (!IsStealthed(caster, false))
        {
            if (caster->HasAura(SPELL_ROGUE_IMPROVED_GARROTE_STEALTH))
            {
                caster->RemoveAurasDueToSpell(SPELL_ROGUE_IMPROVED_GARROTE_STEALTH);
                GiveBuff(caster, SPELL_ROGUE_IMPROVED_GARROTE_AFTER_STEALTH);
            }
            caster->RemoveAurasDueToSpell(SPELL_ROGUE_PREMEDITATION_BUFF);
        }

        if (!IsStealthed(caster))
            caster->RemoveAurasDueToSpell(SPELL_ROGUE_SHADOW_FOCUS_EFFECT);
    });
}

// Attacked from Stealth or Vanish, Subterfuge delays the end of it
static void BreakStealth(Unit* rogue, AuraRemoveMode removeMode)
{
    if (removeMode != AURA_REMOVE_BY_CANCEL && removeMode != AURA_REMOVE_BY_DEATH && rogue->IsAlive())
    {
        SpellEffIndex durationIndex = GetSpecialization(rogue) == ChrSpecialization::RogueSubtely ? EFFECT_3 : EFFECT_1;
        if (int32 duration = GetTalentValueAsInt(rogue, SPELL_ROGUE_SUBTERFUGE, durationIndex))
        {
            rogue->CastSpell(rogue, SPELL_ROGUE_SUBTERFUGE_BUFF, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
            });
            if (rogue->HasAura(SPELL_ROGUE_SUBTERFUGE_BUFF))
                return;
        }
    }

    rogue->RemoveAurasDueToSpell(SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA);
    LeaveStealth(rogue);
}

/* Subtlety */

static void GiveFindWeakness(Unit* rogue, Milliseconds duration = 0ms)
{
    if (duration == 0ms && !rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS))
        return;

    if (Aura* findWeakness = rogue->GetAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF); findWeakness && duration > 0ms)
        if (findWeakness->GetDuration() >= duration.count())
            return;

    CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
    if (duration > 0ms)
        args.AddSpellMod(SPELLVALUE_DURATION, duration.count());
    rogue->CastSpell(rogue, SPELL_ROGUE_FIND_WEAKNESS_BUFF, args);
}

static void GiveShadowTechniques(Unit* rogue, bool ignoreShadowcraft = false)
{
    int32 stacks = 1;
    if (!ignoreShadowcraft && HasShadowDance(rogue) && rogue->HasAura(SPELL_ROGUE_SHADOWCRAFT))
        ++stacks;
    GiveBuff(rogue, SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF, stacks);
}

static void TriggerShadowTechniques(Unit* rogue)
{
    spell_rog_specialization* state = GetState(rogue);
    if (!state || !rogue->HasAura(SPELL_ROGUE_SHADOW_TECHNIQUES))
        return;

    int32 required = 3;
    if (HasShadowDance(rogue) && rogue->HasAura(SPELL_ROGUE_SHADOWCRAFT))
        --required;

    ++state->ShadowTechniquesCounter;
    if (state->ShadowTechniquesCounter < required && (state->ShadowTechniquesCounter != 2 || !roll_chance(50.0f)))
        return;

    if (!state->StartCooldown(state->ShadowTechniquesCooldown, 450ms))
        return;

    state->ShadowTechniquesCounter = 0;
    GiveShadowTechniques(rogue);
}

static uint32 GetShadowCloneSpell(uint32 spellId)
{
    switch (spellId)
    {
        case SPELL_ROGUE_BACKSTAB:          return SPELL_ROGUE_BACKSTAB_CLONE;
        case SPELL_ROGUE_GLOOMBLADE:        return SPELL_ROGUE_GLOOMBLADE_CLONE;
        case SPELL_ROGUE_SHADOWSTRIKE:      return SPELL_ROGUE_SHADOWSTRIKE_CLONE;
        case SPELL_ROGUE_SHURIKEN_STORM:    return SPELL_ROGUE_SHURIKEN_STORM_CLONE;
        case SPELL_ROGUE_SHURIKEN_TOSS:     return SPELL_ROGUE_SHURIKEN_TOSS_CLONE;
        case SPELL_ROGUE_GOREMAWS_BITE:     return SPELL_ROGUE_GOREMAWS_BITE_CLONE;
        case SPELL_ROGUE_COUP_DE_GRACE:
        case SPELL_ROGUE_EVISCERATE:        return SPELL_ROGUE_EVISCERATE_CLONE;
        case SPELL_ROGUE_BLACK_POWDER:      return SPELL_ROGUE_BLACK_POWDER_CLONE;
        case SPELL_ROGUE_SECRET_TECHNIQUE:  return SPELL_ROGUE_SECRET_TECHNIQUE_ANCIENT_CLONE;
        default:
            break;
    }
    return 0;
}

static bool TriggerShadowClone(Unit* rogue, Unit* target, uint32 originalSpellId, RogueSpellModifiers modifiers, SpellEffectValue chance,
    Milliseconds delay, bool isAncientArts)
{
    uint32 cloneSpellId = GetShadowCloneSpell(originalSpellId);
    if (!cloneSpellId || !roll_chance(chance))
        return false;

    modifiers.IsSecondary = true;
    if (originalSpellId == SPELL_ROGUE_COUP_DE_GRACE)
        modifiers.DamageMultiplier *= 1.3f;

    // clones are calculated like the original attack, even when the buffs run out before they hit
    CastDelayed(rogue, target, cloneSpellId, delay, modifiers);

    if (isAncientArts && roll_chance(GetTalentValue(rogue, SPELL_ROGUE_ANCIENT_ARTS_2, EFFECT_0)))
        RunLater(rogue, delay, [](Unit* caster) { GiveShadowTechniques(caster); });
    return true;
}

// Fills up combo points with what Shadow Techniques has stored
static int32 ConsumeShadowTechniques(Unit* rogue)
{
    int32 stacks = std::min(GetStacks(rogue, SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF), GetMaxComboPoints(rogue) - GetComboPoints(rogue));
    if (stacks <= 0)
        return 0;

    GiveComboPoints(rogue, SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF, stacks);
    RemoveStacks(rogue, SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF, stacks);
    return stacks;
}

static void TriggerAncientArtsClone(Unit* rogue, Unit* target, uint32 spellId, RogueSpellModifiers const& modifiers, int32 stacks, Milliseconds delay)
{
    if (SpellEffectValue chance = GetTalentValue(rogue, SPELL_ROGUE_ANCIENT_ARTS_1, EFFECT_0) * stacks; chance > 0)
        TriggerShadowClone(rogue, target, spellId, modifiers, chance, delay, true);
}

static void TriggerWeaponmaster(Unit* rogue, Unit* target, uint32 spellId, RogueSpellModifiers const& modifiers)
{
    spell_rog_specialization* state = GetState(rogue);
    SpellEffectValue chance = GetTalentValue(rogue, SPELL_ROGUE_WEAPONMASTER, EFFECT_0);
    if (!state || chance <= 0)
        return;

    TimePoint& cooldown = state->WeaponmasterCooldowns.try_emplace(target->GetGUID(), TimePoint::min()).first->second;
    if (GameTime::Now() >= cooldown && TriggerShadowClone(rogue, target, spellId, modifiers, chance, 200ms, false))
        cooldown = GameTime::Now() + 500ms;
}

static void TriggerDanseMacabre(Unit* rogue, Unit* target, uint32 spellId)
{
    spell_rog_specialization* state = GetState(rogue);
    if (!state || !HasShadowDance(rogue) || !rogue->HasAura(SPELL_ROGUE_DANSE_MACABRE)
        || !state->StartCooldown(state->DanseMacabreCooldown, 500ms))
        return;

    if (state->DanseMacabreSpells.insert(spellId).second)
        CastTriggered(rogue, target, SPELL_ROGUE_LASHE_MACABRE);
}

// Common to everything that generates combo points, runs after the ability gave its own
static void AfterSubtletyGenerator(Unit* rogue, Unit* target, uint32 spellId, RogueSpellModifiers const& modifiers)
{
    if (rogue->HasAura(SPELL_ROGUE_PREMEDITATION_BUFF))
    {
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_PREMEDITATION_BUFF);
        GiveComboPoints(rogue, SPELL_ROGUE_PREMEDITATION, GetTalentValueAsInt(rogue, SPELL_ROGUE_PREMEDITATION, EFFECT_0));
    }

    int32 stacks = ConsumeShadowTechniques(rogue);
    if (stacks)
        TriggerAncientArtsClone(rogue, target, spellId, modifiers, stacks, 200ms);

    if (int32 required = GetTalentValueAsInt(rogue, SPELL_ROGUE_ANCIENT_ARTS_3, EFFECT_0))
        if (GetStacks(rogue, SPELL_ROGUE_SHADOW_TECHNIQUES_BUFF) >= required)
            GiveBuff(rogue, SPELL_ROGUE_ANCIENT_ARTS_BUFF);

    TriggerDanseMacabre(rogue, target, spellId);
}

/* Fatebound */

// Shadowstep and Grappling Hook can be used a second time
static void TriggerDeathsArrival(Unit* rogue, uint32 buffId)
{
    if (rogue->HasAura(SPELL_ROGUE_DEATHS_ARRIVAL) && !rogue->HasAura(buffId))
        GiveBuff(rogue, buffId);
    else
        rogue->RemoveAurasDueToSpell(buffId);
}

/* Outlaw */

static void TriggerFangStrike(Unit* rogue)
{
    if (roll_chance(GetTalentValue(rogue, SPELL_ROGUE_TIER_SET_OUTLAW_4PC, EFFECT_0)))
        GiveBuff(rogue, SPELL_ROGUE_FANG_STRIKE);
}

// Sinister Strike hits an additional time, Ambush only prepares Pistol Shot
static void TriggerOpportunity(Unit* rogue, Unit* target, bool strikeAgain)
{
    if (!roll_chance(GetTalentValue(rogue, SPELL_ROGUE_OPPORTUNITY, EFFECT_0)))
        return;

    GiveBuff(rogue, SPELL_ROGUE_OPPORTUNITY_BUFF, 1 + GetTalentValueAsInt(rogue, SPELL_ROGUE_FAN_THE_HAMMER, EFFECT_0));
    if (rogue->HasAura(SPELL_ROGUE_DEAL_FATE))
        CastTriggered(rogue, rogue, SPELL_ROGUE_DEAL_FATE_ENERGIZE);
    if (rogue->HasAura(SPELL_ROGUE_FLICKERING_STEEL))
        CastTriggered(rogue, rogue, SPELL_ROGUE_FLICKERING_STEEL_ENERGIZE);
    if (strikeAgain)
        CastDelayed(rogue, target, SPELL_ROGUE_SINISTER_STRIKE_EXTRA, 300ms, RogueSpellModifiers{ .IsSecondary = true });
}

static int32 GetRollTheBonesRank(Unit const* rogue)
{
    int32 rank = 0;
    for (uint32 spellId : { SPELL_ROGUE_ROLL_THE_BONES_1, SPELL_ROGUE_ROLL_THE_BONES_2, SPELL_ROGUE_ROLL_THE_BONES_3, SPELL_ROGUE_ROLL_THE_BONES_4 })
    {
        ++rank;
        if (rogue->HasAura(spellId))
            return rank;
    }
    return 0;
}

// Every application has its own duration, the longest is shown
static void GiveBetweenTheEyes(Unit* rogue, Milliseconds duration)
{
    int32 newDuration = int32(duration.count());
    if (Aura* buff = rogue->GetAura(SPELL_ROGUE_BETWEEN_THE_EYES, rogue->GetGUID()))
        buff->AddStackWithDuration(newDuration);
    else if (Aura* newBuff = rogue->AddAura(GetSpellInfo(rogue, SPELL_ROGUE_BETWEEN_THE_EYES), (1 << EFFECT_1) | (1 << EFFECT_2) | (1 << EFFECT_3), rogue))
    {
        newBuff->SetMaxDuration(newDuration);
        newBuff->SetDuration(newDuration);
    }
}

static void ActivateDisorientingStrikes(Unit* rogue)
{
    GiveFlawlessForm(rogue);
    if (spell_rog_specialization* state = GetState(rogue))
        if (int32 strikes = GetTalentValueAsInt(rogue, SPELL_ROGUE_DISORIENTING_STRIKES, EFFECT_1))
            state->DisorientingStrikes = strikes;
}

static void TriggerRestlessBlades(Unit* rogue, int32 comboPoints)
{
    float seconds = GetTalentValue(rogue, SPELL_ROGUE_RESTLESS_BLADES, EFFECT_0) / 10.0f * comboPoints;
    if (seconds <= 0.0f)
        return;

    Milliseconds reduction = -duration_cast<Milliseconds>(FloatSeconds(seconds));
    for (uint32 spellId : { SPELL_ROGUE_ADRENALINE_RUSH, SPELL_ROGUE_BETWEEN_THE_EYES, SPELL_ROGUE_BLADE_FLURRY, SPELL_ROGUE_BLADE_RUSH,
        SPELL_ROGUE_GRAPPLING_HOOK, SPELL_ROGUE_KILLING_SPREE, SPELL_ROGUE_ROLL_THE_BONES, SPELL_ROGUE_SPRINT, SPELL_ROGUE_KEEP_IT_ROLLING })
    {
        SpellInfo const* spellInfo = GetSpellInfo(rogue, spellId);
        if (spellInfo->ChargeCategoryId)
            rogue->GetSpellHistory()->ModifyChargeRecoveryTime(spellInfo->ChargeCategoryId, reduction);
        else
            rogue->GetSpellHistory()->ModifyCooldown(spellInfo, reduction, true);
    }
}

static void TriggerRuthlessness(Unit* rogue, RogueSpellModifiers const& modifiers)
{
    Aura const* ruthlessness = rogue->GetAura(SPELL_ROGUE_RUTHLESSNESS);
    if (!ruthlessness)
        return;

    int32 comboPoints = modifiers.EffectiveComboPoints;
    if (modifiers.IsFree)
        comboPoints = std::max(0, comboPoints - GetMaxComboPoints(rogue));

    float chance = ruthlessness->GetSpellInfo()->GetEffect(EFFECT_0).PointsPerResource * comboPoints;
    int32 gain = 0;
    if (chance > 100.0f)
    {
        ++gain;
        chance -= 100.0f;
    }
    if (roll_chance(chance))
        ++gain;

    GiveComboPoints(rogue, SPELL_ROGUE_COMBO_POINT, gain);
}

static void TriggerDeadlyPursuit(Unit* rogue, int32 comboPoints)
{
    spell_rog_specialization* state = GetState(rogue);
    if (!state || !rogue->HasAura(SPELL_ROGUE_DEADLY_PURSUIT))
        return;

    if (rogue->HasAura(SPELL_ROGUE_DEADLY_PURSUIT_RECOVERY))
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_DEADLY_PURSUIT_RECOVERY);
    else if (Aura* pursuit = rogue->GetAura(SPELL_ROGUE_DEADLY_PURSUIT_BUFF))
        pursuit->RefreshDuration();
    else
    {
        state->DeadlyPursuitComboPoints += comboPoints;
        if (state->DeadlyPursuitComboPoints >= GetTalentValueAsInt(rogue, SPELL_ROGUE_DEADLY_PURSUIT, EFFECT_0))
        {
            state->DeadlyPursuitComboPoints = 0;
            GiveBuff(rogue, SPELL_ROGUE_DEADLY_PURSUIT_BUFF);
        }
    }
}

static void TriggerPalmedBullets(Unit* rogue, int32 comboPoints)
{
    if (!roll_chance(GetTalentValue(rogue, SPELL_ROGUE_GRAVEDIGGER_3, EFFECT_0) * comboPoints))
        return;

    GiveBuff(rogue, SPELL_ROGUE_PALMED_BULLETS);
    if (GetStacks(rogue, SPELL_ROGUE_PALMED_BULLETS) >= GetTalentValueAsInt(rogue, SPELL_ROGUE_GRAVEDIGGER_3, EFFECT_1))
        GiveBuff(rogue, SPELL_ROGUE_GRAVEDIGGER_BUFF);
}

static void TriggerScoundrelStrike(Unit* rogue, Unit* target, int32 comboPoints)
{
    if (rogue->HasAura(SPELL_ROGUE_GRAVEDIGGER_2) && comboPoints >= GetTalentValueAsInt(rogue, SPELL_ROGUE_GRAVEDIGGER_2, EFFECT_0))
        CastDelayed(rogue, target, SPELL_ROGUE_SCOUNDREL_STRIKE, 200ms);
}

/* Assassination */

static void ApplyCausticSpatter(Unit* rogue, Unit* target)
{
    if (rogue->HasAura(SPELL_ROGUE_CAUSTIC_SPATTER))
        CastTriggered(rogue, target, SPELL_ROGUE_CAUSTIC_SPATTER_DEBUFF);
}

static std::vector<Unit*> GetRupturedTargets(Unit* rogue)
{
    std::vector<Unit*> targets = GetEnemiesAround(rogue, rogue, 100.0f);
    std::erase_if(targets, [rogue](Unit const* target) { return !target->HasAura(SPELL_ROGUE_RUPTURE, rogue->GetGUID()); });
    return targets;
}

static void UpdateScentOfBlood(Unit* rogue)
{
    if (!rogue->HasAura(SPELL_ROGUE_SCENT_OF_BLOOD))
        return;

    int32 wanted = std::min<int32>(GetRupturedTargets(rogue).size() * GetTalentValueAsInt(rogue, SPELL_ROGUE_SCENT_OF_BLOOD, EFFECT_0),
        GetTalentValueAsInt(rogue, SPELL_ROGUE_SCENT_OF_BLOOD, EFFECT_1));
    int32 current = GetStacks(rogue, SPELL_ROGUE_SCENT_OF_BLOOD_BUFF);
    if (wanted > current)
        GiveBuff(rogue, SPELL_ROGUE_SCENT_OF_BLOOD_BUFF, wanted - current);
    else if (wanted < current)
        RemoveStacks(rogue, SPELL_ROGUE_SCENT_OF_BLOOD_BUFF, current - wanted);

    // it stays as long as there are Ruptures
    if (Aura* scentOfBlood = rogue->GetAura(SPELL_ROGUE_SCENT_OF_BLOOD_BUFF))
    {
        scentOfBlood->SetMaxDuration(-1);
        scentOfBlood->SetDuration(-1);
    }
}
}

namespace Rogue
{
static bool ScalesWithComboPoints(uint32 spellId)
{
    switch (spellId)
    {
        case SPELL_ROGUE_ENVENOM:
        case SPELL_ROGUE_DISPATCH:
        case SPELL_ROGUE_BETWEEN_THE_EYES:
        case SPELL_ROGUE_EVISCERATE:
        case SPELL_ROGUE_EVISCERATE_CLONE:
        case SPELL_ROGUE_EVISCERATE_SHADOW:
        case SPELL_ROGUE_BLACK_POWDER:
        case SPELL_ROGUE_BLACK_POWDER_CLONE:
        case SPELL_ROGUE_BLACK_POWDER_SHADOW:
        case SPELL_ROGUE_SECRET_TECHNIQUE_PLAYER:
        case SPELL_ROGUE_SECRET_TECHNIQUE_CLONE:
        case SPELL_ROGUE_SECRET_TECHNIQUE_ANCIENT_CLONE:
        case SPELL_ROGUE_COUP_DE_GRACE_1:
        case SPELL_ROGUE_COUP_DE_GRACE_2:
        case SPELL_ROGUE_COUP_DE_GRACE_3:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_1:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2:
        case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3:
            return true;
        default:
            break;
    }
    return false;
}

// Number of targets that take full damage, 0 if there is no limit
static float GetFullDamageTargets(SpellInfo const* spellInfo)
{
    switch (spellInfo->Id)
    {
        case SPELL_ROGUE_FAN_OF_KNIVES:
            return spellInfo->GetEffect(EFFECT_2).CalcValue();
        case SPELL_ROGUE_CRIMSON_TEMPEST:
            return spellInfo->GetEffect(EFFECT_3).CalcValue();
        case SPELL_ROGUE_BLACK_POWDER:
        case SPELL_ROGUE_BLACK_POWDER_CLONE:
        case SPELL_ROGUE_BLACK_POWDER_SHADOW:
        case SPELL_ROGUE_SHURIKEN_STORM:
        case SPELL_ROGUE_SHURIKEN_STORM_CLONE:
        case SPELL_ROGUE_BLADE_RUSH_DAMAGE:
        case SPELL_ROGUE_DEATHSTALKERS_MARK_MASS_CASUALTY:
            return 8.0f;
        case SPELL_ROGUE_CAUSTIC_SPATTER_DAMAGE:
            return 5.0f;
        default:
            break;
    }
    return 0.0f;
}

// Everything that is not part of the spell data
static float GetScriptedDamageMultiplier(Unit const* rogue, Unit const* target, Spell const* spell, RogueSpellModifiers const& modifiers)
{
    SpellInfo const* spellInfo = spell->GetSpellInfo();
    float multiplier = modifiers.DamageMultiplier;

    if (ScalesWithComboPoints(spellInfo->Id))
        multiplier *= std::max(modifiers.EffectiveComboPoints, 1);

    if (float fullDamageTargets = GetFullDamageTargets(spellInfo); fullDamageTargets > 0.0f)
        multiplier *= GetSoftCapMultiplier(spell->GetUnitTargetCountForEffect(EFFECT_0), fullDamageTargets);

    multiplier *= GetTargetDamageMultiplier(rogue, target, spellInfo, false);

    switch (spellInfo->Id)
    {
        case SPELL_ROGUE_ENVENOM:
        case SPELL_ROGUE_DISPATCH:
        case SPELL_ROGUE_BETWEEN_THE_EYES:
            if (rogue->HasAura(SPELL_ROGUE_DELIVERED_DOOM) && modifiers.EffectiveComboPoints >= GetTalentValueAsInt(rogue, SPELL_ROGUE_DELIVERED_DOOM, EFFECT_1))
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_DELIVERED_DOOM, EFFECT_0));
            break;
        case SPELL_ROGUE_FAN_OF_KNIVES:
            if (spell->GetUnitTargetCountForEffect(EFFECT_0) >= GetTalentValueAsInt(rogue, SPELL_ROGUE_FLYING_DAGGERS, EFFECT_1))
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_FLYING_DAGGERS, EFFECT_0));
            [[fallthrough]];
        case SPELL_ROGUE_CRIMSON_TEMPEST:
            if (rogue->HasAura(SPELL_ROGUE_FOLLOW_THE_BLOOD))
                if (GetRupturedTargets(const_cast<Unit*>(rogue)).size() >= size_t(GetTalentValueAsInt(rogue, SPELL_ROGUE_FOLLOW_THE_BLOOD, EFFECT_1)))
                    AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_FOLLOW_THE_BLOOD, EFFECT_0));
            break;
        case SPELL_ROGUE_BACKSTAB:
        case SPELL_ROGUE_BACKSTAB_CLONE:
            if (target->isInBack(rogue))
                AddPct(multiplier, GetSpellValue(rogue, SPELL_ROGUE_BACKSTAB, EFFECT_3));
            break;
        case SPELL_ROGUE_SHADOWSTRIKE:
            if (IsStealthed(rogue, false))
                AddPct(multiplier, GetSpellValue(rogue, SPELL_ROGUE_SHADOWSTRIKE_STEALTH_BONUS, EFFECT_1));
            break;
        case SPELL_ROGUE_SHURIKEN_STORM:
        case SPELL_ROGUE_SHURIKEN_STORM_CLONE:
            if (IsStealthed(rogue) || modifiers.IsStealthed)
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_SHURIKEN_STORM_STEALTH_BONUS, EFFECT_0));
            if (rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF))
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_FOLLOW_THE_BLOOD, EFFECT_2));
            break;
        case SPELL_ROGUE_BLACK_POWDER:
        case SPELL_ROGUE_BLACK_POWDER_CLONE:
            if (rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF))
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_FOLLOW_THE_BLOOD, EFFECT_2));
            [[fallthrough]];
        case SPELL_ROGUE_BLACK_POWDER_SHADOW:
            if (rogue->HasAura(SPELL_ROGUE_POTENT_POWDER) && modifiers.EffectiveComboPoints >= GetTalentValueAsInt(rogue, SPELL_ROGUE_POTENT_POWDER, EFFECT_1))
                AddPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_MASTERY_EXECUTIONER, EFFECT_0)
                    * GetTalentValue(rogue, SPELL_ROGUE_POTENT_POWDER, EFFECT_0) / 100.0f);
            break;
        default:
            break;
    }

    // these already include them
    switch (spellInfo->Id)
    {
        case SPELL_ROGUE_EVISCERATE_SHADOW:
        case SPELL_ROGUE_BLACK_POWDER_SHADOW:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2:
        case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3:
            ApplyPct(multiplier, GetTalentValue(rogue, SPELL_ROGUE_SHADOWED_FINISHERS, EFFECT_0));
            break;
        case SPELL_ROGUE_BACKSTAB_CLONE:
        case SPELL_ROGUE_GLOOMBLADE_CLONE:
        case SPELL_ROGUE_SHADOWSTRIKE_CLONE:
        case SPELL_ROGUE_SHURIKEN_STORM_CLONE:
        case SPELL_ROGUE_SHURIKEN_TOSS_CLONE:
        case SPELL_ROGUE_GOREMAWS_BITE_CLONE:
        case SPELL_ROGUE_EVISCERATE_CLONE:
        case SPELL_ROGUE_BLACK_POWDER_CLONE:
        case SPELL_ROGUE_SECRET_TECHNIQUE_ANCIENT_CLONE:
            ApplyPct(multiplier, GetSpellValue(rogue, SPELL_ROGUE_ANCIENT_ARTS_1, EFFECT_1));
            break;
        default:
            break;
    }

    return multiplier;
}

// Buffs that are used up by the next ability of a certain kind
static void ConsumeSingleUseBuffs(Unit* rogue, SpellInfo const* spellInfo)
{
    struct SingleUseBuff { uint32 SpellId; Milliseconds Delay; int32 Stacks; };
    static constexpr std::array<SingleUseBuff, 6> buffs =
    {{
        { SPELL_ROGUE_UNSHAKEABLE_DRIVE_BUFF, 201ms, 1 },    // also for the attacks of shadow clones
        { SPELL_ROGUE_SILENT_STORM_BUFF,      1ms,   0 },
        { SPELL_ROGUE_SYMBOLIC_VICTORY_BUFF,  1ms,   1 },
        { SPELL_ROGUE_THE_ROTTEN_BUFF,        1ms,   1 },
        { SPELL_ROGUE_ZERO_IN_BUFF,           1ms,   0 },
        { SPELL_ROGUE_FANG_STRIKE,            1ms,   0 }
    }};

    for (SingleUseBuff const& buff : buffs)
        if (rogue->HasAura(buff.SpellId))
            if (IsAffectedByModifiersOf(rogue, buff.SpellId, spellInfo) || (buff.SpellId == SPELL_ROGUE_UNSHAKEABLE_DRIVE_BUFF && spellInfo->Id == SPELL_ROGUE_MUTILATE))
                RemoveBuffLater(rogue, buff.SpellId, buff.Delay, buff.Stacks);

    if (spellInfo->Id == SPELL_ROGUE_AMBUSH_OVERRIDE || spellInfo->Id == SPELL_ROGUE_AMBUSH)
    {
        RemoveBuffLater(rogue, SPELL_ROGUE_BLINDSIDE_BUFF, 1ms);
        RemoveBuffLater(rogue, SPELL_ROGUE_AUDACITY_BUFF, 1ms);
    }

    // these remove it when their last attack is done
    switch (spellInfo->Id)
    {
        case SPELL_ROGUE_SECRET_TECHNIQUE:
        case SPELL_ROGUE_KILLING_SPREE:
        case SPELL_ROGUE_COUP_DE_GRACE:
            break;
        default:
            if (rogue->HasAura(SPELL_ROGUE_COLD_BLOOD) && IsAffectedByModifiersOf(rogue, SPELL_ROGUE_COLD_BLOOD, spellInfo))
                RemoveBuffLater(rogue, SPELL_ROGUE_COLD_BLOOD, 1ms);
            break;
    }
}

// Finishing moves heal, or give a shield at full health
static void TriggerExhilaratingExecution(Unit* rogue, uint32 damage)
{
    SpellEffectValue pct = GetTalentValue(rogue, SPELL_ROGUE_EXHILARATING_EXECUTION, EFFECT_0);
    if (pct <= 0)
        return;

    SpellEffectValue amount = CalculatePct(SpellEffectValue(damage), pct);
    if (!rogue->IsFullHealth())
    {
        HealInfo healInfo(rogue, rogue, uint32(amount), GetSpellInfo(rogue, SPELL_ROGUE_EXHILARATING_EXECUTION), SPELL_SCHOOL_MASK_NORMAL);
        rogue->HealBySpell(healInfo);
        return;
    }

    if (AuraEffect const* shield = rogue->GetAuraEffect(SPELL_ROGUE_EXHILARATING_EXECUTION_ABSORB, EFFECT_0))
        amount += shield->GetAmount();

    amount = std::min<SpellEffectValue>(amount, CalculatePct(SpellEffectValue(rogue->GetMaxHealth()), GetTalentValue(rogue, SPELL_ROGUE_EXHILARATING_EXECUTION, EFFECT_1)));
    CastDamage(rogue, rogue, SPELL_ROGUE_EXHILARATING_EXECUTION_ABSORB, amount);
}

// Damage that is copied from other attacks
static void TriggerCopiedDamage(Unit* rogue, Unit* target, DamageInfo const* damageInfo, uint32 spellId, EnumFlag<RogueSpellTraits> traits,
    RogueSpellModifiers const& modifiers)
{
    SpellEffectValue damage = damageInfo->GetDamage() + damageInfo->GetAbsorb();
    bool isPeriodic = damageInfo->GetDamageType() == DOT;
    bool isShadow = (damageInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_SHADOW) != 0;

    // Blade Flurry
    if (!isPeriodic && traits.HasFlag(RogueSpellTraits::BladeFlurry))
        if (AuraEffect const* bladeFlurry = rogue->GetAuraEffect(SPELL_ROGUE_BLADE_FLURRY, EFFECT_1))
        {
            SpellEffectValue pct = bladeFlurry->GetAmount();
            if (AuraEffect const* flawlessForm = rogue->GetAuraEffect(SPELL_ROGUE_FLAWLESS_FORM_BUFF, EFFECT_2))
                AddPct(pct, flawlessForm->GetAmount());

            size_t maxTargets = GetSpellValue(rogue, SPELL_ROGUE_BLADE_FLURRY, EFFECT_2) + GetTalentValue(rogue, SPELL_ROGUE_DANCING_STEEL, EFFECT_2);
            std::vector<Unit*> targets = GetEnemiesAround(rogue, rogue, 8.0f, target);
            if (targets.size() > maxTargets)
                Trinity::Containers::RandomResize(targets, maxTargets);
            for (Unit* cleaveTarget : targets)
                CastDamage(rogue, cleaveTarget, SPELL_ROGUE_BLADE_FLURRY_CLEAVE, CalculatePct(damage, pct));
        }

    if (GetSpecialization(rogue) == ChrSpecialization::RogueAssassination)
    {
        if ((damageInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_NATURE) && spellId && spellId != SPELL_ROGUE_CAUSTIC_SPATTER_DAMAGE && spellId != SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE)
            if (AuraEffect const* spatter = target->GetAuraEffect(SPELL_ROGUE_CAUSTIC_SPATTER_DEBUFF, EFFECT_0, rogue->GetGUID()))
                CastDamage(rogue, target, SPELL_ROGUE_CAUSTIC_SPATTER_DAMAGE, CalculatePct(damage, spatter->GetAmount()));
    }

    if (GetSpecialization(rogue) == ChrSpecialization::RogueSubtely)
    {
        // Nimble Flurry
        if (!isPeriodic && traits.HasFlag(RogueSpellTraits::NimbleFlurry) && rogue->HasAura(SPELL_ROGUE_NIMBLE_FLURRY) && rogue->HasAura(SPELL_ROGUE_FLAWLESS_FORM_BUFF))
        {
            SpellEffectValue pct = GetTalentValue(rogue, SPELL_ROGUE_NIMBLE_FLURRY, EFFECT_2);
            if (AuraEffect const* shadowBlades = rogue->GetAuraEffect(SPELL_ROGUE_SHADOW_BLADES, EFFECT_0))
                AddPct(pct, shadowBlades->GetAmount());

            std::vector<Unit*> targets = GetEnemiesAround(rogue, target, 10.0f, target);
            Trinity::Containers::RandomResize(targets, GetTalentValueAsInt(rogue, SPELL_ROGUE_NIMBLE_FLURRY, EFFECT_1));
            for (Unit* cleaveTarget : targets)
                CastDamage(rogue, cleaveTarget, SPELL_ROGUE_NIMBLE_FLURRY_DAMAGE, CalculatePct(damage, pct));
        }

        // Lingering Shadow
        if (int32 stacks = GetStacks(rogue, SPELL_ROGUE_LINGERING_SHADOW_BUFF); stacks && !isPeriodic)
        {
            SpellEffectValue pct = 0;
            switch (spellId)
            {
                case SPELL_ROGUE_BACKSTAB:
                case SPELL_ROGUE_BACKSTAB_CLONE:
                case SPELL_ROGUE_GLOOMBLADE:
                case SPELL_ROGUE_GLOOMBLADE_CLONE:
                case SPELL_ROGUE_SHURIKEN_STORM:
                case SPELL_ROGUE_SHURIKEN_STORM_CLONE:
                    pct = stacks;
                    break;
                case SPELL_ROGUE_EVISCERATE:
                case SPELL_ROGUE_EVISCERATE_CLONE:
                case SPELL_ROGUE_EVISCERATE_SHADOW:
                case SPELL_ROGUE_BLACK_POWDER:
                case SPELL_ROGUE_BLACK_POWDER_CLONE:
                case SPELL_ROGUE_BLACK_POWDER_SHADOW:
                case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_1:
                case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2:
                case SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3:
                case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1:
                case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2:
                case SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3:
                    pct = CalculatePct(SpellEffectValue(stacks), GetTalentValue(rogue, SPELL_ROGUE_TIER_SET_SUBTLETY_4PC, EFFECT_0));
                    break;
                default:
                    break;
            }
            if (pct > 0)
            {
                if (AuraEffect const* lingeringDarkness = rogue->GetAuraEffect(SPELL_ROGUE_LINGERING_DARKNESS_BUFF, EFFECT_1))
                    AddPct(pct, lingeringDarkness->GetAmount());
                if (!isShadow)
                    pct *= GetShadowDamageMultiplier(rogue);
                CastDamage(rogue, target, SPELL_ROGUE_LINGERING_SHADOW_DAMAGE, CalculatePct(damage, pct));
            }
        }

        // Shadow Blades
        if (!traits.HasFlag(RogueSpellTraits::NoShadowBlades))
            if (AuraEffect const* shadowBlades = rogue->GetAuraEffect(SPELL_ROGUE_SHADOW_BLADES, EFFECT_0))
            {
                SpellEffectValue pct = shadowBlades->GetAmount();
                if (!isShadow)
                    pct *= GetShadowDamageMultiplier(rogue);
                CastDamage(rogue, target, SPELL_ROGUE_SHADOW_BLADES_DAMAGE, CalculatePct(damage, pct));
            }

        // Goremaw's Bite
        if (modifiers.EffectiveComboPoints > 0 && spellId != SPELL_ROGUE_GOREMAWS_BITE_FINISHER)
            if (AuraEffect const* goremawsBite = rogue->GetAuraEffect(SPELL_ROGUE_GOREMAWS_BITE_MARKER, EFFECT_0))
            {
                std::vector<Unit*> targets = GetEnemiesAround(rogue, target, 40.0f);
                std::erase_if(targets, [rogue](Unit const* bitten) { return !bitten->HasAura(SPELL_ROGUE_GOREMAWS_BITE_DOT, rogue->GetGUID()); });
                // one cast hits all of them
                if (!targets.empty())
                    CastDamage(rogue, targets.front(), SPELL_ROGUE_GOREMAWS_BITE_FINISHER, CalculatePct(damage, goremawsBite->GetAmount()) / targets.size());
            }
    }
}
}

void spell_rog_specialization::HandleProc(ProcEventInfo& eventInfo)
{
    Unit* rogue = GetTarget();
    if (eventInfo.GetTypeMask() & PROC_FLAG_KILL)
    {
        if (Unit* victim = eventInfo.GetActionTarget())
            HandleKill(victim);
        return;
    }

    DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
    if (!damageInfo || !damageInfo->GetVictim() || damageInfo->GetVictim() == rogue || damageInfo->GetAttacker() != rogue)
        return;

    Unit* target = damageInfo->GetVictim();
    SpellInfo const* spellInfo = damageInfo->GetSpellInfo();
    uint32 spellId = spellInfo ? spellInfo->Id : 0;
    if (spellInfo && spellInfo->SpellFamilyName != SPELLFAMILY_ROGUE)
        return;

    bool isPeriodic = damageInfo->GetDamageType() == DOT;
    bool isCrit = eventInfo.GetHitMask() & PROC_HIT_CRITICAL;
    bool isMiss = !(eventInfo.GetHitMask() & (PROC_HIT_NORMAL | PROC_HIT_CRITICAL | PROC_HIT_ABSORB | PROC_HIT_BLOCK | PROC_HIT_FULL_BLOCK));
    bool isOffHand = damageInfo->GetAttackType() == OFF_ATTACK;
    if (isMiss)
        return;

    EnumFlag<RogueSpellTraits> traits = Rogue::GetTraits(spellId, isPeriodic);
    RogueSpellModifiers modifiers;
    if (Spell const* spell = eventInfo.GetProcSpell(); spell && !isPeriodic)
        modifiers = Rogue::GetModifiers(spell);

    Rogue::TriggerCopiedDamage(rogue, target, damageInfo, spellId, traits, modifiers);

    if (Rogue::IsCloudCoverActive(rogue) && spellId != SPELL_ROGUE_NIMBLE_FLURRY_DAMAGE)
        Rogue::ApplyFazed(rogue, target);

    // Singular Focus
    if (rogue->HasAura(SPELL_ROGUE_SINGULAR_FOCUS) && spellId != SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE && spellId != SPELL_ROGUE_CAUSTIC_SPATTER_DAMAGE)
        if (Unit* marked = Rogue::GetMarkedTarget(rogue); marked && marked != target && marked->IsAlive())
            Rogue::CastDamage(rogue, marked, SPELL_ROGUE_SINGULAR_FOCUS_DAMAGE,
                CalculatePct(SpellEffectValue(damageInfo->GetDamage()), Rogue::GetTalentValue(rogue, SPELL_ROGUE_SINGULAR_FOCUS, EFFECT_0)));

    if (modifiers.EffectiveComboPoints > 0)
        Rogue::TriggerExhilaratingExecution(rogue, damageInfo->GetDamage());

    if (isPeriodic)
    {
        if (spellId == SPELL_ROGUE_GARROTE || spellId == SPELL_ROGUE_RUPTURE)
            HandleVenomousWounds(target, spellId);

        HandleSuddenDemise(target, spellInfo);
        return;
    }

    if (!spellId)
    {
        Rogue::TriggerShadowTechniques(rogue);

        if (rogue->HasAura(SPELL_ROGUE_ACROBATIC_STRIKES))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_ACROBATIC_STRIKES_BUFF);

        if (rogue->HasAura(SPELL_ROGUE_HUNT_THEM_DOWN) && target->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID()))
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_HUNT_THEM_DOWN_DAMAGE);

        if (isCrit && rogue->HasAura(SPELL_ROGUE_ZERO_IN))
            if (!Rogue::HasDagger(rogue, damageInfo->GetAttackType()) || !roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_ZERO_IN, EFFECT_1)))
                Rogue::GiveBuff(rogue, SPELL_ROGUE_ZERO_IN_BUFF);
    }

    // Main Gauche
    if (rogue->HasAura(SPELL_ROGUE_MASTERY_MAIN_GAUCHE) && (traits.HasFlag(RogueSpellTraits::MainGauche) || (!spellId && !isOffHand)))
    {
        float chance = Rogue::GetSpellInfo(rogue, SPELL_ROGUE_MASTERY_MAIN_GAUCHE)->ProcChance;
        if (AuraEffect const* bladeFlurry = rogue->GetAuraEffect(SPELL_ROGUE_BLADE_FLURRY, EFFECT_4))
            chance += bladeFlurry->GetAmount();
        if (roll_chance(chance))
            Rogue::CastDelayed(rogue, target, SPELL_ROGUE_MAIN_GAUCHE, 1ms);
    }

    // Fatal Flourish
    if (traits.HasFlag(RogueSpellTraits::FatalFlourish) || (!spellId && isOffHand))
        if (float chance = Rogue::GetTalentValue(rogue, SPELL_ROGUE_FATAL_FLOURISH, EFFECT_0))
        {
            if (spellId != SPELL_ROGUE_MAIN_GAUCHE)
                chance *= Rogue::GetWeaponSpeed(rogue, isOffHand || spellId == SPELL_ROGUE_SHIV ? OFF_ATTACK : BASE_ATTACK) / 2.6f;
            if (roll_chance(chance))
                Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_FATAL_FLOURISH_ENERGIZE);
        }

    if (isCrit)
    {
        if (traits.HasFlag(RogueSpellTraits::SealFate) && rogue->HasAura(SPELL_ROGUE_SEAL_FATE))
        {
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_SEAL_FATE_ENERGIZE);
            if (traits.HasFlag(RogueSpellTraits::DealFate) && rogue->HasAura(SPELL_ROGUE_DEAL_FATE) && StartCooldown(DealFateCooldown, 300ms))
                if (roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_DEAL_FATE, EFFECT_0)))
                    Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_DEAL_FATE_ENERGIZE);
        }

        if (traits.HasFlag(RogueSpellTraits::ComboPoint) && rogue->HasAura(SPELL_ROGUE_COLD_BLOODED_KILLER) && StartCooldown(ColdBloodCooldown, 100ms))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_COLD_BLOOD);
    }
}

void spell_rog_specialization::HandleKill(Unit* victim)
{
    Unit* rogue = GetTarget();

    if (Player const* player = rogue->ToPlayer(); player && rogue->HasAura(SPELL_ROGUE_SANGUINE_VIAL) && player->isHonorOrXPTarget(victim))
    {
        rogue->GetSpellHistory()->ModifyCooldown(SPELL_ROGUE_CRIMSON_VIAL, Milliseconds(Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_SANGUINE_VIAL, EFFECT_1)));
        Rogue::GiveBuff(rogue, SPELL_ROGUE_SANGUINE_VIAL_BUFF);
    }

    // energy for what is left of Rupture
    if (int32 energy = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, EFFECT_0))
        if (AuraEffect const* rupture = victim->GetAuraEffect(SPELL_ROGUE_RUPTURE, EFFECT_0, rogue->GetGUID()); rupture && Rogue::IsPoisoned(rogue, victim))
        {
            int32 bleeds = 0;
            for (Unit const* enemy : Rogue::GetEnemiesAround(rogue, rogue, 100.0f))
                if (enemy != victim && Rogue::IsPoisoned(rogue, enemy))
                    for (uint32 bleed : { SPELL_ROGUE_GARROTE, SPELL_ROGUE_RUPTURE })
                        bleeds += enemy->HasAura(bleed, rogue->GetGUID()) ? 1 : 0;
            bleeds += 1 + (victim->HasAura(SPELL_ROGUE_GARROTE, rogue->GetGUID()) ? 1 : 0);

            float refund = energy;
            if (bleeds > 2)
                refund /= std::pow(bleeds / 2.0f, float(Rogue::GetTalentValue(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, EFFECT_2)) / 100.0f);
            Rogue::GiveEnergy(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, int32(refund * (rupture->GetBase()->GetDuration() / std::max(rupture->GetPeriod(), 1))));
        }

    // Deathmark jumps to another enemy
    if (Aura const* deathmark = victim->GetAura(SPELL_ROGUE_DEATHMARK, rogue->GetGUID()); deathmark && rogue->HasAura(SPELL_ROGUE_NEGOTIABLE_CONTRACT))
    {
        std::vector<Unit*> targets = Rogue::GetEnemiesAround(rogue, victim, 10.0f, victim);
        if (!targets.empty())
            rogue->CastSpell(Trinity::Containers::SelectRandomContainerElement(targets), SPELL_ROGUE_DEATHMARK, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_DURATION, deathmark->GetDuration() } }
            });
    }

    // Darkest Night is also gained when the marked target dies
    if (MarkedTarget == victim->GetGUID() && victim->HasAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID()))
    {
        MarkedTarget.Clear();
        if (rogue->HasAura(SPELL_ROGUE_DARKEST_NIGHT))
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_DARKEST_NIGHT_BUFF);
    }

    WeaponmasterCooldowns.erase(victim->GetGUID());
}

// Every tick on a poisoned target gives energy, less for each additional target
void spell_rog_specialization::HandleVenomousWounds(Unit* target, uint32 bleedId)
{
    Unit* rogue = GetTarget();
    if (!rogue->HasAura(SPELL_ROGUE_VENOMOUS_WOUNDS) || !Rogue::IsPoisoned(rogue, target))
        return;

    int32 bleeds = 0;
    for (Unit const* enemy : Rogue::GetEnemiesAround(rogue, rogue, 100.0f))
        if (enemy->HasAura(bleedId, rogue->GetGUID()) && Rogue::IsPoisoned(rogue, enemy))
            ++bleeds;

    VenomousWoundsEnergy += float(Rogue::GetTalentValue(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, EFFECT_0))
        / std::pow(float(std::max(bleeds, 1)), float(Rogue::GetTalentValue(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, EFFECT_2)) / 100.0f);

    if (int32 energy = int32(VenomousWoundsEnergy))
    {
        VenomousWoundsEnergy -= energy;
        Rogue::GiveEnergy(rogue, SPELL_ROGUE_VENOMOUS_WOUNDS, energy);
    }
}

// Enemies die at once when the remaining bleeds are more than enough to kill them
void spell_rog_specialization::HandleSuddenDemise(Unit* target, SpellInfo const* spellInfo)
{
    Unit* rogue = GetTarget();
    if (!rogue->HasAura(SPELL_ROGUE_SUDDEN_DEMISE) || !(spellInfo->GetAllEffectsMechanicMask() & (UI64LIT(1) << MECHANIC_BLEED))
        || !target->IsAlive() || target->HealthAbovePct(Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_SUDDEN_DEMISE, EFFECT_2)))
        return;

    double remainingDamage = 0.0;
    for (AuraEffect const* bleed : target->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE))
        if (bleed->GetCasterGUID() == rogue->GetGUID() && (bleed->GetSpellInfo()->GetAllEffectsMechanicMask() & (UI64LIT(1) << MECHANIC_BLEED)))
            remainingDamage += rogue->SpellDamageBonusDone(target, bleed->GetSpellInfo(), std::max<int32>(bleed->GetAmount(), 0), DOT, bleed->GetSpellEffectInfo())
                * bleed->GetRemainingTicks();

    if (remainingDamage <= CalculatePct(double(target->GetHealth()), Rogue::GetTalentValue(rogue, SPELL_ROGUE_SUDDEN_DEMISE, EFFECT_1)))
        return;

    Rogue::Schedule(rogue, target, 1ms, [](Unit* caster, Unit* victim)
    {
        Unit::DealDamage(caster, victim, victim->GetHealth(), nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL, Rogue::GetSpellInfo(caster, SPELL_ROGUE_SUDDEN_DEMISE), false);
    });
}

// Bound to every damaging spell of rogues
class spell_rog_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        pctMod *= Rogue::GetScriptedDamageMultiplier(GetCaster(), victim, GetSpell(), Rogue::GetModifiers(GetSpell()));
    }

    void CalculateCritChance(Unit const* /*victim*/, float& critChance) const
    {
        if (Rogue::GetModifiers(GetSpell()).DarkestNight)
            critChance = 100.0f;
    }

protected:
    void ConsumeBuffs() const
    {
        if (!GetSpell()->IsTriggered() && !Rogue::GetModifiers(GetSpell()).IsSecondary)
            Rogue::ConsumeSingleUseBuffs(GetCaster(), GetSpellInfo());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_rog_damage::CalculateDamage);
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_rog_damage::CalculateCritChance);
        AfterCast += SpellCastFn(spell_rog_damage::ConsumeBuffs);
    }
};

// 1329 - Mutilate
// 51690 - Killing Spree
// 280719 - Secret Technique
// 426591 - Goremaw's Bite
// 441776 - Coup de Grace
// these only trigger the spells that deal damage
class spell_rog_damage_trigger : public spell_rog_damage
{
    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_damage_trigger::ConsumeBuffs);
    }
};

// Bound to every periodic damage effect of rogues, also remembers bonuses from the time of the cast
class spell_rog_periodic_damage : public AuraScript
{
    void CalculateDamage(AuraEffect const* aurEff, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit const* caster = GetCaster();
        pctMod *= Multiplier;
        if (caster && aurEff->GetId() != SPELL_ROGUE_DOOMBLADE_BLEED)   // included when it is applied
            pctMod *= Rogue::GetTargetDamageMultiplier(caster, victim, GetSpellInfo(), true);
    }

    void Register() override
    {
        DoEffectCalcDamageAndHealing += AuraEffectCalcDamageFn(spell_rog_periodic_damage::CalculateDamage, EFFECT_ALL, SPELL_AURA_PERIODIC_DAMAGE);
    }

public:
    float Multiplier = 1.0f;                                // determined when it was applied
};

// 2823 - Deadly Poison
// 3408 - Crippling Poison
// 5761 - Numbing Poison
// 8679 - Wound Poison
// 315584 - Instant Poison
// 381637 - Atrophic Poison
// 381664 - Amplifying Poison
class spell_rog_weapon_poison : public SpellScript
{
    // one lethal and one non-lethal poison, talents allow more
    void RemoveOtherPoisons() const
    {
        Rogue::LimitWeaponPoisons(GetCaster(), GetSpellInfo()->Id);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_weapon_poison::RemoveOtherPoisons);
    }
};

// 2823 - Deadly Poison
// 3408 - Crippling Poison
// 5761 - Numbing Poison
// 8679 - Wound Poison
// 315584 - Instant Poison
// 381637 - Atrophic Poison
// 381664 - Amplifying Poison
class spell_rog_weapon_poison_aura : public AuraScript
{
    bool CheckProc(ProcEventInfo& eventInfo) const
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        if (!damageInfo || !damageInfo->GetVictim() || damageInfo->GetDamageType() == DOT)
            return false;

        return Rogue::GetTraits(damageInfo->GetSpellInfo() ? damageInfo->GetSpellInfo()->Id : 0, false).HasFlag(RogueSpellTraits::WeaponPoison);
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = eventInfo.GetDamageInfo()->GetVictim();
        Spell const* spell = eventInfo.GetProcSpell();
        Rogue::ApplyWeaponPoison(GetTarget(), target, GetId(), false, !spell || spell->GetUnitTargetCountForEffect(EFFECT_0) <= 1);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_rog_weapon_poison_aura::CheckProc);
        OnProc += AuraProcFn(spell_rog_weapon_poison_aura::HandleProc);
    }
};

// 2823 - Deadly Poison
// 8679 - Wound Poison
// 315584 - Instant Poison
// 381664 - Amplifying Poison
class spell_rog_dashing_scoundrel : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount = Rogue::GetTalentValue(GetUnitOwner(), SPELL_ROGUE_DASHING_SCOUNDREL, EFFECT_1);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_dashing_scoundrel::CalculateAmount, EFFECT_ALL, SPELL_AURA_MOD_POWER_REGEN_PERCENT);
    }
};

// 2818 - Deadly Poison
class spell_rog_deadly_poison : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_DEADLY_POISON_INSTANT });
    }

    void HandleInstantDamage(SpellEffIndex /*effIndex*/) const
    {
        Unit* target = GetHitUnit();
        if (target->HasAura(GetSpellInfo()->Id, GetCaster()->GetGUID()))
            Rogue::CastTriggered(GetCaster(), target, SPELL_ROGUE_DEADLY_POISON_INSTANT);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_rog_deadly_poison::HandleInstantDamage, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// Base of all finishing moves. Finds out how many combo points were spent and what they count for
class RogueFinisherScript : public SpellScript
{
protected:
    virtual bool ConsumesSupercharger() const { return true; }
    virtual bool IsDamaging() const { return true; }
    virtual bool IsBiasedCoinFlip() const { return false; }
    virtual bool CanUseDarkestNight() const { return false; }

    // before damage is calculated
    virtual void OnFinisherCast(Unit* /*rogue*/, Unit* /*target*/) { }
    // after the combo points are spent
    virtual void OnFinisherDone(Unit* /*rogue*/, Unit* /*target*/) { }

    Unit* GetFinisherTarget() const
    {
        Unit* target = GetExplTargetUnit();
        if (!target || target == GetCaster())
            target = Rogue::GetAttackTarget(GetCaster());
        return target;
    }

    void PrepareFinisher()
    {
        Unit* rogue = GetCaster();
        _modifiers.ComboPoints = GetSpell()->GetPowerTypeCostAmount(POWER_COMBO_POINTS).value_or(0);
        _modifiers.EffectiveComboPoints = _modifiers.ComboPoints;
        _modifiers.IsStealthed = Rogue::IsStealthed(rogue);
        if (rogue->HasAura(SPELL_ROGUE_FANG_STRIKE) && Rogue::IsAffectedByModifiersOf(rogue, SPELL_ROGUE_FANG_STRIKE, GetSpellInfo()))
        {
            _modifiers.IsFree = true;
            _modifiers.EffectiveComboPoints = Rogue::GetMaxComboPoints(rogue);
        }

        if (ConsumesSupercharger() && Rogue::ConsumeSuperchargedComboPoint(rogue))
        {
            _modifiers.EffectiveComboPoints += Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_SUPERCHARGER, EFFECT_1)
                + Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_FORCED_INDUCTION, EFFECT_0);
        }

        if (CanUseDarkestNight() && _modifiers.EffectiveComboPoints >= 5)
            if (AuraEffect const* darkestNight = rogue->GetAuraEffect(SPELL_ROGUE_DARKEST_NIGHT_BUFF, EFFECT_1))
            {
                _modifiers.DarkestNight = true;
                AddPct(_modifiers.DamageMultiplier, darkestNight->GetAmount());
            }

        OnFinisherCast(rogue, GetFinisherTarget());
        GetSpell()->m_customArg = _modifiers;
    }

    // combo points that the duration of the effect doesn't include yet
    int32 GetBonusDurationPoints() const
    {
        return std::max(_modifiers.EffectiveComboPoints - std::min(_modifiers.ComboPoints, 5), 0);
    }

    void HandleFinisher()
    {
        Unit* rogue = GetCaster();
        Unit* target = GetFinisherTarget();
        int32 comboPoints = _modifiers.ComboPoints;
        uint32 spellId = GetSpellInfo()->Id;

        if (target)
        {
            Rogue::TriggerHandOfFate(rogue, target, _modifiers, IsBiasedCoinFlip());
            if (IsBiasedCoinFlip())
                Rogue::TriggerOverflowingPurse(rogue, target, _modifiers);
            if (spellId != SPELL_ROGUE_COUP_DE_GRACE)       // triggered by its last attack
                Rogue::TriggerDeathstalkersMark(rogue, target, GetSpellInfo(), _modifiers);
        }

        switch (Rogue::GetSpecialization(rogue))
        {
            case ChrSpecialization::RogueOutlaw:
                Rogue::TriggerRuthlessness(rogue, _modifiers);
                Rogue::TriggerRestlessBlades(rogue, _modifiers.EffectiveComboPoints);
                Rogue::TriggerDeadlyPursuit(rogue, comboPoints);
                break;
            case ChrSpecialization::RogueSubtely:
                HandleSubtletyFinisher(rogue, target);
                break;
            default:
                break;
        }

        OnFinisherDone(rogue, target);

        if (spellId == SPELL_ROGUE_RUPTURE || !IsDamaging())
            Rogue::ConsumeSingleUseBuffs(rogue, GetSpellInfo());
    }

    void HandleSubtletyFinisher(Unit* rogue, Unit* target) const
    {
        int32 comboPoints = _modifiers.EffectiveComboPoints;
        uint32 spellId = GetSpellInfo()->Id;

        if (rogue->HasAura(SPELL_ROGUE_RELENTLESS_STRIKES))
            Rogue::GiveEnergy(rogue, SPELL_ROGUE_RELENTLESS_STRIKES_ENERGIZE,
                (comboPoints - _coupBonus) * int32(Rogue::GetSpellValue(rogue, SPELL_ROGUE_RELENTLESS_STRIKES_ENERGIZE, EFFECT_0)));

        if (!target)
            return;

        if (IsDamaging() && rogue->HasAura(SPELL_ROGUE_ANCIENT_ARTS_BUFF))
            if (int32 stacks = Rogue::ConsumeShadowTechniques(rogue))
            {
                rogue->RemoveAurasDueToSpell(SPELL_ROGUE_ANCIENT_ARTS_BUFF);
                Rogue::TriggerAncientArtsClone(rogue, target, spellId, _modifiers, stacks, 900ms);
            }

        Rogue::TriggerDanseMacabre(rogue, target, spellId);
    }

    void Register() override
    {
        OnCast += SpellCastFn(RogueFinisherScript::PrepareFinisher);
        AfterCast += SpellCastFn(RogueFinisherScript::HandleFinisher);
    }

    RogueSpellModifiers _modifiers;
    int32 _coupBonus = 0;                                   // Coup de Grace counts as more combo points for some effects only
};

namespace Rogue
{
static void SetPeriodicMultiplier(Unit const* rogue, Unit const* target, uint32 spellId, float multiplier)
{
    if (Aura* aura = target->GetAura(spellId, rogue->GetGUID()))
        if (spell_rog_periodic_damage* script = aura->GetScript<spell_rog_periodic_damage>())
            script->Multiplier = multiplier;
}

static void ApplyInternalBleeding(Unit* rogue, Unit* target, RogueSpellModifiers const& modifiers)
{
    if (!rogue->HasAura(SPELL_ROGUE_INTERNAL_BLEEDING))
        return;

    CastTriggered(rogue, target, SPELL_ROGUE_INTERNAL_BLEEDING_DOT);
    SetPeriodicMultiplier(rogue, target, SPELL_ROGUE_INTERNAL_BLEEDING_DOT, modifiers.EffectiveComboPoints);
}
}

// 408 - Kidney Shot
class spell_rog_kidney_shot : public RogueFinisherScript
{
    bool ConsumesSupercharger() const override { return false; }
    bool IsDamaging() const override { return false; }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        if (target)
            Rogue::ApplyInternalBleeding(rogue, target, _modifiers);
    }
};

// 315496 - Slice and Dice
class spell_rog_slice_and_dice : public RogueFinisherScript
{
    bool ConsumesSupercharger() const override { return false; }
    bool IsDamaging() const override { return false; }

    void HandleHit() const
    {
        if (int32 bonus = GetBonusDurationPoints(); bonus > 0 && _modifiers.ComboPoints > 0)
            if (Aura* sliceAndDice = GetHitAura())
                Rogue::ExtendDuration(sliceAndDice, Milliseconds(int32(bonus * GetSpellInfo()->GetDuration())));
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        AfterHit += SpellHitFn(spell_rog_slice_and_dice::HandleHit);
    }
};

// 315496 - Slice and Dice
class spell_rog_slice_and_dice_aura : public AuraScript
{
    // additional attack speed from haste
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = true;
        Unit* rogue = GetUnitOwner();
        if (int32 pct = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_SWIFT_SLASHER, EFFECT_1))
            if (float speed = rogue->m_unitData->ModSpellHaste; speed > 0.0f)
                amount += std::max((1.0f / speed - 1.0f) * pct, 0.0f);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetTarget();
        if (rogue->HasAura(SPELL_ROGUE_RECUPERATOR) && !rogue->HasAura(SPELL_ROGUE_RECUPERATOR_HEAL))
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_RECUPERATOR_HEAL);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_RECUPERATOR_HEAL);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_slice_and_dice_aura::HandleApply, EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_HASTE_NO_REGEN, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_slice_and_dice_aura::HandleRemove, EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_HASTE_NO_REGEN, AURA_EFFECT_HANDLE_REAL);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_slice_and_dice_aura::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_HASTE_NO_REGEN);
    }
};

// 381988 - Swift Slasher
class spell_rog_swift_slasher : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (AuraEffect* sliceAndDice = GetTarget()->GetAuraEffect(SPELL_ROGUE_SLICE_AND_DICE, EFFECT_0))
            sliceAndDice->RecalculateAmount();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_swift_slasher::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

/* Assassination */

// 703 - Garrote
class spell_rog_garrote : public SpellScript
{
    void HandleCast()
    {
        Unit* rogue = GetCaster();
        _isStealthed = Rogue::IsStealthed(rogue);
        _isImproved = rogue->HasAura(SPELL_ROGUE_IMPROVED_GARROTE_STEALTH) || rogue->HasAura(SPELL_ROGUE_IMPROVED_GARROTE_AFTER_STEALTH);
    }

    void HandleHit()
    {
        if (GetHitUnit() == GetCaster())                    // gets the combo points
            return;

        Unit* rogue = GetCaster();
        Unit* target = GetHitUnit();

        float multiplier = 1.0f;
        if (_isImproved)
            AddPct(multiplier, Rogue::GetTalentValue(rogue, SPELL_ROGUE_IMPROVED_GARROTE, EFFECT_0));
        Rogue::SetPeriodicMultiplier(rogue, target, GetSpellInfo()->Id, multiplier);

        if (rogue->HasAura(SPELL_ROGUE_IRON_WIRE) && (_isStealthed || _isImproved))
        {
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_GARROTE_SILENCE);
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_IRON_WIRE_DAMAGE_REDUCTION);
        }

        if (_isStealthed)
            Rogue::GiveComboPoints(rogue, SPELL_ROGUE_COMBO_POINT, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_SHROUDED_SUFFOCATION, EFFECT_1));

        Rogue::ApplyDeathstalkersMark(rogue, target, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_DEATHSTALKERS_MARK, EFFECT_0));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_rog_garrote::HandleCast);
        AfterHit += SpellHitFn(spell_rog_garrote::HandleHit);
    }

    bool _isStealthed = false;
    bool _isImproved = false;
};

// 703 - Garrote
class spell_rog_garrote_aura : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (Unit const* caster = GetCaster())
            amount = Rogue::GetTalentValue(caster, SPELL_ROGUE_SYSTEMIC_FAILURE, EFFECT_0);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_garrote_aura::CalculateAmount, EFFECT_3, SPELL_AURA_MOD_SPELL_DAMAGE_FROM_CASTER);
    }
};

// 1943 - Rupture
class spell_rog_rupture : public RogueFinisherScript
{
    void HandleHit()
    {
        Unit* rogue = GetCaster();
        // bonus combo points make it last longer
        if (int32 bonus = GetBonusDurationPoints(); bonus > 0)
            if (Aura* rupture = GetHitAura())
                Rogue::ExtendDuration(rupture, Milliseconds(int32(bonus * GetSpellInfo()->GetDuration())));

        Rogue::ApplyInternalBleeding(rogue, GetHitUnit(), _modifiers);
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        AfterHit += SpellHitFn(spell_rog_rupture::HandleHit);
    }
};

// 1943 - Rupture
class spell_rog_rupture_aura : public AuraScript
{
    void HandleChange(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Unit* caster = GetCaster())
            Rogue::RunLater(caster, 1ms, [](Unit* rogue) { Rogue::UpdateScentOfBlood(rogue); });
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_rupture_aura::HandleChange, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_rupture_aura::HandleChange, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 32645 - Envenom
class spell_rog_envenom : public RogueFinisherScript
{
    bool IsBiasedCoinFlip() const override { return true; }
    bool CanUseDarkestNight() const override { return true; }

    void OnFinisherCast(Unit* rogue, Unit* target) override
    {
        _wasActive = rogue->HasAura(SPELL_ROGUE_ENVENOM);
        if (!target)
            return;

        // the target needs at least that many stacks
        if (AuraEffect const* poison = rogue->GetAuraEffect(SPELL_ROGUE_AMPLIFYING_POISON, EFFECT_0))
        {
            int32 stacks = Rogue::GetSpellValue(rogue, SPELL_ROGUE_AMPLIFYING_POISON, EFFECT_1);
            if (Rogue::GetStacks(target, SPELL_ROGUE_AMPLIFYING_POISON_DEBUFF, rogue->GetGUID()) >= stacks)
            {
                AddPct(_modifiers.DamageMultiplier, poison->GetAmount());
                Rogue::RemoveStacks(target, SPELL_ROGUE_AMPLIFYING_POISON_DEBUFF, stacks, rogue->GetGUID());
            }
        }
    }

    void HandleBeforeHit(SpellMissInfo missInfo)
    {
        if (missInfo == SPELL_MISS_NONE)
            Rogue::ApplyCausticSpatter(GetCaster(), GetHitUnit());
    }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        int32 comboPoints = _modifiers.EffectiveComboPoints;
        if (Aura* envenom = rogue->GetAura(SPELL_ROGUE_ENVENOM))
        {
            if (int32 bonus = GetBonusDurationPoints(); bonus > 0)
                Rogue::ExtendDuration(envenom, Seconds(bonus));

            // bonuses to all damage
            SpellEffectValue damage = Rogue::GetTalentValue(rogue, SPELL_ROGUE_TIER_SET_ASSASSINATION_2PC, EFFECT_1);
            if (_wasActive)
                damage += Rogue::GetTalentValue(rogue, SPELL_ROGUE_INSPIRING_STRIKE, EFFECT_0);
            for (SpellEffIndex effIndex : { EFFECT_7, EFFECT_8, EFFECT_9 })
                if (AuraEffect* effect = envenom->GetEffect(effIndex))
                    effect->ChangeAmount(damage);
        }

        if (_wasActive && rogue->HasAura(SPELL_ROGUE_POISONERS_DRIVE))
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_POISONERS_DRIVE_ENERGIZE);

        Rogue::GiveEnergy(rogue, SPELL_ROGUE_IMPLACABLE_ENERGIZE, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_IMPLACABLE_1, EFFECT_1) * comboPoints);

        // the chance is stored in tenths
        if (target && roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_POISON_BOMB, EFFECT_0) / 10 * comboPoints))
        {
            int32 pulses = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_POISON_BOMB, EFFECT_1);
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_POISON_BOMB_DRIVER);
            Position center = target->GetPosition();
            Milliseconds period = 2000ms / std::max(pulses, 1);
            for (int32 i = 1; i <= pulses; ++i)
                Rogue::RunLater(rogue, period * i, [center](Unit* caster) { caster->CastSpell(center, SPELL_ROGUE_POISON_BOMB_DAMAGE, true); });
        }

        Rogue::TriggerCutToTheChase(rogue, comboPoints);
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        BeforeHit += BeforeSpellHitFn(spell_rog_envenom::HandleBeforeHit);
    }

    bool _wasActive = false;
};

// 1329 - Mutilate
class spell_rog_mutilate : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        SpellEffIndex chanceIndex = target->HealthBelowPct(Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_BLINDSIDE, EFFECT_2)) ? EFFECT_1 : EFFECT_0;
        if (roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_BLINDSIDE, chanceIndex)))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_BLINDSIDE_BUFF);

        Rogue::TriggerEchoingReprimand(rogue, target);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_mutilate::HandleAfterCast);
    }
};

// 5374 - Mutilate
// 27576 - Mutilate
class spell_rog_mutilate_strike : public SpellScript
{
    void HandleHit() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetHitUnit();
        SpellEffectValue pct = Rogue::GetTalentValue(rogue, SPELL_ROGUE_DOOMBLADE, EFFECT_0);
        if (pct <= 0)
            return;

        SpellEffectValue damage = CalculatePct(SpellEffectValue(GetHitDamage()), pct);
        AddPct(damage, Rogue::GetTalentValue(rogue, SPELL_ROGUE_LETHAL_DOSE, EFFECT_0) * (Rogue::GetBleedCount(rogue, target) + Rogue::GetLethalPoisonCount(rogue, target)));
        if (target->HealthBelowPct(Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_ZOLDYCK_RECIPE, EFFECT_1)))
            AddPct(damage, Rogue::GetTalentValue(rogue, SPELL_ROGUE_ZOLDYCK_RECIPE, EFFECT_0));
        if (target->HasAura(SPELL_ROGUE_DEADLY_POISON_DOT, rogue->GetGUID()))
            AddPct(damage, Rogue::GetTalentValue(rogue, SPELL_ROGUE_TIER_SET_ASSASSINATION_4PC, EFFECT_0));

        Rogue::ApplyResidualDamage(rogue, target, SPELL_ROGUE_DOOMBLADE_BLEED, damage);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_mutilate_strike::HandleHit);
    }
};

// 8676 - Ambush
// 430023 - Ambush
class spell_rog_ambush : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        if (Rogue::GetSpecialization(rogue) == ChrSpecialization::RogueOutlaw)
        {
            Rogue::TriggerFangStrike(rogue);
            Rogue::TriggerUnseenBlade(rogue, target);
            if (rogue->HasAura(SPELL_ROGUE_HIDDEN_OPPORTUNITY))
                Rogue::TriggerOpportunity(rogue, target, false);
        }

        SpellEffIndex chanceIndex = target->HealthBelowPct(Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_BLINDSIDE, EFFECT_2)) ? EFFECT_1 : EFFECT_0;
        if (roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_BLINDSIDE, chanceIndex)))
            Rogue::RunLater(rogue, 2ms, [](Unit* caster) { Rogue::GiveBuff(caster, SPELL_ROGUE_BLINDSIDE_BUFF); });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_ambush::HandleAfterCast);
    }
};

// 51723 - Fan of Knives
class spell_rog_fan_of_knives : public SpellScript
{
    void HandleAfterCast() const
    {
        if (GetUnitTargetCountForEffect(EFFECT_0) > 0)
            Rogue::GiveComboPoints(GetCaster(), GetSpellInfo()->Id, GetEffectInfo(EFFECT_1).CalcValue(GetCaster()));
    }

    void HandleHit()
    {
        Unit* rogue = GetCaster();
        if (!IsHitCrit())
            return;

        // critical strikes always apply the poisons, in addition to the normal chance
        if (rogue->HasAura(SPELL_ROGUE_THROWN_PRECISION))
            Rogue::ApplyAllWeaponPoisons(rogue, GetHitUnit(), false, false);

        if (!_hadCriticalStrike && rogue->HasAura(SPELL_ROGUE_MOMENTUM_OF_DESPAIR))
        {
            _hadCriticalStrike = true;
            Rogue::RunLater(rogue, 1ms, [](Unit* caster) { Rogue::GiveBuff(caster, SPELL_ROGUE_MOMENTUM_OF_DESPAIR_BUFF); });
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_fan_of_knives::HandleAfterCast);
        AfterHit += SpellHitFn(spell_rog_fan_of_knives::HandleHit);
    }

    bool _hadCriticalStrike = false;
};

// 1247227 - Crimson Tempest
class spell_rog_crimson_tempest : public SpellScript
{
    void CollectTarget()
    {
        if (GetHitUnit() == GetCaster())                    // gets the combo points
            return;

        _targets.push_back(GetHitUnit());
    }

    // copies the longest bleed to the targets where it ends first
    void CopyBleed(uint32 spellId) const
    {
        Unit* rogue = GetCaster();
        std::vector<std::pair<int32, Unit*>> targets;
        for (Unit* target : _targets)
            if (target->IsAlive())
            {
                Aura const* bleed = target->GetAura(spellId, rogue->GetGUID());
                targets.emplace_back(bleed ? bleed->GetDuration() : 0, target);
            }

        if (targets.size() < 2)
            return;

        std::ranges::stable_sort(targets, {}, &std::pair<int32, Unit*>::first);
        auto [sourceDuration, sourceTarget] = targets.back();
        Aura const* source = sourceTarget->GetAura(spellId, rogue->GetGUID());
        if (!source)
            return;

        float multiplier = 1.0f;
        if (spell_rog_periodic_damage const* script = source->GetScript<spell_rog_periodic_damage>())
            multiplier = script->Multiplier;

        size_t copies = std::min<size_t>(targets.size() - 1, GetEffectInfo(EFFECT_1).CalcValue(rogue));
        for (size_t i = 0; i < copies; ++i)
        {
            auto [duration, target] = targets[i];
            if (duration >= sourceDuration)
                break;

            Aura* copy = rogue->AddAura(spellId, target);
            if (!copy)
                continue;

            copy->SetMaxDuration(std::max(source->GetMaxDuration(), sourceDuration));
            copy->SetDuration(sourceDuration);
            Rogue::SetPeriodicMultiplier(rogue, target, spellId, multiplier);
        }
    }

    void HandleAfterCast() const
    {
        CopyBleed(SPELL_ROGUE_GARROTE);
        CopyBleed(SPELL_ROGUE_RUPTURE);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_crimson_tempest::CollectTarget);
        AfterCast += SpellCastFn(spell_rog_crimson_tempest::HandleAfterCast);
    }

    std::vector<Unit*> _targets;
};

// 5938 - Shiv
class spell_rog_shiv : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_IMPROVED_SHIV, SPELL_ROGUE_SHIV_NATURE_DAMAGE });
    }

    void HandleHit() const
    {
        if (GetHitUnit() == GetCaster())                    // gets the combo points
            return;

        Unit* rogue = GetCaster();
        if (rogue->HasAura(SPELL_ROGUE_IMPROVED_SHIV))
            Rogue::CastTriggered(rogue, GetHitUnit(), SPELL_ROGUE_SHIV_NATURE_DAMAGE);
    }

    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        if (Rogue::GetSpecialization(rogue) == ChrSpecialization::RogueSubtely)
            if (Unit* target = GetExplTargetUnit())
                Rogue::AfterSubtletyGenerator(rogue, target, GetSpellInfo()->Id, {});
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_shiv::HandleAfterCast);
        AfterHit += SpellHitFn(spell_rog_shiv::HandleHit);
    }
};

// 185565 - Poisoned Knife
// 1265795 - Implacable Strikes
class spell_rog_always_poisons : public SpellScript
{
    void HandleHit() const
    {
        if (GetHitUnit() == GetCaster())                    // gets the combo points
            return;

        Rogue::ApplyAllWeaponPoisons(GetCaster(), GetHitUnit(), GetSpellInfo()->Id == SPELL_ROGUE_IMPLACABLE_STRIKES_PHYSICAL, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_always_poisons::HandleHit);
    }
};

// 385627 - Kingsbane
class spell_rog_kingsbane : public SpellScript
{
    void HandleHit() const
    {
        if (GetHitUnit() == GetCaster())                    // gets the combo points
            return;

        Unit* rogue = GetCaster();
        Unit* target = GetHitUnit();

        Rogue::ApplyCausticSpatter(rogue, target);
        Rogue::SuperchargeComboPoints(rogue);
        if (rogue->HasAura(SPELL_ROGUE_SYMBOLIC_VICTORY))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_SYMBOLIC_VICTORY_BUFF, 2);

        if (rogue->HasAura(SPELL_ROGUE_IMPLACABLE_3))
        {
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_IMPLACABLE_STRIKES);
            int32 strikes = Rogue::GetSpellValue(rogue, SPELL_ROGUE_IMPLACABLE_STRIKES, EFFECT_0);
            for (int32 i = 1; i <= strikes; ++i)
            {
                Rogue::CastDelayed(rogue, target, SPELL_ROGUE_IMPLACABLE_STRIKES_NATURE, 200ms * i);
                Rogue::CastDelayed(rogue, target, SPELL_ROGUE_IMPLACABLE_STRIKES_PHYSICAL, 200ms * i);
            }
        }
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_kingsbane::HandleHit);
    }
};

// 385627 - Kingsbane
class spell_rog_kingsbane_aura : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetCaster();
        if (!rogue)
            return;

        if (int32 required = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_REGICIDES_REWARD, EFFECT_0))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_REGICIDES_REWARD_BUFF, Rogue::GetStacks(rogue, SPELL_ROGUE_KINGSBANE_BUFF) / required);

        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_KINGSBANE_BUFF);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_kingsbane_aura::HandleRemove, EFFECT_3, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1250331 - Regicide's Reward
class spell_rog_regicides_reward : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        ModStackAmount(-1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_regicides_reward::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 360194 - Deathmark
class spell_rog_deathmark : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        _energyGiven = GetEnergySoFar();

        Unit* rogue = GetCaster();
        if (!rogue)
            return;

        if (rogue->HasAura(SPELL_ROGUE_FINISH_THE_JOB))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_FINISH_THE_JOB_BUFF);

        // not when it jumps to another target
        if (GetDuration() == GetSpellInfo()->GetDuration())
            Rogue::TriggerEdgeCase(rogue, GetTarget());
    }

    // the energy is spread over the whole duration, haste adds ticks but no energy
    int32 GetEnergySoFar() const
    {
        AuraEffect const* energy = GetEffect(EFFECT_2);
        int32 duration = GetSpellInfo()->GetDuration();
        if (!energy || duration <= 0)
            return 0;

        return int32(energy->GetAmount() * std::clamp(duration - GetDuration(), 0, duration) / duration);
    }

    void GiveEnergySoFar()
    {
        int32 energy = GetEnergySoFar();
        if (energy <= _energyGiven)
            return;

        if (Unit* rogue = GetCaster())
            Rogue::GiveEnergy(rogue, GetId(), energy - _energyGiven);

        _energyGiven = energy;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        GiveEnergySoFar();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GiveEnergySoFar();

        if (Unit* rogue = GetCaster())
            if (rogue->HasAura(SPELL_ROGUE_LINGERING_DARKNESS))
                Rogue::GiveBuff(rogue, SPELL_ROGUE_LINGERING_DARKNESS_BUFF);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_deathmark::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_deathmark::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_deathmark::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }

    int32 _energyGiven = 0;
};

// 421976 - Caustic Spatter, only on one target at a time
class spell_rog_caustic_spatter : public SpellScript
{
    void HandleBeforeCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        for (Unit* enemy : Rogue::GetEnemiesAround(rogue, rogue, 100.0f, target))
            enemy->RemoveAurasDueToSpell(GetSpellInfo()->Id, rogue->GetGUID());
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_rog_caustic_spatter::HandleBeforeCast);
    }
};

// 421979 - Caustic Spatter
class spell_rog_caustic_spatter_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rog_caustic_spatter_damage::FilterTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 36554 - Shadowstep
class spell_rog_shadowstep : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        SpellInfo const* spellInfo = GetSpellInfo();
        if (target && target->HasAura(SPELL_ROGUE_GARROTE, rogue->GetGUID()))
            if (SpellEffectValue pct = Rogue::GetTalentValue(rogue, SPELL_ROGUE_INTENT_TO_KILL, EFFECT_0))
                if (SpellCategoryEntry const* category = sSpellCategoryStore.LookupEntry(spellInfo->ChargeCategoryId))
                    rogue->GetSpellHistory()->ModifyChargeRecoveryTime(category->ID, -Milliseconds(int32(CalculatePct(category->ChargeRecoveryTime, pct))));

        Rogue::TriggerDeathsArrival(rogue, SPELL_ROGUE_DEATHS_ARRIVAL_BUFF);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_shadowstep::HandleAfterCast);
    }
};

// 381801 - Dragon-Tempered Blades
class spell_rog_dragon_tempered_blades : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        for (auto const& [weaponPoison, _] : PoisonAuraToDebuff)
            if (GetTarget()->HasAura(weaponPoison))
                Rogue::LimitWeaponPoisons(GetTarget(), weaponPoison);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_dragon_tempered_blades::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

/* Hero talents */

// 457273 - Lingering Darkness
class spell_rog_lingering_darkness : public AuraScript
{
    // nature damage for Assassination, shadow damage for Subtlety
    template <ChrSpecialization Spec>
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (Rogue::GetSpecialization(GetUnitOwner()) != Spec)
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueAssassination>, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueSubtely>, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueAssassination>, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueSubtely>, EFFECT_3, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueSubtely>, EFFECT_4, SPELL_AURA_ADD_FLAT_MODIFIER_BY_SPELL_LABEL);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_lingering_darkness::CalculateAmount<ChrSpecialization::RogueSubtely>, EFFECT_5, SPELL_AURA_ADD_FLAT_MODIFIER_BY_SPELL_LABEL);
    }
};

// 452923 - Fatebound Coin (Heads)
class spell_rog_fatebound_coin_heads : public AuraScript
{
    void CalculateAmount(AuraEffect const* aurEff, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = true;
        Unit const* rogue = GetUnitOwner();
        amount = GetEffectInfo(aurEff->GetEffIndex()).CalcValue(rogue) * GetStackAmount()
            + GetEffectInfo(EFFECT_3).CalcValue(rogue)
            + Rogue::GetTalentValue(rogue, SPELL_ROGUE_RAVENHOLDT_MINT, EFFECT_0);
        if (rogue->HasAura(SPELL_ROGUE_LUCKY_COIN_BUFF))
            AddPct(amount, Rogue::GetSpellValue(rogue, SPELL_ROGUE_LUCKY_COIN_BUFF, EFFECT_3));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_fatebound_coin_heads::CalculateAmount, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_fatebound_coin_heads::CalculateAmount, EFFECT_1, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_fatebound_coin_heads::CalculateAmount, EFFECT_2, SPELL_AURA_MOD_AUTOATTACK_DAMAGE);
    }
};

// 1248971 - Lucky Coin
class spell_rog_lucky_coin : public AuraScript
{
    void HandleChange(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Aura* heads = GetTarget()->GetAura(SPELL_ROGUE_FATEBOUND_COIN_HEADS))
            heads->RecalculateAmountOfEffects();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_lucky_coin::HandleChange, EFFECT_3, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_lucky_coin::HandleChange, EFFECT_3, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 452917 - Fatebound Coin (Tails)
// 452923 - Fatebound Coin (Heads)
class spell_rog_inexorable_march : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = true;
        Unit const* rogue = GetUnitOwner();
        if (GetStackAmount() >= Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_INEXORABLE_MARCH, EFFECT_1))
            amount = Rogue::GetTalentValue(rogue, SPELL_ROGUE_INEXORABLE_MARCH, EFFECT_0);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_inexorable_march::CalculateAmount, EFFECT_ALL, SPELL_AURA_SPEED_LIMIT_MIN_PCT);
    }
};

// 1293340 - Mark for Death
class spell_rog_mark_for_death : public SpellScript
{
    SpellCastResult CheckCast() const
    {
        Unit const* marked = Rogue::GetMarkedTarget(GetCaster());
        return marked && marked != GetExplTargetUnit() ? SPELL_CAST_OK : SPELL_FAILED_BAD_TARGETS;
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetHitUnit();
        Unit* marked = Rogue::GetMarkedTarget(rogue);
        if (!marked)
            return;

        Aura const* mark = marked->GetAura(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID());
        int32 stacks = mark->GetStackAmount();
        marked->RemoveAurasDueToSpell(SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, rogue->GetGUID());
        rogue->CastSpell(target, SPELL_ROGUE_DEATHSTALKERS_MARK_DEBUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
        });
        if (spell_rog_specialization* state = Rogue::GetState(rogue))
            state->MarkedTarget = target->GetGUID();
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_rog_mark_for_death::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_rog_mark_for_death::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1273061 - Deathstalker's Mark
class spell_rog_mass_casualty : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        if (ObjectGuid const* markedTarget = std::any_cast<ObjectGuid>(&GetSpell()->m_customArg))
            std::erase_if(targets, [&](WorldObject const* target) { return target->GetGUID() == *markedTarget; });
        if (Rogue::GetSpecialization(GetCaster()) == ChrSpecialization::RogueAssassination)
            targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_ROGUE_RUPTURE, GetCaster()->GetGUID()));
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit const* rogue = GetCaster();
        bool isAssassination = Rogue::GetSpecialization(rogue) == ChrSpecialization::RogueAssassination;
        ApplyPct(pctMod, Rogue::GetTalentValue(rogue, SPELL_ROGUE_MASS_CASUALTY, isAssassination ? EFFECT_0 : EFFECT_1));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rog_mass_casualty::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_rog_mass_casualty::CalculateDamage);
    }
};

/* Outlaw */

// 193315 - Sinister Strike
class spell_rog_sinister_strike : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        Rogue::TriggerUnseenBlade(rogue, target);
        Rogue::TriggerOpportunity(rogue, target, true);
        Rogue::TriggerFangStrike(rogue);
        Rogue::TriggerEchoingReprimand(rogue, target);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_sinister_strike::HandleAfterCast);
    }
};

// 2098 - Dispatch
class spell_rog_dispatch : public RogueFinisherScript
{
    bool IsBiasedCoinFlip() const override { return true; }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        Rogue::TriggerCutToTheChase(rogue, _modifiers.EffectiveComboPoints);
        Rogue::TriggerPalmedBullets(rogue, _modifiers.EffectiveComboPoints);
        if (target)
            Rogue::TriggerScoundrelStrike(rogue, target, _modifiers.EffectiveComboPoints);
    }
};

// 76806 - Mastery: Main Gauche
class spell_rog_mastery_main_gauche : public AuraScript
{
    // not a percentage like in other spells
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount *= 100;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_mastery_main_gauche::CalculateAmount, EFFECT_1, SPELL_AURA_ADD_FLAT_MODIFIER);
    }
};

// 452536 - Hand of Fate
class spell_rog_hand_of_fate : public AuraScript
{
    // the bonus to Tails is only used by Assassination
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (Rogue::GetSpecialization(GetUnitOwner()) == ChrSpecialization::RogueOutlaw)
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_hand_of_fate::CalculateAmount, EFFECT_4, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 315341 - Between the Eyes
class spell_rog_between_the_eyes : public RogueFinisherScript
{
    void OnFinisherCast(Unit* rogue, Unit* /*target*/) override
    {
        // the additional application is already used for this attack
        if (roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_GRAVEDIGGER_1, EFFECT_0)))
            Rogue::GiveBetweenTheEyes(rogue, GetBuffDuration());
    }

    // applied by GiveBetweenTheEyes
    void PreventBuff(WorldObject*& target)
    {
        target = nullptr;
    }

    void OnFinisherDone(Unit* rogue, Unit* /*target*/) override
    {
        SpellHistory* history = rogue->GetSpellHistory();
        Rogue::GiveBetweenTheEyes(rogue, GetBuffDuration());

        if (roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_ACE_UP_YOUR_SLEEVE, EFFECT_0) * _modifiers.EffectiveComboPoints))
        {
            Rogue::GiveComboPoints(rogue, SPELL_ROGUE_ACE_UP_YOUR_SLEEVE_ENERGIZE,
                int32(Rogue::GetSpellValue(rogue, SPELL_ROGUE_ACE_UP_YOUR_SLEEVE_ENERGIZE, EFFECT_0)));
            history->ResetCooldown(GetSpellInfo()->Id, true);
        }

        if (rogue->HasAura(SPELL_ROGUE_GRAVEDIGGER_BUFF))
        {
            Rogue::GiveComboPoints(rogue, SPELL_ROGUE_GRAVEDIGGER_ENERGIZE,
                int32(Rogue::GetSpellValue(rogue, SPELL_ROGUE_GRAVEDIGGER_ENERGIZE, EFFECT_0)));
            history->ResetCooldown(GetSpellInfo()->Id, true);
            Rogue::RemoveStacks(rogue, SPELL_ROGUE_PALMED_BULLETS, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_GRAVEDIGGER_3, EFFECT_1));
            rogue->RemoveAurasDueToSpell(SPELL_ROGUE_GRAVEDIGGER_BUFF);
        }
    }

    Milliseconds GetBuffDuration() const
    {
        return Milliseconds(GetSpellInfo()->GetDuration()) * (_modifiers.EffectiveComboPoints + 1);
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_rog_between_the_eyes::PreventBuff, EFFECT_1, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_rog_between_the_eyes::PreventBuff, EFFECT_2, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_rog_between_the_eyes::PreventBuff, EFFECT_3, TARGET_UNIT_CASTER);
    }
};

// 185763 - Pistol Shot
class spell_rog_pistol_shot : public SpellScript
{
    // additional shots only give combo points with Quick Draw
    void HandleEnergize(SpellEffIndex effIndex)
    {
        if (Rogue::GetModifiers(GetSpell()).IsSecondary)
            PreventHitEffect(effIndex);
    }

    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        bool isAdditionalShot = Rogue::GetModifiers(GetSpell()).IsSecondary;
        if (rogue->HasAura(SPELL_ROGUE_OPPORTUNITY_BUFF))
        {
            if (rogue->HasAura(SPELL_ROGUE_QUICK_DRAW))
                Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_QUICK_DRAW_ENERGIZE);

            if (!isAdditionalShot && rogue->HasAura(SPELL_ROGUE_AUDACITY) && roll_chance(Rogue::GetTalentValue(rogue, SPELL_ROGUE_OPPORTUNITY, EFFECT_0)))
                Rogue::GiveBuff(rogue, SPELL_ROGUE_AUDACITY_BUFF);

            // damage is already calculated
            Rogue::RemoveStacks(rogue, SPELL_ROGUE_OPPORTUNITY_BUFF);
        }

        if (!isAdditionalShot)
        {
            RogueSpellModifiers modifiers{ .IsSecondary = true };
            AddPct(modifiers.DamageMultiplier, -Rogue::GetTalentValue(rogue, SPELL_ROGUE_FAN_THE_HAMMER, EFFECT_2));
            int32 shots = std::min(Rogue::GetStacks(rogue, SPELL_ROGUE_OPPORTUNITY_BUFF), Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_FAN_THE_HAMMER, EFFECT_0));
            for (int32 i = 1; i <= shots; ++i)
                Rogue::CastDelayed(rogue, target, GetSpellInfo()->Id, 100ms * i, modifiers);
        }

        if (rogue->HasAura(SPELL_ROGUE_CLEVER_COMBATANT))
            Rogue::TriggerUnseenBlade(rogue, target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rog_pistol_shot::HandleEnergize, EFFECT_1, SPELL_EFFECT_ENERGIZE);
        AfterCast += SpellCastFn(spell_rog_pistol_shot::HandleAfterCast);
    }
};

// 13877 - Blade Flurry
class spell_rog_blade_flurry : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        std::vector<Unit*> targets = Rogue::GetEnemiesAround(rogue, rogue, 8.0f);
        std::erase_if(targets, [rogue](Unit const* target) { return !rogue->IsInCombatWith(target) && rogue->ToPlayer() && rogue->GetTarget() != target->GetGUID(); });
        if (targets.empty())
            return;

        if (!rogue->HasAura(SPELL_ROGUE_DEFT_MANEUVERS))
        {
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_BLADE_FLURRY_INSTANT);
            return;
        }

        int32 additionalCost = std::min(int32(targets.size()) * Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_DEFT_MANEUVERS, EFFECT_2),
            Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_DEFT_MANEUVERS, EFFECT_3));
        rogue->ModifyPower(POWER_ENERGY, -additionalCost);
        Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_BLADE_FLURRY_INSTANT_DEFT);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_blade_flurry::HandleAfterCast);
    }
};

// 429951 - Blade Flurry
class spell_rog_deft_maneuvers : public SpellScript
{
    void HandleAfterCast() const
    {
        Rogue::GiveComboPoints(GetCaster(), SPELL_ROGUE_COMBO_POINT,
            GetUnitTargetCountForEffect(EFFECT_0) * Rogue::GetTalentValueAsInt(GetCaster(), SPELL_ROGUE_DEFT_MANEUVERS, EFFECT_1));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_deft_maneuvers::HandleAfterCast);
    }
};

// 22482 - Blade Flurry
// 459497 - Nimble Flurry
// Cast on every target by scripts that already know the damage
class spell_rog_single_target_cleave : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rog_single_target_cleave::FilterTargets, EFFECT_0, TARGET_UNIT_TARGET_ENEMY);
    }
};

// 271877 - Blade Rush
class spell_rog_blade_rush : public SpellScript
{
    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        Rogue::CastTriggered(GetCaster(), GetHitUnit(), SPELL_ROGUE_BLADE_RUSH_CHARGE);
        Rogue::CastTriggered(GetCaster(), GetHitUnit(), SPELL_ROGUE_BLADE_RUSH_DAMAGE);
        Rogue::CastTriggered(GetCaster(), GetCaster(), SPELL_ROGUE_BLADE_RUSH_ENERGIZE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rog_blade_rush::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 271881 - Blade Rush
class spell_rog_blade_rush_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit const* rogue = GetCaster();
        if (victim == GetExplTargetUnit())
            ApplyPct(pctMod, GetEffectInfo(EFFECT_1).CalcValue(rogue));
        else if (rogue->HasAura(SPELL_ROGUE_BLADE_FLURRY))
            AddPct(pctMod, Rogue::GetSpellValue(rogue, SPELL_ROGUE_BLADE_RUSH, EFFECT_0));
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_rog_blade_rush_damage::CalculateDamage);
    }
};

// 1214909 - Roll the Bones
class spell_rog_roll_the_bones : public SpellScript
{
    static constexpr std::array<uint32, 4> Buffs = { SPELL_ROGUE_ROLL_THE_BONES_1, SPELL_ROGUE_ROLL_THE_BONES_2, SPELL_ROGUE_ROLL_THE_BONES_3, SPELL_ROGUE_ROLL_THE_BONES_4 };

    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();

        // not part of the spell data
        std::array<double, 4> chances = { 56.0, 28.0, 12.0, 4.0 };
        if (SpellEffectValue bonus = Rogue::GetTalentValue(rogue, SPELL_ROGUE_SLEIGHT_OF_HAND, EFFECT_0))
            for (std::size_t i = 1; i < chances.size(); ++i)
            {
                double shift = CalculatePct(chances[i], bonus);
                chances[i] += shift;
                chances[0] -= shift;
            }

        std::size_t rolled = urandweighted(chances.size(), chances.data());
        if (rogue->HasAura(SPELL_ROGUE_LOADED_DICE_BUFF))
        {
            rolled = std::min(rolled + 1, chances.size() - 1);
            rogue->RemoveAurasDueToSpell(SPELL_ROGUE_LOADED_DICE_BUFF);
        }

        for (uint32 buff : Buffs)
            rogue->RemoveAurasDueToSpell(buff);

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        if (Aura const* container = rogue->GetAura(GetSpellInfo()->Id))
            args.AddSpellMod(SPELLVALUE_DURATION, container->GetDuration());
        rogue->CastSpell(rogue, Buffs[rolled], args);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_roll_the_bones::HandleAfterCast);
    }
};

// 381989 - Keep It Rolling
class spell_rog_keep_it_rolling : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        for (uint32 spellId : { SPELL_ROGUE_ROLL_THE_BONES, SPELL_ROGUE_ROLL_THE_BONES_1, SPELL_ROGUE_ROLL_THE_BONES_2, SPELL_ROGUE_ROLL_THE_BONES_3, SPELL_ROGUE_ROLL_THE_BONES_4 })
            if (Aura* buff = rogue->GetAura(spellId))
                Rogue::ExtendDuration(buff, Milliseconds(std::clamp<int32>(GetEffectInfo(EFFECT_0).CalcValue(rogue), 0, std::max(MINUTE * IN_MILLISECONDS - buff->GetDuration(), 0))));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_keep_it_rolling::HandleAfterCast);
    }
};

// 13750 - Adrenaline Rush
class spell_rog_adrenaline_rush : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        if (rogue->HasAura(SPELL_ROGUE_IMPROVED_ADRENALINE_RUSH))
            Rogue::GiveComboPoints(rogue, SPELL_ROGUE_IMPROVED_ADRENALINE_RUSH_ENERGIZE, Rogue::GetMaxComboPoints(rogue) - Rogue::GetComboPoints(rogue));

        if (rogue->HasAura(SPELL_ROGUE_LOADED_DICE))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_LOADED_DICE_BUFF);

        Rogue::SuperchargeComboPoints(rogue);
        Rogue::ActivateCloudCover(rogue);
        if (Unit* target = Rogue::GetAttackTarget(rogue))
            Rogue::TriggerEdgeCase(rogue, target);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_adrenaline_rush::HandleAfterCast);
    }
};

// 13750 - Adrenaline Rush
class spell_rog_adrenaline_rush_aura : public AuraScript
{
    // the global cooldown is reduced by haste, up to 0.2 sec at 25%
    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        UpdateGlobalCooldown();
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        UpdateGlobalCooldown();
    }

    void UpdateGlobalCooldown() const
    {
        if (AuraEffect* globalCooldown = GetEffect(EFFECT_2))
        {
            float haste = std::clamp(1.0f / GetTarget()->m_unitData->ModHaste - 1.0f, 0.0f, 0.25f) / 0.25f;
            globalCooldown->ChangeAmount(-200.0f * haste);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_adrenaline_rush_aura::HandleApply, EFFECT_6, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_adrenaline_rush_aura::HandlePeriodic, EFFECT_6, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1277933 - Preparation
class spell_rog_preparation : public SpellScript
{
    void HandleAfterCast() const
    {
        SpellHistory* history = GetCaster()->GetSpellHistory();
        for (uint32 spellId : { SPELL_ROGUE_ADRENALINE_RUSH, SPELL_ROGUE_BETWEEN_THE_EYES, SPELL_ROGUE_BLADE_FLURRY, SPELL_ROGUE_KILLING_SPREE, SPELL_ROGUE_BLADE_RUSH })
        {
            history->ResetCooldown(spellId, true);
            if (uint32 chargeCategoryId = Rogue::GetSpellInfo(GetCaster(), spellId)->ChargeCategoryId)
                history->ResetCharges(chargeCategoryId);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_preparation::HandleAfterCast);
    }
};

// 1259613 - Deadly Pursuit
class spell_rog_deadly_pursuit : public AuraScript
{
    // the next finishing move that is used in time speeds up cooldowns
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            Rogue::GiveBuff(GetTarget(), SPELL_ROGUE_DEADLY_PURSUIT_RECOVERY);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_deadly_pursuit::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 51690 - Killing Spree
class spell_rog_killing_spree_aura : public AuraScript
{
    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* rogue = GetTarget();
        std::vector<Unit*> targets = Rogue::GetEnemiesAround(rogue, rogue, 12.0f);
        std::erase_if(targets, [&](Unit const* target) { return target->GetGUID() != MainTarget && !rogue->IsInCombatWith(target); });

        Unit* mainTarget = ObjectAccessor::GetUnit(*rogue, MainTarget);
        if (mainTarget && !mainTarget->IsAlive())
            mainTarget = nullptr;

        if (!mainTarget && targets.empty())
            return;

        for (uint32 spellId : { SPELL_ROGUE_KILLING_SPREE_MAIN_HAND, SPELL_ROGUE_KILLING_SPREE_OFF_HAND })
        {
            Unit* target = mainTarget;
            if (!targets.empty() && (!mainTarget || !roll_chance((1.0f + 1.0f / targets.size()) / 3.0f * 100.0f)))
                target = Trinity::Containers::SelectRandomContainerElement(targets);
            Rogue::CastTriggered(rogue, target, spellId, Modifiers);
        }

        if (aurEff->GetTickNumber() > 1)
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_KILLING_SPREE_ENERGIZE);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_COLD_BLOOD);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_killing_spree_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_killing_spree_aura::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

public:
    ObjectGuid MainTarget;
    RogueSpellModifiers Modifiers;
};

// 51690 - Killing Spree
class spell_rog_killing_spree : public RogueFinisherScript
{
    void OnFinisherCast(Unit* rogue, Unit* /*target*/) override
    {
        // bonus combo points increase damage instead of the duration
        if (int32 bonus = _modifiers.EffectiveComboPoints - Rogue::GetMaxComboPoints(rogue); bonus > 0)
            AddPct(_modifiers.DamageMultiplier, bonus * GetEffectInfo(EFFECT_3).CalcValue(rogue));
    }

    void HandleHit()
    {
        if (Aura* aura = GetHitAura())
            if (spell_rog_killing_spree_aura* script = aura->GetScript<spell_rog_killing_spree_aura>())
            {
                if (Unit* target = Rogue::GetAttackTarget(GetCaster()))
                    script->MainTarget = target->GetGUID();
                script->Modifiers.DamageMultiplier = _modifiers.DamageMultiplier;
            }
    }

    void OnFinisherDone(Unit* rogue, Unit* /*target*/) override
    {
        Rogue::ActivateDisorientingStrikes(rogue);
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        OnHit += SpellHitFn(spell_rog_killing_spree::HandleHit);
    }
};

// 57841 - Killing Spree
// 280720 - Secret Technique
// 282449 - Secret Technique
class spell_rog_devious_distractions : public SpellScript
{
    void HandleHit() const
    {
        if (GetCaster()->HasAura(SPELL_ROGUE_DEVIOUS_DISTRACTIONS))
            Rogue::ApplyFazed(GetCaster(), GetHitUnit());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_devious_distractions::HandleHit);
    }
};

/* Trickster */

// 441144 - Unseen Blade
class spell_rog_unseen_blade : public SpellScript
{
    void HandleHit() const
    {
        Unit* rogue = GetCaster();
        if (rogue->HasAura(SPELL_ROGUE_COUP_DE_GRACE_TALENT))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_ESCALATING_BLADE);

        Rogue::ApplyFazed(rogue, GetHitUnit());
        Rogue::GiveFlawlessForm(rogue);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_unseen_blade::HandleHit);
    }
};

// 441786 - Escalating Blade
class spell_rog_escalating_blade : public AuraScript
{
    // Coup de Grace replaces Dispatch and Eviscerate at the maximum number of stacks
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetStackAmount() < int32(GetSpellInfo()->StackAmount))
            return;

        Unit* rogue = GetTarget();
        Rogue::GiveBuff(rogue, Rogue::GetSpecialization(rogue) == ChrSpecialization::RogueOutlaw
            ? SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_DISPATCH : SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_EVISCERATE);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_DISPATCH);
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_COUP_DE_GRACE_OVERRIDE_EVISCERATE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_escalating_blade::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_escalating_blade::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 441776 - Coup de Grace
class spell_rog_coup_de_grace : public RogueFinisherScript
{
    SpellCastResult CheckCast() const
    {
        return Rogue::GetStacks(GetCaster(), SPELL_ROGUE_ESCALATING_BLADE) >= int32(Rogue::GetSpellInfo(GetCaster(), SPELL_ROGUE_ESCALATING_BLADE)->StackAmount)
            ? SPELL_CAST_OK : SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
    }

    void OnFinisherCast(Unit* rogue, Unit* target) override
    {
        _coupBonus = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_COUP_DE_GRACE_TALENT, EFFECT_2);
        _modifiers.EffectiveComboPoints += _coupBonus;

        if (target && target->HasAura(SPELL_ROGUE_FAZED, rogue->GetGUID()))
            Rogue::GiveIndependentStacks(rogue, SPELL_ROGUE_FLAWLESS_FORM_BUFF, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_COUP_DE_GRACE_TALENT, EFFECT_1));
    }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_ESCALATING_BLADE);
        Rogue::TriggerCutToTheChase(rogue, _modifiers.EffectiveComboPoints);

        bool isOutlaw = Rogue::GetSpecialization(rogue) == ChrSpecialization::RogueOutlaw;
        if (isOutlaw)
            Rogue::TriggerPalmedBullets(rogue, _modifiers.EffectiveComboPoints - _coupBonus);

        if (!target)
            return;

        if (isOutlaw)
            Rogue::TriggerScoundrelStrike(rogue, target, _modifiers.EffectiveComboPoints - _coupBonus);

        Rogue::CastTriggered(rogue, target, isOutlaw ? SPELL_ROGUE_COUP_DE_GRACE_1 : SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_1, _modifiers);
        Rogue::CastDelayed(rogue, target, isOutlaw ? SPELL_ROGUE_COUP_DE_GRACE_2 : SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2, 300ms, _modifiers);
        Rogue::CastDelayed(rogue, target, isOutlaw ? SPELL_ROGUE_COUP_DE_GRACE_3 : SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3, 1000ms, _modifiers);
        Rogue::RemoveBuffLater(rogue, SPELL_ROGUE_COLD_BLOOD, 1001ms);
    }

    void Register() override
    {
        RogueFinisherScript::Register();
        OnCheckCast += SpellCheckCastFn(spell_rog_coup_de_grace::CheckCast);
    }
};

// 441359 - Flickerstrike
class spell_rog_flickerstrike : public AuraScript
{
    bool CheckProc(ProcEventInfo& eventInfo) const
    {
        return eventInfo.GetActor() && eventInfo.GetActor() != GetTarget();
    }

    // area damage taken while Feint is active or a dodge with Evasion prepares Unseen Blade
    void HandleProc(ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        Unit* rogue = GetTarget();
        spell_rog_specialization* state = Rogue::GetState(rogue);
        Unit* target = Rogue::GetAttackTarget(rogue);
        if (!state || !target || !rogue->IsWithinMeleeRange(target) || !state->StartCooldown(state->FlickerstrikeCooldown, 5000ms))
            return;

        Rogue::CastDelayed(rogue, target, SPELL_ROGUE_UNSEEN_BLADE_DAMAGE, 1ms);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_rog_flickerstrike::CheckProc);
        OnProc += AuraProcFn(spell_rog_flickerstrike::HandleProc);
    }
};

// 195457 - Grappling Hook
class spell_rog_grappling_hook : public SpellScript
{
    void HandleAfterCast() const
    {
        Rogue::TriggerDeathsArrival(GetCaster(), SPELL_ROGUE_DEATHS_ARRIVAL_BUFF_OUTLAW);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_grappling_hook::HandleAfterCast);
    }
};

/* Subtlety */

// Base of abilities that generate combo points for Subtlety
class RogueShadowGeneratorScript : public SpellScript
{
protected:
    void HandleCast()
    {
        RogueSpellModifiers modifiers = Rogue::GetModifiers(GetSpell());
        modifiers.IsStealthed = Rogue::IsStealthed(GetCaster());
        GetSpell()->m_customArg = modifiers;
    }

    void HandleCrit()
    {
        _isCrit |= IsHitCrit();
    }

    void FinishGenerator(Unit* rogue, Unit* target) const
    {
        Rogue::AfterSubtletyGenerator(rogue, target, GetSpellInfo()->Id, Rogue::GetModifiers(GetSpell()));
    }

    void Register() override
    {
        OnCast += SpellCastFn(RogueShadowGeneratorScript::HandleCast);
        AfterHit += SpellHitFn(RogueShadowGeneratorScript::HandleCrit);
    }

    bool _isCrit = false;
};

// 53 - Backstab
// 200758 - Gloomblade
class spell_rog_backstab : public RogueShadowGeneratorScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        uint32 spellId = GetSpellInfo()->Id;
        Rogue::TriggerUnseenBlade(rogue, target);
        Rogue::TriggerWeaponmaster(rogue, target, spellId, Rogue::GetModifiers(GetSpell()));
        Rogue::TriggerEchoingReprimand(rogue, target);
        if (_isCrit && (spellId == SPELL_ROGUE_GLOOMBLADE || target->isInBack(rogue)))
            if (int32 seconds = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_IMPROVED_BACKSTAB, EFFECT_0))
                Rogue::GiveFindWeakness(rogue, Seconds(seconds));

        FinishGenerator(rogue, target);
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        AfterCast += SpellCastFn(spell_rog_backstab::HandleAfterCast);
    }
};

// 185438 - Shadowstrike
class spell_rog_shadowstrike : public RogueShadowGeneratorScript
{
    // appears behind targets that are out of reach
    void HandleTeleport() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target || rogue->IsWithinMeleeRange(target))
            return;

        Position destination = target->GetNearPosition(rogue->GetCombatReach(), float(M_PI));
        destination.SetOrientation(target->GetOrientation());
        rogue->NearTeleportTo(destination, true);
    }

    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        Rogue::TriggerUnseenBlade(rogue, target);
        Rogue::TriggerWeaponmaster(rogue, target, GetSpellInfo()->Id, Rogue::GetModifiers(GetSpell()));
        Rogue::GiveFindWeakness(rogue);
        Rogue::ApplyDeathstalkersMark(rogue, target, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_DEATHSTALKERS_MARK, EFFECT_0));
        FinishGenerator(rogue, target);
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        OnCast += SpellCastFn(spell_rog_shadowstrike::HandleTeleport);
        AfterCast += SpellCastFn(spell_rog_shadowstrike::HandleAfterCast);
    }
};

// 1833 - Cheap Shot
class spell_rog_cheap_shot : public RogueShadowGeneratorScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target || Rogue::GetSpecialization(rogue) != ChrSpecialization::RogueSubtely)
            return;

        Rogue::GiveFindWeakness(rogue);
        FinishGenerator(rogue, target);
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        AfterCast += SpellCastFn(spell_rog_cheap_shot::HandleAfterCast);
    }
};

// 197835 - Shuriken Storm
class spell_rog_shuriken_storm : public RogueShadowGeneratorScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        int32 targets = GetUnitTargetCountForEffect(EFFECT_0);
        Unit* target = Rogue::GetAttackTarget(rogue);
        if (targets <= 0 || !target)
            return;

        int32 comboPoints = targets * int32(GetEffectInfo(EFFECT_1).CalcValue(rogue));
        if (AuraEffect const* shadowBlades = rogue->GetAuraEffect(SPELL_ROGUE_SHADOW_BLADES, EFFECT_1))
            AddPct(comboPoints, shadowBlades->GetAmount());
        Rogue::GiveComboPoints(rogue, SPELL_ROGUE_SHURIKEN_STORM_ENERGIZE, comboPoints);

        if (SpellEffectValue chance = Rogue::GetTalentValue(rogue, SPELL_ROGUE_SHURIKEN_TORNADO, EFFECT_0))
            Rogue::TriggerShadowClone(rogue, target, GetSpellInfo()->Id, Rogue::GetModifiers(GetSpell()), chance, 200ms, false);

        if (rogue->HasAura(SPELL_ROGUE_TERRIFYING_PACE) && targets >= Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_TERRIFYING_PACE, EFFECT_0))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_TERRIFYING_PACE_BUFF);

        if (rogue->HasAura(SPELL_ROGUE_CLEVER_COMBATANT))
            Rogue::TriggerUnseenBlade(rogue, target);

        FinishGenerator(rogue, target);
    }

    void HandleHit()
    {
        if (!IsHitCrit() || _hadCriticalStrike)
            return;

        _hadCriticalStrike = true;
        Unit* rogue = GetCaster();
        if (int32 seconds = Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_IMPROVED_SHURIKEN_STORM, EFFECT_0))
            Rogue::GiveFindWeakness(rogue, Seconds(seconds));
        if (rogue->HasAura(SPELL_ROGUE_MOMENTUM_OF_DESPAIR))
            Rogue::RunLater(rogue, 1ms, [](Unit* caster) { Rogue::GiveBuff(caster, SPELL_ROGUE_MOMENTUM_OF_DESPAIR_BUFF); });
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        AfterCast += SpellCastFn(spell_rog_shuriken_storm::HandleAfterCast);
        AfterHit += SpellHitFn(spell_rog_shuriken_storm::HandleHit);
    }

    bool _hadCriticalStrike = false;
};

// 114014 - Shuriken Toss
class spell_rog_shuriken_toss : public RogueShadowGeneratorScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        // its combo points are given when it hits
        Milliseconds travelTime = Milliseconds(int32(rogue->GetExactDist(target) / 35.0f * IN_MILLISECONDS) + 50);
        Rogue::Schedule(rogue, target, travelTime, [spellId = GetSpellInfo()->Id, modifiers = Rogue::GetModifiers(GetSpell())](Unit* caster, Unit* tossTarget)
        {
            Rogue::AfterSubtletyGenerator(caster, tossTarget, spellId, modifiers);
        });
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        AfterCast += SpellCastFn(spell_rog_shuriken_toss::HandleAfterCast);
    }
};

// 426591 - Goremaw's Bite
class spell_rog_goremaws_bite : public RogueShadowGeneratorScript
{
    void HandleAfterCast() const
    {
        if (Unit* target = GetExplTargetUnit())
            FinishGenerator(GetCaster(), target);
    }

    void Register() override
    {
        RogueShadowGeneratorScript::Register();
        AfterCast += SpellCastFn(spell_rog_goremaws_bite::HandleAfterCast);
    }
};

// 1309309 - Goremaw's Bite
class spell_rog_goremaws_bite_finisher : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_ROGUE_GOREMAWS_BITE_DOT, GetCaster()->GetGUID()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rog_goremaws_bite_finisher::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 196819 - Eviscerate
class spell_rog_eviscerate : public RogueFinisherScript
{
    bool CanUseDarkestNight() const override { return true; }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        if (target && rogue->HasAura(SPELL_ROGUE_SHADOWED_FINISHERS) && rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF))
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_EVISCERATE_SHADOW, _modifiers);

        Rogue::TriggerCutToTheChase(rogue, _modifiers.EffectiveComboPoints);
    }
};

// 319175 - Black Powder
class spell_rog_black_powder : public RogueFinisherScript
{
    void OnFinisherDone(Unit* rogue, Unit* /*target*/) override
    {
        if (rogue->HasAura(SPELL_ROGUE_SHADOWED_FINISHERS) && rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF))
            Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_BLACK_POWDER_SHADOW, _modifiers);
    }
};

// 280719 - Secret Technique
class spell_rog_secret_technique : public RogueFinisherScript
{
    void OnFinisherCast(Unit* rogue, Unit* /*target*/) override
    {
        _hasAncientArts = rogue->HasAura(SPELL_ROGUE_ANCIENT_ARTS_BUFF);
    }

    void OnFinisherDone(Unit* rogue, Unit* target) override
    {
        if (target)
        {
            Rogue::CastTriggered(rogue, target, SPELL_ROGUE_SECRET_TECHNIQUE_PLAYER, _modifiers);

            // they attack together with the clone of Ancient Arts
            for (Milliseconds delay : { _hasAncientArts ? 900ms : 600ms, _hasAncientArts ? 900ms : 1300ms })
                Rogue::Schedule(rogue, target, delay, [modifiers = _modifiers](Unit* caster, Unit* cloneTarget)
                {
                    Rogue::CastTriggered(caster, cloneTarget, SPELL_ROGUE_SECRET_TECHNIQUE_CLONE, modifiers);
                    if (roll_chance(Rogue::GetTalentValue(caster, SPELL_ROGUE_ANCIENT_ARTS_2, EFFECT_0)))
                        Rogue::GiveShadowTechniques(caster);
                });
        }

        Rogue::ActivateDisorientingStrikes(rogue);
        Rogue::RemoveBuffLater(rogue, SPELL_ROGUE_COLD_BLOOD, 1301ms);
    }

    bool _hasAncientArts = false;
};

// 280720 - Secret Technique
// 282449 - Secret Technique
// 1269560 - Secret Technique
class spell_rog_secret_technique_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        SpellInfo const* secretTechnique = Rogue::GetSpellInfo(GetCaster(), SPELL_ROGUE_SECRET_TECHNIQUE);
        int64 targets = GetUnitTargetCountForEffect(EFFECT_0);
        bool isPrimaryTarget = victim == GetExplTargetUnit();
        if (!isPrimaryTarget && GetSpellInfo()->Id != SPELL_ROGUE_SECRET_TECHNIQUE_ANCIENT_CLONE)
            ApplyPct(pctMod, secretTechnique->GetEffect(EFFECT_2).CalcValue(GetCaster()));

        // the attacks of the normal clones have no limit
        if (isPrimaryTarget || GetSpellInfo()->Id == SPELL_ROGUE_SECRET_TECHNIQUE_CLONE)
            return;

        --targets;
        pctMod *= Rogue::GetSoftCapMultiplier(targets, secretTechnique->GetEffect(EFFECT_5).CalcValue(GetCaster()) - 1);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_rog_secret_technique_damage::CalculateDamage);
    }
};

// 462241 - Coup de Grace
// 462242 - Coup de Grace
// 462243 - Coup de Grace
class spell_rog_coup_de_grace_shadow : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target || !rogue->HasAura(SPELL_ROGUE_SHADOWED_FINISHERS) || !rogue->HasAura(SPELL_ROGUE_FIND_WEAKNESS_BUFF))
            return;

        uint32 shadowSpellId = SPELL_ROGUE_COUP_DE_GRACE_SHADOW_1;
        if (GetSpellInfo()->Id == SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_2)
            shadowSpellId = SPELL_ROGUE_COUP_DE_GRACE_SHADOW_2;
        else if (GetSpellInfo()->Id == SPELL_ROGUE_COUP_DE_GRACE_SUBTLETY_3)
            shadowSpellId = SPELL_ROGUE_COUP_DE_GRACE_SHADOW_3;

        Rogue::CastTriggered(rogue, target, shadowSpellId, Rogue::GetModifiers(GetSpell()));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_coup_de_grace_shadow::HandleAfterCast);
    }
};

// 1264521 - Find Weakness
class spell_rog_find_weakness : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_ROGUE_PERFORATED_VEINS))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_find_weakness::CalculateAmount, EFFECT_2, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 121471 - Shadow Blades
class spell_rog_shadow_blades : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Rogue::ActivateCloudCover(GetTarget());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTarget()->HasAura(SPELL_ROGUE_LINGERING_DARKNESS))
            Rogue::GiveBuff(GetTarget(), SPELL_ROGUE_LINGERING_DARKNESS_BUFF);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_shadow_blades::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_shadow_blades::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1271702 - Deepening Shadows
class spell_rog_deepening_shadows : public AuraScript
{
    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Player const* rogue = GetTarget()->ToPlayer();
        if (!rogue)
            return;

        float pct = CalculatePct(rogue->GetRatingBonusValue(CR_HASTE_MELEE), aurEff->GetAmount());
        for (SpellEffIndex effIndex : { EFFECT_0, EFFECT_1 })
            if (AuraEffect* modifier = GetEffect(effIndex); modifier && std::abs(modifier->GetAmount() - pct) > 0.01f)
                modifier->ChangeAmount(pct);

        // shown in the description of the talent
        if (AuraEffect* tooltip = GetEffect(EFFECT_3))
        {
            int32 bonus = CalculatePct(Rogue::GetSpellInfo(rogue, SPELL_ROGUE_SHADOW_DANCE)->GetDuration(), pct);
            if (tooltip->GetAmountAsInt() != bonus)
                tooltip->ChangeAmount(bonus);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_deepening_shadows::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 185313 - Shadow Dance
class spell_rog_shadow_dance : public AuraScript
{
    void CalculateAttackSpeed(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_ROGUE_WARNING_SIGNS))
            amount = 0;
    }

    void CalculateCriticalDamage(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_ROGUE_PLANNED_EXECUTION))
            amount = 0;
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetTarget();
        Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_SHADOW_DANCE_STANCE);
        Rogue::EnterStealth(rogue, true);
        Rogue::SuperchargeComboPoints(rogue);

        if (rogue->HasAura(SPELL_ROGUE_SYMBOLIC_VICTORY))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_SYMBOLIC_VICTORY_BUFF);
        Rogue::GiveBuff(rogue, SPELL_ROGUE_THE_ROTTEN_BUFF, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_THE_ROTTEN, EFFECT_0));

        if (rogue->HasAura(SPELL_ROGUE_DANSE_MACABRE))
            Rogue::GiveBuff(rogue, SPELL_ROGUE_DANSE_MACABRE_BUFF);
        if (spell_rog_specialization* state = Rogue::GetState(rogue))
            state->DanseMacabreSpells.clear();

        // the longer duration was already used
        Rogue::RemoveBuffLater(rogue, SPELL_ROGUE_FIRST_DANCE_BUFF, 1ms);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetTarget();
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_SHADOW_DANCE_STANCE);
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_DANSE_MACABRE_BUFF);
        Rogue::GiveBuff(rogue, SPELL_ROGUE_LINGERING_SHADOW_BUFF, Rogue::GetTalentValueAsInt(rogue, SPELL_ROGUE_LINGERING_SHADOW, EFFECT_0));
        if (spell_rog_specialization* state = Rogue::GetState(rogue))
            state->DanseMacabreSpells.clear();

        Rogue::LeaveStealth(rogue);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_shadow_dance::CalculateAttackSpeed, EFFECT_7, SPELL_AURA_MOD_MELEE_RANGED_HASTE_NO_REGEN);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_shadow_dance::CalculateCriticalDamage, EFFECT_8, SPELL_AURA_ADD_PCT_MODIFIER);
        AfterEffectApply += AuraEffectApplyFn(spell_rog_shadow_dance::HandleApply, EFFECT_5, SPELL_AURA_MOD_IGNORE_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_shadow_dance::HandleRemove, EFFECT_5, SPELL_AURA_MOD_IGNORE_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 385960 - Lingering Shadow
class spell_rog_lingering_shadow : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetMaxDuration() <= 0)
            return;

        int32 stacks = int32(std::ceil(GetSpellInfo()->StackAmount * float(GetDuration()) / GetMaxDuration()));
        if (stacks > 0 && stacks < GetStackAmount())
        {
            int32 duration = GetDuration();
            SetStackAmount(stacks);
            SetDuration(duration);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_lingering_shadow::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 382505 - The First Dance
class spell_rog_the_first_dance : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (!GetTarget()->IsInCombat())
            HandleCombat(false);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_FIRST_DANCE_PREPARE);
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_FIRST_DANCE_BUFF);
    }

    void HandleCombat(bool isNowInCombat) const
    {
        if (isNowInCombat)
            GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_FIRST_DANCE_PREPARE);
        else if (!GetTarget()->HasAura(SPELL_ROGUE_FIRST_DANCE_BUFF))
            Rogue::GiveBuff(GetTarget(), SPELL_ROGUE_FIRST_DANCE_PREPARE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_the_first_dance::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_the_first_dance::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEnterLeaveCombat += AuraEnterLeaveCombatFn(spell_rog_the_first_dance::HandleCombat);
    }
};

// 441346 - Thousand Cuts
class spell_rog_thousand_cuts : public AuraScript
{
    void HandleProc(ProcEventInfo& /*eventInfo*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_UNSEEN_BLADE_COOLDOWN);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_rog_thousand_cuts::HandleProc);
    }
};

/* General */

// Called by 2094 - Blind
class spell_rog_airborne_irritant : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_AIRBORNE_IRRITANT, SPELL_ROGUE_BLIND_AREA });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_ROGUE_AIRBORNE_IRRITANT);
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_ROGUE_BLIND_AREA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rog_airborne_irritant::HandleHit, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// 427773 - Blind
class spell_rog_airborne_irritant_target_selection : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rog_airborne_irritant_target_selection::FilterTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 379005 - Blackjack
// Called by Sap - 6770 and Blind - 2094
class spell_rog_blackjack : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_BLACKJACK_TALENT, SPELL_ROGUE_BLACKJACK });
    }

    void EffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Unit* caster = GetCaster())
            if (caster->HasAura(SPELL_ROGUE_BLACKJACK_TALENT))
                caster->CastSpell(GetTarget(), SPELL_ROGUE_BLACKJACK, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectApplyFn(spell_rog_blackjack::EffectRemove, EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 31230 - Cheat Death
class spell_rog_cheat_death : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_CHEAT_DEATH_DUMMY, SPELL_ROGUE_CHEATED_DEATH, SPELL_ROGUE_CHEATING_DEATH })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& /*dmgInfo*/, uint32& absorbAmount)
    {
        Unit* target = GetTarget();
        if (target->HasAura(SPELL_ROGUE_CHEATED_DEATH))
        {
            absorbAmount = 0;
            return;
        }

        PreventDefaultAction();

        target->CastSpell(target, SPELL_ROGUE_CHEAT_DEATH_DUMMY, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        target->CastSpell(target, SPELL_ROGUE_CHEATED_DEATH, TRIGGERED_DONT_REPORT_CAST_ERROR);
        target->CastSpell(target, SPELL_ROGUE_CHEATING_DEATH, TRIGGERED_DONT_REPORT_CAST_ERROR);

        target->SetHealth(target->CountPctFromMaxHealth(GetEffectInfo(EFFECT_1).CalcValue(target)));
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbOverkillFn(spell_rog_cheat_death::HandleAbsorb, EFFECT_0);
    }
};

// 382515 - Cloaked in Shadows (attached to 1856 - Vanish)
class spell_rog_cloaked_in_shadows : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_CLOAKED_IN_SHADOWS_ABSORB })
            && ValidateSpellEffect({ { SPELL_ROGUE_CLOAKED_IN_SHADOWS, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_ROGUE_CLOAKED_IN_SHADOWS, EFFECT_0);
    }

    void HandleCloakedInShadows() const
    {
        Unit* caster = GetCaster();

        AuraEffect const* cloakedInShadows = caster->GetAuraEffect(SPELL_ROGUE_CLOAKED_IN_SHADOWS, EFFECT_0);
        if (!cloakedInShadows)
            return;

        SpellEffectValue amount = caster->CountPctFromMaxHealth(cloakedInShadows->GetAmount());

        caster->CastSpell(caster, SPELL_ROGUE_CLOAKED_IN_SHADOWS_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_cloaked_in_shadows::HandleCloakedInShadows);
    }
};

// 198031 - Honor Among Thieves
/// 7.1.5
class spell_rog_honor_among_thieves : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_HONOR_AMONG_THIEVES_ENERGIZE });
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_ROGUE_HONOR_AMONG_THIEVES_ENERGIZE, aurEff);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_rog_honor_among_thieves::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 2823 - Deadly Poison
// 8679 - Wound Poison
// 315584 - Instant Poison
// 381664 - Amplifying Poison
class spell_rog_leeching_poison : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_LEECHING_POISON_TALENT, SPELL_ROGUE_LEECHING_POISON_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_ROGUE_LEECHING_POISON_TALENT);
    }

    void HandleOnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_ROGUE_LEECHING_POISON_AURA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        bool hasLethalPoisonActive = GetTarget()->HasAura([](Aura const* aura) -> bool
        {
            return IsLethalPoison(aura->GetId());
        });

        if (!hasLethalPoisonActive)
            GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_LEECHING_POISON_AURA);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_leeching_poison::HandleOnApply, EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_leeching_poison::HandleOnRemove, EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 277953 - Night Terrors (attached to 197835 - Shuriken Storm)
class spell_rog_night_terrors : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo ({ SPELL_ROGUE_NIGHT_TERRORS, SPELL_ROGUE_SHADOWS_GRASP });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_ROGUE_NIGHT_TERRORS);
    }

    void HandleEnergize(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_ROGUE_SHADOWS_GRASP, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rog_night_terrors::HandleEnergize, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_rog_pickpocket : public SpellScript
{
    SpellCastResult CheckCast()
    {
        if (!GetExplTargetUnit() || !GetCaster()->IsValidAttackTarget(GetExplTargetUnit(), GetSpellInfo()))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_rog_pickpocket::CheckCast);
    }
};

// 131511 - Prey on the Weak
// Called by Cheap Shot - 1833 and Kidney Shot - 408
class spell_rog_prey_on_the_weak : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_PREY_ON_THE_WEAK_TALENT, SPELL_ROGUE_PREY_ON_THE_WEAK });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Unit* caster = GetCaster())
            if (caster->HasAura(SPELL_ROGUE_PREY_ON_THE_WEAK_TALENT))
                caster->CastSpell(GetTarget(), SPELL_ROGUE_PREY_ON_THE_WEAK, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_prey_on_the_weak::OnApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// Called by 1856 - Vanish
class spell_rog_soothing_darkness : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_SOOTHING_DARKNESS_TALENT, SPELL_ROGUE_SOOTHING_DARKNESS_HEAL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_ROGUE_SOOTHING_DARKNESS_TALENT);
    }

    void Heal() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_ROGUE_SOOTHING_DARKNESS_HEAL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_soothing_darkness::Heal);
    }
};

// 57934 - Tricks of the Trade
class spell_rog_tricks_of_the_trade_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT || !GetTarget()->HasAura(SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC))
            GetTarget()->GetThreatManager().UnregisterRedirectThreat(SPELL_ROGUE_TRICKS_OF_THE_TRADE);
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        Unit* rogue = GetTarget();
        if (ObjectAccessor::GetUnit(*rogue, _redirectTarget))
            rogue->CastSpell(rogue, SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC, aurEff);
        Remove(AURA_REMOVE_BY_DEFAULT);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_tricks_of_the_trade_aura::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectProc += AuraEffectProcFn(spell_rog_tricks_of_the_trade_aura::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }

    ObjectGuid _redirectTarget;
public:
    void SetRedirectTarget(ObjectGuid guid) { _redirectTarget = guid; }
};

// 57934 - Tricks of the Trade
class spell_rog_tricks_of_the_trade : public SpellScript
{
    void DoAfterHit()
    {
        if (Aura* aura = GetHitAura())
            if (spell_rog_tricks_of_the_trade_aura* script = aura->GetScript<spell_rog_tricks_of_the_trade_aura>())
            {
                if (Unit* explTarget = GetExplTargetUnit())
                    script->SetRedirectTarget(explTarget->GetGUID());
                else
                    script->SetRedirectTarget(ObjectGuid::Empty);
            }
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_rog_tricks_of_the_trade::DoAfterHit);
    }
};

// 59628 - Tricks of the Trade (Proc)
class spell_rog_tricks_of_the_trade_proc : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->GetThreatManager().UnregisterRedirectThreat(SPELL_ROGUE_TRICKS_OF_THE_TRADE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_tricks_of_the_trade_proc::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 198020 - Turn the Tables (PvP Talent)
class spell_rog_turn_the_tables : public AuraScript
{
    bool CheckForStun(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        return eventInfo.GetProcSpell() && eventInfo.GetProcSpell()->GetSpellInfo()->HasAura(SPELL_AURA_MOD_STUN);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_rog_turn_the_tables::CheckForStun, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 198023 - Turn the Tables (periodic)
class spell_rog_turn_the_tables_periodic_check : public AuraScript
{
    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_TURN_THE_TABLES_BUFF });
    }

    void CheckForStun(AuraEffect const* aurEff)
    {
        Unit* target = GetTarget();
        if (!target->HasAuraType(SPELL_AURA_MOD_STUN))
        {
            target->CastSpell(target, SPELL_ROGUE_TURN_THE_TABLES_BUFF, aurEff);
            PreventDefaultAction();
            Remove();
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_turn_the_tables_periodic_check::CheckForStun, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1856 - Vanish - SPELL_ROGUE_VANISH
class spell_rog_vanish : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROGUE_VANISH_AURA, SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA });
    }

    void OnLaunchTarget(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* target = GetHitUnit();

        target->RemoveAurasByType(SPELL_AURA_MOD_STALKED);
        if (target->GetTypeId() != TYPEID_PLAYER)
            return;

        if (target->HasAura(SPELL_ROGUE_VANISH_AURA))
            return;

        target->CastSpell(target, SPELL_ROGUE_VANISH_AURA, TRIGGERED_FULL_MASK);
        target->CastSpell(target, SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_rog_vanish::OnLaunchTarget, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 193539 - Alacrity
class spell_rog_alacrity : public AuraScript
{
    // stored in tenths
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        amount /= 10;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_alacrity::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_CASTING_HASTE);
    }
};

// 185311 - Crimson Vial
class spell_rog_crimson_vial : public SpellScript
{
    void HandleAfterCast() const
    {
        Unit* rogue = GetCaster();
        if (!rogue->HasAura(SPELL_ROGUE_SANGUINE_VIAL_BUFF))
            return;

        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_SANGUINE_VIAL_BUFF);
        Rogue::CastTriggered(rogue, rogue, SPELL_ROGUE_SANGUINE_VIAL_HEAL);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_rog_crimson_vial::HandleAfterCast);
    }
};

// 381623 - Thistle Tea
class spell_rog_thistle_tea : public SpellScript
{
    // the talent drinks it by itself, but not without a charge
    SpellCastResult CheckCharge() const
    {
        if (GetSpell()->IsTriggered() && !GetCaster()->GetSpellHistory()->HasCharge(GetSpellInfo()->ChargeCategoryId))
            return SPELL_FAILED_NO_CHARGES_REMAIN;

        return SPELL_CAST_OK;
    }

    void ConsumeCharge() const
    {
        if (GetSpell()->IsTriggered())
            GetCaster()->GetSpellHistory()->ConsumeCharge(GetSpellInfo()->ChargeCategoryId);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_rog_thistle_tea::CheckCharge);
        AfterCast += SpellCastFn(spell_rog_thistle_tea::ConsumeCharge);
    }
};

// 1267220 - Danger Sense
class spell_rog_danger_sense : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        amount = -1;
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;
        if (roll_chance(GetEffectInfo(EFFECT_1).CalcValue(GetTarget())))
            absorbAmount = CalculatePct(dmgInfo.GetDamage(), GetEffectInfo(EFFECT_2).CalcValue(GetTarget()));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_danger_sense::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_rog_danger_sense::HandleAbsorb, EFFECT_0);
    }
};

// 454286 - Tempted Fate
class spell_rog_tempted_fate : public AuraScript
{
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        amount = -1;
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount) const
    {
        absorbAmount = 0;
        if (roll_chance(GetEffectInfo(EFFECT_1).CalcValue(GetTarget())))
            absorbAmount = CalculatePct(dmgInfo.GetDamage(), GetEffectInfo(EFFECT_0).CalcValue(GetTarget()));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_tempted_fate::CalculateAmount, EFFECT_4, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_rog_tempted_fate::HandleAbsorb, EFFECT_4);
    }
};

// 1784 - Stealth
// 115191 - Stealth
class spell_rog_stealth : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_ROGUE_SANCTUARY,
            SPELL_ROGUE_STEALTH_STEALTH_AURA,
            SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA
        });
    }

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetTarget();
        rogue->RemoveAurasDueToSpell(SPELL_ROGUE_SUBTERFUGE_BUFF);
        for (uint32 spellId : { SPELL_ROGUE_SANCTUARY, SPELL_ROGUE_STEALTH_STEALTH_AURA, SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA })
            Rogue::CastTriggered(rogue, rogue, spellId);
        Rogue::EnterStealth(rogue, false);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_STEALTH_STEALTH_AURA);
        Rogue::BreakStealth(GetTarget(), GetTargetApplication()->GetRemoveMode());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rog_stealth::HandleEffectApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_stealth::HandleEffectRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 11327 - Vanish
class spell_rog_vanish_stealth : public AuraScript
{
    // it has a charge that is used up by hostile actions, but Vanish itself is not one
    bool CheckProc(ProcEventInfo& eventInfo) const
    {
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        return !spellInfo || (!spellInfo->HasAttribute(SPELL_ATTR1_ALLOW_WHILE_STEALTHED) && eventInfo.GetActionTarget() != GetTarget());
    }

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_SUBTERFUGE_BUFF);
        Rogue::EnterStealth(GetTarget(), true);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* rogue = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            rogue->CastSpell(rogue, rogue->HasAura(SPELL_ROGUE_SUBTERFUGE) ? SPELL_ROGUE_STEALTH_SUBTERFUGE : SPELL_ROGUE_STEALTH, TRIGGERED_FULL_MASK);

        if (!Rogue::IsStealthed(rogue, false))
            Rogue::BreakStealth(rogue, GetTargetApplication()->GetRemoveMode());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_rog_vanish_stealth::CheckProc);
        AfterEffectApply += AuraEffectApplyFn(spell_rog_vanish_stealth::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_vanish_stealth::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 115192 - Subterfuge
class spell_rog_subterfuge : public AuraScript
{
    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // still in use by another source of stealth
        if (!Rogue::IsStealthed(GetTarget(), false))
            GetTarget()->RemoveAurasDueToSpell(SPELL_ROGUE_STEALTH_SHAPESHIFT_AURA);
        Rogue::LeaveStealth(GetTarget());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rog_subterfuge::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_rogue_spell_scripts()
{
    RegisterSpellAndAuraScriptPair(spell_rog_adrenaline_rush, spell_rog_adrenaline_rush_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_garrote, spell_rog_garrote_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_killing_spree, spell_rog_killing_spree_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_kingsbane, spell_rog_kingsbane_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_rupture, spell_rog_rupture_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_slice_and_dice, spell_rog_slice_and_dice_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_tricks_of_the_trade, spell_rog_tricks_of_the_trade_aura);
    RegisterSpellAndAuraScriptPair(spell_rog_weapon_poison, spell_rog_weapon_poison_aura);
    RegisterSpellScript(spell_rog_airborne_irritant);
    RegisterSpellScript(spell_rog_airborne_irritant_target_selection);
    RegisterSpellScript(spell_rog_alacrity);
    RegisterSpellScript(spell_rog_always_poisons);
    RegisterSpellScript(spell_rog_ambush);
    RegisterSpellScript(spell_rog_backstab);
    RegisterSpellScript(spell_rog_between_the_eyes);
    RegisterSpellScript(spell_rog_black_powder);
    RegisterSpellScript(spell_rog_blackjack);
    RegisterSpellScript(spell_rog_blade_flurry);
    RegisterSpellScript(spell_rog_blade_rush);
    RegisterSpellScript(spell_rog_blade_rush_damage);
    RegisterSpellScript(spell_rog_caustic_spatter);
    RegisterSpellScript(spell_rog_caustic_spatter_damage);
    RegisterSpellScript(spell_rog_cheap_shot);
    RegisterSpellScript(spell_rog_cheat_death);
    RegisterSpellScript(spell_rog_cloaked_in_shadows);
    RegisterSpellScript(spell_rog_coup_de_grace);
    RegisterSpellScript(spell_rog_coup_de_grace_shadow);
    RegisterSpellScript(spell_rog_crimson_tempest);
    RegisterSpellScript(spell_rog_crimson_vial);
    RegisterSpellScript(spell_rog_damage);
    RegisterSpellScript(spell_rog_damage_trigger);
    RegisterSpellScript(spell_rog_danger_sense);
    RegisterSpellScript(spell_rog_dashing_scoundrel);
    RegisterSpellScript(spell_rog_deadly_poison);
    RegisterSpellScript(spell_rog_deadly_pursuit);
    RegisterSpellScript(spell_rog_deathmark);
    RegisterSpellScript(spell_rog_deepening_shadows);
    RegisterSpellScript(spell_rog_deft_maneuvers);
    RegisterSpellScript(spell_rog_devious_distractions);
    RegisterSpellScript(spell_rog_dispatch);
    RegisterSpellScript(spell_rog_dragon_tempered_blades);
    RegisterSpellScript(spell_rog_envenom);
    RegisterSpellScript(spell_rog_escalating_blade);
    RegisterSpellScript(spell_rog_eviscerate);
    RegisterSpellScript(spell_rog_fan_of_knives);
    RegisterSpellScript(spell_rog_fatebound_coin_heads);
    RegisterSpellScript(spell_rog_find_weakness);
    RegisterSpellScript(spell_rog_flickerstrike);
    RegisterSpellScript(spell_rog_goremaws_bite);
    RegisterSpellScript(spell_rog_goremaws_bite_finisher);
    RegisterSpellScript(spell_rog_grappling_hook);
    RegisterSpellScript(spell_rog_hand_of_fate);
    RegisterSpellScript(spell_rog_honor_among_thieves);
    RegisterSpellScript(spell_rog_inexorable_march);
    RegisterSpellScript(spell_rog_keep_it_rolling);
    RegisterSpellScript(spell_rog_kidney_shot);
    RegisterSpellScript(spell_rog_leeching_poison);
    RegisterSpellScript(spell_rog_lingering_darkness);
    RegisterSpellScript(spell_rog_lingering_shadow);
    RegisterSpellScript(spell_rog_lucky_coin);
    RegisterSpellScript(spell_rog_mark_for_death);
    RegisterSpellScript(spell_rog_mass_casualty);
    RegisterSpellScript(spell_rog_mastery_main_gauche);
    RegisterSpellScript(spell_rog_mutilate);
    RegisterSpellScript(spell_rog_mutilate_strike);
    RegisterSpellScript(spell_rog_night_terrors);
    RegisterSpellScript(spell_rog_periodic_damage);
    RegisterSpellScript(spell_rog_pickpocket);
    RegisterSpellScript(spell_rog_pistol_shot);
    RegisterSpellScript(spell_rog_preparation);
    RegisterSpellScript(spell_rog_prey_on_the_weak);
    RegisterSpellScript(spell_rog_regicides_reward);
    RegisterSpellScript(spell_rog_roll_the_bones);
    RegisterSpellScript(spell_rog_secret_technique);
    RegisterSpellScript(spell_rog_secret_technique_damage);
    RegisterSpellScript(spell_rog_shadow_blades);
    RegisterSpellScript(spell_rog_shadow_dance);
    RegisterSpellScript(spell_rog_shadowstep);
    RegisterSpellScript(spell_rog_shadowstrike);
    RegisterSpellScript(spell_rog_shiv);
    RegisterSpellScript(spell_rog_shuriken_storm);
    RegisterSpellScript(spell_rog_shuriken_toss);
    RegisterSpellScript(spell_rog_single_target_cleave);
    RegisterSpellScript(spell_rog_sinister_strike);
    RegisterSpellScript(spell_rog_soothing_darkness);
    RegisterSpellScript(spell_rog_specialization);
    RegisterSpellScript(spell_rog_stealth);
    RegisterSpellScript(spell_rog_subterfuge);
    RegisterSpellScript(spell_rog_swift_slasher);
    RegisterSpellScript(spell_rog_tempted_fate);
    RegisterSpellScript(spell_rog_the_first_dance);
    RegisterSpellScript(spell_rog_thistle_tea);
    RegisterSpellScript(spell_rog_thousand_cuts);
    RegisterSpellScript(spell_rog_tricks_of_the_trade_proc);
    RegisterSpellScript(spell_rog_turn_the_tables);
    RegisterSpellScript(spell_rog_turn_the_tables_periodic_check);
    RegisterSpellScript(spell_rog_unseen_blade);
    RegisterSpellScript(spell_rog_vanish);
    RegisterSpellScript(spell_rog_vanish_stealth);
}
