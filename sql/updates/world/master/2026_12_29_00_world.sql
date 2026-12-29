-- Rogue: all specializations and hero talents

DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_rog_acrobatic_strikes',
'spell_rog_adrenaline_rush',
'spell_rog_airborne_irritant',
'spell_rog_airborne_irritant_target_selection',
'spell_rog_alacrity',
'spell_rog_always_poisons',
'spell_rog_ambush',
'spell_rog_backstab',
'spell_rog_between_the_eyes',
'spell_rog_black_powder',
'spell_rog_blackjack',
'spell_rog_blade_flurry',
'spell_rog_blade_rush',
'spell_rog_blade_rush_damage',
'spell_rog_caustic_spatter',
'spell_rog_caustic_spatter_damage',
'spell_rog_cheap_shot',
'spell_rog_cheat_death',
'spell_rog_cloaked_in_shadows',
'spell_rog_coup_de_grace',
'spell_rog_coup_de_grace_shadow',
'spell_rog_crimson_tempest',
'spell_rog_crimson_vial',
'spell_rog_damage',
'spell_rog_damage_trigger',
'spell_rog_danger_sense',
'spell_rog_dashing_scoundrel',
'spell_rog_deadly_poison',
'spell_rog_deadly_pursuit',
'spell_rog_deathmark',
'spell_rog_deepening_shadows',
'spell_rog_deft_maneuvers',
'spell_rog_devious_distractions',
'spell_rog_dispatch',
'spell_rog_dragon_tempered_blades',
'spell_rog_envenom',
'spell_rog_escalating_blade',
'spell_rog_eviscerate',
'spell_rog_fan_of_knives',
'spell_rog_fatebound_coin_heads',
'spell_rog_find_weakness',
'spell_rog_flickerstrike',
'spell_rog_garrote',
'spell_rog_goremaws_bite',
'spell_rog_goremaws_bite_finisher',
'spell_rog_grand_melee',
'spell_rog_grappling_hook',
'spell_rog_hand_of_fate',
'spell_rog_honor_among_thieves',
'spell_rog_improved_garrote',
'spell_rog_improved_garrote_damage',
'spell_rog_improved_shiv',
'spell_rog_inexorable_march',
'spell_rog_keep_it_rolling',
'spell_rog_kidney_shot',
'spell_rog_killing_spree',
'spell_rog_killing_spree_aura',
'spell_rog_kingsbane',
'spell_rog_leeching_poison',
'spell_rog_lingering_darkness',
'spell_rog_lingering_shadow',
'spell_rog_lucky_coin',
'spell_rog_mark_for_death',
'spell_rog_mass_casualty',
'spell_rog_mastery_main_gauche',
'spell_rog_mutilate',
'spell_rog_mutilate_strike',
'spell_rog_night_terrors',
'spell_rog_periodic_damage',
'spell_rog_pickpocket',
'spell_rog_pistol_shot',
'spell_rog_poisoned_knife',
'spell_rog_premeditation',
'spell_rog_premeditation_proc',
'spell_rog_preparation',
'spell_rog_prey_on_the_weak',
'spell_rog_regicides_reward',
'spell_rog_restless_blades',
'spell_rog_roll_the_bones',
'spell_rog_rupture',
'spell_rog_ruthlessness',
'spell_rog_secret_technique',
'spell_rog_secret_technique_damage',
'spell_rog_shadow_blades',
'spell_rog_shadow_dance',
'spell_rog_shadow_focus',
'spell_rog_shadowstep',
'spell_rog_shadowstrike',
'spell_rog_shiv',
'spell_rog_shot_in_the_dark',
'spell_rog_shot_in_the_dark_buff',
'spell_rog_shuriken_storm',
'spell_rog_shuriken_tornado',
'spell_rog_shuriken_toss',
'spell_rog_single_target_cleave',
'spell_rog_sinister_strike',
'spell_rog_slice_and_dice',
'spell_rog_soothing_darkness',
'spell_rog_specialization',
'spell_rog_stealth',
'spell_rog_subterfuge',
'spell_rog_swift_slasher',
'spell_rog_symbols_of_death',
'spell_rog_tempted_fate',
'spell_rog_the_first_dance',
'spell_rog_thistle_tea',
'spell_rog_thousand_cuts',
'spell_rog_tricks_of_the_trade',
'spell_rog_tricks_of_the_trade_aura',
'spell_rog_tricks_of_the_trade_proc',
'spell_rog_turn_the_tables',
'spell_rog_turn_the_tables_periodic_check',
'spell_rog_unseen_blade',
'spell_rog_vanish',
'spell_rog_vanish_aura',
'spell_rog_vanish_stealth',
'spell_rog_venomous_wounds',
'spell_rog_weapon_poison');

INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(13750,'spell_rog_adrenaline_rush'),
(2094,'spell_rog_airborne_irritant'),
(427773,'spell_rog_airborne_irritant_target_selection'),
(193539,'spell_rog_alacrity'),
(185565,'spell_rog_always_poisons'),
(1265795,'spell_rog_always_poisons'),
(8676,'spell_rog_ambush'),
(430023,'spell_rog_ambush'),
(53,'spell_rog_backstab'),
(200758,'spell_rog_backstab'),
(315341,'spell_rog_between_the_eyes'),
(319175,'spell_rog_black_powder'),
(2094,'spell_rog_blackjack'),
(6770,'spell_rog_blackjack'),
(13877,'spell_rog_blade_flurry'),
(271877,'spell_rog_blade_rush'),
(271881,'spell_rog_blade_rush_damage'),
(421976,'spell_rog_caustic_spatter'),
(421979,'spell_rog_caustic_spatter_damage'),
(1833,'spell_rog_cheap_shot'),
(31230,'spell_rog_cheat_death'),
(1856,'spell_rog_cloaked_in_shadows'),
(441776,'spell_rog_coup_de_grace'),
(462241,'spell_rog_coup_de_grace_shadow'),
(462242,'spell_rog_coup_de_grace_shadow'),
(462243,'spell_rog_coup_de_grace_shadow'),
(1247227,'spell_rog_crimson_tempest'),
(185311,'spell_rog_crimson_vial'),
(53,'spell_rog_damage'),
(2098,'spell_rog_damage'),
(5374,'spell_rog_damage'),
(5938,'spell_rog_damage'),
(8676,'spell_rog_damage'),
(8680,'spell_rog_damage'),
(22482,'spell_rog_damage'),
(27576,'spell_rog_damage'),
(32645,'spell_rog_damage'),
(51723,'spell_rog_damage'),
(57841,'spell_rog_damage'),
(57842,'spell_rog_damage'),
(86392,'spell_rog_damage'),
(113780,'spell_rog_damage'),
(114014,'spell_rog_damage'),
(185438,'spell_rog_damage'),
(185565,'spell_rog_damage'),
(185763,'spell_rog_damage'),
(193315,'spell_rog_damage'),
(196819,'spell_rog_damage'),
(197834,'spell_rog_damage'),
(197835,'spell_rog_damage'),
(200758,'spell_rog_damage'),
(255546,'spell_rog_damage'),
(271881,'spell_rog_damage'),
(279043,'spell_rog_damage'),
(280720,'spell_rog_damage'),
(282449,'spell_rog_damage'),
(315341,'spell_rog_damage'),
(315585,'spell_rog_damage'),
(319175,'spell_rog_damage'),
(319190,'spell_rog_damage'),
(328082,'spell_rog_damage'),
(331850,'spell_rog_damage'),
(383414,'spell_rog_damage'),
(385627,'spell_rog_damage'),
(386081,'spell_rog_damage'),
(421979,'spell_rog_damage'),
(426592,'spell_rog_damage'),
(429951,'spell_rog_damage'),
(430023,'spell_rog_damage'),
(441144,'spell_rog_damage'),
(452538,'spell_rog_damage'),
(457157,'spell_rog_damage'),
(457193,'spell_rog_damage'),
(457236,'spell_rog_damage'),
(459497,'spell_rog_damage'),
(462140,'spell_rog_damage'),
(462239,'spell_rog_damage'),
(462240,'spell_rog_damage'),
(462241,'spell_rog_damage'),
(462242,'spell_rog_damage'),
(462243,'spell_rog_damage'),
(462244,'spell_rog_damage'),
(462247,'spell_rog_damage'),
(462248,'spell_rog_damage'),
(470672,'spell_rog_damage'),
(1247227,'spell_rog_damage'),
(1250216,'spell_rog_damage'),
(1264397,'spell_rog_damage'),
(1265794,'spell_rog_damage'),
(1265795,'spell_rog_damage'),
(1265918,'spell_rog_damage'),
(1269205,'spell_rog_damage'),
(1269209,'spell_rog_damage'),
(1269214,'spell_rog_damage'),
(1269217,'spell_rog_damage'),
(1269336,'spell_rog_damage'),
(1269340,'spell_rog_damage'),
(1269343,'spell_rog_damage'),
(1269560,'spell_rog_damage'),
(1269565,'spell_rog_damage'),
(1273061,'spell_rog_damage'),
(1309309,'spell_rog_damage'),
(1329,'spell_rog_damage_trigger'),
(51690,'spell_rog_damage_trigger'),
(280719,'spell_rog_damage_trigger'),
(426591,'spell_rog_damage_trigger'),
(441776,'spell_rog_damage_trigger'),
(1267220,'spell_rog_danger_sense'),
(2823,'spell_rog_dashing_scoundrel'),
(8679,'spell_rog_dashing_scoundrel'),
(315584,'spell_rog_dashing_scoundrel'),
(381664,'spell_rog_dashing_scoundrel'),
(2818,'spell_rog_deadly_poison'),
(1259613,'spell_rog_deadly_pursuit'),
(360194,'spell_rog_deathmark'),
(1271702,'spell_rog_deepening_shadows'),
(429951,'spell_rog_deft_maneuvers'),
(57841,'spell_rog_devious_distractions'),
(280720,'spell_rog_devious_distractions'),
(282449,'spell_rog_devious_distractions'),
(2098,'spell_rog_dispatch'),
(381801,'spell_rog_dragon_tempered_blades'),
(32645,'spell_rog_envenom'),
(441786,'spell_rog_escalating_blade'),
(196819,'spell_rog_eviscerate'),
(51723,'spell_rog_fan_of_knives'),
(452923,'spell_rog_fatebound_coin_heads'),
(1264521,'spell_rog_find_weakness'),
(441359,'spell_rog_flickerstrike'),
(703,'spell_rog_garrote'),
(426591,'spell_rog_goremaws_bite'),
(1309309,'spell_rog_goremaws_bite_finisher'),
(195457,'spell_rog_grappling_hook'),
(452536,'spell_rog_hand_of_fate'),
(198031,'spell_rog_honor_among_thieves'),
(452917,'spell_rog_inexorable_march'),
(452923,'spell_rog_inexorable_march'),
(381989,'spell_rog_keep_it_rolling'),
(408,'spell_rog_kidney_shot'),
(51690,'spell_rog_killing_spree'),
(385627,'spell_rog_kingsbane'),
(2823,'spell_rog_leeching_poison'),
(8679,'spell_rog_leeching_poison'),
(315584,'spell_rog_leeching_poison'),
(381664,'spell_rog_leeching_poison'),
(457273,'spell_rog_lingering_darkness'),
(385960,'spell_rog_lingering_shadow'),
(1248971,'spell_rog_lucky_coin'),
(1293340,'spell_rog_mark_for_death'),
(1273061,'spell_rog_mass_casualty'),
(76806,'spell_rog_mastery_main_gauche'),
(1329,'spell_rog_mutilate'),
(5374,'spell_rog_mutilate_strike'),
(27576,'spell_rog_mutilate_strike'),
(197835,'spell_rog_night_terrors'),
(703,'spell_rog_periodic_damage'),
(1943,'spell_rog_periodic_damage'),
(2818,'spell_rog_periodic_damage'),
(360194,'spell_rog_periodic_damage'),
(381628,'spell_rog_periodic_damage'),
(385627,'spell_rog_periodic_damage'),
(394021,'spell_rog_periodic_damage'),
(426593,'spell_rog_periodic_damage'),
(921,'spell_rog_pickpocket'),
(185763,'spell_rog_pistol_shot'),
(1277933,'spell_rog_preparation'),
(408,'spell_rog_prey_on_the_weak'),
(1833,'spell_rog_prey_on_the_weak'),
(1250331,'spell_rog_regicides_reward'),
(1214909,'spell_rog_roll_the_bones'),
(1943,'spell_rog_rupture'),
(280719,'spell_rog_secret_technique'),
(280720,'spell_rog_secret_technique_damage'),
(282449,'spell_rog_secret_technique_damage'),
(1269560,'spell_rog_secret_technique_damage'),
(121471,'spell_rog_shadow_blades'),
(185313,'spell_rog_shadow_dance'),
(36554,'spell_rog_shadowstep'),
(185438,'spell_rog_shadowstrike'),
(5938,'spell_rog_shiv'),
(197835,'spell_rog_shuriken_storm'),
(114014,'spell_rog_shuriken_toss'),
(22482,'spell_rog_single_target_cleave'),
(459497,'spell_rog_single_target_cleave'),
(193315,'spell_rog_sinister_strike'),
(315496,'spell_rog_slice_and_dice'),
(1856,'spell_rog_soothing_darkness'),
(137035,'spell_rog_specialization'),
(137036,'spell_rog_specialization'),
(137037,'spell_rog_specialization'),
(1784,'spell_rog_stealth'),
(115191,'spell_rog_stealth'),
(115192,'spell_rog_subterfuge'),
(381988,'spell_rog_swift_slasher'),
(454286,'spell_rog_tempted_fate'),
(382505,'spell_rog_the_first_dance'),
(381623,'spell_rog_thistle_tea'),
(441346,'spell_rog_thousand_cuts'),
(57934,'spell_rog_tricks_of_the_trade'),
(59628,'spell_rog_tricks_of_the_trade_proc'),
(198020,'spell_rog_turn_the_tables'),
(198023,'spell_rog_turn_the_tables_periodic_check'),
(441144,'spell_rog_unseen_blade'),
(1856,'spell_rog_vanish'),
(11327,'spell_rog_vanish_stealth'),
(2823,'spell_rog_weapon_poison'),
(3408,'spell_rog_weapon_poison'),
(5761,'spell_rog_weapon_poison'),
(8679,'spell_rog_weapon_poison'),
(315584,'spell_rog_weapon_poison'),
(381637,'spell_rog_weapon_poison'),
(381664,'spell_rog_weapon_poison');

