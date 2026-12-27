-- Remove the stand-ins used while Soar, Visage and Chosen Identity had no scripts:
-- Soar -> 40121/57403 (generic flight), Visage -> 68996 (worgen Two Forms), Chosen Identity -> 97709 (Altered Form)
DELETE FROM `spell_linked_spell` WHERE (`spell_trigger`=369536 AND `spell_effect` IN (40121, 57403))
 OR (`spell_trigger`=351239 AND `spell_effect`=68996)
 OR (`spell_trigger`=360022 AND `spell_effect`=97709)
 OR (`spell_trigger`=384590 AND `spell_effect`=-97709);

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dracthyr_visage', 'spell_dracthyr_visage_aura', 'spell_dracthyr_chosen_identity', 'spell_dracthyr_chosen_identity_periodic', 'spell_dracthyr_battle_visage', 'spell_dracthyr_soar');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(351239, 'spell_dracthyr_visage'),
(372014, 'spell_dracthyr_visage_aura'),
(360022, 'spell_dracthyr_chosen_identity'),
(403617, 'spell_dracthyr_chosen_identity_periodic'),
(1289789, 'spell_dracthyr_battle_visage'),
(369536, 'spell_dracthyr_soar');
