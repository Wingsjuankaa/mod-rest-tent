-- ============================================================
-- mod-rest-tent: Tienda de Campaña Experimental
-- ============================================================

-- -----------------------------------------------------------------
-- Item: Tienda de Campaña (ID 60000)
--
-- spellid_1 = 5001:
--   Spell real del Spell.dbc 3.3.5a del CLIENTE.
--   Propiedades verificadas leyendo el DBC binario del cliente:
--     Attributes       = 0x0  → sin flags especiales, ACTIVO (no pasivo)
--     CastingTimeIndex = 1    → instantáneo (sin barra de casteo)
--     Targets          = 0    → sin cursor de targeting
--     Effect_1         = 3    → SPELL_EFFECT_DUMMY (sin efecto real)
--     ImplicitTargetA1 = 1    → TARGET_UNIT_CASTER (self-cast)
--     Description[0-15]= ""   → TODOS los locales vacíos (sin "Uso: X")
--     Sin override en spell_dbc del servidor
--
--   Al existir en el DBC del cliente y ser ACTIVO, el cliente envía
--   CMSG_USE_ITEM correctamente. Como OnUse() retorna true en C++,
--   el servidor NO ejecuta el spell; sólo invoca el hook OnItemUse.
--
--   Histórico de intentos fallidos:
--     3365   → "Opening": targeting cursor (requería seleccionar GO)
--     60002  → proto-drake WotLK: mostraba tooltip de proto-draco
--     200001 → no existe en DBC cliente: CMSG_USE_ITEM nunca enviado
--     1454   → "Life Tap": Attr=0x10000, funciona pero tiene descripción
--     831    → Attr=0x50, PASSIVE (0x40): cliente no envía CMSG_USE_ITEM
-- -----------------------------------------------------------------
DELETE FROM `spell_dbc` WHERE `ID` IN (60002, 200001);  -- limpiar intentos anteriores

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
     5001, 0, 0, -1, 0, -1,
     0, 'Despliega una tienda de campaña cercana. Cualquier jugador dentro del area recuperara descanso acumulado aceleradamente. La tienda desaparece tras 5 minutos.', 'item_rest_tent');

-- -----------------------------------------------------------------
-- GameObject Template: Tienda de Descanso (ID 60001)
--
-- Type 5 = GAMEOBJECT_TYPE_GENERIC: objeto decorativo sin interacción.
-- Es el tipo correcto para un objeto que sólo existe en el mundo
-- y ejecuta lógica mediante OnUpdate del script.
--
-- displayId = 6141: modelo "Souvenir Tent" (GO 180032 en el juego).
--   Verificado con: .gobject add 180032 → es una tienda de campaña real.
--   Cambiado desde displayId 3251 (planta) a 6141 (tienda).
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
    (60001, 5, 6141, 'Tienda de Descanso Activa', '', '', '',
     1.0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     0, 0, 0, 0, 0, 0,
     '', 'go_rest_tent');

