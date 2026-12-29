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
 * Scripts for spells with SPELLFAMILY_DEMONHUNTER and SPELLFAMILY_GENERIC spells used by demon hunter players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_dh_".
 */

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "CellImpl.h"
#include "Containers.h"
#include "DB2Stores.h"
#include "GameTime.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include <cmath>
#include <numeric>
#include <set>

enum DemonHunterSpells
{
    SPELL_DH_ABYSSAL_STRIKE                        = 207550,
    SPELL_DH_ANNIHILATION                          = 201427,
    SPELL_DH_ANNIHILATION_MH                       = 227518,
    SPELL_DH_ANNIHILATION_OH                       = 201428,
    SPELL_DH_ARMY_UNTO_ONESELF                     = 442714,
    SPELL_DH_AWAKEN_THE_DEMON_WITHIN_CD            = 207128,
    SPELL_DH_BLADE_DANCE_DAMAGE                    = 199552,
    SPELL_DH_BLADE_DANCE_FINAL_DAMAGE              = 200685,
    SPELL_DH_BLADE_WARD                            = 442715,
    SPELL_DH_BLUR                                  = 212800,
    SPELL_DH_BLUR_TRIGGER                          = 198589,
    SPELL_DH_BURNING_WOUND_DEBUFF                  = 391191,
    SPELL_DH_BURNING_WOUND_TALENT                  = 391189,
    SPELL_DH_BURN_IT_OUT_TALENT                    = 1266316,
    SPELL_DH_BURN_IT_OUT_DISPEL                    = 1266618,
    SPELL_DH_BURNING_ALIVE                         = 207739,
    SPELL_DH_BURNING_ALIVE_TARGET_SELECTOR         = 207760,
    SPELL_DH_BURNING_HATRED                        = 320374,
    SPELL_DH_CALCIFIED_SPIKES_TALENT               = 389720,
    SPELL_DH_CALCIFIED_SPIKES_MOD_DAMAGE           = 391171,
    SPELL_DH_CHAOS_BRAND_DEBUFF                    = 1490,
    SPELL_DH_CHAOS_NOVA                            = 179057,
    SPELL_DH_CHAOS_STRIKE                          = 162794,
    SPELL_DH_CHAOS_STRIKE_ENERGIZE                 = 193840,
    SPELL_DH_CHAOS_STRIKE_MH                       = 222031,
    SPELL_DH_CHAOS_STRIKE_OH                       = 199547,
    SPELL_DH_CHAOS_THEORY_TALENT                   = 389687,
    SPELL_DH_CHAOS_THEORY_CRIT                     = 390195,
    SPELL_DH_CHAOTIC_TRANSFORMATION                = 388112,
    SPELL_DH_CHARRED_WARBLADES_HEAL                = 213011,
    SPELL_DH_COLLECTIVE_ANGUISH                    = 390152,
    SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM           = 391057,
    SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM_DAMAGE    = 391058,
    SPELL_DH_COLLECTIVE_ANGUISH_FEL_DEVASTATION    = 393831,
    SPELL_DH_CONSUME_ENERGIZE                      = 1261710,
    SPELL_DH_CONSUME_MAGIC                         = 1277738,
    SPELL_DH_CONSUME_SOUL_DEVOURER                 = 1223423,
    SPELL_DH_CONSUME_SOUL_HAVOC_DEMON              = 228556,
    SPELL_DH_CONSUME_SOUL_HAVOC_LESSER             = 228542,
    SPELL_DH_CONSUME_SOUL_HAVOC_SHATTERED          = 228540,
    SPELL_DH_CONSUME_SOUL_VENGEANCE_DEMON          = 210050,
    SPELL_DH_CONSUME_SOUL_VENGEANCE_LESSER         = 208014,
    SPELL_DH_CONSUME_SOUL_VENGEANCE_SHATTERED      = 210047,
    SPELL_DH_CULL_DAMAGE                           = 1245455,
    SPELL_DH_CYCLE_OF_HATRED_TALENT                = 258887,
    SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION    = 1214887,
    SPELL_DH_CYCLE_OF_HATRED_REMOVE_STACKS         = 1214890,
    SPELL_DH_DARKGLARE_BOON                        = 389708,
    SPELL_DH_DARKGLARE_BOON_ENERGIZE               = 391345,
    SPELL_DH_DARKNESS_ABSORB                       = 209426,
    SPELL_DH_DEATH_SWEEP_DAMAGE                    = 210153,
    SPELL_DH_DEATH_SWEEP_FINAL_DAMAGE              = 210155,
    SPELL_DH_DEFLECTING_DANCE_ABSORB               = 427901,
    SPELL_DH_DEFLECTING_DANCE_TALENT               = 427776,
    SPELL_DH_DEFLECTING_SPIKES                     = 321028,
    SPELL_DH_DEMON_BLADES_DMG                      = 203796,
    SPELL_DH_DEMON_SPIKES                          = 203819,
    SPELL_DH_DEMON_SPIKES_TRIGGER                  = 203720,
    SPELL_DH_DEMONIC                               = 213410,
    SPELL_DH_DEMONIC_APPETITE                      = 206478,
    SPELL_DH_DEMONIC_APPETITE_ENERGIZE             = 210041,
    SPELL_DH_DEMONIC_ORIGINS                       = 235893,
    SPELL_DH_DEMONIC_ORIGINS_BUFF                  = 235894,
    SPELL_DH_DEMONIC_TRAMPLE_DMG                   = 208645,
    SPELL_DH_DEMONIC_TRAMPLE_STUN                  = 213491,
    SPELL_DH_DEMONS_BITE                           = 162243,
    SPELL_DH_DEVOURERS_BITE                        = 1241532,
    SPELL_DH_ELYSIAN_DECREE                        = 306830,
    SPELL_DH_ELYSIAN_DECREE_AOE                    = 307046,
    SPELL_DH_ENDURING_TORMENT_BUFF                 = 453314,
    SPELL_DH_ERADICATE_DAMAGE                      = 1225827,
    SPELL_DH_ERADICATE_DAMAGE_METAMORPHOSIS        = 1279200,
    SPELL_DH_ERADICATE_ENABLER                     = 1239524,
    SPELL_DH_ERADICATE_TALENT                      = 1226033,
    SPELL_DH_EMPOWERED_EYE_BEAM_BUFF               = 1271144,
    SPELL_DH_EMPOWERED_EYE_BEAM_DAMAGE             = 1287949,
    SPELL_DH_ESSENCE_BREAK_DEBUFF                  = 320338,
    SPELL_DH_ETERNAL_HUNT_TALENT_2                 = 1270900,
    SPELL_DH_EYE_BEAM                              = 198013,
    SPELL_DH_EYE_BEAM_DAMAGE                       = 198030,
    SPELL_DH_EYE_OF_LEOTHERAS_DMG                  = 206650,
    SPELL_DH_FEAST_OF_SOULS                        = 207697,
    SPELL_DH_FEAST_OF_SOULS_DEVOURER_BUFF          = 1232310,
    SPELL_DH_FEAST_OF_SOULS_DEVOURER_TALENT        = 1237270,
    SPELL_DH_FEAST_OF_SOULS_PERIODIC_HEAL          = 207693,
    SPELL_DH_FEED_THE_DEMON                        = 218612,
    SPELL_DH_FEL_BARRAGE                           = 211053,
    SPELL_DH_FEL_BARRAGE_DMG                       = 211052,
    SPELL_DH_FEL_BARRAGE_PROC                      = 222703,
    SPELL_DH_FEL_DEVASTATION                       = 212084,
    SPELL_DH_FEL_DEVASTATION_DMG                   = 212105,
    SPELL_DH_FEL_DEVASTATION_HEAL                  = 212106,
    SPELL_DH_FEL_FLAME_FORTIFICATION_TALENT        = 389705,
    SPELL_DH_FEL_FLAME_FORTIFICATION_MOD_DAMAGE    = 393009,
    SPELL_DH_FEL_RUSH                              = 195072,
    SPELL_DH_FEL_RUSH_DMG                          = 192611,
    SPELL_DH_FEL_RUSH_GROUND                       = 197922,
    SPELL_DH_FEL_RUSH_WATER_AIR                    = 197923,
    SPELL_DH_FELBLADE                              = 232893,
    SPELL_DH_FELBLADE_CHARGE                       = 213241,
    SPELL_DH_FELBLADE_COOLDOWN_RESET_PROC_HAVOC    = 236167,
    SPELL_DH_FELBLADE_COOLDOWN_RESET_PROC_VENGEANCE= 203557,
    SPELL_DH_FELBLADE_COOLDOWN_RESET_PROC_VISUAL   = 204497,
    SPELL_DH_FELBLADE_DAMAGE                       = 213243,
    SPELL_DH_FIERY_BRAND                           = 204021,
    SPELL_DH_FIERY_BRAND_RANK_2                    = 320962,
    SPELL_DH_FIERY_BRAND_DEBUFF_RANK_1             = 207744,
    SPELL_DH_FIERY_BRAND_DEBUFF_RANK_2             = 207771,
    SPELL_DH_FINAL_BREATH_TALENT                   = 1266500,
    SPELL_DH_FIRST_BLOOD                           = 206416,
    SPELL_DH_FIRST_BLOOD_BLADE_DANCE               = 391374,
    SPELL_DH_FIRST_BLOOD_BLADE_DANCE_FINAL         = 391378,
    SPELL_DH_FIRST_BLOOD_DEATH_SWEEP               = 393055,
    SPELL_DH_FIRST_BLOOD_DEATH_SWEEP_FINAL         = 393054,
    SPELL_DH_FIRST_IN_LAST_OUT_TALENT              = 1266497,
    SPELL_DH_FLAME_CRASH                           = 227322,
    SPELL_DH_FOCUSED_IRE_TALENT                    = 1266296,
    SPELL_DH_FOCUSED_RAY                           = 1240203,
    SPELL_DH_FRAILTY                               = 224509,
    SPELL_DH_FURIOUS_GAZE                          = 343311,
    SPELL_DH_FURIOUS_GAZE_BUFF                     = 343312,
    SPELL_DH_FURIOUS_THROWS                        = 393029,
    SPELL_DH_GLAIVE_TEMPEST                        = 342857,
    SPELL_DH_GLIDE                                 = 131347,
    SPELL_DH_GLIDE_DURATION                        = 197154,
    SPELL_DH_GLIDE_KNOCKBACK                       = 196353,
    SPELL_DH_GLIDE_KNOCKBACK_ENHANCED              = 1266494,
    SPELL_DH_HAVOC_MASTERY                         = 185164,
    SPELL_DH_HUNGERING_SLASH                       = 1239123,
    SPELL_DH_HUNGERING_SLASH_DAMAGE                = 1239127,
    SPELL_DH_HUNGERING_SLASH_ENABLER               = 1239525,
    SPELL_DH_HUNGERING_SLASH_ENERGIZE              = 1239507,
    SPELL_DH_HUNGERING_SLASH_TALENT                = 1239519,
    SPELL_DH_ILLIDANS_GRASP                        = 205630,
    SPELL_DH_ILLIDANS_GRASP_DAMAGE                 = 208618,
    SPELL_DH_ILLIDANS_GRASP_JUMP_DEST              = 208175,
    SPELL_DH_IMMOLATION_AURA                       = 258920,
    SPELL_DH_IMPENDING_APOCALYPSE_BUFF             = 1227338,
    SPELL_DH_IMPENDING_APOCALYPSE_TALENT           = 1227707,
    SPELL_DH_INFERNAL_ARMOR_TALENT                 = 320331,
    SPELL_DH_INFERNAL_ARMOR_DAMAGE                 = 320334,
    SPELL_DH_INNER_DEMON_BUFF                      = 390145,
    SPELL_DH_INNER_DEMON_DAMAGE                    = 390137,
    SPELL_DH_INNER_DEMON_TALENT                    = 389693,
    SPELL_DH_INFERNAL_STRIKE_CAST                  = 189110,
    SPELL_DH_INFERNAL_STRIKE_IMPACT_DAMAGE         = 189112,
    SPELL_DH_INFERNAL_STRIKE_JUMP                  = 189111,
    SPELL_DH_JAGGED_SPIKES                         = 205627,
    SPELL_DH_JAGGED_SPIKES_DMG                     = 208790,
    SPELL_DH_JAGGED_SPIKES_PROC                    = 208796,
    SPELL_DH_MANA_RIFT_DMG_POWER_BURN              = 235904,
    SPELL_DH_ISOLATED_PREY_STUN                    = 388113,
    SPELL_DH_METAMORPHOSIS                         = 191428,
    SPELL_DH_METAMORPHOSIS_DEVOURER_TRANSFORM      = 1217607,
    SPELL_DH_METAMORPHOSIS_DUMMY                   = 191427,
    SPELL_DH_METAMORPHOSIS_IMPACT_DAMAGE           = 200166,
    SPELL_DH_METAMORPHOSIS_RESET                   = 320645,
    SPELL_DH_METAMORPHOSIS_TRANSFORM               = 162264,
    SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM     = 187827,
    SPELL_DH_MOMENTUM                              = 208628,
    SPELL_DH_MOMENT_OF_CRAVING_TALENT              = 1238488,
    SPELL_DH_MOMENT_OF_CRAVING_BUFF                = 1238495,
    SPELL_DH_MONSTER_RISING_AGILITY                = 452550,
    SPELL_DH_NEMESIS_ABERRATIONS                   = 208607,
    SPELL_DH_NEMESIS_BEASTS                        = 208608,
    SPELL_DH_NEMESIS_CRITTERS                      = 208609,
    SPELL_DH_NEMESIS_DEMONS                        = 208608,
    SPELL_DH_NEMESIS_DRAGONKIN                     = 208610,
    SPELL_DH_NEMESIS_ELEMENTALS                    = 208611,
    SPELL_DH_NEMESIS_GIANTS                        = 208612,
    SPELL_DH_NEMESIS_HUMANOIDS                     = 208605,
    SPELL_DH_NEMESIS_MECHANICALS                   = 208613,
    SPELL_DH_NEMESIS_UNDEAD                        = 208614,
    SPELL_DH_PAINBRINGER_DUMMY                     = 225413,
    SPELL_DH_PAINBRINGER_STACK                     = 212988,
    SPELL_DH_RAIN_FROM_ABOVE                       = 206803,
    SPELL_DH_RAIN_OF_CHAOS                         = 205628,
    SPELL_DH_RAIN_OF_CHAOS_IMPACT                  = 232538,
    SPELL_DH_RAZOR_SPIKES                          = 210003,
    SPELL_DH_REAP                                  = 1226019,
    SPELL_DH_REAP_DAMAGE                           = 1225823,
    SPELL_DH_REAP_ENERGIZE                         = 1261679,
    SPELL_DH_REAPERS_TOLL                          = 1245470,
    SPELL_DH_REAPERS_TOLL_ENABLER                  = 1245523,
    SPELL_DH_REPEAT_DECREE_CONDUIT                 = 339895,
    SPELL_DH_RESTLESS_HUNTER_TALENT                = 390142,
    SPELL_DH_RESTLESS_HUNTER_BUFF                  = 390212,
    SPELL_DH_RETALIATION_TALENT                    = 389729,
    SPELL_DH_RETALIATION_PROC                      = 391160,
    SPELL_DH_SCYTHES_EMBRACE                       = 1246558,
    SPELL_DH_SEVER                                 = 235964,
    SPELL_DH_SHATTERED_RESTORATION                 = 389824,
    SPELL_DH_SHATTER_SOUL                          = 210038,
    SPELL_DH_SHATTER_SOUL_VENGEANCE_FRONT_RIGHT    = 209980,
    SPELL_DH_SHATTER_SOUL_VENGEANCE_BACK_RIGHT     = 209981,
    SPELL_DH_SHATTERED_SOUL                        = 226258,
    SPELL_DH_SHATTERED_SOULS_V_DEMON_TRIGGER       = 226264,
    SPELL_DH_SHATTERED_SOULS_V_SHATTERED_TRIGGER   = 226263,
    SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_RIGHT  = 1223445,
    SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_LEFT   = 1223448,
    SPELL_DH_SHATTERED_SOUL_LESSER_RIGHT           = 228533,
    SPELL_DH_SHATTERED_SOUL_LESSER_LEFT            = 237867,
    SPELL_DH_SHATTERED_SOULS_DEVOURER              = 1227619,
    SPELL_DH_SHATTERED_SOULS_DEVOURER_DUMMY        = 1223450,
    SPELL_DH_SHATTERED_SOULS_HAVOC                 = 209651,
    SPELL_DH_SHATTERED_SOULS_HAVOC_DEMON_TRIGGER   = 226370,
    SPELL_DH_SHATTERED_SOULS_HAVOC_LESSER_TRIGGER  = 228536,
    SPELL_DH_SHATTERED_SOULS_HAVOC_SHATTERED_TRIGGER = 209687,
    SPELL_DH_SHATTERED_SOULS_MARKER                = 221461,
    SPELL_DH_SHATTERED_SOULS_VENGEANCE             = 204254,
    SPELL_DH_SHEAR                                 = 203782,
    SPELL_DH_SHEAR_PASSIVE                         = 203783,
    SPELL_DH_SINGULAR_STRIKES_TALENT               = 1272770,
    SPELL_DH_SHIFT_VISUAL_DEST                     = 1234818,
    SPELL_DH_SHIFT_CHARGE                          = 1242880,
    SPELL_DH_SIGIL_OF_CHAINS                       = 202138,
    SPELL_DH_SIGIL_OF_CHAINS_GRIP                  = 208674,
    SPELL_DH_SIGIL_OF_CHAINS_JUMP                  = 208674,
    SPELL_DH_SIGIL_OF_CHAINS_SLOW                  = 204843,
    SPELL_DH_SIGIL_OF_CHAINS_SNARE                 = 204843,
    SPELL_DH_SIGIL_OF_CHAINS_TARGET_SELECT         = 204834,
    SPELL_DH_SIGIL_OF_CHAINS_VISUAL                = 208673,
    SPELL_DH_SIGIL_OF_FLAME                        = 204596,
    SPELL_DH_SIGIL_OF_FLAME_AOE                    = 204598,
    SPELL_DH_SIGIL_OF_FLAME_ENERGIZE               = 389787,
    SPELL_DH_SIGIL_OF_FLAME_FLAME_CRASH            = 228973,
    SPELL_DH_SIGIL_OF_FLAME_VISUAL                 = 208710,
    SPELL_DH_SIGIL_OF_MISERY                       = 207684,
    SPELL_DH_SIGIL_OF_MISERY_AOE                   = 207685,
    SPELL_DH_SIGIL_OF_SILENCE                      = 202137,
    SPELL_DH_SIGIL_OF_SILENCE_AOE                  = 204490,
    SPELL_DH_SIGIL_OF_SPITE                        = 390163,
    SPELL_DH_SIGIL_OF_SPITE_AOE                    = 389860,
    SPELL_DH_SOULMONGER_ABSORB                     = 391234,
    SPELL_DH_SOUL_BARRIER                          = 227225,
    SPELL_DH_SOUL_CLEANSE_TALENT                   = 1266496,
    SPELL_DH_SOUL_CLEANSE_DISPEL                   = 1266617,
    SPELL_DH_SOUL_CLEAVE                           = 228477,
    SPELL_DH_SOUL_CLEAVE_DMG                       = 228478,
    SPELL_DH_SOUL_FRAGMENT_COUNTER                 = 203981,
    SPELL_DH_SOUL_FRAGMENT_DEVOURER                = 1223412,
    SPELL_DH_SOUL_FRAGMENTS_DEVOURER_COUNTER       = 1245577,
    SPELL_DH_SOUL_FRAGMENTS_DAMAGE_TAKEN_TRACKER   = 210788,
    SPELL_DH_SOUL_FURNACE_DAMAGE_BUFF              = 391172,
    SPELL_DH_SOUL_IMMOLATION                       = 1241937,
    SPELL_DH_SOUL_IMMOLATION_ENERGIZE              = 1242475,
    SPELL_DH_SOUL_RENDING                          = 204909,
    SPELL_DH_SOULSHAPER_TALENT                     = 1238739,
    SPELL_DH_SPIRIT_BOMB_DAMAGE                    = 218677,
    SPELL_DH_SPIRIT_BOMB_HEAL                      = 227255,
    SPELL_DH_SPIRIT_BOMB_VISUAL                    = 218678,
    SPELL_DH_STUDENT_OF_SUFFERING_TALENT           = 452412,
    SPELL_DH_STUDENT_OF_SUFFERING_AURA             = 453239,
    SPELL_DH_SWALLOWED_ANGER                       = 320313,
    SPELL_DH_TACTICAL_RETREAT_ENERGIZE             = 389890,
    SPELL_DH_TACTICAL_RETREAT_TALENT               = 389688,
    SPELL_DH_THE_HUNT_DAMAGE_DEVOURER              = 1246168,
    SPELL_DH_THE_HUNT_DAMAGE_HAVOC                 = 370969,
    SPELL_DH_THROW_GLAIVE                          = 185123,
    SPELL_DH_UNCONTAINED_FEL                       = 209261,
    SPELL_DH_VENGEANCE_DEMON_HUNTER                = 212613,
    SPELL_DH_VENGEFUL_BONDS                        = 320635,
    SPELL_DH_VENGEFUL_RETREAT                      = 198813,
    SPELL_DH_VENGEFUL_RETREAT_TRIGGER              = 198793,
    SPELL_DH_VOIDBLADE                             = 1245412,
    SPELL_DH_VOIDBLADE_CHARGE                      = 1241285,
    SPELL_DH_VOIDBLADE_DAMAGE                      = 1245414,
    SPELL_DH_VOIDGLARE_BOON_ENERGIZE               = 1241922,
    SPELL_DH_VOIDGLARE_BOON_TALENT                 = 1240202,
    SPELL_DH_VOIDRUSH_TALENT                       = 1272422,
    SPELL_DH_VOIDSTEP                              = 1223157,
    SPELL_DH_VOID_METAMORPHOSIS_BUFF               = 1217607,
    SPELL_DH_VOID_NOVA                             = 1234195,
    SPELL_DH_VOID_RAY_DAMAGE                       = 1213649,
    SPELL_DH_VOID_RAY_DAMAGE_METAMORPHOSIS         = 1214595,
    SPELL_DH_WASTE_NOT_TALENT                      = 1223918,
    SPELL_DH_WAVE_OF_DEBILITATION_TALENT           = 452403,
    SPELL_DH_WAVE_OF_DEBILITATION_SLOW             = 453263,
    SPELL_DH_WINGS_OF_WRATH                        = 1266493
};

enum DemonHunterSpellCategories
{
    SPELL_CATEGORY_DH_EYE_BEAM      = 1582,
    SPELL_CATEGORY_DH_BLADE_DANCE   = 1640
};

struct spell_dh_shattered_souls_base_lesser
{
    static constexpr std::array<DemonHunterSpells, 2> DevourerSpells = { SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_RIGHT, SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_LEFT };
    static constexpr std::array<DemonHunterSpells, 2> HavocSpells = { SPELL_DH_SHATTERED_SOUL_LESSER_RIGHT, SPELL_DH_SHATTERED_SOUL_LESSER_LEFT };
    static constexpr std::array<DemonHunterSpells, 2> VengeanceSpells = { SPELL_DH_SHATTER_SOUL_VENGEANCE_FRONT_RIGHT, SPELL_DH_SHATTER_SOUL_VENGEANCE_BACK_RIGHT };

    static bool Validate()
    {
        return SpellScriptBase::ValidateSpellInfo(DevourerSpells)
            && SpellScriptBase::ValidateSpellInfo(HavocSpells)
            && SpellScriptBase::ValidateSpellInfo(VengeanceSpells);
    }

    static void CreateFragments(Unit* source, Unit* dh, int32 count)
    {
        std::span<DemonHunterSpells const> spells = HavocSpells;
        if (Player* player = dh->ToPlayer())
        {
            if (player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterDevourer)
                spells = DevourerSpells;
            else if (player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterVengeance)
                spells = VengeanceSpells;
        }

        for (int32 i = 0; i < count; ++i)
            source->CastSpell(dh, Trinity::Containers::SelectRandomContainerElement(spells), TRIGGERED_DONT_REPORT_CAST_ERROR);
    }
};

static bool IsVengeanceDemonHunter(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterVengeance;
}

// 206416 - First Blood
class spell_dh_first_blood : public AuraScript
{
public:
    ObjectGuid const& GetFirstTarget() const { return _firstTargetGUID; }
    void SetFirstTarget(ObjectGuid const& targetGuid) { _firstTargetGUID = targetGuid; }

private:
    void Register() override
    {
    }

private:
    ObjectGuid _firstTargetGUID;
};

// Called by 232893 - Felblade
class spell_dh_army_unto_oneself : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ARMY_UNTO_ONESELF, SPELL_DH_BLADE_WARD });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_ARMY_UNTO_ONESELF);
    }

    void ApplyBladeWard() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_BLADE_WARD, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_army_unto_oneself::ApplyBladeWard);
    }
};

// Every kind of Soul Fragment, lets abilities consume them from a distance
struct at_dh_shattered_souls_base : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    virtual void Consume(Unit* unit) = 0;

    static bool HasFragmentInRange(Unit const* owner, float range)
    {
        return std::ranges::any_of(owner->GetAreaTriggers([](AreaTrigger const*) { return true; }), [=](AreaTrigger* areaTrigger)
        {
            return dynamic_cast<at_dh_shattered_souls_base*>(areaTrigger->AI()) && !areaTrigger->IsRemoved() && areaTrigger->IsWithinDist(owner, range);
        });
    }

    // Consumes up to maxCount fragments, oldest first. Returns the number of consumed fragments
    static int32 ConsumeFragments(Unit* owner, int32 maxCount, float range)
    {
        int32 consumed = 0;
        for (AreaTrigger* areaTrigger : owner->GetAreaTriggers([](AreaTrigger const*) { return true; }))
        {
            if (consumed >= maxCount)
                break;

            at_dh_shattered_souls_base* fragment = dynamic_cast<at_dh_shattered_souls_base*>(areaTrigger->AI());
            if (!fragment || areaTrigger->IsRemoved() || !areaTrigger->IsWithinDist(owner, range))
                continue;

            fragment->Consume(owner);
            ++consumed;
        }
        return consumed;
    }
};

// 188499 - Blade Dance
// 210152 - Death Sweep
class spell_dh_blade_dance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FIRST_BLOOD });
    }

    void DecideFirstTarget(std::list<WorldObject*>& targetList)
    {
        if (targetList.empty())
            return;

        Aura* aura = GetCaster()->GetAura(SPELL_DH_FIRST_BLOOD);
        if (!aura)
            return;

        ObjectGuid firstTargetGUID = ObjectGuid::Empty;
        ObjectGuid selectedTarget = GetCaster()->GetTarget();

        // Prefer the selected target if he is one of the enemies
        if (targetList.size() > 1 && !selectedTarget.IsEmpty())
        {
            auto it = std::find_if(targetList.begin(), targetList.end(), [selectedTarget](WorldObject* object)
            {
                return object->GetGUID() == selectedTarget;
            });
            if (it != targetList.end())
                firstTargetGUID = (*it)->GetGUID();
        }

        if (firstTargetGUID.IsEmpty())
            firstTargetGUID = targetList.front()->GetGUID();

        if (spell_dh_first_blood* script = aura->GetScript<spell_dh_first_blood>())
            script->SetFirstTarget(firstTargetGUID);
    }

    // Custom: the blades also collect every Soul Fragment they can reach. Not part of the original spell, gives no damage
    void CollectSoulFragments() const
    {
        Unit* caster = GetCaster();
        at_dh_shattered_souls_base::ConsumeFragments(caster, std::numeric_limits<int32>::max(), GetEffectInfo(EFFECT_0).CalcRadius(caster).Max);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_dh_blade_dance::CollectSoulFragments);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_blade_dance::DecideFirstTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 199552, 200685 - Blade Dance
// 210153, 210155 - Death Sweep
// With First Blood the first target is struck by a separate single target spell that deals Chaos damage
class spell_dh_blade_dance_damage : public SpellScript
{
public:
    static uint32 GetFirstBloodSpell(uint32 spellId)
    {
        switch (spellId)
        {
            case SPELL_DH_BLADE_DANCE_DAMAGE:
                return SPELL_DH_FIRST_BLOOD_BLADE_DANCE;
            case SPELL_DH_BLADE_DANCE_FINAL_DAMAGE:
                return SPELL_DH_FIRST_BLOOD_BLADE_DANCE_FINAL;
            case SPELL_DH_DEATH_SWEEP_DAMAGE:
                return SPELL_DH_FIRST_BLOOD_DEATH_SWEEP;
            case SPELL_DH_DEATH_SWEEP_FINAL_DAMAGE:
                return SPELL_DH_FIRST_BLOOD_DEATH_SWEEP_FINAL;
            default:
                return 0;
        }
    }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FIRST_BLOOD, SPELL_DH_FIRST_BLOOD_BLADE_DANCE, SPELL_DH_FIRST_BLOOD_BLADE_DANCE_FINAL,
            SPELL_DH_FIRST_BLOOD_DEATH_SWEEP, SPELL_DH_FIRST_BLOOD_DEATH_SWEEP_FINAL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FIRST_BLOOD);
    }

    void ExtractFirstTarget(std::list<WorldObject*>& targets)
    {
        Aura const* firstBlood = GetCaster()->GetAura(SPELL_DH_FIRST_BLOOD);
        if (!firstBlood)
            return;

        spell_dh_first_blood const* script = firstBlood->GetScript<spell_dh_first_blood>();
        if (!script)
            return;

        auto itr = std::ranges::find(targets, script->GetFirstTarget(), [](WorldObject const* target) { return target->GetGUID(); });
        if (itr == targets.end())
            return;

        _firstTarget = (*itr)->ToUnit();
        targets.erase(itr);
    }

    void HandleFirstBlood() const
    {
        uint32 firstBloodSpell = GetFirstBloodSpell(GetSpellInfo()->Id);
        if (!_firstTarget || !_firstTarget->IsAlive() || !firstBloodSpell)
            return;

        // Keep the cast id of Blade Dance, bonuses given to the whole cast are looked up by it
        GetCaster()->CastSpell(_firstTarget, firstBloodSpell, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .OriginalCastId = GetSpell()->m_originalCastId
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_blade_dance_damage::ExtractFirstTarget, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_dh_blade_dance_damage::HandleFirstBlood);
    }

    Unit* _firstTarget = nullptr;
};

// 391374, 391378 - Blade Dance (First Blood)
// 393054, 393055 - Death Sweep (First Blood)
class spell_dh_first_blood_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (AuraEffect const* firstBlood = GetCaster()->GetAuraEffect(SPELL_DH_FIRST_BLOOD, EFFECT_0))
            AddPct(pctMod, firstBlood->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_first_blood_damage::HandleDamage);
    }
};

namespace ImmolationAuras
{
    constexpr uint32 TalentAFireInside = 427775;

    struct Slot
    {
        uint32 Aura;
        uint32 InitialDamage;
        uint32 PeriodicDamage;
    };

    // A Fire Inside allows several auras at the same time, every one of them has its own set of spells
    constexpr std::array<Slot, 5> Slots =
    { {
        { .Aura = 258920, .InitialDamage = 258921, .PeriodicDamage = 258922 },
        { .Aura = 427912, .InitialDamage = 427904, .PeriodicDamage = 427908 },
        { .Aura = 427913, .InitialDamage = 427905, .PeriodicDamage = 427910 },
        { .Aura = 427914, .InitialDamage = 427906, .PeriodicDamage = 427911 },
        { .Aura = 427915, .InitialDamage = 427907, .PeriodicDamage = 427916 }
    } };

    Slot const* FindByAura(uint32 spellId)
    {
        auto itr = std::ranges::find(Slots, spellId, &Slot::Aura);
        return itr != Slots.end() ? &*itr : nullptr;
    }

    Slot const* FindByDamage(uint32 spellId)
    {
        auto itr = std::ranges::find_if(Slots, [=](Slot const& slot) { return slot.InitialDamage == spellId || slot.PeriodicDamage == spellId; });
        return itr != Slots.end() ? &*itr : nullptr;
    }

    // The first aura that isn't active, or the one that expires first if all of them are
    uint32 SelectAura(Unit const* unit)
    {
        if (!unit->HasAura(TalentAFireInside))
            return SPELL_DH_IMMOLATION_AURA;

        uint32 shortestSpellId = SPELL_DH_IMMOLATION_AURA;
        int32 shortestDuration = std::numeric_limits<int32>::max();
        for (Slot const& slot : Slots)
        {
            Aura const* aura = unit->GetAura(slot.Aura);
            if (!aura)
                return slot.Aura;

            if (aura->GetDuration() < shortestDuration)
            {
                shortestDuration = aura->GetDuration();
                shortestSpellId = slot.Aura;
            }
        }

        return shortestSpellId;
    }

    // True for casts of Immolation Aura that only trigger one of the additional auras, see spell_dh_a_fire_inside
    bool IsReplaced(Spell const* spell)
    {
        return spell->GetSpellInfo()->Id == SPELL_DH_IMMOLATION_AURA && !spell->GetUnitTargetCountForEffect(EFFECT_0);
    }
}

// 427775 - A Fire Inside (attached to 258920 - Immolation Aura)
class spell_dh_a_fire_inside : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return std::ranges::all_of(ImmolationAuras::Slots, [](ImmolationAuras::Slot const& slot)
        {
            return ValidateSpellInfo({ slot.Aura, slot.InitialDamage, slot.PeriodicDamage });
        });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(ImmolationAuras::TalentAFireInside);
    }

    void OnPrecast() override
    {
        _auraSpellId = ImmolationAuras::SelectAura(GetCaster());
    }

    void PreventEffect(WorldObject*& target) const
    {
        if (_auraSpellId != GetSpellInfo()->Id)
            target = nullptr;
    }

    void HandleAfterCast() const
    {
        if (_auraSpellId != GetSpellInfo()->Id)
            GetCaster()->CastSpell(GetCaster(), _auraSpellId, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_IGNORE_GCD | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
            });
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_a_fire_inside::PreventEffect, EFFECT_ALL, TARGET_UNIT_CASTER);
        AfterCast += SpellCastFn(spell_dh_a_fire_inside::HandleAfterCast);
    }

    uint32 _auraSpellId = SPELL_DH_IMMOLATION_AURA;
};

// 427775 - A Fire Inside (attached to the damage spells of Immolation Aura)
class spell_dh_a_fire_inside_damage : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->HasAura(ImmolationAuras::TalentAFireInside);
    }

    // Chaos damage instead of Fire. Without the physical part, which would let armor reduce it
    void OnPrecast() override
    {
        GetSpell()->SetSpellSchoolMask(SPELL_SCHOOL_MASK_MAGIC);
    }

    void Register() override { }
};

// 1266316 - Burn It Out (attached to 258920 - Immolation Aura and 1241937 - Soul Immolation)
class spell_dh_burn_it_out : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_BURN_IT_OUT_TALENT, SPELL_DH_BURN_IT_OUT_DISPEL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_BURN_IT_OUT_TALENT);
    }

    void HandleBurnItOut() const
    {
        if (ImmolationAuras::IsReplaced(GetSpell()))
            return;

        GetCaster()->CastSpell(GetCaster(), SPELL_DH_BURN_IT_OUT_DISPEL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_burn_it_out::HandleBurnItOut);
    }
};

// 320374 - Burning Hatred (attached to 258922 - Immolation Aura)
class spell_dh_burning_hatred : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_BURNING_HATRED })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && spellInfo->GetEffect(EFFECT_1).IsEffect(SPELL_EFFECT_ENERGIZE);
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_DH_BURNING_HATRED);
    }

    static void HandleBurningHatred(SpellScript const&, WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_burning_hatred::HandleBurningHatred, EFFECT_1, TARGET_UNIT_CASTER);
    }
};

