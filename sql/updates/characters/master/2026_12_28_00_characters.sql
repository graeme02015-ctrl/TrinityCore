-- pets marked as favorite in the stable; safe to run more than once
SET @add_favorite = IF((SELECT COUNT(*) FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA`=DATABASE() AND `TABLE_NAME`='character_pet' AND `COLUMN_NAME`='favorite') = 0,
  'ALTER TABLE `character_pet` ADD `favorite` tinyint unsigned NOT NULL DEFAULT ''0'' AFTER `specialization`', 'DO 0');
PREPARE stmt FROM @add_favorite;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;
