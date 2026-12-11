# Informe de verificación — HKPS2

## Pruebas automatizadas aprobadas
- `make test`: PASS.
- `make test-sanitize` con AddressSanitizer y UndefinedBehaviorSanitizer: PASS.
- `make size-report`: PASS.
- Compilación cruzada PS2DEV/gsKit: PASS en GitHub Actions.
- Compilación PS2 con `-Wall -Wextra -Werror`: PASS.
- Informe de secciones ELF: PASS.
- Creación de ISO OPL y validación de cabecera ELF: PASS.
- Verificación de ISO9660, `SYSTEM.CNF`, entrada `BOOT2` y coincidencia byte a byte entre el ELF de la ISO y el ELF independiente: PASS.\n- Verificación de la carpeta OPL APPS y su `title.cfg`: PASS.\n- Subida del artefacto con ELF, ISO, mapa, reportes, checksums y carpeta APPS: PASS.

## Tamaños de estructuras con ABI anfitrión
- `GameState`: 180 bytes.
- `GameEnemy`: 8 bytes.
- `GameRoomDefinition`: 84 bytes.
- Ocho definiciones de zona: 672 bytes.

## Tamaño estático medido en ELF PS2
En el ELF producido por PS2DEV:
- `.text`: 178,380 bytes.
- `.data`: 6,136 bytes.
- `.bss`: 27,488 bytes.
- Total de secciones estáticas: 212,004 bytes (aprox. 207 KiB).
- Segmento de carga: 212,320 bytes de memoria.

Esto no incluye el pico de heap/stack, buffers de gsKit/DMA, memoria IOP ni VRAM. No equivale a una medición completa de RAM durante la ejecución.

## Pendiente
- Arranque y prueba de juego en PCSX2.
- Arranque en PS2 física con OPL.
- Prueba real de mando, modos de video, estabilidad y rendimiento.
- Perfil de memoria EE/GS/IOP durante la ejecución.

Las compilaciones aprobadas confirman que el código compila, que pasan las pruebas de lógica y sanitización y que se generan ELF e ISO válidos estructuralmente. No demuestran todavía que el juego funcione correctamente en una consola real.
