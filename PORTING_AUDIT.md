# Porting audit of the uploaded `hk-psx` source

This audit records why a direct PS1-to-PS2 build was not possible and what this first PS2 slice replaces.

## PS1-specific dependencies found

- The root Cargo workspace builds `game/` as its only game member.
- `game/.cargo/config.toml` selects `mipsel-sony-psx` and uses `build-std = ["core"]`; this is a PS1 MIPS-I/R3000 target, not the PS2 Emotion Engine target.
- `game/Cargo.toml` imports PSoXide crates by path, including `psx-display`, `psx-gpu`, `psx-pad`, `psx-spu`, `psx-mc`, `psx-io`, `psx-cdstream`, and `psx-core`.
- `game/src/main.rs` is `#![no_std]` and boots through the PS1 PSoXide guest/core ABI.
- `shared/hk-sim/Cargo.toml` still depends on PSoXide `psx-math`, `psx-pack` and `psx-fx`. That makes it unsuitable as a drop-in PS2 simulation crate until those dependencies are ported or replaced.
- The root README says the original game's rooms, sprites, text and audio are cooked from a local Windows Steam installation, and the build also needs the pinned sibling PSoXide SDK checkout. The uploaded archive does not contain that local installation or the hydrated SDK tree.

## New PS2-side replacements in this first slice

| PS1-side concern | PS2-side slice |
|---|---|
| `psx-pad` | `libpad` polling in `src/main.c` |
| `psx-gpu` / display | gsKit Graphics Synthesizer renderer in `src/renderer.c` |
| PS1 guest entry/runtime | PS2SDK EE entry in `src/main.c` |
| Player simulation | New bounded/simple C prototype in `src/game.c` |
| PS1 disc build | PS2SDK `EE_BIN` Makefile target; ISO staging script added |

This is an initial vertical slice, not a full conversion of the original renderer, script VM, scene streaming, sound system, save system, or asset cookers. The original PS1 source tree remains unchanged.

## Validation evidence

- `make test` passes on the host using GCC.
- The same gameplay tests pass with AddressSanitizer and UndefinedBehaviorSanitizer enabled.
- `main.c` and `renderer.c` pass a host C syntax check using temporary API stubs. This only checks C syntax; it does not verify compatibility with a real PS2SDK release.
- No PS2 ELF was produced, because this build environment has no PS2DEV EE compiler, PS2SDK, or gsKit installation. No ISO was produced, and no PCSX2/OPL/console boot test has been run.

## Expanded gameplay and memory guardrails

- Three connected prototype rooms now share a fixed-size simulation state.
- Added side-exit transitions, per-room enemy state, forward slash combat, dash, platform landing, one Geo cache per room and room-entry checkpoints.
- Added `src/memory_budget.h` and `MEMORY_BUDGET.md`: the design reserves 16 MiB of the 32 MiB EE RAM for named categories and leaves 16 MiB unassigned. These are ceilings, not measured usage.
- The game logic host test suite now checks dash, room transitions, checkpoints and one-time Geo pickup in addition to movement, combat and pause.
- No full game assets, music, audio system, save system, or final room streaming pipeline has been added yet.


## v3 expansion

- Expanded the original room set from three to six hand-authored areas with different platform patterns, themes, enemy parameters and collectible positions.
- Replaced the single-platform collision check with a bounded three-platform pass per room.
- Added a fixed hazard strip, shared damage cooldown, region-specific enemy stats and a final guardian completion state.
- Replaced the previous horned placeholder with a new hooded explorer silhouette and added six themed primitive-based backdrops.
- Kept all region and actor state in static, bounded arrays; no game-logic heap allocation was introduced.
- Added tests for six-room metadata, region transitions, hazard damage and final-guardian completion.
- GCC tests passed with `-Wall -Wextra -Werror -pedantic`; the same tests passed with AddressSanitizer and UndefinedBehaviorSanitizer. `renderer.c` also passed a C syntax check against local gsKit API stubs.
- Still no PS2SDK build, ELF, ISO, PCSX2 run, or real-console test. The 32 MiB figure remains a design budget, not measured compliance.


## v4 local continuation

- Expanded the hand-authored original region chain from six to eight rooms, each with four fixed platform slots.
- Added two distinct later-game regions, Frostglass Gallery and Ember Foundry, with separate palette themes and hazard layouts.
- Added a collectible double-jump relic in Cinder Quarry and a collectible Focus/healing relic in Inverted Belfry; neither ability unlocks just by entering the room. Focus spends three Soul to restore one health point and has a cooldown.
- Soul is now capped at ten and is earned in fixed increments on successful melee hits.
- Added Select-button world-map overlay with all eight connected rooms and current/checkpoint markers.
- Added a compact 3x5 bitmap font rendered from GS primitives; no font texture or heap allocation is required.
- Added a second movement speed phase for the final guardian at half health.
- Host tests cover the new room count, double-jump unlock, healing resource/cooldown path and map pause behavior.
- These are original placeholder regions and mechanics, not the commercial Hollow Knight maps, assets, names or campaign.
- Real PS2SDK/gsKit compile, ELF generation, ISO creation, PCSX2 testing, console testing and measured 32 MiB peak usage remain outstanding because the required toolchain and target runtime are unavailable in this environment.
