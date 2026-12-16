# Estado del proyecto

Última actualización: 2026-12-16.

## Estado general
**Prototipo Wii U compilado y arrancado en consola física; entrada táctil comprobada. NetSurf todavía no está integrado.**

## Hitos confirmados
- Existe `prototipo/`, un homebrew SDL2 para probar la interfaz, pantallas/controles y páginas locales; aún no usa NetSurf ni carga sitios web.
- La documentación previa registra compilación RPX exitosa en GitHub Actions (commit `863ca99`, ejecución `49910047461`) y compilación Linux SDL2.
- El usuario confirma que el homebrew de prueba arranca en una Wii U física y que la interfaz táctil funciona.
- La prueba en hardware se registra como confirmada por el usuario. No se conocen en este registro el modelo/revisión, versión Aroma, archivo RPX exacto ni pasos de reproducción.

## Pendiente
1. Registrar hash/artefacto de la versión probada, versión de Aroma, pasos de instalación/arranque y qué acciones táctiles se comprobaron.
2. Completar y documentar validación de TV/GamePad y ciclo de suspensión/retorno si todavía no están cubiertos por la prueba.
3. Fijar una versión de NetSurf y compilar sus dependencias una por una para Wii U/PowerPC.
4. Integrar primero una página HTML local en el frontend; luego red, TLS y navegación HTTPS.
5. Medir memoria/velocidad en Wii U física y corregir diferencias entre la UI de prueba y el frontend NetSurf.

## Cambios documentales recientes
- `ARCHITECTURE.md`: propuesta WUT + NetSurf/LibNSFB, evaluación SDL2/GX2, memoria, pantallas, DNS/TLS y fases.
- `RESEARCH.md`: ecosistema de navegadores Wii U y proyectos relacionados.
- `LICENSE`: GNU GPL versión 2 únicamente (`GPL-2.0-only`).

## Verificación y límites
- RPX: compilación en GitHub Actions registrada en la memoria previa; ejecución en consola física reportada por el usuario.
- Entrada táctil y arranque en Wii U física: confirmados por el usuario.
- Integración de NetSurf y carga de páginas web: pendiente.
- No se ha registrado aún una prueba reproducible con versión, pasos y artefacto identificados.
