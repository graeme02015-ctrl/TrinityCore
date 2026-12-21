-- Void Ray damage while in Void Metamorphosis
DELETE FROM `spell_script_names` WHERE `spell_id`=1214595 AND `ScriptName`='spell_dh_focused_ray';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1214595, 'spell_dh_focused_ray');
