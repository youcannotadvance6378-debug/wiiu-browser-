# Prototipo de interfaz (Wii U)

Prueba cómo se siente un navegador en la TV y el GamePad. **No usa NetSurf ni carga internet.**

## Compilar con GitHub (sin instalar nada)
1. Sube la carpeta `prototipo` a la raíz del repositorio.
2. En GitHub: Add file > Create new file, escribe el nombre `.github/workflows/compilar.yml`
   y pega el contenido de ese archivo.
3. Abre la pestaña Actions > "Compilar prototipo Wii U". Al terminar en verde, descarga
   el artefacto `navegador-prototipo`.

## Probar en la consola (Aroma)
Copia `navegador_prototipo.wuhb` a `sd:/wiiu/apps/` y ábrelo desde el menú de Wii U.

## Qué anotar
- ¿Se ve la imagen en la TV y en el GamePad?
- ¿El táctil acierta donde tocas? ¿Se desplaza con fluidez?
- ¿Funcionan la cruceta, A, B, R, L, ZL, X y +?
- ¿Aparece el teclado con X y escribe la dirección?
- ¿Sobrevive a HOME, volver y cerrar?

Licencia: GPL-2.0-only. La fuente de `font.h` deriva de DejaVu Sans Mono.
