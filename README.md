# NetSurf Wii U

Proyecto experimental para desarrollar un navegador web nativo para **Nintendo Wii U**, utilizando **NetSurf** como motor de renderizado y **WUT/devkitPro** como base de desarrollo.

> Estado (2026-12-22): el prototipo SDL2 compila y el usuario confirma que arranca en una Wii U física; la interfaz táctil funciona. En GitHub Actions, GNU libiconv, las doce bibliotecas de soporte y el frontend framebuffer upstream de NetSurf compilan y enlazan para `powerpc-eabi` como ELF experimental (`nsfb`). Ese ELF **no es un RPX**, no está integrado en el homebrew y no se ha probado en consola.

## Prototipo de interfaz
En [prototipo/](prototipo/README.md) hay un programa SDL2 para probar TV, GamePad, táctil, botones y páginas locales. No usa NetSurf ni carga páginas web. Su compilación RPX está registrada en GitHub Actions y el usuario confirma arranque en Wii U física y funcionamiento táctil. NetSurf sigue pendiente de integrarse en él.

## Estado de NetSurf (verificado en CI, 2026-12-22)
- `netsurf/build-deps-wiiu.sh` compila GNU libiconv 1.18 estático y doce bibliotecas de soporte con revisiones fijadas; genera 14 archivos `.a` (incluye `libiconv.a` y `libcharset.a`).
- `netsurf/build-frontend-wiiu.sh` compila y enlaza el frontend `framebuffer` de NetSurf (revisión fija `a471a0d4`) con `powerpc-eabi-gcc`, libcurl/mbedTLS, Brotli, libiconv y WUT.
- Ejecuciones en verde: [51096323864](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323864) (frontend, artefacto `netsurf-framebuffer-powerpc-eabi-experimental`) y [51096323821](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323821) (bibliotecas de soporte).
- Límites: `nsfb` es un ELF32 big-endian PowerPC de diagnóstico, sin CRT de WUT (`_start` ausente), sin RPX/WUHB, sin prueba de renderizado ni de red/TLS en consola. El detalle y el reparto de trabajo entre agentes están en [PROGRESS.md](PROGRESS.md).

## Objetivo
Crear un navegador homebrew para Wii U con salida en TV y controles/interfaz adaptados al GamePad. La compatibilidad con sitios web modernos estará limitada por las capacidades del motor, las bibliotecas disponibles y el hardware de la consola.

## Plataforma y herramientas previstas
- Nintendo Wii U física con Aroma para las pruebas.
- WSL2 Ubuntu en Windows como entorno de desarrollo.
- devkitPro/devkitPPC y WUT para generar ejecutables Wii U (RPX).
- NetSurf y sus componentes compatibles (por ejemplo Hubbub, LibCSS y LibDOM), sujetos a auditoría de portabilidad.
- SDL2 u otra capa de entrada/ventana, únicamente después de validar su integración real con WUT/GX2 y la pantalla del GamePad.
- Transporte HTTP/HTTPS mediante bibliotecas compatibles con PowerPC/Wii U, tras verificar dependencias y TLS.

## Arquitectura e investigación
- [ARCHITECTURE.md](ARCHITECTURE.md): alternativas gráficas, diseño dual-screen y etapas de portado.
- [RESEARCH.md](RESEARCH.md): navegador Wii U, proyectos relacionados y alternativas de sistema.

## Documentos de coordinación
- [AGENTS.md](AGENTS.md): instrucciones de trabajo para los agentes (Codex, Claude, OpenCode).
- [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md): contexto técnico consolidado.
- [PROGRESS.md](PROGRESS.md): estado actual, coordinación entre agentes y tareas siguientes.
- [DECISIONS.md](DECISIONS.md): decisiones y justificaciones.
- [CHANGELOG.md](CHANGELOG.md): historial de cambios.

## Licencia
El proyecto se distribuye bajo GNU GPL versión 2 únicamente (**GPL-2.0-only**). Véase el texto completo en [LICENSE](LICENSE).

## Principios
1. Primero conseguir un RPX mínimo compilable con WUT.
2. Validar cada dependencia en la plataforma antes de incorporarla.
3. Avanzar por fases pequeñas y mantener una compilación reproducible.
4. Probar en hardware real; no confundir compilación con funcionamiento en consola.
5. No prometer compatibilidad con aplicaciones web actuales: NetSurf no es Chromium y su soporte de JavaScript/estándares modernos es limitado.

## Cómo continuar
Lee [AGENTS.md](AGENTS.md), [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md), [PROGRESS.md](PROGRESS.md) y [DECISIONS.md](DECISIONS.md) antes de tocar código. El siguiente hito es integrar NetSurf en un RPX real (backend de superficie/entrada y arranque WUT), no volver a demostrar que las bibliotecas compilan.