DELETE FROM `spell_proc` WHERE `SpellId` IN (2823,3408,5761,8679,13877,14161,14190,35551,51690,58423,79134,91023,121153,121471,137035,137036,137037,193537,193539,195627,196911,196912,255544,256170,256171,315584,319949,343173,381637,381664,381673,381828,381846,382015,382245,382506,382517,382518,382528,383281,385627,385727,385960,386270,394203,421976,423136,428486,441146,441263,441346,441359,441367,441640,452536,455072,455143,457052,457054,457055,457062,457067,457167,457333,470671,1248775,1248970,1250318,1259485,1259486,1259612,1264297,1265387,1265862,1265863,1265935,1265952,1281468,1293135,1293138,1296589,1301405,1309274);
INSERT INTO `spell_proc` (`SpellId`,`SchoolMask`,`SpellFamilyName`,`SpellFamilyMask0`,`SpellFamilyMask1`,`SpellFamilyMask2`,`SpellFamilyMask3`,`ProcFlags`,`ProcFlags2`,`SpellTypeMask`,`SpellPhaseMask`,`HitMask`,`AttributesMask`,`DisableEffectsMask`,`ProcsPerMinute`,`Chance`,`Cooldown`,`Charges`) VALUES
(2823,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Deadly Poison (handled by a script)
(3408,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Crippling Poison (handled by a script)
(5761,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Numbing Poison (handled by a script)
(8679,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Wound Poison (handled by a script)
(13877,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Blade Flurry (handled by scripts)
(14161,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Ruthlessness (handled by scripts)
(14190,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Seal Fate (handled by scripts)
(35551,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Fatal Flourish (handled by scripts)
(51690,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Killing Spree (handled by scripts)
(58423,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Relentless Strikes (handled by scripts)
(79134,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Venomous Wounds (handled by scripts)
(91023,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Find Weakness (handled by scripts)
(121153,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Blindside (handled by scripts)
(121471,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Shadow Blades (handled by scripts)
(137035,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x51156,0x0,0x1,0x2,0x0,0x2,0x0,0,100,0,0), -- Subtlety Rogue (state of the specialization)
(137036,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x51156,0x0,0x1,0x2,0x0,0x2,0x0,0,100,0,0), -- Outlaw Rogue (state of the specialization)
(137037,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x51156,0x0,0x1,0x2,0x0,0x2,0x0,0,100,0,0), -- Assassination Rogue (state of the specialization)
(193537,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Weaponmaster (handled by scripts)
(193539,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Alacrity (handled by scripts)
(195627,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Opportunity (handled by scripts)
(196911,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Shadow Techniques (handled by scripts)
(196912,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Shadow Techniques (handled by scripts)
(255544,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Poison Bomb (handled by scripts)
(256170,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Loaded Dice (handled by scripts)
(256171,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Loaded Dice (handled by scripts)
(315584,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Instant Poison (handled by a script)
(319949,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Improved Backstab (handled by scripts)
(343173,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Premeditation (handled by scripts)
(381637,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Atrophic Poison (handled by a script)
(381664,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x11114,0x0,0x1,0x2,0x0,0x2,0x0,0,0,0,0), -- Amplifying Poison (handled by a script)
(381673,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Doomblade (handled by scripts)
(381828,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Ace Up Your Sleeve (handled by scripts)
(381846,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Fan the Hammer (handled by scripts)
(382015,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- The Rotten (handled by scripts)
(382245,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Cold Blooded Killer (handled by scripts)
(382506,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Replicating Shadows (handled by scripts)
(382517,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Deeper Daggers (handled by scripts)
(382518,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Perforated Veins (handled by scripts)
(382528,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Danse Macabre (handled by scripts)
(383281,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Hidden Opportunity (handled by scripts)
(385627,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Kingsbane (handled by scripts)
(385727,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Silent Storm (handled by scripts)
(385960,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Lingering Shadow (handled by scripts)
(386270,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Audacity (handled by scripts)
(394203,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- The Rotten (handled by scripts)
(421976,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Caustic Spatter (handled by scripts)
(423136,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Sudden Demise (handled by scripts)
(428486,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Exhilarating Execution (handled by scripts)
(441146,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Unseen Blade (handled by scripts)
(441263,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Devious Distractions (handled by scripts)
(441346,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x4,0x0,0x1,0x2,0x0,0x0,0x0,4.5,0,0,0), -- Thousand Cuts (autoattacks)
(441367,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Nimble Flurry (handled by scripts)
(441640,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Smokescreen (handled by scripts)
(452536,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Hand of Fate (handled by scripts)
(455072,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Rapid Injection (handled by scripts)
(455143,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Acrobatic Strikes (handled by scripts)
(457052,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Deathstalker's Mark (handled by scripts)
(457054,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Hunt Them Down (handled by scripts)
(457055,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Singular Focus (handled by scripts)
(457062,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Symbolic Victory (handled by scripts)
(457067,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Momentum of Despair (handled by scripts)
(457167,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Symbolic Victory (handled by scripts)
(457333,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Death's Arrival (handled by scripts)
(470671,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Echoing Reprimand (handled by scripts)
(1248775,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Unshakeable Drive (handled by scripts)
(1248970,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Lucky Coin (handled by scripts)
(1250318,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Poisoner's Drive (handled by scripts)
(1259485,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Zero In (handled by scripts)
(1259486,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Zero In (handled by scripts)
(1259612,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Deadly Pursuit (handled by scripts)
(1264297,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Cold Blood (handled by scripts)
(1265387,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Implacable (handled by scripts)
(1265862,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Gravedigger (handled by scripts)
(1265863,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Gravedigger (handled by scripts)
(1265935,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Gravedigger (handled by scripts)
(1265952,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Potent Powder (handled by scripts)
(1281468,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Umbral Edge (handled by scripts)
(1293135,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Sanguine Vial (handled by scripts)
(1293138,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Sanguine Vial (handled by scripts)
(1296589,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Rogue Outlaw 12.1 Class Set 4pc (handled by scripts)
(1301405,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Fang Strike (handled by scripts)
(1309274,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x0,0x0,0x0,0xFF,0,0,0,0), -- Goremaw's Bite (handled by scripts)
(441359,0,0,0x00000000,0x00000000,0x00000000,0x00000000,0x0,0x0,0x0,0x2,0x413,0x0,0x0,0,100,0,0); -- Flickerstrike

-- copied damage is already reduced by armor
DELETE FROM `spell_custom_attr` WHERE `entry` IN (22482,279043,386081,459497,421979,1309309,457236);
INSERT INTO `spell_custom_attr` (`entry`,`attributes`) VALUES
(22482,0x00008000),
(279043,0x00008000),
(386081,0x00008000),
(459497,0x00008000),
(421979,0x00008000),
(1309309,0x00008000),
(457236,0x00008000);

-- how many weapon poisons can be active is decided by a script
DELETE FROM `spell_group` WHERE `id` IN (1500,1501) AND `spell_id` IN (2823,3408,5761,8679,315584,381637,381664);
DELETE FROM `spell_group_stack_rules` WHERE `group_id` IN (1500,1501);
