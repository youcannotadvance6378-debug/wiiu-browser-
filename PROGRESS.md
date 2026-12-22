# Estado del proyecto

Última actualización: 2026-12-22.

## Estado general
**El prototipo SDL2 arranca en una Wii U física y la entrada táctil funciona (confirmado por el usuario). En CI, las bibliotecas de soporte de NetSurf, GNU libiconv y el frontend framebuffer upstream de NetSurf compilan y enlazan para `powerpc-eabi`. El resultado es un ELF experimental (`nsfb`), no un RPX, y todavía no está integrado en el homebrew ni probado en consola.**

## Hitos confirmados
- Existe `prototipo/`, un homebrew SDL2 para probar la interfaz, pantallas/controles y páginas locales; no usa NetSurf ni carga sitios web.
- La documentación previa registra compilación RPX exitosa en GitHub Actions (commit `863ca99`, ejecución `49910047461`) y compilación Linux SDL2.
- El usuario confirma que el homebrew de prueba arranca en una Wii U física y que la interfaz táctil funciona. No se conocen en este registro el modelo/revisión, versión Aroma, archivo RPX exacto ni pasos de reproducción.

## Estado verificado de NetSurf (2026-12-22)
- `netsurf/build-deps-wiiu.sh` compila GNU libiconv 1.18 (estático, `powerpc-eabi`) y después doce bibliotecas de soporte fijadas; instala 14 archivos `.a` en `inst-powerpc-eabi/lib`: `libiconv`, `libcharset`, `libwapcaplet`, `libparserutils`, `libhubbub`, `libdom`, `libcss`, `libnsgif`, `libnsbmp`, `libnsutils`, `libnspsl`, `libnslog`, `libsvgtiny`, `libnsfb`.
- `netsurf/build-iconv-wiiu.sh` compila e instala `libiconv.a` e `iconv.h` explícitamente porque libiconv 1.18 no tiene regla `install` en `lib/` ni en `include/`. Si `curl` no está disponible, descarga con `python3`; si libiconv ya está instalado en el prefijo, no lo reconstruye.
- `libparserutils` se compila **después** de libiconv para que use el `iconv.h` de GNU (símbolos `libiconv_*`) y coincida con la biblioteca enlazada.
- `netsurf/build-frontend-wiiu.sh` fija NetSurf en `a471a0d44274ec57fee5e5f30ae59fbd2ad02656`, aplica los parches/transformaciones de `utils/config.h` (`HAVE_UTSNAME`, `HAVE_MMAP`, `*at`, `HAVE_REGEX` desactivados bajo `__WIIU__`), añade `-DNO_IPV6`, desactiva Duktape, utf8proc, PNG, JPEG, WEBP y MNG, y compila `TARGET=framebuffer` con `powerpc-eabi-gcc`.
- `netsurf/wiiu-stubs.c` aporta un `alarm()` no-op para poder enlazar `libmbedcrypto` (mbedTLS) en este ELF experimental.
- El script genera un envoltorio de `CC` para añadir al final del enlace los archivos estáticos que NetSurf deja en orden incorrecto: `wiiu-stubs.o`, `-liconv`, `-lbrotlidec`, `-lbrotlicommon`, `-lwut`, `-lm`.
- CI en verde (commit `4359dd8`, 2026-12-22):
  - Frontend: ejecución [51096323864](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323864). Artefacto `netsurf-framebuffer-powerpc-eabi-experimental` (zip 4 601 277 bytes, SHA-256 `6554687c33ed9d2a9ae2eaabdb48a70058717c1068a84dc68ed0529f974e73cf`), con `nsfb` de 9 938 868 bytes.
  - Bibliotecas de soporte: ejecución [51096323821](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323821). Artefacto `netsurf-support-libraries-powerpc-eabi` (176 archivos, zip 1 600 566 bytes, SHA-256 `d0de85411e008149fb521efbb816fc28d25244324f56c695cb0a48b93143384f`).
- `nsfb` es un **ELF32, big-endian, EXEC, Machine PowerPC**; el enlazador avisa `cannot find entry symbol _start` porque no se enlaza con el CRT/specs de WUT. **No es un RPX, no es un WUHB y no se puede instalar en la consola.**

