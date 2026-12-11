# Metroidvania PS2 — adaptation prototype v4

**Status: expanded source prototype v4. It is not the complete Hollow Knight game or a finished port. The PS2 ELF and OPL ISO are built by GitHub Actions; neither has been confirmed on the target console yet.**

This project is a separate PS2-side prototype based on the uploaded PS1 source repository. The uploaded project targets PS1 and uses PSoXide APIs; its PS1 executable and runtime cannot be loaded as a native PS2 game. The upload also does not contain the original game's cooked assets or the external PSoXide SDK checkout.

This adaptation deliberately uses an **original hooded explorer, original region layouts, original enemies and placeholder art**. It does not include or reproduce Hollow Knight's exact maps, characters, art, music, dialogue or other proprietary game content. The eight areas are new metroidvania-style regions:

1. Mossway Outpost — opening route and first patrol creature.
2. Prism Grotto — raised paths and crystal motifs.
3. Cinder Quarry — split platforms and floor hazards.
4. Drowned Conservatory — layered walkways and overgrown background.
5. Inverted Belfry — taller platform route and a tougher patrol enemy.
6. Frostglass Gallery — a cold, layered crystal route.
7. Ember Foundry — a second hazard-focused region.
8. The Quiet Chasm — original guardian encounter and prototype ending.

## Controls

- D-pad left/right: move
- Cross: jump
- Square: forward slash
- R1: dash
- L1: Focus (heals 1 mask by spending 3 Soul after unlocking it)
- Select: world map
- Start: pause/resume
- Walk through a side arch to travel between regions

## Current gameplay slice

- Eight connected, hand-authored room layouts with up to four platforms each.
- Fixed-size per-room enemy state, seven patrol enemies and a final guardian.
- Forward melee attack, capped Soul meter, dash and cooldowns.
- Double-jump and Focus/healing relics that must be collected in Cinder Quarry and Inverted Belfry.
- Eight-room world map overlay and small built-in 3x5 bitmap UI font.
- Floor hazard strip in the quarry area.
- One collectible Geo cache per area and two fixed ability relic pickups.
- Room-entry checkpoints and respawn after losing all health.
- Basic final-guardian victory state.
- Primitive-based environment art and a tiny shape HUD; no large texture atlases or font assets.

The maps and assets are original placeholders, not extracted from Hollow Knight. This is important both for licensing and because the uploaded PS1 ZIP does not contain the game assets required to reconstruct the original campaign.

## 32 MiB EE RAM ceiling

The hard design ceiling is 32 MiB of Emotion Engine main RAM. GS VRAM (4 MiB) and IOP RAM are physically separate pools and are tracked independently. The simulation uses fixed-size structs and static room data; the game logic performs no `malloc`/`free` allocations. The renderer uses gsKit primitives rather than loading full-screen textures.

The budget reservations add up to 16 MiB, leaving a 16 MiB unassigned safety margin. These are **design ceilings, not measured peak usage**. The PS2SDK/gsKit executable is compiled by the repository's GitHub Actions workflow, but SDK, DMA, stack, and graphics allocations still need runtime measurement on PCSX2 and real hardware. See [MEMORY_BUDGET.md](MEMORY_BUDGET.md).

Compile-time guards in `src/memory_budget.h` and `src/game.c` reject reservation overrun, oversized game state, or oversized static room definitions.

## Host tests

No PS2 toolchain is needed for the simulation tests:

```sh
make test
```

The tests cover movement, jumping, platform landing, double-jump unlock/recharge, slash direction/range, vertical enemy collisions, enemy patrol bounds in all eight rooms, directional dash, Soul limits, Focus healing and its cooldown, map pause behavior, room geometry, left/right room transitions, Geo/relic pickups, hazards, checkpoint respawn and the final encounter. They pass with GCC warnings-as-errors and with AddressSanitizer/UndefinedBehaviorSanitizer in the development environment.

Run `make size-report` to inspect the host-side size of the fixed game-state and room data structures.

## PS2 build prerequisites

Install PS2DEV/PS2SDK and gsKit. Upstream documentation:

- PS2SDK: <https://ps2dev.github.io/ps2sdk/>
- gsKit: <https://github.com/ps2dev/gsKit>
- PS2SDK sample makefile reference: <https://github.com/ps2dev/ps2sdk/blob/master/samples/Makefile.eeglobal_sample>

Set these variables in the shell used for building:

```sh
export PS2DEV=/path/to/ps2dev
export PS2SDK="$PS2DEV/ps2sdk"
export GSKIT="$PS2DEV/gsKit"
export PATH="$PS2DEV/bin:$PS2SDK/bin:$PATH"
```

Then run:

```sh
make
```

Expected output: `build/HKPS2.ELF`. The repository's GitHub Actions workflow also compiles against the PS2DEV container and packages `HKPS2.iso`. A successful automated build verifies compilation and packaging, not boot or performance on a physical PS2.

## ISO for OPL

Only after a successful PS2 ELF build, install `xorriso`, `genisoimage`, or `mkisofs` and run:

```sh
make iso
```

This stages `BOOT.ELF`, writes `SYSTEM.CNF`, and creates `build/HKPS2.iso`. The ISO target refuses to run without the ELF. Any ISO must be tested in PCSX2 and then on the target PS2/OPL setup. The workflow publishes the ELF, ISO and map file as a downloadable build artifact.

## Known unfinished work

- Runtime rendering, controller, performance and compatibility tests in PCSX2 and on hardware.
- Actual audio/music pipeline and saved settings.
- Full animation/state machine, visual effects, title/options menus and polished combat.
- Disc data pack format and bounded room streaming for a larger campaign.
- Profiling peak EE RAM, GS VRAM, DMA and IOP/audio use on target hardware.
- More original rooms, enemy types, boss phases, audio, save data and progression abilities.

## License

The uploaded parent repository declares GPL-2.0-or-later. Keep its license and copyright notices when redistributing modified source. PS2SDK and gsKit are separate projects with their own licenses; consult their upstream notices when packaging them. This prototype does not bundle either SDK or proprietary Hollow Knight content.

## Build automation added in this package

See [PS2_BUILD_GUIDE.md](PS2_BUILD_GUIDE.md) for the Docker and GitHub Actions build routes. The package includes:

- `tools/build_ps2_docker.sh` — Linux/macOS shell build via the official PS2DEV container.
- `tools/build_ps2_docker.ps1` — Windows PowerShell helper for Docker Desktop.
- `.github/workflows/ps2-build.yml` — GitHub Actions workflow that builds the PS2 ELF and OPL ISO, reports static ELF size and publishes checksums.
- `tools/make_iso.sh` — accepts xorriso/genisoimage/mkisofs and validates the ELF header before ISO creation.
- `make test-sanitize` — host-side AddressSanitizer/UndefinedBehaviorSanitizer test.
- `make ee-memory-report` — reports static ELF sections when a PS2 cross-size tool is available.

The automation runs in GitHub Actions using the PS2DEV container. Its artifact contains `HKPS2.ELF`, `HKPS2.iso`, `HKPS2.map`, a static ELF size report, ISO boot verification report, SHA-256 checksums and a ready-to-copy `OPL_APPS/HKPS2/` folder with `title.cfg`. A successful CI run confirms compilation and packaging, but real-console compatibility remains unverified until tested on hardware.
