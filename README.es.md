[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - Plugin para OBS (Fork de Flood Tuber por justflood)

**Flood Tuber Mod ES** es un fork gratuito, modificado y mejorado del plugin nativo para OBS Studio **[Flood Tuber](https://github.com/justflood/flood-tuber)**, creado originalmente por **justflood**.

* **Propósito de este mod:** Añadir traducción completa al español junto con soporte multi-idioma actualizado y nuevas mecánicas de animación en reposo (movimiento inactivo al guardar silencio y múltiples ranuras de acciones aleatorias) manteniendo la ligereza del plugin original.
* **Versión actual:** **v1.3.1** (Basado en **Flood Tuber v1.3.0+**, compatible con OBS Studio 33.0.0 y superior, así como versiones anteriores si se compila desde el código fuente).
* **Apoya el proyecto original:** Si buscas la versión estándar oficial o deseas apoyar directamente al creador original, te invitamos a visitar y dar estrella al repositorio oficial **[justflood/flood-tuber](https://github.com/justflood/flood-tuber)**.
* **Transparencia y Seguridad (100% Código Abierto):** Este plugin está completamente libre de virus, rastreadores o código malicioso. Todo el código fuente modificado está publicado abiertamente en este repositorio bajo la licencia **GNU GPLv2** para que cualquier usuario o desarrollador pueda inspeccionarlo y compilarlo por sí mismo. *(Nota: Al ser un proyecto comunitario sin un certificado digital comercial de pago, Windows SmartScreen puede mostrar una advertencia de "Editor desconocido" la primera vez que lo ejecutes; esto es completamente normal en software de código abierto).*

---

## Novedades en este Fork (`flood-tuber-mod-es`)

* **🇪🇸 Traducción Completa al Español y Soporte Multi-idioma:** Interfaz y descripciones emergentes traducidas íntegramente al español (`es-ES.ini`), además de actualizaciones en inglés (`en-US.ini`), francés (`fr-FR.ini`), japonés (`ja-JP.ini`), turco (`tr-TR.ini`) y chino (`zh-CN.ini`).
* **💤 Efectos de Movimiento Inactivo (Idle Motion):** Configura efectos visuales independientes (`Rebote`, `Temblor`, `Oscilación` o `Ninguno`) con velocidad (%) y fuerza (px) ajustables mientras el avatar **no está hablando**.
* **🎲 Acciones Inactivas Aleatorias Multi-Ranura (1 a 10):** Abre dinámicamente desde 1 hasta 10 ranuras de acción en reposo. Tras permanecer en silencio durante un intervalo aleatorio configurable (por ejemplo, entre 3 y 5 segundos), el avatar elige al azar una de las ranuras cargadas y la reproduce.
* **🎞️ Soporte para Secuencias de Imágenes Numeradas:** Además de archivos animados (**GIF**, **WebP** y **APNG**), cada ranura de acción permite cargar listas o carpetas de imágenes consecutivas (por ejemplo `anim_01.png`, `anim_02.png`...) con tiempo por fotograma configurable en milisegundos y cálculo automático de duración del ciclo completo.
* **ℹ️ Panel "Acerca de" Integrado:** Acceso directo desde las propiedades del plugin en OBS al repositorio original de `justflood`, a este repositorio y a la página de apoyo del proyecto.

---

## Características

* **🎙️ Reactivo al Audio:** Cambia automáticamente entre los estados Inactivo (Idle) y Hablando (Talking) según el umbral de volumen (dB) y el retardo de liberación configurados para tu micrófono.
* **🖼️ Animación de Habla de 3 Fotogramas + Parpadeo:** Soporta `Talk A`, `Talk B` y `Talk C`, además de variantes con ojos cerrados (`talk_a_blink.png`, etc.) para una sincronización labial natural.
* **📚 Biblioteca de Avatares y Atajos de Teclado:** Guarda, carga y alterna entre hasta **10 ranuras rápidas de avatar** (imágenes + configuración `settings.ini`) con un solo clic o mediante atajos de teclado (Hotkeys) en OBS.
* **👀 Parpadeo Automático (Auto-Blink):** Intervalos aleatorios mínimo/máximo configurables y duración ajustable.
* **🌊 Efectos de Movimiento Independientes (Hablando e Inactivo):**
  * **Temblor (Shake):** Vibración dinámica.
  * **Rebote (Bounce):** Rebote vertical suave.
  * **Oscilación (Oscillating):** Movimiento fluido en onda sinusoidal.
  * **Ninguno (None):** Avatar estático.
* **🎞️ Detección Inteligente de Formatos:** Soporta **PNG**, **APNG**, **WebP**, **GIF**, **JPG**, **BMP**, **TGA** y **Secuencias de Imágenes**, detectando animaciones reales incluso si la extensión del archivo es incorrecta.
* **📐 Normalización de Tamaño y Modo Espejo:** Permite establecer una altura de referencia común para que todos tus avatares mantengan el mismo tamaño en pantalla al cambiar entre ellos, además de voltearlos horizontalmente con una sola casilla.

---

## Instalación

Descarga la última versión (**v1.3.1**) desde la página de **[GitHub Releases](https://github.com/twistedwolfyt00/flood-tuber-mod-es)** de este repositorio.

* **OBS Studio 33.0.0 y superior:** Usa la última versión de **Flood Tuber Mod ES** (`v1.3.1`).
* **OBS Studio 32.x y anteriores:** Compila manualmente desde el código fuente.

### Instalador para Windows (Recomendado)
1. Descarga el instalador `.exe` de `flood-tuber-mod-es` desde Releases.
2. Ejecuta el archivo (si aparece Windows SmartScreen, haz clic en **Más información** -> **Ejecutar de todas formas**).
3. Completa el asistente; instalará el plugin en `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es` y limpiará directorios antiguos.

### Portable para Windows
1. Descarga el archivo `.zip` desde Releases.
2. Extrae la carpeta `flood-tuber-mod-es` dentro de `C:\ProgramData\obs-studio\plugins\`.
3. Elimina carpetas o archivos `.dll` antiguos de `flood-tuber` en `ProgramData` o `Program Files\obs-studio` para evitar conflictos y reinicia OBS.

### Compilación en Linux
1. Instala las herramientas de compilación (`build-essential`, `cmake`, `libobs-dev`, `libwebp-dev`).
2. Compila con CMake (`cmake -B build -S . -DCMAKE_BUILD_TYPE=Release && cmake --build build`).
3. Copia el binario `.so` compilado y la carpeta `data` en `~/.config/obs-studio/plugins/flood-tuber-mod-es/` (o la ruta equivalente de Flatpak) y reinicia OBS.

---

## Uso rápido en OBS

1. Añade una nueva fuente **Flood Tuber Avatar** a tu escena.
2. Elige tu micrófono en **Fuente de audio (Audio Source)** y calibra el **Umbral de activación (dB)**.
3. Selecciona un preset en **Biblioteca de Avatares** y haz clic en **Cargar y aplicar avatar**, o asigna tus sprites manualmente (`idle.png` es obligatorio).
4. Configura tu **Movimiento al hablar**, **Movimiento inactivo**, **Modo espejo** y las **Ranuras de acción inactiva (1–10)**.

---

## Creación de tus Propios Avatares

* **Herramienta Web (Package Builder):** Usa el [Package Builder](https://github.com/Poste2Travail) ([GitHub](https://github.com/Poste2Travail)) de Mardios Lambda para alinear sprites y exportar un `.zip` listo para usar.
* **Configuración Manual:** Abre `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es\data\avatars`, crea una carpeta para tu personaje y coloca tus archivos con nombres exactos: `idle.png` (obligatorio), `talk_a.png`, `talk_b.png`, `talk_c.png`, `blink.png`, `action.png` (hasta `action_10.png` o secuencias numeradas), y los fotogramas opcionales `talk_*_blink.png`. Recarga desde **Biblioteca de Avatares** en OBS.

---

## Apoya el Proyecto (Donaciones)

Este plugin es completamente gratuito y de código abierto. Si estas mejoras te resultan útiles y deseas apoyar su desarrollo continuo:

[![Donar vía StreamElements](https://img.shields.io/badge/StreamElements-Donar-0077FF?style=for-the-badge&logo=streamelements&logoColor=white)](https://streamelements.com/twistedwolfyt00-f4f00/tip)

## Créditos y Licencia

* **Autor Original:** justflood — [Flood Tuber](https://github.com/justflood/flood-tuber)
* **Modificación:** twistedwolfyt00 — [Flood Tuber Mod ES](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

Obra derivada distribuida bajo la licencia **GNU General Public License v2.0 (GPLv2)**. Consulta el archivo `LICENSE` para más detalles.
