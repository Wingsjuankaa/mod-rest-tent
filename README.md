# MÃ³dulo: Tienda de CampaÃ±a Experimental (mod-rest-tent)

Este mÃ³dulo permite a los jugadores desplegar una tienda de campaÃ±a en el mundo que otorga un bonus de experiencia descansada (**Rested XP**) mientras permanecen cerca de ella.

## CaracterÃ­sticas:
- **Ãtem de Uso:** Los jugadores usan un Ã­tem para desplegar la tienda.
- **Bonus de Descanso:** Al estar cerca de la tienda, el jugador gana experiencia descansada como si estuviera en una posada o ciudad capital.
- **Despliegue Temporal:** La tienda permanece activa durante un tiempo determinado antes de desaparecer.

## InstalaciÃ³n Manual (Base de Datos)

Para que el mÃ³dulo funcione correctamente, es necesario insertar el Ã­tem y el objeto en la base de datos `world`. Si el servidor no los importa automÃ¡ticamente, ejecuta las siguientes consultas SQL:

### 1. Insertar el Ãtem (Tienda de CampaÃ±a)
Este es el Ã­tem que el jugador tendrÃ¡ en su inventario para usar la tienda.
```sql
DELETE FROM `item_template` WHERE `entry` = 60000;
INSERT INTO `item_template` 
    (`entry`, `class`, `subclass`, `name`, `displayid`, `Quality`, `Flags`, `spellid_1`, `spelltrigger_1`, `ScriptName`) 
VALUES 
    (60000, 15, 0, 'Tienda de CampaÃ±a Experimental', 20292, 4, 0, 3365, 0, 'item_rest_tent');
```

### 2. Insertar el Objeto (Tienda de Descanso Activa)
Este es el objeto visual que aparece en el mundo cuando se usa el Ã­tem.
```sql
DELETE FROM `gameobject_template` WHERE `entry` = 60001;
INSERT INTO `gameobject_template` 
    (`entry`, `type`, `displayId`, `name`, `size`, `ScriptName`) 
VALUES 
    (60001, 5, 3251, 'Tienda de Descanso Activa', 1.0, 'go_rest_tent');
```

## CÃ³mo usarlo en el juego:
1. ObtÃ©n el Ã­tem mediante el comando: `.additem 60000`.
2. Haz clic derecho sobre el Ã­tem en tu inventario.
3. Se desplegarÃ¡ una tienda a tus pies. Mientras estÃ©s cerca, tu retrato de personaje mostrarÃ¡ que estÃ¡s en estado "Descansando" (Zzz).

## CrÃ©ditos:
Desarrollado como un mÃ³dulo experimental para AzerothCore.
