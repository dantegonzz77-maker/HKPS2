# PS2 memory budget — hard design ceiling: 32 MiB EE RAM

The PlayStation 2 Emotion Engine has 32 MiB of main RAM. The Graphics Synthesizer's 4 MiB VRAM and the IOP's RAM are separate pools; they are not counted as EE RAM here.

| EE RAM category | Maximum reservation |
|---|---:|
| Program code + static data | 6 MiB |
| Game state / bounded actor state | 1 MiB |
| One active room | 2 MiB |
| Asset decode scratch | 1 MiB |
| Streaming cache | 2 MiB |
| Audio buffers | 1 MiB |
| Main and worker stacks | 1 MiB |
| PS2SDK, gsKit and DMA allocations | 2 MiB |
| **Total reserved** | **16 MiB** |
| **Unassigned safety headroom** | **16 MiB** |

These values are **reservations/ceilings, not measured runtime usage**. The current prototype does not yet load art or audio assets. Its fixed-size state and eight static room definitions are small; the room definitions are stored as static read-only data, and only the current room is rendered/updated. No game-logic heap allocation is used.

`src/memory_budget.h` checks that the reservations fit within 32 MiB. `src/game.c` additionally checks at compile time that `GameState` fits inside the 1 MiB state reservation and the static room table fits inside the 2 MiB content reservation.

## Optimization rules

1. No unbounded heap allocation. Use fixed-capacity pools and a single bounded active-room arena.
2. Keep only one room's mutable state resident. Stream the next room before transition, then reuse the same arena.
3. Decode textures/audio in small chunks into the 1 MiB scratch reservation. Do not keep a complete compressed archive and its complete decoded copy resident together.
4. Respect the independent 4 MiB GS VRAM limit. Do not treat GS VRAM as extra EE RAM.
5. Reuse enemy, projectile, particle and effect pools. Drop cosmetic effects when a pool is full rather than allocating more memory.
6. Keep renderer geometry compact. Current prototype uses GS primitives and does not allocate texture atlases.
7. Profile the final ELF sections (`.text`, `.rodata`, `.data`, `.bss`), stack high-water, gsKit/DMA allocations, IOP/SPU buffers and peak room-load usage on PCSX2 and real hardware before claiming 32 MiB compliance.

## Current prototype footprint

The PS2DEV CI artifact from build run 33 was inspected with the MIPS ELF tools. Its static ELF sections measured: `.text` 178,364 bytes, `.data` 6,136 bytes, `.bss` 27,488 bytes; combined static sections: 211,988 bytes (about 207 KiB). The load segment reports 212,320 bytes of memory. This is a useful static baseline, **not** total runtime usage: gsKit/DMA allocations, stack high-water, libc state and future buffers still need runtime profiling. The CI workflow now records the ELF size report and SHA-256 checksums in each build artifact.

Host GCC measurement (`make size-report`):

- `GameState`: 180 bytes.
- `GameEnemy`: 8 bytes.
- `GameRoomDefinition`: 84 bytes.
- All eight room definitions together: 672 bytes.

These measurements describe the host C ABI's static game data only. They are not a measurement of the final PS2 executable or runtime. `GameState` is also guarded at compile time against the 1 MiB game-state reservation. The eight room definitions are guarded against the 2 MiB active-room/content reservation.
- Enemy state, Geo flags and ability-relic flags are fixed arrays sized by `GAME_ROOM_COUNT`.
- Simulation code contains no `malloc`/`free` calls.
- The renderer uses GS primitive calls and a 180-byte built-in 3x5 font; it has no game texture archive or music bank yet.

The 16 MiB safety headroom is reserved, not a claim that exactly 16 MiB is free in the final executable. SDK allocations and runtime stack use still need target measurement.
