-- ============================================================
-- mod-rest-tent: Tienda de Campaña Experimental
-- ============================================================

-- -----------------------------------------------------------------
-- Item: Tienda de Campaña (ID 60000)
--
-- IMPORTANTE: spellid_1 = 3365 (Opening) es OBLIGATORIO.
-- El cliente WoW solo muestra "Usar" y envía CMSG_USE_ITEM cuando
-- el item tiene un spell con spelltrigger = 0 (Use). Sin este campo
-- el OnUse del script nunca se ejecuta.
-- El spell 3365 existe en el Spell.dbc estándar 3.3.5a y es inofensivo.
-- Como OnUse() retorna true, el spell 3365 nunca llega a ejecutarse.
-- -----------------------------------------------------------------
DELETE FROM `item_template` WHERE `entry` = 60000;
INSERT INTO `item_template`
    (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`,
     `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`,
     `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`,
     `MaxCount`, `stackable`, `ContainerSlots`,
     `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
     `bonding`, `description`, `ScriptName`)
VALUES
    (60000, 15, 0, -1, 'Tienda de Campaña Experimental', 20292,
     4, 0, 0, 1, 0, 0,
     0, -1, -1, 1, 0,
     1, 1, 0,
     3365, 0, 0, -1, 0, -1,
     0, 'Despliega una tienda de campaña que te permite descansar.', 'item_rest_tent');

-- -----------------------------------------------------------------
-- GameObject Template: Tienda de Descanso (ID 60001)
--
-- Type 5 = GAMEOBJECT_TYPE_GENERIC: objeto decorativo sin interacción.
-- Es el tipo correcto para un objeto que sólo existe en el mundo
-- y ejecuta lógica mediante OnUpdate del script.
-- -----------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` = 60001;
INSERT INTO `gameobject_template`
    (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`,
     `size`,
     `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`,
     `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
     `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`,
     `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`,
     `AIName`, `ScriptName`)
VALUES
    (60001, 5, 3251, 'Tienda de Descanso Activa', '', '', '',
     1.0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     '', 'go_rest_tent');

