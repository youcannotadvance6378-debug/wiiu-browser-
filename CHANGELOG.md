# Changelog

## 2026-12-16 — Cambio de licencia
- Cambiada la licencia raíz de GPLv3 a GNU GPL versión 2 únicamente (`GPL-2.0-only`); reemplazado el texto completo de `LICENSE` y documentado el identificador en README.


## 2026-12-16 — Investigación del ecosistema
- Añadido `RESEARCH.md` con fuentes y evaluación de navegadores existentes, Android-WiiU, Linux Wii U, Chromium NX, motores alternativos y DNS filtrado.
- Aclarado que Android-WiiU es un companion para PC, no un port Android para Wii U.


## 2026-12-16 — Análisis de arquitectura
- Añadido `ARCHITECTURE.md` con una ruta de portado incremental: WUT/RPX, frontend NetSurf framebuffer, LibNSFB y proveedor gráfico Wii U por validar.
- Comparadas las opciones SDL2, proveedor GX2 directo y frontend propio; queda pendiente un prototipo de superficie dual-screen.
- Documentada la diferencia entre el homebrew experimental netsurf-wii (Wii/DOL/libogc) y el objetivo de este repositorio (Wii U/RPX/WUT).
- Añadidas notas de gestión de memoria, entrada TV/GamePad, JavaScript, DNS filtrado, TLS y etapas de validación.
- No se añadió código porque esta sesión no tuvo acceso a terminal ni checkout local para verificar un scaffold compilable.

## 2026-12-16 — Documentación inicial de coordinación
- Se crea la memoria compartida del proyecto para ChatGPT y Codex.
- Se documentan objetivo, decisiones, estado conocido y tareas pendientes.
- Se aclara que la memoria compartida se basa en archivos versionados en GitHub, no en sincronización automática de memorias internas.
- No se ha añadido código del navegador ni se afirma que exista una compilación funcional.

## 2026-12-16 — Prototipo de interfaz
- Añadido `prototipo/` con una interfaz SDL2 para TV y GamePad, sin NetSurf ni red.
- Añadido el flujo de GitHub Actions para generar RPX y WUHB.
