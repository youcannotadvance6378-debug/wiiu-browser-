# Arquitectura propuesta para NetSurf Wii U

Actualizado: 2026-12-16. Este documento separa los hechos publicados de las decisiones que aún requieren prototipo.

## Resumen

La ruta viable es conservar el motor NetSurf y su frontend framebuffer como punto de partida, pero construir un frontend/adaptador nativo para Wii U con WUT. El primer entregable debe ser un RPX pequeño que pruebe gráficos, eventos de mando y empaquetado Aroma. Después se integra NetSurf por capas.

No se debe reutilizar directamente como destino el homebrew `netsurf-wii`: ese proyecto compila para Wii (PowerPC Gekko) usando libogc, SDL 1.2 y produce DOL. Sus parches, decisiones de memoria y secuencia de integración son referencias útiles; su binario y llamadas Wii no sustituyen WUT ni el RPX de Wii U.

## Hechos comprobados en documentación pública

- WUT es el SDK para crear RPX/RPL de Wii U; devkitPro recomienda el grupo `wiiu-dev`. Su documentación describe Make y CMake y la función `wut_create_rpx(target)`. El toolchain actual también expone el wrapper `powerpc-eabi-cmake`. Referencias: [WUT](https://github.com/devkitPro/wut), [WUT toolchain](https://github.com/devkitPro/wut/blob/master/share/wut.toolchain.cmake).
- NetSurf ofrece un frontend framebuffer y LibNSFB, una abstracción de dibujo sobre memoria lineal con proveedores SDL, X, VNC y otros. No hay proveedor Wii U documentado, así que hace falta adaptar la salida. Referencias: [LibNSFB](https://www.netsurf-browser.org/projects/libnsfb/), [proyectos y bibliotecas de NetSurf](https://www.netsurf-browser.org/projects/).
- Las bibliotecas de NetSurf incluyen Hubbub (HTML), LibCSS, LibDOM, LibParserUtils, LibWapcaplet, decodificadores de imágenes y LibNSFB. La portabilidad de cada dependencia y su licencia se debe comprobar en el commit concreto que se integre.
- Existe [quatric/netsurf-wii](https://github.com/quatric/netsurf-wii), un port experimental de NetSurf para Wii que usa framebuffer/LibNSFB, SDL 1.2, curl y mbedTLS. Es una referencia de portabilidad, no evidencia de que compile o funcione en Wii U.

## Pipeline propuesto

```text
WUT RPX / Aroma
  ├─ controlador de aplicación (inicio, pausa, salida, configuración)
  ├─ entrada Wii U: VPAD/teclas/mando; táctil como puntero
  ├─ frontend NetSurf adaptado
  │    ├─ navegación, URL, historial, zoom, scroll
  │    ├─ NetSurf core: HTML / CSS / layout / render
  │    └─ portabilidad de fetch, almacenamiento y temporizadores
  ├─ superficie de dibujo
  │    └─ proveedor LibNSFB propio o adaptador de framebuffer
  ├─ red: sockets Wii U + fetcher NetSurf + TLS verificado
  └─ salida GX2
       ├─ TV: viewport principal de página
       └─ GamePad: controles y teclado; espejo opcional de página
```

## Alternativas gráficas

### A. LibNSFB con proveedor GX2 nativo — recomendación para la arquitectura final

Añadir un proveedor que entregue una superficie de píxeles a NetSurf y copie/actualice regiones en buffers GX2. Permite controlar formatos de pixel, alineación, caché, resolución y actualizaciones parciales, sin cargar con un backend SDL no auditado. Coste: hay que implementar y depurar el proveedor, conversión/formato de píxel, sincronización de GPU y ciclo de presentación.

### B. SDL2 como prototipo temprano

Puede reducir el trabajo de ventana/eventos y ayudar a validar el frontend existente, pero la disponibilidad de SDL2 en el toolchain no demuestra que el backend presente TV y GamePad como dos destinos independientes ni que gestione correctamente memoria/ciclo de vida de Aroma. Probar un RPX SDL2 mínimo antes de elegirlo. Si solo ofrece una superficie útil, puede seguir siendo una vía de entrada/teclado sin ser la salida dual-screen final.

### C. Renderer/ventana íntegramente propios

Integrar NetSurf core con un frontend propio y GX2 sin LibNSFB. Da control máximo, pero duplica trabajo existente en el frontend framebuffer. Considerarlo solo si LibNSFB impone incompatibilidades sustanciales con el ABI o los tipos de pixel del objetivo.

### Decisión provisional

Usar LibNSFB como frontera gráfica y comparar un proveedor SDL2 de prototipo con un proveedor GX2. No fijar SDL2 ni asumir dual-screen antes de validar en Wii U. Mantener el render principal en una sola superficie. El espejo en GamePad será opcional y a menor resolución para limitar buffers duplicados.

## Interfaz y memoria

- TV: página y navegación principal; GamePad: barra de dirección, controles, teclado virtual y controles de zoom/historial. Permitir alternar un espejo de la página en GamePad si la medición de memoria lo permite.
- Iniciar en una resolución framebuffer reducida (p. ej. 854×480 o menor, configurable) y medir coste real, sin prometer fluidez todavía.
- Presupuesto explícito para buffers GX2, framebuffer, imágenes decodificadas, DOM/CSS, caché de recursos y pila/heap. Usar límites configurables; liberar caché e imágenes al superar presión de memoria.
- Reducir animaciones y carga de imágenes opcionalmente, con modo de ahorro de datos. Aplicar User-Agent móvil configurable como pista de contenido adaptado; no garantiza que una web moderna funcione.
- JavaScript: desactivado inicialmente salvo páginas que lo necesiten. Auditar qué motor de scripting y qué API de NetSurf están disponibles en la versión fijada. No equiparar Duktape con compatibilidad ECMAScript moderna.
- DNS: ofrecer AdGuard DNS como opción documentada/configurable solo si la ruta de resolución de nombres en Wii U lo permite de forma fiable. DNS filtrado puede evitar algunas solicitudes de anuncios/trackers, pero no equivale a un bloqueador cosmético y no bloquea anuncios servidos desde el mismo dominio. Verificar DoH/TLS y fallbacks; no fijar DNS global de la consola ni interceptar tráfico fuera de la aplicación.

## Red y seguridad

Antes de comprometer curl/TLS, comprobar en devkitPro los paquetes y ABI para Wii U/PowerPC, resolver DNS, sockets, certificados raíz, validación de hostname/fecha, SNI y TLS moderno. Un port de Wii con curl/mbedTLS es una pista, no prueba de que se pueda enlazar sin cambios a WUT. Si TLS moderno no puede portarse, documentar la limitación; no degradar HTTPS de forma silenciosa.

El fetcher de NetSurf debe conservar límites de tamaño, timeouts y cancelación de carga. Evitar una arquitectura proxy obligatoria al inicio: añade infraestructura y un punto de fallo. Se puede investigar un proxy de compatibilidad opcional solo tras medir las limitaciones nativas.

## Secuencia de implementación y puertas de salida

1. **Inventario local**: confirmar estado de Git, versiones de devkitPro/WUT, compilador y paquetes realmente instalados.
2. **RPX de humo WUT**: ventana/salida básica, presentación TV/DRC, lectura de botones y táctil; compilar con el toolchain instalado. Probar en Aroma antes de expandir.
3. **Prototipo de superficie**: actualizar una superficie, dibujar texto/rectángulos, medir memoria y comparar SDL2 vs GX2.
4. **Núcleo NetSurf**: fijar versión/tag; compilar dependencias una por una para PowerPC; crear página local HTML estática antes de la red.
5. **Frontend y entrada**: enlazar navegación, scroll, zoom, foco y teclado virtual; probar TV/DRC.
6. **Red/TLS**: HTTP y HTTPS con validación comprobable, DNS configurable y gestión de certificados.
7. **Compatibilidad/memoria**: conjunto de páginas de prueba, uso de heap, errores de layout/DOM, opciones de ahorro y User-Agent móvil.
8. **Empaquetado y pruebas**: RPX/Aroma, registro de comandos, artefactos y resultados tanto en emulador auxiliar como en hardware físico.

Cada puerta debe producir evidencia (comando, versión, salida y limitaciones) antes de pasar a la siguiente.

## Estado de este análisis

El repositorio consultado contiene documentación, pero aún no contiene código del navegador. En esta sesión no se pudo abrir una terminal local ni leer la ruta adjunta de Downloads mediante las herramientas disponibles; por tanto no se confirmó el estado actual del checkout, toolchain o hardware, ni se compiló nada. Se actualizará esta arquitectura con el contenido del README de contexto cuando esté disponible en un medio legible por las herramientas.
