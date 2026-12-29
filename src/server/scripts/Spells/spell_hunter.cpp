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
 * Scripts for spells with SPELLFAMILY_HUNTER, SPELLFAMILY_PET and SPELLFAMILY_GENERIC spells used by hunter players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_hun_".
 */

#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "CellImpl.h"
#include "CharmInfo.h"
#include "CombatManager.h"
#include "Containers.h"
#include "CreatureAI.h"
#include "DB2Stores.h"
#include "GameTime.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "MapUtils.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Pet.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "SpellPackets.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "WorldSession.h"

enum HunterSpells
{
    SPELL_HUNTER_AIMED_SHOT                         = 19434,
    SPELL_HUNTER_AIR_SUPERIORITY                    = 470937,
    SPELL_HUNTER_ALPHA_PREDATOR                     = 269737,
    SPELL_HUNTER_ASPECT_CHEETAH_SLOW                = 186258,
    SPELL_HUNTER_ASPECT_OF_THE_FOX                  = 1219162,
    SPELL_HUNTER_ASPECT_OF_THE_HYDRA                = 470945,
    SPELL_HUNTER_ASPECT_OF_THE_TURTLE_PACIFY_AURA   = 205769,
    SPELL_HUNTER_AUTO_SHOT                          = 75,
    SPELL_HUNTER_AVIAN_SPECIALIZATION               = 466867,
    SPELL_HUNTER_A_MURDER_OF_CROWS_DAMAGE           = 131900,
    SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_1         = 131637,
    SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_2         = 131951,
    SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_3         = 131952,
    SPELL_HUNTER_BARBED_SCALES                      = 469880,
    SPELL_HUNTER_BARBED_SHOT                        = 217200,
    SPELL_HUNTER_BARBED_SHOT_ENERGIZE               = 246152,
    SPELL_HUNTER_BEAR_SUMMON                        = 471993,
    SPELL_HUNTER_BEAST_CLEAVE_DAMAGE                = 118459,
    SPELL_HUNTER_BEAST_CLEAVE_PET                   = 118455,
    SPELL_HUNTER_BEAST_CLEAVE_PLAYER                = 268877,
    SPELL_HUNTER_BEAST_CLEAVE_TALENT                = 115939,
    SPELL_HUNTER_BESTIAL_WRATH                      = 19574,
    SPELL_HUNTER_BESTIAL_WRATH_DAMAGE               = 344572,
    SPELL_HUNTER_BESTIAL_WRATH_DIRE_BEAST           = 1235388,
    SPELL_HUNTER_BESTIAL_WRATH_NATURES_ALLY         = 1285912,
    SPELL_HUNTER_BESTIAL_WRATH_PET                  = 186254,
    SPELL_HUNTER_BETTER_TOGETHER                    = 472357,
    SPELL_HUNTER_BINDING_SHOT                       = 109248,
    SPELL_HUNTER_BINDING_SHOT_IMMUNE                = 117553,
    SPELL_HUNTER_BINDING_SHOT_MARKER                = 117405,
    SPELL_HUNTER_BINDING_SHOT_STUN                  = 117526,
    SPELL_HUNTER_BINDING_SHOT_VISUAL                = 117614,
    SPELL_HUNTER_BINDING_SHOT_VISUAL_ARROW          = 118306,
    SPELL_HUNTER_BLACK_ARROW                        = 466930,
    SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE        = 468572,
    SPELL_HUNTER_BLEAK_POWDER                       = 467911,
    SPELL_HUNTER_BLEAK_POWDER_AREATRIGGER           = 467912,
    SPELL_HUNTER_BLEAK_POWDER_DAMAGE_BEAST_MASTERY  = 472084,
    SPELL_HUNTER_BLEAK_POWDER_DAMAGE_MARKSMANSHIP   = 467914,
    SPELL_HUNTER_BLOODSEEKER                        = 260248,
    SPELL_HUNTER_BLOODSEEKER_BUFF                   = 260249,
    SPELL_HUNTER_BLOODSHED                          = 321538,
    SPELL_HUNTER_BLOODSHED_TALENT                   = 1272099,
    SPELL_HUNTER_BLOODY_FRENZY                      = 407412,
    SPELL_HUNTER_BLOODY_FRENZY_BUFF                 = 1265063,
    SPELL_HUNTER_BLOOD_FLETCHING                    = 1319011,
    SPELL_HUNTER_BLOOD_FLETCHING_DAMAGE             = 1319015,
    SPELL_HUNTER_BLOOD_FLETCHING_DEBUFF             = 1319016,
    SPELL_HUNTER_BOAR_CHARGE_AREA_DAMAGE            = 471938,
    SPELL_HUNTER_BOAR_CHARGE_DAMAGE                 = 471936,
    SPELL_HUNTER_BOOMSTICK                          = 1261193,
    SPELL_HUNTER_BRUTAL_COMPANION                   = 386870,
    SPELL_HUNTER_BULLETSTORM                        = 389020,
    SPELL_HUNTER_COBRA_CLEAVE                       = 1299409,
    SPELL_HUNTER_COBRA_FANG                         = 1299389,
    SPELL_HUNTER_COBRA_SHOT                         = 193455,
    SPELL_HUNTER_COLD_FEET                          = 1268671,
    SPELL_HUNTER_COLD_FEET_SLOW                     = 1268673,
    SPELL_HUNTER_CONCUSSIVE_SHOT                    = 5116,
    SPELL_HUNTER_CORPSECALLER                       = 1264289,
    SPELL_HUNTER_DARK_CHAINS                        = 430712,
    SPELL_HUNTER_DARK_CHAINS_SLOW                   = 442396,
    SPELL_HUNTER_DARK_HOUND_SUMMON                  = 442419,
    SPELL_HUNTER_DARK_MINION_SUMMON                 = 1264345,
    SPELL_HUNTER_DEATHBLOW                          = 378770,
    SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP             = 343248,
    SPELL_HUNTER_DEATH_BRINGER                      = 1302277,
    SPELL_HUNTER_DEVILSAUR_TRANQUILIZER             = 459991,
    SPELL_HUNTER_DIRE_BEAST_SUMMON                  = 219199,
    SPELL_HUNTER_DIRE_COMMAND                       = 378743,
    SPELL_HUNTER_DIRE_SUMMONS                       = 472352,
    SPELL_HUNTER_DISRUPTIVE_ROUNDS_ENERGIZE         = 459976,
    SPELL_HUNTER_DONT_LOOK_BACK                     = 450373,
    SPELL_HUNTER_DONT_LOOK_BACK_ABSORB              = 451447,
    SPELL_HUNTER_EBON_BOWSTRING                     = 467897,
    SPELL_HUNTER_EMERGENCY_SALVE_DISPEL             = 459521,
    SPELL_HUNTER_EMERGENCY_SALVE_TALENT             = 459517,
    SPELL_HUNTER_ENTRAPMENT_ROOT                    = 393456,
    SPELL_HUNTER_ENTRAPMENT_TALENT                  = 393344,
    SPELL_HUNTER_EXHILARATION                       = 109304,
    SPELL_HUNTER_EXHILARATION_PET                   = 128594,
    SPELL_HUNTER_EXHILARATION_R2                    = 231546,
    SPELL_HUNTER_EXPLOSIVE_SHOT                     = 212431,
    SPELL_HUNTER_EXPLOSIVE_SHOT_AREA                = 212680,
    SPELL_HUNTER_FEATHERED_FRENZY                   = 470943,
    SPELL_HUNTER_FETCH_EAGLE                        = 1232995,
    SPELL_HUNTER_FETCH_LOOT                         = 125048,
    SPELL_HUNTER_FLARE_DISPEL                       = 132951,
    SPELL_HUNTER_FLARE_VISUAL                       = 214000,
    SPELL_HUNTER_FOCUSED_AIM                        = 378767,
    SPELL_HUNTER_FOCUS_FIRE                         = 1277546,
    SPELL_HUNTER_FOCUS_FIRE_BUFF                    = 1277549,
    SPELL_HUNTER_FREEZING_TRAP_STUN                 = 3355,
    SPELL_HUNTER_FURY_OF_THE_WYVERN                 = 472550,
    SPELL_HUNTER_GREVIOUS_INJURY                    = 1217789,
    SPELL_HUNTER_GUARDIANS_HIDE_DAMAGE              = 1272097,
    SPELL_HUNTER_GUTTURAL_ROAR                      = 1258509,
    SPELL_HUNTER_GUTTURAL_ROAR_STUN                 = 1258508,
    SPELL_HUNTER_HIGH_EXPLOSIVE_TRAP_DAMAGE         = 236777,
    SPELL_HUNTER_HOGSTRIDER                         = 472639,
    SPELL_HUNTER_HOGSTRIDER_BUFF                    = 472640,
    SPELL_HUNTER_HORSEHAIR_TETHER_GRIP              = 472731,
    SPELL_HUNTER_HORSEHAIR_TETHER_TALENT            = 472729,
    SPELL_HUNTER_HOWL_BEAR                          = 472325,
    SPELL_HUNTER_HOWL_BOAR                          = 472324,
    SPELL_HUNTER_HOWL_COOLDOWN                      = 471877,
    SPELL_HUNTER_HOWL_OF_THE_PACK_LEADER            = 471876,
    SPELL_HUNTER_HOWL_WYVERN                        = 471878,
    SPELL_HUNTER_HUNTMASTERS_CALL_COUNTER           = 459731,
    SPELL_HUNTER_HUNTMASTERS_CALL_TALENT            = 459730,
    SPELL_HUNTER_IMPLOSIVE_TRAP_DAMAGE              = 462033,
    SPELL_HUNTER_INTIMIDATION                       = 19577,
    SPELL_HUNTER_INTIMIDATION_MARKSMANSHIP          = 474421,
    SPELL_HUNTER_INTIMIDATION_STUN                  = 24394,
    SPELL_HUNTER_KILLER_COBRA                       = 199532,
    SPELL_HUNTER_KILL_CLEAVE                        = 378207,
    SPELL_HUNTER_KILL_CLEAVE_DAMAGE                 = 389448,
    SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY         = 34026,
    SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY_DAMAGE  = 83381,
    SPELL_HUNTER_KILL_COMMAND_DIRE_BEAST            = 1232922,
    SPELL_HUNTER_KILL_COMMAND_SURVIVAL_DAMAGE       = 259277,
    SPELL_HUNTER_KILL_SHOT                          = 53351,
    SPELL_HUNTER_KINDLING_FLARE                     = 459506,
    SPELL_HUNTER_KODO_TRANQUILIZER                  = 459983,
    SPELL_HUNTER_LACERATION_DAMAGE                  = 459560,
    SPELL_HUNTER_LACERATION_DRIVER                  = 459555,
    SPELL_HUNTER_LATENT_POISON_DAMAGE               = 378016,
    SPELL_HUNTER_LATENT_POISON_INJECTORS_DAMAGE     = 336904,
    SPELL_HUNTER_LATENT_POISON_INJECTORS_STACK      = 336903,
    SPELL_HUNTER_LATENT_POISON_STACK                = 378015,
    SPELL_HUNTER_LETHAL_BARBS                       = 1264781,
    SPELL_HUNTER_LETHAL_CALIBRATION                 = 1262409,
    SPELL_HUNTER_LOCK_AND_LOAD                      = 194594,
    SPELL_HUNTER_LONE_WOLF                          = 155228,
    SPELL_HUNTER_LUNAR_CALLING                      = 1253852,
    SPELL_HUNTER_LUNAR_STORM                        = 1253732,
    SPELL_HUNTER_LUNAR_STORM_DAMAGE                 = 1253733,
    SPELL_HUNTER_MARKSMANSHIP_HUNTER_AURA           = 137016,
    SPELL_HUNTER_MASTERFUL_CALL                     = 1268705,
    SPELL_HUNTER_MASTERS_CALL_EAGLE                 = 1224810,
    SPELL_HUNTER_MASTERS_CALL_PET                   = 54216,
    SPELL_HUNTER_MASTERS_CALL_TRIGGERED             = 62305,
    SPELL_HUNTER_MASTER_HANDLER                     = 424558,
    SPELL_HUNTER_MASTER_MARKSMAN                    = 269576,
    SPELL_HUNTER_MASTER_MARKSMAN_TALENT             = 260309,
    SPELL_HUNTER_MISDIRECTION                       = 34477,
    SPELL_HUNTER_MISDIRECTION_PROC                  = 35079,
    SPELL_HUNTER_MONGOOSE_FURY                      = 259388,
    SPELL_HUNTER_MONGOOSE_FURY_TALENT               = 1252708,
    SPELL_HUNTER_MONGOOSE_ROUNDS                    = 1253945,
    SPELL_HUNTER_MOONLIGHT_CHAKRAM_DAMAGE           = 1266081,
    SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE         = 1264946,
    SPELL_HUNTER_MOONLIGHT_CHAKRAM_TALENT           = 1264902,
    SPELL_HUNTER_MOONS_BLESSING                     = 1253825,
    SPELL_HUNTER_NATURES_ALLY_1                     = 1273043,
    SPELL_HUNTER_NATURES_ALLY_3                     = 1273126,
    SPELL_HUNTER_NATURES_ALLY_3_BUFF                = 1276720,
    SPELL_HUNTER_NATURES_ALLY_SUMMON                = 1282474,
    SPELL_HUNTER_NO_HARD_FEELINGS_AURA              = 459547,
    SPELL_HUNTER_NO_HARD_FEELINGS_TALENT            = 459546,
    SPELL_HUNTER_NO_MERCY                           = 472660,
    SPELL_HUNTER_NO_SCOPE                           = 473385,
    SPELL_HUNTER_OUTLAND_VENOM_DEBUFF               = 459941,
    SPELL_HUNTER_PACK_MENTALITY                     = 472358,
    SPELL_HUNTER_PACK_TACTICS                       = 321014,
    SPELL_HUNTER_PACK_TACTICS_ENERGIZE              = 1282660,
    SPELL_HUNTER_PACT_OF_THE_HOLLOW                 = 1264690,
    SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_HOUND      = 1264485,
    SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_MINION     = 1264364,
    SPELL_HUNTER_PET_BITE                           = 17253,
    SPELL_HUNTER_PET_CLAW                           = 16827,
    SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF    = 55711,
    SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED = 54114,
    SPELL_HUNTER_PET_SMACK                          = 49966,
    SPELL_HUNTER_PET_WILD_HUNT                      = 62762,
    SPELL_HUNTER_POSTHASTE_INCREASE_SPEED           = 118922,
    SPELL_HUNTER_POSTHASTE_TALENT                   = 109215,
    SPELL_HUNTER_PRECISE_SHOTS                      = 260242,
    SPELL_HUNTER_PRECISION_STRIKES                  = 1267003,
    SPELL_HUNTER_PRIMAL_SURGE                       = 1272154,
    SPELL_HUNTER_QUICK_DRAW_SPEED                   = 1279347,
    SPELL_HUNTER_RADIANT_EDGE                       = 1264903,
    SPELL_HUNTER_RAPID_FIRE                         = 257044,
    SPELL_HUNTER_RAPID_FIRE_DAMAGE                  = 257045,
    SPELL_HUNTER_RAPID_FIRE_ENERGIZE                = 263585,
    SPELL_HUNTER_RAPTOR_SWIPE                       = 1262293,
    SPELL_HUNTER_RAPTOR_SWIPE_BUFF                  = 1273155,
    SPELL_HUNTER_RAPTOR_SWIPE_TALENT_1              = 1259003,
    SPELL_HUNTER_RAPTOR_SWIPE_TALENT_2              = 1259017,
    SPELL_HUNTER_RAPTOR_SWIPE_TALENT_3              = 1259019,
    SPELL_HUNTER_RAVENOUS_LEAP                      = 459753,
    SPELL_HUNTER_REJUVENATING_WIND_HEAL             = 385540,
    SPELL_HUNTER_REND_FLESH                         = 471999,
    SPELL_HUNTER_SALVO                              = 400456,
    SPELL_HUNTER_SANCTIFIED_ARMAMENTS_DAMAGE        = 1253836,
    SPELL_HUNTER_SCENT_OF_BLOOD                     = 193532,
    SPELL_HUNTER_SCOUTS_INSTINCTS                   = 459455,
    SPELL_HUNTER_SENTINEL                           = 1253599,
    SPELL_HUNTER_SENTINELS_MARK                     = 1253601,
    SPELL_HUNTER_SERPENTINE_STRIKES                 = 468701,
    SPELL_HUNTER_SERPENTINE_STRIKES_ENERGIZE        = 1282710,
    SPELL_HUNTER_SHARPENED_FANGS                    = 1264775,
    SPELL_HUNTER_SHELLSHOCK                         = 1252931,
    SPELL_HUNTER_SHRAPNEL_BOMB                      = 1253172,
    SPELL_HUNTER_SHRAPNEL_BOMB_ENERGIZE             = 1292687,
    SPELL_HUNTER_SHRAPNEL_BOMB_PERIODIC             = 1253171,
    SPELL_HUNTER_SIC_EM                             = 1253137,
    SPELL_HUNTER_SIC_EM_DAMAGE                      = 1253138,
    SPELL_HUNTER_SLICKED_SHOES                      = 472719,
    SPELL_HUNTER_SMOKE_SCREEN                       = 430709,
    SPELL_HUNTER_SOUL_DRINKER                       = 469638,
    SPELL_HUNTER_SPIRIT_BOND                        = 263135,
    SPELL_HUNTER_SPIRIT_BOND_BUFF                   = 459722,
    SPELL_HUNTER_SPOTTERS_MARK                      = 466872,
    SPELL_HUNTER_SPOTTERS_MARK_RAPID_FIRE           = 1301098,
    SPELL_HUNTER_SPOTTING_EAGLE                     = 1219616,
    SPELL_HUNTER_STALK_AND_STRIKE                   = 1266069,
    SPELL_HUNTER_STAMPEDE                           = 472741,
    SPELL_HUNTER_STAMPEDE_BEAST_1                   = 201591,
    SPELL_HUNTER_STAMPEDE_BEAST_2                   = 201610,
    SPELL_HUNTER_STAMPEDE_BEAST_3                   = 234490,
    SPELL_HUNTER_STAMPEDE_DAMAGE                    = 201594,
    SPELL_HUNTER_STAMPEDE_PERIODIC                  = 1258344,
    SPELL_HUNTER_STAMPEDE_READY                     = 1258338,
    SPELL_HUNTER_STARGAZER                          = 1253751,
    SPELL_HUNTER_STARGAZER_BUFF                     = 1253750,
    SPELL_HUNTER_STEADY_SHOT                        = 56641,
    SPELL_HUNTER_STEADY_SHOT_FOCUS                  = 77443,
    SPELL_HUNTER_STOMP                              = 199530,
    SPELL_HUNTER_STOMP_DAMAGE                       = 201754,
    SPELL_HUNTER_STREAMLINE_BUFF                    = 342076,
    SPELL_HUNTER_STREAMLINE_TALENT                  = 260367,
    SPELL_HUNTER_STRIKE_AS_ONE                      = 1251717,
    SPELL_HUNTER_STRIKE_AS_ONE_DAMAGE               = 1251779,
    SPELL_HUNTER_SUMMON_FENRYR                      = 459735,
    SPELL_HUNTER_SUMMON_HATI                        = 459738,
    SPELL_HUNTER_SURGING_SHOTS_ACTION_BAR_GLOW      = 391561,
    SPELL_HUNTER_SURVIVAL_OF_THE_FITTEST            = 264735,
    SPELL_HUNTER_T29_2P_MARKSMANSHIP_DAMAGE         = 394371,
    SPELL_HUNTER_T38_2P_BEAST_MASTERY               = 1296631,
    SPELL_HUNTER_T38_4P_BEAST_MASTERY               = 1296632,
    SPELL_HUNTER_T38_4P_MARKSMANSHIP                = 1296634,
    SPELL_HUNTER_T38_4P_SURVIVAL                    = 1296635,
    SPELL_HUNTER_T9_4P_GREATNESS                    = 68130,
    SPELL_HUNTER_TACTICAL_RELOAD                    = 1301406,
    SPELL_HUNTER_TAKEDOWN                           = 1250646,
    SPELL_HUNTER_TAKEDOWN_DAMAGE                    = 1253859,
    SPELL_HUNTER_TAKEDOWN_ENERGIZE                  = 1258571,
    SPELL_HUNTER_TAKEDOWN_PET_DAMAGE                = 1253862,
    SPELL_HUNTER_TAKE_AIM                           = 1273132,
    SPELL_HUNTER_TAKE_AIM_MARK                      = 1273128,
    SPELL_HUNTER_TAR_TRAP_AREATRIGGER               = 187700,
    SPELL_HUNTER_TAR_TRAP_SLOW                      = 135299,
    SPELL_HUNTER_TENSILE_BOWSTRING                  = 471366,
    SPELL_HUNTER_THE_BELL_TOLLS                     = 467644,
    SPELL_HUNTER_THUNDERING_HOOVES                  = 459693,
    SPELL_HUNTER_TIP_OF_THE_SPEAR                   = 260285,
    SPELL_HUNTER_TIP_OF_THE_SPEAR_BOOMSTICK         = 471536,
    SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF              = 260286,
    SPELL_HUNTER_TIP_OF_THE_SPEAR_CHAKRAM           = 1280140,
    SPELL_HUNTER_TRAILBLAZER                        = 231390,
    SPELL_HUNTER_TRICK_SHOTS                        = 257622,
    SPELL_HUNTER_TRICK_SHOTS_TALENT                 = 257621,
    SPELL_HUNTER_TRUESHOT                           = 288613,
    SPELL_HUNTER_TWILIGHT_REQUIEM                   = 1264904,
    SPELL_HUNTER_TWILIGHT_REQUIEM_DAMAGE            = 1266096,
    SPELL_HUNTER_TWIN_FANGS                         = 1272139,
    SPELL_HUNTER_TWO_AGAINST_MANY                   = 1251718,
    SPELL_HUNTER_UMBRAL_REACH                       = 1235397,
    SPELL_HUNTER_UNNATURAL_CAUSES                   = 459527,
    SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF            = 459529,
    SPELL_HUNTER_UNSTABLE_TRIGGER                   = 473520,
    SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF              = 1301778,
    SPELL_HUNTER_URSINE_FURY                        = 472476,
    SPELL_HUNTER_VOLLEY                             = 260243,
    SPELL_HUNTER_VOLLEY_DAMAGE                      = 260247,
    SPELL_HUNTER_WAILING_ARROW_OVERRIDE             = 459808,
    SPELL_HUNTER_WAILING_DEAD                       = 1264290,
    SPELL_HUNTER_WALLOP                             = 1252738,
    SPELL_HUNTER_WALLOP_BUFF                        = 1252741,
    SPELL_HUNTER_WAR_ORDERS                         = 393933,
    SPELL_HUNTER_WILDERNESS_MEDICINE_DISPEL         = 384784,
    SPELL_HUNTER_WILDERNESS_MEDICINE_TALENT         = 343242,
    SPELL_HUNTER_WILDFIRE_BOMB                      = 259495,
    SPELL_HUNTER_WILDFIRE_BOMB_DAMAGE               = 265157,
    SPELL_HUNTER_WILDFIRE_BOMB_PERIODIC             = 269747,
    SPELL_HUNTER_WILDFIRE_IMBUEMENT_BUFF            = 1252947,
    SPELL_HUNTER_WILDFIRE_INFUSION                  = 460198,
    SPELL_HUNTER_WILDFIRE_SHELLS                    = 1261229,
    SPELL_HUNTER_WILDSPEAKER                        = 1232739,
    SPELL_HUNTER_WILD_THRASH                        = 1264359,
    SPELL_HUNTER_WILD_THRASH_DAMAGE                 = 1264355,
    SPELL_HUNTER_WITHERING_FIRE                     = 466990,
    SPELL_HUNTER_WITHERING_FIRE_BUFF                = 466991,
    SPELL_HUNTER_WITHERING_FIRE_DAMAGE              = 468037,
    SPELL_HUNTER_WYVERNS_CRY                        = 471881,
    SPELL_HUNTER_WYVERN_SUMMON                      = 1222271,
    SPELL_ROAR_OF_SACRIFICE_TRIGGERED               = 67481
};

enum HunterCreatures
{
    NPC_HUNTER_DIRE_BEAST                           = 62005,
    NPC_HUNTER_DIRE_BEAST_2                         = 110063,
    NPC_HUNTER_DARK_HOUND                           = 225190,
    NPC_HUNTER_FENRYR                               = 228224,
    NPC_HUNTER_HATI                                 = 228226,
    NPC_HUNTER_BEAR                                 = 234018,
    NPC_HUNTER_DARK_MINION                          = 255153
};

