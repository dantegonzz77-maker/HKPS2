# Cambios de esta sesión — HKPS2

## Ajustes recientes
- Corregido el reinicio de saltos al tocar el suelo o una plataforma.
- Agregadas pruebas de regresión de doble salto.
- Mejoradas colisiones verticales, límites de habitaciones y estados de juego.
- Corregida la secuencia de envío de cuadros gsKit para la prueba de renderizado.
- Añadido ELF e ISO de diagnóstico independiente.
- Configurada la generación ISO con genisoimage y xorriso.
- Añadida la carga de los módulos IOP ROM SIO2MAN y PADMAN antes de inicializar libpad.
- Actualizada la documentación para usar el nombre interno real HKPS_000.01 y reflejar el estado real de las pruebas.

## Compilación 94
- Pruebas host y sanitizadores: PASS.
- Compilación PS2DEV/gsKit con -Wall -Wextra -Werror: PASS.
- ELF de juego y diagnóstico: PASS.
- ISO de juego y diagnóstico: PASS.
- Validación estructural de ambas ISO: PASS.
- Subida del artefacto CI: PASS.

## Pendiente
Una versión anterior del juego vuelve al menú de OPL en una PS2 Slim mostrando Loading config... La compilación 94 todavía necesita prueba en PCSX2 y en la consola física. La compilación automática no demuestra por sí sola que el juego arranque en hardware.