## Coordinación entre agentes
Los documentos de esta raíz son la memoria compartida. Cada agente debe dejar aquí lo verificado y lo pendiente antes de detenerse.

- **Codex (2026-12-16):** redactó `ARCHITECTURE.md` y `RESEARCH.md`; cambió la licencia a GPL-2.0-only; registró el prototipo y la prueba táctil; creó `build-deps-wiiu.sh`, `build-frontend-wiiu.sh`, el flujo framebuffer y los primeros intentos de libiconv. Dejó el frontend compilando todos sus módulos pero fallando en el enlace y en la instalación de libiconv.
- **Claude (2026-12-16 y 2026-12-22):** ajustó el build de libiconv en varios commits (`f0a2633`, `8bf0fc4`, `a60502c`, `153f648`); el 2026-12-22 corrigió la instalación de `libiconv.a` (`45ee291`), pero el paso `make -C include install` seguía fallando (ejecución `51089922064`). Entró en cooldown después de ese commit.
- **OpenCode (2026-12-22):** terminó la instalación de `iconv.h` (`2d8a767`); corrigió una sobrescritura en el script Python que dejaba `HAVE_UTSNAME` activo (`b53bd02`); añadió `wiiu-stubs.c` y el envoltorio de enlace (`b43bc99`); instaló libiconv antes de libparserutils (`9dd9ef9`); sustituyó el comando ausente `file` por `powerpc-eabi-readelf` (`4359dd8`). Resultado: ambos flujos de NetSurf en verde.

## Pendiente (en orden recomendado)
1. Registrar hash/artefacto de la versión del prototipo probada en consola, versión de Aroma, pasos de instalación/arranque y qué acciones táctiles se comprobaron.
2. Decidir e implementar el frontend Wii U real: partir de `frontends/framebuffer` o de un frontend propio, con backend de superficie/entrada LibNSFB + SDL2/GX2 y arranque WUT; empaquetar en RPX/WUHB y probar en hardware.
3. Antes de eso, decidir si `nsfb` se enlaza con `-specs=wut.specs`/CRT de WUT o si el frontend se integra como biblioteca en el homebrew SDL2 existente.
4. Verificar en consola la red y TLS (libcurl + mbedTLS ya enlazados en el ELF experimental): DNS, HTTPS, certificados, fecha/hora y la limitación del `alarm()` no-op.
5. Reevaluar `NETSURF_USE_PNG/JPEG/WEBP` con portlibs de Wii U (ahora están desactivados) y `utf8proc`/IDN.
6. Normalizar los parches (el índice `wiiu000` de `netsurf-wiiu-no-mmap.patch` no es un hash git válido) y considerar guards basados en `__BYTE_ORDER__` en lugar de `__powerpc__`.
7. Medir memoria/velocidad en Wii U física y comparar con el prototipo.

## Notas operativas
- El token de `gh` usado el 2026-12-22 no tiene el scope `workflow`: los cambios en `.github/workflows/*` se rechazan al hacer push. Hay que pedir al usuario `gh auth refresh -s workflow` o editar el workflow desde GitHub.
- Consecuencia: `netsurf-framebuffer-wiiu.yml` aún no incluye `netsurf/build-deps-wiiu.sh` ni `netsurf/wiiu-stubs.c` en `on.push.paths`; los cambios en `build-deps-wiiu.sh` solo disparan el flujo de frontend si también cambia `build-iconv-wiiu.sh` o `build-frontend-wiiu.sh`. Conviene añadirlos cuando se pueda editar el workflow.
- El artefacto de bibliotecas de soporte ahora incluye `libiconv.a` y `libcharset.a`, y su `libparserutils.a` usa los símbolos `libiconv_*`.

## Verificación y límites
- RPX del prototipo: compilación en GitHub Actions registrada en la memoria previa; ejecución en consola física reportada por el usuario.
- Entrada táctil y arranque en Wii U física: confirmados por el usuario.
- Bibliotecas de soporte, libiconv y frontend NetSurf: compilación y enlace confirmados en CI (2026-12-22).
- `nsfb` ejecutándose en Wii U, RPX con NetSurf, renderizado, red/TLS y carga web: pendientes.
- No se ha registrado aún una prueba reproducible con versión, pasos y artefacto identificados.