namespace Hunter
{
// The called pet and every other pet from the stable that fights along with it (Animal Companion, Nature's Ally)
static std::vector<Guardian*> GetStabledPets(Unit const* hunter, bool includeNaturesAlly = true)
{
    std::vector<Guardian*> pets;
    for (Unit* controlled : hunter->m_Controlled)
    {
        if (!controlled->IsHunterPet() || !controlled->IsGuardian() || !controlled->IsInWorld() || !controlled->IsAlive())
            continue;

        Guardian* pet = static_cast<Guardian*>(controlled);
        if (!includeNaturesAlly && !pet->IsPet() && !pet->IsAnimalCompanion())
            continue;

        // the called pet always goes first
        if (pet->IsPet())
            pets.insert(pets.begin(), pet);
        else
            pets.push_back(pet);
    }

    return pets;
}

static Guardian* GetCalledPet(Unit const* hunter)
{
    std::vector<Guardian*> pets = GetStabledPets(hunter, false);
    return !pets.empty() && pets.front()->IsPet() ? pets.front() : nullptr;
}

static std::vector<Unit*> GetSummons(Unit const* hunter, std::initializer_list<uint32> entries)
{
    std::vector<Unit*> summons;
    for (Unit* controlled : hunter->m_Controlled)
        if (std::ranges::find(entries, controlled->GetEntry()) != entries.end() && controlled->IsInWorld() && controlled->IsAlive())
            summons.push_back(controlled);

    return summons;
}

static constexpr std::initializer_list<uint32> DireBeasts =
{
    NPC_HUNTER_DIRE_BEAST, NPC_HUNTER_DIRE_BEAST_2, NPC_HUNTER_DARK_HOUND, NPC_HUNTER_FENRYR, NPC_HUNTER_HATI, NPC_HUNTER_BEAR
};

// Target of abilities that do not require one but are meant for whatever the hunter is fighting
static Unit* GetAttackTarget(Unit const* hunter)
{
    if (Player const* player = hunter->ToPlayer())
        if (Unit* selected = ObjectAccessor::GetUnit(*player, player->GetTarget()))
            if (selected->IsAlive() && player->IsValidAttackTarget(selected))
                return selected;

    if (Unit* victim = hunter->GetVictim())
        return victim;

    if (Guardian const* pet = GetCalledPet(hunter))
        return pet->GetVictim();

    return nullptr;
}

static ChrSpecialization GetSpecialization(Unit const* hunter)
{
    Player const* player = hunter->ToPlayer();
    return player ? player->GetPrimarySpecialization() : ChrSpecialization::None;
}

static void ExtendDuration(Aura* aura, Milliseconds duration)
{
    int32 newDuration = aura->GetDuration() + int32(duration.count());
    aura->SetMaxDuration(std::max(aura->GetMaxDuration(), newDuration));
    aura->SetDuration(newDuration);
}

template <typename Callback>
static void Schedule(Unit* hunter, Unit const* target, Milliseconds delay, Callback callback)
{
    hunter->m_Events.AddEventAtOffset([hunter, targetGuid = target->GetGUID(), callback = std::move(callback)]() mutable
    {
        if (Unit* delayedTarget = ObjectAccessor::GetUnit(*hunter, targetGuid))
            if (delayedTarget->IsAlive())
                callback(hunter, delayedTarget);
    }, delay);
}

static void TriggerDeathblow(Unit* hunter)
{
    hunter->CastSpell(hunter, SPELL_HUNTER_DEATHBLOW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

    for (uint32 spellId : { SPELL_HUNTER_KILL_SHOT, SPELL_HUNTER_BLACK_ARROW })
        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, hunter->GetMap()->GetDifficultyID()))
            hunter->GetSpellHistory()->ResetCharges(spellInfo->ChargeCategoryId);
}

// Replaces an ability with a follow up for a short time. These auras have one effect for each specialization's ability,
// the client only accepts the first effect that leads to the same follow up, so apply only the one that is needed
static void ReplaceAbility(Unit* hunter, uint32 overrideAuraId, uint32 abilityId)
{
    SpellInfo const* overrideAura = sSpellMgr->GetSpellInfo(overrideAuraId, hunter->GetMap()->GetDifficultyID());
    if (!overrideAura)
        return;

    for (SpellEffectInfo const& effect : overrideAura->GetEffects())
        if (effect.IsAura(SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS) && uint32(effect.MiscValue) == abilityId)
            hunter->AddAura(overrideAura, 1 << effect.EffectIndex, hunter);
}

static void TriggerHuntmastersCall(Unit* hunter)
{
    if (!hunter->HasAura(SPELL_HUNTER_HUNTMASTERS_CALL_TALENT))
        return;

    hunter->CastSpell(hunter, SPELL_HUNTER_HUNTMASTERS_CALL_COUNTER, TRIGGERED_FULL_MASK);

    Aura const* counter = hunter->GetAura(SPELL_HUNTER_HUNTMASTERS_CALL_COUNTER);
    if (!counter || counter->GetStackAmount() < counter->GetSpellInfo()->StackAmount)
        return;

    hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HUNTMASTERS_CALL_COUNTER);

    uint32 summonSpellId = roll_chance(50) ? SPELL_HUNTER_SUMMON_FENRYR : SPELL_HUNTER_SUMMON_HATI;
    hunter->RemoveAurasDueToSpell(summonSpellId);
    hunter->CastSpell(hunter, summonSpellId, TRIGGERED_FULL_MASK);
}

static void SummonDireBeast(Unit* hunter, Unit* target, bool forceDarkHound = false)
{
    uint32 summonSpellId = SPELL_HUNTER_DIRE_BEAST_SUMMON;
    if (AuraEffect const* corpsecaller = hunter->GetAuraEffect(SPELL_HUNTER_CORPSECALLER, EFFECT_0))
        if (roll_chance(corpsecaller->GetAmount()))
            summonSpellId = SPELL_HUNTER_DARK_HOUND_SUMMON;

    if (forceDarkHound)
        summonSpellId = SPELL_HUNTER_DARK_HOUND_SUMMON;

    hunter->CastSpell(target, summonSpellId, TRIGGERED_FULL_MASK);
    TriggerHuntmastersCall(hunter);
}

// Sends the pet at the target, for commands of its owner
static void ChargeTarget(Guardian* pet, Unit* target)
{
    static constexpr float ChargeSpeed = 42.0f;

    if (pet->IsAIEnabled() && pet->GetVictim() != target)
        pet->AI()->AttackStart(target);

    if (pet->IsWithinMeleeRange(target) || pet->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_CHARGING))
        return;

    PathGenerator path(pet);
    if (!path.CalculatePath(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ()) || path.GetPathType() & PATHFIND_NOPATH)
        return;

    path.ShortenPathUntilDist({ target->GetPositionX(), target->GetPositionY(), target->GetPositionZ() }, pet->GetCombatReach() + target->GetCombatReach());
    pet->GetMotionMaster()->MoveCharge(path, ChargeSpeed);
}

// Fires at most once per 500 milliseconds, no matter if the previous attempt attracted a beast or not
static bool IsDireBeastBleed(SpellInfo const* spellInfo)
{
    switch (spellInfo->Id)
    {
        case SPELL_HUNTER_BLOODSHED:
        case SPELL_HUNTER_RAVENOUS_LEAP:
        case SPELL_HUNTER_REND_FLESH:
            return false;
        default:
            break;
    }

    return spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL
        && spellInfo->GetAllEffectsMechanicMask() & (UI64LIT(1) << MECHANIC_BLEED);
}

static void ApplyBeastCleave(Unit* hunter)
{
    AuraEffect const* beastCleave = hunter->GetAuraEffect(SPELL_HUNTER_BEAST_CLEAVE_TALENT, EFFECT_1);
    if (!beastCleave)
        return;

    CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
    args.AddSpellMod(SPELLVALUE_DURATION, beastCleave->GetAmountAsInt());
    hunter->CastSpell(hunter, SPELL_HUNTER_BEAST_CLEAVE_PLAYER, args);

    for (Guardian* pet : GetStabledPets(hunter))
        pet->CastSpell(pet, SPELL_HUNTER_BEAST_CLEAVE_PET, args);
}

static void CastCleave(Unit* attacker, Unit* primaryTarget, uint32 spellId, float damage)
{
    if (damage < 1.0f)
        return;

    attacker->CastSpell(primaryTarget, spellId, CastSpellExtraArgsInit{
        .TriggerFlags = TRIGGERED_FULL_MASK,
        .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } },
        .CustomArg = primaryTarget->GetGUID()
    });
}

static void TriggerNaturesAlly(Unit* hunter)
{
    if (hunter->HasAura(SPELL_HUNTER_NATURES_ALLY_3))
        hunter->CastSpell(hunter, SPELL_HUNTER_NATURES_ALLY_3_BUFF, TRIGGERED_FULL_MASK);
}

static constexpr std::array<uint32, 3> HowlBeasts = { SPELL_HUNTER_HOWL_WYVERN, SPELL_HUNTER_HOWL_BOAR, SPELL_HUNTER_HOWL_BEAR };

static bool HasHowlOfThePackLeader(Unit const* hunter)
{
    return std::ranges::any_of(HowlBeasts, [&](uint32 spellId) { return hunter->HasAura(spellId); });
}

static void ReduceHowlCooldown(Unit* hunter, SpellEffIndex direSummonsEffect)
{
    AuraEffect const* direSummons = hunter->GetAuraEffect(SPELL_HUNTER_DIRE_SUMMONS, direSummonsEffect);
    if (!direSummons)
        return;

    if (Aura* cooldown = hunter->GetAura(SPELL_HUNTER_HOWL_COOLDOWN))
    {
        int32 newDuration = cooldown->GetDuration() - direSummons->GetAmountAsInt();
        if (newDuration > 0)
            cooldown->SetDuration(newDuration);
        else
            cooldown->Remove(AURA_REMOVE_BY_EXPIRE);
    }
}

static void ExtendWyvernsCry(Unit* hunter, SpellEffIndex extensionEffect, SpellEffIndex limitEffect);
static void GrantHowlOfThePackLeader(Unit* hunter);
static void ConsumeHowlOfThePackLeader(Unit* hunter, Unit* target);
}

struct HunterShotModifiers
{
    float DamagePct = 100.0f;                               // effectiveness of ricochets and Aspect of the Hydra
    bool ConsumesMarks = false;
    bool IsAdditional = false;                              // not the shot that was cast by player
};

namespace Hunter
{
static constexpr float TrickShotsRadius = 8.0f;

static HunterShotModifiers const* GetShotModifiers(Spell const* spell)
{
    return std::any_cast<HunterShotModifiers>(&spell->m_customArg);
}

// Spotter's Mark or its upgrade Sentinel's Mark
static bool HasMark(Unit const* hunter, Unit const* target)
{
    return target->HasAura(SPELL_HUNTER_SPOTTERS_MARK, hunter->GetGUID()) || target->HasAura(SPELL_HUNTER_SENTINELS_MARK, hunter->GetGUID());
}

static void ApplyMark(Unit* hunter, Unit* target)
{
    hunter->CastSpell(target, hunter->HasAura(SPELL_HUNTER_SENTINEL) ? SPELL_HUNTER_SENTINELS_MARK : SPELL_HUNTER_SPOTTERS_MARK, TRIGGERED_FULL_MASK);
    if (hunter->HasAura(SPELL_HUNTER_TAKE_AIM_MARK))
        hunter->CastSpell(target, SPELL_HUNTER_SPOTTERS_MARK_RAPID_FIRE, TRIGGERED_FULL_MASK);

    if (Aura const* moonsBlessing = hunter->GetAura(SPELL_HUNTER_MOONS_BLESSING))
    {
        if (GetSpecialization(hunter) == ChrSpecialization::HunterMarksmanship)
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_AIMED_SHOT, -Milliseconds(moonsBlessing->GetEffect(EFFECT_1)->GetAmountAsInt()));
        else
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_WILDFIRE_BOMB, -Milliseconds(moonsBlessing->GetEffect(EFFECT_2)->GetAmountAsInt()));
    }
}

static void RollMark(Unit* hunter, Unit* target)
{
    SpellEffectValue chance = 0;
    AuraEffect const* lunarCalling = nullptr;
    if (GetSpecialization(hunter) == ChrSpecialization::HunterMarksmanship)
    {
        AuraEffect const* spottingEagle = hunter->GetAuraEffect(SPELL_HUNTER_SPOTTING_EAGLE, EFFECT_0);
        if (!spottingEagle)
            return;

        chance = spottingEagle->GetAmount();
        if (AuraEffect const* moonsBlessing = hunter->GetAuraEffect(SPELL_HUNTER_MOONS_BLESSING, EFFECT_0))
            chance += sSpellMgr->AssertSpellInfo(moonsBlessing->GetId(), DIFFICULTY_NONE)->GetEffect(EFFECT_0).CalcValue();

        if (hunter->HasAura(SPELL_HUNTER_TRUESHOT))
        {
            if (AuraEffect const* featheredFrenzy = hunter->GetAuraEffect(SPELL_HUNTER_FEATHERED_FRENZY, EFFECT_0))
                AddPct(chance, featheredFrenzy->GetAmount());

            lunarCalling = hunter->GetAuraEffect(SPELL_HUNTER_LUNAR_CALLING, EFFECT_0);
        }
    }
    else
    {
        if (!hunter->HasAura(SPELL_HUNTER_SENTINEL))
            return;

        // includes the bonus of Moon's Blessing
        chance = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_SENTINEL, DIFFICULTY_NONE)->GetEffect(EFFECT_0).CalcValue(hunter);
        if (hunter->HasAura(SPELL_HUNTER_TAKEDOWN))
            lunarCalling = hunter->GetAuraEffect(SPELL_HUNTER_LUNAR_CALLING, EFFECT_1);
    }

    if (lunarCalling)
        chance += lunarCalling->GetAmount();

    if (roll_chance(chance))
        ApplyMark(hunter, target);
}

static void ConsumeMark(Unit* hunter, Unit* target)
{
    if (!HasMark(hunter, target))
        return;

    target->RemoveAurasDueToSpell(SPELL_HUNTER_SPOTTERS_MARK, hunter->GetGUID());
    target->RemoveAurasDueToSpell(SPELL_HUNTER_SENTINELS_MARK, hunter->GetGUID());

    if (AuraEffect const* dontLookBack = hunter->GetAuraEffect(SPELL_HUNTER_DONT_LOOK_BACK, EFFECT_0))
        hunter->CastSpell(hunter, SPELL_HUNTER_DONT_LOOK_BACK_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, SpellEffectValue(hunter->CountPctFromMaxHealth(int32(dontLookBack->GetAmount()))) } }
        });

    AuraEffect const* lunarStorm = hunter->GetAuraEffect(SPELL_HUNTER_LUNAR_STORM, EFFECT_0);
    if (!lunarStorm)
        return;

    // missiles land one after another
    constexpr Milliseconds missileInterval = 150ms;
    for (int32 i = 1; i <= lunarStorm->GetAmountAsInt(); ++i)
        Schedule(hunter, target, missileInterval * i, [](Unit* caster, Unit* stormTarget)
        {
            caster->CastSpell(stormTarget->GetPosition(), SPELL_HUNTER_LUNAR_STORM_DAMAGE, TRIGGERED_FULL_MASK);
        });
}

static void TriggerStargazer(Unit* hunter)
{
    if (hunter->HasAura(SPELL_HUNTER_STARGAZER))
        hunter->CastSpell(hunter, SPELL_HUNTER_STARGAZER_BUFF, TRIGGERED_FULL_MASK);
}

static void ConsumeTrickShots(Unit* hunter)
{
    // stays for as long as Volley is active
    if (!hunter->HasAura(SPELL_HUNTER_VOLLEY))
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_TRICK_SHOTS);
}

static std::vector<Unit*> GetEnemiesAround(Unit* hunter, Unit* target, float radius)
{
    std::vector<Unit*> targets;
    Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(target, hunter, radius);
    Trinity::UnitListSearcher searcher(target, targets, check);
    Cell::VisitAllObjects(target, searcher, radius + EXTRA_CELL_SEARCH_RADIUS);
    std::erase_if(targets, [&](Unit* unit)
    {
        return unit == target || !unit->IsAlive() || !hunter->IsValidAttackTarget(unit) || unit->HasBreakableByDamageCrowdControlAura()
            || !hunter->IsWithinLOSInMap(unit);
    });
    return targets;
}

static Unit* GetHydraTarget(Unit* hunter, Unit* target)
{
    std::vector<Unit*> targets = GetEnemiesAround(hunter, target, TrickShotsRadius);
    if (targets.empty())
        return nullptr;

    return *std::ranges::min_element(targets, {}, [&](Unit const* unit) { return unit->GetExactDistSq(target); });
}

// Every additional target of a single Aimed Shot or Rapid Fire projectile
static std::vector<std::pair<Unit*, HunterShotModifiers>> SelectShotTargets(Unit* hunter, Unit* target, SpellEffIndex ricochetTargetsEffect, SpellEffIndex ricochetDamageEffect)
{
    std::vector<std::pair<Unit*, HunterShotModifiers>> shots;
    auto addRicochets = [&](Unit* primary, float damagePct)
    {
        if (!hunter->HasAura(SPELL_HUNTER_TRICK_SHOTS))
            return;

        SpellInfo const* trickShots = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_TRICK_SHOTS_TALENT, hunter->GetMap()->GetDifficultyID());
        std::vector<Unit*> ricochets = GetEnemiesAround(hunter, primary, TrickShotsRadius);
        Trinity::Containers::RandomResize(ricochets, trickShots->GetEffect(ricochetTargetsEffect).CalcValueAsInt(hunter));
        for (Unit* ricochetTarget : ricochets)
            shots.push_back({ ricochetTarget, { .DamagePct = CalculatePct(damagePct, trickShots->GetEffect(ricochetDamageEffect).CalcValue(hunter)), .IsAdditional = true } });
    };

    addRicochets(target, 100.0f);

    if (hunter->HasAura(SPELL_HUNTER_ASPECT_OF_THE_HYDRA))
    {
        if (Unit* hydraTarget = GetHydraTarget(hunter, target))
        {
            float damagePct = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_ASPECT_OF_THE_HYDRA, hunter->GetMap()->GetDifficultyID())->GetEffect(EFFECT_0).CalcValue(hunter);
            shots.push_back({ hydraTarget, { .DamagePct = damagePct, .ConsumesMarks = true, .IsAdditional = true } });
            addRicochets(hydraTarget, damagePct);
        }
    }

    return shots;
}
}

namespace Hunter
{
static constexpr float LeapSpeed = 42.0f;

static void LeapTo(Unit* attacker, Unit* target)
{
    if (attacker->IsWithinMeleeRange(target) || attacker->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_CHARGING))
        return;

    PathGenerator path(attacker);
    if (!path.CalculatePath(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ()) || path.GetPathType() & PATHFIND_NOPATH)
        return;

    path.ShortenPathUntilDist({ target->GetPositionX(), target->GetPositionY(), target->GetPositionZ() }, attacker->GetCombatReach() + target->GetCombatReach());
    attacker->GetMotionMaster()->MoveCharge(path, LeapSpeed);
}

static void CastStrikeAsOne(Unit* hunter, Unit* target, float damagePct = 100.0f)
{
    if (!hunter->HasAura(SPELL_HUNTER_STRIKE_AS_ONE))
        return;

    if (Guardian* pet = GetCalledPet(hunter))
        pet->CastSpell(target, SPELL_HUNTER_STRIKE_AS_ONE_DAMAGE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = damagePct });
}

static bool ConsumeTipOfTheSpear(Unit* hunter, Unit* target, bool canApplyMark = true)
{
    if (!hunter->HasAura(SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF))
        return false;

    hunter->RemoveAuraFromStack(SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF);

    TriggerStargazer(hunter);
    if (canApplyMark)
        RollMark(hunter, target);

    // procs once for abilities that follow each other instantly
    if (!hunter->GetSpellHistory()->HasCooldown(SPELL_HUNTER_STRIKE_AS_ONE))
    {
        if (SpellInfo const* strikeAsOne = sSpellMgr->GetSpellInfo(SPELL_HUNTER_STRIKE_AS_ONE, DIFFICULTY_NONE))
            hunter->GetSpellHistory()->AddCooldown(SPELL_HUNTER_STRIKE_AS_ONE, 0, Milliseconds(strikeAsOne->ProcCooldown));
        CastStrikeAsOne(hunter, target);
    }

    return true;
}

static void GainTipOfTheSpear(Unit* hunter, int32 stacks)
{
    if (stacks > 0 && hunter->HasAura(SPELL_HUNTER_TIP_OF_THE_SPEAR))
        hunter->CastSpell(hunter, SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
        });
}

static void GainMongooseFury(Unit* hunter)
{
    hunter->CastSpell(hunter, SPELL_HUNTER_MONGOOSE_FURY, TRIGGERED_FULL_MASK);

    if (AuraEffect const* wallop = hunter->GetAuraEffect(SPELL_HUNTER_WALLOP, EFFECT_0))
        if (roll_chance(wallop->GetAmount()))
            hunter->CastSpell(hunter, SPELL_HUNTER_WALLOP_BUFF, TRIGGERED_FULL_MASK);
}
}

// 131894 - A Murder of Crows
class spell_hun_a_murder_of_crows : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_A_MURDER_OF_CROWS_DAMAGE,
            SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_1,
            SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_2,
            SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_3
        });
    }

    void HandleDummyTick(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();

        if (Unit* caster = GetCaster())
            caster->CastSpell(target, SPELL_HUNTER_A_MURDER_OF_CROWS_DAMAGE, true);

        target->CastSpell(target, SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_1, true);
        target->CastSpell(target, SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_2, true);
        target->CastSpell(target, SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_3, true);
        target->CastSpell(target, SPELL_HUNTER_A_MURDER_OF_CROWS_VISUAL_3, true); // not a mistake, it is intended to cast twice
    }

    void RemoveEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            if (Unit* caster = GetCaster())
                caster->GetSpellHistory()->ResetCooldown(GetId(), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_a_murder_of_crows::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        OnEffectRemove += AuraEffectRemoveFn(spell_hun_a_murder_of_crows::RemoveEffect, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 19434 - Aimed Shot
class spell_hun_aimed_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_BULLETSTORM,
            SPELL_HUNTER_DEATH_BRINGER,
            SPELL_HUNTER_TRICK_SHOTS,
            SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_MINION,
            SPELL_HUNTER_SPOTTERS_MARK,
            SPELL_HUNTER_SENTINELS_MARK
        }) && ValidateSpellEffect
        ({
            { SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP, EFFECT_0 },
            { SPELL_HUNTER_TRICK_SHOTS_TALENT, EFFECT_3 },
            { SPELL_HUNTER_ASPECT_OF_THE_HYDRA, EFFECT_0 }
        });
    }

    void HandleOnCast()
    {
        if (HunterShotModifiers const* modifiers = Hunter::GetShotModifiers(GetSpell()))
        {
            _modifiers = *modifiers;
            return;
        }

        // ricochets only consume marks if the primary target is marked
        if (Unit* target = GetExplTargetUnit())
        {
            _modifiers.ConsumesMarks = Hunter::HasMark(GetCaster(), target);
            _additionalShots = Hunter::SelectShotTargets(GetCaster(), target, EFFECT_0, EFFECT_3);
            for (auto& [_, modifiers] : _additionalShots)
                modifiers.ConsumesMarks = modifiers.ConsumesMarks || _modifiers.ConsumesMarks;
        }
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, _modifiers.DamagePct);
    }

    void HandleHit() const
    {
        if (_modifiers.ConsumesMarks)
            Hunter::ConsumeMark(GetCaster(), GetHitUnit());
    }

    void HandleAfterCast() const
    {
        if (_modifiers.IsAdditional)
            return;

        Unit* hunter = GetCaster();

        // consumed charges must not affect additional shots, their damage bonuses must
        for (auto const& [target, modifiers] : _additionalShots)
            hunter->CastSpell(target, GetSpellInfo()->Id, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK, .CustomArg = modifiers });

        Hunter::ConsumeTrickShots(hunter);
        hunter->RemoveAuraFromStack(SPELL_HUNTER_BULLETSTORM);

        if (hunter->HasAura(SPELL_HUNTER_DEATH_BRINGER))
        {
            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_DEATH_BRINGER);
            Hunter::TriggerDeathblow(hunter);
        }
        else if (hunter->HasAura(SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP))
        {
            // includes the bonus of Soul Drinker
            if (roll_chance(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP, GetCastDifficulty())->GetEffect(EFFECT_0).CalcValue(hunter)))
                hunter->CastSpell(hunter, SPELL_HUNTER_DEATH_BRINGER, TRIGGERED_FULL_MASK);
        }

        if (hunter->HasAura(SPELL_HUNTER_PACT_OF_THE_HOLLOW))
            for (Unit* darkMinion : Hunter::GetSummons(hunter, { NPC_HUNTER_DARK_MINION }))
                darkMinion->CastSpell(GetExplTargetUnit(), SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_MINION, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_aimed_shot::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_hun_aimed_shot::CalculateDamage);
        AfterHit += SpellHitFn(spell_hun_aimed_shot::HandleHit);
        AfterCast += SpellCastFn(spell_hun_aimed_shot::HandleAfterCast);
    }

    HunterShotModifiers _modifiers;
    std::vector<std::pair<Unit*, HunterShotModifiers>> _additionalShots;
};

// 186257 - Aspect of the Cheetah
class spell_hun_aspect_cheetah : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_ASPECT_CHEETAH_SLOW
        });
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_ASPECT_CHEETAH_SLOW, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_aspect_cheetah::HandleOnRemove, EFFECT_0, SPELL_AURA_MOD_INCREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1219162 - Aspect of the Fox (attached to 186257 - Aspect of the Cheetah)
class spell_hun_aspect_of_the_fox : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_ASPECT_OF_THE_FOX })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && spellInfo->GetEffect(EFFECT_2).IsAura(SPELL_AURA_CAST_WHILE_WALKING);
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_HUNTER_ASPECT_OF_THE_FOX);
    }

    static void HandleCastWhileWalking(SpellScript const&, WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_hun_aspect_of_the_fox::HandleCastWhileWalking, EFFECT_2, TARGET_UNIT_CASTER);
    }
};

