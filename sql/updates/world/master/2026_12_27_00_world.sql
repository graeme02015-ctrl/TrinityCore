-- Devourer Demon Hunter: Void-Scarred hero talents
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_voidsurge', 'spell_dh_focused_hatred_voidsurge', 'spell_dh_burning_blades_devourer', 'spell_dh_pursuit_of_angriness');
DELETE FROM `spell_script_names` WHERE `spell_id`=473728 AND `ScriptName`='spell_dh_student_of_suffering';
DELETE FROM `spell_script_names` WHERE `spell_id`=1234195 AND `ScriptName`='spell_dh_wave_of_debilitation';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1245470, 'spell_dh_voidsurge'),
(1245483, 'spell_dh_voidsurge'),
(1259431, 'spell_dh_voidsurge'),
(1246160, 'spell_dh_focused_hatred_voidsurge'),
(1239127, 'spell_dh_burning_blades_devourer'),
(1245414, 'spell_dh_burning_blades_devourer'),
(337819, 'spell_dh_burning_blades_devourer'),
(452404, 'spell_dh_pursuit_of_angriness'),
(473728, 'spell_dh_student_of_suffering'),
(1234195, 'spell_dh_wave_of_debilitation');
