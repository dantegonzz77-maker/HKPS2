# Remaining porting work

The v4 prototype is not a complete port. The uploaded PS1 source is Rust code built for the PS1 target and PSoXide crates. Porting the full codebase is a separate, much larger engineering effort; this C prototype currently replaces only a small gameplay slice.

## Blocking steps before a PS2 build

1. Install a matching PS2DEV/PS2SDK and gsKit toolchain.
2. Compile the three EE translation units against those real headers and libraries.
3. Fix any SDK-version-specific API and linker differences.
4. Produce `build/HKPS2.ELF` and inspect its ELF sections and linker map.
5. Build `build/HKPS2.iso` using `make iso`.
6. Boot in PCSX2 and test pad polling, video mode, frame pacing and area transitions.
7. Test on the target PS2 and OPL configuration.
8. Profile total EE RAM, GS VRAM, DMA buffers, stack high-water and IOP/audio use. Keep EE peak use below 32 MiB with a measured margin.

## Work needed for a full game-quality release

- A proper title screen, settings, pause menu and user-facing labels.
- A room/asset format and bounded disc streaming. The current rooms are small static C definitions.
- Animated sprite sheets for player, enemies, effects and guardian; the current renderer uses primitives.
- More complete physics, collision geometry, camera behavior and enemy AI.
- Audio playback, music transitions, sound effects and memory budgeting for IOP/SPU buffers.
- Persistent save support and safe handling of memory-card errors.
- More regions, optional routes, bosses, checkpoints, progression and playtesting.
- A full target-hardware memory/performance audit. The current 32 MiB table is a planning ceiling, not measured compliance.

The eight current area designs are original. This source package does not include commercial Hollow Knight maps or game assets.
