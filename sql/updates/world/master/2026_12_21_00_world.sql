-- Devourer Demon Hunter: soul fragments and the Void Metamorphosis loop

-- Make sure the core's Soul Fragment scripts are bound (same rows as sql/old/12.x/world/26021_2026_09_09/2026_02_28_02_world.sql)
DELETE FROM `areatrigger_create_properties` WHERE `IsCustom`=0 AND `Id`=36671;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ShapeData6`, `ShapeData7`, `ScriptName`, `VerifiedBuild`) VALUES
(36671, 0, 38618, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 20000, 0, 0, 4, 4, 0, 0, 0, 0, 0, 0, 'at_dh_shattered_souls_devourer', 65727); -- Spell: 1223412 (Soul Fragment)

DELETE FROM `areatrigger_template` WHERE `IsCustom`=0 AND `Id`=38618;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `VerifiedBuild`) VALUES
(38618, 0, 65727);

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_shattered_souls_devourer', 'spell_dh_shattered_souls_devourer_trigger', 'spell_dh_shattered_souls_devourer_dummy');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1227619, 'spell_dh_shattered_souls_devourer'),
(1223445, 'spell_dh_shattered_souls_devourer_trigger'),
(1223448, 'spell_dh_shattered_souls_devourer_trigger'),
(1223450, 'spell_dh_shattered_souls_devourer_dummy');

-- Remove bindings left behind by the old "DH fixes" custom SQL, if it was ever run: those scripts are not in this core
DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_dh_annihilation','spell_dh_awaken_the_demon','spell_dh_blade_turning','spell_dh_bloodlet','spell_dh_chaos_cleave',
'spell_dh_chaos_strike_energize','spell_dh_collapsing_star_counter','spell_dh_collapsing_star_passive','spell_dh_consume_soul_missile',
'spell_dh_darkness_absorb','spell_dh_demonic_infusion','spell_dh_doomsayer_buff','spell_dh_doomsayer_passive','spell_dh_emptiness_buff',
'spell_dh_eradicate_damage','spell_dh_eye_of_leotheras','spell_dh_feast_of_souls_tracker','spell_dh_fel_barrage','spell_dh_fel_barrage_aura',
'spell_dh_fel_barrage_damage','spell_dh_fel_devastation_damage','spell_dh_fel_eruption','spell_dh_fel_lance','spell_dh_fel_rush',
'spell_dh_fel_rush_damage','spell_dh_fel_rush_dash','spell_dh_fel_rush_dash_ground','spell_dh_fel_rush_specless','spell_dh_fracture',
'spell_dh_frailty','spell_dh_hungering_slash_passive','spell_dh_immolation_aura','spell_dh_immolation_aura_damage','spell_dh_infernal_strike',
'spell_dh_intimidated','spell_dh_jagged_spikes','spell_dh_mana_break','spell_dh_master_of_the_glaive','spell_dh_metamorphosis',
'spell_dh_metamorphosis_buffs','spell_dh_midnight_passive','spell_dh_nemesis','spell_dh_nether_bond','spell_dh_nether_bond_periodic',
'spell_dh_pain','spell_dh_prepared','spell_dh_rain_from_above','spell_dh_razor_spikes','spell_dh_reverse_magic','spell_dh_shear_proc',
'spell_dh_solitude','spell_dh_soul_barrier','spell_dh_soul_cleave','spell_dh_soul_cleave_damage','spell_dh_soul_fragment_heals',
'spell_dh_spirit_bomb','spell_dh_the_hunt_damage','spell_dh_trail_of_ruin','spell_dh_unending_hatred','spell_dh_void_metamorphosis_counter',
'spell_dh_void_metamorphosis_passive','spell_dh_voidfall_meteor_damage','spell_dh_voidfall_passive');
DELETE FROM `spell_proc` WHERE `SpellId` IN (1253676, 1265768, 1253304);
DELETE FROM `areatrigger_scripts` WHERE `ScriptName` IN ('at_dh_mana_rift', 'at_dh_demonic_trample');
DELETE FROM `areatrigger_create_properties` WHERE `IsCustom`=1 AND `ScriptName`='at_dh_demonic_trample';

-- Void Metamorphosis loop
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_devourer_soul_consumed', 'spell_dh_void_metamorphosis', 'spell_dh_void_metamorphosis_buff',
'spell_dh_collapsing_star', 'spell_dh_devour', 'spell_dh_entropy', 'spell_dh_emptiness', 'spell_dh_midnight_crit_scaling');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1223628, 'spell_dh_devourer_soul_consumed'),
(1217605, 'spell_dh_void_metamorphosis'),
(1217607, 'spell_dh_void_metamorphosis_buff'),
(1221150, 'spell_dh_collapsing_star'),
(1217610, 'spell_dh_devour'),
(1261684, 'spell_dh_entropy'),
(1242504, 'spell_dh_emptiness'),
(1250088, 'spell_dh_midnight_crit_scaling');