// 391191 - Burning Wound
class spell_dh_burning_wound : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BURNING_WOUND_TALENT, EFFECT_1 } });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const;

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_burning_wound::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 391189 - Burning Wound
class spell_dh_burning_wound_talent : public AuraScript
{
public:
    // may be active on a limited number of targets, the one that runs out first makes room for the new one
    void AddTarget(Unit* newTarget)
    {
        Unit* caster = GetUnitOwner();
        std::erase(_targets, newTarget->GetGUID());
        std::erase_if(_targets, [caster](ObjectGuid const& guid)
        {
            Unit const* target = ObjectAccessor::GetUnit(*caster, guid);
            return !target || !target->HasAura(SPELL_DH_BURNING_WOUND_DEBUFF, caster->GetGUID());
        });

        std::size_t maxTargets = std::max(GetEffect(EFFECT_1)->GetAmountAsInt(), 1);
        while (_targets.size() >= maxTargets)
        {
            auto shortest = std::ranges::min_element(_targets, {}, [caster](ObjectGuid const& guid)
            {
                return ObjectAccessor::GetUnit(*caster, guid)->GetAura(SPELL_DH_BURNING_WOUND_DEBUFF, caster->GetGUID())->GetDuration();
            });
            ObjectAccessor::GetUnit(*caster, *shortest)->RemoveAurasDueToSpell(SPELL_DH_BURNING_WOUND_DEBUFF, caster->GetGUID());
            _targets.erase(shortest);
        }

        _targets.push_back(newTarget->GetGUID());
    }

private:
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_DH_BURNING_WOUND_DEBUFF });
    }

    void Register() override
    {
    }

    std::vector<ObjectGuid> _targets;
};

void spell_dh_burning_wound::HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
{
    if (Unit* caster = GetCaster())
        if (Aura* talent = caster->GetAura(SPELL_DH_BURNING_WOUND_TALENT))
            if (spell_dh_burning_wound_talent* script = talent->GetScript<spell_dh_burning_wound_talent>())
                script->AddTarget(GetTarget());
}

// Called by 203819 - Demon Spikes
class spell_dh_calcified_spikes : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CALCIFIED_SPIKES_TALENT, SPELL_DH_CALCIFIED_SPIKES_MOD_DAMAGE });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_CALCIFIED_SPIKES_TALENT);
    }

    void HandleAfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_CALCIFIED_SPIKES_MOD_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_calcified_spikes::HandleAfterRemove, EFFECT_1, SPELL_AURA_MOD_ARMOR_PCT_FROM_STAT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 391171 - Calcified Spikes
class spell_dh_calcified_spikes_periodic : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (AuraEffect* damagePctTaken = GetEffect(EFFECT_0))
            damagePctTaken->ChangeAmount(damagePctTaken->GetAmount() + 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_calcified_spikes_periodic::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 255260 - Chaos Brand
class spell_dh_chaos_brand : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHAOS_BRAND_DEBUFF });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        Unit const* target = eventInfo.GetActionTarget();
        return damageInfo && damageInfo->GetDamage() > 0 && target && target->IsAlive() && target != eventInfo.GetActor()
            && !target->HasAura(SPELL_DH_CHAOS_BRAND_DEBUFF);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_DH_CHAOS_BRAND_DEBUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_chaos_brand::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_chaos_brand::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1490 - Chaos Brand (no duration: lasts until the target leaves combat)
class spell_dh_chaos_brand_debuff : public AuraScript
{
    void HandleEnterLeaveCombat(bool isNowInCombat)
    {
        if (!isNowInCombat)
            Remove();
    }

    void Register() override
    {
        OnEnterLeaveCombat += AuraEnterLeaveCombatFn(spell_dh_chaos_brand_debuff::HandleEnterLeaveCombat);
    }
};

// 179057 - Chaos Nova
// 1234195 - Void Nova
class spell_dh_chaos_nova : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_FOCUSED_IRE_TALENT, EFFECT_0 }, { SPELL_DH_ISOLATED_PREY_STUN, EFFECT_0 } });
    }

    bool IsPrimaryTarget(Unit const* target) const
    {
        if (Unit const* explicitTarget = GetExplTargetUnit())
            if (GetSpellInfo()->Id == SPELL_DH_VOID_NOVA)
                return target == explicitTarget;

        return target->GetGUID() == GetCaster()->GetTarget();
    }

    void HandleStunDuration() const
    {
        Aura* stun = GetHitAura();
        if (!stun)
            return;

        int32 bonus = 0;
        if (AuraEffect const* focusedIre = GetCaster()->GetAuraEffect(SPELL_DH_FOCUSED_IRE_TALENT, EFFECT_0))
            if (IsPrimaryTarget(GetHitUnit()))
                bonus += focusedIre->GetAmountAsInt();

        if (GetSpellInfo()->Id == SPELL_DH_CHAOS_NOVA)
            if (AuraEffect const* isolatedPrey = GetCaster()->GetAuraEffect(SPELL_DH_ISOLATED_PREY_STUN, EFFECT_0))
                if (GetUnitTargetCountForEffect(EFFECT_0) == 1)
                    bonus += isolatedPrey->GetAmountAsInt();

        if (!bonus)
            return;

        stun->SetMaxDuration(stun->GetMaxDuration() + bonus);
        stun->SetDuration(stun->GetDuration() + bonus);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_chaos_nova::HandleStunDuration);
    }
};

// 197125 - Chaos Strike
class spell_dh_chaos_strike : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHAOS_STRIKE_ENERGIZE });
    }

    void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SPELL_DH_CHAOS_STRIKE_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_chaos_strike::HandleEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 344862 - Chaos Strike
class spell_dh_chaos_strike_initial : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHAOS_STRIKE });
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_CHAOS_STRIKE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_GCD | TRIGGERED_IGNORE_POWER_COST | TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_chaos_strike_initial::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Called by 188499 - Blade Dance and 210152 - Death Sweep
class spell_dh_chaos_theory : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!ValidateSpellInfo({ SPELL_DH_CHAOS_THEORY_CRIT })
            || !ValidateSpellEffect({ { SPELL_DH_CHAOS_THEORY_TALENT, EFFECT_1 } }))
            return false;

        SpellInfo const* chaosTheory = sSpellMgr->AssertSpellInfo(SPELL_DH_CHAOS_THEORY_TALENT, DIFFICULTY_NONE);
        return chaosTheory->GetEffect(EFFECT_0).CalcValue() < chaosTheory->GetEffect(EFFECT_1).CalcValue();
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_CHAOS_THEORY_TALENT);
    }

    void ChaosTheory() const
    {
        Unit* caster = GetCaster();
        Aura const* chaosTheory = caster->GetAura(SPELL_DH_CHAOS_THEORY_TALENT);
        if (!chaosTheory)
            return;

        AuraEffect const* min = chaosTheory->GetEffect(EFFECT_0);
        AuraEffect const* max = chaosTheory->GetEffect(EFFECT_1);
        if (!min || !max)
            return;

        SpellEffectValue critChance = frand(min->GetAmount(), max->GetAmount());
        caster->CastSpell(caster, SPELL_DH_CHAOS_THEORY_CRIT, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, critChance } }
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_chaos_theory::ChaosTheory);
    }
};

// 390195 - Chaos Theory
class spell_dh_chaos_theory_drop_charge : public AuraScript
{
    void Prepare(ProcEventInfo const& /*eventInfo*/)
    {
        PreventDefaultAction();
        // delayed charge drop - this aura must be removed after Chaos Strike does damage and after it procs power refund
        GetAura()->DropChargeDelayed(500);
    }

    void Register() override
    {
        DoPrepareProc += AuraProcFn(spell_dh_chaos_theory_drop_charge::Prepare);
    }
};

// Called by 191427 - Metamorphosis
class spell_dh_chaotic_transformation : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHAOTIC_TRANSFORMATION })
            && sSpellCategoryStore.LookupEntry(SPELL_CATEGORY_DH_EYE_BEAM)
            && sSpellCategoryStore.LookupEntry(SPELL_CATEGORY_DH_BLADE_DANCE);
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_CHAOTIC_TRANSFORMATION);
    }

    void HandleCooldown() const
    {
        GetCaster()->GetSpellHistory()->ResetCooldowns([](SpellHistory::CooldownEntry const& cooldown)
        {
            uint32 category = sSpellMgr->AssertSpellInfo(cooldown.SpellId, DIFFICULTY_NONE)->CategoryId;
            return category == SPELL_CATEGORY_DH_EYE_BEAM || category == SPELL_CATEGORY_DH_BLADE_DANCE;
        }, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_chaotic_transformation::HandleCooldown);
    }
};

// 213010 - Charred Warblades
class spell_dh_charred_warblades : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHARRED_WARBLADES_HEAL });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE;
    }

    void HandleAfterProc(ProcEventInfo& eventInfo)
    {
        _healAmount += CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), GetEffect(EFFECT_0)->GetAmount());
    }

    void HandleDummyTick(AuraEffect const* aurEff)
    {
        if (_healAmount == 0)
            return;

        GetTarget()->CastSpell(GetTarget(), SPELL_DH_CHARRED_WARBLADES_HEAL,
            CastSpellExtraArgs(TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR)
            .SetTriggeringAura(aurEff)
            .AddSpellBP0(_healAmount));

        _healAmount = 0;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_charred_warblades::CheckProc);
        AfterProc += AuraProcFn(spell_dh_charred_warblades::HandleAfterProc);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_charred_warblades::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    uint32 _healAmount = 0;
};

// Called by 212084 - Fel Devastation and 198013 - Eye Beam
class spell_dh_collective_anguish : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_COLLECTIVE_ANGUISH, SPELL_DH_FEL_DEVASTATION, SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM, SPELL_DH_COLLECTIVE_ANGUISH_FEL_DEVASTATION });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_COLLECTIVE_ANGUISH);
    }

    void HandleEyeBeam() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void HandleFelDevastation() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_COLLECTIVE_ANGUISH_FEL_DEVASTATION, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        if (m_scriptSpellId == SPELL_DH_FEL_DEVASTATION)
            AfterCast += SpellCastFn(spell_dh_collective_anguish::HandleEyeBeam);
        else
            AfterCast += SpellCastFn(spell_dh_collective_anguish::HandleFelDevastation);
    }
};

// 391057 - Eye Beam
class spell_dh_collective_anguish_eye_beam : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM_DAMAGE });
    }

    void HandleEffectPeriodic(AuraEffect const* aurEff) const
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(nullptr, SPELL_DH_COLLECTIVE_ANGUISH_EYE_BEAM_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_collective_anguish_eye_beam::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 473662 - Consume
class spell_dh_consume_energize : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo ({ SPELL_DH_CONSUME_ENERGIZE });
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_CONSUME_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_consume_energize::HandleAfterCast);
    }
};

// 203794 - Consume Soul
class spell_dh_consume_soul_vengeance_lesser : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SOUL_FRAGMENTS_DAMAGE_TAKEN_TRACKER, EFFECT_0 }, { SPELL_DH_SHEAR_PASSIVE, EFFECT_2 } });
    }

    void CalcHealingFromDamageTaken(SpellEffectInfo const& /*effectInfo*/, Unit const* victim, int32& /*healing*/, int32& flatMod, float& /*pctMod*/) const
    {
        AuraEffect* damageTakenTracker = GetCaster()->GetAuraEffect(SPELL_DH_SOUL_FRAGMENTS_DAMAGE_TAKEN_TRACKER, EFFECT_0);
        if (!damageTakenTracker)
            return;

        Aura const* shearPassive = GetCaster()->GetAura(SPELL_DH_SHEAR_PASSIVE);
        if (!shearPassive || !shearPassive->HasEffect(EFFECT_1) || !shearPassive->HasEffect(EFFECT_2))
            return;

        flatMod += std::max<SpellEffectValue>(CalculatePct(damageTakenTracker->CalculateAmount(GetCaster()), shearPassive->GetEffect(EFFECT_1)->GetAmount()),
            victim->CountPctFromMaxHealth(shearPassive->GetEffect(EFFECT_2)->GetAmount()));
    }

    void Register() override
    {
        CalcHealing += SpellCalcHealingFn(spell_dh_consume_soul_vengeance_lesser::CalcHealingFromDamageTaken);
    }
};

// 320413 - Critical Chaos
class spell_dh_critical_chaos : public AuraScript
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
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_critical_chaos::CalcAmount, EFFECT_0, SPELL_AURA_ADD_FLAT_MODIFIER);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_critical_chaos::UpdatePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// Soul Fragments that Reap, Cull and Eradicate gather, shared by the gathering itself and Soulshaper
struct DevourerSoulGathering
{
    static std::vector<AreaTrigger*> GetFragments(Unit const* caster, SpellInfo const* gatheringSpell)
    {
        AuraEffect const* shatteredSouls = caster->GetAuraEffect(SPELL_DH_SHATTERED_SOULS_DEVOURER, EFFECT_1);
        if (!shatteredSouls)
            return {};

        float range = gatheringSpell->GetMaxRange();

        std::vector<AreaTrigger*> soulFragments = caster->GetAreaTriggers(SPELL_DH_SOUL_FRAGMENT_DEVOURER);
        Trinity::Containers::EraseIf(soulFragments, [caster, range](AreaTrigger const* at) { return !at->IsWithinDist(caster, range); });

        // Moment of Craving uses charges, spell mods with charges don't update the amount of passive auras so calculate it here
        std::size_t maxFragments = std::size_t(std::max<SpellEffectValue>(shatteredSouls->GetSpellEffectInfo().CalcValue(caster), 0));
        if (soulFragments.size() > maxFragments)
            soulFragments.resize(maxFragments);

        return soulFragments;
    }
};

// Number of gathered Soul Fragments, passed from Reap, Cull and Eradicate to their damage spells
struct SoulshaperArgs
{
    std::size_t SoulFragments = 0;
};

// 1245453 - Cull
class spell_dh_cull : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CULL_DAMAGE });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/) const
    {
        // Soul Fragments are gathered right after this hit
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_CULL_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .CustomArg = SoulshaperArgs{ .SoulFragments = DevourerSoulGathering::GetFragments(GetCaster(), GetSpellInfo()).size() }
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_cull::HandleDamage, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 389718 - Cycle of Binding
class spell_dh_cycle_of_binding : public AuraScript
{
    static constexpr std::array<uint32, 5> SigilSpellsIds = { SPELL_DH_SIGIL_OF_CHAINS, SPELL_DH_SIGIL_OF_FLAME, SPELL_DH_SIGIL_OF_MISERY, SPELL_DH_SIGIL_OF_SILENCE, SPELL_DH_SIGIL_OF_SPITE };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(SigilSpellsIds);
    }

    void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo const& /*eventInfo*/) const
    {
        SpellHistory* history = GetTarget()->GetSpellHistory();
        SpellHistory::Duration amount = duration_cast<SpellHistory::Duration>(FloatSeconds(-aurEff->GetAmount()));

        for (uint32 spellId : SigilSpellsIds)
            history->ModifyCooldown(spellId, amount);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_cycle_of_binding::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// Called by 198013 - Eye Beam
class spell_dh_cycle_of_hatred : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CYCLE_OF_HATRED_TALENT, SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION, SPELL_DH_CYCLE_OF_HATRED_REMOVE_STACKS });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_DH_CYCLE_OF_HATRED_TALENT, EFFECT_0);
    }

    void HandleCycleOfHatred() const
    {
        Unit* caster = GetCaster();

        // First calculate cooldown then add another stack
        uint32 cycleOfHatredStack = caster->GetAuraCount(SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION);
        AuraEffect const* cycleOfHatred = caster->GetAuraEffect(SPELL_DH_CYCLE_OF_HATRED_TALENT, EFFECT_0);
        caster->GetSpellHistory()->ModifyCooldown(GetSpellInfo(), -Milliseconds(static_cast<int64>(cycleOfHatred->GetAmount() * cycleOfHatredStack)));

        CastSpellExtraArgs args;
        args.SetTriggerFlags(TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        args.SetTriggeringSpell(GetSpell());

        caster->CastSpell(caster, SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION, args);
        caster->CastSpell(caster, SPELL_DH_CYCLE_OF_HATRED_REMOVE_STACKS, args);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_cycle_of_hatred::HandleCycleOfHatred);
    }
};

// 1214890 - Cycle of Hatred
class spell_dh_cycle_of_hatred_remove_stacks : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (Aura* aura = GetTarget()->GetAura(SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION))
            aura->SetStackAmount(1);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_cycle_of_hatred_remove_stacks::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 258887 - Cycle of Hatred
class spell_dh_cycle_of_hatred_talent : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DH_CYCLE_OF_HATRED_COOLDOWN_REDUCTION);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_cycle_of_hatred_talent::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_cycle_of_hatred_talent::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// Called by 212084 - Fel Devastation
class spell_dh_darkglare_boon : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!ValidateSpellInfo({ SPELL_DH_DARKGLARE_BOON_ENERGIZE, SPELL_DH_FEL_DEVASTATION })
            || !ValidateSpellEffect({ { SPELL_DH_DARKGLARE_BOON, EFFECT_3 } }))
            return false;

        SpellInfo const* darkglareBoon = sSpellMgr->GetSpellInfo(SPELL_DH_DARKGLARE_BOON, DIFFICULTY_NONE);
        return darkglareBoon->GetEffect(EFFECT_0).CalcValue() < darkglareBoon->GetEffect(EFFECT_1).CalcValue()
            && darkglareBoon->GetEffect(EFFECT_2).CalcValue() < darkglareBoon->GetEffect(EFFECT_3).CalcValue();
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_DARKGLARE_BOON);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // Tooltip mentions "fully channelled" being a requirement but ingame it always reduces cooldown and energizes, even when manually cancelled
        //if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
        //    return;

        Unit* target = GetTarget();
        Aura const* darkglareBoon = target->GetAura(SPELL_DH_DARKGLARE_BOON);

        SpellHistory::Duration cooldown, categoryCooldown;
        SpellHistory::GetCooldownDurations(GetSpellInfo(), 0, &cooldown, nullptr, &categoryCooldown);
        SpellEffectValue reductionPct = frand(darkglareBoon->GetEffect(EFFECT_0)->GetAmount(), darkglareBoon->GetEffect(EFFECT_1)->GetAmount());
        SpellHistory::Duration cooldownReduction(CalculatePct(std::max(cooldown, categoryCooldown).count(), reductionPct));

        SpellEffectValue energizeValue = frand(darkglareBoon->GetEffect(EFFECT_2)->GetAmount(), darkglareBoon->GetEffect(EFFECT_3)->GetAmount());

        target->GetSpellHistory()->ModifyCooldown(SPELL_DH_FEL_DEVASTATION, -cooldownReduction);

        target->CastSpell(target, SPELL_DH_DARKGLARE_BOON_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, energizeValue } }
        });
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_dh_darkglare_boon::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 209426 - Darkness
class spell_dh_darkness : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        // Set absorbtion amount to unlimited
        amount = -1;
    }

    void Absorb(AuraEffect const* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount) const
    {
        if (AuraEffect const* chanceEffect = GetEffect(EFFECT_1))
            if (roll_chance(chanceEffect->GetAmount()))
                absorbAmount = dmgInfo.GetDamage();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_darkness::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_dh_darkness::Absorb, EFFECT_0);
    }
};

// 196718 - Darkness
// Id: 6615
struct areatrigger_dh_darkness : AreaTriggerAI
{
    areatrigger_dh_darkness(AreaTrigger* areaTrigger) : AreaTriggerAI(areaTrigger),
        _absorbAuraInfo(sSpellMgr->GetSpellInfo(SPELL_DH_DARKNESS_ABSORB, DIFFICULTY_NONE)) { }

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster || !caster->IsValidAssistTarget(unit, _absorbAuraInfo))
            return;

        caster->CastSpell(unit, SPELL_DH_DARKNESS_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .SpellValueOverrides = { { SPELLVALUE_DURATION, at->GetDuration() } }
        });
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAura(SPELL_DH_DARKNESS_ABSORB, at->GetCasterGuid());
    }

private:
    SpellInfo const* _absorbAuraInfo;
};

// 203819 - Demon Spikes
class spell_dh_deflecting_spikes : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEFLECTING_SPIKES })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && spellInfo->GetEffect(EFFECT_0).IsAura(SPELL_AURA_MOD_PARRY_PERCENT);
    }

    void HandleParryChance(WorldObject*& target) const
    {
        if (!GetCaster()->HasAura(SPELL_DH_DEFLECTING_SPIKES))
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_deflecting_spikes::HandleParryChance, EFFECT_0, TARGET_UNIT_CASTER);
    }
};

// Called by 188499 - Blade Dance and 210152 - Death Sweep
class spell_dh_deflecting_dance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_DEFLECTING_DANCE_TALENT, EFFECT_0 } })
            && ValidateSpellInfo({ SPELL_DH_DEFLECTING_DANCE_ABSORB });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* talent = caster->GetAuraEffect(SPELL_DH_DEFLECTING_DANCE_TALENT, EFFECT_0);
        if (!talent)
            return;

        SpellEffectValue absorb = CalculatePct(SpellEffectValue(caster->GetMaxHealth()), talent->GetAmount());
        caster->CastSpell(caster, SPELL_DH_DEFLECTING_DANCE_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, absorb } }
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_deflecting_dance::HandleAfterCast);
    }
};

// 213410 - Demonic (attached to 212084 - Fel Devastation and 198013 - Eye Beam)
class spell_dh_demonic : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _transformSpellId })
            && ValidateSpellEffect({ { SPELL_DH_DEMONIC, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_DEMONIC, DIFFICULTY_NONE)->GetEffect(EFFECT_0).IsAura();
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_DH_DEMONIC, EFFECT_0);
    }

    void TriggerMetamorphosis() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* demonic = caster->GetAuraEffect(SPELL_DH_DEMONIC, EFFECT_0);
        if (!demonic)
            return;

        int32 duration = demonic->GetAmountAsInt() + GetSpell()->GetChannelDuration();

        if (Aura* aura = caster->GetAura(_transformSpellId))
        {
            aura->SetMaxDuration(aura->GetDuration() + duration);
            aura->SetDuration(aura->GetMaxDuration());
            return;
        }

        SpellCastTargets targets;
        targets.SetUnitTarget(caster);

        Spell* spell = new Spell(caster, sSpellMgr->AssertSpellInfo(_transformSpellId, DIFFICULTY_NONE),
            TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD | TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            ObjectGuid::Empty, GetSpell()->m_castId);
        spell->m_SpellVisual.SpellXSpellVisualID = 0;
        spell->m_SpellVisual.ScriptVisualID = 0;
        spell->SetSpellValue({ SPELLVALUE_DURATION, duration });
        spell->prepare(targets);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_demonic::TriggerMetamorphosis);
    }

    uint32 _transformSpellId;

public:
    explicit spell_dh_demonic(uint32 transformSpellId) : _transformSpellId(transformSpellId) { }
};

// 206478 - Demonic Appetite
class spell_dh_demonic_appetite : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SHATTERED_SOUL_LESSER_RIGHT, SPELL_DH_SHATTERED_SOUL_LESSER_LEFT });
    }

    static void ShatterLesserSoulFragment(AuraScript const&, ProcEventInfo const& procEvent)
    {
        procEvent.GetActionTarget()->CastSpell(procEvent.GetActor(),
            Trinity::Containers::SelectRandomContainerElement(std::array{ SPELL_DH_SHATTERED_SOUL_LESSER_RIGHT, SPELL_DH_SHATTERED_SOUL_LESSER_LEFT }),
            TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_dh_demonic_appetite::ShatterLesserSoulFragment);
    }
};

// 178963 - Consume Soul
// 202644 - Consume Soul
// 228532 - Consume Soul
// 328953 - Consume Soul
// 1238743 - Consume Soul
class spell_dh_demonic_appetite_energize : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONIC_APPETITE_ENERGIZE });
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_DH_DEMONIC_APPETITE);
    }

    void Register() override
    {
        for (SpellEffectInfo const& spellEffectInfo : sSpellMgr->AssertSpellInfo(m_scriptSpellId, DIFFICULTY_NONE)->GetEffects())
            if (spellEffectInfo.IsEffect(SPELL_EFFECT_TRIGGER_SPELL) && spellEffectInfo.TriggerSpell == SPELL_DH_DEMONIC_APPETITE_ENERGIZE)
                OnEffectLaunchTarget += SpellEffectFn(spell_dh_demonic_appetite_energize::PreventHitDefaultEffect, spellEffectInfo.EffectIndex, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 203720 - Demon Spikes
class spell_dh_demon_spikes : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMON_SPIKES });
    }

    void HandleArmor(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_DEMON_SPIKES, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_demon_spikes::HandleArmor, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 205411 - Desperate Instincts
class spell_dh_desperate_instincts : public AuraScript
{
    static void CalculateAmount(AuraScript const&, AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& dmgInfo, uint32& absorbAmount) const
    {
        AuraEffect const* healthLimit = GetEffect(EFFECT_0);
        AuraEffect const* damageReduction = GetEffect(EFFECT_1);
        if (!damageReduction || !healthLimit)
            return;

        Unit* target = GetTarget();
        if (target->HealthBelowPct(healthLimit->GetAmount()))
            absorbAmount = CalculatePct(dmgInfo.GetDamage(), damageReduction->GetAmount());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_desperate_instincts::CalculateAmount, EFFECT_3, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_dh_desperate_instincts::HandleAbsorb, EFFECT_3);
    }
};

// 1240201 - Devourer's Bite
class spell_dh_devourers_bite : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEVOURERS_BITE });
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_DH_DEVOURERS_BITE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_devourers_bite::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 452410 - Enduring Torment
class spell_dh_enduring_torment : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ENDURING_TORMENT_BUFF, SPELL_DH_METAMORPHOSIS_TRANSFORM, SPELL_DH_METAMORPHOSIS_DEVOURER_TRANSFORM });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* target = GetTarget();
        Aura* statBuff = target->GetOwnedAura(SPELL_DH_ENDURING_TORMENT_BUFF);

        if (target->HasAura(SPELL_DH_METAMORPHOSIS_TRANSFORM) || target->HasAura(SPELL_DH_METAMORPHOSIS_DEVOURER_TRANSFORM))
        {
            if (statBuff)
                target->RemoveOwnedAura(statBuff);
        }
        else if (!statBuff)
        {
            target->CastSpell(target, SPELL_DH_ENDURING_TORMENT_BUFF, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_enduring_torment::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 453314 - Enduring Torment
class spell_dh_enduring_torment_buff : public SpellScript
{
    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    template <ChrSpecialization Spec>
    void PreventEffect(WorldObject*& target) const
    {
        if (GetCaster()->ToPlayer()->GetPrimarySpecialization() != Spec)
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_enduring_torment_buff::PreventEffect<ChrSpecialization::DemonHunterHavoc>, EFFECT_0, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_enduring_torment_buff::PreventEffect<ChrSpecialization::DemonHunterHavoc>, EFFECT_1, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_enduring_torment_buff::PreventEffect<ChrSpecialization::DemonHunterDevourer>, EFFECT_2, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_enduring_torment_buff::PreventEffect<ChrSpecialization::DemonHunterDevourer>, EFFECT_3, TARGET_UNIT_CASTER);
    }
};

// 307046 - Elysian Decree (Kyrian)
// 389860 - Sigil of Spite
class spell_dh_elysian_decree : public SpellScript
{
public:
    spell_dh_elysian_decree(uint32 primarySpellId) : _primarySpellId(primarySpellId) { }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { _primarySpellId, EFFECT_2 } })
            && sSpellMgr->AssertSpellInfo(_primarySpellId, DIFFICULTY_NONE)->GetEffect(EFFECT_2).IsEffect(SPELL_EFFECT_DUMMY)
            && spell_dh_shattered_souls_base_lesser::Validate();
    }

    bool Load() override
    {
        _maxFragmentsToCreate = sSpellMgr->AssertSpellInfo(_primarySpellId, GetCastDifficulty())->GetEffect(EFFECT_2).CalcValueAsInt(GetCaster());
        _fragmentsToCreate = _maxFragmentsToCreate;
        return true;
    }

    void CreateLesserSoulFragments(SpellEffIndex effIndex)
    {
        // spawn more than 1 fragment per target if there are less than 3 total targets
        int32 fragments = 1 + std::max(int32(_maxFragmentsToCreate - GetUnitTargetCountForEffect(effIndex)), 0);
        fragments = std::min(fragments, _fragmentsToCreate);

        spell_dh_shattered_souls_base_lesser::CreateFragments(GetHitUnit(), GetCaster(), fragments);

        _fragmentsToCreate -= fragments;
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_elysian_decree::CreateLesserSoulFragments, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

private:
    uint32 _primarySpellId;
    int32 _maxFragmentsToCreate = 0;
    int32 _fragmentsToCreate = 0;
};

// 1225826 - Eradicate
class spell_dh_eradicate : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ERADICATE_DAMAGE, SPELL_DH_ERADICATE_DAMAGE_METAMORPHOSIS, SPELL_DH_VOID_METAMORPHOSIS_BUFF });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();

        // Soul Fragments are gathered right after the first hit, count them once so that every target uses the same amount
        if (!_soulFragments)
            _soulFragments = DevourerSoulGathering::GetFragments(caster, GetSpellInfo()).size();

        caster->CastSpell(GetHitUnit(), caster->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF)
            ? SPELL_DH_ERADICATE_DAMAGE_METAMORPHOSIS : SPELL_DH_ERADICATE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .CustomArg = SoulshaperArgs{ .SoulFragments = *_soulFragments }
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_eradicate::HandleDamage, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

    Optional<std::size_t> _soulFragments;
};

// 1238488 - Moment of Craving (attached to 473728 - Void Ray)
class spell_dh_eradicate_enabler : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ERADICATE_TALENT, SPELL_DH_ERADICATE_ENABLER });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_ERADICATE_TALENT);
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_ERADICATE_ENABLER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_eradicate_enabler::HandleAfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 258860 - Essence Break
class spell_dh_essence_break : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ESSENCE_BREAK_DEBUFF });
    }

    void HandleDebuff(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();

        // debuff application is slightly delayed on official servers (after animation fully finishes playing)
        caster->m_Events.AddEventAtOffset([caster, targets = CastSpellTargetArg(GetHitUnit())]() mutable
        {
            if (!targets.Targets)
                return;

            targets.Targets->Update(caster);

            caster->CastSpell(targets, SPELL_DH_ESSENCE_BREAK_DEBUFF, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }, 300ms);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_essence_break::HandleDebuff, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 198013 - Eye Beam
class spell_dh_eye_beam : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_EYE_BEAM_DAMAGE, SPELL_DH_EMPOWERED_EYE_BEAM_BUFF, SPELL_DH_EMPOWERED_EYE_BEAM_DAMAGE });
    }

    void HandleEffectPeriodic(AuraEffect const* aurEff) const
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(nullptr, caster->HasAura(SPELL_DH_EMPOWERED_EYE_BEAM_BUFF) ? SPELL_DH_EMPOWERED_EYE_BEAM_DAMAGE : SPELL_DH_EYE_BEAM_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_eye_beam::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// Called by 228477 - Soul Cleave
class spell_dh_feast_of_souls : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FEAST_OF_SOULS, SPELL_DH_FEAST_OF_SOULS_PERIODIC_HEAL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FEAST_OF_SOULS);
    }

    void HandleHeal() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_FEAST_OF_SOULS_PERIODIC_HEAL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_feast_of_souls::HandleHeal);
    }
};

// 1237270 - Feast of Souls (attached to 1223628 - Consume Soul)
class spell_dh_feast_of_souls_devourer : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FEAST_OF_SOULS_DEVOURER_TALENT, SPELL_DH_FEAST_OF_SOULS_DEVOURER_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FEAST_OF_SOULS_DEVOURER_TALENT);
    }

    void HandleCharge(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_FEAST_OF_SOULS_DEVOURER_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_feast_of_souls_devourer::HandleCharge, EFFECT_0, SPELL_EFFECT_ENERGIZE);
    }
};

// 212084 - Fel Devastation
class spell_dh_fel_devastation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FEL_DEVASTATION_HEAL });
    }

    void HandlePeriodicEffect(AuraEffect const* aurEff) const
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_DH_FEL_DEVASTATION_HEAL, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_fel_devastation::HandlePeriodicEffect, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// Called by 258920 - Immolation Aura
class spell_dh_fel_flame_fortification : public AuraScript
{
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FEL_FLAME_FORTIFICATION_TALENT, SPELL_DH_FEL_FLAME_FORTIFICATION_MOD_DAMAGE });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_FEL_FLAME_FORTIFICATION_TALENT);
    }

    void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_FEL_FLAME_FORTIFICATION_MOD_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff,
            .OriginalCastId = aurEff->GetBase()->GetCastId()
        });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DH_FEL_FLAME_FORTIFICATION_MOD_DAMAGE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_fel_flame_fortification::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_fel_flame_fortification::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 195072 - Fel Rush
class spell_dh_fel_rush_havoc : public SpellScript
{
    static constexpr float DamageLength = 23.0f; // radius of 192611, further than the dash itself

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FEL_RUSH_DMG, SPELL_DH_FEL_RUSH_GROUND, SPELL_DH_FEL_RUSH_WATER_AIR, SPELL_DH_GLIDE });
    }

    SpellCastResult CheckCast()
    {
        if (GetCaster()->HasUnitState(UNIT_STATE_ROOT))
            return SPELL_FAILED_ROOTED;

        return SPELL_CAST_OK;
    }

    // Before the dash starts, the position of the player is only updated rarely while dashing
    void HandleDamage() const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster->GetPositionWithOffset({ DamageLength, 0.0f, 0.0f, 0.0f }), SPELL_DH_FEL_RUSH_DMG, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void HandleDash() const
    {
        Unit* caster = GetCaster();

        // Only the air version turns off gravity
        bool isInAirOrWater = caster->IsFalling() || caster->IsInWater() || caster->HasAura(SPELL_DH_GLIDE);
        caster->RemoveAurasDueToSpell(SPELL_DH_GLIDE);
        caster->CastSpell(caster, isInAirOrWater ? SPELL_DH_FEL_RUSH_WATER_AIR : SPELL_DH_FEL_RUSH_GROUND, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD | TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dh_fel_rush_havoc::CheckCast);
        OnCast += SpellCastFn(spell_dh_fel_rush_havoc::HandleDamage);
        AfterCast += SpellCastFn(spell_dh_fel_rush_havoc::HandleDash);
    }
};

// 197922 - Fel Rush (ground)
// 197923 - Fel Rush (air and water)
class spell_dh_fel_rush_momentum : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        _wasMovingForward = GetTarget()->HasUnitMovementFlag(MOVEMENTFLAG_FORWARD);
    }

    // The client keeps its horizontal speed while falling, so a dash that ends in the air would continue at dash speed.
    // A knockback replaces that speed with the normal one.
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        if (!target->IsAlive() || target->IsInWater())
            return;

        target->KnockbackFrom(target->GetPosition(), _wasMovingForward ? target->GetSpeed(MOVE_RUN) : 0.0f, 0.0f, 0.0f);
    }

    void Register() override
    {
        // The last effect that changes speed, normal speed and gravity are already restored when it is removed
        SpellEffIndex speedEffect = m_scriptSpellId == SPELL_DH_FEL_RUSH_WATER_AIR ? EFFECT_9 : EFFECT_6;
        AfterEffectApply += AuraEffectApplyFn(spell_dh_fel_rush_momentum::HandleApply, speedEffect, SPELL_AURA_SET_SPEED, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_fel_rush_momentum::HandleRemove, speedEffect, SPELL_AURA_SET_SPEED, AURA_EFFECT_HANDLE_REAL);
    }

    bool _wasMovingForward = false;
};

// 232893 - Felblade
class spell_dh_felblade : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FELBLADE_CHARGE });
    }

    void HandleCharge(SpellEffIndex /*effIndex*/) const
    {
        uint32 spellToCast = GetCaster()->IsWithinMeleeRange(GetHitUnit()) ? SPELL_DH_FELBLADE_DAMAGE : SPELL_DH_FELBLADE_CHARGE;
        GetCaster()->CastSpell(GetHitUnit(), spellToCast, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_felblade::HandleCharge, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 213241 - Felblade Charge
class spell_dh_felblade_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FELBLADE_DAMAGE });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_FELBLADE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_felblade_charge::HandleDamage, EFFECT_0, SPELL_EFFECT_CHARGE);
    }
};