// 186265 - Aspect of the Turtle
class spell_hun_aspect_of_the_turtle : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_ASPECT_OF_THE_TURTLE_PACIFY_AURA });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_ASPECT_OF_THE_TURTLE_PACIFY_AURA, true);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_ASPECT_OF_THE_TURTLE_PACIFY_AURA);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_aspect_of_the_turtle::OnApply, EFFECT_0, SPELL_AURA_MOD_ATTACKER_MELEE_HIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_aspect_of_the_turtle::OnRemove, EFFECT_0, SPELL_AURA_MOD_ATTACKER_MELEE_HIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 217200 - Barbed Shot
class spell_hun_barbed_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_BARBED_SHOT_ENERGIZE,
            SPELL_HUNTER_PACK_TACTICS_ENERGIZE,
            SPELL_HUNTER_STOMP_DAMAGE,
            SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY
        }) && ValidateSpellEffect
        ({
            { SPELL_HUNTER_BRUTAL_COMPANION, EFFECT_1 },
            { SPELL_HUNTER_WAR_ORDERS, EFFECT_2 },
            { SPELL_HUNTER_SOUL_DRINKER, EFFECT_1 },
            { SPELL_HUNTER_T38_2P_BEAST_MASTERY, EFFECT_0 }
        });
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        hunter->CastSpell(hunter, SPELL_HUNTER_BARBED_SHOT_ENERGIZE, TRIGGERED_FULL_MASK);

        if (hunter->HasAura(SPELL_HUNTER_PACK_TACTICS))
            hunter->CastSpell(hunter, SPELL_HUNTER_PACK_TACTICS_ENERGIZE, TRIGGERED_FULL_MASK);

        Hunter::TriggerNaturesAlly(hunter);

        if (AuraEffect const* warOrders = hunter->GetAuraEffect(SPELL_HUNTER_WAR_ORDERS, EFFECT_2))
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY, -Milliseconds(warOrders->GetAmountAsInt()));

        if (AuraEffect const* soulDrinker = hunter->GetAuraEffect(SPELL_HUNTER_SOUL_DRINKER, EFFECT_1))
            if (roll_chance(soulDrinker->GetAmount()))
                Hunter::TriggerDeathblow(hunter);

        if (AuraEffect const* brutalCompanion = hunter->GetAuraEffect(SPELL_HUNTER_BRUTAL_COMPANION, EFFECT_0))
            if (roll_chance(brutalCompanion->GetAmount()))
                TriggerBasicAttack();

        AuraEffect const* setBonus = hunter->GetAuraEffect(SPELL_HUNTER_T38_2P_BEAST_MASTERY, EFFECT_0);
        for (Guardian* pet : Hunter::GetStabledPets(hunter))
        {
            if (hunter->HasAura(SPELL_HUNTER_STOMP))
                pet->CastSpell(pet, SPELL_HUNTER_STOMP_DAMAGE, TRIGGERED_FULL_MASK);

            if (setBonus)
                pet->CastSpell(pet, SPELL_HUNTER_STOMP_DAMAGE, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_FULL_MASK,
                    .CustomArg = float(setBonus->GetAmount())
                });
        }
    }

    void TriggerBasicAttack() const
    {
        Unit* target = GetExplTargetUnit();
        Guardian* pet = Hunter::GetCalledPet(GetCaster());
        if (!pet || !target)
            return;

        for (uint32 basicAttackId : { SPELL_HUNTER_PET_CLAW, SPELL_HUNTER_PET_BITE, SPELL_HUNTER_PET_SMACK })
        {
            if (!pet->HasSpell(basicAttackId))
                continue;

            pet->CastSpell(target, basicAttackId, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .CustomArg = GetCaster()->GetAuraEffect(SPELL_HUNTER_BRUTAL_COMPANION, EFFECT_1)->GetAmountAsInt()
            });
            break;
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_barbed_shot::HandleAfterCast);
    }
};

// 217200 - Barbed Shot
class spell_hun_barbed_shot_periodic : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_MASTER_HANDLER, SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (Unit* hunter = GetCaster())
            if (AuraEffect const* masterHandler = hunter->GetAuraEffect(SPELL_HUNTER_MASTER_HANDLER, EFFECT_0))
                hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY, -Milliseconds(masterHandler->GetAmountAsInt()));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_barbed_shot_periodic::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 16827 - Claw
// 17253 - Bite
// 49966 - Smack
class spell_hun_basic_attack : public SpellScript
{
    static constexpr int32 WildHuntFocus = 50;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_PET_WILD_HUNT, EFFECT_1 } });
    }

    void HandleBeforeCast()
    {
        // attacks commanded by Brutal Companion are free and ignore stored Focus
        if (std::any_cast<int32>(&GetSpell()->m_customArg))
            return;

        // regular cost is already covered by power requirements of the spell
        _wildHunt = GetCaster()->GetPower(POWER_FOCUS) > WildHuntFocus;
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (int32 const* bonusPct = std::any_cast<int32>(&GetSpell()->m_customArg))
            AddPct(pctMod, *bonusPct);
        else if (_wildHunt)
            AddPct(pctMod, sSpellMgr->AssertSpellInfo(SPELL_HUNTER_PET_WILD_HUNT, GetCastDifficulty())->GetEffect(EFFECT_0).CalcValue(GetCaster()));
    }

    void HandleAfterCast() const
    {
        if (!_wildHunt)
            return;

        SpellEffectValue additionalCostPct = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_PET_WILD_HUNT, GetCastDifficulty())->GetEffect(EFFECT_1).CalcValue(GetCaster());
        for (SpellPowerCost const& cost : GetSpell()->GetPowerCost())
            if (cost.Power == POWER_FOCUS)
                GetCaster()->ModifyPower(POWER_FOCUS, -int32(CalculatePct(cost.Amount, additionalCostPct)));
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_hun_basic_attack::HandleBeforeCast);
        CalcDamage += SpellCalcDamageFn(spell_hun_basic_attack::CalculateDamage);
        AfterCast += SpellCastFn(spell_hun_basic_attack::HandleAfterCast);
    }

    bool _wildHunt = false;
};

// 118455 - Beast Cleave
class spell_hun_beast_cleave : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BEAST_CLEAVE_DAMAGE })
            && ValidateSpellEffect({ { SPELL_HUNTER_BEAST_CLEAVE_TALENT, EFFECT_0 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        if (!eventInfo.GetDamageInfo() || !eventInfo.GetDamageInfo()->GetDamage())
            return false;

        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!spellInfo)
            return true;

        switch (spellInfo->Id)
        {
            case SPELL_HUNTER_PET_CLAW:
            case SPELL_HUNTER_PET_BITE:
            case SPELL_HUNTER_PET_SMACK:
            case SPELL_HUNTER_BESTIAL_WRATH_DAMAGE:
                return true;
            default:
                return false;
        }
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();

        Unit* pet = GetTarget();
        SpellEffectValue damagePct = 100;
        if (Unit const* hunter = pet->GetOwner())
            if (AuraEffect const* beastCleave = hunter->GetAuraEffect(SPELL_HUNTER_BEAST_CLEAVE_TALENT, EFFECT_0))
                damagePct = beastCleave->GetAmount();

        Hunter::CastCleave(pet, eventInfo.GetActionTarget(), SPELL_HUNTER_BEAST_CLEAVE_DAMAGE, CalculatePct(float(eventInfo.GetDamageInfo()->GetDamage()), damagePct));
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_beast_cleave::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_beast_cleave::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 118459 - Beast Cleave
// 389448 - Kill Cleave
// 1299409 - Cobra Cleave
class spell_hun_beast_cleave_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        // only hits enemies next to the one that was attacked
        if (ObjectGuid const* primaryTarget = std::any_cast<ObjectGuid>(&GetSpell()->m_customArg))
            targets.remove_if([&](WorldObject const* target) { return target->GetGUID() == *primaryTarget; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_beast_cleave_damage::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 19574 - Bestial Wrath
class spell_hun_bestial_wrath : public SpellScript
{
    // the pet summoned by Nature's Ally needs a moment to arrive
    static constexpr Milliseconds NaturesAllyBuffDelay = 450ms;
    static constexpr Milliseconds NaturesAllyDamageDelay = 1500ms;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_BESTIAL_WRATH_DAMAGE,
            SPELL_HUNTER_BESTIAL_WRATH_PET,
            SPELL_HUNTER_BESTIAL_WRATH_NATURES_ALLY,
            SPELL_HUNTER_BESTIAL_WRATH_DIRE_BEAST,
            SPELL_HUNTER_BLOODSHED,
            SPELL_HUNTER_BLOODY_FRENZY_BUFF,
            SPELL_HUNTER_NATURES_ALLY_SUMMON,
            SPELL_HUNTER_STOMP_DAMAGE,
            SPELL_HUNTER_STAMPEDE_READY,
            SPELL_HUNTER_WITHERING_FIRE_BUFF,
            SPELL_HUNTER_WAILING_ARROW_OVERRIDE,
            SPELL_HUNTER_BARBED_SHOT
        }) && ValidateSpellEffect({ { SPELL_HUNTER_THUNDERING_HOOVES, EFFECT_0 }, { SPELL_HUNTER_SCENT_OF_BLOOD, EFFECT_0 } });
    }

    SpellCastResult CheckPet() const
    {
        return Hunter::GetCalledPet(GetCaster()) ? SPELL_CAST_OK : SPELL_FAILED_NO_PET;
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        Unit* target = Hunter::GetAttackTarget(hunter);

        if (hunter->HasAura(SPELL_HUNTER_NATURES_ALLY_1))
            hunter->CastSpell(hunter, SPELL_HUNTER_NATURES_ALLY_SUMMON, TRIGGERED_FULL_MASK);

        for (Guardian* pet : Hunter::GetStabledPets(hunter))
        {
            bool isNaturesAlly = !pet->IsPet() && !pet->IsAnimalCompanion();
            if (!isNaturesAlly)
            {
                // the hit does not benefit from the damage bonus
                if (target)
                    pet->CastSpell(target, SPELL_HUNTER_BESTIAL_WRATH_DAMAGE, TRIGGERED_FULL_MASK);

                pet->CastSpell(pet, SPELL_HUNTER_BESTIAL_WRATH_PET, TRIGGERED_FULL_MASK);

                if (AuraEffect const* thunderingHooves = hunter->GetAuraEffect(SPELL_HUNTER_THUNDERING_HOOVES, EFFECT_0))
                    pet->CastSpell(pet, SPELL_HUNTER_STOMP_DAMAGE, CastSpellExtraArgsInit{
                        .TriggerFlags = TRIGGERED_FULL_MASK,
                        .CustomArg = float(thunderingHooves->GetAmount())
                    });
            }
            else
            {
                pet->m_Events.AddEventAtOffset([pet]
                {
                    pet->CastSpell(pet, SPELL_HUNTER_BESTIAL_WRATH_NATURES_ALLY, TRIGGERED_FULL_MASK);
                }, NaturesAllyBuffDelay);

                if (target)
                    Hunter::Schedule(pet, target, NaturesAllyDamageDelay, [](Unit* attacker, Unit* victim)
                    {
                        attacker->CastSpell(victim, SPELL_HUNTER_BESTIAL_WRATH_DAMAGE, TRIGGERED_FULL_MASK);
                    });
            }

            if (target && hunter->HasAura(SPELL_HUNTER_BLOODSHED_TALENT))
                pet->CastSpell(target, SPELL_HUNTER_BLOODSHED, TRIGGERED_FULL_MASK);
        }

        if (hunter->HasAura(SPELL_HUNTER_WILDSPEAKER))
            for (Unit* direBeast : Hunter::GetSummons(hunter, Hunter::DireBeasts))
                direBeast->CastSpell(direBeast, SPELL_HUNTER_BESTIAL_WRATH_DIRE_BEAST, TRIGGERED_FULL_MASK);

        if (AuraEffect const* scentOfBlood = hunter->GetAuraEffect(SPELL_HUNTER_SCENT_OF_BLOOD, EFFECT_0))
            for (int32 i = 0; i < scentOfBlood->GetAmountAsInt(); ++i)
                hunter->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_BARBED_SHOT, GetCastDifficulty())->ChargeCategoryId);

        if (hunter->HasAura(SPELL_HUNTER_BLOODY_FRENZY))
            hunter->CastSpell(hunter, SPELL_HUNTER_BLOODY_FRENZY_BUFF, TRIGGERED_FULL_MASK);

        if (hunter->HasAura(SPELL_HUNTER_WITHERING_FIRE))
        {
            hunter->CastSpell(hunter, SPELL_HUNTER_WITHERING_FIRE_BUFF, TRIGGERED_FULL_MASK);
            Hunter::TriggerDeathblow(hunter);
        }

        if (hunter->HasAura(SPELL_HUNTER_WAILING_DEAD))
        {
            Hunter::ReplaceAbility(hunter, SPELL_HUNTER_WAILING_ARROW_OVERRIDE, SPELL_HUNTER_BESTIAL_WRATH);
            if (target)
                Hunter::SummonDireBeast(hunter, target, true);
        }

        if (hunter->HasAura(SPELL_HUNTER_STAMPEDE))
        {
            hunter->CastSpell(hunter, SPELL_HUNTER_STAMPEDE_READY, TRIGGERED_FULL_MASK);
            Hunter::GrantHowlOfThePackLeader(hunter);
        }
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_bestial_wrath::CheckPet);
        AfterCast += SpellCastFn(spell_hun_bestial_wrath::HandleAfterCast);
    }
};

// 109248 - Binding Shot
class spell_hun_binding_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BINDING_SHOT_VISUAL_ARROW });
    }

    void HandleCast()
    {
        GetCaster()->CastSpell(GetExplTargetDest()->GetPosition(), SPELL_HUNTER_BINDING_SHOT_VISUAL_ARROW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_binding_shot::HandleCast);
    }
};

// 109248 - Binding Shot
// Id - 1524
struct at_hun_binding_shot : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        _scheduler.Schedule(1s, [this](TaskContext& task)
        {
            for (ObjectGuid const& guid : at->GetInsideUnits())
            {
                Unit* unit = ObjectAccessor::GetUnit(*at, guid);
                if (!unit || !unit->HasAura(SPELL_HUNTER_BINDING_SHOT_MARKER))
                    continue;

                unit->CastSpell(at->GetPosition(), SPELL_HUNTER_BINDING_SHOT_VISUAL, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            }

            task.Repeat(1s);
        });
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit) && !unit->HasAura(SPELL_HUNTER_BINDING_SHOT_IMMUNE, caster->GetGUID()))
            {
                caster->CastSpell(unit, SPELL_HUNTER_BINDING_SHOT_MARKER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                unit->CastSpell(at->GetPosition(), SPELL_HUNTER_BINDING_SHOT_VISUAL, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            }
        }
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(SPELL_HUNTER_BINDING_SHOT_MARKER, at->GetCasterGuid());

        if (at->IsRemoved())
            return;

        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit) && !unit->HasAura(SPELL_HUNTER_BINDING_SHOT_IMMUNE, caster->GetGUID()))
            {
                caster->CastSpell(unit, SPELL_HUNTER_BINDING_SHOT_STUN, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                caster->CastSpell(unit, SPELL_HUNTER_BINDING_SHOT_IMMUNE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

                if (caster->HasAura(SPELL_HUNTER_HORSEHAIR_TETHER_TALENT))
                    unit->CastSpell(at->GetPosition(), SPELL_HUNTER_HORSEHAIR_TETHER_GRIP, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            }
        }
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 466930 - Black Arrow
class spell_hun_black_arrow : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_black_arrow::HandleHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 466930 - Black Arrow
class spell_hun_black_arrow_cast : public SpellScript
{
    // time between arrows of Withering Fire
    static constexpr Milliseconds WitheringFireInterval = 200ms;
    static constexpr float WitheringFireRange = 40.0f;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_DEATHBLOW,
            SPELL_HUNTER_DEATH_BRINGER,
            SPELL_HUNTER_WITHERING_FIRE_BUFF,
            SPELL_HUNTER_WITHERING_FIRE_DAMAGE,
            SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE
        }) && ValidateSpellEffect({ { SPELL_HUNTER_EBON_BOWSTRING, EFFECT_0 }, { SPELL_HUNTER_WITHERING_FIRE, EFFECT_2 } });
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_DEATHBLOW);

        if (hunter->HasAura(SPELL_HUNTER_WITHERING_FIRE_BUFF))
            FireAdditionalArrows();

        Hunter::TriggerNaturesAlly(hunter);

        if (AuraEffect const* ebonBowstring = hunter->GetAuraEffect(SPELL_HUNTER_EBON_BOWSTRING, EFFECT_0))
        {
            if (roll_chance(ebonBowstring->GetAmount()))
            {
                if (hunter->HasAura(SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP))
                    hunter->CastSpell(hunter, SPELL_HUNTER_DEATH_BRINGER, TRIGGERED_FULL_MASK);
                else
                    Hunter::TriggerDeathblow(hunter);
            }
        }
    }

    void FireAdditionalArrows() const
    {
        Unit* hunter = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        // targets that are not affected by Black Arrow yet go first
        std::vector<Unit*> targets = { target };
        for (auto const& [guid, combatRef] : hunter->GetCombatManager().GetPvECombatRefs())
        {
            Unit* enemy = combatRef->GetOther(hunter);
            if (enemy != target && enemy->IsAlive() && !enemy->HasAura(SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE, hunter->GetGUID())
                && hunter->IsWithinCombatRange(enemy, WitheringFireRange) && hunter->IsValidAttackTarget(enemy) && hunter->IsWithinLOSInMap(enemy))
                targets.push_back(enemy);
        }

        int32 arrows = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_WITHERING_FIRE, GetCastDifficulty())->GetEffect(EFFECT_2).CalcValueAsInt(hunter);
        for (int32 i = 1; i <= arrows; ++i)
            Hunter::Schedule(hunter, targets[(i + 1) % targets.size()], WitheringFireInterval * i, [](Unit* caster, Unit* arrowTarget)
            {
                caster->CastSpell(arrowTarget, SPELL_HUNTER_WITHERING_FIRE_DAMAGE, TRIGGERED_FULL_MASK);
            });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_black_arrow_cast::HandleAfterCast);
    }
};

// 467749 - Bleak Arrows
class spell_hun_bleak_arrows : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_HUNTER_AUTO_SHOT, spellInfo->GetEffect(EFFECT_0).TriggerSpell });
    }

    bool Load() override
    {
        return GetUnitOwner()->IsPlayer();
    }

    void ReplaceAutoShot(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Player* target = GetUnitOwner()->ToPlayer();
        target->RemoveSpell(SPELL_HUNTER_AUTO_SHOT, false, false, true);
        target->LearnSpell(aurEff->GetSpellEffectInfo().TriggerSpell, true, 0, true);
        target->AddOverrideSpell(SPELL_HUNTER_AUTO_SHOT, aurEff->GetSpellEffectInfo().TriggerSpell); // this is a hack to work around auto shot being relearned on level change
    }

    void RestoreAutoShot(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Player* target = GetUnitOwner()->ToPlayer();
        target->RemoveOverrideSpell(SPELL_HUNTER_AUTO_SHOT, aurEff->GetSpellEffectInfo().TriggerSpell);
        target->RemoveSpell(aurEff->GetSpellEffectInfo().TriggerSpell, false, false, true);
        target->LearnSpell(SPELL_HUNTER_AUTO_SHOT, true, 0, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_bleak_arrows::ReplaceAutoShot, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_bleak_arrows::RestoreAutoShot, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 467911 - Bleak Powder
class spell_hun_bleak_powder : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BLEAK_POWDER_AREATRIGGER });
    }

    void HandleProc(ProcEventInfo const& eventInfo)
    {
        _targetGUID = eventInfo.GetActionTarget()->GetGUID();
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_BLEAK_POWDER_AREATRIGGER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_bleak_powder::HandleProc);
    }

    ObjectGuid _targetGUID;

public:
    // the enemy that was struck by Black Arrow, it is not damaged by the powder
    ObjectGuid const& GetPrimaryTargetGUID() const { return _targetGUID; }
};

// 467912 - Bleak Powder
struct at_hun_bleak_powder : public AreaTriggerAI
{
    // damage is dealt once all enemies inside are known
    static constexpr Milliseconds ExplosionDelay = 100ms;

    using AreaTriggerAI::AreaTriggerAI;

    void OnInitialize() override
    {
        _scheduler.Schedule(ExplosionDelay, [this](TaskContext const& /*task*/) { Explode(); });
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    void Explode() const
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        Aura const* bleakPowder = caster->GetAura(SPELL_HUNTER_BLEAK_POWDER);
        if (!bleakPowder)
            return;

        ObjectGuid primaryTarget;
        if (spell_hun_bleak_powder const* script = bleakPowder->GetScript<spell_hun_bleak_powder>())
            primaryTarget = script->GetPrimaryTargetGUID();

        std::vector<Unit*> targets;
        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (guid != primaryTarget)
                if (Unit* unit = ObjectAccessor::GetUnit(*caster, guid))
                    if (unit->IsAlive() && caster->IsValidAttackTarget(unit))
                        targets.push_back(unit);

        if (targets.empty())
            return;

        bool isMarksmanship = Hunter::GetSpecialization(caster) == ChrSpecialization::HunterMarksmanship;
        uint32 damageSpellId = isMarksmanship ? SPELL_HUNTER_BLEAK_POWDER_DAMAGE_MARKSMANSHIP : SPELL_HUNTER_BLEAK_POWDER_DAMAGE_BEAST_MASTERY;

        // damage is reduced beyond 8 targets
        float softCap = bleakPowder->GetEffect(EFFECT_1)->GetAmount();
        float effectiveness = targets.size() > softCap ? std::sqrt(softCap / targets.size()) : 1.0f;

        AuraEffect const* umbralReach = caster->GetAuraEffect(SPELL_HUNTER_UMBRAL_REACH, EFFECT_1);
        for (Unit* target : targets)
        {
            caster->CastSpell(target, damageSpellId, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .CustomArg = effectiveness
            });

            if (umbralReach)
                caster->CastSpell(target, SPELL_HUNTER_BLACK_ARROW_PERIODIC_DAMAGE, TRIGGERED_FULL_MASK);
        }

        if (umbralReach && targets.size() >= umbralReach->GetAmountAsInt())
        {
            if (!isMarksmanship)
                Hunter::ApplyBeastCleave(caster);
            else if (caster->HasAura(SPELL_HUNTER_TRICK_SHOTS_TALENT))
                caster->CastSpell(caster, SPELL_HUNTER_TRICK_SHOTS, TRIGGERED_FULL_MASK);
        }
    }

private:
    TaskScheduler _scheduler;
};

// 467912 - Bleak Powder
class spell_hun_bleak_powder_areatrigger_summon : public SpellScript
{
    void UpdateOrientation(SpellDestination& target) const
    {
        Position pos = target._position;
        pos.SetOrientation(GetCaster()->GetAbsoluteAngle(pos));
        target.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_hun_bleak_powder_areatrigger_summon::UpdateOrientation, EFFECT_0, TARGET_DEST_TARGET_ENEMY);
    }
};

// 467914 - Bleak Powder (Marksmanship)
// 472084 - Bleak Powder (Beast Mastery)
class spell_hun_bleak_powder_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (float const* effectiveness = std::any_cast<float>(&GetSpell()->m_customArg))
            pctMod *= *effectiveness;
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_bleak_powder_damage::CalculateDamage);
    }
};

// 1319011 - Blood Fletching
class spell_hun_blood_fletching : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BLOOD_FLETCHING_DEBUFF, SPELL_HUNTER_BLOOD_FLETCHING_DAMAGE, SPELL_HUNTER_MASTER_MARKSMAN_TALENT });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetDamageInfo() && (!eventInfo.GetSpellInfo() || eventInfo.GetSpellInfo()->Id != SPELL_HUNTER_BLOOD_FLETCHING_DAMAGE);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* hunter = GetTarget();
        Unit* target = eventInfo.GetActionTarget();

        if (target->HasAura(SPELL_HUNTER_BLOOD_FLETCHING_DEBUFF, hunter->GetGUID()))
            hunter->CastSpell(target, SPELL_HUNTER_BLOOD_FLETCHING_DAMAGE, TRIGGERED_FULL_MASK);

        if (eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_HUNTER_AIMED_SHOT && eventInfo.GetHitMask() & PROC_HIT_CRITICAL)
        {
            // Master Marksman takes care of the increased bleed if it is known
            if (!hunter->HasAura(SPELL_HUNTER_MASTER_MARKSMAN_TALENT))
                CastMasterMarksman(hunter, target, eventInfo.GetDamageInfo(), aurEff->GetAmount());

            hunter->CastSpell(target, SPELL_HUNTER_BLOOD_FLETCHING_DEBUFF, TRIGGERED_FULL_MASK);
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_blood_fletching::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_blood_fletching::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

public:
    static void CastMasterMarksman(Unit* hunter, Unit* target, DamageInfo const* damageInfo, SpellEffectValue damagePct)
    {
        uint32 ticks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_MASTER_MARKSMAN, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
        hunter->CastSpell(target, SPELL_HUNTER_MASTER_MARKSMAN, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, CalculatePct(SpellEffectValue(damageInfo->GetDamage()), damagePct) / ticks } }
        });
    }
};

// 1253138 - Sic 'Em
// 1253171 - Wildfire Bomb (Shrapnel Bomb)
// 471999 - Rend Flesh
class spell_hun_bloodseeker : public AuraScript
{
    static constexpr std::array<uint32, 3> Bleeds = { SPELL_HUNTER_SIC_EM_DAMAGE, SPELL_HUNTER_SHRAPNEL_BOMB_PERIODIC, SPELL_HUNTER_REND_FLESH };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BLOODSEEKER, SPELL_HUNTER_BLOODSEEKER_BUFF });
    }

    static Unit* GetHunter(Unit* caster)
    {
        if (!caster)
            return nullptr;

        Unit* hunter = caster->GetCharmerOrOwnerOrSelf();
        return hunter->HasAura(SPELL_HUNTER_BLOODSEEKER) ? hunter : nullptr;
    }

    bool HasOtherBleed(Unit const* hunter) const
    {
        return std::ranges::any_of(GetTarget()->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE), [&](AuraEffect const* bleed)
        {
            if (bleed->GetBase() == GetAura() || std::ranges::find(Bleeds, bleed->GetId()) == Bleeds.end())
                return false;

            Unit const* caster = bleed->GetCaster();
            return caster && caster->GetCharmerOrOwnerOrSelf() == hunter;
        });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* hunter = GetHunter(GetCaster());
        if (!hunter || HasOtherBleed(hunter))
            return;

        hunter->CastSpell(hunter, SPELL_HUNTER_BLOODSEEKER_BUFF, TRIGGERED_FULL_MASK);
        if (Guardian* pet = Hunter::GetCalledPet(hunter))
            pet->CastSpell(pet, SPELL_HUNTER_BLOODSEEKER_BUFF, TRIGGERED_FULL_MASK);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* hunter = GetHunter(GetCaster());
        if (!hunter || HasOtherBleed(hunter))
            return;

        hunter->RemoveAuraFromStack(SPELL_HUNTER_BLOODSEEKER_BUFF);
        if (Guardian* pet = Hunter::GetCalledPet(hunter))
            pet->RemoveAuraFromStack(SPELL_HUNTER_BLOODSEEKER_BUFF);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_bloodseeker::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_bloodseeker::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 321538 - Bloodshed
