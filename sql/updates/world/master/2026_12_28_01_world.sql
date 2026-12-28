-- Arms Warrior: Dreadnaught does not damage the target struck by Overpower
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_warr_dreadnaught_damage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(315961, 'spell_warr_dreadnaught_damage');
