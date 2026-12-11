# Presupuesto de memoria PS2 — límite de diseño: 32 MiB de RAM EE

La Emotion Engine tiene 32 MiB de RAM principal. La VRAM del Graphics Synthesizer y la RAM del IOP son memorias separadas y no se suman a esos 32 MiB.

| Categoría EE | Reserva máxima de diseño |
|---|---:|
| Código y datos estáticos | 6 MiB |
| Estado del juego | 1 MiB |
| Habitación activa | 2 MiB |
| Memoria temporal de decodificación | 1 MiB |
| Caché de streaming | 2 MiB |
| Audio | 1 MiB |
| Pilas | 1 MiB |
| PS2SDK, gsKit y DMA | 2 MiB |
| **Total reservado** | **16 MiB** |
| **Margen no asignado** | **16 MiB** |

Estas reservas son límites de diseño, no medidas de uso real durante la ejecución. El prototipo actual tiene estado fijo y datos estáticos de ocho habitaciones; todavía no carga un archivo de recursos ni música.

## Medición estática de compilación

En la compilación automática 94, el ELF PS2 reportó:
- `.text`: 179.340 bytes.
- `.data`: 6.136 bytes.
- `.bss`: 27.424 bytes.
- Total estático de esas secciones: 212.900 bytes (aprox. 208 KiB).

La medida no incluye pico de pila/heap, todas las asignaciones de gsKit/DMA, RAM IOP ni VRAM GS. No debe interpretarse como el consumo máximo real de RAM.

Las pruebas host informan `GameState` de 180 bytes, `GameEnemy` de 8 bytes y `GameRoomDefinition` de 84 bytes; son tamaños de estructuras en el ABI anfitrión y no una medición de la memoria total de PS2.

## Reglas de optimización

1. Evitar asignaciones de heap no acotadas.
2. Mantener pools y buffers de capacidad fija.
3. Respetar por separado los límites de RAM EE, RAM IOP y VRAM GS.
4. Mantener compacta la geometría de dibujo.
5. Medir uso máximo de pila, heap, SDK, DMA y contenido activo en PCSX2 y hardware antes de afirmar que se cumple el límite de 32 MiB.