class spell_hun_bloodshed : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF, EFFECT_0 } });
    }

    void CalculateDamage(AuraEffect const* /*aurEff*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        // benefits from Unnatural Causes even though it is not a part of its spell mask
        Unit const* pet = GetCaster();
        if (Unit const* hunter = pet ? pet->GetOwner() : nullptr)
            if (AuraEffect const* unnaturalCauses = victim->GetAuraEffect(SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF, EFFECT_0, hunter->GetGUID()))
                AddPct(pctMod, unnaturalCauses->GetAmount());
    }

    void Register() override
    {
        DoEffectCalcDamageAndHealing += AuraEffectCalcDamageFn(spell_hun_bloodshed::CalculateDamage, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 471936 - Boar Charge
// 471938 - Boar Charge
class spell_hun_boar_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_HOGSTRIDER, SPELL_HUNTER_HOGSTRIDER_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_HOGSTRIDER);
    }

    void HandleHit() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_HOGSTRIDER_BUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_boar_charge::HandleHit);
    }
};

// 1261193 - Boomstick
class spell_hun_boomstick : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_TIP_OF_THE_SPEAR_BOOMSTICK, SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF });
    }

    void HandleOnCast() const
    {
        Unit* hunter = GetCaster();
        Unit* target = Hunter::GetAttackTarget(hunter);
        if (Hunter::ConsumeTipOfTheSpear(hunter, target ? target : hunter, target != nullptr))
            hunter->CastSpell(hunter, SPELL_HUNTER_TIP_OF_THE_SPEAR_BOOMSTICK, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_boomstick::HandleOnCast);
    }
};

// 1261193 - Boomstick
class spell_hun_boomstick_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_TIP_OF_THE_SPEAR_BOOMSTICK, SPELL_HUNTER_HOGSTRIDER_BUFF });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_TIP_OF_THE_SPEAR_BOOMSTICK);
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_HOGSTRIDER_BUFF);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_boomstick_aura::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1261215 - Boomstick
class spell_hun_boomstick_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_MONGOOSE_FURY, SPELL_HUNTER_WILDFIRE_BOMB })
            && ValidateSpellEffect({ { SPELL_HUNTER_SHELLSHOCK, EFFECT_1 } });
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Aura const* shellshock = GetCaster()->GetAura(SPELL_HUNTER_SHELLSHOCK);
        if (!shellshock)
            return;

        float bonus = shellshock->GetEffect(EFFECT_0)->GetAmount();
        int64 targets = GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex);
        if (targets > 1)
            bonus = std::max<float>(bonus - targets * shellshock->GetEffect(EFFECT_1)->GetAmount(), 0.0f);

        AddPct(pctMod, bonus);
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();

        if (AuraEffect const* setBonus = hunter->GetAuraEffect(SPELL_HUNTER_T38_4P_SURVIVAL, EFFECT_0))
            if (Aura* mongooseFury = hunter->GetAura(SPELL_HUNTER_MONGOOSE_FURY))
                mongooseFury->ExtendStackDurations(Milliseconds(setBonus->GetAmountAsInt()));

        if (!GetUnitTargetCountForEffect(EFFECT_0))
            return;

        if (AuraEffect const* mongooseRounds = hunter->GetAuraEffect(SPELL_HUNTER_MONGOOSE_ROUNDS, EFFECT_0))
            for (int32 i = 0; i < mongooseRounds->GetAmountAsInt(); ++i)
                Hunter::GainMongooseFury(hunter);

        if (AuraEffect const* wildfireShells = hunter->GetAuraEffect(SPELL_HUNTER_WILDFIRE_SHELLS, EFFECT_0))
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_WILDFIRE_BOMB, -Milliseconds(wildfireShells->GetAmountAsInt()));
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_boomstick_damage::CalculateDamage);
        AfterCast += SpellCastFn(spell_hun_boomstick_damage::HandleAfterCast);
    }
};

// 389019 - Bulletstorm
class spell_hun_bulletstorm : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_BULLETSTORM });
    }

    static void HandleProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        Unit* hunter = eventInfo.GetActor();

        // limited by Accuracy By Volume
        int32 maxStacks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_BULLETSTORM, DIFFICULTY_NONE)->StackAmount;
        if (Player const* player = hunter->ToPlayer())
            player->ApplySpellMod(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_BULLETSTORM, DIFFICULTY_NONE), SpellModOp::MaxAuraStacks, maxStacks);

        hunter->CastSpell(hunter, SPELL_HUNTER_BULLETSTORM, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell(),
            .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, maxStacks } }
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_bulletstorm::HandleProc);
    }
};

// 204089 - Bullseye
class spell_hun_bullseye : public AuraScript
{
    static bool CheckEffectProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetActionTarget()->HealthBelowPct(aurEff->GetAmount());
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_hun_bullseye::CheckEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 193455 - Cobra Shot
class spell_hun_cobra_shot : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_2 },
            { SPELL_HUNTER_BARBED_SCALES, EFFECT_0 },
            { SPELL_HUNTER_COBRA_FANG, EFFECT_1 }
        }) && ValidateSpellInfo
        ({
            SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY,
            SPELL_HUNTER_KILLER_COBRA,
            SPELL_HUNTER_BESTIAL_WRATH,
            SPELL_HUNTER_BARBED_SHOT,
            SPELL_HUNTER_COBRA_CLEAVE,
            SPELL_HUNTER_SERPENTINE_STRIKES_ENERGIZE,
            SPELL_HUNTER_HOGSTRIDER_BUFF
        });
    }

    void HandleOnCast()
    {
        Unit const* hunter = GetCaster();
        if (Aura const* cobraFang = hunter->GetAura(SPELL_HUNTER_COBRA_FANG))
        {
            if (hunter->HasAura(SPELL_HUNTER_BEAST_CLEAVE_PLAYER))
                _cleavePct = cobraFang->GetEffect(EFFECT_0)->GetAmount();
            else
                _primaryTargetPct = cobraFang->GetEffect(EFFECT_1)->GetAmount();
        }
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (victim == GetExplTargetUnit())
            AddPct(pctMod, _primaryTargetPct);
    }

    void HandleHit() const
    {
        Unit* hunter = GetCaster();
        if (_cleavePct && GetHitUnit() == GetExplTargetUnit())
            Hunter::CastCleave(hunter, GetHitUnit(), SPELL_HUNTER_COBRA_CLEAVE, CalculatePct(float(GetHitDamage()), _cleavePct));

        if (IsHitCrit() && hunter->HasAura(SPELL_HUNTER_SERPENTINE_STRIKES))
            hunter->CastSpell(hunter, SPELL_HUNTER_SERPENTINE_STRIKES_ENERGIZE, TRIGGERED_FULL_MASK);
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        SpellHistory* history = hunter->GetSpellHistory();

        history->ModifyCooldown(SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY, -Seconds(GetEffectInfo(EFFECT_2).CalcValueAsInt(hunter)));

        if (hunter->HasAura(SPELL_HUNTER_KILLER_COBRA) && hunter->HasAura(SPELL_HUNTER_BESTIAL_WRATH))
            history->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY, GetCastDifficulty())->ChargeCategoryId);

        if (AuraEffect const* barbedScales = hunter->GetAuraEffect(SPELL_HUNTER_BARBED_SCALES, EFFECT_0))
            history->ModifyCooldown(SPELL_HUNTER_BARBED_SHOT, -Milliseconds(barbedScales->GetAmountAsInt()));

        Hunter::ReduceHowlCooldown(hunter, EFFECT_2);
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HOGSTRIDER_BUFF);
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_COBRA_FANG);
        Hunter::TriggerNaturesAlly(hunter);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_cobra_shot::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_hun_cobra_shot::CalculateDamage);
        AfterHit += SpellHitFn(spell_hun_cobra_shot::HandleHit);
        AfterCast += SpellCastFn(spell_hun_cobra_shot::HandleAfterCast);
    }

    SpellEffectValue _cleavePct = 0;
    SpellEffectValue _primaryTargetPct = 0;
};

// 5116 - Concussive Shot (attached to 193455 - Cobra Shot and 56641 - Steady Shot)
class spell_hun_concussive_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo ({ SPELL_HUNTER_CONCUSSIVE_SHOT,  })
            && ValidateSpellEffect({ { SPELL_HUNTER_STEADY_SHOT, EFFECT_2 } });
    }

    void HandleDuration(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();

        if (Aura* concussiveShot = GetHitUnit()->GetAura(SPELL_HUNTER_CONCUSSIVE_SHOT, caster->GetGUID()))
        {
            SpellInfo const* steadyShot = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_STEADY_SHOT, GetCastDifficulty());
            Milliseconds extraDuration = duration_cast<Milliseconds>(FloatSeconds(steadyShot->GetEffect(EFFECT_2).CalcValue(caster) / 10));
            Milliseconds newDuration = Milliseconds(concussiveShot->GetDuration()) + extraDuration;
            concussiveShot->SetDuration(newDuration.count());
            concussiveShot->SetMaxDuration(newDuration.count());
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_concussive_shot::HandleDuration, EFFECT_FIRST_FOUND, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1264289 - Corpsecaller
class spell_hun_corpsecaller : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_DARK_MINION_SUMMON });
    }

    bool CheckProc(ProcEventInfo const& /*eventInfo*/) const
    {
        // Beast Mastery summons Dark Hounds instead of Dire Beasts
        return Hunter::GetSpecialization(GetTarget()) == ChrSpecialization::HunterMarksmanship;
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_DARK_MINION_SUMMON, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_corpsecaller::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_corpsecaller::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 781 - Disengage
class spell_hun_dark_chains : public SpellScript
{
    static constexpr float SearchRadius = 40.0f;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_DARK_CHAINS, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_HUNTER_DARK_CHAINS_SLOW });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_DARK_CHAINS);
    }

    // the chain holds the target at the place where it was hit
    static void CheckDistance(Unit* target, ObjectGuid const& casterGUID, Position const& anchor, float maxDistance)
    {
        if (!target->HasAura(SPELL_HUNTER_DARK_CHAINS_SLOW, casterGUID))
            return;

        if (!target->IsInDist(anchor, maxDistance))
        {
            target->RemoveAurasDueToSpell(SPELL_HUNTER_DARK_CHAINS_SLOW, casterGUID);
            return;
        }

        target->m_Events.AddEventAtOffset([target, casterGUID, anchor, maxDistance]
        {
            CheckDistance(target, casterGUID, anchor, maxDistance);
        }, 250ms);
    }

    void HandleBeforeCast() const
    {
        Unit* hunter = GetCaster();
        AuraEffect const* talent = hunter->GetAuraEffect(SPELL_HUNTER_DARK_CHAINS, EFFECT_0);
        if (!talent || !hunter->IsInCombat())
            return;

        std::vector<Unit*> targets;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(hunter, hunter, SearchRadius);
        Trinity::UnitListSearcher searcher(hunter, targets, check);
        Cell::VisitAllObjects(hunter, searcher, SearchRadius);

        std::erase_if(targets, [&](Unit const* target)
        {
            return !target->IsInCombatWith(hunter) || !hunter->IsValidAttackTarget(target) || !hunter->IsWithinLOSInMap(target);
        });

        if (targets.empty())
            return;

        Unit* target = *std::ranges::min_element(targets, {}, [&](Unit const* unit) { return hunter->GetDistance(unit); });
        hunter->CastSpell(target, SPELL_HUNTER_DARK_CHAINS_SLOW, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_IGNORE_GCD | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        CheckDistance(target, hunter->GetGUID(), target->GetPosition(), float(talent->GetAmount()));
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_hun_dark_chains::HandleBeforeCast);
    }
};

// 120679 - Dire Beast
class spell_hun_dire_beast : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_DIRE_BEAST_SUMMON });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetSpellInfo() && Hunter::IsDireBeastBleed(eventInfo.GetSpellInfo());
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        // every bleed tick starts internal cooldown, even if it does not attract a beast
        if (roll_chance(aurEff->GetAmount()))
            Hunter::SummonDireBeast(GetTarget(), eventInfo.GetActionTarget());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_dire_beast::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_dire_beast::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 343244 - Disruptive Rounds
class spell_hun_disruptive_rounds : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_DISRUPTIVE_ROUNDS_ENERGIZE });
    }

    static void HandleProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActor(), SPELL_HUNTER_DISRUPTIVE_ROUNDS_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_disruptive_rounds::HandleProc);
    }
};

// 459517 - Concussive Shot (attached to 186265 - Aspect of the Turtle and 5384 - Feign Death)
class spell_hun_emergency_salve : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_EMERGENCY_SALVE_TALENT, SPELL_HUNTER_EMERGENCY_SALVE_DISPEL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_EMERGENCY_SALVE_TALENT);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_EMERGENCY_SALVE_DISPEL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_emergency_salve::HandleAfterCast);
    }
};

// 109304 - Exhilaration
class spell_hun_exhilaration : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_EXHILARATION_R2, SPELL_HUNTER_LONE_WOLF, SPELL_HUNTER_SURVIVAL_OF_THE_FITTEST })
            && ValidateSpellEffect({ { SPELL_HUNTER_SMOKE_SCREEN, EFFECT_1 }, { SPELL_HUNTER_EXHILARATION_PET, EFFECT_0 } });
    }

    // activated by Survival of the Fittest with the Smoke Screen talent
    bool IsFromSmokeScreen() const
    {
        SpellInfo const* triggeringSpell = GetTriggeringSpell();
        return triggeringSpell && triggeringSpell->Id == SPELL_HUNTER_SURVIVAL_OF_THE_FITTEST;
    }

    void HandleOnHit()
    {
        Unit* hunter = GetCaster();
        if (!hunter->HasAura(SPELL_HUNTER_EXHILARATION_R2) || hunter->HasAura(SPELL_HUNTER_LONE_WOLF))
            return;

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        if (IsFromSmokeScreen())
            if (AuraEffect const* smokeScreen = hunter->GetAuraEffect(SPELL_HUNTER_SMOKE_SCREEN, EFFECT_1))
                args.AddSpellBP0(CalculatePct(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_EXHILARATION_PET, DIFFICULTY_NONE)->GetEffect(EFFECT_0).CalcValue(hunter), smokeScreen->GetAmount()));

        hunter->CastSpell(nullptr, SPELL_HUNTER_EXHILARATION_PET, args);
    }

    void HandleSmokeScreen() const
    {
        Unit* hunter = GetCaster();
        AuraEffect const* smokeScreen = hunter->GetAuraEffect(SPELL_HUNTER_SMOKE_SCREEN, EFFECT_0);
        if (!smokeScreen || IsFromSmokeScreen())
            return;

        // never shorten a Survival of the Fittest that is already active
        int32 duration = smokeScreen->GetAmountAsInt() * IN_MILLISECONDS;
        if (Aura const* active = hunter->GetAura(SPELL_HUNTER_SURVIVAL_OF_THE_FITTEST))
            if (active->GetDuration() >= duration)
                return;

        hunter->CastSpell(hunter, SPELL_HUNTER_SURVIVAL_OF_THE_FITTEST, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
        });
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hun_exhilaration::HandleOnHit);
        AfterCast += SpellCastFn(spell_hun_exhilaration::HandleSmokeScreen);
    }
};

// 212431 - Explosive Shot
class spell_hun_explosive_shot : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_EXPLOSIVE_SHOT_AREA, SPELL_HUNTER_AIMED_SHOT, SPELL_HUNTER_RAPID_FIRE })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 }, { SPELL_HUNTER_T38_4P_MARKSMANSHIP, EFFECT_1 } });
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        // explodes when its own periodic damage is dealt
        return eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == GetId() && eventInfo.GetDamageInfo()
            && eventInfo.GetDamageInfo()->GetAttacker() && eventInfo.GetDamageInfo()->GetAttacker()->GetGUID() == GetCasterGUID();
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* hunter = GetCaster();
        if (!hunter)
            return;

        hunter->CastSpell(GetTarget()->GetPosition(), SPELL_HUNTER_EXPLOSIVE_SHOT_AREA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount()) } },
            .CustomArg = GetTarget()->GetGUID()
        });

        if (AuraEffect const* setBonus = hunter->GetAuraEffect(SPELL_HUNTER_T38_4P_MARKSMANSHIP, EFFECT_1))
        {
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_AIMED_SHOT, -Milliseconds(setBonus->GetAmountAsInt()));
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_RAPID_FIRE, -Milliseconds(setBonus->GetAmountAsInt()));
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_explosive_shot::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_explosive_shot::HandleProc, EFFECT_2, SPELL_AURA_DUMMY);
    }
};

// 212680 - Explosive Shot
class spell_hun_explosive_shot_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        if (ObjectGuid const* primaryTarget = std::any_cast<ObjectGuid>(&GetSpell()->m_customArg))
            targets.remove_if([&](WorldObject const* target) { return target->GetGUID() == *primaryTarget; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_explosive_shot_damage::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 125050 - Fetch
class spell_hun_fetch : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_FETCH_LOOT, SPELL_HUNTER_FETCH_EAGLE });
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    SpellCastResult CheckFetcher() const
    {
        return Hunter::GetCalledPet(GetCaster()) || GetCaster()->HasAura(SPELL_HUNTER_AVIAN_SPECIALIZATION) ? SPELL_CAST_OK : SPELL_FAILED_NO_PET;
    }

    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        Player const* player = GetCaster()->ToPlayer();
        targets.remove_if([&](WorldObject* target)
        {
            Creature const* creature = target->ToCreature();
            return !creature || !player->isAllowedToLoot(creature);
        });

        if (targets.size() > 1)
        {
            targets.sort(Trinity::ObjectDistanceOrderPred(player));
            targets.resize(1);
        }
    }

    static void ReturnToOwner(Unit* pet, Unit* owner)
    {
        CharmInfo* charmInfo = pet->GetCharmInfo();
        if (!charmInfo || pet->GetVictim())
            return;

        if (charmInfo->HasCommandState(COMMAND_STAY))
        {
            Position stay;
            charmInfo->GetStayPosition(stay.m_positionX, stay.m_positionY, stay.m_positionZ);
            pet->GetMotionMaster()->MovePoint(0, stay);
        }
        else
            pet->GetMotionMaster()->MoveFollow(owner, PET_FOLLOW_DIST, pet->GetFollowAngle());
    }

    // the loot opens when the pet has reached the corpse
    static void LootOnArrival(Unit* pet, ObjectGuid const& corpseGUID, uint32 checksLeft)
    {
        Unit* owner = pet->GetOwner();
        if (!owner)
            return;

        Creature* corpse = ObjectAccessor::GetCreature(*pet, corpseGUID);
        if (corpse && checksLeft && pet->IsAlive() && !pet->GetVictim() && !pet->IsWithinDist(corpse, INTERACTION_DISTANCE))
        {
            pet->m_Events.AddEventAtOffset([pet, corpseGUID, checksLeft] { LootOnArrival(pet, corpseGUID, checksLeft - 1); }, 200ms);
            return;
        }

        if (corpse)
            owner->CastSpell(corpse, SPELL_HUNTER_FETCH_LOOT, TRIGGERED_FULL_MASK);

        ReturnToOwner(pet, owner);
    }

    void HandleScript(SpellEffIndex /*effIndex*/) const
    {
        Unit* corpse = GetHitUnit();
        if (Guardian* pet = Hunter::GetCalledPet(GetCaster()))
        {
            if (!pet->GetVictim() && !pet->IsWithinDist(corpse, INTERACTION_DISTANCE))
                pet->GetMotionMaster()->MovePoint(0, *corpse);

            LootOnArrival(pet, corpse->GetGUID(), 50);
        }
        else
            GetCaster()->CastSpell(corpse, SPELL_HUNTER_FETCH_EAGLE, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_fetch::CheckFetcher);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_fetch::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_hun_fetch::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 1543 - Flare
class spell_hun_flare : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_FLARE_VISUAL });
    }

    void PlayVisual(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        uint32 spellXSpellVisualId = caster->GetCastSpellXSpellVisualId(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_FLARE_VISUAL, DIFFICULTY_NONE));
        SpellXSpellVisualEntry const* sxsv = sSpellXSpellVisualStore.LookupEntry(spellXSpellVisualId);
        if (!sxsv)
            return;

        FloatSeconds travelTime = FloatMilliseconds(GetSpell()->GetDelayMoment()) + FloatSeconds(GetEffectValue());
        caster->SendPlaySpellVisual(*GetHitDest(), sxsv->SpellVisualID, SPELL_MISS_NONE, SPELL_MISS_NONE, travelTime.count(), true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_hun_flare::PlayVisual, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 132950 - Flare
// Ids - 510 and 35958
struct at_hun_flare : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
            if (caster->IsValidAttackTarget(unit))
                unit->CastSpell(unit, SPELL_HUNTER_FLARE_DISPEL, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(SPELL_HUNTER_FLARE_DISPEL);
    }
};

// 3355 - Freezing Trap
class spell_hun_freezing_trap_stun : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_COLD_FEET, SPELL_HUNTER_COLD_FEET_SLOW });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            return;

        Unit* hunter = GetCaster();
        if (hunter && hunter->HasAura(SPELL_HUNTER_COLD_FEET))
            hunter->CastSpell(GetTarget(), SPELL_HUNTER_COLD_FEET_SLOW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_freezing_trap_stun::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 187651 - Freezing Trap
// 4424 - AreatriggerId
struct areatrigger_hun_freezing_trap : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster || !caster->IsValidAttackTarget(unit))
            return;

        caster->CastSpell(unit, SPELL_HUNTER_FREEZING_TRAP_STUN, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        at->Remove();
    }
};

// 459550 - Go for the Throat
class spell_hun_go_for_the_throat : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* critChancePct = GetEffect(EFFECT_1))
            amount = CalculatePct(GetUnitOwner()->GetUnitCriticalChanceDone(RANGED_ATTACK), critChancePct->GetAmount());
    }

    void UpdatePeriodic(AuraEffect const* aurEff) const
    {
        if (AuraEffect* bonus = GetEffect(EFFECT_0))
            bonus->RecalculateAmount(aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_go_for_the_throat::CalcAmount, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_go_for_the_throat::UpdatePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1272094 - Guardian's Hide
class spell_hun_guardians_hide : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_GUARDIANS_HIDE_DAMAGE });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetDamage() > 0;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* hunter = GetTarget();
        Guardian* pet = Hunter::GetCalledPet(hunter);
        AuraEffect const* mitigation = GetEffect(EFFECT_0);
        if (!pet || !pet->IsAlive() || !mitigation || mitigation->GetAmount() >= 0)
            return;

        // the damage already went through the reduction, get the part that was taken away
        SpellEffectValue reduction = std::min<SpellEffectValue>(-mitigation->GetAmount(), 99);
        SpellEffectValue mitigated = eventInfo.GetDamageInfo()->GetDamage() * reduction / (100 - reduction);
        SpellEffectValue damage = CalculatePct(mitigated, aurEff->GetAmount());
        if (damage < 1)
            return;

        hunter->CastSpell(pet, SPELL_HUNTER_GUARDIANS_HIDE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_guardians_hide::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_guardians_hide::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 236775 - High Explosive Trap
// 9810 - AreatriggerId
struct areatrigger_hun_high_explosive_trap : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
            {
                caster->CastSpell(at->GetPosition(), SPELL_HUNTER_HIGH_EXPLOSIVE_TRAP_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                at->Remove();
            }
        }
    }
};

// 471876 - Howl of the Pack Leader
class spell_hun_howl_of_the_pack_leader : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(Hunter::HowlBeasts) && ValidateSpellInfo({ SPELL_HUNTER_HOWL_COOLDOWN });
    }

    void HandleEnterCombat(ProcEventInfo const& /*eventInfo*/) const
    {
        Unit* hunter = GetTarget();
        if (!hunter->HasAura(SPELL_HUNTER_HOWL_COOLDOWN) && !Hunter::HasHowlOfThePackLeader(hunter))
            hunter->CastSpell(hunter, SPELL_HUNTER_HOWL_COOLDOWN, TRIGGERED_FULL_MASK);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* hunter = GetTarget();
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HOWL_COOLDOWN);
        for (uint32 spellId : Hunter::HowlBeasts)
            hunter->RemoveAurasDueToSpell(spellId);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_howl_of_the_pack_leader::HandleEnterCombat);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_howl_of_the_pack_leader::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    std::size_t _nextBeast = 0;

public:
    // beasts always come in the same order
    void GrantNextBeast()
    {
        GetUnitOwner()->CastSpell(GetUnitOwner(), Hunter::HowlBeasts[_nextBeast], TRIGGERED_FULL_MASK);
        _nextBeast = (_nextBeast + 1) % Hunter::HowlBeasts.size();
    }
};

void Hunter::GrantHowlOfThePackLeader(Unit* hunter)
{
    if (Aura const* howl = hunter->GetAura(SPELL_HUNTER_HOWL_OF_THE_PACK_LEADER))
        if (spell_hun_howl_of_the_pack_leader* script = howl->GetScript<spell_hun_howl_of_the_pack_leader>())
            script->GrantNextBeast();
}