// 203557 - Felblade (Vengeance cooldow reset proc aura)
// 236167 - Felblade (Havoc cooldow reset proc aura)
class spell_dh_felblade_cooldown_reset_proc : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FELBLADE });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        GetTarget()->GetSpellHistory()->ResetCooldown(SPELL_DH_FELBLADE, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_felblade_cooldown_reset_proc::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 204021 - Fiery Brand
class spell_dh_fiery_brand : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FIERY_BRAND_DEBUFF_RANK_1, SPELL_DH_FIERY_BRAND_DEBUFF_RANK_2, SPELL_DH_FIERY_BRAND_RANK_2 });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), GetCaster()->HasAura(SPELL_DH_FIERY_BRAND_RANK_2) ? SPELL_DH_FIERY_BRAND_DEBUFF_RANK_2 : SPELL_DH_FIERY_BRAND_DEBUFF_RANK_1,
            CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_fiery_brand::HandleDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 1266500 - Final Breath (attached to 198030, 1287949 - Eye Beam, 212105 - Fel Devastation and 1213649, 1214595 - Void Ray)
class spell_dh_final_breath : public SpellScript
{
    static constexpr std::array<uint32, 4> Channels = { SPELL_DH_EYE_BEAM, 452497 /*Abyssal Gaze*/, SPELL_DH_FEL_DEVASTATION, 473728 /*Void Ray*/ };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_FINAL_BREATH_TALENT, EFFECT_0 } });
    }

    bool Load() override
    {
        Unit const* caster = GetCaster();
        if (!caster->HasAura(SPELL_DH_FINAL_BREATH_TALENT))
            return false;

        // the damage spell is created by the tick of the channel
        return std::ranges::any_of(Channels, [caster](uint32 channel)
        {
            AuraEffect const* periodic = caster->GetAuraEffect(channel, EFFECT_0, caster->GetGUID());
            return periodic && periodic->GetTotalTicks() > 0 && periodic->GetTickNumber() >= periodic->GetTotalTicks();
        });
    }

    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (AuraEffect const* finalBreath = GetCaster()->GetAuraEffect(SPELL_DH_FINAL_BREATH_TALENT, EFFECT_0))
            AddPct(pctMod, finalBreath->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_final_breath::HandleDamage);
    }
};

// 1266619 - First In, Last Out
class spell_dh_first_in_last_out : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_FIRST_IN_LAST_OUT_TALENT, EFFECT_0 } });
    }

    void CalculateAbsorb(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated) const
    {
        canBeRecalculated = false;
        if (AuraEffect const* talent = GetUnitOwner()->GetAuraEffect(SPELL_DH_FIRST_IN_LAST_OUT_TALENT, EFFECT_0))
            amount = CalculatePct(SpellEffectValue(GetUnitOwner()->GetMaxHealth()), talent->GetAmount());
    }

    // the shield is gone at the end of its duration
    void HandleDecay(AuraEffect const* aurEff) const
    {
        AuraEffect* absorb = GetEffect(EFFECT_0);
        uint32 remainingTicks = aurEff->GetTotalTicks() - std::min(aurEff->GetTickNumber(), aurEff->GetTotalTicks()) + 1;
        absorb->ChangeAmount(absorb->GetAmount() * (remainingTicks - 1) / remainingTicks);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_first_in_last_out::CalculateAbsorb, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_first_in_last_out::HandleDecay, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 1240203 - Focused Ray (attached to 1213649, 1214595 - Void Ray)
class spell_dh_focused_ray : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_FOCUSED_RAY, EFFECT_1 } });
    }

    bool Load() override
    {
        Aura const* focusedRay = GetCaster()->GetAura(SPELL_DH_FOCUSED_RAY);
        if (!focusedRay)
            return false;

        AuraEffect const* damageBonus = focusedRay->GetEffect(EFFECT_0);
        AuraEffect const* maxTargets = focusedRay->GetEffect(EFFECT_1);
        if (!maxTargets || !damageBonus)
            return false;

        _damageBonus = damageBonus->GetAmount();
        _maxTargets = maxTargets->GetAmountAsInt();
        return true;
    }

    void HandleDamage(SpellEffectInfo const& effectInfo, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (GetUnitTargetCountForEffect(effectInfo.EffectIndex) <= _maxTargets)
            AddPct(pctMod, _damageBonus);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_focused_ray::HandleDamage);
    }

    SpellEffectValue _damageBonus = 0.0;
    int64 _maxTargets = 0;
};

// Called by 198013 - Eye Beam
class spell_dh_furious_gaze : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FURIOUS_GAZE, SPELL_DH_FURIOUS_GAZE_BUFF });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_FURIOUS_GAZE);
    }

    void HandleAfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_FURIOUS_GAZE_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_furious_gaze::HandleAfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 342817 - Glaive Tempest
// ID - 21832
struct at_dh_glaive_tempest : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnCreate(Spell const* /*creatingSpell*/) override
    {
        _scheduler.Schedule(0ms, [this](TaskContext& task)
        {
            FloatMilliseconds period = 500ms; // 500ms, affected by haste
            if (Unit* caster = at->GetCaster())
            {
                period *= *caster->m_unitData->ModHaste;
                caster->CastSpell(at->GetPosition(), SPELL_DH_GLAIVE_TEMPEST, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                caster->CastSpell(at->GetPosition(), SPELL_DH_GLAIVE_TEMPEST, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            }
            task.Repeat(duration_cast<Milliseconds>(period));
        });
    }

    void OnUpdate(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 131347 - Glide
class spell_dh_glide : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_DH_GLIDE_KNOCKBACK,
            SPELL_DH_GLIDE_KNOCKBACK_ENHANCED,
            SPELL_DH_GLIDE_DURATION,
            SPELL_DH_VENGEFUL_RETREAT_TRIGGER,
            SPELL_DH_FEL_RUSH,
            SPELL_DH_WINGS_OF_WRATH
        });
    }

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (caster->IsMounted() || caster->GetVehicleBase())
            return SPELL_FAILED_DONT_REPORT;

        if (!caster->IsFalling())
            return SPELL_FAILED_NOT_ON_GROUND;

        return SPELL_CAST_OK;
    }

    void HandleCast()
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        caster->CastSpell(caster, caster->HasAura(SPELL_DH_WINGS_OF_WRATH) ? SPELL_DH_GLIDE_KNOCKBACK_ENHANCED : SPELL_DH_GLIDE_KNOCKBACK, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
        caster->CastSpell(caster, SPELL_DH_GLIDE_DURATION, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

        caster->GetSpellHistory()->StartCooldown(sSpellMgr->AssertSpellInfo(SPELL_DH_VENGEFUL_RETREAT_TRIGGER, GetCastDifficulty()), 0, nullptr, false, 250ms);
        caster->GetSpellHistory()->StartCooldown(sSpellMgr->AssertSpellInfo(SPELL_DH_FEL_RUSH, GetCastDifficulty()), 0, nullptr, false, 250ms);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dh_glide::CheckCast);
        BeforeCast += SpellCastFn(spell_dh_glide::HandleCast);
    }
};

// 131347 - Glide
class spell_dh_glide_AuraScript : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_GLIDE_DURATION });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAura(SPELL_DH_GLIDE_DURATION);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_glide_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_FEATHER_FALL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 197154 - Glide
class spell_dh_glide_timer : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_GLIDE });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAura(SPELL_DH_GLIDE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_glide_timer::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1239123 - Hungering Slash
// 1245470 - Reaper's Toll
class spell_dh_hungering_slash : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo
        ({
            SPELL_DH_HUNGERING_SLASH_DAMAGE,
            SPELL_DH_HUNGERING_SLASH_ENERGIZE,
            SPELL_DH_VOIDSTEP,
            SPELL_DH_HUNGERING_SLASH_ENABLER,
            SPELL_DH_REAPERS_TOLL_ENABLER
        });
    }

    void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        CastSpellExtraArgs args;
        args.TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;
        args.TriggeringAura = aurEff;

        target->CastSpell(target, SPELL_DH_VOIDSTEP, args);
        target->CastSpell(target->GetPosition(), SPELL_DH_HUNGERING_SLASH_DAMAGE, args);
        target->CastSpell(target, SPELL_DH_HUNGERING_SLASH_ENERGIZE, args);

        switch (GetId())
        {
            case SPELL_DH_HUNGERING_SLASH:
                target->RemoveAurasDueToSpell(SPELL_DH_HUNGERING_SLASH_ENABLER);
                break;
            case SPELL_DH_REAPERS_TOLL:
                target->RemoveAurasDueToSpell(SPELL_DH_REAPERS_TOLL_ENABLER);
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_hungering_slash::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1239127 - Hungering Slash
class spell_dh_hungering_slash_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate();
    }

    void HandleSoulFragments(SpellEffIndex effIndex) const
    {
        // fragments are spawned only once
        if (GetUnitTargetIndexForEffect(GetHitUnit()->GetGUID(), effIndex) == 0)
            spell_dh_shattered_souls_base_lesser::CreateFragments(GetHitUnit(), GetCaster(), urand(1, 2));
    }

    // Singular Strikes: more damage to the primary target, the selected enemy if it is hit
    void SelectPrimaryTarget(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        ObjectGuid selected = GetCaster()->GetTarget();
        auto itr = std::ranges::find(targets, selected, [](WorldObject const* target) { return target->GetGUID(); });
        _primaryTarget = itr != targets.end() ? selected : targets.front()->GetGUID();
    }

    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* victim, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (victim->GetGUID() != _primaryTarget)
            return;

        if (AuraEffect const* singularStrikes = GetCaster()->GetAuraEffect(SPELL_DH_SINGULAR_STRIKES_TALENT, EFFECT_1))
            AddPct(pctMod, singularStrikes->GetAmount());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_hungering_slash_damage::SelectPrimaryTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        CalcDamage += SpellCalcDamageFn(spell_dh_hungering_slash_damage::HandleDamage);
        OnEffectHitTarget += SpellEffectFn(spell_dh_hungering_slash_damage::HandleSoulFragments, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    ObjectGuid _primaryTarget;
};

// 1239519 - Hungering Slash (attached to 1246167 - The Hunt and 1245412 - Voidblade)
class spell_dh_hungering_slash_enabler : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_HUNGERING_SLASH_TALENT, SPELL_DH_HUNGERING_SLASH_ENABLER })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && spellInfo->GetEffect(EFFECT_0).TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY;
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_HUNGERING_SLASH_TALENT);
    }

    void HandleEnabler(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_HUNGERING_SLASH_ENABLER, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_hungering_slash_enabler::HandleEnabler, EFFECT_0, SPELL_EFFECT_ANY);
    }
};

// 258920 - Immolation Aura
// 427912 - Immolation Aura
// 427913 - Immolation Aura
// 427914 - Immolation Aura
// 427915 - Immolation Aura
// 258922 - Immolation Aura (periodic tick)
// 427908 - Immolation Aura (periodic tick)
// 427910 - Immolation Aura (periodic tick)
// 427911 - Immolation Aura (periodic tick)
// 427916 - Immolation Aura (periodic tick)
class spell_dh_immolation_aura_energize : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && spellInfo->GetEffect(EFFECT_1).IsEffect(SPELL_EFFECT_ENERGIZE)
            && spellInfo->GetEffect(EFFECT_2).IsEffect(SPELL_EFFECT_ENERGIZE);
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    template <ChrSpecialization Spec>
    void PreventEffect(WorldObject*& target) const
    {
        if (GetCaster()->ToPlayer()->GetPrimarySpecialization() != Spec)
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_immolation_aura_energize::PreventEffect<ChrSpecialization::DemonHunterHavoc>, EFFECT_1, TARGET_UNIT_CASTER);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_immolation_aura_energize::PreventEffect<ChrSpecialization::DemonHunterVengeance>, EFFECT_2, TARGET_UNIT_CASTER);
    }
};

// 320331 - Infernal Armor (attached to 1241937 - Soul Immolation and 258920 - Immolation Aura)
class spell_dh_infernal_armor : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_INFERNAL_ARMOR_DAMAGE, SPELL_DH_INFERNAL_ARMOR_TALENT });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_INFERNAL_ARMOR_TALENT);
    }

    static void HandleInfernalArmor(AuraScript const&, ProcEventInfo const& procEvent)
    {
        if (Unit* attacker = procEvent.GetActor())
            procEvent.GetActionTarget()->CastSpell(attacker, SPELL_DH_INFERNAL_ARMOR_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_dh_infernal_armor::HandleInfernalArmor);
    }
};

// Called by 162264 - Metamorphosis
class spell_dh_inner_demon : public AuraScript
{
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_INNER_DEMON_TALENT, SPELL_DH_INNER_DEMON_BUFF });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_INNER_DEMON_TALENT); // This spell has a proc, but is just a copypaste from spell 390145 (also don't have a 5s cooldown)
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_INNER_DEMON_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
        });
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_inner_demon::OnApply, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 390139 - Inner Demon
// ID - 26749
struct at_dh_inner_demon : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnInitialize() override
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(at->GetSpellId(), DIFFICULTY_NONE);
        if (!spellInfo)
            return;

        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        Position destPos = at->GetFirstCollisionPosition(spellInfo->GetEffect(EFFECT_0).CalcValue(caster) + at->GetMaxSearchRadius(), at->GetRelativeAngle(caster));
        PathGenerator path(at);

        path.CalculatePath(destPos.GetPositionX(), destPos.GetPositionY(), destPos.GetPositionZ(), false);

        at->InitSplines(path.GetPath());
    }

    void OnRemove() override
    {
        if (Unit* caster = at->GetCaster())
            caster->CastSpell(caster->GetPosition(), SPELL_DH_INNER_DEMON_DAMAGE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }
};

// 388118 - Know Your Enemy
class spell_dh_know_your_enemy : public AuraScript
{
    void CalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* amountHolder = GetEffect(EFFECT_1))
        {
            float critChanceDone = GetUnitOwner()->GetUnitCriticalChanceDone(BASE_ATTACK);
            amount = CalculatePct(critChanceDone, amountHolder->GetAmount());
            // The talent increases the critical strike bonus (100%), this aura multiplies the total damage (200%)
            amount /= 2;
        }
    }

    void UpdatePeriodic(AuraEffect const* aurEff) const
    {
        if (AuraEffect* bonus = GetEffect(EFFECT_0))
            bonus->RecalculateAmount(aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_know_your_enemy::CalcAmount, EFFECT_0, SPELL_AURA_MOD_CRIT_DAMAGE_BONUS);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_know_your_enemy::UpdatePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 209258 - Last Resort
class spell_dh_last_resort : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_UNCONTAINED_FEL, SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void HandleAbsorb(AuraEffect const* /*aurEff*/, DamageInfo const& /*dmgInfo*/, uint32& absorbAmount)
    {
        Unit* target = GetTarget();
        if (target->HasAura(SPELL_DH_UNCONTAINED_FEL))
        {
            absorbAmount = 0;
            return;
        }

        PreventDefaultAction();

        CastSpellExtraArgs castArgs = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD;

        target->CastSpell(target, SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM, castArgs);
        target->CastSpell(target, SPELL_DH_UNCONTAINED_FEL, castArgs);

        target->SetHealth(target->CountPctFromMaxHealth(GetEffectInfo(EFFECT_1).CalcValue(target)));
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbOverkillFn(spell_dh_last_resort::HandleAbsorb, EFFECT_0);
    }
};

// 1238488 - Moment of Craving (attached to 473728 - Void Ray)
class spell_dh_moment_of_craving : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_MOMENT_OF_CRAVING_TALENT, SPELL_DH_MOMENT_OF_CRAVING_BUFF, SPELL_DH_REAP });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_MOMENT_OF_CRAVING_TALENT);
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_DH_REAP, GetCastDifficulty())->ChargeCategoryId);
        target->CastSpell(target, SPELL_DH_MOMENT_OF_CRAVING_BUFF, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_moment_of_craving::HandleAfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 452414 - Monster Rising
class spell_dh_monster_rising : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_MONSTER_RISING_AGILITY, SPELL_DH_METAMORPHOSIS_TRANSFORM, SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM, SPELL_DH_METAMORPHOSIS_DEVOURER_TRANSFORM });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* target = GetTarget();
        AuraApplication* statBuff = target->GetAuraApplication(SPELL_DH_MONSTER_RISING_AGILITY);

        if (target->HasAura(SPELL_DH_METAMORPHOSIS_TRANSFORM) || target->HasAura(SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM)
            || target->HasAura(SPELL_DH_METAMORPHOSIS_DEVOURER_TRANSFORM))
        {
            if (statBuff)
                target->RemoveAura(statBuff);
        }
        else if (!statBuff)
        {
            target->CastSpell(target, SPELL_DH_MONSTER_RISING_AGILITY, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_monster_rising::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 427794 - Never Say Die
class spell_dh_never_say_die : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_5 } })
            && spellInfo->GetEffect(EFFECT_1).IsAura(SPELL_AURA_DUMMY)
            && spellInfo->GetEffect(EFFECT_2).IsAura(SPELL_AURA_DUMMY);
    }

    void CalcDamageBuff(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* healthLimitHolder = GetEffect(EFFECT_2))
            if (AuraEffect const* damageValueHolder = GetEffect(EFFECT_0))
                amount = GetUnitOwner()->HealthAbovePct(healthLimitHolder->GetAmount()) ? damageValueHolder->GetAmount() : 0.0f;
    }

    void CalcLeechBuff(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (AuraEffect const* healthLimitHolder = GetEffect(EFFECT_2))
            if (AuraEffect const* leechValueHolder = GetEffect(EFFECT_1))
                amount = !GetUnitOwner()->HealthAbovePct(healthLimitHolder->GetAmount()) ? leechValueHolder->GetAmount() : 0.0f;
    }

    void UpdatePeriodic(AuraEffect const* aurEff) const
    {
        if (AuraEffect* damageMod = GetEffect(EFFECT_3))
            damageMod->RecalculateAmount(aurEff);

        if (AuraEffect* periodicDamageMod = GetEffect(EFFECT_4))
            periodicDamageMod->RecalculateAmount(aurEff);

        if (AuraEffect* leech = GetEffect(EFFECT_5))
            leech->RecalculateAmount(aurEff);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_never_say_die::CalcDamageBuff, EFFECT_3, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_never_say_die::CalcDamageBuff, EFFECT_4, SPELL_AURA_ADD_PCT_MODIFIER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_never_say_die::CalcLeechBuff, EFFECT_5, SPELL_AURA_MOD_LEECH);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_never_say_die::UpdatePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 207387 - Painbringer
class spell_dh_painbringer : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_PAINBRINGER_STACK });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        Unit* target = eventInfo.GetActor();
        target->CastSpell(target, SPELL_DH_PAINBRINGER_STACK, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = eventInfo.GetProcSpell()
        });
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_dh_painbringer::HandleProc);
    }
};

// 212988 - Painbringer
class spell_dh_painbringer_reduce_damage : public AuraScript
{
    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_PAINBRINGER_DUMMY });
    }

    void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes mode) const
    {
        Unit* target = GetTarget();

        if (mode & AURA_EFFECT_HANDLE_REAL)
            target->CastSpell(target, SPELL_DH_PAINBRINGER_DUMMY, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });

        target->m_Events.AddEventAtOffset([self = GetAura()->GetWeakPtr()]
        {
            if (Trinity::unique_strong_ref_ptr<Aura> aura = self.lock())
                aura->ModStackAmount(-1, AURA_REMOVE_BY_EXPIRE, false);
        }, Milliseconds(GetMaxDuration()));
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DH_PAINBRINGER_DUMMY);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_painbringer_reduce_damage::OnApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_painbringer_reduce_damage::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1226019 - Reap
class spell_dh_reap : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_REAP_DAMAGE });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/) const
    {
        // Soul Fragments are gathered right after this hit
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_REAP_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
            .CustomArg = SoulshaperArgs{ .SoulFragments = DevourerSoulGathering::GetFragments(GetCaster(), GetSpellInfo()).size() }
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_reap::HandleDamage, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1239519 - Hungering Slash (attached to 1259431 - Predator's Wake and 1245483 - Pierce the Veil)
class spell_dh_reapers_toll_enabler : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_HUNGERING_SLASH_TALENT, SPELL_DH_REAPERS_TOLL_ENABLER })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } })
            && spellInfo->GetEffect(EFFECT_0).TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY;
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_HUNGERING_SLASH_TALENT);
    }

    void HandleEnabler(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_REAPERS_TOLL_ENABLER, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_reapers_toll_enabler::HandleEnabler, EFFECT_0, SPELL_EFFECT_ANY);
    }
};

// 339895 - Repeat Decree (attached to 307046 - Elysian Decree and 389860 - Sigil of Spite)
class spell_dh_repeat_decree_conduit : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_REPEAT_DECREE_CONDUIT });
    }

    bool Load() override
    {
        return !GetCaster()->HasAura(SPELL_DH_REPEAT_DECREE_CONDUIT);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_dh_repeat_decree_conduit::PreventHitDefaultEffect, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// Called by 162264 - Metamorphosis
class spell_dh_restless_hunter : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RESTLESS_HUNTER_TALENT, SPELL_DH_RESTLESS_HUNTER_BUFF, SPELL_DH_FEL_RUSH })
            && sSpellCategoryStore.HasRecord(sSpellMgr->AssertSpellInfo(SPELL_DH_FEL_RUSH, DIFFICULTY_NONE)->ChargeCategoryId);
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_RESTLESS_HUNTER_TALENT);
    }

    void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();

        target->CastSpell(target, SPELL_DH_RESTLESS_HUNTER_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });

        target->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_DH_FEL_RUSH, GetCastDifficulty())->ChargeCategoryId);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_restless_hunter::OnRemove, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 389729 - Retaliation (attached to 203819 - Demon Spikes)
class spell_dh_retaliation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RETALIATION_TALENT, SPELL_DH_RETALIATION_PROC });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_RETALIATION_TALENT);
    }

    void HandleAfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_RETALIATION_PROC, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DH_RETALIATION_PROC);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_retaliation::HandleAfterApply, EFFECT_0, SPELL_AURA_MOD_PARRY_PERCENT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_retaliation::HandleAfterRemove, EFFECT_0, SPELL_AURA_MOD_PARRY_PERCENT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 1246558 - Scythe's Embrace (attached to 1226019 - Reap, 1225826 - Eradicate, 1245453 - Cull)
class spell_dh_scythes_embrace : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SCYTHES_EMBRACE, SPELL_DH_REAP_ENERGIZE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_SCYTHES_EMBRACE);
    }

    void HandleEnergize() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_REAP_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_scythes_embrace::HandleEnergize);
    }
};

// 388116 - Shattered Destiny
class spell_dh_shattered_destiny : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_METAMORPHOSIS_TRANSFORM })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } })
            && spellInfo->GetEffect(EFFECT_0).IsAura()
            && spellInfo->GetEffect(EFFECT_1).IsAura();
    }

    bool CheckFurySpent(ProcEventInfo const& eventInfo)
    {
        Spell const* procSpell = eventInfo.GetProcSpell();
        if (!procSpell)
            return false;

        if (!eventInfo.GetActor()->HasAura(SPELL_DH_METAMORPHOSIS_TRANSFORM))
            return false;

        _furySpent += procSpell->GetPowerTypeCostAmount(POWER_FURY).value_or(0);
        return _furySpent >= GetEffect(EFFECT_1)->GetAmountAsInt();
    }

    void HandleProc(ProcEventInfo const& /*eventInfo*/)
    {
        Aura* metamorphosis = GetTarget()->GetAura(SPELL_DH_METAMORPHOSIS_TRANSFORM);
        if (!metamorphosis)
            return;

        int32 requiredFuryAmount = GetEffect(EFFECT_1)->GetAmountAsInt();
        metamorphosis->SetDuration(metamorphosis->GetDuration() + _furySpent / requiredFuryAmount * GetEffect(EFFECT_0)->GetAmountAsInt());
        _furySpent %= requiredFuryAmount;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_shattered_destiny::CheckFurySpent);
        OnProc += AuraProcFn(spell_dh_shattered_destiny::HandleProc);
    }

private:
    int32 _furySpent = 0;
};

// 389824 - Shattered Restoration (attached to 202644, 228532, 178963, 210042, 203794 - Consume Soul)
class spell_dh_shattered_restoration : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SHATTERED_RESTORATION, EFFECT_0 } });
    }

    void CalculateHealingBonus(SpellEffectInfo const& /*spellEffectInfo*/, Unit const* /*victim*/, int32 const& /*healing*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (AuraEffect* const shatteredRestoration = GetCaster()->GetAuraEffect(SPELL_DH_SHATTERED_RESTORATION, EFFECT_0))
            AddPct(pctMod, shatteredRestoration->GetAmount());
    }

    void Register() override
    {
        CalcHealing += SpellCalcHealingFn(spell_dh_shattered_restoration::CalculateHealingBonus);
    }
};

// 178940 - Shattered Souls
// 204254 - Shattered Souls
class spell_dh_shattered_souls : public AuraScript
{
public:
    spell_dh_shattered_souls(uint32 triggeredSpellId) : _triggeredSpellId(triggeredSpellId) { }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _triggeredSpellId });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo) const
    {
        Unit* caster = eventInfo.GetActor();
        Unit* target = eventInfo.GetActionTarget();

        if (!caster || !target)
            return;

        target->CastSpell(caster, _triggeredSpellId, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_shattered_souls::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

private:
    uint32 _triggeredSpellId;
};

// 1227619 - Shattered Souls
class spell_dh_shattered_souls_devourer : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate()
            && ValidateSpellInfo({ SPELL_DH_SOUL_FRAGMENT_DEVOURER });
    }

    static bool CheckProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        SpellEffectValue chance = aurEff->GetAmount();

        // Void Ray: chance is shared between all targets hit by the pulse, increased by Waste Not
        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (spellInfo && spellInfo->IsAffected(SPELLFAMILY_DEMON_HUNTER, { 0x0, 0x0, 0x0, 0x10 }))
        {
            if (AuraEffect const* wasteNot = eventInfo.GetActor()->GetAuraEffect(SPELL_DH_WASTE_NOT_TALENT, EFFECT_0))
                AddPct(chance, wasteNot->GetAmount());

            if (Spell const* procSpell = eventInfo.GetProcSpell())
                chance /= std::max<int64>(procSpell->GetUnitTargetCountForEffect(EFFECT_0), 1);
        }

        return roll_chance(chance);
    }

    static bool CheckReapSoulGatheringProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        // Eradicate, Reap and Cull
        return eventInfo.GetSpellInfo()->IsAffected(SPELLFAMILY_DEMON_HUNTER, { 0x0, 0x0, 0x0, 0x40 });
    }

    static bool CheckConsumeProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetSpellInfo()->IsAffected(SPELLFAMILY_DEMON_HUNTER, { 0x0, 0x0, 0x0, 0x2 });
    }

    static void HandleProc(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        spell_dh_shattered_souls_base_lesser::CreateFragments(eventInfo.GetActionTarget(), eventInfo.GetActor(), 1);
    }

    static void HandleSoulsGathering(AuraScript const&, AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        Unit* caster = eventInfo.GetActor();
        std::vector<AreaTrigger*> soulFragments = DevourerSoulGathering::GetFragments(caster, eventInfo.GetSpellInfo());
        for (AreaTrigger* soulFragment : soulFragments)
        {
            caster->CastSpell(soulFragment->GetPosition(), SPELL_DH_CONSUME_SOUL_DEVOURER, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = eventInfo.GetProcSpell()
            });
            soulFragment->Remove();
        }
    }

    static void HandleConsumeProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        spell_dh_shattered_souls_base_lesser::CreateFragments(eventInfo.GetActionTarget(), eventInfo.GetActor(), aurEff->GetAmountAsInt());
    }

    void Register() override
    {
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_dh_shattered_souls_devourer::CheckProc, EFFECT_0, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_dh_shattered_souls_devourer::CheckReapSoulGatheringProc, EFFECT_1, SPELL_AURA_DUMMY);
        DoCheckEffectProc += AuraCheckEffectProcFn(spell_dh_shattered_souls_devourer::CheckConsumeProc, EFFECT_2, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_dh_shattered_souls_devourer::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_dh_shattered_souls_devourer::HandleSoulsGathering, EFFECT_1, SPELL_AURA_DUMMY);
        OnEffectProc += AuraEffectProcFn(spell_dh_shattered_souls_devourer::HandleConsumeProc, EFFECT_2, SPELL_AURA_DUMMY);
    }
};

// 1223450 - Shattered Souls
class spell_dh_shattered_souls_devourer_dummy : public SpellScript
{
    static constexpr std::size_t MaxSoulFragments = 10;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SOUL_FRAGMENT_DEVOURER, SPELL_DH_CONSUME_SOUL_DEVOURER });
    }

    void HandleSoulFragment(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(GetHitDest()->GetPosition(), SPELL_DH_SOUL_FRAGMENT_DEVOURER, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        // Only 10 fragments can exist at once, the oldest ones are consumed automatically to make room for new ones
        std::vector<AreaTrigger*> soulFragments = caster->GetAreaTriggers(SPELL_DH_SOUL_FRAGMENT_DEVOURER);
        for (std::size_t i = 0; i + MaxSoulFragments < soulFragments.size(); ++i)
        {
            caster->CastSpell(soulFragments[i]->GetPosition(), SPELL_DH_CONSUME_SOUL_DEVOURER, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
            });
            soulFragments[i]->Remove();
        }
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_dh_shattered_souls_devourer_dummy::HandleSoulFragment, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 209651 - Shattered Souls
// 210038 - Shatter Soul
// 1223445 - Shattered Souls
// 1223448 - Shattered Souls
class spell_dh_shattered_souls_trigger : public SpellScript
{
public:
    spell_dh_shattered_souls_trigger(uint32 triggeredSpellId, uint32 triggeredSpellIdDemon)
        : _triggeredSpellId(triggeredSpellId), _triggeredSpellIdDemon(triggeredSpellIdDemon) { }

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ _triggeredSpellId })
            && (!_triggeredSpellIdDemon || ValidateSpellInfo({ _triggeredSpellIdDemon }));
    }

    void HandleSoulFragment(SpellEffIndex /*effIndex*/) const
    {
        if (Unit* target = GetExplTargetUnit())
            target->CastSpell(GetHitDest()->GetPosition(), _triggeredSpellIdDemon && GetCaster()->GetCreatureType() == CREATURE_TYPE_DEMON ? _triggeredSpellIdDemon : _triggeredSpellId, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
            });
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_dh_shattered_souls_trigger::HandleSoulFragment, EFFECT_1, SPELL_EFFECT_DUMMY);
    }

private:
    uint32 _triggeredSpellId;
    uint32 _triggeredSpellIdDemon;
};

// 209693 - Shattered Souls, 209788 - Shattered Souls and 1223412 - Soul Fragment
// Id - 3680, 6659 and 36671
template<uint32 SpellId>
struct at_dh_shattered_souls : public at_dh_shattered_souls_base
{
    using at_dh_shattered_souls_base::at_dh_shattered_souls_base;

    static constexpr std::size_t MaxVengeanceFragments = 6;

    void Consume(Unit* unit) override
    {
        unit->CastSpell(at->GetPosition(), SpellId, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        at->Remove();
    }

    void OnUnitEnter(Unit* unit) override
    {
        Consume(unit);
    }

    void OnInitialize() override
    {
        if (Unit* caster = at->GetCaster())
        {
            // Vengeance can have 6 fragments, the oldest one is consumed to make room (this one is not in the caster's list yet)
            if (caster->HasAura(SPELL_DH_SHATTERED_SOULS_VENGEANCE))
            {
                std::size_t fragments = std::ranges::count_if(caster->GetAreaTriggers([](AreaTrigger const*) { return true; }),
                    [](AreaTrigger* areaTrigger) { return dynamic_cast<at_dh_shattered_souls_base*>(areaTrigger->AI()) != nullptr; });
                if (fragments >= MaxVengeanceFragments)
                    ConsumeFragments(caster, int32(fragments - MaxVengeanceFragments + 1), MAX_VISIBILITY_DISTANCE);
            }

            if (caster->HasAura(SPELL_DH_SHATTERED_SOULS_VENGEANCE))
                caster->CastSpell(caster, SPELL_DH_SOUL_FRAGMENT_COUNTER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            else if (caster->HasAura(SPELL_DH_SHATTERED_SOULS_DEVOURER))
                caster->CastSpell(caster, SPELL_DH_SOUL_FRAGMENTS_DEVOURER_COUNTER, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }
    }

    void OnRemove() override
    {
        if (Unit* caster = at->GetCaster())
        {
            caster->RemoveAuraFromStack(SPELL_DH_SOUL_FRAGMENT_COUNTER);
            caster->RemoveAuraFromStack(SPELL_DH_SOUL_FRAGMENTS_DEVOURER_COUNTER);
        }
    }
};

using at_dh_shattered_souls_devourer = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_DEVOURER>;
using at_dh_shattered_souls_havoc_demon = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_HAVOC_DEMON>;
using at_dh_shattered_souls_havoc_lesser = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_HAVOC_LESSER>;
using at_dh_shattered_souls_havoc_shattered = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_HAVOC_SHATTERED>;
using at_dh_shattered_souls_vengeance_demon = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_VENGEANCE_DEMON>;
using at_dh_shattered_souls_vengeance_lesser = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_VENGEANCE_LESSER>;
using at_dh_shattered_souls_vengeance_shattered = at_dh_shattered_souls<SPELL_DH_CONSUME_SOUL_VENGEANCE_SHATTERED>;

// 1234796 - Shift
class spell_dh_shift : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SHIFT_VISUAL_DEST, SPELL_DH_SHIFT_CHARGE });
    }

    void HandleEffectDummy(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        WorldLocation const& target = *GetHitDest();

        CastSpellExtraArgs args;
        args.TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;
        args.TriggeringSpell = GetSpell();

        caster->CastSpell(target, SPELL_DH_SHIFT_VISUAL_DEST, args);
        caster->CastSpell(target, SPELL_DH_SHIFT_CHARGE, args);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_dh_shift::HandleEffectDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 389711 - Soulmonger
class spell_dh_soulmonger : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SOULMONGER_ABSORB, EFFECT_0 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetActionTarget()->HealthAbovePctHealed(100, eventInfo.GetHealInfo()->GetHeal());
    }

    static void HandleEffectProc(AuraScript const&, AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        SpellEffectValue amount = eventInfo.GetHealInfo()->GetHeal();
        if (AuraEffect const* existingAbsorb = target->GetAuraEffect(SPELL_DH_SOULMONGER_ABSORB, EFFECT_0))
            amount += existingAbsorb->GetAmount();

        amount = std::min(amount, SpellEffectValue(target->CountPctFromMaxHealth(aurEff->GetAmount())));

        target->CastSpell(target, SPELL_DH_SOULMONGER_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_soulmonger::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_soulmonger::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 207407 - Soul Carver
class spell_dh_soul_carver : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && spell_dh_shattered_souls_base_lesser::Validate();
    }

    void HandleSoulFragments(SpellEffIndex /*effIndex*/) const
    {
        spell_dh_shattered_souls_base_lesser::CreateFragments(GetHitUnit(), GetCaster(), GetEffectInfo(EFFECT_2).CalcValueAsInt(GetCaster()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_soul_carver::HandleSoulFragments, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_dh_soul_carver_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate();
    }

    void HandleEffectPeriodic(AuraEffect const* /*aurEff*/) const
    {
        if (Unit* caster = GetCaster())
            spell_dh_shattered_souls_base_lesser::CreateFragments(GetTarget(), caster, GetEffectInfo(EFFECT_3).CalcValueAsInt(caster));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_soul_carver_aura::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 1266496 - Soul Cleanse (attached to 258920 - Immolation Aura and 1241937 - Soul Immolation)
class spell_dh_soul_cleanse : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SOUL_CLEANSE_TALENT, SPELL_DH_SOUL_CLEANSE_DISPEL });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_SOUL_CLEANSE_TALENT);
    }

    void HandleSoulCleanse() const
    {
        if (ImmolationAuras::IsReplaced(GetSpell()))
            return;

        GetCaster()->CastSpell(GetCaster(), SPELL_DH_SOUL_CLEANSE_DISPEL, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_soul_cleanse::HandleSoulCleanse);
    }
};

