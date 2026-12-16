# Decisiones técnicas

## D-001 — Motor NetSurf
**Estado:** elegido.
Se utilizará NetSurf como motor del navegador. Motivo: se busca una solución más ligera y portable que Chromium/Gecko para el hardware limitado de Wii U. La compatibilidad web moderna será necesariamente limitada y debe documentarse.

## D-002 — Plataforma objetivo
**Estado:** elegido.
La plataforma final de prueba es una Wii U física con Aroma. Cemu puede servir como comprobación auxiliar, pero no sustituye la prueba en hardware.

## D-003 — Entorno de compilación
**Estado:** elegido.
Windows 11 + WSL2 Ubuntu + devkitPro/devkitPPC + WUT.

## D-004 — Salida inicial
**Estado:** elegido.
Priorizar un ejecutable RPX mínimo con WUT antes de integrar el motor completo. Considerar WUHB solo en una fase posterior, cuando el empaquetado y los metadatos estén verificados.

## D-005 — Arquitectura gráfica y dual-screen
**Estado:** prototipo de interfaz parcialmente validado; integración del motor pendiente.
Usar el frontend framebuffer de NetSurf/LibNSFB como límite entre el motor y el backend Wii U. El prototipo SDL2 ya compila a RPX y el usuario confirma arranque en hardware y entrada táctil; falta probar el render de NetSurf en TV y GamePad y medir memoria. Como objetivo de UI, página principal en TV y controles/teclado en GamePad; evitar mantener dos superficies completas en memoria si no aportan valor. La decisión final de backend gráfico requiere integración del motor en hardware.

## D-006 — Red y HTTPS
**Estado:** por investigar.
Evaluar bibliotecas HTTP/TLS con soporte real para Wii U/PowerPC. No asumir que curl o mbedTLS compilan sin ajustes ni que el sistema proporciona automáticamente todas las funciones necesarias.

## D-007 — DNS con filtrado
**Estado:** investigar como opción de usuario, no requisito de arquitectura.
AdGuard DNS puede bloquear parte de las solicitudes de publicidad y rastreo, reduciendo descargas y recursos en ciertos sitios. Su viabilidad depende de resolver nombres configurable desde la aplicación y de compatibilidad de Wii U. No equivale a bloqueo cosmético, no filtra necesariamente anuncios del mismo dominio y no debe cambiar la configuración global de red de la consola. Primero se medirá la ruta de DNS de WUT/fetcher y se expondrá una opción con fallback documentado solo si es fiable.

## D-008 — Port de Wii como referencia
**Estado:** aceptado como fuente de investigación, no como base binaria.
El port experimental netsurf-wii ofrece experiencia con NetSurf, framebuffer, curl/TLS y límites de memoria, pero usa APIs y salida de Wii/libogc/SDL 1.2 y DOL. Reutilizar solo componentes portables después de revisar licencias y ABI; el ejecutable objetivo debe construirse con WUT para Wii U.

## D-009 — Licencia del repositorio
**Estado:** elegida por el usuario.
El repositorio usa GNU GPL versión 2 únicamente (`GPL-2.0-only`), no GPL-2.0-or-later. `LICENSE` contiene el texto íntegro de la licencia.

## D-010 — Compilación de dependencias NetSurf
**Estado:** comprobado en CI.
Compilar las bibliotecas de soporte en un paso reproducible con WUT/devkitPPC y mantener sus revisiones fijadas. LibNSFB requiere detección explícita del endianness PowerPC porque el toolchain newlib no proporciona el encabezado glibc `<endian.h>`. La compilación exitosa de estas bibliotecas es solo una puerta previa; no acredita el frontend ni la integración gráfica.
