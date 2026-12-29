-- Remaining class gaps: Demon Hunter, Warrior, Hunter, Mage and Rogue
DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_dh_burning_wound',
'spell_dh_burning_wound_talent',
'spell_dh_chaos_nova',
'spell_dh_deflecting_dance',
'spell_dh_final_breath',
'spell_dh_first_in_last_out',
'spell_dh_voidrush',
'spell_hun_dark_chains',
'spell_hun_freezing_trap_stun',
'spell_hun_guardians_hide',
'spell_hun_intimidation',
'spell_hun_intimidation_guttural_roar',
'spell_hun_lunge',
'spell_hun_survival_of_the_fittest',
'spell_hun_tranquilizing_shot',
'spell_mage_arcane_intellect_bonus',
'spell_mage_fires_ire',
'spell_mage_inspired_intellect',
'spell_gen_track_pets');
DELETE FROM `spell_script_names` WHERE `spell_id`=1266301 AND `ScriptName`='spell_dh_shattered_restoration';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(391191,'spell_dh_burning_wound'),
(391189,'spell_dh_burning_wound_talent'),
(179057,'spell_dh_chaos_nova'),
(1234195,'spell_dh_chaos_nova'),
(188499,'spell_dh_deflecting_dance'),
(210152,'spell_dh_deflecting_dance'),
(198030,'spell_dh_final_breath'),
(1287949,'spell_dh_final_breath'),
(212105,'spell_dh_final_breath'),
(1213649,'spell_dh_final_breath'),
(1214595,'spell_dh_final_breath'),
(1266619,'spell_dh_first_in_last_out'),
(1266301,'spell_dh_shattered_restoration'),
(1245412,'spell_dh_voidrush'),
(1245483,'spell_dh_voidrush'),
(1246167,'spell_dh_voidrush'),
(1259431,'spell_dh_voidrush'),
(781,'spell_hun_dark_chains'),
(3355,'spell_hun_freezing_trap_stun'),
(1272094,'spell_hun_guardians_hide'),
(19577,'spell_hun_intimidation'),
(474421,'spell_hun_intimidation'),
(1258508,'spell_hun_intimidation_guttural_roar'),
(378934,'spell_hun_lunge'),
(264735,'spell_hun_survival_of_the_fittest'),
(19801,'spell_hun_tranquilizing_shot'),
(1459,'spell_mage_arcane_intellect_bonus'),
(450831,'spell_mage_fires_ire'),
(458437,'spell_mage_inspired_intellect'),
(1244920,'spell_gen_track_pets');

-- Felfire Haste (also Shift of Devourer), First In, Last Out (Fel Rush, Infernal Strike and Shift)
-- Last Stand (Shield Wall is reported as a melee ability)
DELETE FROM `spell_proc` WHERE `SpellId` IN (389846,1266497,1243659);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(389846,0x00,107,0x00000006,0x00000000,0x00000000,0x00000020,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0,0,0,0), -- Felfire Haste
(1266497,0x00,107,0x00000006,0x00000000,0x00000000,0x00000020,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0,0,0,0), -- First In, Last Out
(1243659,0x00,4,0x00002000,0x00000000,0x00000000,0x00000000,0x410,0x0,0x0,0x1,0x0,0x0,0x0,0,0,0,0); -- Last Stand

-- Havoc Metamorphosis: damage, stun and slow of the landing
UPDATE `jump_charge_params` SET `triggerSpellId`=200166 WHERE `id`=9;

-- Freezing Trap
UPDATE `areatrigger_create_properties` SET `ScriptName`='areatrigger_hun_freezing_trap' WHERE `Id`=4424 AND `IsCustom`=0;

-- Tar Trap, Flare, Angelic Feather and others: templates that some databases lack, without them the area is not created
INSERT IGNORE INTO `areatrigger_template` (`Id`,`IsCustom`,`Flags`,`ActionSetId`,`ActionSetFlags`,`VerifiedBuild`) VALUES
(3947,0,0,0,0,0),
(4020,0,0,0,0,0),
(4153,0,0,0,0,0),
(4678,0,0,0,0,0),
(4841,0,0,0,0,0),
(4983,0,0,0,0,0),
(5744,0,0,0,0,0);