// 210788 - Soul Fragments
class spell_dh_soul_fragments_damage_taken_tracker : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SHEAR_PASSIVE, EFFECT_3 } });
    }

    bool Load() override
    {
        AuraEffect const* seconds = GetUnitOwner()->GetAuraEffect(SPELL_DH_SHEAR_PASSIVE, EFFECT_3);
        if (!seconds)
            return false;

        _damagePerSecond.resize(seconds->GetAmountAsInt());
        return !_damagePerSecond.empty();
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetDamageInfo() != nullptr;
    }

    void Update(AuraEffect* /*aurEff*/)
    {
        // Move backwards all datas by one from [23][0][0][0][0] -> [0][23][0][0][0]
        std::move_backward(_damagePerSecond.begin(), std::next(_damagePerSecond.begin(), std::ssize(_damagePerSecond) - 1), _damagePerSecond.end());
        _damagePerSecond[0] = 0;
    }

    void HandleCalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = true;
        amount = std::reduce(_damagePerSecond.begin(), _damagePerSecond.end(), 0u);
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& eventInfo)
    {
        _damagePerSecond[0] += eventInfo.GetDamageInfo()->GetDamage();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_soul_fragments_damage_taken_tracker::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_soul_fragments_damage_taken_tracker::HandleProc, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_soul_fragments_damage_taken_tracker::HandleCalcAmount, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_dh_soul_fragments_damage_taken_tracker::Update, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    std::vector<uint32> _damagePerSecond;
};

// 391166 - Soul Furnace
class spell_dh_soul_furnace : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SOUL_FURNACE_DAMAGE_BUFF });
    }

    void CalculateSpellMod(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetStackAmount() == GetAura()->CalcMaxStackAmount())
        {
            GetTarget()->CastSpell(GetTarget(), SPELL_DH_SOUL_FURNACE_DAMAGE_BUFF, true);
            Remove();
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_soul_furnace::CalculateSpellMod, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 339424 - Soul Furnace
class spell_dh_soul_furnace_conduit : public AuraScript
{
    void CalculateSpellMod(AuraEffect const* aurEff, SpellModifier*& spellMod)
    {
        if (aurEff->GetAmountAsInt() == 10)
        {
            if (!spellMod)
            {
                spellMod = new SpellPctModifierByClassMask(SpellModOp::HealingAndDamage, GetId(), GetAura(), flag128(0x80000000));
                static_cast<SpellPctModifierByClassMask*>(spellMod)->value = GetEffect(EFFECT_1)->GetAmount() + 1;
            }
        }
    }

    void Register() override
    {
        DoEffectCalcSpellMod += AuraEffectCalcSpellModFn(spell_dh_soul_furnace_conduit::CalculateSpellMod, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1241937 - Soul Immolation
class spell_dh_soul_immolation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate()
            && ValidateSpellInfo({ SPELL_DH_SOUL_IMMOLATION_ENERGIZE });
    }

    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_SOUL_IMMOLATION_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringAura = aurEff
        });

        if (aurEff->GetTickNumber() % 2 == 1)
            spell_dh_shattered_souls_base_lesser::CreateFragments(target, target, 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_soul_immolation::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 395446 - Soul Sigils
class spell_dh_soul_sigils : public AuraScript
{
    void HandleOnProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        spell_dh_shattered_souls_base_lesser::CreateFragments(eventInfo.GetActionTarget(), eventInfo.GetActor(), aurEff->GetAmountAsInt());
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_soul_sigils::HandleOnProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1246556 - Spontaneous Immolation
class spell_dh_spontaneous_immolation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SOUL_IMMOLATION });
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        eventInfo.GetActor()->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_DH_SOUL_IMMOLATION, DIFFICULTY_NONE)->ChargeCategoryId);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_dh_spontaneous_immolation::HandleProc);
    }
};

// 320313 - Swallowed Anger (attached to 278326 - Consume Magic)
class spell_dh_swallowed_anger : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_CONSUME_MAGIC, SPELL_DH_SWALLOWED_ANGER });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_SWALLOWED_ANGER);
    }

    void OnSuccessfulDispel(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_CONSUME_MAGIC, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectSuccessfulDispel += SpellEffectFn(spell_dh_swallowed_anger::OnSuccessfulDispel, EFFECT_ALL, SPELL_EFFECT_DISPEL);
    }
};

// 202138 - Sigil of Chains
// 204596 - Sigil of Flame
// 207684 - Sigil of Misery
// 202137 - Sigil of Silence
// 390163 - Sigil of Spite
template<uint32 TriggerSpellId, uint32 TriggerSpellId2 = 0>
struct areatrigger_dh_generic_sigil : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnRemove() override
    {
        if (Unit* caster = at->GetCaster())
        {
            caster->CastSpell(at->GetPosition(), TriggerSpellId, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            if constexpr (TriggerSpellId2 != 0)
                caster->CastSpell(at->GetPosition(), TriggerSpellId2, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }
    }
};

using at_dh_elysian_decree = areatrigger_dh_generic_sigil<SPELL_DH_ELYSIAN_DECREE_AOE>;
using areatrigger_dh_sigil_of_chains = areatrigger_dh_generic_sigil<SPELL_DH_SIGIL_OF_CHAINS_TARGET_SELECT, SPELL_DH_SIGIL_OF_CHAINS_VISUAL>;
using areatrigger_dh_sigil_of_flame = areatrigger_dh_generic_sigil<SPELL_DH_SIGIL_OF_FLAME_AOE, SPELL_DH_SIGIL_OF_FLAME_VISUAL>;
using areatrigger_dh_sigil_of_silence = areatrigger_dh_generic_sigil<SPELL_DH_SIGIL_OF_SILENCE_AOE>;
using areatrigger_dh_sigil_of_misery = areatrigger_dh_generic_sigil<SPELL_DH_SIGIL_OF_MISERY_AOE>;
using areatrigger_dh_sigil_of_spite = areatrigger_dh_generic_sigil<SPELL_DH_SIGIL_OF_SPITE_AOE>;

// 208673 - Sigil of Chains
class spell_dh_sigil_of_chains : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SIGIL_OF_CHAINS_SLOW, SPELL_DH_SIGIL_OF_CHAINS_GRIP });
    }

    void HandleEffectHitTarget(SpellEffIndex /*effIndex*/)
    {
        if (WorldLocation const* loc = GetExplTargetDest())
        {
            GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_SIGIL_OF_CHAINS_SLOW, true);
            GetHitUnit()->CastSpell(loc->GetPosition(), SPELL_DH_SIGIL_OF_CHAINS_GRIP, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_sigil_of_chains::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 204596 - Sigil of Flame
class spell_dh_sigil_of_flame : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SIGIL_OF_FLAME_ENERGIZE });
    }

    void HandleEnergize(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_SIGIL_OF_FLAME_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_dh_sigil_of_flame::HandleEnergize, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Called by 198013 - Eye Beam, 452497 - Abyssal Gaze, 473728 - Void Ray and 204598 - Sigil of Flame
class spell_dh_student_of_suffering : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_STUDENT_OF_SUFFERING_TALENT, SPELL_DH_STUDENT_OF_SUFFERING_AURA });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_STUDENT_OF_SUFFERING_TALENT);
    }

    void HandleStudentOfSuffering() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_STUDENT_OF_SUFFERING_AURA, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_student_of_suffering::HandleStudentOfSuffering);
    }
};

// Called by 198793 - Vengeful Retreat
class spell_dh_tactical_retreat : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_TACTICAL_RETREAT_TALENT, SPELL_DH_TACTICAL_RETREAT_ENERGIZE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_TACTICAL_RETREAT_TALENT);
    }

    void Energize() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_TACTICAL_RETREAT_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_tactical_retreat::Energize);
    }
};

// 370967 - The Hunt
struct at_dh_the_hunt : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnInitialize() override
    {
        if (Player* player = Object::ToPlayer(at->GetCaster()))
            if (player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterDevourer)
                _damageSpellId = SPELL_DH_THE_HUNT_DAMAGE_DEVOURER;

        if (Unit const* caster = at->GetCaster())
            if (AuraEffect const* additionalTargets = caster->GetAuraEffect(SPELL_DH_ETERNAL_HUNT_TALENT_2, EFFECT_2))
                _maxUnits += additionalTargets->GetAmountAsInt();
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (_unitsEntered >= _maxUnits)
            return;

        if (Unit* caster = at->GetCaster())
        {
            if (caster->IsValidAttackTarget(unit))
            {
                caster->CastSpell(unit, _damageSpellId, true);
                ++_unitsEntered;
            }
        }
    }

private:
    uint32 _damageSpellId = SPELL_DH_THE_HUNT_DAMAGE_HAVOC;
    uint32 _unitsEntered = 0;
    uint32 _maxUnits = 5;
};

// 444931 - Unhindered Assault
class spell_dh_unhindered_assault : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FELBLADE });
    }

    void HandleOnProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        GetTarget()->GetSpellHistory()->ResetCooldown(SPELL_DH_FELBLADE, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_unhindered_assault::HandleOnProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 198813 - Vengeful Retreat
class spell_dh_vengeful_retreat_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VENGEFUL_BONDS });
    }

    void HandleVengefulBonds(std::list<WorldObject*>& targets)
    {
        if (!GetCaster()->HasAura(SPELL_DH_VENGEFUL_BONDS))
            targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_vengeful_retreat_damage::HandleVengefulBonds, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 452409 - Violent Transformation
class spell_dh_violent_transformation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SIGIL_OF_FLAME, SPELL_DH_VENGEANCE_DEMON_HUNTER, SPELL_DH_FEL_DEVASTATION, SPELL_DH_IMMOLATION_AURA,
            SPELL_DH_VOIDBLADE, SPELL_DH_SOUL_IMMOLATION });
    }

    void HandleOnProc(AuraEffect const* /*aurEff*/, ProcEventInfo const& /*eventInfo*/) const
    {
        Unit* target = GetTarget();
        if (Player const* player = target->ToPlayer(); player && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterDevourer)
        {
            target->GetSpellHistory()->ResetCharges(sSpellMgr->AssertSpellInfo(SPELL_DH_VOIDBLADE, GetCastDifficulty())->ChargeCategoryId);
            target->GetSpellHistory()->ResetCharges(sSpellMgr->AssertSpellInfo(SPELL_DH_SOUL_IMMOLATION, GetCastDifficulty())->ChargeCategoryId);
            return;
        }

        target->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_DH_SIGIL_OF_FLAME, GetCastDifficulty())->ChargeCategoryId);

        if (target->HasAura(SPELL_DH_VENGEANCE_DEMON_HUNTER))
            target->GetSpellHistory()->ResetCooldown(SPELL_DH_FEL_DEVASTATION, true);
        else
            target->GetSpellHistory()->ResetCharges(sSpellMgr->AssertSpellInfo(SPELL_DH_IMMOLATION_AURA, GetCastDifficulty())->ChargeCategoryId);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_violent_transformation::HandleOnProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1245412 - Voidblade
// 1245483 - Pierce the Veil
class spell_dh_voidblade : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDBLADE_CHARGE, SPELL_DH_VOIDBLADE_DAMAGE });
    }

    void HandleCharge(SpellEffIndex /*effIndex*/) const
    {
        uint32 spellToCast = GetCaster()->IsWithinMeleeRange(GetHitUnit()) ? SPELL_DH_VOIDBLADE_DAMAGE : SPELL_DH_VOIDBLADE_CHARGE;
        GetCaster()->CastSpell(GetHitUnit(), spellToCast, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_voidblade::HandleCharge, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 1241285 - Voidblade Charge
class spell_dh_voidblade_charge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDBLADE_DAMAGE });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_VOIDBLADE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_voidblade_charge::HandleDamage, EFFECT_0, SPELL_EFFECT_CHARGE);
    }
};

// 1240202 - Voidglare Boon (attached to 473728 - Void Ray)
class spell_dh_voidglare_boon : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDGLARE_BOON_TALENT, SPELL_DH_VOIDGLARE_BOON_ENERGIZE });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_VOIDGLARE_BOON_TALENT);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_DH_VOIDGLARE_BOON_ENERGIZE, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_voidglare_boon::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 473728 - Void Ray
class spell_dh_void_ray : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOID_RAY_DAMAGE, SPELL_DH_VOID_RAY_DAMAGE_METAMORPHOSIS });
    }

    void HandleEffectPeriodic(AuraEffect const* aurEff) const
    {
        if (Unit* caster = GetCaster())
        {
            // Void Metamorphosis has its own damage spell, stronger and without the Fury cost
            uint32 damageSpellId = caster->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF) ? SPELL_DH_VOID_RAY_DAMAGE_METAMORPHOSIS : SPELL_DH_VOID_RAY_DAMAGE;
            caster->CastSpell(nullptr, damageSpellId, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringAura = aurEff
            });
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_void_ray::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 179057 - Chaos Nova
class spell_dh_wave_of_debilitation : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_WAVE_OF_DEBILITATION_TALENT, SPELL_DH_WAVE_OF_DEBILITATION_SLOW });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_WAVE_OF_DEBILITATION_TALENT);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_DH_WAVE_OF_DEBILITATION_SLOW, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_wave_of_debilitation::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

/*
 * Devourer soul economy (Void Metamorphosis loop).
 * Merged from Teddy's old "DH fixes" custom scripts and reworked against
 * 12.1.7.71586 spell data. Soul Fragment spawning itself is handled above by
 * spell_dh_shattered_souls_devourer / at_dh_shattered_souls_devourer; the
 * scripts below make consumed fragments feed Void Metamorphosis, Collapsing
 * Star and Emptiness, and run the Fury drain that ends Void Metamorphosis.
 */
enum DemonHunterDevourerSpells
{
    SPELL_DH_DEVOURER_CONSUME_SOUL_ENERGIZE        = 1223628,
    SPELL_DH_DEVOURER_REAP                         = 1226019,
    SPELL_DH_DEVOUR_ENERGIZE                       = 1288123,
    SPELL_DH_GRIM_FOCUS_TALENT                     = 1260008,
    SPELL_DH_PIERCE_THE_VEIL                       = 1245483,
    SPELL_DH_VOIDRUSH_BUFF                         = 1272778,
    SPELL_DH_VOID_METAMORPHOSIS_TALENT             = 471306,
    SPELL_DH_VOID_METAMORPHOSIS_STACKS             = 1225789,
    SPELL_DH_VOID_METAMORPHOSIS_CAST               = 1217605,
    SPELL_DH_VOID_METAMORPHOSIS_READY              = 1213809,
    SPELL_DH_VOID_RAY_CHANNEL                      = 473728,
    SPELL_DH_COLLAPSING_STAR_TALENT                = 1221167,
    SPELL_DH_COLLAPSING_STAR_STACKS                = 1227702,
    SPELL_DH_COLLAPSING_STAR                       = 1221150,
    SPELL_DH_COLLAPSING_STAR_DAMAGE                = 1221162,
    SPELL_DH_COLLAPSING_STAR_READY                 = 1221171,
    SPELL_DH_STAR_FRAGMENTS_TALENT                 = 1240204,
    SPELL_DH_EMPTINESS_TALENT                      = 1242492,
    SPELL_DH_EMPTINESS_BUFF                        = 1242504,
    SPELL_DH_ROLLING_TORMENT_TALENT                = 1244237,
    SPELL_DH_ROLLING_TORMENT_BUFF                  = 1244235,
    SPELL_DH_MIDNIGHT_ERUPTION_TALENT              = 1250094,
};

namespace DevourerSouls
{
    TriggerCastFlags constexpr TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;

    uint8 GetStacks(Unit const* unit, uint32 spellId)
    {
        Aura const* aura = unit->GetAura(spellId);
        return aura ? aura->GetStackAmount() : 0;
    }

    void AddStacks(Unit* unit, uint32 spellId, int32 stacks)
    {
        if (stacks <= 0)
            return;

        if (Aura* aura = unit->GetAura(spellId))
            aura->ModStackAmount(stacks);
        else
            unit->CastSpell(unit, spellId, CastSpellExtraArgsInit{
                .TriggerFlags = TriggerFlags,
                .SpellValueOverrides = { { SPELLVALUE_AURA_STACK, stacks } }
            });
    }

    // 50 Soul Fragments, 35 with Soul Glutton (1247534 lowers the maximum stacks)
    int32 GetVoidMetamorphosisCost(Unit const* unit)
    {
        SpellInfo const* stacksInfo = sSpellMgr->AssertSpellInfo(SPELL_DH_VOID_METAMORPHOSIS_STACKS, DIFFICULTY_NONE);
        int32 maxStacks = stacksInfo->StackAmount;
        if (Player* modOwner = unit->GetSpellModOwner())
            modOwner->ApplySpellMod(stacksInfo, SpellModOp::MaxAuraStacks, maxStacks);
        return std::max(maxStacks, 1);
    }

    // At the maximum number of stacks the server grants 1213809, which enables the Void Metamorphosis button
    void UpdateVoidMetamorphosisReady(Unit* unit)
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_DH_VOID_METAMORPHOSIS_STACKS, DIFFICULTY_NONE) || !sSpellMgr->GetSpellInfo(SPELL_DH_VOID_METAMORPHOSIS_READY, DIFFICULTY_NONE))
            return;

        if (GetStacks(unit, SPELL_DH_VOID_METAMORPHOSIS_STACKS) >= GetVoidMetamorphosisCost(unit))
        {
            if (!unit->HasAura(SPELL_DH_VOID_METAMORPHOSIS_READY))
                unit->CastSpell(unit, SPELL_DH_VOID_METAMORPHOSIS_READY, TriggerFlags);
        }
        else
            unit->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_READY);
    }

    void AddVoidMetamorphosisStack(Unit* unit)
    {
        AddStacks(unit, SPELL_DH_VOID_METAMORPHOSIS_STACKS, 1);
        UpdateVoidMetamorphosisReady(unit);
    }

    // Collapsing Star needs 30 fragments (1221167 effect 0) consumed during Void Metamorphosis
    int32 GetCollapsingStarCost(Unit const* unit)
    {
        if (AuraEffect const* talent = unit->GetAuraEffect(SPELL_DH_COLLAPSING_STAR_TALENT, EFFECT_0))
            return talent->GetAmountAsInt();
        return 30;
    }

    void UpdateCollapsingStarReady(Unit* unit)
    {
        // Collapsing Star takes over the Void Metamorphosis button, so it also needs 1213809 to be usable
        bool hasReadyAura = sSpellMgr->GetSpellInfo(SPELL_DH_VOID_METAMORPHOSIS_READY, DIFFICULTY_NONE) != nullptr;
        if (GetStacks(unit, SPELL_DH_COLLAPSING_STAR_STACKS) >= GetCollapsingStarCost(unit))
        {
            if (!unit->HasAura(SPELL_DH_COLLAPSING_STAR_READY))
                unit->CastSpell(unit, SPELL_DH_COLLAPSING_STAR_READY, TriggerFlags);
            // Not while it is being cast, see spell_dh_collapsing_star::OnPrecast
            if (hasReadyAura && !unit->FindCurrentSpellBySpellId(SPELL_DH_COLLAPSING_STAR) && !unit->HasAura(SPELL_DH_VOID_METAMORPHOSIS_READY))
                unit->CastSpell(unit, SPELL_DH_VOID_METAMORPHOSIS_READY, TriggerFlags);
        }
        else
        {
            unit->RemoveAurasDueToSpell(SPELL_DH_COLLAPSING_STAR_READY);
            unit->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_READY);
        }
    }

    // Same as spell_dh_shattered_souls_base_lesser::CreateFragments for Devourer
    void SpawnFragments(Unit* source, Unit* dh, int32 count)
    {
        static constexpr std::array<uint32, 2> spells = { SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_RIGHT, SPELL_DH_SHATTERED_SOUL_DEVOURER_LESSER_LEFT };
        for (int32 i = 0; i < count; ++i)
            source->CastSpell(dh, Trinity::Containers::SelectRandomContainerElement(spells), TRIGGERED_DONT_REPORT_CAST_ERROR);
    }
}

/*
 * Annihilator hero talents (Devourer and Vengeance).
 * Based on Teddy's old "DH fixes" custom scripts ("Stefal WoW Project"), reworked
 * against 12.1.7.71586 spell data: Voidfall is built with 1256301 and, once it
 * has 3 stacks, spent with 1256302 by Reap, Cull and Eradicate. Vengeance builds
 * it with Fracture and spends it with Soul Cleave (and Spirit Bomb with Meteoric Fall).
 */
enum DemonHunterAnnihilatorSpells
{
    SPELL_DH_CATASTROPHE_DOT_DEVOURER              = 1256676,
    SPELL_DH_CATASTROPHE_DOT_VENGEANCE             = 1256667,
    SPELL_DH_CATASTROPHE_TALENT                    = 1253769,
    SPELL_DH_DARK_MATTER_BUFF                      = 1256308,
    SPELL_DH_DARK_MATTER_TALENT                    = 1256307,
    SPELL_DH_DOOMSAYER_IN_COMBAT_BUFF              = 1265768,
    SPELL_DH_DOOMSAYER_OUT_OF_COMBAT_BUFF          = 1264087,
    SPELL_DH_DOOMSAYER_TALENT                      = 1253676,
    SPELL_DH_FINAL_HOUR_BUFF                       = 1256322,
    SPELL_DH_FINAL_HOUR_TALENT                     = 1253805,
    SPELL_DH_MASS_ACCELERATION_TALENT              = 1256295,
    SPELL_DH_METEOR_SHOWER_DEVOURER                = 1264126,
    SPELL_DH_METEOR_SHOWER_VENGEANCE               = 1264128,
    SPELL_DH_METEORIC_FALL_TALENT                  = 1253391,
    SPELL_DH_METEORIC_RISE_TALENT                  = 1253377,
    SPELL_DH_OTHERWORLDLY_FOCUS_TALENT             = 1253817,
    SPELL_DH_SPIRIT_BOMB                           = 247454,
    SPELL_DH_VOIDFALL_BUILDING                     = 1256301,
    SPELL_DH_VOIDFALL_METEOR_DEVOURER              = 1256304,
    SPELL_DH_VOIDFALL_METEOR_VENGEANCE             = 1256303,
    SPELL_DH_VOIDFALL_METEOR_VENGEANCE_AREA        = 1266127,
    SPELL_DH_VOIDFALL_SPENDING                     = 1256302,
    SPELL_DH_VOIDFALL_TALENT                       = 1253304,
    SPELL_DH_WORLD_KILLER_METEOR_DEVOURER          = 1256618,
    SPELL_DH_WORLD_KILLER_METEOR_VENGEANCE         = 1256616,
    SPELL_DH_WORLD_KILLER_TALENT                   = 1256353
};

namespace Annihilator
{
    // Full building stacks turn into the same number of spending stacks
    void AddBuildingStacks(Unit* unit, int32 stacks)
    {
        int32 maxStacks = sSpellMgr->AssertSpellInfo(SPELL_DH_VOIDFALL_BUILDING, DIFFICULTY_NONE)->StackAmount;
        if (DevourerSouls::GetStacks(unit, SPELL_DH_VOIDFALL_BUILDING) + stacks < maxStacks)
        {
            DevourerSouls::AddStacks(unit, SPELL_DH_VOIDFALL_BUILDING, stacks);
            return;
        }

        unit->RemoveAurasDueToSpell(SPELL_DH_VOIDFALL_BUILDING);
        DevourerSouls::AddStacks(unit, SPELL_DH_VOIDFALL_SPENDING, maxStacks - DevourerSouls::GetStacks(unit, SPELL_DH_VOIDFALL_SPENDING));
    }

    // Drops meteors on the target, each one after the previous has landed if staggered
    void FireMeteors(Unit* caster, Unit* target, int32 count, bool lastIsWorldKiller, bool staggered)
    {
        bool vengeance = IsVengeanceDemonHunter(caster);
        uint32 voidfallMeteor = vengeance ? SPELL_DH_VOIDFALL_METEOR_VENGEANCE : SPELL_DH_VOIDFALL_METEOR_DEVOURER;
        uint32 worldKiller = vengeance ? SPELL_DH_WORLD_KILLER_METEOR_VENGEANCE : SPELL_DH_WORLD_KILLER_METEOR_DEVOURER;
        Milliseconds interval = staggered
            ? Milliseconds(int64(sSpellMgr->AssertSpellInfo(voidfallMeteor, DIFFICULTY_NONE)->Speed * 1000.0f)) : 0ms;

        for (int32 i = 0; i < count; ++i)
        {
            uint32 meteor = lastIsWorldKiller && i == count - 1 ? worldKiller : voidfallMeteor;
            if (!i || !staggered)
            {
                caster->CastSpell(target, meteor, DevourerSouls::TriggerFlags);
                continue;
            }

            caster->m_Events.AddEventAtOffset([caster, targetGuid = target->GetGUID(), meteor]()
            {
                if (Unit* meteorTarget = ObjectAccessor::GetUnit(*caster, targetGuid))
                    caster->CastSpell(meteorTarget, meteor, DevourerSouls::TriggerFlags);
            }, interval * i);
        }
    }

    // Reap, Cull, Eradicate and Soul Cleave: one meteor per cast, or all of them at once with Meteoric Fall.
    // The meteor that uses up the last stack is World Killer.
    void SpendVoidfall(Unit* caster, Unit* target)
    {
        Aura* spending = caster->GetAura(SPELL_DH_VOIDFALL_SPENDING);
        if (!spending)
            return;

        int32 stacks = spending->GetStackAmount();
        int32 meteors = caster->HasAura(SPELL_DH_METEORIC_FALL_TALENT) ? stacks : 1;
        spending->ModStackAmount(-meteors);

        FireMeteors(caster, target, meteors, meteors == stacks && caster->HasAura(SPELL_DH_WORLD_KILLER_TALENT), true);

        if (caster->HasAura(SPELL_DH_FINAL_HOUR_TALENT))
            DevourerSouls::AddStacks(caster, SPELL_DH_FINAL_HOUR_BUFF, meteors);
    }

    void HandleEnterVoidMetamorphosis(Unit* unit)
    {
        if (AuraEffect const* massAcceleration = unit->GetAuraEffect(SPELL_DH_MASS_ACCELERATION_TALENT, EFFECT_0))
        {
            AddBuildingStacks(unit, massAcceleration->GetAmountAsInt());
            if (IsVengeanceDemonHunter(unit))
                unit->GetSpellHistory()->ResetCooldown(SPELL_DH_SPIRIT_BOMB, true);
            else
                unit->GetSpellHistory()->RestoreCharge(sSpellMgr->AssertSpellInfo(SPELL_DH_DEVOURER_REAP, DIFFICULTY_NONE)->ChargeCategoryId);
        }

        if (unit->HasAura(SPELL_DH_DARK_MATTER_TALENT))
            unit->CastSpell(unit, SPELL_DH_DARK_MATTER_BUFF, DevourerSouls::TriggerFlags);
    }

    // The first Collapsing Star or Spirit Bomb after entering demon form calls down 12 meteors over 6 sec
    void TryMeteorShower(Unit* caster, Unit* target)
    {
        AuraEffect const* darkMatter = caster->GetAuraEffect(SPELL_DH_DARK_MATTER_TALENT, EFFECT_0);
        if (!darkMatter || !caster->HasAura(SPELL_DH_DARK_MATTER_BUFF))
            return;

        caster->RemoveAurasDueToSpell(SPELL_DH_DARK_MATTER_BUFF);

        // Scattered, but always close enough for the 6 yd explosion to reach the center
        static constexpr float Scatter = 5.0f;
        uint32 meteorShower = IsVengeanceDemonHunter(caster) ? SPELL_DH_METEOR_SHOWER_VENGEANCE : SPELL_DH_METEOR_SHOWER_DEVOURER;
        Position center = target->GetPosition();
        for (int32 i = 0; i < darkMatter->GetAmountAsInt(); ++i)
        {
            float angle = frand(0.0f, float(2 * M_PI));
            float dist = frand(0.0f, Scatter);
            Position dest(center.GetPositionX() + dist * std::cos(angle), center.GetPositionY() + dist * std::sin(angle), center.GetPositionZ());
            caster->m_Events.AddEventAtOffset([caster, dest, meteorShower]()
            {
                caster->CastSpell(dest, meteorShower, DevourerSouls::TriggerFlags);
            }, 500ms * i);
        }
    }
}

/*
 * Void-Scarred hero talents (Devourer side), from 12.1.7.71586 spell data.
 * 452435 and 1245496 replace Voidblade with Pierce the Veil and The Hunt with
 * Predator's Wake during Void Metamorphosis. Reaper's Toll takes over the
 * Pierce the Veil button afterwards, see spell_dh_reapers_toll_enabler.
 */
enum DemonHunterVoidScarredSpells
{
    SPELL_DH_BURNING_BLADES_DOT_DEVOURER           = 1245654,
    SPELL_DH_BURNING_BLADES_TALENT                 = 452408,
    SPELL_DH_DEMONIC_INTENSITY_DEVOURER_BUFF       = 1245496,
    SPELL_DH_DEMONIC_INTENSITY_TALENT              = 452415,
    SPELL_DH_DEMONSURGE_DEVOURER_BUFF              = 452435,
    SPELL_DH_DEMONSURGE_TALENT                     = 452402,
    SPELL_DH_FOCUSED_HATRED_TALENT                 = 452405,
    SPELL_DH_PREDATORS_WAKE                        = 1259431,
    SPELL_DH_THE_HUNT_DEVOURER                     = 1246167,
    SPELL_DH_VOIDSURGE_DAMAGE                      = 1246160,
    SPELL_DH_VOIDSURGE_TRIGGER                     = 1246161,
    SPELL_DH_VOLATILE_INSTINCT_BUFF                = 1272462,
    SPELL_DH_VOLATILE_INSTINCT_TALENT              = 1272453
};

namespace VoidScarred
{
    // Hungering Slash and Reaper's Toll that are still waiting to be used turn into each other when the form changes
    void ReplaceEnabler(Unit* unit, uint32 oldEnabler, uint32 newEnabler)
    {
        Aura const* enabler = unit->GetAura(oldEnabler);
        if (!enabler)
            return;

        int32 duration = enabler->GetDuration();
        unit->RemoveAurasDueToSpell(oldEnabler);
        unit->CastSpell(unit, newEnabler, CastSpellExtraArgsInit{
            .TriggerFlags = DevourerSouls::TriggerFlags,
            .SpellValueOverrides = { { SPELLVALUE_DURATION, duration } }
        });
    }

    void HandleEnterVoidMetamorphosis(Unit* unit)
    {
        if (!unit->HasAura(SPELL_DH_DEMONSURGE_TALENT))
            return;

        unit->RemoveAurasDueToSpell(SPELL_DH_VOIDSURGE_DAMAGE);
        unit->CastSpell(unit, SPELL_DH_DEMONSURGE_DEVOURER_BUFF, DevourerSouls::TriggerFlags);

        if (unit->HasAura(SPELL_DH_DEMONIC_INTENSITY_TALENT))
            unit->CastSpell(unit, SPELL_DH_DEMONIC_INTENSITY_DEVOURER_BUFF, DevourerSouls::TriggerFlags);

        if (unit->HasAura(SPELL_DH_VOLATILE_INSTINCT_TALENT))
            unit->CastSpell(unit, SPELL_DH_VOLATILE_INSTINCT_BUFF, DevourerSouls::TriggerFlags);

        ReplaceEnabler(unit, SPELL_DH_HUNGERING_SLASH_ENABLER, SPELL_DH_REAPERS_TOLL_ENABLER);
    }

    void HandleLeaveVoidMetamorphosis(Unit* unit)
    {
        unit->RemoveAurasDueToSpell(SPELL_DH_DEMONSURGE_DEVOURER_BUFF);
        unit->RemoveAurasDueToSpell(SPELL_DH_DEMONIC_INTENSITY_DEVOURER_BUFF);
        unit->RemoveAurasDueToSpell(SPELL_DH_VOIDSURGE_DAMAGE);
        unit->RemoveAurasDueToSpell(SPELL_DH_VOLATILE_INSTINCT_BUFF);
        ReplaceEnabler(unit, SPELL_DH_REAPERS_TOLL_ENABLER, SPELL_DH_HUNGERING_SLASH_ENABLER);
    }

    // Demonic Intensity: Collapsing Star resets the cooldown of The Hunt, whichever version of it was used last
    void HandleCollapsingStar(Unit* unit)
    {
        if (!unit->HasAura(SPELL_DH_DEMONIC_INTENSITY_TALENT))
            return;

        unit->GetSpellHistory()->ResetCooldown(SPELL_DH_THE_HUNT_DEVOURER, true);
        unit->GetSpellHistory()->ResetCooldown(SPELL_DH_PREDATORS_WAKE, true);
    }
}

// 1223628 - Consume Soul (Devourer, every consumed Soul Fragment ends here)
class spell_dh_devourer_soul_consumed : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOID_METAMORPHOSIS_STACKS, SPELL_DH_VOID_METAMORPHOSIS_BUFF,
            SPELL_DH_COLLAPSING_STAR_STACKS, SPELL_DH_COLLAPSING_STAR_READY, SPELL_DH_EMPTINESS_BUFF });
    }

    void HandleSoulConsumed(SpellEffIndex /*effIndex*/) const
    {
        Unit* dh = GetHitUnit();
        if (!dh || dh != GetCaster())
            return;

        if (!dh->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF))
        {
            if (dh->HasAura(SPELL_DH_VOID_METAMORPHOSIS_TALENT))
                DevourerSouls::AddVoidMetamorphosisStack(dh);
            return;
        }

        if (dh->HasAura(SPELL_DH_COLLAPSING_STAR_TALENT) || dh->HasAura(SPELL_DH_MIDNIGHT_ERUPTION_TALENT))
        {
            DevourerSouls::AddStacks(dh, SPELL_DH_COLLAPSING_STAR_STACKS, 1);
            DevourerSouls::UpdateCollapsingStarReady(dh);
        }

        if (dh->HasAura(SPELL_DH_EMPTINESS_TALENT))
            DevourerSouls::AddStacks(dh, SPELL_DH_EMPTINESS_BUFF, 1);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_devourer_soul_consumed::HandleSoulConsumed, EFFECT_0, SPELL_EFFECT_ENERGIZE);
    }
};

// 1217605 - Void Metamorphosis (needs 50 consumed Soul Fragments, 35 with Soul Glutton)
class spell_dh_void_metamorphosis : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOID_METAMORPHOSIS_STACKS });
    }

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (GetSpell()->IsTriggered() || !caster->HasAura(SPELL_DH_VOID_METAMORPHOSIS_TALENT))
            return SPELL_CAST_OK;

        if (DevourerSouls::GetStacks(caster, SPELL_DH_VOID_METAMORPHOSIS_STACKS) < DevourerSouls::GetVoidMetamorphosisCost(caster))
            return SPELL_FAILED_NOT_READY;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dh_void_metamorphosis::CheckCast);
    }
};

