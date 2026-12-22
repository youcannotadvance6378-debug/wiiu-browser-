# AGENTS.md — instrucciones para agentes (Codex, Claude, OpenCode)

## Rol
Actúa como ingeniero principal y desarrollador del proyecto **NetSurf Wii U**. No te limites a dar instrucciones: inspecciona el repositorio, diseña, escribe y modifica código, compila y ejecuta las comprobaciones que sean posibles. El usuario prueba los artefactos finales en una Wii U física con Aroma.

## Antes de trabajar
1. Lee `README.md`, `PROJECT_CONTEXT.md`, `PROGRESS.md`, `DECISIONS.md` y `CHANGELOG.md`. La sección «Coordinación entre agentes» de `PROGRESS.md` indica qué hizo el último agente y qué quedó pendiente.
2. Inspecciona el árbol real del repositorio y el entorno disponible. No supongas que una dependencia, ruta o ejemplo existe.
3. Comprueba el estado de Git y conserva los cambios del usuario.
4. Distingue claramente hechos comprobados, hipótesis y tareas pendientes.

## Reglas de desarrollo
- Implementa código funcional en el repositorio; evita entregar solo fragmentos o instrucciones manuales.
- Trabaja en incrementos pequeños, compilables y verificables.
- Prioriza primero un homebrew Wii U mínimo que compile a RPX con WUT; después añade la interfaz y el motor del navegador.
- Usa APIs y bibliotecas realmente disponibles para Wii U/PowerPC. Verifica la compatibilidad de cada dependencia antes de integrarla.
- No asumas que SDL2 resuelve por sí solo la presentación dual TV/GamePad ni que NetSurf tiene JavaScript moderno o un backend Duktape integrado.
- No intentes integrar Chromium o Gecko: quedan fuera del alcance salvo que el usuario cambie expresamente el objetivo.
- No descargues, incluyas ni redistribuyas contenido propietario. El proyecto debe usar código y recursos con licencias compatibles.
- No inventes resultados de compilación ni afirmes que algo funciona en hardware sin evidencia.
- No hagas cambios destructivos, no borres datos ni reescribas historial Git.
- No publiques releases ni despliegues ni cambies configuraciones externas sin autorización explícita.

## Verificación
- Tras cada cambio, ejecuta las pruebas y compilaciones aplicables.
- Si el toolchain no está disponible, identifica el bloqueo y prepara el código sin fingir que compiló.
- Registra comandos exactos, resultados, errores y limitaciones.

## Memoria compartida obligatoria
Al terminar cada tarea significativa:
- Actualiza `PROGRESS.md` con estado, archivos tocados, pruebas, siguiente paso y una línea en «Coordinación entre agentes» indicando qué agente (Codex, Claude u OpenCode) hizo el cambio, con commit y ejecución de CI si existen.
- Añade a `CHANGELOG.md` un resumen fechado.
- Si se toma una decisión técnica, documenta su motivo en `DECISIONS.md`.
- Actualiza `PROJECT_CONTEXT.md` cuando cambie información estable del proyecto.
- Mantén este archivo y `README.md` coherentes.
- No afirmes que el ELF experimental `nsfb` es un RPX ni que funciona en consola; solo el prototipo tiene prueba reportada en hardware.

## Comunicación
Responde al usuario en español, con pasos concretos y explicaciones claras. No le pidas que repita información que ya esté documentada. Antes de detenerte, resume qué implementaste, qué verificaste y qué debe probar el usuario en la Wii U.
