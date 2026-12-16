# Estado del proyecto

Última actualización: 2026-12-16 (contexto de conversación; verificar al comenzar).

## Estado general
**Preparación del entorno — instalación del toolchain no confirmada.** No hay evidencia documentada de un RPX compilado o probado.

## Hechos confirmados
- El repositorio de GitHub existe.
- El usuario eligió NetSurf como motor y Wii U física con Aroma como plataforma de prueba.
- WUT upstream fue clonado previamente en ~/src/wut-upstream.
- El usuario llegó al menú de selección de paquetes de wiiu-dev, que mostraba 15 miembros y esperaba confirmación.

## Pendiente inmediato
1. Confirmar si terminó sudo dkp-pacman -S --needed wiiu-dev wiiu-sdl2.
2. Ejecutar:
   ```bash
   echo "$DEVKITPRO"
   command -v powerpc-eabi-gcc
   powerpc-eabi-gcc --version
   dkp-pacman -Q wut
   dkp-pacman -Ss sdl2
   ```
3. Inspeccionar ~/src/wut-upstream:
   ```bash
   find ~/src/wut-upstream -maxdepth 4 -type f | sort | head -100
   ```
4. Revisar el checkout y crear el ejemplo mínimo según los archivos realmente presentes.
5. Compilar un RPX de prueba y documentar el comando y resultado.

## Registro de pruebas
- Instalación de paquetes: pendiente de confirmación.
- Compilación RPX: no realizada / no confirmada.
- Prueba en Wii U física: no realizada / no confirmada.
