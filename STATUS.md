# Estado del proyecto — HKPS2 prototipo v4

## Implementado
- Ocho habitaciones originales conectadas.
- Gráficos provisionales con primitivas gsKit.
- Movimiento, salto, doble salto desbloqueable, dash, ataque y vida.
- Enemigos patrulleros y guardián final.
- Soul, Focus, Geo, reliquias, puntos de control, reaparición y mapa.

## Última compilación automática

Compilación 94, commit `73755c9f071065b608b04a92c4e2dd86bb3f34b4`:
- Pruebas de lógica: PASS.
- AddressSanitizer y UndefinedBehaviorSanitizer: PASS.
- Compilación cruzada PS2DEV/gsKit con `-Wall -Wextra -Werror`: PASS.
- ELF de juego y ELF de diagnóstico: generados.
- ISO de juego y de diagnóstico: generadas y verificadas estructuralmente.
- Artefacto de CI: subido correctamente.

La modificación de esta compilación carga los módulos IOP ROM `SIO2MAN` y `PADMAN` antes de inicializar `libpad`.

## Prueba real conocida

Una compilación anterior del juego, probada en una PS2 Slim mediante OPL, no inició: OPL regresó al menú y quedó mostrando `Loading config...`. La compilación 94 aún no se probó en la consola. No hay una prueba de PCSX2 confirmada.

La compilación automatizada comprueba que el código compila y que los archivos están estructurados correctamente; no demuestra que el juego funcione en hardware.

## Pendiente
- Diagnosticar el retorno al menú de OPL.
- Probar la nueva compilación en PCSX2 y PS2.
- Confirmar respuesta del mando, modo de video, renderizado, transiciones y estabilidad.
- Medir la memoria máxima real EE/GS/IOP, pila, heap y DMA.
- Implementar audio, guardado, menús, animaciones y más contenido original.

## Alcance
Es un prototipo original de metroidvania para PS2, no una conversión completa del juego comercial Hollow Knight ni del proyecto de PS1.
