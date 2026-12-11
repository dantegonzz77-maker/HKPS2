# Guía de compilación: prototipo PS2

El repositorio compila un prototipo original de metroidvania para PS2 con PS2DEV y gsKit. No es un port completo de Hollow Knight.

## Compilar con Docker

Desde la carpeta del proyecto:

- Linux, macOS o WSL: `sh tools/build_ps2_docker.sh`
- Windows PowerShell: `.\tools\build_ps2_docker.ps1`

Los scripts ejecutan las pruebas de lógica y construyen `build/HKPS2.ELF`. Para generar una ISO, instalá `genisoimage`, `mkisofs` o `xorriso` en el entorno POSIX y ejecutá:

```sh
sh tools/make_iso.sh build/HKPS2.ELF
```

## Compilación mediante GitHub Actions

El flujo activo está en `.github/workflows/ps2-build.yml`. Se ejecuta al hacer push a `main`/ `master` o manualmente desde Actions. Al terminar correctamente, descarga el artefacto `HKPS2-diagnostic-test-build`.

Incluye:
- `HKPS2.ELF` y `HKPS2.iso`: juego.
- `HKPS2-DIAG.ELF` y `HKPS2-DIAG.iso`: prueba de inicio y renderizado.
- Mapa del enlazador, reporte de tamaño, verificaciones ISO, checksums y carpetas `OPL_APPS`.

## Archivos internos de la ISO

El script `tools/make_iso.sh` copia el ELF de juego como `HKPS_000.01` (sin extensión) en la raíz de la ISO y genera `SYSTEM.CNF` con:

```
BOOT2 = cdrom0:\\HKPS_000.01;1
VER = 1.00
```

Por lo tanto, `HKPS2.iso` es el nombre externo de la imagen; `HKPS_000.01` es el nombre interno que utiliza la configuración de arranque.

## Estado de validación

La compilación 94 terminó correctamente: pruebas host, sanitizadores, compilación PS2DEV con advertencias como errores, generación de las dos ISO y validación estructural. Una versión anterior del juego volvió al menú de OPL en una PS2 Slim mostrando `Loading config...`. La compilación 94 todavía no ha sido probada en esa consola.

Una ISO estructuralmente válida y un ELF que compila no garantizan que el juego arranque. Probá primero en PCSX2 y luego en la consola. Para investigar un fallo de inicio, usá la ISO de diagnóstico para separar problemas del arranque/gráficos de problemas específicos del juego.

## Presupuesto de memoria

El reporte de CI mide las secciones estáticas del ELF; no representa el máximo consumo durante la ejecución. La pila, heap, buffers de gsKit/DMA, RAM IOP y VRAM GS requieren mediciones de ejecución. Consultá `MEMORY_BUDGET.md`.
