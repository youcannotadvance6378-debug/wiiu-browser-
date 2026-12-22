# Contexto compartido del proyecto

## Identidad y objetivo
- Nombre de trabajo: NetSurf Wii U.
- Repositorio: https://github.com/youcannotadvance6378-debug/wiiu-browser-
- Objetivo: navegador homebrew nativo para Nintendo Wii U.
- Motor elegido: NetSurf.
- Pruebas objetivo: consola Wii U física con Aroma; no vWii ni Cemu como destino principal.
- El usuario trabaja desde Windows y WSL2 Ubuntu y prefiere instrucciones en español, paso a paso y con comandos verificables.

## Arquitectura objetivo (NetSurf pendiente; prototipo de interfaz ya implementado)
- WUT/devkitPPC para binario Wii U RPX.
- NetSurf como motor HTML/CSS.
- Investigar portabilidad de Hubbub, LibCSS, LibDOM y demás dependencias (doce bibliotecas + GNU libiconv ya cruzan a `powerpc-eabi`; ver `PROGRESS.md`).
- Investigar backend de dibujo y eventos: WUT/GX2 y/o SDL2, sin asumir que SDL2 ofrece automáticamente integración dual-screen.
- TV: área principal de visualización web.
- El prototipo SDL2 de interfaz ya arranca en Wii U física y su entrada táctil fue confirmada por el usuario; el detalle de cada pantalla/acción debe documentarse.
- Red: HTTP y HTTPS mediante una pila y TLS que realmente compilen para PowerPC/Wii U.

## Estado de arquitectura (2026-12-16; avance 2026-12-22)
- Véase [ARCHITECTURE.md](ARCHITECTURE.md) para el estudio de alternativas y fases de portado.
- Véase [RESEARCH.md](RESEARCH.md) para el navegador oficial/homebrew, proyectos de Linux/Android y sus límites; incluye fuentes verificadas a fecha de revisión.
- Frontera recomendada para integrar NetSurf: frontend framebuffer/LibNSFB o adaptación equivalente. El prototipo SDL2/WUT ya se compiló según el registro y fue probado en hardware para arranque/táctil; sigue pendiente decidir cómo reutilizarlo y validar el render dual-screen de NetSurf.
- El port experimental netsurf-wii compila con tecnologías específicas de Wii (libogc/SDL 1.2/DOL) y solo es referencia; no es una base binaria para Aroma/WUT.
- **2026-12-22:** el frontend `framebuffer` upstream de NetSurf compila y enlaza en CI para `powerpc-eabi` como ELF experimental `nsfb` (sin CRT de WUT, no es RPX). Esto valida la portabilidad de compilación, no la integración gráfica ni la ejecución en consola. Detalle en [PROGRESS.md](PROGRESS.md).

## Límites conocidos
- NetSurf no es Chromium/Gecko.
- No debe prometerse compatibilidad completa con sitios modernos, aplicaciones web complejas o JavaScript moderno.
- Duktape se mencionó como posible línea de investigación, pero no asumir que NetSurf lo soporta de forma integrada.
- No integrar Chromium ni Gecko.
- La compatibilidad de dependencias, TLS, SDL2 y APIs gráficas debe demostrarse mediante pruebas.

