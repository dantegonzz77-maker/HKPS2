# Empezar aquí — HKPS2

## Qué es este proyecto

Es un prototipo original de metroidvania para PS2 con ocho áreas, gráficos geométricos, movimiento, enemigos y combate básico. **No es el Hollow Knight comercial completo ni un port terminado.**

## Obtener una compilación

El flujo de GitHub Actions está en `.github/workflows/ps2-build.yml`. Hacé un push a `main` o ejecutá manualmente **PS2 build** desde la pestaña Actions. Cuando termine en verde, descargá el artefacto `HKPS2-diagnostic-test-build`.

Incluye los ELF e ISO de juego y diagnóstico, reporte de tamaño, mapa del enlazador, verificaciones y carpetas `OPL_APPS`.

## Nombre interno de arranque

La ISO contiene el ejecutable como `HKPS_000.01` y un `SYSTEM.CNF` que lo inicia con:

```
BOOT2 = cdrom0:\\HKPS_000.01;1
VER = 1.00
```

La imagen que descarga CI se llama `HKPS2.iso`. Ese nombre externo no modifica el nombre interno indicado por `SYSTEM.CNF`.

## Antes de probar

Una compilación exitosa solo demuestra que el código compila y que la ISO tiene una estructura válida. Una versión anterior devolvió al menú de OPL en una PS2 Slim mostrando `Loading config...`. La compilación actual todavía debe probarse en PCSX2 y en la consola.

## Compilar en Windows

Con Docker Desktop instalado y abierto, ejecutá desde PowerShell:

```powershell
.\tools\build_ps2_docker.ps1
```

Para compilar con Linux, macOS o WSL:

```sh
sh tools/build_ps2_docker.sh
```
