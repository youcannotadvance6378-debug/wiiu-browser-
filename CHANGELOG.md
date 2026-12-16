# Changelog

## 2026-12-16 — Primeras dependencias NetSurf para Wii U
- Añadido un script reproducible para compilar doce bibliotecas de soporte con `powerpc-eabi`.
- Añadido un parche de endianidad para LibNSFB en newlib/Wii U.
- GitHub Actions compiló y publicó `netsurf-support-libraries-powerpc-eabi` (ejecución 49925161280).
- El resultado no incluye aún el frontend ejecutable ni integra el renderizado en el RPX.


## 2026-12-16 — Validación del prototipo en Wii U física
- El usuario confirma que el homebrew de prueba arranca en una Wii U física y que la interfaz táctil funciona.
- Se actualizó el estado para separar este hito de la integración de NetSurf, que sigue pendiente.
- Falta asociar la prueba a la versión de Aroma, pasos, artefacto y hash exactos.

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

## 2026-12-16 — Documentación inicial de coordinación
- Se crea la memoria compartida del proyecto para ChatGPT y Codex.
- No se afirma que NetSurf esté integrado ni que el prototipo sea un navegador web completo.

## 2026-12-16 — Prototipo de interfaz
- Añadido `prototipo/` con una interfaz SDL2 para TV y GamePad, sin NetSurf ni red.
- Añadido el flujo de GitHub Actions para generar RPX y WUHB.
