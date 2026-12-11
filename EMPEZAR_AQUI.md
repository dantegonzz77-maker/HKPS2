# Empezar aquí — HKPS2 / prototipo de metroidvania para PS2

## Qué contiene

Este ZIP contiene el código fuente del prototipo, pruebas de lógica, scripts de compilación y un flujo de compilación automática. **No contiene una ISO ni un ELF de PS2**: no fue posible ejecutar el compilador PS2SDK en el entorno donde se preparó este paquete.

Tampoco es el Hollow Knight comercial completo. Es un prototipo original de metroidvania con ocho zonas, personaje y gráficos geométricos provisionales.

## Si tenés Windows

1. Necesitás una PC con Docker Desktop instalado y funcionando.
2. Extraé el ZIP en una carpeta.
3. Abrí PowerShell dentro de esa carpeta.
4. Ejecutá:

```powershell
.\tools\build_ps2_docker.ps1
```

El script ejecuta las pruebas y trata de compilar `build/HKPS2.ELF` usando el entorno PS2DEV. Si la compilación falla, muestra el error y no fabrica una ISO falsa.

Para generar la ISO, instalá `xorriso` en el entorno donde ejecutarás el script y corré:

```sh
./tools/make_iso.sh build/HKPS2.ELF
```

El script verifica que el ejecutable sea ELF MIPS PS2 antes de crear `HKPS2.iso`.

## Alternativa: GitHub Actions

1. Creá un repositorio nuevo en GitHub.
2. Subí el contenido de este ZIP al directorio principal, incluyendo `.github/workflows`.
3. Abrí la pestaña **Actions**.
4. Ejecutá **PS2 build** con **Run workflow**, o hacé un push a `main`/`master`.
5. Si la compilación termina correctamente, descargá el artefacto `HKPS2-test-build`, que contendrá `HKPS2.ELF` y `HKPS2.iso`.

## Antes de usar OPL

Aunque se genere la ISO, primero hay que probarla en PCSX2. Después hay que probarla en la consola real. La creación de una ISO no demuestra por sí sola que el juego se ejecute correctamente.

## Memoria

El diseño mantiene un presupuesto máximo de 32 MiB de RAM principal. Las medidas actuales son tamaños de estructuras con GCC anfitrión, no el consumo máximo real de PS2. La compatibilidad con el límite se debe medir después de compilar y ejecutar en PCSX2 y en la consola.