## Entorno y progreso previo (según conversación del usuario; volver a comprobar)
- PC Windows 11, WSL2 Ubuntu.
- WSL mostró el aviso de virtualización anidada ERROR_INVALID_DATA, pero sí abrió el shell; no se considera el bloqueo principal para compilar Wii U.
- La instalación de devkitPro tuvo inicialmente un 403 al descargar el instalador. Se resolvió usando un User-Agent de navegador.
- El instalador añadió el repositorio apt.devkitpro.org, pero encontró un bloqueo de dpkg interrumpido. Se indicó ejecutar sudo dpkg --configure -a, sudo apt --fix-broken install, sudo apt update y luego instalar devkitpro-pacman. No asumir que esos pasos ya terminaron.
- El usuario llegó a ejecutar sudo dkp-pacman -S --needed wiiu-dev wiiu-sdl2. El menú mostró 15 miembros del grupo wiiu-dev y estaba esperando confirmación; el usuario debía pulsar Enter para seleccionar todos. No hay confirmación de que la instalación haya terminado.
- En un chequeo anterior DEVKITPRO estaba vacío y powerpc-eabi-gcc / powerpc-eabi-cmake no se encontraban; esto fue antes de completar la instalación.
- WUT upstream se clonó en ~/src/wut-upstream. Una ruta de ejemplo que se intentó copiar (samples/cmake/helloworld) no se encontró en el clon local. Inspeccionar el árbol real antes de usar rutas.
- El proyecto local previo estaba en ~/projects/NetSurf-WiiU, pero el repositorio GitHub indicado aquí es el destino de coordinación. Verificar cómo se relacionan ambas carpetas y no asumir que son el mismo checkout.
- Existía un meta.xml experimental con nombre “NetSurf Wii U”, versión 0.1.0 y descripción “Native Wii U web browser”; verificar si está presente antes de reutilizarlo.

## Flujo de trabajo entre agentes (Codex, Claude, OpenCode)
GitHub es el punto común de documentación. Los agentes no comparten automáticamente sus memorias internas; todos pueden consultar y actualizar estos archivos si tienen acceso al mismo repositorio.
- Cualquier agente debe leer primero `AGENTS.md`, `PROJECT_CONTEXT.md`, `PROGRESS.md`, `DECISIONS.md` y `CHANGELOG.md`.
- Tras cambios relevantes, actualizar `PROGRESS.md`, `CHANGELOG.md` y, cuando proceda, `DECISIONS.md` y este archivo.
- `PROGRESS.md` incluye una sección «Coordinación entre agentes» con lo que hizo cada uno y los commits/ejecuciones verificables; mantenerla al día evita duplicar trabajo o contradecir estados.
- El usuario coordina y prueba en hardware. Los archivos son memoria de proyecto, no una sincronización automática de conversaciones privadas.

## Próximos objetivos
Completados (2026-12-16/22): instalación de devkitPro/WUT/SDL2 en CI, RPX mínimo del prototipo probado en consola, interfaz dual-screen del prototipo, doce bibliotecas de soporte + GNU libiconv, compilación y enlace del frontend framebuffer como ELF experimental.

Pendientes, en orden:
1. Registrar artefacto/hash del prototipo probado, versión de Aroma y pasos de prueba.
2. Integrar NetSurf en un RPX/WUHB real: backend de superficie/entrada (LibNSFB + SDL2/GX2 o frontend propio), arranque WUT, recursos y bucle de eventos.
3. Probar renderizado local en consola y medir memoria/rendimiento.
4. Verificar red/TLS en consola (DNS, HTTPS, certificados, fecha, limitación del `alarm()` no-op).
5. Reactivar PNG/JPEG/WEBP con portlibs y revisar utf8proc/IDN.

## Avance de integración (actualizado 2026-12-22)
- GitHub Actions compila GNU libiconv 1.18 y doce bibliotecas de soporte para `powerpc-eabi` (14 archivos `.a` en total; ejecución [51096323821](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323821)).
- El frontend `framebuffer` upstream de NetSurf (revisión fija `a471a0d4`) compila y enlaza como ELF32 big-endian PowerPC `nsfb` (ejecución [51096323864](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/51096323864)).
- `libparserutils` se compila con el `iconv.h` de GNU libiconv (símbolos `libiconv_*`); el enlace usa un envoltorio de `CC` y un stub `alarm()` no-op para mbedTLS (véase `DECISIONS.md`, D-011).
- Límites: `nsfb` no es un RPX ni usa el CRT de WUT, no está integrado en el homebrew y no se ha probado en consola. El RPX actual sigue siendo el prototipo SDL2 con páginas locales. El siguiente paso es el backend de salida/entrada Wii U y el empaquetado RPX.