void Hunter::ConsumeHowlOfThePackLeader(Unit* hunter, Unit* target)
{
    int32 beasts = 0;

    if (hunter->HasAura(SPELL_HUNTER_HOWL_WYVERN))
    {
        ++beasts;
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HOWL_WYVERN);

        int32 stacks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_HOWL_OF_THE_PACK_LEADER, DIFFICULTY_NONE)->GetEffect(EFFECT_2).CalcValueAsInt(hunter);
        hunter->CastSpell(hunter, SPELL_HUNTER_WYVERNS_CRY, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
        });
        hunter->CastSpell(hunter, SPELL_HUNTER_WYVERN_SUMMON, TRIGGERED_FULL_MASK);
    }

    if (hunter->HasAura(SPELL_HUNTER_HOWL_BOAR))
    {
        ++beasts;
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HOWL_BOAR);

        // the boar needs a moment to reach its target
        constexpr float boarSpeed = 50.0f;
        Hunter::Schedule(hunter, target, duration_cast<Milliseconds>(FloatSeconds(hunter->GetExactDist(target) / boarSpeed)), [](Unit* caster, Unit* boarTarget)
        {
            caster->CastSpell(boarTarget, SPELL_HUNTER_BOAR_CHARGE_DAMAGE, TRIGGERED_FULL_MASK);
            caster->CastSpell(boarTarget->GetPosition(), SPELL_HUNTER_BOAR_CHARGE_AREA_DAMAGE, TRIGGERED_FULL_MASK);
        });
    }

    if (hunter->HasAura(SPELL_HUNTER_HOWL_BEAR))
    {
        ++beasts;
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_HOWL_BEAR);
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_BEAR_SUMMON);
        hunter->CastSpell(target, SPELL_HUNTER_BEAR_SUMMON, TRIGGERED_FULL_MASK);
        Hunter::TriggerHuntmastersCall(hunter);

        if (AuraEffect const* ursineFury = hunter->GetAuraEffect(SPELL_HUNTER_URSINE_FURY, EFFECT_0))
            for (int32 i = 0; i < ursineFury->GetAmountAsInt(); ++i)
                Hunter::SummonDireBeast(hunter, target);
    }

    if (!beasts)
        return;

    if (!hunter->HasAura(SPELL_HUNTER_HOWL_COOLDOWN))
        hunter->CastSpell(hunter, SPELL_HUNTER_HOWL_COOLDOWN, TRIGGERED_FULL_MASK);

    if (Aura const* packMentality = hunter->GetAura(SPELL_HUNTER_PACK_MENTALITY))
    {
        if (Hunter::GetSpecialization(hunter) == ChrSpecialization::HunterBeastMastery)
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_BARBED_SHOT, -Milliseconds(packMentality->GetEffect(EFFECT_1)->GetAmountAsInt() * beasts));
        else
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_WILDFIRE_BOMB, -Milliseconds(packMentality->GetEffect(EFFECT_2)->GetAmountAsInt() * beasts));
    }

    if (hunter->HasAura(SPELL_HUNTER_STAMPEDE_READY))
    {
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_STAMPEDE_READY);
        hunter->CastSpell(target, SPELL_HUNTER_STAMPEDE_PERIODIC, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .CustomArg = target->GetGUID()
        });
    }
}

// 471878 - Howl of the Pack Leader (Wyvern)
// 472324 - Howl of the Pack Leader (Boar)
// 472325 - Howl of the Pack Leader (Bear)
class spell_hun_howl_of_the_pack_leader_beast : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_HOWL_COOLDOWN });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // unused beasts leave but the next one still comes
        Unit* hunter = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE && !hunter->HasAura(SPELL_HUNTER_HOWL_COOLDOWN))
            hunter->CastSpell(hunter, SPELL_HUNTER_HOWL_COOLDOWN, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_howl_of_the_pack_leader_beast::HandleRemove, EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 471877 - Howl of the Pack Leader
class spell_hun_howl_of_the_pack_leader_cooldown : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            Hunter::GrantHowlOfThePackLeader(GetTarget());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_howl_of_the_pack_leader_cooldown::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 462032 - Implosive Trap
// 34378 - AreatriggerId
struct areatrigger_hun_implosive_trap : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
            {
                caster->CastSpell(at->GetPosition(), SPELL_HUNTER_IMPLOSIVE_TRAP_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                at->Remove();
            }
        }
    }
};

// 19577 - Intimidation
// 474421 - Intimidation (Marksmanship)
class spell_hun_intimidation : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_INTIMIDATION_STUN, SPELL_HUNTER_GUTTURAL_ROAR, SPELL_HUNTER_GUTTURAL_ROAR_STUN });
    }

    SpellCastResult CheckPet() const
    {
        // Marksmanship uses the Spotting Eagle
        if (GetSpellInfo()->Id == SPELL_HUNTER_INTIMIDATION && !Hunter::GetCalledPet(GetCaster()))
            return SPELL_FAILED_NO_PET;

        return SPELL_CAST_OK;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        CastSpellExtraArgs const args(CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_IGNORE_GCD | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_INTIMIDATION_STUN, args);

        if (GetCaster()->HasAura(SPELL_HUNTER_GUTTURAL_ROAR))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_GUTTURAL_ROAR_STUN, args);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_intimidation::CheckPet);
        OnEffectHitTarget += SpellEffectFn(spell_hun_intimidation::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1258508 - Intimidation (Guttural Roar)
class spell_hun_intimidation_guttural_roar : public SpellScript
{
    // the main target already has the longer stun
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetWorldObject());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_intimidation_guttural_roar::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 34026 - Kill Command
class spell_hun_kill_command : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY_DAMAGE,
            SPELL_HUNTER_KILL_COMMAND_DIRE_BEAST,
            SPELL_HUNTER_NATURES_ALLY_3_BUFF,
            SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_HOUND
        }) && ValidateSpellEffect
        ({
            { SPELL_HUNTER_DIRE_COMMAND, EFFECT_0 },
            { SPELL_HUNTER_SOUL_DRINKER, EFFECT_0 },
            { SPELL_HUNTER_FURY_OF_THE_WYVERN, EFFECT_4 }
        });
    }

    SpellCastResult CheckPet() const
    {
        Guardian const* pet = Hunter::GetCalledPet(GetCaster());
        if (!pet)
            return SPELL_FAILED_NO_PET;

        // pets can't obey while they are out of control
        if (pet->HasUnitState(UNIT_STATE_CONTROLLED & ~UNIT_STATE_ROOT))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* hunter = GetCaster();
        Unit* target = GetHitUnit();

        for (Guardian* pet : Hunter::GetStabledPets(hunter))
        {
            Hunter::ChargeTarget(pet, target);
            pet->CastSpell(target, SPELL_HUNTER_KILL_COMMAND_BEAST_MASTERY_DAMAGE, TRIGGERED_FULL_MASK);
        }

        if (hunter->HasAura(SPELL_HUNTER_WILDSPEAKER))
            for (Unit* direBeast : Hunter::GetSummons(hunter, Hunter::DireBeasts))
                direBeast->CastSpell(target, SPELL_HUNTER_KILL_COMMAND_DIRE_BEAST, TRIGGERED_FULL_MASK);

        if (hunter->HasAura(SPELL_HUNTER_PACT_OF_THE_HOLLOW))
            for (Unit* darkHound : Hunter::GetSummons(hunter, { NPC_HUNTER_DARK_HOUND }))
                darkHound->CastSpell(target, SPELL_HUNTER_PACT_OF_THE_HOLLOW_DARK_HOUND, TRIGGERED_FULL_MASK);

        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_NATURES_ALLY_3_BUFF);

        Hunter::ConsumeHowlOfThePackLeader(hunter, target);
        Hunter::ReduceHowlCooldown(hunter, EFFECT_0);
        Hunter::ExtendWyvernsCry(hunter, EFFECT_1, EFFECT_3);

        if (AuraEffect const* direCommand = hunter->GetAuraEffect(SPELL_HUNTER_DIRE_COMMAND, EFFECT_0))
            if (roll_chance(direCommand->GetAmount()))
                Hunter::SummonDireBeast(hunter, target);

        if (AuraEffect const* soulDrinker = hunter->GetAuraEffect(SPELL_HUNTER_SOUL_DRINKER, EFFECT_0))
            if (roll_chance(soulDrinker->GetAmount()))
                Hunter::TriggerDeathblow(hunter);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_kill_command::CheckPet);
        OnEffectHitTarget += SpellEffectFn(spell_hun_kill_command::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 83381 - Kill Command (Beast Mastery)
// 259277 - Kill Command (Survival)
class spell_hun_kill_command_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect
        ({
            { SPELL_HUNTER_PACK_MENTALITY, EFFECT_0 },
            { SPELL_HUNTER_ALPHA_PREDATOR, EFFECT_3 },
            { SPELL_HUNTER_KILL_CLEAVE, EFFECT_0 }
        }) && ValidateSpellInfo({ SPELL_HUNTER_KILL_CLEAVE_DAMAGE, SPELL_HUNTER_BEAST_CLEAVE_PET });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        Unit const* hunter = GetCaster()->GetOwner();
        if (!hunter || !Hunter::HasHowlOfThePackLeader(hunter))
            return;

        AuraEffect const* packMentality = hunter->GetAuraEffect(SPELL_HUNTER_PACK_MENTALITY, EFFECT_0);
        if (!packMentality)
            return;

        // these two bonuses are added together
        SpellEffectValue alphaPredatorPct = 0;
        if (AuraEffect const* alphaPredator = hunter->GetAuraEffect(SPELL_HUNTER_ALPHA_PREDATOR, EFFECT_3))
            alphaPredatorPct = alphaPredator->GetAmount();

        pctMod *= (100.0f + alphaPredatorPct + packMentality->GetAmount()) / (100.0f + alphaPredatorPct);
    }

    void HandleKillCleave() const
    {
        Unit* pet = GetCaster();
        Unit const* hunter = pet->GetOwner();
        if (!hunter || !pet->HasAura(SPELL_HUNTER_BEAST_CLEAVE_PET))
            return;

        if (AuraEffect const* killCleave = hunter->GetAuraEffect(SPELL_HUNTER_KILL_CLEAVE, EFFECT_0))
            Hunter::CastCleave(pet, GetHitUnit(), SPELL_HUNTER_KILL_CLEAVE_DAMAGE, CalculatePct(float(GetHitDamage()), killCleave->GetAmount()));
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_kill_command_damage::CalculateDamage);
        AfterHit += SpellHitFn(spell_hun_kill_command_damage::HandleKillCleave);
    }
};

// 1232922 - Kill Command (Dire Beasts with Wildspeaker)
class spell_hun_kill_command_dire_beast : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_KILL_CLEAVE, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_HUNTER_BEAST_CLEAVE_DAMAGE, SPELL_HUNTER_BEAST_CLEAVE_PET });
    }

    void HandleKillCleave() const
    {
        Unit* direBeast = GetCaster();
        Unit const* hunter = direBeast->GetOwner();
        if (!hunter || !direBeast->HasAura(SPELL_HUNTER_BEAST_CLEAVE_PET))
            return;

        if (AuraEffect const* killCleave = hunter->GetAuraEffect(SPELL_HUNTER_KILL_CLEAVE, EFFECT_0))
            Hunter::CastCleave(direBeast, GetHitUnit(), SPELL_HUNTER_BEAST_CLEAVE_DAMAGE, CalculatePct(float(GetHitDamage()), killCleave->GetAmount()));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_kill_command_dire_beast::HandleKillCleave);
    }
};

// 259489 - Kill Command (Survival)
class spell_hun_kill_command_survival : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_KILL_COMMAND_SURVIVAL_DAMAGE, SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF, SPELL_HUNTER_WILDFIRE_BOMB });
    }

    SpellCastResult CheckPet() const
    {
        Guardian const* pet = Hunter::GetCalledPet(GetCaster());
        if (!pet)
            return SPELL_FAILED_NO_PET;

        // pets can't obey while they are out of control
        if (pet->HasUnitState(UNIT_STATE_CONTROLLED & ~UNIT_STATE_ROOT))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* hunter = GetCaster();
        Unit* target = GetHitUnit();

        for (Guardian* pet : Hunter::GetStabledPets(hunter))
        {
            if (pet->IsAIEnabled() && pet->GetVictim() != target)
                pet->AI()->AttackStart(target);

            Hunter::LeapTo(pet, target);
            pet->CastSpell(target, SPELL_HUNTER_KILL_COMMAND_SURVIVAL_DAMAGE, TRIGGERED_FULL_MASK);
        }

        Hunter::ConsumeHowlOfThePackLeader(hunter, target);
        Hunter::ReduceHowlCooldown(hunter, EFFECT_1);

        int32 tipStacks = 1;
        if (AuraEffect const* primalSurge = hunter->GetAuraEffect(SPELL_HUNTER_PRIMAL_SURGE, EFFECT_0))
            tipStacks += primalSurge->GetAmountAsInt();

        Hunter::GainTipOfTheSpear(hunter, tipStacks);

        if (AuraEffect const* wildfireInfusion = hunter->GetAuraEffect(SPELL_HUNTER_WILDFIRE_INFUSION, EFFECT_0))
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_WILDFIRE_BOMB, -Milliseconds(wildfireInfusion->GetAmountAsInt()));
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_kill_command_survival::CheckPet);
        OnEffectHitTarget += SpellEffectFn(spell_hun_kill_command_survival::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 53351 - Kill Shot
class spell_hun_kill_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_DEATHBLOW });
    }

    void HandleAfterCast() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_HUNTER_DEATHBLOW);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_kill_shot::HandleAfterCast);
    }
};

// 459506 - Kindling Flare (attached to 132950 - Flare)
class spell_hun_kindling_flare : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_KINDLING_FLARE });
    }

    void HandleFlare(SpellEffIndex effIndex)
    {
        if (GetCaster()->HasAura(SPELL_HUNTER_KINDLING_FLARE))
            PreventHitEffect(effIndex);
    }

    void HandleKindlingFlare(SpellEffIndex effIndex)
    {
        if (!GetCaster()->HasAura(SPELL_HUNTER_KINDLING_FLARE))
            PreventHitEffect(effIndex);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_hun_kindling_flare::HandleFlare, EFFECT_0, SPELL_EFFECT_CREATE_AREATRIGGER);
        OnEffectLaunch += SpellEffectFn(spell_hun_kindling_flare::HandleKindlingFlare, EFFECT_1, SPELL_EFFECT_CREATE_AREATRIGGER);
    }
};

// 459552 - Laceration
class spell_hun_laceration : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_LACERATION_DRIVER, EFFECT_0 }, { SPELL_HUNTER_LACERATION_DAMAGE, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_HUNTER_LACERATION_DAMAGE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        Unit const* pet = eventInfo.GetActor();
        return pet != GetTarget() && pet->IsHunterPet() && eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetDamage();
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        SpellEffectInfo const& driver = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_LACERATION_DRIVER, GetCastDifficulty())->GetEffect(EFFECT_0);
        uint32 ticks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_LACERATION_DAMAGE, GetCastDifficulty())->GetEffect(EFFECT_0).GetPeriodicTickCount();
        SpellEffectValue damage = CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), driver.CalcValue(GetTarget())) / ticks;

        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_LACERATION_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_laceration::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_laceration::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 378016 - Latent Poison
class spell_hun_latent_poison_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LATENT_POISON_STACK });
    }

    void CalculateDamage()
    {
        if (Aura* stack = GetHitUnit()->GetAura(SPELL_HUNTER_LATENT_POISON_STACK, GetCaster()->GetGUID()))
        {
            SetHitDamage(GetHitDamage() * stack->GetStackAmount());
            stack->Remove();
        }
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hun_latent_poison_damage::CalculateDamage);
    }
};

// 19434 - Aimed Shot
// 186270 - Raptor Strike
// 217200 - Barbed Shot
// 259387 - Mongoose Bite
class spell_hun_latent_poison_trigger : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LATENT_POISON_STACK, SPELL_HUNTER_LATENT_POISON_DAMAGE });
    }

    void TriggerDamage()
    {
        if (GetHitUnit()->HasAura(SPELL_HUNTER_LATENT_POISON_STACK, GetCaster()->GetGUID()))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_LATENT_POISON_DAMAGE, GetSpell());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_latent_poison_trigger::TriggerDamage);
    }
};

// 336904 - Latent Poison Injectors
class spell_hun_latent_poison_injectors_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LATENT_POISON_INJECTORS_STACK });
    }

    void CalculateDamage()
    {
        if (Aura* stack = GetHitUnit()->GetAura(SPELL_HUNTER_LATENT_POISON_INJECTORS_STACK, GetCaster()->GetGUID()))
        {
            SetHitDamage(GetHitDamage() * stack->GetStackAmount());
            stack->Remove();
        }
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hun_latent_poison_injectors_damage::CalculateDamage);
    }
};

// 186270 - Raptor Strike
// 259387 - Mongoose Bite
class spell_hun_latent_poison_injectors_trigger : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LATENT_POISON_INJECTORS_STACK, SPELL_HUNTER_LATENT_POISON_INJECTORS_DAMAGE });
    }

    void TriggerDamage()
    {
        if (GetHitUnit()->HasAura(SPELL_HUNTER_LATENT_POISON_INJECTORS_STACK, GetCaster()->GetGUID()))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_LATENT_POISON_INJECTORS_DAMAGE, GetSpell());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_latent_poison_injectors_trigger::TriggerDamage);
    }
};

// 194595 - Lock and Load
class spell_hun_lock_and_load : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LOCK_AND_LOAD });
    }

    static bool CheckProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/)
    {
        return roll_chance(aurEff->GetAmount());
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        Unit* caster = eventInfo.GetActor();
        caster->CastSpell(caster, SPELL_HUNTER_LOCK_AND_LOAD, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_hun_lock_and_load::CheckProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_hun_lock_and_load::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 194594 - Lock and Load
class spell_hun_lock_and_load_buff : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_AIMED_SHOT });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_AIMED_SHOT, DIFFICULTY_NONE)->ChargeCategoryId);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_lock_and_load_buff::HandleApply, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 378934 - Lunge
class spell_hun_lunge : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_3 } });
    }

    void CalcAgility(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated)
    {
        // changes with the weapons
        canBeRecalculated = true;

        Player const* player = GetUnitOwner()->ToPlayer();
        _dualWielding = player && player->haveOffhandWeapon();
        if (_dualWielding)
            amount += GetEffectInfo(EFFECT_2).CalcValue(GetCaster());
    }

    static void CalcPeriodic(AuraScript const&, AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 1 * IN_MILLISECONDS;
    }

    void HandleWeaponChange(AuraEffect* /*aurEff*/) const
    {
        Player const* player = GetUnitOwner()->ToPlayer();
        if (player && player->haveOffhandWeapon() != _dualWielding)
            GetEffect(EFFECT_3)->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_lunge::CalcAgility, EFFECT_3, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE);
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_hun_lunge::CalcPeriodic, EFFECT_2, SPELL_AURA_DUMMY);
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_hun_lunge::HandleWeaponChange, EFFECT_2, SPELL_AURA_DUMMY);
    }

    bool _dualWielding = false;
};

// 1217788 - Manhunter
class spell_hun_manhunter : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_GREVIOUS_INJURY });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetActionTarget()->IsPlayer();
    }

    static void HandleEffectProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_GREVIOUS_INJURY, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_manhunter::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_manhunter::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 260309 - Master Marksman
class spell_hun_master_marksman : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_MASTER_MARKSMAN, EFFECT_0 }, { SPELL_HUNTER_BLOOD_FLETCHING, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_HUNTER_MASTER_MARKSMAN, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    static void HandleProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        SpellEffectValue damagePct = aurEff->GetAmount();
        if (eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_HUNTER_AIMED_SHOT)
            if (AuraEffect const* bloodFletching = eventInfo.GetActor()->GetAuraEffect(SPELL_HUNTER_BLOOD_FLETCHING, EFFECT_0))
                damagePct = bloodFletching->GetAmount();

        spell_hun_blood_fletching::CastMasterMarksman(eventInfo.GetActor(), eventInfo.GetActionTarget(), eventInfo.GetDamageInfo(), damagePct);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_hun_master_marksman::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 53271 - Masters Call
class spell_hun_masters_call : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_HUNTER_MASTERS_CALL_TRIGGERED, uint32(spellInfo->GetEffect(EFFECT_0).CalcValueAsInt()) });
    }

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_PLAYER;
    }

    SpellCastResult DoCheckCast()
    {
        Guardian* pet = GetCaster()->ToPlayer()->GetGuardianPet();
        ASSERT(pet); // checked in Spell::CheckCast

        if (!pet->IsPet() || !pet->IsAlive())
            return SPELL_FAILED_NO_PET;

        // Do a mini Spell::CheckCasterAuras on the pet, no other way of doing this
        SpellCastResult result = SPELL_CAST_OK;
        uint32 const unitflag = pet->m_unitData->Flags;
        if (!pet->GetCharmerGUID().IsEmpty())
            result = SPELL_FAILED_CHARMED;
        else if (unitflag & UNIT_FLAG_STUNNED)
            result = SPELL_FAILED_STUNNED;
        else if (unitflag & UNIT_FLAG_FLEEING)
            result = SPELL_FAILED_FLEEING;
        else if (unitflag & UNIT_FLAG_CONFUSED)
            result = SPELL_FAILED_CONFUSED;

        if (result != SPELL_CAST_OK)
            return result;

        Unit* target = GetExplTargetUnit();
        if (!target)
            return SPELL_FAILED_BAD_TARGETS;

        if (!pet->IsWithinLOSInMap(target))
            return SPELL_FAILED_LINE_OF_SIGHT;

        return SPELL_CAST_OK;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->ToPlayer()->GetPet()->CastSpell(GetHitUnit(), GetEffectValueAsInt(), true);
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->CastSpell(nullptr, SPELL_HUNTER_MASTERS_CALL_TRIGGERED, true);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_masters_call::DoCheckCast);

        OnEffectHitTarget += SpellEffectFn(spell_hun_masters_call::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        OnEffectHitTarget += SpellEffectFn(spell_hun_masters_call::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 1241871 - Master's Call (Spotting Eagle, granted by 474440 - Cunning)
class spell_hun_masters_call_eagle : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_MASTERS_CALL_EAGLE, SPELL_HUNTER_MASTERS_CALL_PET, SPELL_HUNTER_MASTERFUL_CALL });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        // the eagle's own version has no movement speed effect, Masterful Call needs the one of the pets
        uint32 spellId = GetCaster()->HasAura(SPELL_HUNTER_MASTERFUL_CALL) ? SPELL_HUNTER_MASTERS_CALL_PET : SPELL_HUNTER_MASTERS_CALL_EAGLE;
        GetCaster()->CastSpell(GetHitUnit(), spellId, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_masters_call_eagle::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 34477 - Misdirection
class spell_hun_misdirection : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_MISDIRECTION_PROC });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT || GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_INTERRUPT)
            return;

        if (!GetTarget()->HasAura(SPELL_HUNTER_MISDIRECTION_PROC))
            GetTarget()->GetThreatManager().UnregisterRedirectThreat(SPELL_HUNTER_MISDIRECTION);
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_MISDIRECTION_PROC, aurEff);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_misdirection::OnRemove, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectProc += AuraEffectProcFn(spell_hun_misdirection::HandleProc, EFFECT_2, SPELL_AURA_DUMMY);
    }
};

// 35079 - Misdirection (Proc)
class spell_hun_misdirection_proc : public AuraScript
{
    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->GetThreatManager().UnregisterRedirectThreat(SPELL_HUNTER_MISDIRECTION);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_misdirection_proc::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1264949 - Moonlight Chakram
class spell_hun_moonlight_chakram : public SpellScript
{
    static constexpr Milliseconds SingleTargetBounceInterval = 640ms;
    static constexpr Milliseconds BounceInterval = 130ms;
    static constexpr float BounceRadius = 10.0f;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_MOONLIGHT_CHAKRAM_DAMAGE,
            SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE,
            SPELL_HUNTER_TIP_OF_THE_SPEAR_CHAKRAM,
            SPELL_HUNTER_TWILIGHT_REQUIEM_DAMAGE,
            SPELL_HUNTER_LOCK_AND_LOAD
        }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE);

        // never summons the owl
        if (Hunter::ConsumeTipOfTheSpear(hunter, GetExplTargetUnit(), false))
            hunter->CastSpell(hunter, SPELL_HUNTER_TIP_OF_THE_SPEAR_CHAKRAM, TRIGGERED_FULL_MASK);

        if (AuraEffect const* stalkAndStrike = hunter->GetAuraEffect(SPELL_HUNTER_STALK_AND_STRIKE, EFFECT_0))
        {
            if (Hunter::GetSpecialization(hunter) == ChrSpecialization::HunterMarksmanship)
                hunter->CastSpell(hunter, SPELL_HUNTER_LOCK_AND_LOAD, TRIGGERED_FULL_MASK);
            else
                hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_WILDFIRE_BOMB, -Milliseconds(stalkAndStrike->GetAmountAsInt()));
        }
    }

    void HandleHit(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* hunter = GetCaster();
        Unit* target = GetHitUnit();
        if (target != GetExplTargetUnit())
            return;

        std::vector<ObjectGuid> targets = { target->GetGUID() };
        for (Unit const* bounceTarget : Hunter::GetEnemiesAround(hunter, target, BounceRadius))
            targets.push_back(bounceTarget->GetGUID());

        // the first hit is not a bounce
        int32 bounces = GetEffectInfo(EFFECT_1).CalcValueAsInt(hunter);
        Milliseconds interval = targets.size() > 1 ? BounceInterval : SingleTargetBounceInterval;
        float bonusPct = 0.0f;
        if (hunter->HasAura(SPELL_HUNTER_RADIANT_EDGE))
            bonusPct = GetEffectInfo(EFFECT_2).CalcValue(hunter);

        float damagePct = 100.0f;
        for (int32 i = 0; i <= bounces; ++i)
        {
            AddPct(damagePct, bonusPct);
            hunter->m_Events.AddEventAtOffset([hunter, damagePct, targets, i]
            {
                // continue with the next target if one died in the meantime
                for (std::size_t j = 0; j < targets.size(); ++j)
                {
                    Unit* bounceTarget = ObjectAccessor::GetUnit(*hunter, targets[(i + j) % targets.size()]);
                    if (!bounceTarget || !bounceTarget->IsAlive())
                        continue;

                    hunter->CastSpell(bounceTarget, SPELL_HUNTER_MOONLIGHT_CHAKRAM_DAMAGE, CastSpellExtraArgsInit{
                        .TriggerFlags = TRIGGERED_FULL_MASK,
                        .CustomArg = HunterShotModifiers{ .DamagePct = damagePct }
                    });
                    break;
                }
            }, interval * i + 1ms);
        }

        hunter->m_Events.AddEventAtOffset([hunter, targetGuid = target->GetGUID()]
        {
            if (hunter->HasAura(SPELL_HUNTER_TWILIGHT_REQUIEM))
                if (Unit* requiemTarget = ObjectAccessor::GetUnit(*hunter, targetGuid))
                    hunter->CastSpell(requiemTarget->GetPosition(), SPELL_HUNTER_TWILIGHT_REQUIEM_DAMAGE, TRIGGERED_FULL_MASK);

            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_TIP_OF_THE_SPEAR_CHAKRAM);
        }, interval * bounces + 2ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_moonlight_chakram::HandleAfterCast);
        OnEffectHitTarget += SpellEffectFn(spell_hun_moonlight_chakram::HandleHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 1266081 - Moonlight Chakram
class spell_hun_moonlight_chakram_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (HunterShotModifiers const* modifiers = Hunter::GetShotModifiers(GetSpell()))
            ApplyPct(pctMod, modifiers->DamagePct);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_moonlight_chakram_damage::CalculateDamage);
    }
};

