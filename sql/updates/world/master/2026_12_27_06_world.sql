-- Havoc Demon Hunter: Fel-Scarred hero talents
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_demonsurge_talent', 'spell_dh_demonsurge', 'spell_dh_demonsurge_metamorphosis', 'spell_dh_demonsurge_form', 'spell_dh_demonsurge_demonic', 'spell_dh_demonsurge_damage', 'spell_dh_consuming_fire', 'spell_dh_burning_blades_havoc', 'spell_dh_set_fire_to_the_pain', 'spell_dh_undying_embers', 'spell_dh_untethered_fury');
DELETE FROM `spell_script_names` WHERE `spell_id`=452497;
DELETE FROM `spell_script_names` WHERE `spell_id`=452416 AND `ScriptName`='spell_dh_focused_hatred_voidsurge';
DELETE FROM `spell_script_names` WHERE `spell_id`=198013 AND `ScriptName`='spell_dh_student_of_suffering';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(452402, 'spell_dh_demonsurge_talent'),
(201427, 'spell_dh_demonsurge'),
(210152, 'spell_dh_demonsurge'),
(452487, 'spell_dh_demonsurge'),
(452497, 'spell_dh_demonsurge'),
(191427, 'spell_dh_demonsurge_metamorphosis'),
(162264, 'spell_dh_demonsurge_form'),
(198013, 'spell_dh_demonsurge_demonic'),
(452497, 'spell_dh_demonsurge_demonic'),
(452416, 'spell_dh_demonsurge_damage'),
(452487, 'spell_dh_consuming_fire'),
(452408, 'spell_dh_burning_blades_havoc'),
(452406, 'spell_dh_set_fire_to_the_pain'),
(258920, 'spell_dh_undying_embers'),
(1241937, 'spell_dh_undying_embers'),
(452411, 'spell_dh_untethered_fury'),
(452416, 'spell_dh_focused_hatred_voidsurge'),
(198013, 'spell_dh_student_of_suffering'),
(452497, 'spell_dh_student_of_suffering'),
(452497, 'spell_dh_eye_beam'),
(452497, 'spell_dh_blind_fury'),
(452497, 'spell_dh_collective_anguish'),
(452497, 'spell_dh_cycle_of_hatred'),
(452497, 'spell_dh_demonic_havoc'),
(452497, 'spell_dh_eternal_hunt_eye_beam'),
(452497, 'spell_dh_furious_gaze');

-- Blocked hits count too, the default hit mask leaves them out
DELETE FROM `spell_proc` WHERE `SpellId` IN (258881, 428492, 452406, 452408);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(258881,0x00,107,0x00001000,0x00000040,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x2,0x0,0,100,0,0), -- Trail of Ruin
(428492,0x7C,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x2,0x0,0,100,0,0), -- Chaotic Disposition
(452406,0x7B,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x2,0x0,0,100,0,0), -- Set Fire to the Pain
(452408,0x00,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x2,0x0,0,100,0,0); -- Burning Blades
