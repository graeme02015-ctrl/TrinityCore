-- Demon Hunter: Chaos Brand, Impending Apocalypse and Soulshaper
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dh_chaos_brand', 'spell_dh_chaos_brand_debuff', 'spell_dh_impending_apocalypse', 'spell_dh_soulshaper');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255260, 'spell_dh_chaos_brand'),
(1490, 'spell_dh_chaos_brand_debuff'),
(1221162, 'spell_dh_impending_apocalypse'),
(1225823, 'spell_dh_soulshaper'),
(1225827, 'spell_dh_soulshaper'),
(1245455, 'spell_dh_soulshaper'),
(1279200, 'spell_dh_soulshaper');
