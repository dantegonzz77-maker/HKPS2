# Project status — HKPS2 prototype v4 + automated PS2 build

## Implemented in source
- Eight original single-screen areas connected by left/right transitions.
- Primitive-based placeholder graphics and a compact built-in font.
- Movement, jumping, double jump, dash, melee attacks and health.
- Soul meter and Focus healing after collecting its relic.
- Seven patrol enemies and one final guardian with a second phase.
- Geo caches, ability relics, checkpoints, respawn and a world-map overlay.
- Fixed-size gameplay state; game logic does not allocate heap memory.
- ISO packaging validates the ELF header and creates `SYSTEM.CNF` plus `BOOT.ELF`.

## Verified in GitHub Actions
Latest fully successful build used the PS2DEV container and strict project warnings:
- Host gameplay tests: PASS.
- AddressSanitizer + UndefinedBehaviorSanitizer: PASS.
- Host structure size report: PASS.
- PS2 cross-compile with `-Wall -Wextra -Werror`: PASS.
- PS2 ELF static section report: PASS.
- OPL ISO creation and ELF header validation: PASS.
- Artifact upload: PASS.

The build artifact contains `HKPS2.ELF`, `HKPS2.iso`, `HKPS2.map`, an ELF size report, ISO boot verification, SHA-256 checksums and a ready-to-copy `OPL_APPS/HKPS2/` folder.

## Still needs target testing
- Boot in PCSX2, then on the physical PS2 using OPL.
- Confirm controller response, video mode, rendering, room transitions and stability.
- Measure runtime peak EE RAM, stack use, gsKit/DMA allocations and GS VRAM use.
- Audio, memory-card saves, final animation, title/options menus, polished combat, scrolling maps and a complete commercial-game campaign are not implemented.

## Scope
This is an original metroidvania prototype for PS2, not a complete conversion of Hollow Knight or the uploaded PS1 project. It uses original placeholder art, areas, enemies and names and does not bundle proprietary Hollow Knight content.
