-- Devourer Soul Fragment: only the Demon Hunter that owns it can pick it up (same as all other Demon Hunter Soul Fragments)
UPDATE `areatrigger_template` SET `ActionSetFlags`=`ActionSetFlags`|1 WHERE `Id`=38618 AND `IsCustom`=0;
