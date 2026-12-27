-- Fel Rush: return to normal speed when the dash ends in the air
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dh_fel_rush_momentum';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(197922, 'spell_dh_fel_rush_momentum'),
(197923, 'spell_dh_fel_rush_momentum');
