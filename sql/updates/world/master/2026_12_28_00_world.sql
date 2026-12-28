-- Warrior: 12.1 class set bonuses
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_warr_arms_12_1_class_set_2pc', 'spell_warr_arms_12_1_class_set_4pc', 'spell_warr_concussive_slam', 'spell_warr_fury_12_1_class_set_2pc', 'spell_warr_fury_12_1_class_set_4pc', 'spell_warr_protection_12_1_class_set_ravager', 'spell_warr_protection_12_1_class_set_revenge', 'spell_warr_protection_12_1_class_set_shield_slam');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1464, 'spell_warr_arms_12_1_class_set_2pc'),
(1269383, 'spell_warr_arms_12_1_class_set_2pc'),
(1464, 'spell_warr_arms_12_1_class_set_4pc'),
(1269383, 'spell_warr_arms_12_1_class_set_4pc'),
(1300660, 'spell_warr_concussive_slam'),
(85288, 'spell_warr_fury_12_1_class_set_2pc'),
(335097, 'spell_warr_fury_12_1_class_set_2pc'),
(23881, 'spell_warr_fury_12_1_class_set_4pc'),
(335096, 'spell_warr_fury_12_1_class_set_4pc'),
(156287, 'spell_warr_protection_12_1_class_set_ravager'),
(6572, 'spell_warr_protection_12_1_class_set_revenge'),
(23922, 'spell_warr_protection_12_1_class_set_shield_slam');

DELETE FROM `spell_proc` WHERE `SpellId`=1296644;
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(1296644,0x00,4,0x02000004,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0); -- Warrior Arms 12.1 Class Set 4pc (Mortal Strike, Overpower)
