# Informe de verificación — paquete de desarrollo HKPS2

Pruebas realizadas en Debian GNU/Linux 13 con GCC 14.2.0.

## Aprobado

- `make test` — PASS.
- `make test-sanitize` con AddressSanitizer y UndefinedBehaviorSanitizer — PASS.
- `make size-report` — PASS.
- `sh -n tools/make_iso.sh tools/build_ps2_docker.sh tools/ee_size_report.sh` — PASS.
- Verificación de sintaxis de `src/main.c` y `src/renderer.c` con encabezados temporales de prueba — PASS. No valida compatibilidad binaria ni enlace con PS2SDK real.
- El creador ISO rechaza `/bin/true` por no ser un ELF PS2 — PASS.\n- CI run 21: host tests, sanitizers, size report, PS2 ELF build, ISO packaging and artifact upload — PASS.\n- Regression: Inverted Belfry Focus relic is reachable from its upper platform — added for next CI run.
- La prueba de regresión de doble salto y recarga al aterrizar — PASS.

Tamaños de estructuras con ABI anfitrión:

- `GameState`: 180 bytes.
- `GameEnemy`: 8 bytes.
- `GameRoomDefinition`: 84 bytes.
- Ocho definiciones de zona: 672 bytes.

## No verificado / no generado

- Compilación PS2SDK/gsKit: NO EJECUTADA. Este entorno no tiene PS2DEV/PS2SDK, gsKit ni Docker. Tampoco permite descargar el toolchain por falta de conectividad de red.
- `HKPS2.ELF`: NO GENERADO.
- `HKPS2.iso`: NO GENERADA.
- Ejecución en PCSX2 o consola PS2/OPL: NO PROBADA.
- Pico real de RAM EE: NO MEDIDO.

Las pruebas confirman la lógica portable y parte de la sintaxis C. No demuestran que el renderer enlace contra una versión real del SDK ni que el juego arranque en PS2.