// 1217607 - Void Metamorphosis (buff, no duration: lasts until Fury runs out)
class spell_dh_void_metamorphosis_buff : public AuraScript
{
public:
    // Every empowered ability causes only one Voidsurge each time the form is entered
    bool TryUseVoidsurge(uint32 spellId)
    {
        return _voidsurgeSpells.insert(spellId).second;
    }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOID_METAMORPHOSIS_STACKS, SPELL_DH_COLLAPSING_STAR_STACKS, SPELL_DH_COLLAPSING_STAR_READY,
            SPELL_DH_EMPTINESS_BUFF, SPELL_DH_ROLLING_TORMENT_BUFF, SPELL_DH_VOID_RAY_CHANNEL, SPELL_DH_COLLAPSING_STAR,
            SPELL_DH_VOIDFALL_BUILDING, SPELL_DH_VOIDFALL_SPENDING, SPELL_DH_DARK_MATTER_BUFF, SPELL_DH_DEVOURER_REAP });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_STACKS);
        target->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_READY);
        target->SetPower(POWER_FURY, target->GetMaxPower(POWER_FURY));
        _drainSeconds = 0;
        _voidsurgeSpells.clear();
        _generation = ++NextGeneration;
        ScheduleDrain(target);

        // Midnight: Void Metamorphosis readies Collapsing Star and erupts Soul Fragments
        if (AuraEffect const* midnight = target->GetAuraEffect(SPELL_DH_MIDNIGHT_ERUPTION_TALENT, EFFECT_0))
        {
            int32 missing = DevourerSouls::GetCollapsingStarCost(target) - DevourerSouls::GetStacks(target, SPELL_DH_COLLAPSING_STAR_STACKS);
            DevourerSouls::AddStacks(target, SPELL_DH_COLLAPSING_STAR_STACKS, missing);
            DevourerSouls::UpdateCollapsingStarReady(target);
            DevourerSouls::SpawnFragments(target, target, midnight->GetAmountAsInt());
        }

        Annihilator::HandleEnterVoidMetamorphosis(target);
        VoidScarred::HandleEnterVoidMetamorphosis(target);
    }

    static bool IsUsingVoidRayOrCollapsingStar(Unit const* target)
    {
        return target->GetChannelSpellId() == SPELL_DH_VOID_RAY_CHANNEL
            || target->FindCurrentSpellBySpellId(SPELL_DH_COLLAPSING_STAR);
    }

    static bool IsDrainReduced(Unit const* target)
    {
        return !target->IsInCombat() || IsUsingVoidRayOrCollapsingStar(target)
            || target->HasAura(SPELL_DH_VOIDRUSH_BUFF)
            || (target->HasAura(SPELL_DH_GRIM_FOCUS_TALENT) && target->HasUnitState(UNIT_STATE_CONTROLLED));
    }

    // Soul Glutton lowers effect 3 of the Void Metamorphosis talent from 100 to 75, the drain is divided by it
    static double GetDrainMultiplier(Unit const* target)
    {
        AuraEffect const* interval = target->GetAuraEffect(SPELL_DH_VOID_METAMORPHOSIS_TALENT, EFFECT_3);
        return interval && interval->GetAmount() > 0 ? 100.0 / interval->GetAmount() : 1.0;
    }

    // Fury drain fitted from combat logs (SimulationCraft, 12.1): 15 + 1.4 * e^(0.0775 * seconds) Fury per second,
    // 10 Fury per second in the first second, a tenth of that out of combat or while channeling Void Ray or casting
    // Collapsing Star, shortly after Voidblade and The Hunt with Voidrush and during crowd control with Grim Focus. Like retail it is taken 2 Fury at a time, so the bar drains smoothly.
    double GetDrainPerSecond(Unit const* target) const
    {
        double drain = _drainSeconds < 1 ? 10.0 : (15.0 + 1.4 * std::exp(0.0775 * _drainSeconds)) * GetDrainMultiplier(target);
        if (IsDrainReduced(target))
            drain *= 0.1;
        return drain;
    }

    static constexpr int32 FuryPerDrainTick = 2;

    // Share of the retail drain rate that is used, 1.0 is retail
    static constexpr double DrainRateMultiplier = 1.0;

    void ScheduleDrain(Unit* target)
    {
        Milliseconds delay = Milliseconds(int64(1000.0 * FuryPerDrainTick / GetDrainPerSecond(target)));
        delay = std::clamp(delay, 50ms, 1000ms);
        delay = Milliseconds(int64(delay.count() / DrainRateMultiplier));

        uint32 generation = _generation;
        target->m_Events.AddEventAtOffset([target, generation]()
        {
            Aura* aura = target->GetAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF);
            if (!aura)
                return;

            spell_dh_void_metamorphosis_buff* script = aura->GetScript<spell_dh_void_metamorphosis_buff>();
            if (!script || script->_generation != generation)
                return;

            script->DrainTick(target);
        }, delay);
    }

    void DrainTick(Unit* target)
    {
        target->ModifyPower(POWER_FURY, -FuryPerDrainTick);

        // Void Ray and Collapsing Star finish before the form ends
        if (target->GetPower(POWER_FURY) <= 0 && !IsUsingVoidRayOrCollapsingStar(target))
        {
            Remove();
            return;
        }

        ScheduleDrain(target);
    }

    // The drain speeds up with every second spent in the form, except while channeling Void Ray or casting Collapsing Star
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (IsUsingVoidRayOrCollapsingStar(GetTarget()))
            return;

        ++_drainSeconds;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SetPower(POWER_FURY, 0);

        // Rolling Torment: unspent Collapsing Star fragments return as Fury and a damage buff
        uint8 unspent = DevourerSouls::GetStacks(target, SPELL_DH_COLLAPSING_STAR_STACKS);
        if (unspent)
            if (AuraEffect const* rollingTorment = target->GetAuraEffect(SPELL_DH_ROLLING_TORMENT_TALENT, EFFECT_0))
            {
                target->ModifyPower(POWER_FURY, rollingTorment->GetAmountAsInt() * unspent);
                DevourerSouls::AddStacks(target, SPELL_DH_ROLLING_TORMENT_BUFF, unspent);
            }

        target->RemoveAurasDueToSpell(SPELL_DH_COLLAPSING_STAR_STACKS);
        target->RemoveAurasDueToSpell(SPELL_DH_COLLAPSING_STAR_READY);
        target->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_READY);
        target->RemoveAurasDueToSpell(SPELL_DH_EMPTINESS_BUFF);
        target->RemoveAurasDueToSpell(SPELL_DH_IMPENDING_APOCALYPSE_BUFF);
        target->GetSpellHistory()->ResetCooldown(SPELL_DH_VOID_RAY_CHANNEL, true);
        VoidScarred::HandleLeaveVoidMetamorphosis(target);

        if (target->GetChannelSpellId() == SPELL_DH_VOID_RAY_CHANNEL)
            target->InterruptSpell(CURRENT_CHANNELED_SPELL);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_void_metamorphosis_buff::HandleApply, EFFECT_6, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_void_metamorphosis_buff::HandlePeriodic, EFFECT_6, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_void_metamorphosis_buff::HandleRemove, EFFECT_6, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        DoCheckProc += AuraCheckProcFn(spell_dh_void_metamorphosis_buff::CheckProc);
    }

    // The buff has Transform effects and procs on harmful spells, so the core treats it as breakable crowd control
    // and drops it on the first damaging spell. The form only ends when Fury runs out.
    static bool CheckProc(AuraScript const&, ProcEventInfo const& /*eventInfo*/)
    {
        return false;
    }

    int32 _drainSeconds = 0;
    std::set<uint32> _voidsurgeSpells;
    uint32 _generation = 0;
    static inline uint32 NextGeneration = 0;
};

// 1272422 - Voidrush (attached to 1245412 - Voidblade, 1245483 - Pierce the Veil, 1246167 - The Hunt and 1259431 - Predator's Wake)
class spell_dh_voidrush : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDRUSH_TALENT, SPELL_DH_VOIDRUSH_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_VOIDRUSH_TALENT) && GetCaster()->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF);
    }

    void HandleAfterCast() const
    {
        // durations measured by SimulationCraft, 1 sec for The Hunt and half a second for Voidblade
        bool const isVoidblade = m_scriptSpellId == SPELL_DH_VOIDBLADE || m_scriptSpellId == SPELL_DH_PIERCE_THE_VEIL;
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_VOIDRUSH_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = DevourerSouls::TriggerFlags,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_DURATION, isVoidblade ? 500 : 1000 } }
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_voidrush::HandleAfterCast);
    }
};

// 1221150 - Collapsing Star
class spell_dh_collapsing_star : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_COLLAPSING_STAR_DAMAGE, SPELL_DH_COLLAPSING_STAR_STACKS, SPELL_DH_COLLAPSING_STAR_READY,
            SPELL_DH_DARK_MATTER_BUFF, SPELL_DH_METEOR_SHOWER_DEVOURER });
    }

    // Collapsing Star shares its button with Void Metamorphosis, which needs 1213809. Without it the client doesn't let the
    // button be pressed again during the cast. Such a press would be queued, fail once the fragments are spent and leave
    // the player with a global cooldown for nothing.
    void OnPrecast() override
    {
        Unit* caster = GetCaster();
        caster->RemoveAurasDueToSpell(SPELL_DH_VOID_METAMORPHOSIS_READY);
        ScheduleReadyUpdate(caster);
    }

    // Makes the button usable again if the cast is interrupted
    static void ScheduleReadyUpdate(Unit* caster)
    {
        caster->m_Events.AddEventAtOffset([caster]()
        {
            if (caster->FindCurrentSpellBySpellId(SPELL_DH_COLLAPSING_STAR))
                ScheduleReadyUpdate(caster);
            else if (caster->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF))
                DevourerSouls::UpdateCollapsingStarReady(caster);
        }, 100ms);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (Unit* target = GetExplTargetUnit())
        {
            caster->CastSpell(target, SPELL_DH_COLLAPSING_STAR_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = DevourerSouls::TriggerFlags,
                .TriggeringSpell = GetSpell()
            });
            Annihilator::TryMeteorShower(caster, target);
        }

        if (Aura* stacks = caster->GetAura(SPELL_DH_COLLAPSING_STAR_STACKS))
            stacks->ModStackAmount(-DevourerSouls::GetCollapsingStarCost(caster));
        caster->RemoveAurasDueToSpell(SPELL_DH_COLLAPSING_STAR_READY);
        DevourerSouls::UpdateCollapsingStarReady(caster);
        VoidScarred::HandleCollapsingStar(caster);

        // Voidrush: Voidblade recharges 10 sec faster
        if (AuraEffect const* voidrush = caster->GetAuraEffect(SPELL_DH_VOIDRUSH_TALENT, EFFECT_0))
            caster->GetSpellHistory()->ModifyChargeRecoveryTime(sSpellMgr->AssertSpellInfo(SPELL_DH_VOIDBLADE, GetCastDifficulty())->ChargeCategoryId,
                Milliseconds(-voidrush->GetAmountAsInt()));

        // Star Fragments
        if (AuraEffect const* starFragments = caster->GetAuraEffect(SPELL_DH_STAR_FRAGMENTS_TALENT, EFFECT_0))
            DevourerSouls::SpawnFragments(GetExplTargetUnit() ? GetExplTargetUnit() : caster, caster, starFragments->GetAmountAsInt());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_collapsing_star::HandleAfterCast);
    }
};

// 1217610 - Devour
class spell_dh_devour : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEVOURER_REAP, SPELL_DH_DEVOUR_ENERGIZE })
            && ValidateSpellEffect({ { SPELL_DH_VOID_METAMORPHOSIS_BUFF, EFFECT_13 } });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_DEVOUR_ENERGIZE, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });

        // Void Metamorphosis effect 13: Devour reduces the recharge of Reap by 1 sec
        AuraEffect const* reduction = caster->GetAuraEffect(SPELL_DH_VOID_METAMORPHOSIS_BUFF, EFFECT_13);
        if (!reduction)
            return;

        Milliseconds mod = Milliseconds(-reduction->GetAmountAsInt());
        SpellInfo const* reap = sSpellMgr->AssertSpellInfo(SPELL_DH_DEVOURER_REAP, GetCastDifficulty());
        if (reap->ChargeCategoryId)
            caster->GetSpellHistory()->ModifyChargeRecoveryTime(reap->ChargeCategoryId, mod);
        else
            caster->GetSpellHistory()->ModifyCooldown(reap, mod);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_devour::HandleAfterCast);
    }
};

// 1261684 - Entropy
class spell_dh_entropy : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOID_METAMORPHOSIS_STACKS, SPELL_DH_VOID_METAMORPHOSIS_BUFF })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    // In combat: a Soul Fragment every 12 sec. Out of combat: a Void Metamorphosis stack every second, up to 25.
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (target->IsInCombat())
        {
            DevourerSouls::SpawnFragments(target, target, 1);
            return;
        }

        if (AuraEffect* periodic = GetEffect(EFFECT_0))
            periodic->SetPeriodicTimer(std::max(periodic->GetPeriod() - 1000, 0));

        if (target->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF) || !target->HasAura(SPELL_DH_VOID_METAMORPHOSIS_TALENT))
            return;

        if (DevourerSouls::GetStacks(target, SPELL_DH_VOID_METAMORPHOSIS_STACKS) < GetEffect(EFFECT_1)->GetAmountAsInt())
            DevourerSouls::AddVoidMetamorphosisStack(target);
    }

    void HandleEnterLeaveCombat(bool isNowInCombat)
    {
        if (!isNowInCombat)
            return;

        // First fragment comes on entering combat, then every 12 sec
        if (AuraEffect* periodic = GetEffect(EFFECT_0))
            periodic->SetPeriodicTimer(0);
        DevourerSouls::SpawnFragments(GetTarget(), GetTarget(), 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_entropy::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        OnEnterLeaveCombat += AuraEnterLeaveCombatFn(spell_dh_entropy::HandleEnterLeaveCombat);
    }
};

// 1242504 - Emptiness (0.25% haste per Soul Fragment consumed during Void Metamorphosis)
class spell_dh_emptiness : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_EMPTINESS_TALENT, EFFECT_0 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        // per stack; the core multiplies by the stack count
        if (AuraEffect const* talent = GetUnitOwner()->GetAuraEffect(SPELL_DH_EMPTINESS_TALENT, EFFECT_0))
            amount = talent->GetAmount() / 100.0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_emptiness::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_CASTING_HASTE);
    }
};

// 1250088 - Midnight (Collapsing Star critical damage scales with critical strike chance)
class spell_dh_midnight_crit_scaling : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        AuraEffect* critBonus = GetEffect(EFFECT_0);
        AuraEffect const* scaling = GetEffect(EFFECT_2);
        if (!critBonus || !scaling)
            return;

        SpellEffectValue amount = *player->m_activePlayerData->SpellCritPercentage * scaling->GetAmount() / 100.0;
        if (std::abs(critBonus->GetAmount() - amount) > 0.01)
            critBonus->ChangeAmount(amount);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_midnight_crit_scaling::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 263642 - Fracture
// 473662 - Consume
// 1217610 - Devour
class spell_dh_voidfall_builder : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDFALL_BUILDING, SPELL_DH_VOIDFALL_SPENDING })
            && ValidateSpellEffect({ { SPELL_DH_VOIDFALL_TALENT, EFFECT_2 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_VOIDFALL_TALENT);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        Aura const* voidfall = caster->GetAura(SPELL_DH_VOIDFALL_TALENT);
        // No new stacks while the current ones are being spent
        if (!voidfall || !voidfall->HasEffect(EFFECT_0) || !voidfall->HasEffect(EFFECT_2) || caster->HasAura(SPELL_DH_VOIDFALL_SPENDING))
            return;

        if (roll_chance(voidfall->GetEffect(EFFECT_2)->GetAmount()))
            Annihilator::AddBuildingStacks(caster, voidfall->GetEffect(EFFECT_0)->GetAmountAsInt());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_voidfall_builder::HandleAfterCast);
    }
};

// Passed from Soul Cleave and Spirit Bomb to their damage spells
struct SoulCleaveArgs
{
    SpellEffectValue DamageBonus = 0;   // from consumed Soul Fragments
    ObjectGuid PrimaryTarget;           // the damage spells don't have a unit target of their own, the core removes it
};

// 228478 - Soul Cleave
// 1225826 - Eradicate
// 1226019 - Reap
// 1245453 - Cull
class spell_dh_voidfall_spender : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDFALL_SPENDING, SPELL_DH_VOIDFALL_METEOR_DEVOURER, SPELL_DH_WORLD_KILLER_METEOR_DEVOURER,
            SPELL_DH_VOIDFALL_METEOR_VENGEANCE, SPELL_DH_WORLD_KILLER_METEOR_VENGEANCE, SPELL_DH_FINAL_HOUR_BUFF });
    }

    void HandleAfterCast() const
    {
        Unit* target = GetExplTargetUnit();
        if (SoulCleaveArgs const* args = std::any_cast<SoulCleaveArgs>(&GetSpell()->m_customArg))
            target = ObjectAccessor::GetUnit(*GetCaster(), args->PrimaryTarget);

        if (target)
            Annihilator::SpendVoidfall(GetCaster(), target);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_voidfall_spender::HandleAfterCast);
    }
};

// 1253377 - Meteoric Rise (attached to 473728 - Void Ray)
class spell_dh_meteoric_rise : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDFALL_BUILDING, SPELL_DH_VOIDFALL_SPENDING })
            && ValidateSpellEffect({ { SPELL_DH_METEORIC_RISE_TALENT, EFFECT_2 } });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_METEORIC_RISE_TALENT);
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        if (AuraEffect const* meteoricRise = target->GetAuraEffect(SPELL_DH_METEORIC_RISE_TALENT, EFFECT_2))
            Annihilator::AddBuildingStacks(target, meteoricRise->GetAmountAsInt());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_meteoric_rise::HandleAfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// Talents that empower one ability per fight, used either before combat or in its first seconds
// 1253676 - Doomsayer (Void Ray or Infernal Strike call down meteors)
// 389724 - Felfire Fist (Infernal Strike places a Sigil of Flame)
class spell_dh_combat_opener : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ _inCombatBuff, _outOfCombatBuff })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    void UpdateBuffs(bool enteredCombat) const
    {
        Unit* unit = GetUnitOwner();
        if (unit->IsInCombat())
        {
            unit->RemoveAurasDueToSpell(_outOfCombatBuff);
            if (!enteredCombat || !IsAvailable(unit))
                return;

            // Devourer has more time for Doomsayer
            int32 multiplier = 1;
            if (_talent == SPELL_DH_DOOMSAYER_TALENT && !IsVengeanceDemonHunter(unit))
                multiplier = GetEffect(EFFECT_1)->GetAmountAsInt();

            int32 duration = sSpellMgr->AssertSpellInfo(_inCombatBuff, DIFFICULTY_NONE)->GetDuration();
            unit->CastSpell(unit, _inCombatBuff, CastSpellExtraArgsInit{
                .TriggerFlags = DevourerSouls::TriggerFlags,
                .SpellValueOverrides = { { SPELLVALUE_DURATION, duration * multiplier } }
            });
        }
        else
        {
            unit->RemoveAurasDueToSpell(_inCombatBuff);
            if (IsAvailable(unit))
                unit->CastSpell(unit, _outOfCombatBuff, DevourerSouls::TriggerFlags);
        }
    }

    // Combat state changes are announced while iterating auras, so don't remove any until that is over
    void ScheduleUpdate(Unit* unit, bool enteredCombat) const
    {
        unit->m_Events.AddEventAtOffset([unit, enteredCombat, talentId = _talent]()
        {
            if (Aura const* talent = unit->GetAura(talentId))
                if (spell_dh_combat_opener const* script = talent->GetScript<spell_dh_combat_opener>())
                    script->UpdateBuffs(enteredCombat);
        }, 0ms);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        ScheduleUpdate(GetTarget(), false);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->RemoveAurasDueToSpell(_inCombatBuff);
        GetTarget()->RemoveAurasDueToSpell(_outOfCombatBuff);
    }

    void HandleEnterLeaveCombat(bool isNowInCombat)
    {
        if (!isNowInCombat)
            _used = false;

        ScheduleUpdate(GetTarget(), isNowInCombat);
    }

    bool IsAvailable(Unit const* unit) const
    {
        Player const* player = unit->ToPlayer();
        return !_used && player && (IsVengeanceDemonHunter(unit)
            || (_talent == SPELL_DH_DOOMSAYER_TALENT && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterDevourer));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_combat_opener::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_combat_opener::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEnterLeaveCombat += AuraEnterLeaveCombatFn(spell_dh_combat_opener::HandleEnterLeaveCombat);
    }

    uint32 _talent;
    uint32 _inCombatBuff;
    uint32 _outOfCombatBuff;
    bool _used = false;

public:
    explicit spell_dh_combat_opener(uint32 talent, uint32 inCombatBuff, uint32 outOfCombatBuff)
        : _talent(talent), _inCombatBuff(inCombatBuff), _outOfCombatBuff(outOfCombatBuff) { }

    // Out of combat the buff itself can be missing (it does not survive death), the talent still works
    bool TryConsume(Unit* unit)
    {
        if (!unit->HasAura(_inCombatBuff) && !unit->HasAura(_outOfCombatBuff)
            && (unit->IsInCombat() || !IsAvailable(unit)))
            return false;

        _used = true;
        unit->RemoveAurasDueToSpell(_inCombatBuff);
        unit->RemoveAurasDueToSpell(_outOfCombatBuff);

        // Used without starting a fight: becomes available again
        if (!unit->IsInCombat())
            unit->m_Events.AddEventAtOffset([unit, talentId = _talent]()
            {
                if (unit->IsInCombat())
                    return;

                if (Aura const* talent = unit->GetAura(talentId))
                    if (spell_dh_combat_opener* script = talent->GetScript<spell_dh_combat_opener>())
                    {
                        script->_used = false;
                        script->UpdateBuffs(false);
                    }
            }, 5s);

        return true;
    }
};

// 1253676 - Doomsayer (attached to 473728 - Void Ray)
class spell_dh_doomsayer_void_ray : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDFALL_METEOR_DEVOURER, SPELL_DH_WORLD_KILLER_METEOR_DEVOURER })
            && ValidateSpellEffect({ { SPELL_DH_DOOMSAYER_TALENT, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->HasAura(SPELL_DH_DOOMSAYER_TALENT);
    }

    // Void Ray is a frontal channel without a target of its own
    Unit* GetMeteorTarget() const
    {
        Player* caster = GetCaster()->ToPlayer();
        for (Unit* target : { GetExplTargetUnit(), caster->GetSelectedUnit(), caster->GetVictim() })
            if (target && caster->IsValidAttackTarget(target) && caster->IsWithinCombatRange(target, GetSpellInfo()->GetMaxRange()))
                return target;

        return nullptr;
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        Unit* target = GetMeteorTarget();
        AuraEffect const* doomsayer = caster->GetAuraEffect(SPELL_DH_DOOMSAYER_TALENT, EFFECT_0);
        if (!target || !doomsayer)
            return;

        spell_dh_combat_opener* script = doomsayer->GetBase()->GetScript<spell_dh_combat_opener>();
        if (script && script->TryConsume(caster))
            Annihilator::FireMeteors(caster, target, doomsayer->GetAmountAsInt(), caster->HasAura(SPELL_DH_WORLD_KILLER_TALENT), false);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_doomsayer_void_ray::HandleAfterCast);
    }
};

// 1256308 - Dark Matter
// 1264087 - Doomsayer
// 1265768 - Doomsayer
// 1265751 - Felfire Fist
// 1265759 - Felfire Fist
class spell_dh_annihilator_consumed_by_script : public AuraScript
{
    // These have a proc charge that any harmful spell would use up, the spells they empower remove them instead
    static bool CheckProc(AuraScript const&, ProcEventInfo const& /*eventInfo*/)
    {
        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_annihilator_consumed_by_script::CheckProc);
    }
};

// 1253769 - Catastrophe (attached to 1256305, 1256306 - Voidfall Meteor, 1256617, 1256619 - World Killer and 1264129, 1264130 - Meteor Shower)
class spell_dh_catastrophe : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_CATASTROPHE_TALENT, EFFECT_0 }, { SPELL_DH_CATASTROPHE_DOT_DEVOURER, EFFECT_0 }, { SPELL_DH_CATASTROPHE_DOT_VENGEANCE, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_CATASTROPHE_DOT_DEVOURER, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0
            && sSpellMgr->AssertSpellInfo(SPELL_DH_CATASTROPHE_DOT_VENGEANCE, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_CATASTROPHE_TALENT);
    }

    // The core adds what is left of the previous damage over time effect to the new one
    void HandleAfterHit() const
    {
        Unit* target = GetHitUnit();
        AuraEffect const* catastrophe = GetCaster()->GetAuraEffect(SPELL_DH_CATASTROPHE_TALENT, EFFECT_0);
        if (!target || !target->IsAlive() || !catastrophe || GetHitDamage() <= 0)
            return;

        uint32 dotSpellId = IsVengeanceDemonHunter(GetCaster()) ? SPELL_DH_CATASTROPHE_DOT_VENGEANCE : SPELL_DH_CATASTROPHE_DOT_DEVOURER;
        SpellEffectInfo const& dot = sSpellMgr->AssertSpellInfo(dotSpellId, GetCastDifficulty())->GetEffect(EFFECT_0);
        SpellEffectValue amount = CalculatePct(SpellEffectValue(GetHitDamage()), catastrophe->GetAmount()) / dot.GetPeriodicTickCount();
        GetCaster()->CastSpell(target, dotSpellId, CastSpellExtraArgs(DevourerSouls::TriggerFlags)
            .AddSpellMod(SPELLVALUE_BASE_POINT0, amount));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_catastrophe::HandleAfterHit);
    }
};

// 1256617 - World Killer
// 1256619 - World Killer
class spell_dh_world_killer : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_WORLD_KILLER_TALENT, EFFECT_3 } });
    }

    // Once per meteor, however many targets it hits: Devourer gets a Soul Fragment, Vengeance gets Metamorphosis back sooner
    void HandleAfterHit()
    {
        if (_handled)
            return;

        if (IsVengeanceDemonHunter(GetCaster()))
        {
            _handled = true;
            if (AuraEffect const* worldKiller = GetCaster()->GetAuraEffect(SPELL_DH_WORLD_KILLER_TALENT, EFFECT_2))
                GetCaster()->GetSpellHistory()->ModifyCooldown(SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM, -Seconds(worldKiller->GetAmountAsInt()));
            return;
        }

        Unit* target = GetHitUnit();
        AuraEffect const* worldKiller = GetCaster()->GetAuraEffect(SPELL_DH_WORLD_KILLER_TALENT, EFFECT_3);
        if (!target || !worldKiller)
            return;

        _handled = true;
        DevourerSouls::SpawnFragments(target, GetCaster(), worldKiller->GetAmountAsInt());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_world_killer::HandleAfterHit);
    }

    bool _handled = false;
};

// 1253817 - Otherworldly Focus (attached to 247455 - Spirit Bomb, 1221162 - Collapsing Star,
// 1256305, 1256306 - Voidfall Meteor, 1256617, 1256619 - World Killer and 1264129, 1264130 - Meteor Shower)
class spell_dh_otherworldly_focus : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_OTHERWORLDLY_FOCUS_TALENT, EFFECT_2 } });
    }

    bool Load() override
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_DH_OTHERWORLDLY_FOCUS_TALENT);
        if (!talent || !talent->HasEffect(EFFECT_0) || !talent->HasEffect(EFFECT_1) || !talent->HasEffect(EFFECT_2))
            return false;

        _damageBonus = talent->GetEffect(IsVengeanceDemonHunter(GetCaster()) ? EFFECT_0 : EFFECT_2)->GetAmount();
        _reductionPerTarget = talent->GetEffect(EFFECT_1)->GetAmount();
        return true;
    }

    void HandleDamage(SpellEffectInfo const& effectInfo, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        int64 extraTargets = std::max<int64>(GetUnitTargetCountForEffect(effectInfo.EffectIndex) - 1, 0);
        SpellEffectValue bonus = _damageBonus - _reductionPerTarget * extraTargets;
        if (bonus > 0)
            AddPct(pctMod, bonus);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_otherworldly_focus::HandleDamage);
    }

    SpellEffectValue _damageBonus = 0.0;
    SpellEffectValue _reductionPerTarget = 0.0;
};

// 1227707 - Impending Apocalypse (attached to 1221162 - Collapsing Star)
class spell_dh_impending_apocalypse : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_IMPENDING_APOCALYPSE_BUFF, SPELL_DH_VOID_METAMORPHOSIS_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_IMPENDING_APOCALYPSE_TALENT);
    }

    // Every Collapsing Star adds a stack for the following ones, lost when Void Metamorphosis ends.
    // The stack comes 1.2 sec after the impact (SimulationCraft, 12.1).
    void HandleAfterHit()
    {
        if (_stackAdded)
            return;

        _stackAdded = true;
        Unit* caster = GetCaster();
        caster->m_Events.AddEventAtOffset([caster]()
        {
            if (caster->HasAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF))
                caster->CastSpell(caster, SPELL_DH_IMPENDING_APOCALYPSE_BUFF, DevourerSouls::TriggerFlags);
        }, 1200ms);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_impending_apocalypse::HandleAfterHit);
    }

    bool _stackAdded = false;
};

// 1238739 - Soulshaper (attached to 1225823 - Reap, 1245455 - Cull, 1225827 and 1279200 - Eradicate)
class spell_dh_soulshaper : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SOULSHAPER_TALENT, EFFECT_0 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAuraEffect(SPELL_DH_SOULSHAPER_TALENT, EFFECT_0);
    }

    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        SoulshaperArgs const* args = std::any_cast<SoulshaperArgs>(&GetSpell()->m_customArg);
        if (!args)
            return;

        if (AuraEffect const* soulshaper = GetCaster()->GetAuraEffect(SPELL_DH_SOULSHAPER_TALENT, EFFECT_0))
            AddPct(pctMod, soulshaper->GetAmount() * args->SoulFragments);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_soulshaper::HandleDamage);
    }
};

// 452402 - Demonsurge (Voidsurge for Devourer, attached to 1245470 - Reaper's Toll, 1245483 - Pierce the Veil and 1259431 - Predator's Wake)
class spell_dh_voidsurge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VOIDSURGE_TRIGGER, SPELL_DH_VOIDSURGE_DAMAGE, SPELL_DH_VOLATILE_INSTINCT_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_DEMONSURGE_TALENT);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        Aura* form = caster->GetAura(SPELL_DH_VOID_METAMORPHOSIS_BUFF);
        if (!form)
            return;

        spell_dh_void_metamorphosis_buff* script = form->GetScript<spell_dh_void_metamorphosis_buff>();
        if (!script || !script->TryUseVoidsurge(GetSpellInfo()->Id))
            return;

        // Explodes after 0.45 sec
        caster->CastSpell(caster, SPELL_DH_VOIDSURGE_TRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = DevourerSouls::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });

        // Volatile Instinct: the first Voidsurge repeats after a short delay
        if (caster->HasAura(SPELL_DH_VOLATILE_INSTINCT_BUFF))
        {
            caster->RemoveAurasDueToSpell(SPELL_DH_VOLATILE_INSTINCT_BUFF);
            caster->m_Events.AddEventAtOffset([caster]()
            {
                caster->CastSpell(caster, SPELL_DH_VOIDSURGE_TRIGGER, DevourerSouls::TriggerFlags);
            }, VolatileInstinctDelay);
        }
    }

    // The spell data has no value for this
    static constexpr Milliseconds VolatileInstinctDelay = 450ms;

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_voidsurge::HandleAfterCast);
    }
};

// 452405 - Focused Hatred (attached to 1246160 - Voidsurge)
class spell_dh_focused_hatred_voidsurge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_FOCUSED_HATRED_TALENT, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FOCUSED_HATRED_TALENT);
    }

    void HandleDamage(SpellEffectInfo const& effectInfo, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_DH_FOCUSED_HATRED_TALENT);
        if (!talent)
            return;

        AuraEffect const* bonusEffect = talent->GetEffect(EFFECT_0);
        AuraEffect const* reductionEffect = talent->GetEffect(EFFECT_1);
        if (!bonusEffect || !reductionEffect)
            return;

        int64 extraTargets = std::max<int64>(GetUnitTargetCountForEffect(effectInfo.EffectIndex) - 1, 0);
        SpellEffectValue bonus = bonusEffect->GetAmount() - reductionEffect->GetAmount() * extraTargets;
        if (bonus > 0)
            AddPct(pctMod, bonus);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_focused_hatred_voidsurge::HandleDamage);
    }
};

// 452408 - Burning Blades (attached to 1239127 - Hungering Slash, 1245414 - Voidblade and 337819 - Throw Glaive)
class spell_dh_burning_blades_devourer : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BURNING_BLADES_TALENT, EFFECT_1 }, { SPELL_DH_BURNING_BLADES_DOT_DEVOURER, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_BURNING_BLADES_DOT_DEVOURER, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    bool Load() override
    {
        Player const* player = GetCaster()->ToPlayer();
        return player && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterDevourer && player->HasAura(SPELL_DH_BURNING_BLADES_TALENT);
    }

    // The core adds what is left of the previous damage over time effect to the new one
    void HandleAfterHit() const
    {
        Unit* target = GetHitUnit();
        AuraEffect const* burningBlades = GetCaster()->GetAuraEffect(SPELL_DH_BURNING_BLADES_TALENT, EFFECT_1);
        if (!target || !target->IsAlive() || !burningBlades || GetHitDamage() <= 0)
            return;

        SpellEffectInfo const& dot = sSpellMgr->AssertSpellInfo(SPELL_DH_BURNING_BLADES_DOT_DEVOURER, GetCastDifficulty())->GetEffect(EFFECT_0);
        SpellEffectValue amount = CalculatePct(SpellEffectValue(GetHitDamage()), burningBlades->GetAmount()) / dot.GetPeriodicTickCount();
        GetCaster()->CastSpell(target, SPELL_DH_BURNING_BLADES_DOT_DEVOURER, CastSpellExtraArgs(DevourerSouls::TriggerFlags)
            .AddSpellMod(SPELLVALUE_BASE_POINT0, amount));
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_burning_blades_devourer::HandleAfterHit);
    }
};

// 452404 - Pursuit of Angriness
class spell_dh_pursuit_of_angriness : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    // 1% movement speed per 10 Fury
    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        AuraEffect const* furyPerStep = GetEffect(EFFECT_1);
        AuraEffect* speed = GetEffect(EFFECT_2);
        if (!furyPerStep || !speed || furyPerStep->GetAmountAsInt() <= 0)
            return;

        int32 amount = GetTarget()->GetPower(POWER_FURY) / furyPerStep->GetAmountAsInt() * aurEff->GetAmountAsInt();
        if (amount != speed->GetAmountAsInt())
            speed->ChangeAmount(amount);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_pursuit_of_angriness::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

/*
 * Vengeance Soul Fragments: Fracture and Shear create them, Soul Cleave consumes them
 */
enum DemonHunterVengeanceSoulSpells
{
    SPELL_DH_FRACTURE_MAIN_HAND                    = 225919
};

/*
 * Vengeance talents, from 12.1.7.71586 spell data
 */
enum DemonHunterVengeanceSpells
{
    SPELL_DH_CHARRED_FLESH_TALENT                  = 336639,
    SPELL_DH_FALLOUT_TALENT                        = 227174,
    SPELL_DH_FELFIRE_FIST_IN_COMBAT_BUFF           = 1265759,
    SPELL_DH_FELFIRE_FIST_OUT_OF_COMBAT_BUFF       = 1265751,
    SPELL_DH_FELFIRE_FIST_TALENT                   = 389724,
    SPELL_DH_FOCUSED_CLEAVE_TALENT                 = 343207,
    SPELL_DH_FRAILTY_DEBUFF                        = 247456,
    SPELL_DH_FRAILTY_HEAL                          = 227255,
    SPELL_DH_FRAILTY_HEAL_PERIODIC                 = 391123,
    SPELL_DH_FRAILTY_TALENT                        = 389958,
    SPELL_DH_REVEL_IN_PAIN_ABSORB                  = 1265857,
    SPELL_DH_RUINOUS_BULWARK_ABSORB                = 326863,
    SPELL_DH_RUINOUS_BULWARK_TALENT                = 326853,
    SPELL_DH_SEETHING_ANGER                        = 1270547,
    SPELL_DH_SOUL_BARRIER_ABSORB                   = 263648,
    SPELL_DH_SOUL_BARRIER_TALENT                   = 1265924,
    SPELL_DH_SOULCRUSH_TALENT                      = 389985,
    SPELL_DH_SPIRIT_BOMB_EXPLOSION                 = 247455,
    SPELL_DH_UNTETHERED_RAGE_BUFF                  = 1270476,
    SPELL_DH_UNTETHERED_RAGE_TALENT                = 1270444,
    SPELL_DH_UNTETHERED_RAGE_TALENT_3              = 1270449,
    SPELL_DH_VENGEFUL_BEAST_TALENT                 = 1265818,
    SPELL_DH_VOID_REAVER_TALENT                    = 268175,
    SPELL_DH_VOLATILE_FLAMEBLOOD_ENERGIZE          = 392997,
    SPELL_DH_VOLATILE_FLAMEBLOOD_TALENT            = 390808,
    SPELL_DH_VULNERABILITY_TALENT                  = 389976
};

namespace VengeanceTalents
{
    TriggerCastFlags constexpr TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;

    // The spell data has an internal cooldown but procs can't be used for these, they would only affect one target per cast
    bool TryStartInternalCooldown(Unit* caster, uint32 talentId)
    {
        if (caster->GetSpellHistory()->HasCooldown(talentId))
            return false;

        caster->GetSpellHistory()->AddCooldown(talentId, 0, 900ms);
        return true;
    }

