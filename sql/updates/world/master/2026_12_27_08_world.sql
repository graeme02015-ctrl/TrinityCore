-- Demon Hunter: Spirit Bomb, missing Vengeance talents and Annihilator for Vengeance
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_burning_alive', 'spell_dh_feed_the_demon', 'spell_dh_felfire_fist', 'spell_dh_frailty', 'spell_dh_frailty_debuff', 'spell_dh_frailty_heal', 'spell_dh_immolation_aura_vengeance_talents', 'spell_dh_infernal_strike_talents', 'spell_dh_metamorphosis_vengeance', 'spell_dh_meteoric_rise_vengeance', 'spell_dh_revel_in_pain', 'spell_dh_ruinous_bulwark', 'spell_dh_spirit_bomb', 'spell_dh_spirit_bomb_damage', 'spell_dh_vengeful_beast');
DELETE FROM `spell_script_names` WHERE `spell_id` IN (228478,247455,263642,1256306,1256617,1264130,1265751,1265759) AND `ScriptName` IN ('spell_dh_annihilator_consumed_by_script', 'spell_dh_catastrophe', 'spell_dh_otherworldly_focus', 'spell_dh_voidfall_builder', 'spell_dh_voidfall_spender', 'spell_dh_world_killer');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(228478, 'spell_dh_frailty'),
(204598, 'spell_dh_frailty'),
(247455, 'spell_dh_frailty'),
(391123, 'spell_dh_frailty_heal'),
(247456, 'spell_dh_frailty_debuff'),
(247454, 'spell_dh_spirit_bomb'),
(247455, 'spell_dh_spirit_bomb_damage'),
(218612, 'spell_dh_feed_the_demon'),
(258921, 'spell_dh_immolation_aura_vengeance_talents'),
(258922, 'spell_dh_immolation_aura_vengeance_talents'),
(207744, 'spell_dh_burning_alive'),
(207771, 'spell_dh_burning_alive'),
(343014, 'spell_dh_revel_in_pain'),
(212106, 'spell_dh_ruinous_bulwark'),
(333120, 'spell_dh_ruinous_bulwark'),
(389724, 'spell_dh_felfire_fist'),
(189110, 'spell_dh_infernal_strike_talents'),
(187827, 'spell_dh_metamorphosis_vengeance'),
(187827, 'spell_dh_vengeful_beast'),
(212084, 'spell_dh_meteoric_rise_vengeance'),
(263642, 'spell_dh_voidfall_builder'),
(228478, 'spell_dh_voidfall_spender'),
(1265751, 'spell_dh_annihilator_consumed_by_script'),
(1265759, 'spell_dh_annihilator_consumed_by_script'),
(1256306, 'spell_dh_catastrophe'),
(1256617, 'spell_dh_catastrophe'),
(1264130, 'spell_dh_catastrophe'),
(1256617, 'spell_dh_world_killer'),
(247455, 'spell_dh_otherworldly_focus'),
(1256306, 'spell_dh_otherworldly_focus'),
(1256617, 'spell_dh_otherworldly_focus'),
(1264130, 'spell_dh_otherworldly_focus');

DELETE FROM `spell_proc` WHERE `SpellId` IN (218612, 247456, 343014);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(218612,0x00,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x4,0x0,0x0,0x0,0x0,0x0,0,100,0,0), -- Feed the Demon
(247456,0x00,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x0,0x0,0,100,0,0), -- Frailty
(343014,0x04,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x1,0x2,0x443,0x0,0x0,0,100,0,0); -- Revel in Pain

-- Infernal Strike deals its damage on landing, unless something else already triggers it
UPDATE `jump_charge_params` SET `triggerSpellId`=189112 WHERE `id`=2 AND `triggerSpellId` IS NULL
  AND NOT EXISTS (SELECT 1 FROM `spell_linked_spell` WHERE `spell_trigger` IN (189110, 189111));
