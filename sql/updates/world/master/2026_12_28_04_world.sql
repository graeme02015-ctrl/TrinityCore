-- Hunter: Fetch and the talents of the Spotting Eagle (Tenacious, Cunning)
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_hun_fetch','spell_hun_masters_call_eagle','spell_hun_tenacious');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(125050, 'spell_hun_fetch'),
(1241871, 'spell_hun_masters_call_eagle'),
(474456, 'spell_hun_tenacious');
