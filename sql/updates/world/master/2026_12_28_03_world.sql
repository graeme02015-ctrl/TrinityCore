-- Hunter: Stampede, the running beasts (values are not from retail, only the visual matters)
DELETE FROM `areatrigger_template` WHERE `Id`=9109013 AND `IsCustom`=1;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(9109013, 1, 0, 0, 0, 0);

DELETE FROM `areatrigger_create_properties` WHERE `Id`=5754 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `AnimId`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `VerifiedBuild`) VALUES
(5754, 0, 9109013, 1, 24, -1, 24, 0, 2, 2, 0);
