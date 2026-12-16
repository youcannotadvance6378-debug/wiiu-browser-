# Investigación de proyectos y alternativas

Fecha de revisión: 2026-12-16. Enlaces revisados en esa fecha; el estado de proyectos comunitarios puede cambiar.

## Navegadores existentes en el ecosistema Wii U

### Navegador integrado de Wii U

La consola ya incluye Internet Browser basado en NetFront Browser NX y WebKit. WiiUBrew indica que las versiones 2.1/3.0 de NetFront se asocian a distintas versiones del software de sistema. Es software integrado, no un navegador homebrew moderno que podamos actualizar reemplazando su motor. Referencia: [WiiUBrew — Internet Browser](https://www.wiiubrew.org/wiki/Internet_Browser).

### NetSurf para Wii (modo Wii/vWii)

[quatric/netsurf-wii](https://github.com/quatric/netsurf-wii) y su listado en [Open Shop Channel](https://oscwii.org/library/app/netsurf) describen un port experimental de NetSurf para Wii. Usa componentes del ecosistema Wii como libogc/SDL y empaqueta un DOL. Sirve para aprender sobre límites de memoria, UI y portado de NetSurf, pero no equivale a una aplicación nativa de Wii U/Aroma ni produce el RPX que busca este proyecto.

### Homebrew de navegador nativo Wii U

En las fuentes consultadas no encontramos un navegador web general de terceros ya establecido como homebrew nativo Wii U. Hay homebrew que aprovecha el navegador integrado (por ejemplo, cargas/exploits y aplicaciones web), pero no debe confundirse con un browser nativo independiente. Esta afirmación es una búsqueda acotada, no prueba de inexistencia absoluta. Revisar periódicamente [la lista de homebrew de WiiUBrew](https://wiiubrew.org/wiki/List_of_homebrew_applications).

## Proyectos compartidos por el usuario

### Android-WiiU

[MobileGamesNetwork/Android-WiiU](https://github.com/MobileGamesNetwork/Android-WiiU) se describe como una herramienta para usar un dispositivo Android como GamePad/pantalla secundaria mientras la pantalla principal sale en un PC o laptop. **No es un port del sistema operativo Android para ejecutarse dentro de la consola Wii U.** Por ello no habilita directamente un navegador Android en el hardware Wii U. Sí inspira una idea de pantalla auxiliar/controles, pero su esquema PC + Android es distinto de una aplicación nativa Wii U.

### linux-wiiu.org

[linux-wiiu.org](https://linux-wiiu.org/) es una ruta experimental para ejecutar Linux en Wii U. La documentación de [Wii-Linux sobre Wii U](https://wiki.wii-linux.org/wiki/Wii_U) distingue ese trabajo de Wii-Linux/vWii. Arrancar Linux puede permitir software Linux, pero cambia radicalmente el proyecto: requiere boot/driver/kernel/GUI, tiene otras limitaciones de acceso a hardware, memoria y aceleración y no ofrece automáticamente una integración Aroma ni un RPX. Puede servir como experimento separado, pero no reduce claramente el trabajo de un port NetSurf nativo. El contenido del sitio principal no se pudo inspeccionar por bloqueo de robots en esta consulta, por lo que se enlaza como punto de partida y no se adjudican detalles no verificados.

## Alternativas de sistema operativo/entorno

| Ruta | Qué es | Valor para este navegador | Decisión |
|---|---|---|---|
| Wii U nativa con Aroma + WUT | App RPX que usa APIs de Wii U | Menos capas entre app, entrada, red y pantallas; respeta el objetivo del proyecto | Ruta principal |
| Linux en Wii U | Kernel y entorno Linux experimental en hardware Wii U | Podría permitir recompilar aplicaciones Linux existentes, pero requiere drivers/UI y no comparte ABI WUT | Línea de investigación separada |
| Android en Wii U | Port de Android con soporte de hardware específico | No se confirmó un sistema Android funcional para Wii U; el repo Android-WiiU analizado es companion GamePad para PC | No asumir viable; no es base de implementación |
| vWii/Wii homebrew | Ejecutable del entorno Wii compatible con parte del legado Wii | NetSurf Wii da referencia experimental; no proporciona ejecución nativa Wii U ni acceso equivalente al hardware dual-screen | Referencia, no objetivo |
| Linux como biblioteca dentro de otro sistema | Proyecto Chromium NX para Switch usa Linux as a library en Horizon OS | Arquitectura interesante de aislamiento/compatibilidad, pero Switch/Horizon y su CPU/GPU/ABI difieren de Wii U; no es portable sin portar kernel, drivers y plataforma | Inspiración conceptual solamente |

Fuentes adicionales: [Wii U en Wii-Linux Wiki](https://wiki.wii-linux.org/wiki/Wii_U), [chromium-nx](https://github.com/shodowlo/chromium-nx).

## Qué puede aportar Chromium NX (y qué no)

El repositorio [shodowlo/chromium-nx](https://github.com/shodowlo/chromium-nx) declara un navegador homebrew para Switch y Switch 2 basado en Linux como biblioteca dentro de Horizon OS. Demuestra una técnica en ese entorno; no demuestra que Chromium, Linux-as-a-library o sus drivers puedan migrarse a Wii U. El proyecto también conlleva la carga de motor Chromium, no adecuada para asumir ligera en la memoria/CPU de Wii U. Se puede estudiar para aprender de una capa de compatibilidad, pero no se recomienda como ruta del navegador Wii U.

## Motor del navegador

- **NetSurf framebuffer + frontend Wii U propio:** mejor alineación con objetivo de bajo consumo y portabilidad C; se deben portar dependencias, red/TLS y provider de render. Sigue siendo limitado para aplicaciones web modernas.
- **WebKit/NetFront de la consola:** ya está dentro del navegador oficial, pero no encontramos un SDK/API de homebrew para reaprovecharlo como motor actualizable. No planear sobre ingeniería inversa de binarios propietarios.
- **Firefox/Gecko móvil antiguo:** Gecko tiene componentes de código abierto, pero un port antiguo acumularía años de fallos de seguridad/estándares y necesitaría adaptar plataforma, gráficos, red y JS. No es un atajo a compatibilidad web contemporánea; no se recomienda sobre NetSurf.
- **Chromium/Chromium NX:** el ejemplo encontrado corresponde a Switch y usa un enfoque de Linux embebido. Portar esa pila completa a Wii U sería una escala de trabajo y memoria muy superior a adaptar NetSurf; fuera de alcance actual.
- **Proxy de renderizado remoto:** podría transformar contenido para un motor pequeño, pero añade servidor, dependencia de red, privacidad y compatibilidad de sesión. Mantener como experimento opcional, no como dependencia inicial.

## AdGuard DNS y consumo de memoria

La opción de DNS filtrado puede evitar la descarga de algunas solicitudes a dominios publicitarios/trackers y así ahorrar datos/trabajo en algunos sitios, pero no garantiza un ahorro grande de memoria ni elimina anuncios servidos desde el mismo dominio. No sustituye un bloqueador dentro del navegador. La integración solo tiene sentido si la app puede resolver DNS de forma configurable y sin modificar la red global de la consola; evaluar fallback y compatibilidad de HTTPS/DNS antes de implementarla. Ver especificaciones y perfiles oficiales en [AdGuard DNS](https://adguard-dns.io/kb/general/dns-providers/).

## Conclusión para el alcance

Mantener como proyecto principal un navegador Wii U nativo con WUT + NetSurf. Usar Linux, Android-WiiU y Chromium NX como referencias con alcances bien separados; no cambiar a un sistema operativo completo. Para el siguiente desarrollo, la prioridad sigue siendo validar el RPX de humo y la salida TV/DRC. Después, hacer un prototipo de LibNSFB/GX2 y compilar las dependencias NetSurf. Esta documentación no afirma que exista un prototipo compilado.
