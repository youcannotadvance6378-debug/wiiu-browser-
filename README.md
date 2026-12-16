# NetSurf Wii U

Proyecto experimental para desarrollar un navegador web nativo para **Nintendo Wii U**, utilizando **NetSurf** como motor de renderizado y **WUT/devkitPro** como base de desarrollo.

> Estado: el prototipo SDL2 compila y el usuario confirma que arranca en una Wii U física; la interfaz táctil funciona. GitHub Actions ya compila las bibliotecas de soporte de NetSurf para PowerPC; el frontend todavía no está integrado.

## Prototipo de interfaz
En [prototipo/](prototipo/README.md) hay un programa SDL2 para probar TV, GamePad, táctil, botones y páginas locales. No usa NetSurf ni carga páginas web. Hay una tarea de CI que cruza sus doce bibliotecas de soporte a PowerPC, aunque el motor aún no está enlazado al RPX. La compilación RPX está registrada en GitHub Actions; el usuario confirma arranque en Wii U física y funcionamiento táctil. NetSurf sigue pendiente.

## Objetivo
Crear un navegador homebrew para Wii U con salida en TV y controles/interfaz adaptados al GamePad. La compatibilidad con sitios web modernos estará limitada por las capacidades del motor, las bibliotecas disponibles y el hardware de la consola.

## Plataforma y herramientas previstas
- Nintendo Wii U física con Aroma para las pruebas.
- WSL2 Ubuntu en Windows como entorno de desarrollo.
- devkitPro/devkitPPC y WUT para generar ejecutables Wii U (RPX).
- NetSurf y sus componentes compatibles (por ejemplo Hubbub, LibCSS y LibDOM), sujetos a auditoría de portabilidad.
- SDL2 u otra capa de entrada/ventana, únicamente después de validar su integración real con WUT/GX2 y la pantalla del GamePad.
- Transporte HTTP/HTTPS mediante bibliotecas compatibles con PowerPC/Wii U, tras verificar dependencias y TLS.

## Arquitectura y documentos de coordinación
- [ARCHITECTURE.md](ARCHITECTURE.md): alternativas gráficas, diseño dual-screen y etapas de portado.

## Arquitectura e investigación
- [ARCHITECTURE.md](ARCHITECTURE.md): alternativas gráficas y fases de portado.
- [RESEARCH.md](RESEARCH.md): navegador Wii U, proyectos relacionados y alternativas de sistema.

## Documentos de coordinación
- [AGENTS.md](AGENTS.md): instrucciones de trabajo para Codex.
- [PROJECT_CONTEXT.md](PROJECT_CONTEXT.md): contexto técnico consolidado.
- [PROGRESS.md](PROGRESS.md): estado actual y tareas siguientes.
- [DECISIONS.md](DECISIONS.md): decisiones y justificaciones.
- [CHANGELOG.md](CHANGELOG.md): historial de cambios.

## Licencia
El proyecto se distribuye bajo GNU GPL versión 2 únicamente (**GPL-2.0-only**). Véase el texto completo en [LICENSE](LICENSE).

## Principios
1. Primero conseguir un RPX mínimo compilable con WUT.
2. Validar cada dependencia en la plataforma antes de incorporarla.
3. Avanzar por fases pequeñas y mantener una compilación reproducible.
4. Probar en hardware real; no confundir compilación con funcionamiento en consola.
5. No prometer compatibilidad con aplicaciones web actuales: NetSurf no es Chromium y su soporte de JavaScript/estándares modernos es limitado.

## Primera tarea para Codex
Lee todos los documentos de coordinación, inspecciona el repositorio y el entorno. Verifica el estado real de devkitPro/WUT y SDL2. Después presenta un diagnóstico breve y comienza por preparar un proyecto WUT mínimo que genere un RPX, sin integrar todavía todo NetSurf. Actualiza los archivos de memoria compartida al terminar.
