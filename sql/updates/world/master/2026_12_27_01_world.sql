-- Vengeance Demon Hunter Soul Fragments and Aldrachi Reaver hero talents
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_vengeance_shatter_soul', 'spell_dh_soul_cleave', 'spell_dh_soul_cleave_damage', 'spell_dh_art_of_the_glaive', 'spell_dh_art_of_the_glaive_stacks', 'spell_dh_art_of_the_glaive_enabler', 'spell_dh_art_of_the_glaive_damage', 'spell_dh_reavers_glaive', 'spell_dh_rending_strike', 'spell_dh_glaive_flurry', 'spell_dh_warblades_hunger', 'spell_dh_warblades_hunger_felblade', 'spell_dh_broken_spirit_havoc', 'spell_dh_broken_spirit_vengeance', 'spell_dh_broken_spirit_the_hunt', 'spell_dh_incorruptible_spirit', 'spell_dh_preemptive_strike', 'spell_dh_preemptive_strike_damage', 'spell_dh_wounded_quarry');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(225919, 'spell_dh_vengeance_shatter_soul'),
(225921, 'spell_dh_vengeance_shatter_soul'),
(203782, 'spell_dh_vengeance_shatter_soul'),
(228477, 'spell_dh_soul_cleave'),
(228478, 'spell_dh_soul_cleave_damage'),
(442290, 'spell_dh_art_of_the_glaive'),
(444661, 'spell_dh_art_of_the_glaive_stacks'),
(370965, 'spell_dh_art_of_the_glaive_enabler'),
(390163, 'spell_dh_art_of_the_glaive_enabler'),
(199547, 'spell_dh_art_of_the_glaive_damage'),
(222031, 'spell_dh_art_of_the_glaive_damage'),
(201428, 'spell_dh_art_of_the_glaive_damage'),
(227518, 'spell_dh_art_of_the_glaive_damage'),
(199552, 'spell_dh_art_of_the_glaive_damage'),
(200685, 'spell_dh_art_of_the_glaive_damage'),
(210153, 'spell_dh_art_of_the_glaive_damage'),
(210155, 'spell_dh_art_of_the_glaive_damage'),
(225919, 'spell_dh_art_of_the_glaive_damage'),
(225921, 'spell_dh_art_of_the_glaive_damage'),
(203782, 'spell_dh_art_of_the_glaive_damage'),
(228478, 'spell_dh_art_of_the_glaive_damage'),
(442294, 'spell_dh_reavers_glaive'),
(1283344, 'spell_dh_reavers_glaive'),
(162794, 'spell_dh_rending_strike'),
(201427, 'spell_dh_rending_strike'),
(263642, 'spell_dh_rending_strike'),
(203782, 'spell_dh_rending_strike'),
(188499, 'spell_dh_glaive_flurry'),
(210152, 'spell_dh_glaive_flurry'),
(228477, 'spell_dh_glaive_flurry'),
(162794, 'spell_dh_warblades_hunger'),
(201427, 'spell_dh_warblades_hunger'),
(263642, 'spell_dh_warblades_hunger'),
(203782, 'spell_dh_warblades_hunger'),
(232893, 'spell_dh_warblades_hunger_felblade'),
(162794, 'spell_dh_broken_spirit_havoc'),
(201427, 'spell_dh_broken_spirit_havoc'),
(188499, 'spell_dh_broken_spirit_havoc'),
(210152, 'spell_dh_broken_spirit_havoc'),
(228477, 'spell_dh_broken_spirit_vengeance'),
(370966, 'spell_dh_broken_spirit_the_hunt'),
(442736, 'spell_dh_incorruptible_spirit'),
(337819, 'spell_dh_preemptive_strike'),
(346665, 'spell_dh_preemptive_strike'),
(442294, 'spell_dh_preemptive_strike'),
(1283344, 'spell_dh_preemptive_strike'),
(444979, 'spell_dh_preemptive_strike_damage'),
(442806, 'spell_dh_wounded_quarry');

DELETE FROM `spell_proc` WHERE `SpellId` IN (442290, 442502, 442736, 442806);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(442290,0x00,107,0x00100000,0x00000000,0x00000000,0x00000000,0x4000,0x0,0x2,0x2,0x0,0x2,0x0,0,100,0,0), -- Art of the Glaive
(442502,0x00,107,0x00100000,0x00000000,0x00000000,0x00000000,0x4000,0x0,0x2,0x2,0x0,0x2,0x0,0,100,0,0), -- Warblade's Hunger
(442736,0x00,107,0x00100000,0x00000000,0x00000000,0x00000000,0x4000,0x0,0x2,0x2,0x0,0x2,0x0,0,100,0,0), -- Incorruptible Spirit
(442806,0x01,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x0,0x2,0x0,0,100,0,0); -- Wounded Quarry
