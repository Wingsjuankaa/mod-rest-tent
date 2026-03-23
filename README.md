# Módulo: Tienda de Campaña Experimental (mod-rest-tent)

Este módulo permite a los jugadores desplegar una tienda de campaña en el mundo que otorga un bonus de experiencia descansada (**Rested XP**) mientras permanecen cerca de ella.

## Características:
- **Ítem de Uso:** Los jugadores usan un ítem para desplegar la tienda.
- **Bonus de Descanso:** Al estar cerca de la tienda, el jugador gana experiencia descansada como si estuviera en una posada o ciudad capital.
- **Despliegue Temporal:** La tienda permanece activa durante 5 minutos antes de desaparecer.
- **Efecto de Área:** Cualquier jugador dentro del área recuperará descanso aceleradamente.

## Instalación Manual (Base de Datos)

Para que el módulo funcione correctamente, es necesario insertar el ítem y el objeto en la base de datos `world`. Si el servidor no los importa automáticamente, ejecuta las siguientes consultas SQL:

### 1. Insertar el Ítem (Tienda de Campaña)
Este es el ítem que el jugador tendrá en su inventario para usar la tienda.
```sql
DELETE FROM `item_template` WHERE `entry` = 60000;
INSERT INTO `item_template`
    (`entry`, `class`, `subclass`, `name`, `displayid`, `Quality`, `Flags`, `spellid_1`, `spelltrigger_1`, `description`, `ScriptName`)
VALUES
    (60000, 15, 0, 'Tienda de Campaña Experimental', 20292, 4, 0, 5001, 0, 'Despliega una tienda de campaña cercana. Cualquier jugador dentro del area recuperara descanso acumulado aceleradamente. La tienda desaparece tras 5 minutos.', 'item_rest_tent');
```

### 2. Insertar el Objeto (Tienda de Descanso Activa)
Este es el objeto visual que aparece en el mundo cuando se usa el ítem.
```sql
DELETE FROM `gameobject_template` WHERE `entry` = 60001;
INSERT INTO `gameobject_template`
    (`entry`, `type`, `displayId`, `name`, `size`, `ScriptName`)
VALUES
    (60001, 5, 6141, 'Tienda de Descanso Activa', 1.0, 'go_rest_tent');
```

## Cómo usarlo en el juego:
1. Obtén el ítem mediante el comando: `.additem 60000`.
2. Haz clic derecho sobre el ítem en tu inventario.
3. Se desplegará una tienda a tus pies. Mientras estés cerca, tu retrato de personaje mostrará que estás en estado "Descansando" (Zzz).

## Créditos:
Desarrollado como un módulo experimental para AzerothCore.