// 257620 - Multi-Shot (Marksmanship)
class spell_hun_multi_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_TRICK_SHOTS }) && ValidateSpellEffect({ { SPELL_HUNTER_TRICK_SHOTS_TALENT, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        if (AuraEffect const* trickShots = GetCaster()->GetAuraEffect(SPELL_HUNTER_TRICK_SHOTS_TALENT, EFFECT_1))
            if (GetUnitTargetCountForEffect(EFFECT_1) >= trickShots->GetAmountAsInt())
                GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_TRICK_SHOTS, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_multi_shot::HandleAfterCast);
    }
};

// 459546 - No Hard Feelings (attached to 34477 - Misdirection)
class spell_hun_no_hard_feelings : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_NO_HARD_FEELINGS_TALENT, SPELL_HUNTER_NO_HARD_FEELINGS_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_NO_HARD_FEELINGS_TALENT);
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target->IsPet() || target->GetOwnerGUID() != caster->GetGUID())
            return;

        caster->CastSpell(target, SPELL_HUNTER_NO_HARD_FEELINGS_AURA, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_no_hard_feelings::HandleHitTarget, EFFECT_0, SPELL_EFFECT_REDIRECT_THREAT);
    }
};

// 473385 - No Scope (attached to 257044 - Rapid Fire)
class spell_hun_no_scope : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_NO_SCOPE, SPELL_HUNTER_PRECISE_SHOTS });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_NO_SCOPE);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_PRECISE_SHOTS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_no_scope::HandleAfterCast);
    }
};

// 459939 - Outland Venom
class spell_hun_outland_venom : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_OUTLAND_VENOM_DEBUFF });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        if (Unit* target = eventInfo.GetActionTarget())
            Update(GetTarget(), target);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_outland_venom::HandleProc);
    }

public:
    // one stack for every damage over time effect of the hunter and their beasts
    static void Update(Unit* hunter, Unit* target)
    {
        int32 stacks = std::ranges::count_if(target->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE), [&](AuraEffect const* aurEff)
        {
            Unit const* caster = aurEff->GetCaster();
            return caster && caster->GetCharmerOrOwnerOrSelf() == hunter;
        });

        Aura* debuff = target->GetAura(SPELL_HUNTER_OUTLAND_VENOM_DEBUFF, hunter->GetGUID());
        if (debuff)
        {
            if (int32 change = stacks - debuff->GetStackAmount())
                debuff->ModStackAmount(change);
        }
        else if (stacks > 0)
            hunter->CastSpell(target, SPELL_HUNTER_OUTLAND_VENOM_DEBUFF, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
            });
    }
};

// 459941 - Outland Venom
class spell_hun_outland_venom_debuff : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* hunter = GetCaster())
            spell_hun_outland_venom::Update(hunter, GetTarget());
        else
            Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_outland_venom_debuff::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 459783 - Penetrating Shots
class spell_hun_penetrating_shots : public AuraScript
{
    void CalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* amountHolder = GetEffect(EFFECT_1))
        {
            float critChanceDone = GetUnitOwner()->GetUnitCriticalChanceDone(BASE_ATTACK);
            amount = CalculatePct(critChanceDone, amountHolder->GetAmount());
        }
    }

    void UpdatePeriodic(AuraEffect const* aurEff) const
    {
        if (AuraEffect* bonus = GetEffect(EFFECT_0))
            bonus->RecalculateAmount(aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_penetrating_shots::CalcAmount, EFFECT_0, SPELL_AURA_MOD_CRIT_DAMAGE_BONUS);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_penetrating_shots::UpdatePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 55709 - Pet Heart of the Phoenix
class spell_hun_pet_heart_of_the_phoenix : public SpellScript
{
    bool Load() override
    {
        if (!GetCaster()->IsPet())
            return false;
        return true;
    }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED, SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (Unit* owner = caster->GetOwner())
        {
            if (!caster->HasAura(SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF))
            {
                CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
                args.AddSpellBP0(100);
                owner->CastSpell(caster, SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED, args);
                caster->CastSpell(caster, SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF, true);
            }
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_pet_heart_of_the_phoenix::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 109215 Posthaste (attached to 781 - Disengage)
class spell_hun_posthaste : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_POSTHASTE_TALENT, SPELL_HUNTER_POSTHASTE_INCREASE_SPEED })
            && ValidateSpellEffect({ { SPELL_HUNTER_SLICKED_SHOES, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_POSTHASTE_TALENT);
    }

    void HandleAfterCast() const
    {
        bool const wasImpaired = GetCaster()->HasAuraWithMechanic((UI64LIT(1) << MECHANIC_SNARE) | (UI64LIT(1) << MECHANIC_ROOT));
        GetCaster()->RemoveMovementImpairingAuras(true);

        if (AuraEffect const* slickedShoes = GetCaster()->GetAuraEffect(SPELL_HUNTER_SLICKED_SHOES, EFFECT_0))
            if (wasImpaired && !GetCaster()->HasAuraWithMechanic((UI64LIT(1) << MECHANIC_SNARE) | (UI64LIT(1) << MECHANIC_ROOT)))
                GetCaster()->GetSpellHistory()->ModifyCooldown(GetSpellInfo(), -Milliseconds(slickedShoes->GetAmountAsInt()));

        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_POSTHASTE_INCREASE_SPEED, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_posthaste::HandleAfterCast);
    }
};

// 260240 - Precise Shots
class spell_hun_precise_shots : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_PRECISE_SHOTS });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActor(), SPELL_HUNTER_PRECISE_SHOTS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_precise_shots::HandleProc);
    }
};

// 260242 - Precise Shots (attached to 53351 - Kill Shot, 185358 - Arcane Shot, 257620 - Multi-Shot and 466930 - Black Arrow)
class spell_hun_precise_shots_consumption : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_PRECISE_SHOTS, SPELL_HUNTER_AIMED_SHOT })
            && ValidateSpellEffect({ { SPELL_HUNTER_FOCUSED_AIM, EFFECT_0 } });
    }

    void HandleOnCast()
    {
        _isEmpowered = GetCaster()->HasAura(SPELL_HUNTER_PRECISE_SHOTS);
    }

    void HandleHit() const
    {
        if (_isEmpowered && GetHitUnit() == GetExplTargetUnit())
            Hunter::RollMark(GetCaster(), GetHitUnit());
    }

    void HandleAfterCast() const
    {
        if (!_isEmpowered)
            return;

        Unit* hunter = GetCaster();
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_PRECISE_SHOTS);

        if (AuraEffect const* focusedAim = hunter->GetAuraEffect(SPELL_HUNTER_FOCUSED_AIM, EFFECT_0))
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_AIMED_SHOT, -Milliseconds(focusedAim->GetAmountAsInt()));

        Hunter::TriggerStargazer(hunter);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_precise_shots_consumption::HandleOnCast);
        AfterHit += SpellHitFn(spell_hun_precise_shots_consumption::HandleHit);
        AfterCast += SpellCastFn(spell_hun_precise_shots_consumption::HandleAfterCast);
    }

    bool _isEmpowered = false;
};

// 459794 - Quick Draw
class spell_hun_quick_draw : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_QUICK_DRAW_SPEED });
    }

    static void HandleProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActor(), SPELL_HUNTER_QUICK_DRAW_SPEED, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_quick_draw::HandleProc);
    }
};

// 1279347 - Quick Draw
class spell_hun_quick_draw_speed : public AuraScript
{
    static constexpr SpellEffectValue SpeedAmount = 5;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && spellInfo->GetEffect(EFFECT_0).IsAura(SPELL_AURA_MOD_INCREASE_SPEED);
    }

    void UpdateSpeed(AuraEffect const* /*aurEff*/) const
    {
        if (AuraEffect* speed = GetEffect(EFFECT_0))
            speed->ChangeAmount(speed->GetAmount() - SpeedAmount);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_quick_draw_speed::UpdateSpeed, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 257044 - Rapid Fire
class spell_hun_rapid_fire : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_RAPID_FIRE_DAMAGE, SPELL_HUNTER_SPOTTERS_MARK_RAPID_FIRE, SPELL_HUNTER_FOCUS_FIRE_BUFF })
            && ValidateSpellEffect
        ({
            { SPELL_HUNTER_TRICK_SHOTS_TALENT, EFFECT_4 },
            { SPELL_HUNTER_ASPECT_OF_THE_HYDRA, EFFECT_0 },
            { SPELL_HUNTER_SOUL_DRINKER, EFFECT_3 },
            { SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP, EFFECT_1 }
        });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* hunter = GetCaster();
        if (!hunter || !hunter->HasAura(SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP))
            return;

        // the chance is granted by Soul Drinker
        if (roll_chance(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_DEATHBLOW_MARKSMANSHIP, GetCastDifficulty())->GetEffect(EFFECT_1).CalcValue(hunter)))
            Hunter::TriggerDeathblow(hunter);
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* hunter = GetCaster();
        if (!hunter)
            return;

        Shoot(hunter, GetTarget(), { });
        for (auto const& [target, modifiers] : Hunter::SelectShotTargets(hunter, GetTarget(), EFFECT_2, EFFECT_4))
            Shoot(hunter, target, modifiers);
    }

    void Shoot(Unit* hunter, Unit* target, HunterShotModifiers modifiers)
    {
        // the mark is consumed by the first shot but affects the whole channel
        if (AuraEffect const* mark = target->GetAuraEffect(SPELL_HUNTER_SPOTTERS_MARK_RAPID_FIRE, EFFECT_0, hunter->GetGUID()))
        {
            _markedTargets[target->GetGUID()] = mark->GetAmount();
            target->RemoveAurasDueToSpell(SPELL_HUNTER_SPOTTERS_MARK_RAPID_FIRE, hunter->GetGUID());
        }

        if (float const* markPct = Trinity::Containers::MapGetValuePtr(_markedTargets, target->GetGUID()))
            AddPct(modifiers.DamagePct, *markPct);

        hunter->CastSpell(target, SPELL_HUNTER_RAPID_FIRE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .CustomArg = modifiers
        });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Unit* hunter = GetCaster())
        {
            Hunter::ConsumeTrickShots(hunter);
            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_FOCUS_FIRE_BUFF);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_rapid_fire::HandleApply, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_rapid_fire::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_rapid_fire::HandleRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    std::unordered_map<ObjectGuid, float> _markedTargets;
};

// 257045 - Rapid Fire Damage
class spell_hun_rapid_fire_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_RAPID_FIRE_ENERGIZE, SPELL_HUNTER_AIMED_SHOT })
            && ValidateSpellEffect({ { SPELL_HUNTER_TAKE_AIM, EFFECT_1 } });
    }

    void HandleOnCast() const
    {
        Unit* hunter = GetCaster();
        if (HunterShotModifiers const* modifiers = Hunter::GetShotModifiers(GetSpell()); modifiers && modifiers->IsAdditional)
            return;

        hunter->CastSpell(nullptr, SPELL_HUNTER_RAPID_FIRE_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        if (AuraEffect const* takeAim = hunter->GetAuraEffect(SPELL_HUNTER_TAKE_AIM, EFFECT_1))
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_AIMED_SHOT, -Milliseconds(takeAim->GetAmountAsInt()));
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (HunterShotModifiers const* modifiers = Hunter::GetShotModifiers(GetSpell()))
            ApplyPct(pctMod, modifiers->DamagePct);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_rapid_fire_damage::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_hun_rapid_fire_damage::CalculateDamage);
    }
};

// 186270 - Raptor Strike
// 265189 - Raptor Strike (Aspect of the Eagle)
// 1262293 - Raptor Swipe
class spell_hun_raptor_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_RAPTOR_SWIPE_BUFF, SPELL_HUNTER_MONGOOSE_FURY, SPELL_HUNTER_WALLOP_BUFF })
            && ValidateSpellEffect
        ({
            { SPELL_HUNTER_RAPTOR_SWIPE_TALENT_1, EFFECT_0 },
            { SPELL_HUNTER_RAPTOR_SWIPE_TALENT_2, EFFECT_1 },
            { SPELL_HUNTER_RAPTOR_SWIPE_TALENT_3, EFFECT_1 }
        });
    }

    bool IsSwipe() const
    {
        return GetSpellInfo()->Id == SPELL_HUNTER_RAPTOR_SWIPE;
    }

    void HandleOnCast()
    {
        _primaryTarget = GetExplTargetUnit() ? GetExplTargetUnit() : Hunter::GetAttackTarget(GetCaster());
        if (!IsSwipe())
            return;

        if (_primaryTarget && GetCaster()->HasAura(SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF))
            if (AuraEffect const* raptorSwipe = GetCaster()->GetAuraEffect(SPELL_HUNTER_RAPTOR_SWIPE_TALENT_3, EFFECT_1))
                Hunter::CastStrikeAsOne(GetCaster(), _primaryTarget, raptorSwipe->GetAmount());
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* victim, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (IsSwipe() && victim == _primaryTarget)
            if (AuraEffect const* raptorSwipe = GetCaster()->GetAuraEffect(SPELL_HUNTER_RAPTOR_SWIPE_TALENT_2, EFFECT_1))
                AddPct(pctMod, raptorSwipe->GetAmount());
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        hunter->RemoveAurasDueToSpell(SPELL_HUNTER_WALLOP_BUFF);

        if (hunter->HasAura(SPELL_HUNTER_MONGOOSE_FURY_TALENT))
            Hunter::GainMongooseFury(hunter);

        Hunter::ReduceHowlCooldown(hunter, EFFECT_3);

        if (IsSwipe())
            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_RAPTOR_SWIPE_BUFF);
        else if (AuraEffect const* raptorSwipe = Coalesce<AuraEffect const>(
            hunter->GetAuraEffect(SPELL_HUNTER_RAPTOR_SWIPE_TALENT_3, EFFECT_0), hunter->GetAuraEffect(SPELL_HUNTER_RAPTOR_SWIPE_TALENT_1, EFFECT_0)))
        {
            if (roll_chance(raptorSwipe->GetAmount()))
                hunter->CastSpell(hunter, SPELL_HUNTER_RAPTOR_SWIPE_BUFF, TRIGGERED_FULL_MASK);
        }
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_hun_raptor_strike::HandleOnCast);
        CalcDamage += SpellCalcDamageFn(spell_hun_raptor_strike::CalculateDamage);
        AfterCast += SpellCastFn(spell_hun_raptor_strike::HandleAfterCast);
    }

    Unit* _primaryTarget = nullptr;
};

// 385539 - Rejuvenating Wind
class spell_hun_rejuvenating_wind : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_REJUVENATING_WIND_HEAL, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_HUNTER_REJUVENATING_WIND_HEAL, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& /*procEvent*/)
    {
        PreventDefaultAction();

        Unit* caster = GetTarget();

        uint32 ticks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_REJUVENATING_WIND_HEAL, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
        SpellEffectValue heal = CalculatePct(caster->GetMaxHealth(), aurEff->GetAmount()) / ticks;

        caster->CastSpell(caster, SPELL_HUNTER_REJUVENATING_WIND_HEAL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, heal } }
        });
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_hun_rejuvenating_wind::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 471999 - Rend Flesh
class spell_hun_rend_flesh : public AuraScript
{
    void CalculateDamage(AuraEffect const* /*aurEff*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        // Mastery: Spirit Bond increases damage of this bleed as both hunter's and pet's ability
        Unit const* bear = GetCaster();
        if (Unit const* hunter = bear ? bear->GetOwner() : nullptr)
            if (AuraEffect const* spiritBond = hunter->GetAuraEffect(SPELL_HUNTER_SPIRIT_BOND, EFFECT_2))
                AddPct(pctMod, spiritBond->GetAmount());
    }

    void Register() override
    {
        DoEffectCalcDamageAndHealing += AuraEffectCalcDamageFn(spell_hun_rend_flesh::CalculateDamage, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 53480 - Roar of Sacrifice
class spell_hun_roar_of_sacrifice : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROAR_OF_SACRIFICE_TRIGGERED });
    }

    bool CheckProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        DamageInfo* damageInfo = eventInfo.GetDamageInfo();
        if (!damageInfo || !(damageInfo->GetSchoolMask() & aurEff->GetMiscValue()))
            return false;

        if (!GetCaster())
            return false;

        return true;
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        CastSpellExtraArgs args(aurEff);
        args.AddSpellBP0(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount()));
        eventInfo.GetActor()->CastSpell(GetCaster(), SPELL_ROAR_OF_SACRIFICE_TRIGGERED, args);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_hun_roar_of_sacrifice::CheckProc, EFFECT_1, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_hun_roar_of_sacrifice::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 1253831 - Sanctified Armaments
class spell_hun_sanctified_armaments : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_SANCTIFIED_ARMAMENTS_DAMAGE, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_HUNTER_SANCTIFIED_ARMAMENTS_DAMAGE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        if (!eventInfo.GetDamageInfo())
            return;

        SpellEffIndex effIndex = Hunter::GetSpecialization(GetTarget()) == ChrSpecialization::HunterMarksmanship ? EFFECT_0 : EFFECT_1;
        uint32 ticks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_SANCTIFIED_ARMAMENTS_DAMAGE, GetCastDifficulty())->GetEffect(EFFECT_0).GetPeriodicTickCount();
        SpellEffectValue damage = CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), GetEffect(effIndex)->GetAmount()) / ticks;
        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_SANCTIFIED_ARMAMENTS_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_FULL_MASK,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_sanctified_armaments::HandleProc);
    }
};

// 37506 - Scatter Shot
class spell_hun_scatter_shot : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_PLAYER;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Player* caster = GetCaster()->ToPlayer();
        // break Auto Shot and autohit
        caster->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
        caster->AttackStop();
        caster->SendAttackSwingCancelAttack();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hun_scatter_shot::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 459455 - Scout's Instincts (attached to 186257 - Aspect of the Cheetah)
class spell_hun_scouts_instincts : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_SCOUTS_INSTINCTS })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && spellInfo->GetEffect(EFFECT_1).IsAura(SPELL_AURA_SPEED_LIMIT_MIN_PCT);
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_HUNTER_SCOUTS_INSTINCTS);
    }

    static void HandleMinSpeed(SpellScript const&, WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_hun_scouts_instincts::HandleMinSpeed, EFFECT_1, TARGET_UNIT_CASTER);
    }
};

// 459533 - Scrappy
class spell_hun_scrappy : public AuraScript
{
    static constexpr std::array<uint32, 3> AffectedSpellIds = { SPELL_HUNTER_BINDING_SHOT, SPELL_HUNTER_INTIMIDATION, SPELL_HUNTER_INTIMIDATION_MARKSMANSHIP };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(AffectedSpellIds);
    }

    void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/) const
    {
        for (uint32 spellId : AffectedSpellIds)
            GetTarget()->GetSpellHistory()->ModifyCooldown(spellId, -Milliseconds(aurEff->GetAmountAsInt()));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_hun_scrappy::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 468695 - Snakeskin Quiver
class spell_hun_snakeskin_quiver : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_COBRA_SHOT });
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_COBRA_SHOT, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_hun_snakeskin_quiver::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 467644 - The Bell Tolls
// 472357 - Better Together
// 472660 - No Mercy
// 1264781 - Lethal Barbs
// 1267003 - Precision Strikes
class spell_hun_specialization_dependent_bonus : public AuraScript
{
    struct BonusInfo
    {
        uint32 SpellId;
        uint32 RangedEffectMask;                            // Beast Mastery (and Marksmanship)
        uint32 OtherEffectMask;
        bool MarksmanshipIsRanged;
    };

    // the client describes different effects for each specialization, but all of them are active in spell data
    static constexpr std::array<BonusInfo, 5> Bonuses =
    { {
        { SPELL_HUNTER_PRECISION_STRIKES, 0x1, 0x2, true },
        { SPELL_HUNTER_LETHAL_BARBS, 0x3, 0x5, true },
        { SPELL_HUNTER_BETTER_TOGETHER, 0x9, 0x6, false },
        { SPELL_HUNTER_NO_MERCY, 0x1, 0x2, false },
        { SPELL_HUNTER_THE_BELL_TOLLS, 0x6, 0x9, false }
    } };

    void CalcAmount(AuraEffect const* aurEff, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        auto itr = std::ranges::find(Bonuses, GetId(), &BonusInfo::SpellId);
        if (itr == Bonuses.end())
            return;

        ChrSpecialization specialization = Hunter::GetSpecialization(GetUnitOwner());
        bool ranged = specialization == ChrSpecialization::HunterBeastMastery
            || (itr->MarksmanshipIsRanged && specialization == ChrSpecialization::HunterMarksmanship);

        if (!((ranged ? itr->RangedEffectMask : itr->OtherEffectMask) & (1 << aurEff->GetEffIndex())))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_specialization_dependent_bonus::CalcAmount, EFFECT_ALL, SPELL_AURA_ANY);
    }
};

// 263135 - Mastery: Spirit Bond
class spell_hun_spirit_bond : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_SPIRIT_BOND_BUFF }) && ValidateSpellEffect({ { spellInfo->Id, EFFECT_6 } });
    }

    void HandleHeartbeat() const
    {
        Unit* hunter = GetUnitOwner();
        Guardian const* pet = Hunter::GetCalledPet(hunter);
        if (pet && hunter->IsWithinDistInMap(pet, GetEffectInfo(EFFECT_6).CalcValue(hunter)))
        {
            if (!hunter->HasAura(SPELL_HUNTER_SPIRIT_BOND_BUFF) || !pet->HasAura(SPELL_HUNTER_SPIRIT_BOND_BUFF))
                hunter->CastSpell(hunter, SPELL_HUNTER_SPIRIT_BOND_BUFF, TRIGGERED_FULL_MASK);
        }
        else
        {
            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_SPIRIT_BOND_BUFF);
            for (Guardian* formerPet : Hunter::GetStabledPets(hunter))
                formerPet->RemoveAurasDueToSpell(SPELL_HUNTER_SPIRIT_BOND_BUFF);
        }
    }

    void Register() override
    {
        OnHeartbeat += AuraHeartbeatFn(spell_hun_spirit_bond::HandleHeartbeat);
    }
};

// 1258344 - Stampede
class spell_hun_stampede : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_STAMPEDE_DAMAGE });
    }

    void HandleHit() const;

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_stampede::HandleHit);
    }
};

// 1258344 - Stampede
class spell_hun_stampede_aura : public AuraScript
{
    static constexpr float StampedeRadius = 10.0f;
    // beasts of each wave reach the target one after another
    static constexpr std::array<Milliseconds, 3> HitDelays = { 0ms, 300ms, 600ms };

    static constexpr AreaTriggerCreatePropertiesId BeastAreaTrigger = { .Id = 5754, .IsCustom = false };
    static constexpr std::array<uint32, 3> BeastVisuals = { SPELL_HUNTER_STAMPEDE_BEAST_1, SPELL_HUNTER_STAMPEDE_BEAST_2, SPELL_HUNTER_STAMPEDE_BEAST_3 };
    static constexpr Milliseconds BeastInterval = 250ms;
    static constexpr Milliseconds BeastDuration = 2500ms;
    static constexpr float BeastSpeed = 24.0f;
    static constexpr float BeastStartDistance = 4.0f;   // behind the hunter

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(BeastVisuals);
    }

    // a beast that runs from behind the hunter through the target, only a visual
    static void SendBeast(Unit* hunter, Position const& target, uint32 visualSpellId)
    {
        SpellInfo const* visual = sSpellMgr->AssertSpellInfo(visualSpellId, DIFFICULTY_NONE);
        float angle = hunter->GetExactDist2d(target) > 1.0f ? hunter->GetAbsoluteAngle(target) : hunter->GetOrientation();
        float side = frand(-5.0f, 5.0f);

        auto getPoint = [&](float distance)
        {
            Position point = hunter->GetPosition();
            point.m_positionX += std::cos(angle) * distance - std::sin(angle) * side;
            point.m_positionY += std::sin(angle) * distance + std::cos(angle) * side;
            point.SetOrientation(angle);
            hunter->UpdateAllowedPositionZ(point.m_positionX, point.m_positionY, point.m_positionZ);
            return point;
        };

        Position start = getPoint(-BeastStartDistance);
        AreaTrigger* beast = AreaTrigger::CreateAreaTrigger(BeastAreaTrigger, start, BeastDuration.count(), hunter, nullptr,
            { hunter->GetCastSpellXSpellVisualId(visual), 0 }, visual);
        if (!beast)
            return;

        beast->InitSplineAlongGround(angle, BeastSpeed * FloatMilliseconds(BeastDuration).count() / float(IN_MILLISECONDS), BeastSpeed, false);
    }

    void SendBeasts(Unit* hunter, Unit const* target) const
    {
        // the last wave has no other wave behind it
        uint32 count = GetDuration() > 1000 ? 8 : 4;
        for (uint32 i = 0; i < count; ++i)
            hunter->m_Events.AddEventAtOffset([hunter, position = target->GetPosition(), visual = BeastVisuals[i % BeastVisuals.size()]]
            {
                SendBeast(hunter, position, visual);
            }, BeastInterval * i);
    }

    // the first wave is the extra initial tick
    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Unit* hunter = GetUnitOwner();
        Unit* target = ObjectAccessor::GetUnit(*hunter, _targetGUID);
        if (!target || !target->IsAlive())
            target = Hunter::GetAttackTarget(hunter);

        if (!target)
            return;

        SendBeasts(hunter, target);

        Milliseconds arrival(int32((hunter->GetExactDist2d(target) + BeastStartDistance) / BeastSpeed * IN_MILLISECONDS));
        for (Milliseconds delay : HitDelays)
            hunter->m_Events.AddEventAtOffset([hunter, position = target->GetPosition()]
            {
                std::vector<Unit*> targets;
                Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(hunter, hunter, 100.0f);
                Trinity::UnitListSearcher searcher(hunter, targets, check);
                Cell::VisitAllObjects(hunter, searcher, 100.0f);
                for (Unit* enemy : targets)
                    if (enemy->IsWithinDist3d(&position, StampedeRadius + enemy->GetCombatReach()) && hunter->IsValidAttackTarget(enemy))
                        hunter->CastSpell(enemy, SPELL_HUNTER_STAMPEDE_DAMAGE, TRIGGERED_FULL_MASK);
            }, arrival + delay);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_stampede_aura::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }

    ObjectGuid _targetGUID;

public:
    void SetTarget(ObjectGuid const& targetGUID)
    {
        _targetGUID = targetGUID;
    }
};

void spell_hun_stampede::HandleHit() const
{
    ObjectGuid const* targetGUID = std::any_cast<ObjectGuid>(&GetSpell()->m_customArg);
    if (!targetGUID)
        return;

    if (Aura const* aura = GetCaster()->GetAura(GetSpellInfo()->Id))
        if (spell_hun_stampede_aura* script = aura->GetScript<spell_hun_stampede_aura>())
            script->SetTarget(*targetGUID);
}

// 56641 - Steady Shot
class spell_hun_steady_shot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_STEADY_SHOT_FOCUS, SPELL_HUNTER_AIMED_SHOT, SPELL_HUNTER_MARKSMANSHIP_HUNTER_AURA });
    }

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_PLAYER;
    }

    void HandleOnHit() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_STEADY_SHOT_FOCUS, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        if (GetCaster()->HasAura(SPELL_HUNTER_MARKSMANSHIP_HUNTER_AURA))
            GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_AIMED_SHOT, Milliseconds(-GetEffectInfo(EFFECT_1).CalcValueAsInt()));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hun_steady_shot::HandleOnHit);
    }
};

// 201754 - Stomp
class spell_hun_stomp : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_T38_4P_BEAST_MASTERY, SPELL_HUNTER_COBRA_FANG });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (float const* effectiveness = std::any_cast<float>(&GetSpell()->m_customArg))
            ApplyPct(pctMod, *effectiveness);
    }

    void HandleAfterCast() const
    {
        if (Unit* hunter = GetCaster()->GetOwner())
            if (hunter->HasAura(SPELL_HUNTER_T38_4P_BEAST_MASTERY) && GetUnitTargetCountForEffect(EFFECT_0) > 0)
                hunter->CastSpell(hunter, SPELL_HUNTER_COBRA_FANG, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_stomp::CalculateDamage);
        AfterCast += SpellCastFn(spell_hun_stomp::HandleAfterCast);
    }
};

// 260367 - Streamline (attached to 257044 - Rapid Fire)
class spell_hun_streamline : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_STREAMLINE_TALENT, SPELL_HUNTER_STREAMLINE_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_HUNTER_STREAMLINE_TALENT);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_HUNTER_STREAMLINE_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_streamline::HandleAfterCast);
    }
};

// 1251779 - Strike as One
class spell_hun_strike_as_one : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_SIC_EM, SPELL_HUNTER_SIC_EM_DAMAGE })
            && ValidateSpellEffect({ { SPELL_HUNTER_TWO_AGAINST_MANY, EFFECT_1 } });
    }

    void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (float const* damagePct = std::any_cast<float>(&GetSpell()->m_customArg))
            ApplyPct(pctMod, *damagePct);

        if (Unit const* hunter = GetCaster()->GetOwner())
            if (AuraEffect const* twoAgainstMany = hunter->GetAuraEffect(SPELL_HUNTER_TWO_AGAINST_MANY, EFFECT_1))
                AddPct(pctMod, twoAgainstMany->GetAmount() * std::max<int64>(GetUnitTargetCountForEffect(spellEffectInfo.EffectIndex) - 1, 0));
    }

    void HandleHit() const
    {
        Unit const* hunter = GetCaster()->GetOwner();
        if (hunter && IsHitCrit() && hunter->HasAura(SPELL_HUNTER_SIC_EM))
            GetCaster()->CastSpell(GetHitUnit(), SPELL_HUNTER_SIC_EM_DAMAGE, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_strike_as_one::CalculateDamage);
        AfterHit += SpellHitFn(spell_hun_strike_as_one::HandleHit);
    }
};

// 391559 - Surging Shots
class spell_hun_surging_shots : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_RAPID_FIRE, SPELL_HUNTER_SURGING_SHOTS_ACTION_BAR_GLOW, SPELL_HUNTER_FOCUS_FIRE, SPELL_HUNTER_FOCUS_FIRE_BUFF });
    }

    static bool RollProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& /*procInfo*/)
    {
        return roll_chance(aurEff->GetAmount());
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        Unit* caster = eventInfo.GetActor();
        caster->GetSpellHistory()->ResetCooldown(SPELL_HUNTER_RAPID_FIRE, true);
        caster->CastSpell(caster, SPELL_HUNTER_SURGING_SHOTS_ACTION_BAR_GLOW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        if (caster->HasAura(SPELL_HUNTER_FOCUS_FIRE))
            caster->CastSpell(caster, SPELL_HUNTER_FOCUS_FIRE_BUFF, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_hun_surging_shots::RollProc, EFFECT_2, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_hun_surging_shots::HandleProc, EFFECT_2, SPELL_AURA_DUMMY);
    }
};

// 264735 - Survival of the Fittest
class spell_hun_survival_of_the_fittest : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_SMOKE_SCREEN, EFFECT_1 }, { SPELL_HUNTER_EXHILARATION, EFFECT_0 } });
    }

    void HandleSmokeScreen() const
    {
        Unit* hunter = GetCaster();
        AuraEffect const* smokeScreen = hunter->GetAuraEffect(SPELL_HUNTER_SMOKE_SCREEN, EFFECT_1);
        if (!smokeScreen || GetTriggeringSpell())
            return;

        SpellEffectValue heal = CalculatePct(sSpellMgr->AssertSpellInfo(SPELL_HUNTER_EXHILARATION, DIFFICULTY_NONE)->GetEffect(EFFECT_0).CalcValue(hunter), smokeScreen->GetAmount());
        hunter->CastSpell(hunter, SPELL_HUNTER_EXHILARATION, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_IGNORE_GCD | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD | TRIGGERED_IGNORE_POWER_COST | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, heal } }
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_survival_of_the_fittest::HandleSmokeScreen);
    }
};

