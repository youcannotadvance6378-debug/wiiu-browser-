# Changelog

## 2026-12-22 — NetSurf framebuffer compila y enlaza para PowerPC (ELF experimental)
- `build-iconv-wiiu.sh`: instalación explícita de `libiconv.a` e `iconv.h` (libiconv 1.18 no tiene regla `install` en `lib/` ni `include/`); descarga con `python3` si no hay `curl` y omite la reconstrucción si ya está instalado.
- `build-deps-wiiu.sh`: construye GNU libiconv antes que `libparserutils` para que ambos usen los símbolos `libiconv_*`; el artefacto de bibliotecas pasa de 12 a 14 archivos `.a` (incluye `libiconv.a` y `libcharset.a`).
- `build-frontend-wiiu.sh`: corregido el parche de `utils/config.h` que sobrescribía el cambio de `HAVE_UTSNAME`; añadido envoltorio de `CC` para enlazar `wiiu-stubs.o`, `-liconv`, `-lbrotlidec`, `-lbrotlicommon`, `-lwut` y `-lm` al final; comprobación del binario con `powerpc-eabi-readelf` (el contenedor no trae `file`).
- Añadido `netsurf/wiiu-stubs.c` con un `alarm()` no-op solo para el enlace experimental con mbedTLS.
- GitHub Actions en verde (commit `4359dd8`): ejecución [51096323864](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323864) publica `netsurf-framebuffer-powerpc-eabi-experimental` (`nsfb`: ELF32 big-endian PowerPC, 9 938 868 bytes); ejecución [51096323821](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323821) publica `netsurf-support-libraries-powerpc-eabi` (176 archivos).
- Límites: `nsfb` no es un RPX, no tiene CRT de WUT (`_start` ausente), no está integrado en el homebrew y no se ha probado en consola. La documentación de coordinación (`README.md`, `PROGRESS.md`, `DECISIONS.md`, `PROJECT_CONTEXT.md`) se actualiza para reflejar el estado real y el reparto de trabajo entre Claude, Codex y OpenCode.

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
