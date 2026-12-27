-- Fel Rush: dash and damage are scripted now, remove old workarounds that also moved the player
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (195072, 344865, 197922, 197923, 192611, -197922, -197923);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dh_fel_rush_havoc';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(195072, 'spell_dh_fel_rush_havoc');