// 394366 - Find The Mark
class spell_hun_t29_2p_marksmanship_bonus : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_T29_2P_MARKSMANSHIP_DAMAGE, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_HUNTER_T29_2P_MARKSMANSHIP_DAMAGE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* caster = eventInfo.GetActor();
        uint32 ticks = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_T29_2P_MARKSMANSHIP_DAMAGE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
        SpellEffectValue damage = CalculatePct(eventInfo.GetDamageInfo()->GetOriginalDamage(), aurEff->GetAmount()) / ticks;

        caster->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_T29_2P_MARKSMANSHIP_DAMAGE, CastSpellExtraArgs(aurEff)
            .SetTriggeringSpell(eventInfo.GetProcSpell())
            .AddSpellMod(SPELLVALUE_BASE_POINT0, damage));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_hun_t29_2p_marksmanship_bonus::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 67151 - Item - Hunter T9 4P Bonus (Steady Shot)
class spell_hun_t9_4p_bonus : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_T9_4P_GREATNESS });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (eventInfo.GetActor()->GetTypeId() == TYPEID_PLAYER && eventInfo.GetActor()->ToPlayer()->GetPet())
            return true;
        return false;
    }

    void HandleProc(AuraEffect* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* caster = eventInfo.GetActor();

        caster->CastSpell(caster->ToPlayer()->GetPet(), SPELL_HUNTER_T9_4P_GREATNESS, aurEff);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_t9_4p_bonus::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_t9_4p_bonus::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 1250646 - Takedown
class spell_hun_takedown : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_TAKEDOWN_DAMAGE,
            SPELL_HUNTER_TAKEDOWN_PET_DAMAGE,
            SPELL_HUNTER_TAKEDOWN_ENERGIZE,
            SPELL_HUNTER_STAMPEDE_READY,
            SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE
        });
    }

    SpellCastResult CheckPet() const
    {
        return Hunter::GetCalledPet(GetCaster()) ? SPELL_CAST_OK : SPELL_FAILED_NO_PET;
    }

    // damage benefits from the buff applied by this spell
    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        hunter->CastSpell(hunter, SPELL_HUNTER_TAKEDOWN_ENERGIZE, TRIGGERED_FULL_MASK);

        // one of the stacks is consumed right away
        if (AuraEffect const* twinFangs = hunter->GetAuraEffect(SPELL_HUNTER_TWIN_FANGS, EFFECT_0))
            Hunter::GainTipOfTheSpear(hunter, twinFangs->GetAmountAsInt());

        if (hunter->HasAura(SPELL_HUNTER_LUNAR_CALLING))
            Hunter::ApplyMark(hunter, target);

        Hunter::LeapTo(hunter, target);
        hunter->CastSpell(target, SPELL_HUNTER_TAKEDOWN_DAMAGE, TRIGGERED_FULL_MASK);

        if (Guardian* pet = Hunter::GetCalledPet(hunter))
        {
            pet->RemoveMovementImpairingAuras(true);
            if (pet->IsAIEnabled() && pet->GetVictim() != target)
                pet->AI()->AttackStart(target);

            Hunter::LeapTo(pet, target);
            pet->CastSpell(target, SPELL_HUNTER_TAKEDOWN_PET_DAMAGE, TRIGGERED_FULL_MASK);
        }

        if (hunter->HasAura(SPELL_HUNTER_STAMPEDE))
        {
            hunter->CastSpell(hunter, SPELL_HUNTER_STAMPEDE_READY, TRIGGERED_FULL_MASK);
            Hunter::GrantHowlOfThePackLeader(hunter);
        }

        if (hunter->HasAura(SPELL_HUNTER_MOONLIGHT_CHAKRAM_TALENT))
            Hunter::ReplaceAbility(hunter, SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE, SPELL_HUNTER_TAKEDOWN);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_takedown::CheckPet);
        AfterCast += SpellCastFn(spell_hun_takedown::HandleAfterCast);
    }
};

// 1253859 - Takedown
// 1253862 - Takedown (Pet)
class spell_hun_takedown_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        // the main target is always hit
        uint32 maxTargets = GetSpellValue()->MaxAffectedTargets;
        if (!maxTargets || targets.size() <= maxTargets)
            return;

        WorldLocation const* center = GetExplTargetDest();
        targets.sort([&](WorldObject const* left, WorldObject const* right)
        {
            return left->GetExactDistSq(center) < right->GetExactDistSq(center);
        });
        targets.resize(maxTargets);
    }

    void PreventEnergize(SpellEffIndex effIndex)
    {
        // focus of both is granted by 1258571
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_takedown_damage::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        if (m_scriptSpellId == SPELL_HUNTER_TAKEDOWN_PET_DAMAGE)
            OnEffectHitTarget += SpellEffectFn(spell_hun_takedown_damage::PreventEnergize, EFFECT_1, SPELL_EFFECT_ENERGIZE);
    }
};

// 1515 - Tame Beast
class spell_hun_tame_beast : public SpellScript
{
    static constexpr uint32 CallPetSpellIds[MAX_ACTIVE_PETS] =
    {
        883,
        83242,
        83243,
        83244,
        83245,
    };

    SpellCastResult CheckCast()
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return SPELL_FAILED_DONT_REPORT;

        if (!GetExplTargetUnit())
            return SPELL_FAILED_BAD_IMPLICIT_TARGETS;

        if (Creature* target = GetExplTargetUnit()->ToCreature())
        {
            if (target->GetLevelForTarget(caster) > caster->GetLevel())
                return SPELL_FAILED_HIGHLEVEL;

            // use SMSG_PET_TAME_FAILURE?
            if (!target->GetCreatureTemplate()->IsTameable(caster->CanTameExoticPets(), target->GetCreatureDifficulty()))
                return SPELL_FAILED_BAD_TARGETS;

            if (PetStable const* petStable = caster->GetPetStable())
            {
                if (petStable->CurrentPetIndex)
                    return SPELL_FAILED_ALREADY_HAVE_SUMMON;

                auto freeSlotItr = std::find_if(petStable->ActivePets.begin(), petStable->ActivePets.end(), [](Optional<PetStable::PetInfo> const& petInfo)
                {
                    return !petInfo.has_value();
                });

                if (freeSlotItr == petStable->ActivePets.end())
                {
                    caster->SendTameFailure(PetTameResult::TooMany);
                    return SPELL_FAILED_DONT_REPORT;
                }

                // Check for known Call Pet X spells
                std::size_t freeSlotIndex = std::distance(petStable->ActivePets.begin(), freeSlotItr);
                if (!caster->HasSpell(CallPetSpellIds[freeSlotIndex]))
                {
                    caster->SendTameFailure(PetTameResult::TooMany);
                    return SPELL_FAILED_DONT_REPORT;
                }
            }

            if (!caster->GetCharmedGUID().IsEmpty())
                return SPELL_FAILED_ALREADY_HAVE_CHARM;

            if (!target->GetOwnerGUID().IsEmpty())
            {
                caster->SendTameFailure(PetTameResult::CreatureAlreadyOwned);
                return SPELL_FAILED_DONT_REPORT;
            }
        }
        else
            return SPELL_FAILED_BAD_IMPLICIT_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_tame_beast::CheckCast);
    }
};

// 187700 - Tar Trap
// 4436 - AreatriggerId
struct areatrigger_hun_tar_trap : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->HasAura(SPELL_HUNTER_ENTRAPMENT_TALENT))
                caster->CastSpell(at->GetPosition(), SPELL_HUNTER_ENTRAPMENT_ROOT, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
                caster->CastSpell(unit, SPELL_HUNTER_TAR_TRAP_SLOW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(SPELL_HUNTER_TAR_TRAP_SLOW, at->GetCasterGuid());
    }
};

// 187699 - Tar Trap
// 4435 - AreatriggerId
struct areatrigger_hun_tar_trap_activate : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
            {
                caster->CastSpell(at->GetPosition(), SPELL_HUNTER_TAR_TRAP_AREATRIGGER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                at->Remove();
            }
        }
    }
};

// 474456 - Tenacious
class spell_hun_tenacious : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_AIR_SUPERIORITY });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_AIR_SUPERIORITY, TRIGGERED_FULL_MASK);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_AIR_SUPERIORITY);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hun_tenacious::HandleApply, EFFECT_0, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_tenacious::HandleRemove, EFFECT_0, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 471366 - Tensile Bowstring (attached to 288613 - Trueshot)
class spell_hun_tensile_bowstring : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_TENSILE_BOWSTRING, EFFECT_1 } });
    }

    void CalcCastTimeReduction(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* tensileBowstring = GetUnitOwner()->GetAuraEffect(SPELL_HUNTER_TENSILE_BOWSTRING, EFFECT_0))
            amount = -tensileBowstring->GetAmount();
    }

    void CalcPowerCostReduction(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* tensileBowstring = GetUnitOwner()->GetAuraEffect(SPELL_HUNTER_TENSILE_BOWSTRING, EFFECT_1))
            amount = -tensileBowstring->GetAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_tensile_bowstring::CalcCastTimeReduction, EFFECT_5, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_tensile_bowstring::CalcPowerCostReduction, EFFECT_6, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 260286 - Tip of the Spear (attached to 186270 - Raptor Strike, 193265 - Hatchet Toss, 265189 - Raptor Strike, 1253859 - Takedown and 1262293 - Raptor Swipe)
class spell_hun_tip_of_the_spear_consumption : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_TIP_OF_THE_SPEAR_BUFF, SPELL_HUNTER_STRIKE_AS_ONE_DAMAGE });
    }

    void HandleHit()
    {
        // damage is already calculated for every target
        if (std::exchange(_consumed, true))
            return;

        Hunter::ConsumeTipOfTheSpear(GetCaster(), GetExplTargetUnit() ? GetExplTargetUnit() : GetHitUnit());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_hun_tip_of_the_spear_consumption::HandleHit);
    }

    bool _consumed = false;
};

// 199921 - Trailblazer
class spell_hun_trailblazer : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_TRAILBLAZER });
    }

    static void CalcPeriodic(AuraScript const&, AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 3 * IN_MILLISECONDS;
    }

    void HandleDummyTick(AuraEffect const* /*aurEff*/) const
    {
        Unit* caster = GetTarget();

        if (!caster->HasAura(SPELL_HUNTER_TRAILBLAZER))
            caster->CastSpell(caster, SPELL_HUNTER_TRAILBLAZER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    static void HandleProc(AuraScript const&, AuraEffect* aurEff, ProcEventInfo const& eventInfo)
    {
        aurEff->ResetPeriodic(true);
        eventInfo.GetActor()->RemoveAurasDueToSpell(SPELL_HUNTER_TRAILBLAZER);
    }

    void HandleOnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_TRAILBLAZER);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_hun_trailblazer::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_trailblazer::HandleDummyTick, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_hun_trailblazer::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_trailblazer::HandleOnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 19801 - Tranquilizing Shot
class spell_hun_tranquilizing_shot : public SpellScript
{
    static constexpr float KodoRadius = 10.0f;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_DEVILSAUR_TRANQUILIZER, EFFECT_0 }, { SPELL_HUNTER_KODO_TRANQUILIZER, EFFECT_2 } });
    }

    void HandleEnrageDispel(SpellEffIndex /*effIndex*/)
    {
        _enrageDispelled = true;
    }

    void HandleMagicDispel(SpellEffIndex /*effIndex*/)
    {
        _magicDispelled = true;
    }

    void HandleAfterHit() const
    {
        Unit* hunter = GetCaster();
        Unit* mainTarget = GetHitUnit();

        if (AuraEffect const* devilsaur = hunter->GetAuraEffect(SPELL_HUNTER_DEVILSAUR_TRANQUILIZER, EFFECT_0))
            if (_enrageDispelled && !_magicDispelled)
                hunter->GetSpellHistory()->ModifyCooldown(GetSpellInfo(), -Seconds(devilsaur->GetAmountAsInt()));

        AuraEffect const* kodo = hunter->GetAuraEffect(SPELL_HUNTER_KODO_TRANQUILIZER, EFFECT_0);
        AuraEffect const* kodoTargets = hunter->GetAuraEffect(SPELL_HUNTER_KODO_TRANQUILIZER, EFFECT_2);
        if (!kodo || !kodoTargets)
            return;

        std::vector<Unit*> targets;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(mainTarget, hunter, KodoRadius);
        Trinity::UnitListSearcher searcher(mainTarget, targets, check);
        Cell::VisitAllObjects(mainTarget, searcher, KodoRadius);

        int32 remainingTargets = kodoTargets->GetAmountAsInt();
        for (Unit* target : targets)
        {
            if (remainingTargets <= 0)
                break;

            // enemies that are not fighting the hunter are left alone
            if (target == mainTarget || !target->IsInCombatWith(hunter) || !hunter->IsValidAttackTarget(target))
                continue;

            DispelChargesList dispelList;
            target->GetDispellableAuraList(hunter, SpellInfo::GetDispelMask(DISPEL_MAGIC), dispelList);
            if (dispelList.empty())
                continue;

            for (int32 i = 0; i < kodo->GetAmountAsInt() && !dispelList.empty(); ++i)
            {
                auto itr = dispelList.begin() + urand(0, dispelList.size() - 1);
                Aura const* aura = itr->GetAura();
                target->RemoveAurasDueToSpellByDispel(aura->GetId(), GetSpellInfo()->Id, aura->GetCasterGUID(), hunter,
                    aura->GetSpellInfo()->HasAttribute(SPELL_ATTR1_DISPEL_ALL_STACKS) ? itr->GetDispelCharges() : 1);
                dispelList.erase(itr);
            }

            --remainingTargets;
        }
    }

    void Register() override
    {
        OnEffectSuccessfulDispel += SpellEffectFn(spell_hun_tranquilizing_shot::HandleEnrageDispel, EFFECT_0, SPELL_EFFECT_DISPEL);
        OnEffectSuccessfulDispel += SpellEffectFn(spell_hun_tranquilizing_shot::HandleMagicDispel, EFFECT_1, SPELL_EFFECT_DISPEL);
        AfterHit += SpellHitFn(spell_hun_tranquilizing_shot::HandleAfterHit);
    }

    bool _enrageDispelled = false;
    bool _magicDispelled = false;
};

// 288613 - Trueshot
class spell_hun_trueshot : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_WITHERING_FIRE_BUFF, SPELL_HUNTER_DARK_MINION_SUMMON, SPELL_HUNTER_WAILING_ARROW_OVERRIDE, SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE });
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        Unit* target = Hunter::GetAttackTarget(hunter);

        if (hunter->HasAura(SPELL_HUNTER_WITHERING_FIRE))
        {
            CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
            if (Aura const* trueshot = hunter->GetAura(GetSpellInfo()->Id))
                args.AddSpellMod(SPELLVALUE_DURATION, trueshot->GetDuration());

            hunter->CastSpell(hunter, SPELL_HUNTER_WITHERING_FIRE_BUFF, args);
            Hunter::TriggerDeathblow(hunter);
        }

        if (hunter->HasAura(SPELL_HUNTER_WAILING_DEAD))
        {
            Hunter::ReplaceAbility(hunter, SPELL_HUNTER_WAILING_ARROW_OVERRIDE, SPELL_HUNTER_TRUESHOT);
            hunter->CastSpell(target ? target : hunter, SPELL_HUNTER_DARK_MINION_SUMMON, TRIGGERED_FULL_MASK);
        }

        if (target && hunter->HasAura(SPELL_HUNTER_FEATHERED_FRENZY))
            Hunter::ApplyMark(hunter, target);

        if (hunter->HasAura(SPELL_HUNTER_MOONLIGHT_CHAKRAM_TALENT))
            Hunter::ReplaceAbility(hunter, SPELL_HUNTER_MOONLIGHT_CHAKRAM_OVERRIDE, SPELL_HUNTER_TRUESHOT);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_trueshot::HandleAfterCast);
    }
};

// 459527 - Unnatural Causes
class spell_hun_unnatural_causes : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF });
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        return eventInfo.GetActionTarget() && eventInfo.GetActionTarget() != GetTarget()
            && !eventInfo.GetActionTarget()->HasAura(SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF, GetTarget()->GetGUID());
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_HUNTER_UNNATURAL_CAUSES_DEBUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_unnatural_causes::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_hun_unnatural_causes::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 459529 - Unnatural Causes
class spell_hun_unnatural_causes_debuff : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_UNNATURAL_CAUSES, EFFECT_2 } });
    }

    void CalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        SpellInfo const* talent = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_UNNATURAL_CAUSES, GetCastDifficulty());
        amount = talent->GetEffect(EFFECT_0).CalcValue(GetCaster());
        if (GetUnitOwner()->HealthBelowPct(talent->GetEffect(EFFECT_2).CalcValue(GetCaster())))
            AddPct(amount, talent->GetEffect(EFFECT_1).CalcValue(GetCaster()));
    }

    void UpdatePeriodic(AuraEffect const* aurEff)
    {
        Unit const* hunter = GetCaster();
        if (!hunter || !hunter->IsInCombatWith(GetTarget()))
        {
            Remove();
            return;
        }

        for (SpellEffIndex effIndex : { EFFECT_0, EFFECT_1 })
            if (AuraEffect* bonus = GetEffect(effIndex))
                bonus->RecalculateAmount(aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_unnatural_causes_debuff::CalcAmount, EFFECT_0, SPELL_AURA_MOD_SPELL_DAMAGE_FROM_CASTER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_unnatural_causes_debuff::CalcAmount, EFFECT_1, SPELL_AURA_ANY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_unnatural_causes_debuff::UpdatePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1301778 - Unstable Trigger
class spell_hun_unstable_trigger_buff : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // cooldown continues once the second Explosive Shot is fired or its time is over
        Player* hunter = GetTarget()->ToPlayer();
        Milliseconds remaining = duration_cast<Milliseconds>(_cooldownEnd - GameTime::Now());
        if (!hunter || remaining <= 0ms)
            return;

        hunter->GetSpellHistory()->AddCooldown(SPELL_HUNTER_EXPLOSIVE_SHOT, 0, remaining);

        WorldPackets::Spells::SpellCooldown spellCooldown;
        spellCooldown.Caster = hunter->GetGUID();
        spellCooldown.Flags = SPELL_COOLDOWN_FLAG_NONE;
        spellCooldown.SpellCooldowns.emplace_back(SPELL_HUNTER_EXPLOSIVE_SHOT, uint32(remaining.count()));
        hunter->SendDirectMessage(spellCooldown.Write());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_unstable_trigger_buff::HandleRemove, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }

    TimePoint _cooldownEnd;

public:
    void SetRemainingCooldown(Milliseconds remaining)
    {
        _cooldownEnd = GameTime::Now() + remaining;
    }
};