    // Chance of Untethered Rage after consuming Soul Fragments with Soul Cleave or Spirit Bomb
    // The base chance and its growth per stack of Seething Anger aren't in the spell data, the values are SimulationCraft's estimate
    void TriggerUntetheredRage(Unit* caster, int32 consumedFragments)
    {
        static constexpr float BaseChancePerFragment = 0.75f;
        static constexpr float GrowthPerStack = 1.35f;

        if (consumedFragments <= 0 || !caster->HasAura(SPELL_DH_UNTETHERED_RAGE_TALENT))
            return;

        Aura const* seethingAnger = caster->GetAura(SPELL_DH_SEETHING_ANGER);
        if (roll_chance(consumedFragments * BaseChancePerFragment * std::pow(GrowthPerStack, seethingAnger ? seethingAnger->GetStackAmount() : 0)))
        {
            caster->RemoveAurasDueToSpell(SPELL_DH_SEETHING_ANGER);
            caster->CastSpell(caster, SPELL_DH_UNTETHERED_RAGE_BUFF, TriggerFlags);
        }
        else if (caster->HasAura(SPELL_DH_UNTETHERED_RAGE_TALENT_3) && !caster->HasAura(SPELL_DH_UNTETHERED_RAGE_BUFF))
            caster->CastSpell(caster, SPELL_DH_SEETHING_ANGER, TriggerFlags);
    }

    // Adds to an absorb shield, up to an optional maximum
    // The amount is set directly, absorb bonuses would multiply it again with every addition
    void AddAbsorb(Unit* unit, uint32 spellId, SpellEffectValue amount, Optional<SpellEffectValue> maxAmount = {})
    {
        AuraEffect* absorb = unit->GetAuraEffect(spellId, EFFECT_0, unit->GetGUID());
        if (absorb)
            amount += absorb->GetAmount();

        if (maxAmount)
            amount = std::min(amount, *maxAmount);

        if (amount < 1)
            return;

        if (absorb)
            absorb->GetBase()->RefreshDuration();
        else
        {
            unit->CastSpell(unit, spellId, CastSpellExtraArgs(TriggerFlags).AddSpellMod(SPELLVALUE_BASE_POINT0, amount));
            absorb = unit->GetAuraEffect(spellId, EFFECT_0, unit->GetGUID());
        }

        if (absorb)
            absorb->ChangeAmount(amount);
    }

    // Never pulls neutral creatures that happen to stand nearby
    bool IsHostileTarget(Unit const* caster, Unit const* target)
    {
        return caster->IsValidAttackTarget(target) && (caster->IsHostileTo(target) || caster->IsInCombatWith(target));
    }
}

// Range in which abilities can consume Soul Fragments
constexpr float SoulFragmentConsumeRange = 20.0f;

// 225919 - Fracture
// 225921 - Fracture
// 203782 - Shear
class spell_dh_vengeance_shatter_soul : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate()
            && ValidateSpellInfo({ SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM });
    }

    void HandleAfterHit() const
    {
        Unit* target = GetHitUnit();
        if (!target || target != GetExplTargetUnit())
            return;

        // One more during Metamorphosis, only once per Fracture
        int32 fragments = 1;
        if (GetSpellInfo()->Id != SPELL_DH_FRACTURE_MAIN_HAND && GetCaster()->HasAura(SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM))
            ++fragments;

        spell_dh_shattered_souls_base_lesser::CreateFragments(target, GetCaster(), fragments);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_vengeance_shatter_soul::HandleAfterHit);
    }
};

// 228477 - Soul Cleave
class spell_dh_soul_cleave : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_SOUL_CLEAVE_DMG })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } })
            && spellInfo->GetEffect(EFFECT_1).IsEffect(SPELL_EFFECT_TRIGGER_SPELL);
    }

    void HandleOnCast()
    {
        Unit* caster = GetCaster();
        // Untethered Rage raises effect 1 instead of effect 2
        int32 maxFragments = GetEffectInfo(EFFECT_1).CalcValueAsInt(caster) + GetEffectInfo(EFFECT_2).CalcValueAsInt(caster);
        int32 consumed = at_dh_shattered_souls_base::ConsumeFragments(caster, maxFragments, SoulFragmentConsumeRange);
        _damageBonus = GetEffectInfo(EFFECT_0).CalcValue(caster) * consumed;
        VengeanceTalents::TriggerUntetheredRage(caster, consumed);
    }

    // Replaces the default trigger so the damage spell knows how many fragments were consumed
    void HandleAfterCast() const
    {
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        GetCaster()->m_Events.AddEventAtOffset([caster = GetCaster(), targetGuid = target->GetGUID(), castId = GetSpell()->m_castId, damageBonus = _damageBonus]()
        {
            Unit* target = ObjectAccessor::GetUnit(*caster, targetGuid);
            if (!target)
                return;

            caster->CastSpell(target, SPELL_DH_SOUL_CLEAVE_DMG, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .OriginalCastId = castId,
                .CustomArg = SoulCleaveArgs{ .DamageBonus = damageBonus, .PrimaryTarget = targetGuid }
            });
        }, Milliseconds(GetEffectInfo(EFFECT_1).MiscValue));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_dh_soul_cleave::HandleOnCast);
        OnEffectLaunch += SpellEffectFn(spell_dh_soul_cleave::PreventHitDefaultEffect, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_dh_soul_cleave::PreventHitDefaultEffect, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        AfterCast += SpellCastFn(spell_dh_soul_cleave::HandleAfterCast);
    }

    SpellEffectValue _damageBonus = 0;
};

// 228478 - Soul Cleave
class spell_dh_soul_cleave_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* victim, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        SoulCleaveArgs const* args = std::any_cast<SoulCleaveArgs>(&GetSpell()->m_customArg);
        if (!args)
            return;

        AddPct(pctMod, args->DamageBonus);

        if (victim->GetGUID() == args->PrimaryTarget)
            if (AuraEffect const* focusedCleave = GetCaster()->GetAuraEffect(SPELL_DH_FOCUSED_CLEAVE_TALENT, EFFECT_0))
                AddPct(pctMod, focusedCleave->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_soul_cleave_damage::HandleDamage);
    }
};

// 247454 - Spirit Bomb
class spell_dh_spirit_bomb : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_SPIRIT_BOMB_EXPLOSION, SPELL_DH_SOUL_BARRIER_ABSORB })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 }, { SPELL_DH_SOUL_BARRIER_TALENT, EFFECT_1 } });
    }

    SpellCastResult CheckFragments()
    {
        if (at_dh_shattered_souls_base::HasFragmentInRange(GetCaster(), SoulFragmentConsumeRange))
            return SPELL_CAST_OK;

        SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_REQUIRES_NEARBY_SOUL_FRAGMENT);
        return SPELL_FAILED_CUSTOM_ERROR;
    }

    void HandleOnCast()
    {
        Unit* caster = GetCaster();
        int32 consumed = at_dh_shattered_souls_base::ConsumeFragments(caster, GetEffectInfo(EFFECT_1).CalcValueAsInt(caster), SoulFragmentConsumeRange);
        _damageBonus = GetEffectInfo(EFFECT_0).CalcValue(caster) * consumed;

        if (Aura const* soulBarrier = caster->GetAura(SPELL_DH_SOUL_BARRIER_TALENT))
            if (soulBarrier->HasEffect(EFFECT_0) && soulBarrier->HasEffect(EFFECT_1))
                // Has the cooldown and global cooldown of the ability it once was
                caster->CastSpell(caster, SPELL_DH_SOUL_BARRIER_ABSORB, CastSpellExtraArgs(TRIGGERED_FULL_MASK)
                    .AddSpellMod(SPELLVALUE_BASE_POINT0, CalculatePct(SpellEffectValue(caster->GetMaxHealth()),
                        soulBarrier->GetEffect(EFFECT_0)->GetAmount() + soulBarrier->GetEffect(EFFECT_1)->GetAmount() * consumed)));

        VengeanceTalents::TriggerUntetheredRage(caster, consumed);
    }

    void HandleAfterCast() const
    {
        GetCaster()->m_Events.AddEventAtOffset([caster = GetCaster(), castId = GetSpell()->m_castId, damageBonus = _damageBonus]()
        {
            if (!caster->IsAlive())
                return;

            caster->CastSpell(caster, SPELL_DH_SPIRIT_BOMB_EXPLOSION, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .OriginalCastId = castId,
                .CustomArg = SoulCleaveArgs{ .DamageBonus = damageBonus, .PrimaryTarget = ObjectGuid::Empty }
            });
        }, 1s);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dh_spirit_bomb::CheckFragments);
        OnCast += SpellCastFn(spell_dh_spirit_bomb::HandleOnCast);
        AfterCast += SpellCastFn(spell_dh_spirit_bomb::HandleAfterCast);
    }

    SpellEffectValue _damageBonus = 0;
};

// 247455 - Spirit Bomb
class spell_dh_spirit_bomb_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (SoulCleaveArgs const* args = std::any_cast<SoulCleaveArgs>(&GetSpell()->m_customArg))
            AddPct(pctMod, args->DamageBonus);
    }

    // Annihilator's meteors land on the current target if it was hit, otherwise on the closest enemy
    void HandleMeteors(std::list<WorldObject*>& targets) const
    {
        if (targets.empty())
            return;

        Unit* caster = GetCaster();
        auto target = std::ranges::find(targets, caster->GetTarget(), [](WorldObject const* object) { return object->GetGUID(); });
        if (target == targets.end())
            target = std::ranges::min_element(targets, {}, [=](WorldObject const* object) { return object->GetExactDistSq(caster); });

        Unit* meteorTarget = (*target)->ToUnit();
        if (!meteorTarget)
            return;

        // Spirit Bomb only spends Voidfall when Meteoric Fall drops all meteors at once
        if (caster->HasAura(SPELL_DH_METEORIC_FALL_TALENT))
            Annihilator::SpendVoidfall(caster, meteorTarget);

        Annihilator::TryMeteorShower(caster, meteorTarget);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_spirit_bomb_damage::HandleDamage);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_spirit_bomb_damage::HandleMeteors, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 389958 - Frailty (attached to 204598 - Sigil of Flame, 228478 - Soul Cleave and 247455 - Spirit Bomb)
class spell_dh_frailty : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FRAILTY_DEBUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FRAILTY_TALENT);
    }

    void HandleAfterHit() const
    {
        if (Unit* target = GetHitUnit(); target && target->IsAlive())
            GetCaster()->CastSpell(target, SPELL_DH_FRAILTY_DEBUFF, CastSpellExtraArgsInit{
                .TriggerFlags = VengeanceTalents::TriggerFlags,
                .TriggeringSpell = GetSpell()
            });
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_frailty::HandleAfterHit);
    }
};

// 391123 - Frailty
class spell_dh_frailty_heal : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FRAILTY_HEAL });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (_healing < 1)
            return;

        GetTarget()->CastSpell(GetTarget(), SPELL_DH_FRAILTY_HEAL, CastSpellExtraArgs(VengeanceTalents::TriggerFlags)
            .SetTriggeringAura(aurEff)
            .AddSpellMod(SPELLVALUE_BASE_POINT0, _healing));
        _healing = 0;
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_frailty_heal::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    SpellEffectValue _healing = 0;

public:
    void AddHealing(SpellEffectValue healing) { _healing += healing; }
};

// 247456 - Frailty
class spell_dh_frailty_debuff : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_VOID_REAVER_TALENT, EFFECT_1 }, { SPELL_DH_VULNERABILITY_TALENT, EFFECT_0 } });
    }

    // Soulcrush is already part of the amount
    void CalcVoidReaver(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        Unit const* caster = GetCaster();
        if (!caster || !caster->HasAura(SPELL_DH_VOID_REAVER_TALENT))
            amount = 0;
    }

    void CalcVulnerability(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        amount = 0;
        if (Unit const* caster = GetCaster())
            if (AuraEffect const* vulnerability = caster->GetAuraEffect(SPELL_DH_VULNERABILITY_TALENT, EFFECT_0))
                amount = vulnerability->GetAmount() * (caster->HasAura(SPELL_DH_SOULCRUSH_TALENT) ? 2 : 1);
    }

    bool CheckProc(ProcEventInfo const& eventInfo) const
    {
        return eventInfo.GetDamageInfo() && eventInfo.GetActor() && eventInfo.GetActor()->GetGUID() == GetCasterGUID();
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        if (Aura const* heal = eventInfo.GetActor()->GetAura(SPELL_DH_FRAILTY_HEAL_PERIODIC))
            if (spell_dh_frailty_heal* script = heal->GetScript<spell_dh_frailty_heal>())
                script->AddHealing(CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), GetEffect(EFFECT_0)->GetAmount()));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_frailty_debuff::CalcVoidReaver, EFFECT_2, SPELL_AURA_MOD_IGNORE_TARGET_RESIST);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_frailty_debuff::CalcVulnerability, EFFECT_3, SPELL_AURA_MOD_SPELL_DAMAGE_FROM_CASTER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_frailty_debuff::CalcVulnerability, EFFECT_4, SPELL_AURA_MOD_MELEE_DAMAGE_FROM_CASTER);
        DoCheckProc += AuraCheckProcFn(spell_dh_frailty_debuff::CheckProc);
        OnProc += AuraProcFn(spell_dh_frailty_debuff::HandleProc);
    }
};

// 218612 - Feed the Demon
class spell_dh_feed_the_demon : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMON_SPIKES_TRIGGER })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    bool CheckFurySpent(ProcEventInfo const& eventInfo)
    {
        Spell const* procSpell = eventInfo.GetProcSpell();
        int32 requiredFury = GetEffect(EFFECT_0)->GetAmountAsInt();
        if (!procSpell || requiredFury <= 0)
            return false;

        _furySpent += std::max<int32>(procSpell->GetPowerTypeCostAmount(POWER_FURY).value_or(0), 0);
        return _furySpent >= requiredFury;
    }

    void HandleProc(ProcEventInfo const& /*eventInfo*/)
    {
        int32 requiredFury = GetEffect(EFFECT_0)->GetAmountAsInt();
        GetTarget()->GetSpellHistory()->ModifyCooldown(SPELL_DH_DEMON_SPIKES_TRIGGER,
            -Milliseconds(_furySpent / requiredFury * GetEffect(EFFECT_1)->GetAmountAsInt()));
        _furySpent %= requiredFury;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_feed_the_demon::CheckFurySpent);
        OnProc += AuraProcFn(spell_dh_feed_the_demon::HandleProc);
    }

    int32 _furySpent = 0;
};

// 227174 - Fallout, 336639 - Charred Flesh and 390808 - Volatile Flameblood (attached to 258921, 258922 - Immolation Aura)
class spell_dh_immolation_aura_vengeance_talents : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate()
            && ValidateSpellInfo({ SPELL_DH_FALLOUT_TALENT, SPELL_DH_VOLATILE_FLAMEBLOOD_ENERGIZE })
            && ValidateSpellEffect({ { SPELL_DH_CHARRED_FLESH_TALENT, EFFECT_0 }, { SPELL_DH_VOLATILE_FLAMEBLOOD_TALENT, EFFECT_0 } });
    }

    bool Load() override
    {
        return IsVengeanceDemonHunter(GetCaster());
    }

    // Only the initial damage. The chance with more than one target isn't in the spell data, it is SimulationCraft's estimate
    void HandleFallout() const
    {
        static constexpr int32 ChancePerTarget = 60;

        ImmolationAuras::Slot const* slot = ImmolationAuras::FindByDamage(GetSpellInfo()->Id);
        if (!slot || slot->InitialDamage != GetSpellInfo()->Id || !GetCaster()->HasAura(SPELL_DH_FALLOUT_TALENT))
            return;

        if (GetUnitTargetCountForEffect(EFFECT_0) == 1 || roll_chance(ChancePerTarget))
            spell_dh_shattered_souls_base_lesser::CreateFragments(GetHitUnit(), GetCaster(), 1);
    }

    static void ExtendAura(Aura* aura, int32 duration)
    {
        if (!aura)
            return;

        aura->SetMaxDuration(aura->GetMaxDuration() + duration);
        aura->SetDuration(aura->GetDuration() + duration);
    }

    void HandleCharredFlesh()
    {
        Unit* caster = GetCaster();
        AuraEffect const* charredFlesh = caster->GetAuraEffect(SPELL_DH_CHARRED_FLESH_TALENT, EFFECT_0);
        if (!charredFlesh)
            return;

        static constexpr std::array<uint32, 2> FieryBrands = { SPELL_DH_FIERY_BRAND_DEBUFF_RANK_1, SPELL_DH_FIERY_BRAND_DEBUFF_RANK_2 };
        int32 duration = charredFlesh->GetAmountAsInt();

        // One cast extends the effects on every target it hits
        if (!_extendsAuras)
            _extendsAuras = VengeanceTalents::TryStartInternalCooldown(caster, SPELL_DH_CHARRED_FLESH_TALENT);
        if (!*_extendsAuras)
            return;

        for (uint32 fieryBrand : FieryBrands)
        {
            Aura* debuff = GetHitUnit()->GetAura(fieryBrand, caster->GetGUID());
            if (!debuff)
                continue;

            ExtendAura(debuff, duration);

            // The damage reduction lasts as long as the brand
            if (!_extendedFieryBrandSelf)
            {
                _extendedFieryBrandSelf = true;
                ExtendAura(caster->GetAura(fieryBrand, caster->GetGUID()), duration);
            }
        }

        ExtendAura(GetHitUnit()->GetAura(SPELL_DH_SIGIL_OF_FLAME_AOE, caster->GetGUID()), duration);
    }

    void HandleVolatileFlameblood() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* volatileFlameblood = caster->GetAuraEffect(SPELL_DH_VOLATILE_FLAMEBLOOD_TALENT, EFFECT_0);
        if (!volatileFlameblood || !IsHitCrit() || !VengeanceTalents::TryStartInternalCooldown(caster, SPELL_DH_VOLATILE_FLAMEBLOOD_TALENT))
            return;

        // $m1-$M1, the same spread as every other effect of the spell
        SpellEffectValue fury = volatileFlameblood->GetSpellEffectInfo().CalcValue(caster);
        caster->CastSpell(caster, SPELL_DH_VOLATILE_FLAMEBLOOD_ENERGIZE, CastSpellExtraArgs(VengeanceTalents::TriggerFlags)
            .SetTriggeringSpell(GetSpell())
            .AddSpellMod(SPELLVALUE_BASE_POINT0, fury));
    }

    void HandleAfterHit()
    {
        if (!GetHitUnit() || GetHitDamage() <= 0)
            return;

        HandleFallout();
        HandleCharredFlesh();
        HandleVolatileFlameblood();
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_immolation_aura_vengeance_talents::HandleAfterHit);
    }

    Optional<bool> _extendsAuras;
    bool _extendedFieryBrandSelf = false;
};

// 207739 - Burning Alive (attached to 207744 and 207771 - Fiery Brand)
class spell_dh_burning_alive : public AuraScript
{
    static constexpr float SpreadRange = 8.0f;

    // This effect has no spell to trigger, it is only the timer of Burning Alive
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* caster = GetCaster();
        if (_isSpread || !caster || !caster->HasAura(SPELL_DH_BURNING_ALIVE))
            return;

        std::vector<Unit*> targets;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(GetTarget(), caster, SpreadRange);
        Trinity::UnitListSearcher searcher(GetTarget(), targets, check);
        Cell::VisitAllObjects(GetTarget(), searcher, SpreadRange);
        std::erase_if(targets, [&](Unit* target)
        {
            return !VengeanceTalents::IsHostileTarget(caster, target) || target->HasAura(GetId(), caster->GetGUID()) || !caster->IsWithinLOSInMap(target)
                || target->IsCritter() || target->HasBreakableByDamageCrowdControlAura();
        });

        if (targets.empty())
            return;

        Unit* target = Trinity::Containers::SelectRandomContainerElement(targets);
        caster->CastSpell(target, GetId(), VengeanceTalents::TriggerFlags);

        // Only the brand applied by casting Fiery Brand spreads
        if (Aura const* spread = target->GetAura(GetId(), caster->GetGUID()))
            if (spell_dh_burning_alive* script = spread->GetScript<spell_dh_burning_alive>())
                script->_isSpread = true;
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_burning_alive::HandlePeriodic, EFFECT_ALL, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    bool _isSpread = false;
};

// 343014 - Revel in Pain
class spell_dh_revel_in_pain : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_REVEL_IN_PAIN_ABSORB })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetDamageInfo() && eventInfo.GetDamageInfo()->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE;
    }

    void HandleProc(ProcEventInfo const& eventInfo) const
    {
        Unit* target = GetTarget();

        // The shield is stored in tenths of a percent
        SpellEffectValue shield = CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), GetEffect(EFFECT_0)->GetAmount() / 10);
        SpellEffectValue maxShield = CalculatePct(SpellEffectValue(target->GetMaxHealth()), GetEffect(EFFECT_1)->GetAmount());

        // Fiery Brand also applies its damage reduction to the caster
        if (target->HasAura(SPELL_DH_FIERY_BRAND_DEBUFF_RANK_1, target->GetGUID()) || target->HasAura(SPELL_DH_FIERY_BRAND_DEBUFF_RANK_2, target->GetGUID()))
        {
            shield *= 2;
            maxShield *= 2;
        }
        else if (AuraEffect const* absorb = target->GetAuraEffect(SPELL_DH_REVEL_IN_PAIN_ABSORB, EFFECT_0, target->GetGUID()))
            maxShield = std::max(maxShield, absorb->GetAmount()); // keep what was gained during Fiery Brand

        VengeanceTalents::AddAbsorb(target, SPELL_DH_REVEL_IN_PAIN_ABSORB, shield, maxShield);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_revel_in_pain::CheckProc);
        OnProc += AuraProcFn(spell_dh_revel_in_pain::HandleProc);
    }
};

// 326853 - Ruinous Bulwark (attached to 212106 and 333120 - Fel Devastation)
class spell_dh_ruinous_bulwark : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RUINOUS_BULWARK_ABSORB })
            && ValidateSpellEffect({ { SPELL_DH_RUINOUS_BULWARK_TALENT, EFFECT_1 } });
    }

    void HandleHit()
    {
        // Overhealing counts too, but it is already removed from the amount in AfterHit
        _heal = GetHitHeal();
        if (_heal > 0 && IsHitCrit())
            _heal = Unit::SpellCriticalHealingBonus(GetCaster(), GetSpellInfo(), _heal, nullptr);
    }

    void HandleAfterHit() const
    {
        // Effect 1 is not an aura
        if (_heal > 0 && GetCaster()->HasAura(SPELL_DH_RUINOUS_BULWARK_TALENT))
            VengeanceTalents::AddAbsorb(GetCaster(), SPELL_DH_RUINOUS_BULWARK_ABSORB, CalculatePct(SpellEffectValue(_heal),
                sSpellMgr->AssertSpellInfo(SPELL_DH_RUINOUS_BULWARK_TALENT, DIFFICULTY_NONE)->GetEffect(EFFECT_1).CalcValue(GetCaster())));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_dh_ruinous_bulwark::HandleHit);
        AfterHit += SpellHitFn(spell_dh_ruinous_bulwark::HandleAfterHit);
    }

    int32 _heal = 0;
};

// 389724 - Felfire Fist and 1253676 - Doomsayer (attached to 189110 - Infernal Strike)
class spell_dh_infernal_strike_talents : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_SIGIL_OF_FLAME, SPELL_DH_VOIDFALL_METEOR_VENGEANCE_AREA })
            && ValidateSpellEffect({ { SPELL_DH_DOOMSAYER_TALENT, EFFECT_2 } });
    }

    static bool TryConsume(Unit* caster, uint32 talentId)
    {
        Aura const* talent = caster->GetAura(talentId);
        spell_dh_combat_opener* script = talent ? talent->GetScript<spell_dh_combat_opener>() : nullptr;
        return script && script->TryConsume(caster);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        WorldLocation const* dest = GetExplTargetDest();
        if (!dest)
            return;

        // The meteors fall where the leap ends, like the sigil they don't need an enemy there
        if (AuraEffect const* doomsayer = caster->GetAuraEffect(SPELL_DH_DOOMSAYER_TALENT, EFFECT_2))
            if (TryConsume(caster, SPELL_DH_DOOMSAYER_TALENT))
                for (int32 i = 0; i < doomsayer->GetAmountAsInt(); ++i)
                    caster->CastSpell(dest->GetPosition(), SPELL_DH_VOIDFALL_METEOR_VENGEANCE_AREA, CastSpellExtraArgsInit{
                        .TriggerFlags = DevourerSouls::TriggerFlags,
                        .TriggeringSpell = GetSpell()
                    });

        if (TryConsume(caster, SPELL_DH_FELFIRE_FIST_TALENT))
            caster->CastSpell(dest->GetPosition(), SPELL_DH_SIGIL_OF_FLAME, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_FULL_MASK,
                .TriggeringSpell = GetSpell()
            });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_infernal_strike_talents::HandleAfterCast);
    }
};

// 187827 - Metamorphosis
class spell_dh_metamorphosis_vengeance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_UNTETHERED_RAGE_BUFF })
            && ValidateSpellEffect({ { SPELL_DH_UNTETHERED_RAGE_TALENT, EFFECT_0 } });
    }

    void OnPrecast() override
    {
        // Casts triggered by other abilities don't use Untethered Rage up
        _untethered = !GetSpell()->IsTriggered() && GetCaster()->HasAura(SPELL_DH_UNTETHERED_RAGE_BUFF);
        if (Aura const* metamorphosis = GetCaster()->GetAura(GetSpellInfo()->Id))
            _previousDuration = std::max(metamorphosis->GetDuration(), 0);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (_untethered)
        {
            caster->RemoveAurasDueToSpell(SPELL_DH_UNTETHERED_RAGE_BUFF);

            Aura* metamorphosis = caster->GetAura(GetSpellInfo()->Id);
            AuraEffect const* untetheredRage = caster->GetAuraEffect(SPELL_DH_UNTETHERED_RAGE_TALENT, EFFECT_0);
            if (metamorphosis && untetheredRage)
            {
                int32 duration = _previousDuration + untetheredRage->GetAmountAsInt() * IN_MILLISECONDS;
                metamorphosis->SetMaxDuration(duration);
                metamorphosis->SetDuration(duration);
            }
        }

        Annihilator::HandleEnterVoidMetamorphosis(caster);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_metamorphosis_vengeance::HandleAfterCast);
    }

    bool _untethered = false;
    int32 _previousDuration = 0;
};

// 187827 - Metamorphosis
class spell_dh_vengeful_beast : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_VENGEFUL_BEAST_TALENT });
    }

    void CalcAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool const& /*canBeRecalculated*/) const
    {
        if (!GetUnitOwner()->HasAura(SPELL_DH_VENGEFUL_BEAST_TALENT))
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_vengeful_beast::CalcAmount, EFFECT_13, SPELL_AURA_ADD_PCT_MODIFIER);
    }
};

// 1253377 - Meteoric Rise (attached to 212084 - Fel Devastation)
class spell_dh_meteoric_rise_vengeance : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return spell_dh_shattered_souls_base_lesser::Validate()
            && ValidateSpellEffect({ { SPELL_DH_METEORIC_RISE_TALENT, EFFECT_3 } });
    }

    bool Load() override
    {
        return GetUnitOwner()->HasAura(SPELL_DH_METEORIC_RISE_TALENT);
    }

    // Spread evenly over the channel
    void HandlePeriodic(AuraEffect const* aurEff) const
    {
        AuraEffect const* meteoricRise = GetTarget()->GetAuraEffect(SPELL_DH_METEORIC_RISE_TALENT, EFFECT_3);
        uint32 totalTicks = aurEff->GetTotalTicks();
        uint32 tick = aurEff->GetTickNumber();
        if (!meteoricRise || !totalTicks || !tick)
            return;

        uint32 fragments = meteoricRise->GetAmountAsInt();
        spell_dh_shattered_souls_base_lesser::CreateFragments(GetTarget(), GetTarget(),
            int32(tick * fragments / totalTicks) - int32((tick - 1) * fragments / totalTicks));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dh_meteoric_rise_vengeance::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

/*
 * Aldrachi Reaver hero talents (Havoc and Vengeance)
 * Reaver's Glaive enhances the next Chaos Strike / Fracture (Rending Strike) and the next Blade Dance / Soul Cleave (Glaive Flurry)
 */
enum DemonHunterAldrachiReaverSpells
{
    SPELL_DH_ART_OF_THE_GLAIVE_TALENT              = 442290,
    SPELL_DH_ART_OF_THE_GLAIVE_STACKS              = 444661,
    SPELL_DH_ART_OF_THE_GLAIVE_SLASHES             = 444810,
    SPELL_DH_ALDRACHI_TACTICS_TALENT               = 442683,
    SPELL_DH_BLADECRAFT_TALENT                     = 1272153,
    SPELL_DH_BROKEN_SPIRIT_TALENT                  = 1272143,
    SPELL_DH_FURY_OF_THE_ALDRACHI_TALENT           = 442718,
    SPELL_DH_GLAIVE_FLURRY                         = 442435,
    SPELL_DH_INCORRUPTIBLE_SPIRIT_ABSORB           = 442788,
    SPELL_DH_PREEMPTIVE_STRIKE_DAMAGE              = 444979,
    SPELL_DH_PREEMPTIVE_STRIKE_TALENT              = 444997,
    SPELL_DH_REAVERS_GLAIVE_ENABLER_HAVOC          = 444686,
    SPELL_DH_REAVERS_GLAIVE_ENABLER_VENGEANCE      = 444764,
    SPELL_DH_REAVERS_MARK_DEBUFF                   = 442624,
    SPELL_DH_REAVERS_MARK_TALENT                   = 442679,
    SPELL_DH_RENDING_STRIKE                        = 442442,
    SPELL_DH_THRILL_OF_THE_FIGHT_DAMAGE            = 442695,
    SPELL_DH_THRILL_OF_THE_FIGHT_HASTE             = 442688,
    SPELL_DH_THRILL_OF_THE_FIGHT_TALENT            = 442686,
    SPELL_DH_WARBLADES_HUNGER_BUFF                 = 442503,
    SPELL_DH_WARBLADES_HUNGER_DAMAGE               = 442507,
    SPELL_DH_WARBLADES_HUNGER_TALENT               = 442502,
    SPELL_DH_WOUNDED_QUARRY_DAMAGE                 = 442808
};

// 442290 - Art of the Glaive
// Remembers which casts were enhanced, their damage spells look the bonus up by cast id
class spell_dh_art_of_the_glaive : public AuraScript
{
public:
    void SetEnhancedCast(uint32 enhancement, ObjectGuid const& castId, SpellEffectValue damageBonus)
    {
        _enhancedCasts[enhancement == SPELL_DH_RENDING_STRIKE ? 0 : 1] = { castId, damageBonus };
    }

    SpellEffectValue GetDamageBonus(ObjectGuid const& castId) const
    {
        for (auto const& [enhancedCastId, damageBonus] : _enhancedCasts)
            if (!castId.IsEmpty() && enhancedCastId == castId)
                return damageBonus;
        return 0;
    }

private:
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellEffect({ { spellInfo->Id, EFFECT_3 } });
    }

    void Register() override
    {
    }

    std::array<std::pair<ObjectGuid, SpellEffectValue>, 2> _enhancedCasts;
};

namespace AldrachiReaver
{
    TriggerCastFlags constexpr TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;

    bool IsVengeance(Unit const* unit)
    {
        Player const* player = unit->ToPlayer();
        return player && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterVengeance;
    }

    uint32 GetReaversGlaiveEnabler(Unit const* unit)
    {
        return IsVengeance(unit) ? SPELL_DH_REAVERS_GLAIVE_ENABLER_VENGEANCE : SPELL_DH_REAVERS_GLAIVE_ENABLER_HAVOC;
    }

    // Rolls the enhancement given by Reaver's Glaive into this cast. Returns nothing if there was none,
    // otherwise whether this is the second enhanced ability of the pattern
    Optional<bool> ConsumeEnhancement(Unit* caster, uint32 enhancement, uint32 otherEnhancement, ObjectGuid const& castId)
    {
        if (!caster->HasAura(enhancement))
            return {};

        caster->RemoveAurasDueToSpell(enhancement);
        bool isSecond = !caster->HasAura(otherEnhancement);

        if (Aura* talent = caster->GetAura(SPELL_DH_ART_OF_THE_GLAIVE_TALENT))
            if (AuraEffect const* bonus = talent->GetEffect(isSecond ? EFFECT_3 : EFFECT_2))
                if (spell_dh_art_of_the_glaive* script = talent->GetScript<spell_dh_art_of_the_glaive>())
                    script->SetEnhancedCast(enhancement, castId, bonus->GetAmount());

        return isSecond;
    }

    void HandlePatternFinished(Unit* caster, Unit* target)
    {
        if (caster->HasAura(SPELL_DH_THRILL_OF_THE_FIGHT_TALENT))
        {
            caster->CastSpell(caster, SPELL_DH_THRILL_OF_THE_FIGHT_DAMAGE, TriggerFlags);
            caster->CastSpell(caster, SPELL_DH_THRILL_OF_THE_FIGHT_HASTE, TriggerFlags);
        }

        if (AuraEffect const* aldrachiTactics = caster->GetAuraEffect(SPELL_DH_ALDRACHI_TACTICS_TALENT, EFFECT_0))
            spell_dh_shattered_souls_base_lesser::CreateFragments(target, caster, aldrachiTactics->GetAmountAsInt());
    }

    // Blade Dance has no explicit target
    Unit* GetFragmentSource(Unit* caster, Unit* explicitTarget)
    {
        if (explicitTarget && explicitTarget != caster)
            return explicitTarget;
        if (Unit* victim = caster->GetVictim())
            return victim;
        return caster;
    }
}

// 444661 - Art of the Glaive
class spell_dh_art_of_the_glaive_stacks : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_ART_OF_THE_GLAIVE_TALENT, EFFECT_1 } })
            && ValidateSpellInfo({ SPELL_DH_REAVERS_GLAIVE_ENABLER_HAVOC, SPELL_DH_REAVERS_GLAIVE_ENABLER_VENGEANCE });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        // Delayed because stacks can't be changed while they are being applied
        GetTarget()->m_Events.AddEventAtOffset([target = GetTarget()]()
        {
            Aura* stacks = target->GetAura(SPELL_DH_ART_OF_THE_GLAIVE_STACKS);
            AuraEffect const* required = target->GetAuraEffect(SPELL_DH_ART_OF_THE_GLAIVE_TALENT, AldrachiReaver::IsVengeance(target) ? EFFECT_1 : EFFECT_0);
            uint32 enabler = AldrachiReaver::GetReaversGlaiveEnabler(target);
            if (!stacks || !required || stacks->GetStackAmount() < required->GetAmountAsInt() || target->HasAura(enabler))
                return;

            target->CastSpell(target, enabler, AldrachiReaver::TriggerFlags);
            stacks->ModStackAmount(-required->GetAmountAsInt());
        }, 0ms);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_art_of_the_glaive_stacks::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 370965 - The Hunt
// 390163 - Sigil of Spite
class spell_dh_art_of_the_glaive_enabler : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ART_OF_THE_GLAIVE_TALENT, SPELL_DH_REAVERS_GLAIVE_ENABLER_HAVOC, SPELL_DH_REAVERS_GLAIVE_ENABLER_VENGEANCE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_ART_OF_THE_GLAIVE_TALENT);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), AldrachiReaver::GetReaversGlaiveEnabler(GetCaster()), CastSpellExtraArgsInit{
            .TriggerFlags = AldrachiReaver::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_art_of_the_glaive_enabler::HandleAfterCast);
    }
};

// 442294 - Reaver's Glaive (Havoc)
// 1283344 - Reaver's Glaive (Vengeance)
class spell_dh_reavers_glaive : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_GLAIVE_FLURRY, SPELL_DH_RENDING_STRIKE });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        caster->RemoveAurasDueToSpell(SPELL_DH_REAVERS_GLAIVE_ENABLER_HAVOC);
        caster->RemoveAurasDueToSpell(SPELL_DH_REAVERS_GLAIVE_ENABLER_VENGEANCE);
        // Damage is already calculated at this point
        caster->RemoveAurasDueToSpell(SPELL_DH_THRILL_OF_THE_FIGHT_DAMAGE);

        for (uint32 enhancement : { SPELL_DH_GLAIVE_FLURRY, SPELL_DH_RENDING_STRIKE })
            caster->CastSpell(caster, enhancement, CastSpellExtraArgsInit{
                .TriggerFlags = AldrachiReaver::TriggerFlags,
                .TriggeringSpell = GetSpell()
            });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_reavers_glaive::HandleAfterCast);
    }
};

