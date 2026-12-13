[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - Plugin para OBS (Basado en Flood Tuber de justflood)

**Flood Tuber Mod ES** es una bifurcación (*fork*) gratuita, modificada y ampliada del plugin nativo para OBS Studio **[Flood Tuber](https://github.com/justflood/flood-tuber)**, creado originalmente por **justflood**.

* **Propósito de este mod:** Añadir traducción completa al español y nuevas mecánicas de animación en reposo (movimiento cuando no hablas y acciones aleatorias multi-cupo) manteniendo la ligereza del plugin original.
* **Versión base utilizada:** Desarrollado sobre **Flood Tuber v1.3.0+** (compatible con OBS Studio 33.0.0 y superiores, así como versiones anteriores mediante compilación).
* **Apoyo al proyecto original:** Si buscas la versión estándar oficial o quieres apoyar directamente al creador original, te invitamos a visitar y dar estrella al repositorio oficial de **[justflood/flood-tuber](https://github.com/justflood/flood-tuber)**.
* **Transparencia y seguridad (Código 100 % abierto):** Este plugin es completamente libre de virus, rastreadores o código malicioso. Todo el código fuente modificado está publicado abiertamente en este repositorio bajo la licencia **GNU GPLv2** para que cualquier usuario o desarrollador pueda revisarlo y compilarlo por sí mismo. *(Nota: Al ser un proyecto comunitario sin certificado digital comercial de pago, Windows SmartScreen puede mostrar un aviso de "Editor desconocido" la primera vez que lo ejecutes; es totalmente normal en software open-source).*

---

## Novedades agregadas en esta modificación (`flood-tuber-mod-es`)

* **🇪🇸 Localización completa al Español y Multi-idioma:** Interfaz y tooltips totalmente traducidos al español (`es-ES.ini`), además de actualizaciones en inglés (`en-US.ini`), francés (`fr-FR.ini`), japonés (`ja-JP.ini`), turco (`tr-TR.ini`) y chino (`zh-CN.ini`).
* **💤 Movimiento en Reposo (Idle Motion):** Configura efectos visuales independientes (`Rebote`, `Temblor`, `Oscilación` o `Ninguno`) con velocidad (%) e intensidad (px) ajustables mientras el avatar **no está hablando**.
* **🎲 Acciones Aleatorias Multi-Cupo (1 a 10):** Abre dinámicamente de 1 hasta 10 cupos de animación en reposo. Tras permanecer en silencio durante un intervalo aleatorio configurable (por ejemplo, entre 3 y 5 segundos), el avatar elige al azar uno de los cupos cargados y lo reproduce.
* **🎞️ Soporte para Secuencias de Imágenes Numeradas:** Además de archivos animados (**GIF**, **WebP** y **APNG**), cada cupo de acción permite cargar listas o carpetas de imágenes consecutivas (por ejemplo `anim_01.png`, `anim_02.png`...) con tiempo por fotograma configurable en milisegundos y cálculo automático de duración del ciclo.
* **ℹ️ Panel "Acerca de" integrado:** Acceso directo desde las propiedades del plugin en OBS al repositorio original de `justflood`, a este repositorio y a la página de apoyo del proyecto.

---

## Características principales

* **🎙️ Reactivo al Audio:** Cambia automáticamente entre los estados de reposo (*Idle*) y hablando (*Talking*) según el umbral de volumen (dB) y el retardo de cierre configurados para tu micrófono.
* **🖼️ Animación al hablar de 3 fotogramas + Parpadeo:** Soporta `Talk A`, `Talk B` y `Talk C`, además de variantes específicas con ojos cerrados (`talk_a_blink.png`, etc.) para una sincronización labial natural.
* **📚 Biblioteca de Avatares y Atajos (Hotkeys):** Guarda, carga y alterna entre hasta **10 ranuras rápidas de avatares** (imágenes + configuración `settings.ini`) con un clic o mediante atajos de teclado de OBS.
* **👀 Parpadeo Automático:** Intervalos mínimos/máximos aleatorios y duración ajustable.
* **🌊 Efectos de Movimiento independientes (Hablando y en Reposo):**
  * **Temblor (Shake):** Vibración dinámica.
  * **Rebote (Bounce):** Salto vertical suave.
  * **Oscilación (Oscillating):** Movimiento fluido en onda sinusoidal.
  * **Ninguno (None):** Avatar estático.
* **🎞️ Detección inteligente de formatos:** Soporta **PNG**, **APNG**, **WebP**, **GIF**, **JPG**, **BMP**, **TGA** y **Secuencias de imágenes**, detectando animaciones reales incluso si la extensión del archivo está mal nombrada.
* **📐 Normalización de tamaño y Modo Espejo:** Permite fijar una altura de referencia común para que todos tus avatares mantengan el mismo tamaño en pantalla al cambiar entre ellos, además de voltearlos horizontalmente con una casilla.
## Uso rápido en OBS
1. Crea una fuente **Avatar Flood Tuber** en tu escena.
2. Elige tu micrófono en **Fuente de audio** y calibra el **Umbral de activación (dB)**.
3. Carga un avatar desde la biblioteca o asigna tus imágenes manualmente (`idle.png` es obligatoria).
4. Configura los efectos de **Movimiento al hablar**, **Movimiento al no hablar** y los **Cupos de acción en reposo (1–10)**.

## Crear tus propios avatares
* **Herramienta Web:** Usa el [Package Builder](https://github.com/justflood/flood-tuber) de Mardios Lambda para armar el `.zip` sin errores de nombres.
* **Carpeta manual:** Crea una subcarpeta en `avatars/` con `idle.png`, `talk_a.png` (`_b`, `_c`), `blink.png` y `action.png` (`action_2.png` a `action_10.png`).

## Apoyar el proyecto (Donaciones)
Este plugin es gratuito y de código abierto. Si las mejoras te resultan útiles y deseas apoyar su desarrollo:
* **Donaciones en StreamElements:** https://streamelements.com/twistedwolfyt00-f4f00/tip

## Créditos y Licencia
* **Autor original:** justflood — https://github.com/justflood/flood-tuber
* **Modificación (`flood-tuber-mod-es`):** twistedwolfyt00 — https://github.com/twistedwolfyt00/flood-tuber-mod-es

Obra derivada distribuida bajo la licencia **GNU General Public License v2.0 (GPLv2)**. Consulta `LICENSE` para más detalles.
