# Metroidvania PS2 — prototipo v4

**Estado:** el proyecto compila con PS2DEV y genera ELF e ISO verificadas estructuralmente. Una compilación anterior fue probada en una PS2 Slim con OPL y volvió al menú mostrando `Loading config...`; la compilación más reciente aún no ha sido probada en la consola. No es el Hollow Knight comercial completo ni un port terminado.

Este repositorio contiene un prototipo independiente para PS2, basado en una adaptación de una pequeña parte del proyecto fuente de PS1. El original usa un objetivo y APIs de PS1, por lo que su ejecutable no puede cargarse directamente como juego nativo de PS2. El paquete fuente tampoco contiene los recursos comerciales del juego.

El prototipo utiliza un explorador, áreas, enemigos, nombres y gráficos geométricos originales. No incorpora mapas, personajes, arte, música ni diálogos propietarios de Hollow Knight.

## Áreas

1. Mossway Outpost — recorrido inicial y primer enemigo.
2. Prism Grotto — plataformas elevadas y cristales.
3. Cinder Quarry — plataformas divididas, peligro del suelo y reliquia de doble salto.
4. Drowned Conservatory — pasarelas y vegetación.
5. Inverted Belfry — plataformas altas y reliquia Focus.
6. Frostglass Gallery — recorrido helado.
7. Ember Foundry — plataformas y peligro del suelo.
8. The Quiet Chasm — guardián final y final del prototipo.

## Controles

- Cruceta izquierda/derecha: moverse.
- Cruz: saltar.
- Cuadrado: ataque frontal.
- R1: dash.
- L1: Focus, que recupera una máscara gastando 3 de Soul después de obtener la reliquia.
- Select: mapa.
- Start: pausa.
- Caminar hasta una salida lateral: cambiar de área.

## Funciones implementadas

- Ocho habitaciones originales conectadas.
- Movimiento, salto, doble salto desbloqueable, dash y combate básico.
- Siete enemigos patrulleros y un guardián final.
- Soul, curación Focus, Geo y reliquias.
- Puntos de control, reaparición y mapa del mundo.
- Gráficos provisionales dibujados con primitivas de gsKit.

## Memoria

La RAM principal del Emotion Engine tiene un límite físico de 32 MiB. El presupuesto de 16 MiB reservado y el margen restante son límites de diseño, no mediciones del consumo máximo durante el juego. La compilación 94 midió 179.340 bytes de `.text`, 6.136 de `.data` y 27.424 de `.bss` (212.900 bytes en total para esas secciones). Esto no incluye el máximo de pila/heap ni todas las asignaciones de gsKit/DMA. Hace falta medir el uso real durante la ejecución.

## Pruebas automatizadas y compilación

El flujo de GitHub Actions ejecuta:
- Pruebas de lógica con GCC.
- AddressSanitizer y UndefinedBehaviorSanitizer.
- Comprobaciones de sintaxis de scripts.
- Compilación cruzada PS2DEV/gsKit con `-Wall -Wextra -Werror`.
- Generación y verificación estructural de la ISO del juego y de la ISO de diagnóstico.

La compilación 94 pasó todos esos pasos. **Eso no prueba que el juego arranque en una PS2.** Aún falta probar esta compilación en PCSX2 y en la consola física.

## ISO para OPL

El script `tools/make_iso.sh` coloca el ejecutable dentro de la ISO como `HKPS_000.01` y crea `SYSTEM.CNF` con la entrada:

```
BOOT2 = cdrom0:\\HKPS_000.01;1
```

El archivo ISO generado por CI se llama `HKPS2.iso`; el nombre externo del archivo puede cambiarse sin cambiar el nombre interno usado por `SYSTEM.CNF`. La verificación automática confirma ISO9660, los archivos de arranque, el encabezado ELF MIPS y la coincidencia entre el ELF incluido y el ELF independiente.

## Trabajo pendiente

- Diagnosticar el regreso al menú de OPL en la PS2 Slim.
- Probar arranque, mando, video, renderizado y estabilidad en PCSX2 y hardware.
- Medir picos reales de RAM EE, GS VRAM, DMA, pila e IOP.
- Incorporar audio, guardado, menús, animaciones y una campaña original más completa.

Consulta `PS2_BUILD_GUIDE.md`, `STATUS.md` y `TEST_REPORT.md` para el estado y los pasos de compilación.
