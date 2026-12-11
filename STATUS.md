# Project status — PS2 prototype v4 + build automation

## Implemented in source

- Eight original single-screen areas with connected left/right transitions.
- Original placeholder art drawn with gsKit primitives.
- Movement, jumping, double jump, dash, melee hit detection and health.
- Soul meter and Focus healing after a relic pickup.
- Seven patrol enemies and one final guardian with a faster second phase.
- Geo caches, ability relics, checkpoints, respawn, world-map overlay and a simple ending state.
- Fixed-size gameplay state; no game-logic `malloc`/`free` allocations.
- ISO packaging script validates the PS2 ELF header before making `SYSTEM.CNF` and the disc image.
- Docker build helper and GitHub Actions workflow for a PS2DEV build attempt.

## Verified in the latest GitHub Actions run

- `make test`: PASS in GitHub Actions using host GCC with `-Wall -Wextra -Werror -pedantic`.
- Host build with AddressSanitizer + UndefinedBehaviorSanitizer: PASS in GitHub Actions.
- `make size-report`: PASS. Host ABI sizes: `GameState` 180 bytes, `GameEnemy` 8 bytes, `GameRoomDefinition` 84 bytes, eight room definitions 672 bytes.
- GitHub Actions PS2DEV container build: PASS; ELF and OPL ISO generated and uploaded as `HKPS2-test-build`.
- Network access from the build container is unavailable, and Docker is not installed here; therefore the official PS2DEV toolchain cannot be pulled and run in this session.

## Not verified / not produced

- No native PS2SDK compile was completed here.
- No `HKPS2.ELF` or `HKPS2.iso` is included.
- No PCSX2 or physical PS2/OPL boot test was performed.
- No measured peak EE RAM profile exists; the 32 MiB ceiling is a design constraint, not a verified runtime result.
- Audio, persistent memory-card saves, finished animation, full title/options menu, polished combat, expanded scrolling maps and a complete commercial game campaign remain unfinished.

## Important scope

The uploaded PS1 repository targets PS1 and uses PSoXide-specific APIs. The PS2 code here is a separate original metroidvania prototype, not a complete conversion of that PS1 project or the commercial Hollow Knight game. It uses original placeholder art, areas, enemies and names and does not bundle proprietary game content.

## Últimas correcciones de lógica

- El contador de saltos se reinicia al aterrizar en suelo o plataforma.
- Se agregó una prueba de regresión para comprobar que el doble salto se puede volver a usar tras aterrizar.\n- Se corrigió la posición de la reliquia Focus de Inverted Belfry: ahora queda sobre la plataforma superior y se agregó una prueba de recogida.\n- Se añadieron comprobaciones de límites de geometría, índices de habitación y colisiones verticales.\n- La última ejecución de CI pasó pruebas normales, sanitizadores, compilación PS2 y empaquetado ISO.