// 442442 - Rending Strike (attached to 162794 - Chaos Strike, 201427 - Annihilation, 263642 - Fracture and 203782 - Shear)
class spell_dh_rending_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RENDING_STRIKE, SPELL_DH_GLAIVE_FLURRY, SPELL_DH_REAVERS_MARK_DEBUFF })
            && ValidateSpellEffect({ { SPELL_DH_REAVERS_MARK_TALENT, EFFECT_1 } });
    }

    void HandleOnCast()
    {
        _isSecond = AldrachiReaver::ConsumeEnhancement(GetCaster(), SPELL_DH_RENDING_STRIKE, SPELL_DH_GLAIVE_FLURRY, GetSpell()->m_castId);
    }

    void HandleHit() const
    {
        Unit* target = GetHitUnit();
        if (!_isSecond || target != GetExplTargetUnit())
            return;

        AuraEffect const* reaversMark = GetCaster()->GetAuraEffect(SPELL_DH_REAVERS_MARK_TALENT, EFFECT_1);
        if (!reaversMark)
            return;

        int32 stacks = 1 + (*_isSecond ? reaversMark->GetAmountAsInt() : 0);
        for (int32 i = 0; i < stacks; ++i)
            GetCaster()->CastSpell(target, SPELL_DH_REAVERS_MARK_DEBUFF, CastSpellExtraArgsInit{
                .TriggerFlags = AldrachiReaver::TriggerFlags,
                .TriggeringSpell = GetSpell()
            });
    }

    void HandleAfterCast() const
    {
        if (_isSecond.value_or(false))
            AldrachiReaver::HandlePatternFinished(GetCaster(), AldrachiReaver::GetFragmentSource(GetCaster(), GetExplTargetUnit()));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_dh_rending_strike::HandleOnCast);
        OnHit += SpellHitFn(spell_dh_rending_strike::HandleHit);
        AfterCast += SpellCastFn(spell_dh_rending_strike::HandleAfterCast);
    }

    Optional<bool> _isSecond;
};

// 442435 - Glaive Flurry (attached to 188499 - Blade Dance, 210152 - Death Sweep and 228477 - Soul Cleave)
class spell_dh_glaive_flurry : public SpellScript
{
    static constexpr int32 SlashesPerCast = 3;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RENDING_STRIKE, SPELL_DH_GLAIVE_FLURRY, SPELL_DH_ART_OF_THE_GLAIVE_SLASHES })
            && ValidateSpellEffect({ { SPELL_DH_FURY_OF_THE_ALDRACHI_TALENT, EFFECT_1 }, { SPELL_DH_BLADECRAFT_TALENT, EFFECT_0 } });
    }

    void HandleOnCast()
    {
        _isSecond = AldrachiReaver::ConsumeEnhancement(GetCaster(), SPELL_DH_GLAIVE_FLURRY, SPELL_DH_RENDING_STRIKE, GetSpell()->m_castId);
    }

    void HandleAfterCast() const
    {
        if (!_isSecond)
            return;

        Unit* caster = GetCaster();
        if (Aura const* furyOfTheAldrachi = caster->GetAura(SPELL_DH_FURY_OF_THE_ALDRACHI_TALENT))
        {
            AuraEffect const* secondBonus = furyOfTheAldrachi->GetEffect(EFFECT_0);
            AuraEffect const* slashCount = furyOfTheAldrachi->GetEffect(EFFECT_1);
            int32 slashes = slashCount ? slashCount->GetAmountAsInt() : 0;
            if (*_isSecond)
            {
                if (secondBonus)
                    AddPct(slashes, secondBonus->GetAmount());
                if (AuraEffect const* bladecraft = caster->GetAuraEffect(SPELL_DH_BLADECRAFT_TALENT, EFFECT_0))
                    slashes += bladecraft->GetAmountAsInt();
            }

            // 444810 always makes 3 slashes
            for (int32 i = 0; i < slashes / SlashesPerCast; ++i)
                caster->m_Events.AddEventAtOffset([caster]()
                {
                    caster->CastSpell(caster, SPELL_DH_ART_OF_THE_GLAIVE_SLASHES, AldrachiReaver::TriggerFlags);
                }, 300ms * i);
        }

        if (*_isSecond)
            AldrachiReaver::HandlePatternFinished(caster, AldrachiReaver::GetFragmentSource(caster, GetExplTargetUnit()));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_dh_glaive_flurry::HandleOnCast);
        AfterCast += SpellCastFn(spell_dh_glaive_flurry::HandleAfterCast);
    }

    Optional<bool> _isSecond;
};

// 442290 - Art of the Glaive (attached to 199547, 222031 - Chaos Strike, 201428, 227518 - Annihilation, 199552, 200685 - Blade Dance,
// 210153, 210155 - Death Sweep, 225919, 225921 - Fracture, 203782 - Shear and 228478 - Soul Cleave)
class spell_dh_art_of_the_glaive_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        Aura const* talent = GetCaster()->GetAura(SPELL_DH_ART_OF_THE_GLAIVE_TALENT);
        if (!talent)
            return;

        if (spell_dh_art_of_the_glaive const* script = talent->GetScript<spell_dh_art_of_the_glaive>())
        {
            // Shear deals its damage itself, the others through triggered spells
            ObjectGuid const& castId = GetSpell()->m_originalCastId.IsEmpty() ? GetSpell()->m_castId : GetSpell()->m_originalCastId;
            AddPct(pctMod, script->GetDamageBonus(castId));
        }
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_art_of_the_glaive_damage::HandleDamage);
    }
};

// 442502 - Warblade's Hunger (attached to 162794 - Chaos Strike, 201427 - Annihilation, 263642 - Fracture and 203782 - Shear)
class spell_dh_warblades_hunger : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_WARBLADES_HUNGER_BUFF, SPELL_DH_WARBLADES_HUNGER_DAMAGE });
    }

    void HandleHit() const
    {
        Unit* target = GetHitUnit();
        if (target != GetExplTargetUnit() || !GetCaster()->HasAura(SPELL_DH_WARBLADES_HUNGER_BUFF))
            return;

        // Damage is increased by the stacks of the buff
        GetCaster()->CastSpell(target, SPELL_DH_WARBLADES_HUNGER_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = AldrachiReaver::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
        GetCaster()->RemoveAurasDueToSpell(SPELL_DH_WARBLADES_HUNGER_BUFF);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_dh_warblades_hunger::HandleHit);
    }
};

// 442502 - Warblade's Hunger (attached to 232893 - Felblade)
class spell_dh_warblades_hunger_felblade : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_WARBLADES_HUNGER_TALENT, EFFECT_1 } });
    }

    bool Load() override
    {
        Player const* player = GetCaster()->ToPlayer();
        return player && player->GetPrimarySpecialization() == ChrSpecialization::DemonHunterHavoc && player->HasAura(SPELL_DH_WARBLADES_HUNGER_TALENT);
    }

    void HandleAfterCast() const
    {
        if (AuraEffect const* maxFragments = GetCaster()->GetAuraEffect(SPELL_DH_WARBLADES_HUNGER_TALENT, EFFECT_1))
            at_dh_shattered_souls_base::ConsumeFragments(GetCaster(), maxFragments->GetAmountAsInt(), SoulFragmentConsumeRange);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_warblades_hunger_felblade::HandleAfterCast);
    }
};

// 1272143 - Broken Spirit (attached to 162794 - Chaos Strike, 201427 - Annihilation, 188499 - Blade Dance, 210152 - Death Sweep and 228477 - Soul Cleave)
class spell_dh_broken_spirit : public SpellScript
{
public:
    explicit spell_dh_broken_spirit(SpellEffIndex chanceEffect) : _chanceEffect(chanceEffect) { }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BROKEN_SPIRIT_TALENT, _chanceEffect } })
            && spell_dh_shattered_souls_base_lesser::Validate();
    }

    void HandleAfterCast() const
    {
        AuraEffect const* chance = GetCaster()->GetAuraEffect(SPELL_DH_BROKEN_SPIRIT_TALENT, _chanceEffect);
        if (chance && roll_chance(chance->GetAmount()))
            spell_dh_shattered_souls_base_lesser::CreateFragments(AldrachiReaver::GetFragmentSource(GetCaster(), GetExplTargetUnit()), GetCaster(), 1);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_broken_spirit::HandleAfterCast);
    }

    SpellEffIndex _chanceEffect;
};

// 1272143 - Broken Spirit (attached to 370966 - The Hunt)
class spell_dh_broken_spirit_the_hunt : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BROKEN_SPIRIT_TALENT, EFFECT_1 } })
            && spell_dh_shattered_souls_base_lesser::Validate();
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        if (AuraEffect const* fragments = GetCaster()->GetAuraEffect(SPELL_DH_BROKEN_SPIRIT_TALENT, EFFECT_1))
            spell_dh_shattered_souls_base_lesser::CreateFragments(GetHitUnit(), GetCaster(), fragments->GetAmountAsInt());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_broken_spirit_the_hunt::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 442736 - Incorruptible Spirit
class spell_dh_incorruptible_spirit : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_INCORRUPTIBLE_SPIRIT_ABSORB, EFFECT_0 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        return eventInfo.GetHealInfo() && eventInfo.GetHealInfo()->GetHeal() > 0;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* target = GetTarget();
        SpellEffectValue amount = CalculatePct(SpellEffectValue(eventInfo.GetHealInfo()->GetHeal()), aurEff->GetAmount());

        // Add what is left of the previous shield
        if (AuraEffect const* absorb = target->GetAuraEffect(SPELL_DH_INCORRUPTIBLE_SPIRIT_ABSORB, EFFECT_0))
            amount += absorb->GetAmount();

        target->CastSpell(target, SPELL_DH_INCORRUPTIBLE_SPIRIT_ABSORB, CastSpellExtraArgsInit{
            .TriggerFlags = AldrachiReaver::TriggerFlags,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_incorruptible_spirit::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_incorruptible_spirit::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 444997 - Preemptive Strike (attached to 337819, 346665 - Throw Glaive and 442294, 1283344 - Reaver's Glaive)
class spell_dh_preemptive_strike : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_PREEMPTIVE_STRIKE_TALENT, SPELL_DH_PREEMPTIVE_STRIKE_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_PREEMPTIVE_STRIKE_TALENT);
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        // Only around the initial target, not where the glaive bounces to
        if (GetHitUnit() != GetExplTargetUnit())
            return;

        GetCaster()->CastSpell(GetHitUnit(), SPELL_DH_PREEMPTIVE_STRIKE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = AldrachiReaver::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_preemptive_strike::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 444979 - Preemptive Strike
class spell_dh_preemptive_strike_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove(GetExplTargetUnit());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dh_preemptive_strike_damage::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 442806 - Wounded Quarry
class spell_dh_wounded_quarry : public AuraScript
{
    // Not in spell data, values from SimulationCraft
    static constexpr int32 ShatterChanceHavoc = 10;
    static constexpr int32 ShatterChanceVengeance = 30;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_WOUNDED_QUARRY_DAMAGE, SPELL_DH_REAVERS_MARK_DEBUFF })
            && spell_dh_shattered_souls_base_lesser::Validate();
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        return damageInfo && damageInfo->GetDamage() > 0 && damageInfo->GetSchoolMask() == SPELL_SCHOOL_MASK_NORMAL;
    }

    static Unit* FindMarkedTarget(Unit* caster)
    {
        for (Aura* aura : caster->GetSingleCastAuras())
            if (aura->GetId() == SPELL_DH_REAVERS_MARK_DEBUFF)
                return aura->GetUnitOwner();
        return nullptr;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        Unit* caster = GetTarget();
        Unit* marked = FindMarkedTarget(caster);
        if (!marked || !marked->IsAlive())
        {
            _storedDamage = 0;
            return;
        }

        _storedDamage += CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount());

        // Damage is dealt at most once per second
        TimePoint now = GameTime::Now();
        if (now < _nextTrigger)
            return;

        _nextTrigger = now + 1s;
        SpellEffectValue damage = _storedDamage;
        _storedDamage = 0;

        // Ignores all caster modifiers except mastery (Havoc only)
        if (AuraEffect const* demonicPresence = caster->GetAuraEffect(SPELL_DH_HAVOC_MASTERY, EFFECT_0))
            AddPct(damage, demonicPresence->GetAmount());

        caster->CastSpell(marked, SPELL_DH_WOUNDED_QUARRY_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = AldrachiReaver::TriggerFlags,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
        });

        if (roll_chance(AldrachiReaver::IsVengeance(caster) ? ShatterChanceVengeance : ShatterChanceHavoc))
            spell_dh_shattered_souls_base_lesser::CreateFragments(marked, caster, 1);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_wounded_quarry::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_wounded_quarry::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

    SpellEffectValue _storedDamage = 0;
    TimePoint _nextTrigger;
};

/*
 * Havoc talents
 * Values and timings not found in spell data follow SimulationCraft
 */
enum DemonHunterHavocTalentSpells
{
    SPELL_DH_BLIND_FURY_TALENT                     = 203550,
    SPELL_DH_CHAOTIC_DISPOSITION_DAMAGE            = 428493,
    SPELL_DH_ESSENCE_BREAK_EXTRA_DAMAGE            = 1245759,
    SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF         = 1271092,
    SPELL_DH_ETERNAL_HUNT_TALENT_1                 = 1270898,
    SPELL_DH_ETERNAL_HUNT_TALENT_3                 = 1270901,
    SPELL_DH_EXERGY_BUFF                           = 208628,
    SPELL_DH_EXERGY_TALENT                         = 206476,
    SPELL_DH_FURIOUS_THROWS_DAMAGE                 = 393035,
    SPELL_DH_GLAIVE_TEMPEST_AREATRIGGER            = 342817,
    SPELL_DH_GLAIVE_TEMPEST_TALENT                 = 1244557,
    SPELL_DH_GROWING_INFERNO_TALENT                = 390158,
    SPELL_DH_IMMOLATION_AURA_INITIAL_DAMAGE        = 258921,
    SPELL_DH_IMMOLATION_AURA_RANK_2                = 320364,
    SPELL_DH_INERTIA_BUFF                          = 427641,
    SPELL_DH_INERTIA_TALENT                        = 427640,
    SPELL_DH_INERTIA_TRIGGER                       = 1215159,
    SPELL_DH_INITIATIVE_BUFF                       = 391215,
    SPELL_DH_INITIATIVE_TALENT                     = 388108,
    SPELL_DH_ISOLATED_PREY_TALENT                  = 388113,
    SPELL_DH_RAGEFIRE_DAMAGE                       = 390197,
    SPELL_DH_RAGEFIRE_TALENT                       = 388107,
    SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT           = 389977,
    SPELL_DH_SCREAMING_BRUTALITY_TALENT            = 1220506,
    SPELL_DH_SOULSCAR_DOT                          = 390181,
    SPELL_DH_SOULSCAR_TALENT                       = 388106,
    SPELL_DH_THE_HUNT_CHARGE_DAMAGE                = 370966,
    SPELL_DH_THROW_GLAIVE_DAMAGE                   = 337819,
    SPELL_DH_UNBOUND_CHAOS_BUFF                    = 347462,
    SPELL_DH_UNBOUND_CHAOS_TALENT                  = 347461
};

namespace HavocTalents
{
    TriggerCastFlags constexpr TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR;

    // Marks the extra Chaos Strike of Relentless Onslaught
    struct RelentlessOnslaughtArgs { };

    // Marks glaives thrown by Screaming Brutality
    struct ThrowGlaiveArgs
    {
        SpellEffectValue DamagePct = 100;
    };

    void CastDelayed(Unit* caster, Unit const* target, uint32 spellId, Milliseconds delay, std::any customArg = {})
    {
        caster->m_Events.AddEventAtOffset([caster, targetGuid = target->GetGUID(), spellId, customArg = std::move(customArg)]
        {
            if (Unit* target = ObjectAccessor::GetUnit(*caster, targetGuid); target && target->IsAlive())
                caster->CastSpell(target, spellId, CastSpellExtraArgsInit{ .TriggerFlags = TriggerFlags, .CustomArg = customArg });
        }, delay);
    }

    // Applies a buff, adding what was left of the previous one up to a limit
    void CastExtendingBuff(Unit* caster, uint32 spellId, Milliseconds maxDuration, Spell const* triggeringSpell)
    {
        int32 remaining = 0;
        if (Aura const* previous = caster->GetAura(spellId))
            remaining = std::max(previous->GetDuration(), 0);

        // Fel Rush disables casting other spells while dashing
        caster->CastSpell(caster, spellId, CastSpellExtraArgsInit{
            .TriggerFlags = TriggerFlags | TRIGGERED_IGNORE_CASTER_AURASTATE,
            .TriggeringSpell = triggeringSpell
        });

        if (!remaining)
            return;

        if (Aura* buff = caster->GetAura(spellId))
        {
            int32 duration = std::min<int32>(buff->GetSpellInfo()->GetDuration() + remaining, maxDuration.count());
            buff->SetMaxDuration(duration);
            buff->SetDuration(duration);
        }
    }
}

// 320338 - Essence Break (debuff)
// Limits the extra damage to once per second for each target
class spell_dh_essence_break_debuff : public AuraScript
{
public:
    bool TryTriggerDamage()
    {
        TimePoint now = GameTime::Now();
        if (now < _nextTrigger)
            return false;

        _nextTrigger = now + 1s;
        return true;
    }

private:
    void Register() override
    {
    }

    TimePoint _nextTrigger = TimePoint::min();
};

// 258860 - Essence Break (attached to 199547, 222031 - Chaos Strike, 201428, 227518 - Annihilation, 199552, 200685 - Blade Dance
// and 210153, 210155 - Death Sweep)
class spell_dh_essence_break_extra_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ESSENCE_BREAK_DEBUFF, SPELL_DH_ESSENCE_BREAK_EXTRA_DAMAGE });
    }

    void HandleAfterHit() const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target || !target->IsAlive() || GetHitDamage() <= 0)
            return;

        Aura* debuff = target->GetAura(SPELL_DH_ESSENCE_BREAK_DEBUFF, caster->GetGUID());
        if (!debuff)
            return;

        spell_dh_essence_break_debuff* script = debuff->GetScript<spell_dh_essence_break_debuff>();
        if (!script || !script->TryTriggerDamage())
            return;

        caster->CastSpell(target, SPELL_DH_ESSENCE_BREAK_EXTRA_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_essence_break_extra_damage::HandleAfterHit);
    }
};

// 389977 - Relentless Onslaught (attached to the off hand hits 199547 - Chaos Strike and 201428 - Annihilation)
class spell_dh_relentless_onslaught : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT, SPELL_DH_CHAOS_STRIKE_MH, SPELL_DH_CHAOS_STRIKE_OH, SPELL_DH_ANNIHILATION_MH, SPELL_DH_ANNIHILATION_OH });
    }

    bool Load() override
    {
        // Cannot trigger itself
        return GetCaster()->HasAura(SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT) && GetSpell()->m_customArg.type() != typeid(HavocTalents::RelentlessOnslaughtArgs);
    }

    void HandleAfterHit() const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        AuraEffect const* chance = caster->GetAuraEffect(SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT, EFFECT_0);
        if (!target || !target->IsAlive() || !chance || caster->GetSpellHistory()->HasCooldown(SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT) || !roll_chance(chance->GetAmount()))
            return;

        caster->GetSpellHistory()->AddCooldown(SPELL_DH_RELENTLESS_ONSLAUGHT_TALENT, 0, 1s);

        bool isTransformed = GetSpellInfo()->Id == SPELL_DH_ANNIHILATION_OH;
        HavocTalents::CastDelayed(caster, target, isTransformed ? SPELL_DH_ANNIHILATION_MH : SPELL_DH_CHAOS_STRIKE_MH, 300ms, HavocTalents::RelentlessOnslaughtArgs());
        HavocTalents::CastDelayed(caster, target, isTransformed ? SPELL_DH_ANNIHILATION_OH : SPELL_DH_CHAOS_STRIKE_OH, 600ms, HavocTalents::RelentlessOnslaughtArgs());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_relentless_onslaught::HandleAfterHit);
    }
};

// 203550 - Blind Fury (attached to 198013 - Eye Beam)
class spell_dh_blind_fury : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BLIND_FURY_TALENT, EFFECT_2 } });
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        // Fury generated every 5 seconds
        if (Unit const* caster = GetCaster())
            if (AuraEffect const* blindFury = caster->GetAuraEffect(SPELL_DH_BLIND_FURY_TALENT, EFFECT_2))
                amount = blindFury->GetAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_blind_fury::CalculateAmount, EFFECT_3, SPELL_AURA_MOD_POWER_REGEN);
    }
};

// 206476 - Exergy (attached to 198793 - Vengeful Retreat and 370965 - The Hunt)
class spell_dh_exergy : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_EXERGY_BUFF })
            && ValidateSpellEffect({ { SPELL_DH_EXERGY_TALENT, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        if (AuraEffect const* maxDuration = GetCaster()->GetAuraEffect(SPELL_DH_EXERGY_TALENT, EFFECT_1))
            HavocTalents::CastExtendingBuff(GetCaster(), SPELL_DH_EXERGY_BUFF, Milliseconds(maxDuration->GetAmountAsInt()), GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_exergy::HandleAfterCast);
    }
};

// 427640 - Inertia (attached to 198793 - Vengeful Retreat and 370965 - The Hunt)
class spell_dh_inertia : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_INERTIA_TALENT, SPELL_DH_INERTIA_TRIGGER });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_INERTIA_TALENT);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_INERTIA_TRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_inertia::HandleAfterCast);
    }
};

// 1215159 - Inertia (attached to 195072 - Fel Rush and 232893 - Felblade)
class spell_dh_inertia_consume : public SpellScript
{
    static constexpr Milliseconds MaxDuration = 10s;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_INERTIA_TRIGGER, SPELL_DH_INERTIA_BUFF });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (!caster->HasAura(SPELL_DH_INERTIA_TRIGGER))
            return;

        caster->RemoveAurasDueToSpell(SPELL_DH_INERTIA_TRIGGER);
        HavocTalents::CastExtendingBuff(caster, SPELL_DH_INERTIA_BUFF, MaxDuration, GetSpell());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_inertia_consume::HandleAfterCast);
    }
};

// 347461 - Unbound Chaos (attached to 198793 - Vengeful Retreat and 370965 - The Hunt)
class spell_dh_unbound_chaos : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_UNBOUND_CHAOS_BUFF })
            && ValidateSpellEffect({ { SPELL_DH_UNBOUND_CHAOS_TALENT, EFFECT_1 } });
    }

    void HandleAfterCast() const
    {
        if (AuraEffect const* damageBonus = GetCaster()->GetAuraEffect(SPELL_DH_UNBOUND_CHAOS_TALENT, EFFECT_1))
            GetCaster()->CastSpell(GetCaster(), SPELL_DH_UNBOUND_CHAOS_BUFF, CastSpellExtraArgsInit{
                .TriggerFlags = HavocTalents::TriggerFlags,
                .TriggeringSpell = GetSpell(),
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damageBonus->GetAmount() } }
            });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_unbound_chaos::HandleAfterCast);
    }
};

// 347462 - Unbound Chaos (attached to 192611 - Fel Rush and 213243 - Felblade)
class spell_dh_unbound_chaos_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (AuraEffect const* unboundChaos = GetCaster()->GetAuraEffect(SPELL_DH_UNBOUND_CHAOS_BUFF, EFFECT_0))
            AddPct(pctMod, unboundChaos->GetAmount());
    }

    void HandleAfterCast() const
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_DH_UNBOUND_CHAOS_BUFF);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_unbound_chaos_damage::HandleDamage);
        AfterCast += SpellCastFn(spell_dh_unbound_chaos_damage::HandleAfterCast);
    }
};

// 388108 - Initiative
class spell_dh_initiative : public AuraScript
{
public:
    void ResetEnemies() { _knownEnemies.clear(); }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_INITIATIVE_BUFF });
    }

    // Every enemy counts once per combat, no matter who dealt damage first
    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        Unit const* attacker = eventInfo.GetActor();
        bool isAttacker = attacker == target;
        Unit const* enemy = isAttacker ? eventInfo.GetActionTarget() : attacker;
        if (!enemy || enemy == target || !_knownEnemies.insert(enemy->GetGUID()).second || !isAttacker)
            return;

        target->CastSpell(target, SPELL_DH_INITIATIVE_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringAura = aurEff
        });
    }

    void HandleCombat(bool isNowInCombat)
    {
        if (!isNowInCombat)
            ResetEnemies();
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dh_initiative::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        OnEnterLeaveCombat += AuraEnterLeaveCombatFn(spell_dh_initiative::HandleCombat);
    }

    std::set<ObjectGuid> _knownEnemies;
};

// 388108 - Initiative (attached to 198793 - Vengeful Retreat)
class spell_dh_initiative_vengeful_retreat : public SpellScript
{
    // Before the damage of Vengeful Retreat, so that it can trigger Initiative
    void HandleOnCast() const
    {
        if (Aura const* initiative = GetCaster()->GetAura(SPELL_DH_INITIATIVE_TALENT))
            if (spell_dh_initiative* script = initiative->GetScript<spell_dh_initiative>())
                script->ResetEnemies();
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_dh_initiative_vengeful_retreat::HandleOnCast);
    }
};

// 388106 - Soulscar (attached to 337819, 393035 - Throw Glaive and 442294 - Reaver's Glaive)
class spell_dh_soulscar : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SOULSCAR_TALENT, EFFECT_0 }, { SPELL_DH_SOULSCAR_DOT, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_SOULSCAR_DOT, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    // The core adds what is left of the previous damage over time effect to the new one
    void HandleAfterHit() const
    {
        Unit* target = GetHitUnit();
        AuraEffect const* soulscar = GetCaster()->GetAuraEffect(SPELL_DH_SOULSCAR_TALENT, EFFECT_0);
        if (!target || !target->IsAlive() || !soulscar || GetHitDamage() <= 0)
            return;

        SpellEffectInfo const& dot = sSpellMgr->AssertSpellInfo(SPELL_DH_SOULSCAR_DOT, GetCastDifficulty())->GetEffect(EFFECT_0);
        SpellEffectValue amount = CalculatePct(SpellEffectValue(GetHitDamage()), soulscar->GetAmount()) / dot.GetPeriodicTickCount();
        GetCaster()->CastSpell(target, SPELL_DH_SOULSCAR_DOT, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell(),
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_dh_soulscar::HandleAfterHit);
    }
};

// 320364 - Immolation Aura (Rank 2) (attached to 258920 - Immolation Aura)
class spell_dh_immolation_aura_initial_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_IMMOLATION_AURA_RANK_2, SPELL_DH_IMMOLATION_AURA_INITIAL_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_IMMOLATION_AURA_RANK_2);
    }

    void HandleAfterCast() const
    {
        ImmolationAuras::Slot const* slot = ImmolationAuras::FindByAura(GetSpellInfo()->Id);
        if (!slot || ImmolationAuras::IsReplaced(GetSpell()))
            return;

        GetCaster()->CastSpell(GetCaster(), slot->InitialDamage, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_immolation_aura_initial_damage::HandleAfterCast);
    }
};

// 388107 - Ragefire (attached to 258920 - Immolation Aura)
class spell_dh_ragefire : public AuraScript
{
public:
    void AddDamage(SpellEffectValue damage) { _storedDamage += damage; }

private:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_RAGEFIRE_DAMAGE });
    }

    void HandleExplosion(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SpellEffectValue damage = std::exchange(_storedDamage, 0);
        Unit* target = GetTarget();
        if (damage <= 0 || !target->IsAlive())
            return;

        target->m_Events.AddEventAtOffset([target, damage]
        {
            target->CastSpell(target, SPELL_DH_RAGEFIRE_DAMAGE, CastSpellExtraArgsInit{
                .TriggerFlags = HavocTalents::TriggerFlags,
                .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
            });
        }, 200ms);
    }

    void Register() override
    {
        // Casting Immolation Aura again also releases the gathered damage
        AfterEffectApply += AuraEffectApplyFn(spell_dh_ragefire::HandleExplosion, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAPPLY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_ragefire::HandleExplosion, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    SpellEffectValue _storedDamage = 0;
};

// 390158 - Growing Inferno, 388113 - Isolated Prey and 388107 - Ragefire (attached to 258921, 258922 - Immolation Aura)
class spell_dh_immolation_aura_havoc_talents : public SpellScript
{
    static constexpr uint32 MaxGrowingInfernoPct = 100;

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_GROWING_INFERNO_TALENT, SPELL_DH_ISOLATED_PREY_TALENT, SPELL_DH_IMMOLATION_AURA })
            && ValidateSpellEffect({ { SPELL_DH_RAGEFIRE_TALENT, EFFECT_1 } });
    }

    void HandleGrowingInferno(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        AuraEffect const* growingInferno = GetCaster()->GetAuraEffect(SPELL_DH_GROWING_INFERNO_TALENT, EFFECT_0);
        if (!growingInferno)
            return;

        // The initial damage already counts as the first step
        uint32 steps = 1;
        ImmolationAuras::Slot const* slot = ImmolationAuras::FindByDamage(GetSpellInfo()->Id);
        if (slot && slot->PeriodicDamage == GetSpellInfo()->Id)
            if (AuraEffect const* immolationAura = GetCaster()->GetAuraEffect(slot->Aura, EFFECT_0))
                steps += immolationAura->GetTickNumber();

        AddPct(pctMod, std::min<SpellEffectValue>(growingInferno->GetAmount() * steps, MaxGrowingInfernoPct));
    }

    void HandleIsolatedPrey(Unit const* /*victim*/, float& critChance) const
    {
        if (GetCaster()->HasAura(SPELL_DH_ISOLATED_PREY_TALENT) && GetUnitTargetCountForEffect(EFFECT_0) == 1)
            critChance = 100.0f;
    }

    void HandleRagefire()
    {
        if (!IsHitCrit() || GetHitDamage() <= 0)
            return;

        Unit const* caster = GetCaster();
        AuraEffect const* storedPct = caster->GetAuraEffect(SPELL_DH_RAGEFIRE_TALENT, EFFECT_0);
        AuraEffect const* maxCrits = caster->GetAuraEffect(SPELL_DH_RAGEFIRE_TALENT, EFFECT_1);
        if (!storedPct || !maxCrits || _crits >= maxCrits->GetAmountAsInt())
            return;

        ImmolationAuras::Slot const* slot = ImmolationAuras::FindByDamage(GetSpellInfo()->Id);
        if (Aura const* immolationAura = slot ? caster->GetAura(slot->Aura) : nullptr)
        {
            if (spell_dh_ragefire* script = immolationAura->GetScript<spell_dh_ragefire>())
            {
                script->AddDamage(CalculatePct(SpellEffectValue(GetHitDamage()), storedPct->GetAmount()));
                ++_crits;
            }
        }
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_immolation_aura_havoc_talents::HandleGrowingInferno);
        OnCalcCritChance += SpellOnCalcCritChanceFn(spell_dh_immolation_aura_havoc_talents::HandleIsolatedPrey);
        AfterHit += SpellHitFn(spell_dh_immolation_aura_havoc_talents::HandleRagefire);
    }

    int32 _crits = 0;
};

// 388113 - Isolated Prey (attached to 198030, 1287949 - Eye Beam)
class spell_dh_isolated_prey_eye_beam : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_ISOLATED_PREY_TALENT, EFFECT_1 } });
    }

    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (AuraEffect const* isolatedPrey = GetCaster()->GetAuraEffect(SPELL_DH_ISOLATED_PREY_TALENT, EFFECT_1))
            if (GetUnitTargetCountForEffect(EFFECT_0) == 1)
                AddPct(pctMod, isolatedPrey->GetAmount());
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_isolated_prey_eye_beam::HandleDamage);
    }
};

// 428492 - Chaotic Disposition
class spell_dh_chaotic_disposition : public AuraScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ SPELL_DH_CHAOTIC_DISPOSITION_DAMAGE })
            && ValidateSpellEffect({ { spellInfo->Id, EFFECT_2 } });
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        if (!damageInfo || !damageInfo->GetDamage() || (damageInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_SPELL) != SPELL_SCHOOL_MASK_SPELL)
            return false;

        SpellInfo const* spellInfo = damageInfo->GetSpellInfo();
        return spellInfo && spellInfo->Id != SPELL_DH_THE_HUNT_CHARGE_DAMAGE && spellInfo->Id != SPELL_DH_THE_HUNT_DAMAGE_HAVOC
            && spellInfo->Id != SPELL_DH_CHAOTIC_DISPOSITION_DAMAGE;
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        // Chance is in hundredths of a percent
        float chance = GetEffect(EFFECT_1)->GetAmount() / 100.0f;
        int32 successes = 0;
        for (int32 i = 0; i < aurEff->GetAmountAsInt(); ++i)
            if (roll_chance(chance))
                ++successes;

        if (!successes)
            return;

        SpellEffectValue damage = CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), GetEffect(EFFECT_2)->GetAmount() * successes);
        GetTarget()->CastSpell(eventInfo.GetActionTarget(), SPELL_DH_CHAOTIC_DISPOSITION_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, damage } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_chaotic_disposition::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_chaotic_disposition::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 1220506 - Screaming Brutality (attached to 188499 - Blade Dance and 210152 - Death Sweep)
class spell_dh_screaming_brutality : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_THROW_GLAIVE, SPELL_DH_THROW_GLAIVE_DAMAGE })
            && ValidateSpellEffect({ { SPELL_DH_SCREAMING_BRUTALITY_TALENT, EFFECT_2 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_SCREAMING_BRUTALITY_TALENT);
    }

    void SelectTarget(SpellEffIndex /*effIndex*/)
    {
        if (!_target || GetHitUnit()->GetGUID() == GetCaster()->GetTarget())
            _target = GetHitUnit();
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* damagePct = caster->GetAuraEffect(SPELL_DH_SCREAMING_BRUTALITY_TALENT, EFFECT_2);
        uint32 chargeCategoryId = sSpellMgr->AssertSpellInfo(SPELL_DH_THROW_GLAIVE, GetCastDifficulty())->ChargeCategoryId;
        if (!_target || !damagePct || !caster->GetSpellHistory()->HasCharge(chargeCategoryId))
            return;

        caster->GetSpellHistory()->ConsumeCharge(chargeCategoryId);
        caster->CastSpell(_target, SPELL_DH_THROW_GLAIVE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell(),
            .CustomArg = HavocTalents::ThrowGlaiveArgs{ .DamagePct = damagePct->GetAmount() }
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dh_screaming_brutality::SelectTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(spell_dh_screaming_brutality::HandleAfterCast);
    }

    Unit* _target = nullptr;
};

// 1220506 - Screaming Brutality (attached to 199552, 200685, 391374, 391378 - Blade Dance and 210153, 210155, 393054, 393055 - Death Sweep)
class spell_dh_screaming_brutality_slash : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_THROW_GLAIVE_DAMAGE })
            && ValidateSpellEffect({ { SPELL_DH_SCREAMING_BRUTALITY_TALENT, EFFECT_1 } });
    }

    bool Load() override
    {
        if (!GetCaster()->HasAura(SPELL_DH_SCREAMING_BRUTALITY_TALENT))
            return false;

        // With First Blood only the hits against the first target can throw a glaive
        return !spell_dh_blade_dance_damage::GetFirstBloodSpell(GetSpellInfo()->Id) || !GetCaster()->HasAura(SPELL_DH_FIRST_BLOOD);
    }

    void SelectTarget()
    {
        if (!_target || GetHitUnit()->GetGUID() == GetCaster()->GetTarget())
            _target = GetHitUnit();
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* damagePct = caster->GetAuraEffect(SPELL_DH_SCREAMING_BRUTALITY_TALENT, EFFECT_0);
        AuraEffect const* chance = caster->GetAuraEffect(SPELL_DH_SCREAMING_BRUTALITY_TALENT, EFFECT_1);
        if (!_target || !_target->IsAlive() || !damagePct || !chance || !roll_chance(chance->GetAmount()))
            return;

        caster->CastSpell(_target, SPELL_DH_THROW_GLAIVE_DAMAGE, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell(),
            .CustomArg = HavocTalents::ThrowGlaiveArgs{ .DamagePct = damagePct->GetAmount() }
        });
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_dh_screaming_brutality_slash::SelectTarget);
        AfterCast += SpellCastFn(spell_dh_screaming_brutality_slash::HandleAfterCast);
    }

    Unit* _target = nullptr;
};

