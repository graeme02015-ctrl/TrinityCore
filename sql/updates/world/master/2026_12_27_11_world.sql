-- Crashing Thunder: Rage and Barbaric Training bonus of Thunder Clap only for Fury
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_warr_crashing_thunder_talent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(436707, 'spell_warr_crashing_thunder_talent');
