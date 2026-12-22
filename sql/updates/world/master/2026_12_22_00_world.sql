-- Devourer Demon Hunter: Annihilator hero talents
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_voidfall_builder', 'spell_dh_voidfall_spender', 'spell_dh_meteoric_rise',
'spell_dh_doomsayer', 'spell_dh_doomsayer_void_ray', 'spell_dh_annihilator_consumed_by_script', 'spell_dh_catastrophe', 'spell_dh_world_killer',
'spell_dh_otherworldly_focus');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(473662, 'spell_dh_voidfall_builder'),
(1217610, 'spell_dh_voidfall_builder'),
(1225826, 'spell_dh_voidfall_spender'),
(1226019, 'spell_dh_voidfall_spender'),
(1245453, 'spell_dh_voidfall_spender'),
(473728, 'spell_dh_meteoric_rise'),
(1253676, 'spell_dh_doomsayer'),
(473728, 'spell_dh_doomsayer_void_ray'),
(1256308, 'spell_dh_annihilator_consumed_by_script'),
(1264087, 'spell_dh_annihilator_consumed_by_script'),
(1265768, 'spell_dh_annihilator_consumed_by_script'),
(1256305, 'spell_dh_catastrophe'),
(1256619, 'spell_dh_catastrophe'),
(1264129, 'spell_dh_catastrophe'),
(1256619, 'spell_dh_world_killer'),
(1221162, 'spell_dh_otherworldly_focus'),
(1256305, 'spell_dh_otherworldly_focus'),
(1256619, 'spell_dh_otherworldly_focus'),
(1264129, 'spell_dh_otherworldly_focus');
