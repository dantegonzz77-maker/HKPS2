# Hoja de ruta restante

El prototipo v4 es una pequeña adaptación original para PS2, no un port completo del juego comercial ni una conversión directa del ejecutable PS1.

## Infraestructura ya completada

1. Entorno PS2DEV/PS2SDK y gsKit en GitHub Actions.
2. Compilación de los módulos C para Emotion Engine.
3. Generación de ELF de juego y diagnóstico.
4. Creación de ISO con `SYSTEM.CNF` y ejecutable interno `HKPS_000.01`.
5. Verificación estructural de ambas ISO y comparación binaria entre ELF independiente e incluido.

La compilación 94 pasó las pruebas de host, sanitizadores, compilación cruzada y empaquetado.

## Bloqueos de ejecución

1. Reproducir y diagnosticar el retorno al menú de OPL observado en una PS2 Slim.
2. Probar la compilación actual en PCSX2.
3. Confirmar polling del mando, modo de video, renderizado, ritmo de cuadros, cambios de habitación y estabilidad en hardware.
4. Medir picos reales de RAM EE, VRAM GS, DMA, pila y uso de IOP.

## Trabajo para acercarse a un juego completo

- Pantalla inicial y menús.
- Formato de habitaciones/recursos y streaming acotado.
- Sprites animados para jugador, enemigos y efectos.
- Física, colisiones, cámara y comportamiento de enemigos más completos.
- Audio y transiciones musicales.
- Guardado en memory card y manejo de errores.
- Más áreas, rutas, jefes, progresión y pruebas de juego.

Las áreas actuales son originales y utilizan gráficos provisionales.
