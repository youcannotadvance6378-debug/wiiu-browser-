# Estado del proyecto

Última actualización: 2026-12-16.

## Prototipo de interfaz (2026-12-16)
- Añadidos `prototipo/` (SDL2: TV, GamePad, táctil, botones, teclado del sistema, páginas locales) y `.github/workflows/compilar.yml`.
- Verificado: compila y dibuja en Linux con SDL2 2.30.0 (`gcc main.c $(pkg-config --cflags --libs sdl2)`).
- Compilación Wii U correcta en GitHub Actions (commit 863ca99, ejecución 49910047461).
- Pendiente: probar en hardware.
- La cabecera de `prototipo/main.c` es GPL-2.0-only; `LICENSE` sigue siendo GPLv3 (NetSurf es GPL-2.0-only: revisar antes de integrarlo).

## Estado general
**Análisis de viabilidad completado; implementación bloqueada por falta de terminal/check-out local accesible en esta sesión.** El repositorio de GitHub consultado tiene documentación y ahora incluye una propuesta de arquitectura, pero no hay código del navegador, RPX compilado ni prueba de Wii U confirmada.

## Hechos comprobados
- La rama principal del repositorio contiene documentación; no se encontró código fuente del navegador en el árbol revisado.
- El usuario eligió NetSurf como motor y Wii U física con Aroma como plataforma objetivo.
- WUT está diseñado para crear RPX/RPL y devkitPro recomienda instalar el grupo `wiiu-dev`; WUT documenta CMake/Make y la creación de RPX.
- NetSurf/LibNSFB ofrece una abstracción framebuffer y un frontend framebuffer, pero no se encontró un proveedor Wii U documentado.
- Existe el port experimental `quatric/netsurf-wii` para Wii (libogc/SDL 1.2/DOL), útil como referencia de dependencias/portabilidad pero no reutilizable directamente como RPX WUT.
- No se pudo inspeccionar el checkout ni entorno local: el proceso de terminal no pudo iniciarse y no había terminal adjunta. El README de contexto de Downloads tampoco se pudo leer en esta sesión.

## Cambios de esta sesión
- Reemplazado LICENSE, que contenía GPLv3, por el texto completo de GNU GPL versión 2 y registrado el identificador `GPL-2.0-only`.
- Añadido `RESEARCH.md` con fuentes revisadas sobre el navegador integrado, NetSurf Wii/vWii, Android-WiiU (companion para PC, no Android en Wii U), Linux Wii U, Chromium NX y alternativas de motor/OS.
- Actualizada la documentación compartida para indexar la investigación.
- Añadido `ARCHITECTURE.md`: propuesta de pipeline WUT + NetSurf + LibNSFB, comparación SDL2/GX2, memoria, dual-screen, DNS/TLS y etapas con puertas de validación.
- Se documenta como decisión provisional utilizar LibNSFB como frontera gráfica y validar SDL2 frente a GX2; aún no se fija el backend ni se afirma soporte dual-screen.
- Se añadió investigación de WUT, NetSurf/LibNSFB y netsurf-wii con enlaces fuente en `ARCHITECTURE.md`.

## Verificación y límites
- Revisada la documentación raíz del repositorio en GitHub y el árbol visible; cambios documentales enviados al repositorio.
- No fue posible ejecutar Git local, comprobar `DEVKITPRO`, `powerpc-eabi-gcc`, paquetes, ni compilar. No se afirma que exista una compilación.
- Compilación RPX: no realizada / no confirmada.
- Prueba en Wii U física: no realizada / no confirmada.

## Pendiente inmediato
1. Hacer disponible el README de contexto adjunto en un canal legible y revisar sus instrucciones como documentos, sin confundirlas con la petición del usuario.
2. Obtener un checkout/terminal funcional y revisar `git status` y el entorno real.
3. Confirmar los paquetes devkitPro/WUT/SDL2 y versiones instaladas.
4. Crear y compilar un RPX de humo WUT; registrar comandos/salidas.
5. Probar presentación/input TV y GamePad en Aroma y decidir proveedor SDL2 o GX2.
6. Fijar versión NetSurf y compilar dependencias para Wii U/PowerPC de manera incremental.
