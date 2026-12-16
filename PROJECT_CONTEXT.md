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
- Investigar portabilidad de Hubbub, LibCSS, LibDOM y demás dependencias.
- Investigar backend de dibujo y eventos: WUT/GX2 y/o SDL2, sin asumir que SDL2 ofrece automáticamente integración dual-screen.
- TV: área principal de visualización web.
- El prototipo SDL2 de interfaz ya arranca en Wii U física y su entrada táctil fue confirmada por el usuario; el detalle de cada pantalla/acción debe documentarse.
- Red: HTTP y HTTPS mediante una pila y TLS que realmente compilen para PowerPC/Wii U.

## Estado de arquitectura (2026-12-16)
- Véase [ARCHITECTURE.md](ARCHITECTURE.md) para el estudio de alternativas y fases de portado.\n- Véase [RESEARCH.md](RESEARCH.md) para el navegador oficial/homebrew, proyectos de Linux/Android y sus límites; incluye fuentes verificadas a fecha de revisión.
- Frontera recomendada para integrar NetSurf: frontend framebuffer/LibNSFB o adaptación equivalente. El prototipo SDL2/WUT ya se compiló según el registro y fue probado en hardware para arranque/táctil; sigue pendiente decidir cómo reutilizarlo y validar el render dual-screen de NetSurf.
- El port experimental netsurf-wii compila con tecnologías específicas de Wii (libogc/SDL 1.2/DOL) y solo es referencia; no es una base binaria para Aroma/WUT.
- En una sesión de análisis anterior no hubo terminal local accesible. Desde entonces, la memoria del proyecto registra una compilación RPX por GitHub Actions y el usuario confirmó arranque físico y entrada táctil.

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

## Flujo de trabajo entre ChatGPT y Codex
GitHub es el punto común de documentación. ChatGPT y Codex no comparten automáticamente sus memorias internas; ambos pueden consultar y actualizar estos archivos si tienen acceso al mismo repositorio.
- Codex debe leer primero AGENTS.md y los documentos de contexto.
- Tras cambios relevantes, Codex actualiza PROGRESS.md, CHANGELOG.md y, cuando proceda, DECISIONS.md.
- ChatGPT puede consultar estos documentos para continuar el trabajo.
- El usuario coordina y prueba en hardware. Los archivos son memoria de proyecto, no una sincronización automática de conversaciones privadas.

## Próximos objetivos
1. Confirmar estado de instalación devkitPro/pacman.
2. Verificar variables de entorno y binarios PowerPC.
3. Verificar paquetes WUT y SDL2 disponibles.
4. Inspeccionar estructura real del checkout WUT.
5. Crear y compilar un RPX mínimo.
6. Probar carga en Wii U con Aroma.
7. Diseñar e implementar una interfaz dual-screen.
8. Auditar y portar NetSurf y sus dependencias de forma incremental.
9. Añadir red/TLS y funciones de navegador tras pruebas de compatibilidad.

## Avance de integración (2026-12-16)
- GitHub Actions compiló doce bibliotecas de soporte de NetSurf para `powerpc-eabi`; véase la ejecución [49925161280](https://github.com/youcannotadvance6378-debug/wiiu-browser-/actions/runs/49925161280) y su artefacto.
- LibNSFB lleva un parche local mínimo que detecta el objetivo PowerPC big-endian sin usar `<endian.h>` de glibc.
- Esto no significa que el motor o el frontend estén integrados: el RPX actual sigue siendo un prototipo de interfaz con páginas locales. El siguiente paso es fijar una revisión de NetSurf compatible y compilar/enlazar el frontend framebuffer; luego hace falta un backend de salida/entrada Wii U.
