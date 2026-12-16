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
**Estado:** por investigar.
Se desea usar TV para la página y GamePad para controles/teclado. No se ha decidido todavía entre SDL2, GX2 directo u otra estrategia. Debe realizarse un prototipo mínimo antes de comprometer la arquitectura.

## D-006 — Red y HTTPS
**Estado:** por investigar.
Evaluar bibliotecas HTTP/TLS con soporte real para Wii U/PowerPC. No asumir que curl o mbedTLS compilan sin ajustes ni que el sistema proporciona automáticamente todas las funciones necesarias.
