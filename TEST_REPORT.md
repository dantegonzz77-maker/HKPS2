# Informe de pruebas — HKPS2

## Compilación automática 94

Commit: `73755c9f071065b608b04a92c4e2dd86bb3f34b4`

- `make test`: PASS.
- AddressSanitizer y UndefinedBehaviorSanitizer: PASS.
- Comprobación de sintaxis de scripts shell, Python y PowerShell: PASS.
- Compilación PS2DEV/gsKit de juego y diagnóstico con `-Wall -Wextra -Werror`: PASS.
- Reporte estático ELF: PASS.
- Generación de ISO de juego y diagnóstico: PASS.
- Verificación de ISO9660, `SYSTEM.CNF`, entrada `BOOT2`, encabezado ELF32 little-endian MIPS y coincidencia binaria ELF/ISO: PASS.
- Validación de las carpetas `OPL_APPS` y `title.cfg`: PASS.
- Subida del artefacto: PASS.

## Tamaños

Estructuras informadas en el reporte host:
- `GameState`: 180 bytes.
- `GameEnemy`: 8 bytes.
- `GameRoomDefinition`: 84 bytes.
- Ocho definiciones de habitación: 672 bytes.

Secciones estáticas medidas en el ELF PS2 de la compilación 94:
- `.text`: 179.340 bytes.
- `.data`: 6.136 bytes.
- `.bss`: 27.424 bytes.
- Total de esas secciones: 212.900 bytes (aprox. 208 KiB).

No incluyen el pico de heap/pila ni todas las asignaciones de gsKit/DMA; tampoco incluyen RAM IOP ni VRAM GS. No equivalen a una medición completa del consumo durante el juego.

## Resultado en hardware conocido

Una compilación anterior se probó en una PS2 Slim con OPL. Al seleccionar el juego, OPL regresó a la lista y quedó mostrando `Loading config...`. La compilación 94 aún no se probó en la consola. No se ha confirmado una prueba de PCSX2.

## Interpretación

Las pruebas automáticas verifican lógica de juego en el host, sanitización, compilación cruzada y estructura de los archivos. **No prueban el arranque ni el renderizado de la versión completa en PS2.** El fallo observado en OPL sigue abierto y requiere diagnóstico de ejecución.