// 473520 - Unstable Trigger (attached to 212431 - Explosive Shot)
class spell_hun_unstable_trigger : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_UNSTABLE_TRIGGER, SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF });
    }

    bool Load() override
    {
        // Explosive Shots applied by Volley are not involved
        return GetCaster()->HasAura(SPELL_HUNTER_UNSTABLE_TRIGGER) && !GetSpell()->IsTriggered();
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        SpellHistory* history = hunter->GetSpellHistory();

        if (hunter->HasAura(SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF))
        {
            // the second shot does not trigger its cooldown again
            history->ResetCooldown(GetSpellInfo()->Id, true);
            hunter->RemoveAurasDueToSpell(SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF);
            return;
        }

        Milliseconds remaining = duration_cast<Milliseconds>(history->GetRemainingCooldown(GetSpellInfo()));
        history->ResetCooldown(GetSpellInfo()->Id, true);
        hunter->CastSpell(hunter, SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF, TRIGGERED_FULL_MASK);
        if (Aura const* buff = hunter->GetAura(SPELL_HUNTER_UNSTABLE_TRIGGER_BUFF))
            if (spell_hun_unstable_trigger_buff* script = buff->GetScript<spell_hun_unstable_trigger_buff>())
                script->SetRemainingCooldown(remaining);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_unstable_trigger::HandleAfterCast);
    }
};

// 260243 - Volley
class spell_hun_volley_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_VOLLEY_DAMAGE, SPELL_HUNTER_TRICK_SHOTS, SPELL_HUNTER_EXPLOSIVE_SHOT })
            && ValidateSpellEffect({ { SPELL_HUNTER_SALVO, EFFECT_0 } });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (_destination)
            GetTarget()->CastSpell(*_destination, SPELL_HUNTER_VOLLEY_DAMAGE, TRIGGERED_FULL_MASK);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HUNTER_TRICK_SHOTS);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_volley_aura::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hun_volley_aura::HandleRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    Optional<Position> _destination;

public:
    void Start(Position const& destination)
    {
        _destination = destination;
    }
};

// 260243 - Volley
class spell_hun_volley : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_VOLLEY_DAMAGE, SPELL_HUNTER_TRICK_SHOTS });
    }

    void HandleAfterCast() const
    {
        Unit* hunter = GetCaster();
        Aura const* volley = hunter->GetAura(GetSpellInfo()->Id);
        WorldLocation const* destination = GetExplTargetDest();
        if (!volley || !destination)
            return;

        CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
        args.AddSpellMod(SPELLVALUE_DURATION, volley->GetDuration());
        hunter->CastSpell(hunter, SPELL_HUNTER_TRICK_SHOTS, args);

        if (spell_hun_volley_aura* script = volley->GetScript<spell_hun_volley_aura>())
            script->Start(*destination);

        // Salvo applies Explosive Shot with the first arrows
        if (AuraEffect const* salvo = hunter->GetAuraEffect(SPELL_HUNTER_SALVO, EFFECT_0))
        {
            int32 targetLimit = salvo->GetAmountAsInt();
            hunter->m_Events.AddEventAtOffset([hunter, targetLimit, position = destination->GetPosition()]
            {
                std::vector<Unit*> targets;
                Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(hunter, hunter, 100.0f);
                Trinity::UnitListSearcher searcher(hunter, targets, check);
                Cell::VisitAllObjects(hunter, searcher, 100.0f);
                std::erase_if(targets, [&](Unit const* unit)
                {
                    return !unit->IsWithinDist3d(&position, 8.0f + unit->GetCombatReach()) || !hunter->IsValidAttackTarget(unit);
                });

                // the selected target always gets one
                Unit const* attackTarget = Hunter::GetAttackTarget(hunter);
                std::ranges::stable_partition(targets, [&](Unit const* unit) { return unit == attackTarget; });
                if (targets.size() > std::size_t(targetLimit))
                    targets.resize(targetLimit);

                for (Unit* target : targets)
                    hunter->CastSpell(target, SPELL_HUNTER_EXPLOSIVE_SHOT, TRIGGERED_FULL_MASK);

                if (!targets.empty() && hunter->HasAura(SPELL_HUNTER_TACTICAL_RELOAD))
                    hunter->CastSpell(hunter, SPELL_HUNTER_LOCK_AND_LOAD, TRIGGERED_FULL_MASK);
            }, 500ms);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_volley::HandleAfterCast);
    }
};

// 392060 - Wailing Arrow
class spell_hun_wailing_arrow : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_WAILING_ARROW_OVERRIDE, SPELL_HUNTER_DEATHBLOW });
    }

    void HandleAfterCast() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_HUNTER_WAILING_ARROW_OVERRIDE);
        Hunter::TriggerDeathblow(GetCaster());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_wailing_arrow::HandleAfterCast);
    }
};

// 1264359 - Wild Thrash
class spell_hun_wild_thrash : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_WILD_THRASH_DAMAGE, SPELL_HUNTER_BEAST_CLEAVE_PLAYER, SPELL_HUNTER_BEAST_CLEAVE_PET })
            && ValidateSpellEffect({ { SPELL_HUNTER_BEAST_CLEAVE_TALENT, EFFECT_1 } });
    }

    SpellCastResult CheckPet() const
    {
        return Hunter::GetCalledPet(GetCaster()) ? SPELL_CAST_OK : SPELL_FAILED_NO_PET;
    }

    // the pet thrashes where its charge ends
    static void ThrashOnArrival(Unit* pet, ObjectGuid const& targetGUID, uint32 checksLeft)
    {
        Unit const* target = ObjectAccessor::GetUnit(*pet, targetGUID);
        if (checksLeft && target && target->IsAlive() && !pet->HasUnitState(UNIT_STATE_ROOT) && !pet->IsWithinMeleeRange(target))
        {
            pet->m_Events.AddEventAtOffset([pet, targetGUID, checksLeft] { ThrashOnArrival(pet, targetGUID, checksLeft - 1); }, 100ms);
            return;
        }

        if (pet->IsAlive())
            pet->CastSpell(pet, SPELL_HUNTER_WILD_THRASH_DAMAGE, TRIGGERED_FULL_MASK);
    }

    // custom: in retail the pets thrash where they stand
    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        for (Guardian* pet : Hunter::GetStabledPets(GetCaster()))
        {
            Hunter::ChargeTarget(pet, GetHitUnit());
            ThrashOnArrival(pet, GetHitUnit()->GetGUID(), 15);
        }
    }

    void HandleAfterCast() const
    {
        Hunter::ApplyBeastCleave(GetCaster());
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_hun_wild_thrash::CheckPet);
        OnEffectHitTarget += SpellEffectFn(spell_hun_wild_thrash::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(spell_hun_wild_thrash::HandleAfterCast);
    }
};

// 1264355 - Wild Thrash
class spell_hun_wild_thrash_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_WILD_THRASH, EFFECT_1 } });
    }

    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        SpellInfo const* wildThrash = sSpellMgr->AssertSpellInfo(SPELL_HUNTER_WILD_THRASH, GetCastDifficulty());
        if (GetUnitTargetCountForEffect(EFFECT_0) >= wildThrash->GetEffect(EFFECT_1).CalcValueAsInt())
            AddPct(pctMod, wildThrash->GetEffect(EFFECT_0).CalcValue());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_wild_thrash_damage::CalculateDamage);
    }
};

// 343242 Wilderness Medicine (attached to 136 - Mend Pet)
class spell_hun_wilderness_medicine : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_WILDERNESS_MEDICINE_TALENT, SPELL_HUNTER_WILDERNESS_MEDICINE_DISPEL });
    }

    bool Load() override
    {
        Unit const* caster = GetCaster();
        if (!caster)
            return false;

        AuraEffect const* wildernessMedicine = GetCaster()->GetAuraEffect(SPELL_HUNTER_WILDERNESS_MEDICINE_TALENT, EFFECT_1);
        if (!wildernessMedicine)
            return false;

        _dispelChance = wildernessMedicine->GetAmount();
        return true;
    }

    void OnPeriodic(AuraEffect const* aurEff) const
    {
        if (Unit* caster = GetCaster())
            if (roll_chance(_dispelChance))
                caster->CastSpell(GetTarget(), SPELL_HUNTER_WILDERNESS_MEDICINE_DISPEL, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                    .TriggeringAura = aurEff
                });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_wilderness_medicine::OnPeriodic, EFFECT_0, SPELL_AURA_OBS_MOD_HEALTH);
    }

    SpellEffectValue _dispelChance = 0;
};

// 269747 - Wildfire Bomb
// 1253171 - Wildfire Bomb (Shrapnel Bomb)
class spell_hun_wildfire_bomb_periodic : public AuraScript
{
    void CalculateDamage(AuraEffect const* /*aurEff*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        ApplyPct(pctMod, _damagePct);
    }

    void Register() override
    {
        DoEffectCalcDamageAndHealing += AuraEffectCalcDamageFn(spell_hun_wildfire_bomb_periodic::CalculateDamage, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }

    float _damagePct = 100.0f;

public:
    void SetDamagePct(float damagePct)
    {
        _damagePct = damagePct;
    }
};

// 259495 - Wildfire Bomb
class spell_hun_wildfire_bomb : public SpellScript
{
    static constexpr float ExplosionRadius = 5.0f;
    static constexpr float ConeLength = 10.0f;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo
        ({
            SPELL_HUNTER_WILDFIRE_BOMB_DAMAGE,
            SPELL_HUNTER_WILDFIRE_BOMB_PERIODIC,
            SPELL_HUNTER_SHRAPNEL_BOMB_PERIODIC,
            SPELL_HUNTER_SHRAPNEL_BOMB_ENERGIZE,
            SPELL_HUNTER_BOOMSTICK
        }) && ValidateSpellEffect
        ({
            { spellInfo->Id, EFFECT_2 },
            { SPELL_HUNTER_SHARPENED_FANGS, EFFECT_1 },
            { SPELL_HUNTER_LETHAL_CALIBRATION, EFFECT_1 },
            { SPELL_HUNTER_FURY_OF_THE_WYVERN, EFFECT_4 }
        });
    }

    void HandleAfterCast() const
    {
        Hunter::ExtendWyvernsCry(GetCaster(), EFFECT_2, EFFECT_4);
    }

    // everything around the target and in a cone behind it
    std::vector<Unit*> SelectTargets(Unit* target) const
    {
        Unit* hunter = GetCaster();
        std::vector<Unit*> targets = Hunter::GetEnemiesAround(hunter, target, ConeLength);
        float coneOrientation = hunter->GetAbsoluteAngle(target);
        std::erase_if(targets, [&](Unit const* unit)
        {
            if (unit->IsWithinDistInMap(target, ExplosionRadius))
                return false;

            Position origin = target->GetPosition();
            origin.SetOrientation(coneOrientation);
            return !origin.HasInArc(float(M_PI) / 2.0f, unit);
        });
        targets.insert(targets.begin(), target);
        return targets;
    }

    void HandleExplosion(SpellEffIndex /*effIndex*/) const
    {
        Unit* hunter = GetCaster();
        Unit* primaryTarget = GetHitUnit();
        std::vector<Unit*> targets = SelectTargets(primaryTarget);

        float primaryPct = 100.0f + GetEffectInfo(EFFECT_2).CalcValue(hunter);
        float primaryPeriodicPct = primaryPct;
        if (AuraEffect const* sharpenedFangs = hunter->GetAuraEffect(SPELL_HUNTER_SHARPENED_FANGS, EFFECT_1))
            AddPct(primaryPct, sharpenedFangs->GetAmount());

        // the primary target always takes full damage
        float secondaryPct = 100.0f;
        std::size_t targetLimit = GetEffectValueAsInt();
        if (targets.size() > targetLimit)
            secondaryPct *= std::sqrt(float(targetLimit) / float(std::min<std::size_t>(targets.size(), 20)));

        for (Unit* target : targets)
            hunter->CastSpell(target, SPELL_HUNTER_WILDFIRE_BOMB_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .CustomArg = HunterShotModifiers{ .DamagePct = target == primaryTarget ? primaryPct : secondaryPct }
            });

        uint32 periodicSpellId = hunter->HasAura(SPELL_HUNTER_SHRAPNEL_BOMB) ? SPELL_HUNTER_SHRAPNEL_BOMB_PERIODIC : SPELL_HUNTER_WILDFIRE_BOMB_PERIODIC;
        for (Unit* target : targets)
        {
            if (!target->IsAlive())
                continue;

            hunter->CastSpell(target, periodicSpellId, TRIGGERED_FULL_MASK);
            if (Aura const* periodic = target->GetAura(periodicSpellId, hunter->GetGUID()))
                if (spell_hun_wildfire_bomb_periodic* script = periodic->GetScript<spell_hun_wildfire_bomb_periodic>())
                    script->SetDamagePct(target == primaryTarget ? primaryPeriodicPct : secondaryPct);
        }

        if (hunter->HasAura(SPELL_HUNTER_SHRAPNEL_BOMB))
            hunter->CastSpell(hunter, SPELL_HUNTER_SHRAPNEL_BOMB_ENERGIZE, TRIGGERED_FULL_MASK);

        if (Aura const* lethalCalibration = hunter->GetAura(SPELL_HUNTER_LETHAL_CALIBRATION))
        {
            int32 targetCount = std::min<int32>(targets.size(), lethalCalibration->GetEffect(EFFECT_1)->GetAmountAsInt());
            hunter->GetSpellHistory()->ModifyCooldown(SPELL_HUNTER_BOOMSTICK, -Milliseconds(lethalCalibration->GetEffect(EFFECT_0)->GetAmountAsInt() * targetCount));
        }

        // a new mark may be applied after existing ones are consumed
        for (Unit* target : targets)
            Hunter::ConsumeMark(hunter, target);

        Hunter::ConsumeTipOfTheSpear(hunter, primaryTarget);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hun_wildfire_bomb::HandleAfterCast);
        OnEffectHitTarget += SpellEffectFn(spell_hun_wildfire_bomb::HandleExplosion, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

// 265157 - Wildfire Bomb
class spell_hun_wildfire_bomb_damage : public SpellScript
{
    void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32& /*damage*/, int32& /*flatMod*/, float& pctMod) const
    {
        if (HunterShotModifiers const* modifiers = Hunter::GetShotModifiers(GetSpell()))
            ApplyPct(pctMod, modifiers->DamagePct);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_hun_wildfire_bomb_damage::CalculateDamage);
    }
};

// 1252943 - Wildfire Imbuement
class spell_hun_wildfire_imbuement : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_WILDFIRE_IMBUEMENT_BUFF });
    }

    void HandleProc(ProcEventInfo const& /*eventInfo*/) const
    {
        Unit* hunter = GetTarget();
        hunter->CastSpell(hunter, SPELL_HUNTER_WILDFIRE_IMBUEMENT_BUFF, TRIGGERED_FULL_MASK);
        if (Guardian* pet = Hunter::GetCalledPet(hunter))
            pet->CastSpell(pet, SPELL_HUNTER_WILDFIRE_IMBUEMENT_BUFF, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_hun_wildfire_imbuement::HandleProc);
    }
};

// 473523 - Windrunner Quiver
class spell_hun_windrunner_quiver : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HUNTER_LOCK_AND_LOAD });
    }

    static bool CheckProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/)
    {
        return roll_chance(aurEff->GetAmount());
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActor(), SPELL_HUNTER_LOCK_AND_LOAD, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_hun_windrunner_quiver::CheckProc, EFFECT_1, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_hun_windrunner_quiver::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 471881 - Wyvern's Cry
class spell_hun_wyverns_cry : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_HUNTER_FURY_OF_THE_WYVERN, EFFECT_4 } });
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        // only auto attacks of pets
        return eventInfo.GetActor()->IsHunterPet() && !eventInfo.GetSpellInfo() && GetTarget()->HasAura(SPELL_HUNTER_FURY_OF_THE_WYVERN)
            && GetStackAmount() < GetSpellInfo()->StackAmount;
    }

    void HandleProc(ProcEventInfo const& /*eventInfo*/)
    {
        // does not refresh its duration
        SetStackAmount(GetStackAmount() + 1);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_hun_wyverns_cry::CheckProc);
        OnProc += AuraProcFn(spell_hun_wyverns_cry::HandleProc);
    }

    Milliseconds _extension = 0ms;

public:
    void Extend(Milliseconds duration, Milliseconds limit)
    {
        duration = std::min(duration, limit - _extension);
        if (duration <= 0ms)
            return;

        _extension += duration;
        Hunter::ExtendDuration(GetAura(), duration);
    }
};

void Hunter::ExtendWyvernsCry(Unit* hunter, SpellEffIndex extensionEffect, SpellEffIndex limitEffect)
{
    Aura const* furyOfTheWyvern = hunter->GetAura(SPELL_HUNTER_FURY_OF_THE_WYVERN);
    if (!furyOfTheWyvern)
        return;

    if (Aura const* wyvernsCry = hunter->GetAura(SPELL_HUNTER_WYVERNS_CRY))
        if (spell_hun_wyverns_cry* script = wyvernsCry->GetScript<spell_hun_wyverns_cry>())
            script->Extend(Milliseconds(furyOfTheWyvern->GetEffect(extensionEffect)->GetAmountAsInt()), Seconds(furyOfTheWyvern->GetEffect(limitEffect)->GetAmountAsInt()));
}

void AddSC_hunter_spell_scripts()
{
    RegisterSpellScript(spell_hun_a_murder_of_crows);
    RegisterSpellScript(spell_hun_aimed_shot);
    RegisterSpellScript(spell_hun_aspect_cheetah);
    RegisterSpellScript(spell_hun_aspect_of_the_fox);
    RegisterSpellScript(spell_hun_aspect_of_the_turtle);
    RegisterSpellScript(spell_hun_barbed_shot);
    RegisterSpellScript(spell_hun_barbed_shot_periodic);
    RegisterSpellScript(spell_hun_basic_attack);
    RegisterSpellScript(spell_hun_beast_cleave);
    RegisterSpellScript(spell_hun_beast_cleave_damage);
    RegisterSpellScript(spell_hun_bestial_wrath);
    RegisterSpellScript(spell_hun_binding_shot);
    RegisterAreaTriggerAI(at_hun_binding_shot);
    RegisterSpellScript(spell_hun_black_arrow);
    RegisterSpellScript(spell_hun_black_arrow_cast);
    RegisterSpellScript(spell_hun_bleak_arrows);
    RegisterSpellScript(spell_hun_bleak_powder);
    RegisterAreaTriggerAI(at_hun_bleak_powder);
    RegisterSpellScript(spell_hun_bleak_powder_areatrigger_summon);
    RegisterSpellScript(spell_hun_bleak_powder_damage);
    RegisterSpellScript(spell_hun_blood_fletching);
    RegisterSpellScript(spell_hun_bloodseeker);
    RegisterSpellScript(spell_hun_bloodshed);
    RegisterSpellScript(spell_hun_boar_charge);
    RegisterSpellScript(spell_hun_boomstick);
    RegisterSpellScript(spell_hun_boomstick_aura);
    RegisterSpellScript(spell_hun_boomstick_damage);
    RegisterSpellScript(spell_hun_bulletstorm);
    RegisterSpellScript(spell_hun_bullseye);
    RegisterSpellScript(spell_hun_cobra_shot);
    RegisterSpellScript(spell_hun_concussive_shot);
    RegisterSpellScript(spell_hun_corpsecaller);
    RegisterSpellScript(spell_hun_dark_chains);
    RegisterSpellScript(spell_hun_dire_beast);
    RegisterSpellScript(spell_hun_disruptive_rounds);
    RegisterSpellScript(spell_hun_emergency_salve);
    RegisterSpellScript(spell_hun_exhilaration);
    RegisterSpellScript(spell_hun_explosive_shot);
    RegisterSpellScript(spell_hun_explosive_shot_damage);
    RegisterSpellScript(spell_hun_fetch);
    RegisterSpellScript(spell_hun_flare);
    RegisterAreaTriggerAI(at_hun_flare);
    RegisterAreaTriggerAI(areatrigger_hun_freezing_trap);
    RegisterSpellScript(spell_hun_freezing_trap_stun);
    RegisterSpellScript(spell_hun_go_for_the_throat);
    RegisterSpellScript(spell_hun_guardians_hide);
    RegisterAreaTriggerAI(areatrigger_hun_high_explosive_trap);
    RegisterSpellScript(spell_hun_howl_of_the_pack_leader);
    RegisterSpellScript(spell_hun_howl_of_the_pack_leader_beast);
    RegisterSpellScript(spell_hun_howl_of_the_pack_leader_cooldown);
    RegisterAreaTriggerAI(areatrigger_hun_implosive_trap);
    RegisterSpellScript(spell_hun_intimidation);
    RegisterSpellScript(spell_hun_intimidation_guttural_roar);
    RegisterSpellScript(spell_hun_kill_command);
    RegisterSpellScript(spell_hun_kill_command_damage);
    RegisterSpellScript(spell_hun_kill_command_dire_beast);
    RegisterSpellScript(spell_hun_kill_command_survival);
    RegisterSpellScript(spell_hun_kill_shot);
    RegisterSpellScript(spell_hun_kindling_flare);
    RegisterSpellScript(spell_hun_laceration);
    RegisterSpellScript(spell_hun_latent_poison_damage);
    RegisterSpellScript(spell_hun_latent_poison_trigger);
    RegisterSpellScript(spell_hun_latent_poison_injectors_damage);
    RegisterSpellScript(spell_hun_latent_poison_injectors_trigger);
    RegisterSpellScript(spell_hun_lock_and_load);
    RegisterSpellScript(spell_hun_lock_and_load_buff);
    RegisterSpellScript(spell_hun_lunge);
    RegisterSpellScript(spell_hun_manhunter);
    RegisterSpellScript(spell_hun_master_marksman);
    RegisterSpellScript(spell_hun_masters_call);
    RegisterSpellScript(spell_hun_masters_call_eagle);
    RegisterSpellScript(spell_hun_misdirection);
    RegisterSpellScript(spell_hun_misdirection_proc);
    RegisterSpellScript(spell_hun_moonlight_chakram);
    RegisterSpellScript(spell_hun_moonlight_chakram_damage);
    RegisterSpellScript(spell_hun_multi_shot);
    RegisterSpellScript(spell_hun_no_hard_feelings);
    RegisterSpellScript(spell_hun_no_scope);
    RegisterSpellScript(spell_hun_outland_venom);
    RegisterSpellScript(spell_hun_outland_venom_debuff);
    RegisterSpellScript(spell_hun_penetrating_shots);
    RegisterSpellScript(spell_hun_pet_heart_of_the_phoenix);
    RegisterSpellScript(spell_hun_posthaste);
    RegisterSpellScript(spell_hun_precise_shots);
    RegisterSpellScript(spell_hun_precise_shots_consumption);
    RegisterSpellScript(spell_hun_quick_draw);
    RegisterSpellScript(spell_hun_quick_draw_speed);
    RegisterSpellScript(spell_hun_rapid_fire);
    RegisterSpellScript(spell_hun_rapid_fire_damage);
    RegisterSpellScript(spell_hun_raptor_strike);
    RegisterSpellScript(spell_hun_rejuvenating_wind);
    RegisterSpellScript(spell_hun_rend_flesh);
    RegisterSpellScript(spell_hun_roar_of_sacrifice);
    RegisterSpellScript(spell_hun_sanctified_armaments);
    RegisterSpellScript(spell_hun_scatter_shot);
    RegisterSpellScript(spell_hun_scouts_instincts);
    RegisterSpellScript(spell_hun_scrappy);
    RegisterSpellScript(spell_hun_snakeskin_quiver);
    RegisterSpellScript(spell_hun_specialization_dependent_bonus);
    RegisterSpellScript(spell_hun_spirit_bond);
    RegisterSpellScript(spell_hun_stampede);
    RegisterSpellScript(spell_hun_stampede_aura);
    RegisterSpellScript(spell_hun_steady_shot);
    RegisterSpellScript(spell_hun_stomp);
    RegisterSpellScript(spell_hun_streamline);
    RegisterSpellScript(spell_hun_strike_as_one);
    RegisterSpellScript(spell_hun_surging_shots);
    RegisterSpellScript(spell_hun_survival_of_the_fittest);
    RegisterSpellScript(spell_hun_t29_2p_marksmanship_bonus);
    RegisterSpellScript(spell_hun_t9_4p_bonus);
    RegisterSpellScript(spell_hun_takedown);
    RegisterSpellScript(spell_hun_takedown_damage);
    RegisterSpellScript(spell_hun_tame_beast);
    RegisterAreaTriggerAI(areatrigger_hun_tar_trap);
    RegisterAreaTriggerAI(areatrigger_hun_tar_trap_activate);
    RegisterSpellScript(spell_hun_tenacious);
    RegisterSpellScript(spell_hun_tensile_bowstring);
    RegisterSpellScript(spell_hun_tip_of_the_spear_consumption);
    RegisterSpellScript(spell_hun_trailblazer);
    RegisterSpellScript(spell_hun_tranquilizing_shot);
    RegisterSpellScript(spell_hun_trueshot);
    RegisterSpellScript(spell_hun_unnatural_causes);
    RegisterSpellScript(spell_hun_unnatural_causes_debuff);
    RegisterSpellScript(spell_hun_unstable_trigger_buff);
    RegisterSpellScript(spell_hun_unstable_trigger);
    RegisterSpellScript(spell_hun_volley_aura);
    RegisterSpellScript(spell_hun_volley);
    RegisterSpellScript(spell_hun_wailing_arrow);
    RegisterSpellScript(spell_hun_wild_thrash);
    RegisterSpellScript(spell_hun_wild_thrash_damage);
    RegisterSpellScript(spell_hun_wilderness_medicine);
    RegisterSpellScript(spell_hun_wildfire_bomb_periodic);
    RegisterSpellScript(spell_hun_wildfire_bomb);
    RegisterSpellScript(spell_hun_wildfire_bomb_damage);
    RegisterSpellScript(spell_hun_wildfire_imbuement);
    RegisterSpellScript(spell_hun_windrunner_quiver);
    RegisterSpellScript(spell_hun_wyverns_cry);
}
