# Resultados actuales — HKPS2

## Código y lógica
- Estado fijo de juego y ocho áreas originales.
- Pruebas de movimiento, salto, colisiones, ataques, dash, recogidas, puntos de control, habilidades y transiciones.
- Sanitizadores host: PASS.
- Compilación PS2DEV/gsKit con advertencias como errores: PASS.

## Arranque de mando
La compilación 94 incluye la carga de `rom0:SIO2MAN` y `rom0:PADMAN` antes de inicializar `libpad`. El cambio compila correctamente. Todavía no está confirmado si resuelve el fallo real de arranque observado en OPL.

## ISO y empaquetado
La ISO incluye el archivo interno `HKPS_000.01` y `SYSTEM.CNF` con `BOOT2 = cdrom0:\\HKPS_000.01;1`. La verificación automática confirma ISO9660, ELF32 little-endian EM_MIPS, entrada no nula, entrada BOOT2 y coincidencia exacta con el ELF independiente.

## Resultado de ejecución conocido
Una compilación anterior volvió al menú de OPL en una PS2 Slim y dejó el mensaje `Loading config...`. La compilación 94 no se ha probado todavía en esa consola. No hay prueba PCSX2 confirmada.

## Medición estática ELF de compilación 94
- `.text`: 179.340 bytes.
- `.data`: 6.136 bytes.
- `.bss`: 27.424 bytes.
- Total de esas secciones: 212.900 bytes.

Esto no incluye el pico de RAM EE en tiempo de ejecución, pila, heap ni buffers completos de gsKit/DMA; no es una medición total de memoria.