// 1220506 - Screaming Brutality (attached to 337819, 393035 - Throw Glaive)
class spell_dh_screaming_brutality_damage : public SpellScript
{
    void HandleDamage(SpellEffectInfo const& /*effectInfo*/, Unit const* /*victim*/, int32 const& /*damage*/, int32 const& /*flatMod*/, float& pctMod) const
    {
        if (HavocTalents::ThrowGlaiveArgs const* args = std::any_cast<HavocTalents::ThrowGlaiveArgs>(&GetSpell()->m_customArg))
            ApplyPct(pctMod, args->DamagePct);
    }

    void Register() override
    {
        CalcDamage += SpellCalcDamageFn(spell_dh_screaming_brutality_damage::HandleDamage);
    }
};

// 393029 - Furious Throws (attached to 337819 - Throw Glaive)
class spell_dh_furious_throws : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_FURIOUS_THROWS, SPELL_DH_FURIOUS_THROWS_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_FURIOUS_THROWS);
    }

    void HandleAfterCast() const
    {
        if (Unit const* target = GetExplTargetUnit())
            HavocTalents::CastDelayed(GetCaster(), target, SPELL_DH_FURIOUS_THROWS_DAMAGE, 400ms, GetSpell()->m_customArg);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_furious_throws::HandleAfterCast);
    }
};

// 1244557 - Glaive Tempest (attached to 200685 - Blade Dance and 210155 - Death Sweep)
class spell_dh_glaive_tempest_talent : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_GLAIVE_TEMPEST_AREATRIGGER })
            && ValidateSpellEffect({ { SPELL_DH_GLAIVE_TEMPEST_TALENT, EFFECT_1 } });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_GLAIVE_TEMPEST_TALENT);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        AuraEffect const* furyCost = caster->GetAuraEffect(SPELL_DH_GLAIVE_TEMPEST_TALENT, EFFECT_0);
        AuraEffect const* requiredTargets = caster->GetAuraEffect(SPELL_DH_GLAIVE_TEMPEST_TALENT, EFFECT_1);
        // First Blood hits the first target with a separate spell
        int64 targets = GetUnitTargetCountForEffect(EFFECT_1) + (caster->HasAura(SPELL_DH_FIRST_BLOOD) ? 1 : 0);
        if (!furyCost || !requiredTargets || targets < requiredTargets->GetAmountAsInt()
            || caster->GetPower(POWER_FURY) < furyCost->GetAmountAsInt())
            return;

        caster->ModifyPower(POWER_FURY, -furyCost->GetAmountAsInt());
        caster->CastSpell(caster->GetPosition(), SPELL_DH_GLAIVE_TEMPEST_AREATRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_glaive_tempest_talent::HandleAfterCast);
    }
};

// 1270898 - Eternal Hunt (attached to 370965 - The Hunt)
class spell_dh_eternal_hunt : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ETERNAL_HUNT_TALENT_1, SPELL_DH_EMPOWERED_EYE_BEAM_BUFF });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_ETERNAL_HUNT_TALENT_1);
    }

    void HandleAfterCast() const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_EMPOWERED_EYE_BEAM_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_eternal_hunt::HandleAfterCast);
    }
};

// 1270898, 1270901 - Eternal Hunt (attached to 198013 - Eye Beam)
class spell_dh_eternal_hunt_eye_beam : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_EMPOWERED_EYE_BEAM_BUFF, SPELL_DH_ETERNAL_HUNT_TALENT_3, SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF });
    }

    void HandleAfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_DH_EMPOWERED_EYE_BEAM_BUFF);

        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !target->HasAura(SPELL_DH_ETERNAL_HUNT_TALENT_3))
            return;

        target->CastSpell(target, SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringAura = aurEff
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_eternal_hunt_eye_beam::HandleAfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1271092 - Eternal Hunt (attached to 188499 - Blade Dance and 210152 - Death Sweep)
class spell_dh_eternal_hunt_blade_dance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF })
            && sSpellCategoryStore.HasRecord(SPELL_CATEGORY_DH_BLADE_DANCE);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (!caster->HasAura(SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF))
            return;

        // The cooldown is refreshed slightly after the cast
        caster->m_Events.AddEventAtOffset([caster]
        {
            caster->RemoveAurasDueToSpell(SPELL_DH_ETERNAL_HUNT_BLADE_DANCE_BUFF);
            caster->GetSpellHistory()->ResetCooldowns([](SpellHistory::CooldownEntry const& cooldown)
            {
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(cooldown.SpellId, DIFFICULTY_NONE);
                return spellInfo && spellInfo->CategoryId == SPELL_CATEGORY_DH_BLADE_DANCE;
            }, true);
        }, 500ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_eternal_hunt_blade_dance::HandleAfterCast);
    }
};

/*
 * Fel-Scarred hero talents (Havoc side)
 * Rules not found in spell data follow SimulationCraft:
 * - casting Metamorphosis readies one Demonsurge for each empowered ability
 * - Eye Beam with Demonic readies only those of Annihilation and Death Sweep, also when already in demon form
 */
enum DemonHunterFelScarredSpells
{
    SPELL_DH_ABYSSAL_GAZE                          = 452497,
    SPELL_DH_BURNING_BLADES_DOT                    = 453177,
    SPELL_DH_CONSUMING_FIRE                        = 452487,
    SPELL_DH_DEATH_SWEEP                           = 210152,
    SPELL_DH_DEMONIC_INTENSITY_BUFF                = 452489,
    SPELL_DH_DEMONSURGE_DAMAGE                     = 452416,
    SPELL_DH_DEMONSURGE_TRIGGER                    = 453323,
    SPELL_DH_DEMONSURGE_TRIGGER_LONG_DELAY         = 1238696,
    SPELL_DH_METAMORPHOSIS_LEAP                    = 201453,
    SPELL_DH_SET_FIRE_TO_THE_PAIN_DOT              = 453286,
    SPELL_DH_UNDYING_EMBERS_TALENT                 = 1272405
};

// 452402 - Demonsurge
// Remembers which abilities can still cause a Demonsurge
class spell_dh_demonsurge_talent : public AuraScript
{
public:
    static void Ready(Unit const* unit, std::initializer_list<uint32> spellIds)
    {
        if (spell_dh_demonsurge_talent* script = GetTalentScript(unit))
            script->_readySpells.insert(spellIds);
    }

    static bool TryUse(Unit const* unit, uint32 spellId)
    {
        spell_dh_demonsurge_talent* script = GetTalentScript(unit);
        return script && script->_readySpells.erase(spellId) > 0;
    }

    static void Clear(Unit const* unit)
    {
        if (spell_dh_demonsurge_talent* script = GetTalentScript(unit))
            script->_readySpells.clear();
    }

private:
    static spell_dh_demonsurge_talent* GetTalentScript(Unit const* unit)
    {
        Aura const* talent = unit->GetAura(SPELL_DH_DEMONSURGE_TALENT);
        return talent ? talent->GetScript<spell_dh_demonsurge_talent>() : nullptr;
    }

    void Register() override
    {
    }

    std::set<uint32> _readySpells;
};

// 452402 - Demonsurge (attached to 201427 - Annihilation, 210152 - Death Sweep, 452487 - Consuming Fire and 452497 - Abyssal Gaze)
class spell_dh_demonsurge : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONSURGE_TRIGGER, SPELL_DH_DEMONSURGE_TRIGGER_LONG_DELAY, SPELL_DH_DEMONSURGE_DAMAGE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_DEMONSURGE_TALENT);
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        if (!spell_dh_demonsurge_talent::TryUse(caster, GetSpellInfo()->Id))
            return;

        // Explodes after 0.45 sec, or 0.7 sec for Death Sweep
        caster->CastSpell(caster, GetSpellInfo()->Id == SPELL_DH_DEATH_SWEEP ? SPELL_DH_DEMONSURGE_TRIGGER_LONG_DELAY : SPELL_DH_DEMONSURGE_TRIGGER, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_demonsurge::HandleAfterCast);
    }
};

// 452402 - Demonsurge and 452415 - Demonic Intensity (attached to 191427 - Metamorphosis)
class spell_dh_demonsurge_metamorphosis : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONIC_INTENSITY_TALENT, SPELL_DH_DEMONIC_INTENSITY_BUFF, SPELL_DH_CONSUMING_FIRE, SPELL_DH_ABYSSAL_GAZE });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_DEMONIC_INTENSITY_TALENT);
    }

    // Demon form gained from Demonic doesn't empower Immolation Aura and Eye Beam
    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_DH_DEMONIC_INTENSITY_BUFF, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringSpell = GetSpell()
        });
        spell_dh_demonsurge_talent::Ready(caster, { SPELL_DH_CONSUMING_FIRE, SPELL_DH_ABYSSAL_GAZE });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_demonsurge_metamorphosis::HandleAfterCast);
    }
};

// 452402 - Demonsurge and 1272453 - Volatile Instinct (attached to 162264 - Metamorphosis)
class spell_dh_demonsurge_form : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONSURGE_DAMAGE, SPELL_DH_DEMONSURGE_TRIGGER_LONG_DELAY, SPELL_DH_VOLATILE_INSTINCT_TALENT,
            SPELL_DH_DEMONIC_INTENSITY_BUFF, SPELL_DH_ANNIHILATION, SPELL_DH_DEATH_SWEEP });
    }

    // Also happens when Metamorphosis is cast while already in demon form. Demonic only extends an existing form.
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        if (!target->HasAura(SPELL_DH_DEMONSURGE_TALENT))
            return;

        target->RemoveAurasDueToSpell(SPELL_DH_DEMONSURGE_DAMAGE);
        spell_dh_demonsurge_talent::Ready(target, { SPELL_DH_ANNIHILATION, SPELL_DH_DEATH_SWEEP });

        if (!target->HasAura(SPELL_DH_VOLATILE_INSTINCT_TALENT))
            return;

        // The leap of Metamorphosis makes the caster immune to all schools for 1 second, including own spells
        // It starts right after this aura is applied. Explode after landing in that case
        target->m_Events.AddEventAtOffset([target]
        {
            if (Aura const* leap = target->GetAura(SPELL_DH_METAMORPHOSIS_LEAP))
                target->m_Events.AddEventAtOffset([target] { InduceDemonsurge(target, SPELL_DH_DEMONSURGE_DAMAGE); }, Milliseconds(leap->GetDuration()) + 100ms);
            else
                InduceDemonsurge(target, SPELL_DH_DEMONSURGE_TRIGGER_LONG_DELAY);
        }, 1ms);
    }

    static void InduceDemonsurge(Unit* target, uint32 spellId)
    {
        if (target->IsAlive() && target->HasAura(SPELL_DH_METAMORPHOSIS_TRANSFORM))
            target->CastSpell(target, spellId, CastSpellExtraArgsInit{
                .TriggerFlags = HavocTalents::TriggerFlags | TRIGGERED_IGNORE_CASTER_AURAS
            });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_DH_DEMONIC_INTENSITY_BUFF);
        target->RemoveAurasDueToSpell(SPELL_DH_DEMONSURGE_DAMAGE);
        spell_dh_demonsurge_talent::Clear(target);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dh_demonsurge_form::HandleApply, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_demonsurge_form::HandleRemove, EFFECT_0, SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_REAL);
    }
};

// 213410 - Demonic (attached to 198013 - Eye Beam and 452497 - Abyssal Gaze)
class spell_dh_demonsurge_demonic : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONIC, SPELL_DH_ANNIHILATION, SPELL_DH_DEATH_SWEEP });
    }

    bool Load() override
    {
        return GetCaster()->HasAura(SPELL_DH_DEMONIC);
    }

    void HandleAfterCast() const
    {
        spell_dh_demonsurge_talent::Ready(GetCaster(), { SPELL_DH_ANNIHILATION, SPELL_DH_DEATH_SWEEP });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dh_demonsurge_demonic::HandleAfterCast);
    }
};

// 452416 - Demonsurge
class spell_dh_demonsurge_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_DEMONIC_INTENSITY_TALENT });
    }

    // Growing damage is part of Demonic Intensity
    void PreventDamageBonus(WorldObject*& target) const
    {
        if (!GetCaster()->HasAura(SPELL_DH_DEMONIC_INTENSITY_TALENT))
            target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_dh_demonsurge_damage::PreventDamageBonus, EFFECT_1, TARGET_UNIT_CASTER);
    }
};

// 452487 - Consuming Fire
class spell_dh_consuming_fire : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DH_IMMOLATION_AURA });
    }

    // Both share the same charges, which are already spent by this spell
    void HandleImmolationAura(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_DH_IMMOLATION_AURA, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags | TRIGGERED_IGNORE_GCD | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_dh_consuming_fire::HandleImmolationAura, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 452408 - Burning Blades (Havoc, see spell_dh_burning_blades_devourer for the other half)
class spell_dh_burning_blades_havoc : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_BURNING_BLADES_DOT, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_BURNING_BLADES_DOT, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    static bool CheckProc(AuraScript const& script, ProcEventInfo const& eventInfo)
    {
        Player const* player = Object::ToPlayer(script.GetUnitOwner());
        if (!player || player->GetPrimarySpecialization() != ChrSpecialization::DemonHunterHavoc)
            return false;

        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        if (!damageInfo || !damageInfo->GetDamage())
            return false;

        SpellInfo const* spellInfo = damageInfo->GetSpellInfo();
        if (!spellInfo)
            return (eventInfo.GetTypeMask() & PROC_FLAG_DEAL_MELEE_SWING) != 0;

        switch (spellInfo->Id)
        {
            case SPELL_DH_CHAOS_STRIKE_OH:
            case SPELL_DH_CHAOS_STRIKE_MH:
            case SPELL_DH_ANNIHILATION_OH:
            case SPELL_DH_ANNIHILATION_MH:
            case SPELL_DH_THROW_GLAIVE_DAMAGE:
            case SPELL_DH_FURIOUS_THROWS_DAMAGE:
            case SPELL_DH_FIRST_BLOOD_BLADE_DANCE:
            case SPELL_DH_FIRST_BLOOD_BLADE_DANCE_FINAL:
            case SPELL_DH_FIRST_BLOOD_DEATH_SWEEP:
            case SPELL_DH_FIRST_BLOOD_DEATH_SWEEP_FINAL:
                return true;
            default:
                return false;
        }
    }

    // The core adds what is left of the previous damage over time effect to the new one
    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        Unit* target = eventInfo.GetActionTarget();
        if (!target || !target->IsAlive())
            return;

        SpellEffectInfo const& dot = sSpellMgr->AssertSpellInfo(SPELL_DH_BURNING_BLADES_DOT, GetCastDifficulty())->GetEffect(EFFECT_0);
        SpellEffectValue amount = CalculatePct(SpellEffectValue(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount()) / dot.GetPeriodicTickCount();
        GetTarget()->CastSpell(target, SPELL_DH_BURNING_BLADES_DOT, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_burning_blades_havoc::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_burning_blades_havoc::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 452406 - Set Fire to the Pain
class spell_dh_set_fire_to_the_pain : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_SET_FIRE_TO_THE_PAIN_DOT, EFFECT_0 } })
            && sSpellMgr->AssertSpellInfo(SPELL_DH_SET_FIRE_TO_THE_PAIN_DOT, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount() > 0;
    }

    static bool CheckProc(AuraScript const&, ProcEventInfo const& eventInfo)
    {
        DamageInfo const* damageInfo = eventInfo.GetDamageInfo();
        return damageInfo && damageInfo->GetDamage() && !(damageInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE)
            && eventInfo.GetActor() != eventInfo.GetActionTarget();
    }

    // The other effect of the talent already took this part out of the hit
    void HandleProc(AuraEffect const* aurEff, ProcEventInfo const& eventInfo) const
    {
        float delayedPct = aurEff->GetAmount();
        if (delayedPct <= 0.0f || delayedPct >= 100.0f)
            return;

        SpellEffectInfo const& dot = sSpellMgr->AssertSpellInfo(SPELL_DH_SET_FIRE_TO_THE_PAIN_DOT, GetCastDifficulty())->GetEffect(EFFECT_0);
        SpellEffectValue amount = eventInfo.GetDamageInfo()->GetDamage() * delayedPct / (100.0f - delayedPct) / dot.GetPeriodicTickCount();
        GetTarget()->CastSpell(GetTarget(), SPELL_DH_SET_FIRE_TO_THE_PAIN_DOT, CastSpellExtraArgsInit{
            .TriggerFlags = HavocTalents::TriggerFlags,
            .TriggeringAura = aurEff,
            .SpellValueOverrides = { { SPELLVALUE_BASE_POINT0, amount } }
        });
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dh_set_fire_to_the_pain::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dh_set_fire_to_the_pain::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

// 1272405 - Undying Embers (attached to 258920 - Immolation Aura and 1241937 - Soul Immolation)
class spell_dh_undying_embers : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellEffect({ { SPELL_DH_UNDYING_EMBERS_TALENT, EFFECT_1 } });
    }

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        AuraEffect const* chance = target->GetAuraEffect(SPELL_DH_UNDYING_EMBERS_TALENT, ImmolationAuras::FindByAura(GetId()) ? EFFECT_0 : EFFECT_1);
        if (!chance || !roll_chance(chance->GetAmount()))
            return;

        // Only the aura returns. It is not a new cast, so there is no initial damage or Fury.
        target->m_Events.AddEventAtOffset([target, spellId = GetId()]
        {
            if (target->IsAlive())
                target->AddAura(ImmolationAuras::FindByAura(spellId) ? ImmolationAuras::SelectAura(target) : spellId, target);
        }, 300ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dh_undying_embers::HandleAfterRemove, EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 452411 - Untethered Fury
class spell_dh_untethered_fury : public AuraScript
{
    bool Load() override
    {
        return GetUnitOwner()->IsPlayer();
    }

    // Each specialization has its own amount
    template <ChrSpecialization Spec>
    void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/) const
    {
        if (GetUnitOwner()->ToPlayer()->GetPrimarySpecialization() != Spec)
            amount = 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_untethered_fury::CalculateAmount<ChrSpecialization::DemonHunterHavoc>, EFFECT_0, SPELL_AURA_MOD_MAX_POWER);
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dh_untethered_fury::CalculateAmount<ChrSpecialization::DemonHunterDevourer>, EFFECT_1, SPELL_AURA_MOD_MAX_POWER);
    }
};

void AddSC_demon_hunter_spell_scripts()
{
    RegisterSpellScript(spell_dh_army_unto_oneself);
    RegisterSpellScript(spell_dh_blade_dance);
    RegisterSpellScript(spell_dh_blade_dance_damage);
    RegisterSpellScript(spell_dh_first_blood_damage);
    RegisterSpellScript(spell_dh_a_fire_inside);
    RegisterSpellScript(spell_dh_a_fire_inside_damage);
    RegisterSpellScript(spell_dh_burn_it_out);
    RegisterSpellScript(spell_dh_burning_hatred);
    RegisterSpellScript(spell_dh_burning_wound);
    RegisterSpellScript(spell_dh_burning_wound_talent);
    RegisterSpellScript(spell_dh_calcified_spikes);
    RegisterSpellScript(spell_dh_calcified_spikes_periodic);
    RegisterSpellScript(spell_dh_chaos_brand);
    RegisterSpellScript(spell_dh_chaos_brand_debuff);
    RegisterSpellScript(spell_dh_chaos_nova);
    RegisterSpellScript(spell_dh_chaos_strike);
    RegisterSpellScript(spell_dh_chaos_strike_initial);
    RegisterSpellScript(spell_dh_chaos_theory);
    RegisterSpellScript(spell_dh_chaos_theory_drop_charge);
    RegisterSpellScript(spell_dh_chaotic_transformation);
    RegisterSpellScript(spell_dh_charred_warblades);
    RegisterSpellScript(spell_dh_collective_anguish);
    RegisterSpellScript(spell_dh_collective_anguish_eye_beam);
    RegisterSpellScript(spell_dh_consume_energize);
    RegisterSpellScript(spell_dh_consume_soul_vengeance_lesser);
    RegisterSpellScript(spell_dh_critical_chaos);
    RegisterSpellScript(spell_dh_cull);
    RegisterSpellScript(spell_dh_cycle_of_binding);
    RegisterSpellScript(spell_dh_cycle_of_hatred);
    RegisterSpellScript(spell_dh_cycle_of_hatred_remove_stacks);
    RegisterSpellScript(spell_dh_cycle_of_hatred_talent);
    RegisterSpellScript(spell_dh_darkglare_boon);
    RegisterSpellScript(spell_dh_darkness);
    RegisterSpellScript(spell_dh_deflecting_spikes);
    RegisterSpellScript(spell_dh_deflecting_dance);
    RegisterSpellScriptWithArgs(spell_dh_demonic, "spell_dh_demonic_havoc", SPELL_DH_METAMORPHOSIS_TRANSFORM);
    RegisterSpellScriptWithArgs(spell_dh_demonic, "spell_dh_demonic_vengeance", SPELL_DH_METAMORPHOSIS_VENGEANCE_TRANSFORM);
    RegisterSpellScript(spell_dh_demonic_appetite);
    RegisterSpellScript(spell_dh_demonic_appetite_energize);
    RegisterSpellScript(spell_dh_demon_spikes);
    RegisterSpellScript(spell_dh_desperate_instincts);
    RegisterSpellScript(spell_dh_devourers_bite);
    RegisterSpellScriptWithArgs(spell_dh_elysian_decree, "spell_dh_elysian_decree", SPELL_DH_ELYSIAN_DECREE);
    RegisterAreaTriggerAI(at_dh_elysian_decree);
    RegisterSpellScript(spell_dh_enduring_torment);
    RegisterSpellScript(spell_dh_enduring_torment_buff);
    RegisterSpellScript(spell_dh_eradicate);
    RegisterSpellScript(spell_dh_eradicate_enabler);
    RegisterSpellScript(spell_dh_essence_break);
    RegisterSpellScript(spell_dh_eye_beam);
    RegisterSpellScript(spell_dh_feast_of_souls);
    RegisterSpellScript(spell_dh_feast_of_souls_devourer);
    RegisterSpellScript(spell_dh_fel_devastation);
    RegisterSpellScript(spell_dh_fel_flame_fortification);
    RegisterSpellScript(spell_dh_fel_rush_havoc);
    RegisterSpellScript(spell_dh_fel_rush_momentum);
    RegisterSpellScript(spell_dh_felblade);
    RegisterSpellScript(spell_dh_felblade_charge);
    RegisterSpellScript(spell_dh_felblade_cooldown_reset_proc);
    RegisterSpellScript(spell_dh_fiery_brand);
    RegisterSpellScript(spell_dh_final_breath);
    RegisterSpellScript(spell_dh_first_in_last_out);
    RegisterSpellScript(spell_dh_first_blood);
    RegisterSpellScript(spell_dh_focused_ray);
    RegisterSpellScript(spell_dh_furious_gaze);
    RegisterAreaTriggerAI(at_dh_glaive_tempest);
    RegisterSpellAndAuraScriptPair(spell_dh_glide, spell_dh_glide_AuraScript);
    RegisterSpellScript(spell_dh_glide_timer);
    RegisterSpellScript(spell_dh_hungering_slash);
    RegisterSpellScript(spell_dh_hungering_slash_damage);
    RegisterSpellScript(spell_dh_hungering_slash_enabler);
    RegisterSpellScript(spell_dh_immolation_aura_energize);
    RegisterSpellScript(spell_dh_infernal_armor);
    RegisterSpellScript(spell_dh_inner_demon);
    RegisterAreaTriggerAI(at_dh_inner_demon);
    RegisterSpellScript(spell_dh_know_your_enemy);
    RegisterSpellScript(spell_dh_last_resort);
    RegisterSpellScript(spell_dh_moment_of_craving);
    RegisterSpellScript(spell_dh_monster_rising);
    RegisterSpellScript(spell_dh_never_say_die);
    RegisterSpellScript(spell_dh_painbringer);
    RegisterSpellScript(spell_dh_painbringer_reduce_damage);
    RegisterSpellScript(spell_dh_reap);
    RegisterSpellScript(spell_dh_reapers_toll_enabler);
    RegisterSpellScript(spell_dh_repeat_decree_conduit);
    RegisterSpellScript(spell_dh_restless_hunter);
    RegisterSpellScript(spell_dh_retaliation);
    RegisterSpellScript(spell_dh_scythes_embrace);
    RegisterSpellScript(spell_dh_shattered_destiny);
    RegisterSpellScript(spell_dh_shattered_restoration);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls, "spell_dh_shattered_souls_havoc", SPELL_DH_SHATTERED_SOULS_HAVOC);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls, "spell_dh_shattered_souls_vengeance", SPELL_DH_SHATTER_SOUL);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls_trigger, "spell_dh_shattered_souls_devourer_trigger", SPELL_DH_SHATTERED_SOULS_DEVOURER_DUMMY, 0);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls_trigger, "spell_dh_shattered_souls_havoc_trigger", SPELL_DH_SHATTERED_SOULS_HAVOC_SHATTERED_TRIGGER, SPELL_DH_SHATTERED_SOULS_HAVOC_DEMON_TRIGGER);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls_trigger, "spell_dh_shattered_souls_havoc_trigger_lesser", SPELL_DH_SHATTERED_SOULS_HAVOC_LESSER_TRIGGER, 0);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls_trigger, "spell_dh_shattered_souls_vengeance_trigger", SPELL_DH_SHATTERED_SOULS_V_SHATTERED_TRIGGER, SPELL_DH_SHATTERED_SOULS_V_DEMON_TRIGGER);
    RegisterSpellScriptWithArgs(spell_dh_shattered_souls_trigger, "spell_dh_shattered_souls_vengeance_trigger_lesser", SPELL_DH_SHATTERED_SOUL, 0);
    RegisterSpellScript(spell_dh_shattered_souls_devourer);
    RegisterSpellScript(spell_dh_shattered_souls_devourer_dummy);
    RegisterAreaTriggerAI(at_dh_shattered_souls_devourer);
    RegisterAreaTriggerAI(at_dh_shattered_souls_havoc_demon);
    RegisterAreaTriggerAI(at_dh_shattered_souls_havoc_lesser);
    RegisterAreaTriggerAI(at_dh_shattered_souls_havoc_shattered);
    RegisterAreaTriggerAI(at_dh_shattered_souls_vengeance_demon);
    RegisterAreaTriggerAI(at_dh_shattered_souls_vengeance_lesser);
    RegisterAreaTriggerAI(at_dh_shattered_souls_vengeance_shattered);
    RegisterSpellScript(spell_dh_shift);
    RegisterSpellScript(spell_dh_sigil_of_chains);
    RegisterSpellScript(spell_dh_sigil_of_flame);
    RegisterSpellScriptWithArgs(spell_dh_elysian_decree, "spell_dh_sigil_of_spite", SPELL_DH_SIGIL_OF_SPITE);
    RegisterSpellScript(spell_dh_soulmonger);
    RegisterSpellAndAuraScriptPair(spell_dh_soul_carver, spell_dh_soul_carver_aura);
    RegisterSpellScript(spell_dh_soul_cleanse);
    RegisterSpellScript(spell_dh_soul_fragments_damage_taken_tracker);
    RegisterSpellScript(spell_dh_soul_furnace);
    RegisterSpellScript(spell_dh_soul_furnace_conduit);
    RegisterSpellScript(spell_dh_soul_immolation);
    RegisterSpellScript(spell_dh_soul_sigils);
    RegisterSpellScript(spell_dh_spontaneous_immolation);
    RegisterSpellScript(spell_dh_student_of_suffering);
    RegisterSpellScript(spell_dh_swallowed_anger);
    RegisterSpellScript(spell_dh_tactical_retreat);
    RegisterAreaTriggerAI(at_dh_the_hunt);
    RegisterSpellScript(spell_dh_unhindered_assault);
    RegisterSpellScript(spell_dh_vengeful_retreat_damage);
    RegisterSpellScript(spell_dh_violent_transformation);
    RegisterSpellScript(spell_dh_voidblade);
    RegisterSpellScript(spell_dh_voidblade_charge);
    RegisterSpellScript(spell_dh_voidglare_boon);
    RegisterSpellScript(spell_dh_void_ray);
    RegisterSpellScript(spell_dh_wave_of_debilitation);

    RegisterAreaTriggerAI(areatrigger_dh_darkness);
    RegisterAreaTriggerAI(areatrigger_dh_sigil_of_chains);
    RegisterAreaTriggerAI(areatrigger_dh_sigil_of_flame);
    RegisterAreaTriggerAI(areatrigger_dh_sigil_of_silence);
    RegisterAreaTriggerAI(areatrigger_dh_sigil_of_misery);
    RegisterAreaTriggerAI(areatrigger_dh_sigil_of_spite);

    // Devourer soul economy
    RegisterSpellScript(spell_dh_devourer_soul_consumed);
    RegisterSpellScript(spell_dh_void_metamorphosis);
    RegisterSpellScript(spell_dh_void_metamorphosis_buff);
    RegisterSpellScript(spell_dh_voidrush);
    RegisterSpellScript(spell_dh_collapsing_star);
    RegisterSpellScript(spell_dh_devour);
    RegisterSpellScript(spell_dh_entropy);
    RegisterSpellScript(spell_dh_emptiness);
    RegisterSpellScript(spell_dh_midnight_crit_scaling);

    // Annihilator hero talents
    RegisterSpellScript(spell_dh_voidfall_builder);
    RegisterSpellScript(spell_dh_voidfall_spender);
    RegisterSpellScript(spell_dh_meteoric_rise);
    RegisterSpellScriptWithArgs(spell_dh_combat_opener, "spell_dh_doomsayer", SPELL_DH_DOOMSAYER_TALENT, SPELL_DH_DOOMSAYER_IN_COMBAT_BUFF, SPELL_DH_DOOMSAYER_OUT_OF_COMBAT_BUFF);
    RegisterSpellScript(spell_dh_doomsayer_void_ray);
    RegisterSpellScript(spell_dh_annihilator_consumed_by_script);
    RegisterSpellScript(spell_dh_catastrophe);
    RegisterSpellScript(spell_dh_world_killer);
    RegisterSpellScript(spell_dh_otherworldly_focus);
    RegisterSpellScript(spell_dh_impending_apocalypse);
    RegisterSpellScript(spell_dh_soulshaper);
    RegisterSpellScript(spell_dh_voidsurge);
    RegisterSpellScript(spell_dh_focused_hatred_voidsurge);
    RegisterSpellScript(spell_dh_burning_blades_devourer);
    RegisterSpellScript(spell_dh_pursuit_of_angriness);

    // Vengeance Soul Fragments
    RegisterSpellScript(spell_dh_vengeance_shatter_soul);
    RegisterSpellScript(spell_dh_soul_cleave);
    RegisterSpellScript(spell_dh_soul_cleave_damage);

    // Aldrachi Reaver hero talents
    RegisterSpellScript(spell_dh_art_of_the_glaive);
    RegisterSpellScript(spell_dh_art_of_the_glaive_stacks);
    RegisterSpellScript(spell_dh_art_of_the_glaive_enabler);
    RegisterSpellScript(spell_dh_art_of_the_glaive_damage);
    RegisterSpellScript(spell_dh_reavers_glaive);
    RegisterSpellScript(spell_dh_rending_strike);
    RegisterSpellScript(spell_dh_glaive_flurry);
    RegisterSpellScript(spell_dh_warblades_hunger);
    RegisterSpellScript(spell_dh_warblades_hunger_felblade);
    RegisterSpellScriptWithArgs(spell_dh_broken_spirit, "spell_dh_broken_spirit_havoc", EFFECT_3);
    RegisterSpellScriptWithArgs(spell_dh_broken_spirit, "spell_dh_broken_spirit_vengeance", EFFECT_2);
    RegisterSpellScript(spell_dh_broken_spirit_the_hunt);
    RegisterSpellScript(spell_dh_incorruptible_spirit);
    RegisterSpellScript(spell_dh_preemptive_strike);
    RegisterSpellScript(spell_dh_preemptive_strike_damage);
    RegisterSpellScript(spell_dh_wounded_quarry);

    // Havoc talents
    RegisterSpellScript(spell_dh_essence_break_debuff);
    RegisterSpellScript(spell_dh_essence_break_extra_damage);
    RegisterSpellScript(spell_dh_relentless_onslaught);
    RegisterSpellScript(spell_dh_blind_fury);
    RegisterSpellScript(spell_dh_exergy);
    RegisterSpellScript(spell_dh_inertia);
    RegisterSpellScript(spell_dh_inertia_consume);
    RegisterSpellScript(spell_dh_unbound_chaos);
    RegisterSpellScript(spell_dh_unbound_chaos_damage);
    RegisterSpellScript(spell_dh_initiative);
    RegisterSpellScript(spell_dh_initiative_vengeful_retreat);
    RegisterSpellScript(spell_dh_soulscar);
    RegisterSpellScript(spell_dh_immolation_aura_initial_damage);
    RegisterSpellScript(spell_dh_ragefire);
    RegisterSpellScript(spell_dh_immolation_aura_havoc_talents);
    RegisterSpellScript(spell_dh_isolated_prey_eye_beam);
    RegisterSpellScript(spell_dh_chaotic_disposition);
    RegisterSpellScript(spell_dh_screaming_brutality);
    RegisterSpellScript(spell_dh_screaming_brutality_slash);
    RegisterSpellScript(spell_dh_screaming_brutality_damage);
    RegisterSpellScript(spell_dh_furious_throws);
    RegisterSpellScript(spell_dh_glaive_tempest_talent);
    RegisterSpellScript(spell_dh_eternal_hunt);
    RegisterSpellScript(spell_dh_eternal_hunt_eye_beam);
    RegisterSpellScript(spell_dh_eternal_hunt_blade_dance);

    // Fel-Scarred
    RegisterSpellScript(spell_dh_demonsurge_talent);
    RegisterSpellScript(spell_dh_demonsurge);
    RegisterSpellScript(spell_dh_demonsurge_metamorphosis);
    RegisterSpellScript(spell_dh_demonsurge_form);
    RegisterSpellScript(spell_dh_demonsurge_demonic);
    RegisterSpellScript(spell_dh_demonsurge_damage);
    RegisterSpellScript(spell_dh_consuming_fire);
    RegisterSpellScript(spell_dh_burning_blades_havoc);
    RegisterSpellScript(spell_dh_set_fire_to_the_pain);
    RegisterSpellScript(spell_dh_undying_embers);
    RegisterSpellScript(spell_dh_untethered_fury);
    RegisterSpellScriptWithArgs(spell_dh_combat_opener, "spell_dh_felfire_fist", SPELL_DH_FELFIRE_FIST_TALENT, SPELL_DH_FELFIRE_FIST_IN_COMBAT_BUFF, SPELL_DH_FELFIRE_FIST_OUT_OF_COMBAT_BUFF);
    RegisterSpellScript(spell_dh_spirit_bomb);
    RegisterSpellScript(spell_dh_spirit_bomb_damage);
    RegisterSpellScript(spell_dh_frailty);
    RegisterSpellScript(spell_dh_frailty_heal);
    RegisterSpellScript(spell_dh_frailty_debuff);
    RegisterSpellScript(spell_dh_feed_the_demon);
    RegisterSpellScript(spell_dh_immolation_aura_vengeance_talents);
    RegisterSpellScript(spell_dh_burning_alive);
    RegisterSpellScript(spell_dh_revel_in_pain);
    RegisterSpellScript(spell_dh_ruinous_bulwark);
    RegisterSpellScript(spell_dh_infernal_strike_talents);
    RegisterSpellScript(spell_dh_metamorphosis_vengeance);
    RegisterSpellScript(spell_dh_vengeful_beast);
    RegisterSpellScript(spell_dh_meteoric_rise_vengeance);
}
