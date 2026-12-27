-- First Blood hits (Blade Dance and Death Sweep) and Trail of Ruin
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((206416, 'spell_dh_first_blood'), (188499, 'spell_dh_blade_dance'), (210152, 'spell_dh_blade_dance'), (199552, 'spell_dh_blade_dance_damage'), (200685, 'spell_dh_blade_dance_damage'), (210153, 'spell_dh_blade_dance_damage'), (210155, 'spell_dh_blade_dance_damage'), (391374, 'spell_dh_first_blood_damage'), (391378, 'spell_dh_first_blood_damage'), (393054, 'spell_dh_first_blood_damage'), (393055, 'spell_dh_first_blood_damage'), (391374, 'spell_dh_art_of_the_glaive_damage'), (391378, 'spell_dh_art_of_the_glaive_damage'), (393054, 'spell_dh_art_of_the_glaive_damage'), (393055, 'spell_dh_art_of_the_glaive_damage'), (391374, 'spell_dh_essence_break_extra_damage'), (391378, 'spell_dh_essence_break_extra_damage'), (393054, 'spell_dh_essence_break_extra_damage'), (393055, 'spell_dh_essence_break_extra_damage'), (391374, 'spell_dh_screaming_brutality_slash'), (391378, 'spell_dh_screaming_brutality_slash'), (393054, 'spell_dh_screaming_brutality_slash'), (393055, 'spell_dh_screaming_brutality_slash'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(206416, 'spell_dh_first_blood'),
(188499, 'spell_dh_blade_dance'),
(210152, 'spell_dh_blade_dance'),
(199552, 'spell_dh_blade_dance_damage'),
(200685, 'spell_dh_blade_dance_damage'),
(210153, 'spell_dh_blade_dance_damage'),
(210155, 'spell_dh_blade_dance_damage'),
(391374, 'spell_dh_first_blood_damage'),
(391378, 'spell_dh_first_blood_damage'),
(393054, 'spell_dh_first_blood_damage'),
(393055, 'spell_dh_first_blood_damage'),
(391374, 'spell_dh_art_of_the_glaive_damage'),
(391378, 'spell_dh_art_of_the_glaive_damage'),
(393054, 'spell_dh_art_of_the_glaive_damage'),
(393055, 'spell_dh_art_of_the_glaive_damage'),
(391374, 'spell_dh_essence_break_extra_damage'),
(391378, 'spell_dh_essence_break_extra_damage'),
(393054, 'spell_dh_essence_break_extra_damage'),
(393055, 'spell_dh_essence_break_extra_damage'),
(391374, 'spell_dh_screaming_brutality_slash'),
(391378, 'spell_dh_screaming_brutality_slash'),
(393054, 'spell_dh_screaming_brutality_slash'),
(393055, 'spell_dh_screaming_brutality_slash');

DELETE FROM `spell_proc` WHERE `SpellId` IN (258881);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(258881,0x00,107,0x00001000,0x00000040,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x0,0x2,0x0,0,100,0,0); -- Trail of Ruin
