[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - Plugin para OBS

**Flood Tuber Mod ES** es una versión modificada y mejorada del plugin ligero y nativo para OBS Studio **Flood Tuber** (creado originalmente por *justflood*), diseñado para dar vida a tus directos con avatares PNGTuber reactivos al audio. Detecta el nivel de volumen de tu micrófono para animar tu avatar al hablar, parpadear y ejecutar acciones aleatorias mientras estás en silencio, sin configuraciones complejas.

## Novedades de esta modificación (`flood-tuber-mod-es`)

*   **🇪🇸 Soporte completo en Español:** Interfaz y textos totalmente traducidos al español (`es-ES.ini`), además de actualizaciones en inglés, francés, japonés, turco y chino.
*   **💤 Movimiento en Reposo (Idle Motion):** Configura efectos visuales independientes (`Rebote`, `Temblor`, `Oscilación` o `Ninguno`) con velocidad e intensidad ajustables cuando el personaje **no está hablando**.
*   **🎲 Acciones Aleatorias Multi-Cupo (1 a 10):** Abre de 1 hasta 10 cupos dinámicos de animación en reposo. Tras permanecer en silencio durante un intervalo aleatorio configurable (por ejemplo, entre 3 y 5 segundos), el avatar elige al azar uno de los cupos cargados y lo reproduce.
*   **🎞️ Secuencias de Imágenes Numeradas:** Además de archivos animados (**GIF**, **WebP** y **APNG**), cada cupo de acción detecta automáticamente filas de imágenes numeradas consecutivas (por ejemplo `anim_01.png`, `anim_02.png`...) con velocidad por fotograma configurable en milisegundos.

## Características principales

*   **🎙️ Reactivo al Audio:** Cambia automáticamente entre los estados de reposo (Idle) y hablando (Talking) según la entrada de tu micrófono.
*   **🖼️ Animación al hablar de 3 fotogramas:** Soporta `Talk A`, `Talk B` y `Talk C` (y sus variantes con parpadeo) para una sincronización labial más fluida y natural.
*   **📚 Biblioteca de Avatares:** Sistema integrado para cargar, guardar y cambiar entre distintos avatares (imágenes + configuración) con un clic o mediante atajos de teclado (hotkeys).
*   **👀 Parpadeo Automático:** Añade vida a tu avatar con intervalos y duración de parpadeo configurables.
*   **🌊 Efectos de Movimiento (Motion):**
    *   **Temblor (Shake):** El avatar vibra al hablar o en reposo.
    *   **Rebote (Bounce):** El avatar salta arriba y abajo.
    *   **Oscilación (Oscillating):** El avatar se mueve suavemente en onda sinusoidal.
    *   **Ninguno (None):** Imagen estática.
*   **⚡ Velocidad de Boca Ajustable:** Controla qué tan rápido cambia la animación de la boca mediante un deslizador dedicado.
*   **↔️ Modo Espejo (Mirror):** Voltea tu avatar horizontalmente con una sola casilla.
*   **🛠️ Configuración por Avatar:** Cada avatar en la biblioteca guarda su propio archivo `settings.ini` con sus umbrales, velocidades, cupos y tiempos personalizados.

## Instalación

Puedes descargar la última versión compilada desde la sección de lanzamientos de este repositorio:

*   **[GitHub Releases (flood-tuber-mod-es)](https://github.com)**

> **📌 Compatibilidad de versión con OBS Studio:**
> *   **OBS Studio 33.0.0 y superior:** Usa las versiones basadas en **v1.2.0+** (compatible con la nueva API gráfica de OBS 33).

### Opción 1: Instalación manual / Portable (Windows)
1.  Descarga el archivo `.zip` desde Releases.
2.  Extrae la carpeta `flood-tuber` directamente en `C:\ProgramData\obs-studio\plugins\` (de modo que existan `C:\ProgramData\obs-studio\plugins\flood-tuber\bin\64bit\flood-tuber.dll` y `C:\ProgramData\obs-studio\plugins\flood-tuber\data`).
3.  *(Si actualizas desde una versión antigua)* Elimina archivos previos en `C:\Program Files\obs-studio\obs-plugins\64bit\flood-tuber.dll` y `C:\Program Files\obs-studio\data\obs-plugins\flood-tuber` para evitar conflictos.
4.  Reinicia OBS Studio.

### Opción 2: Linux (Compilación e instalación)
1. Instala las dependencias necesarias (ejemplo en Ubuntu/Debian):
   ```bash
   sudo apt install build-essential cmake libobs-dev libwebp-dev
   ```
2. Compila el plugin:
   ```bash
   cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
   cmake --build build -j\$(nproc)
   ```
3. Instálalo en tu carpeta de plugins de OBS:
   * **OBS Nativo / Sistema:**
     ```bash
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.config/obs-studio/plugins/flood-tuber/data/
     ```
   * **OBS Flatpak:**
     ```bash
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data/
     ```
4. Reinicia OBS Studio.

## Uso básico

1.  Añade una nueva fuente **"Avatar Flood Tuber"** (`Flood Tuber Avatar`) a tu escena.
2.  **Selecciona la fuente de audio:** Elige tu micrófono en la lista de propiedades.
3.  **Carga o configura un avatar:**
    *   En **Biblioteca de avatares**, selecciona un avatar y pulsa **"Cargar y aplicar avatar"**.
    *   O selecciona manualmente tus imágenes para Reposo, Hablar, Parpadeo y los cupos de Acción en reposo.
4.  **Personaliza:**
    *   Ajusta el **Umbral de activación** según el volumen de tu voz.
    *   Configura los **Cupos de acción en reposo (1–10)** y los tiempos de espera mínima/máxima en silencio.
    *   Elige efectos de **Movimiento al hablar** y **Movimiento al no hablar** según tu estilo.

## Crear tu propio avatar

### 🛠️ Método fácil: Flood Tuber Package Builder (Herramienta Web)
Para evitar errores al nombrar archivos o problemas de alineación, puedes usar la herramienta web creada por **Mardios Lambda** ([@Poste2Travail](https://github.com)):

👉 **[Abrir Flood Tuber Package Builder](https://github.io)** | [Repositorio en GitHub](https://github.com)

---

### 📁 Configuración manual: Guía estricta de nombres de archivo

> **⚠️ IMPORTANTE: NOMBRES DE ARCHIVO EXACTOS**
> Al guardar o cargar un avatar desde la carpeta de biblioteca, el plugin busca nombres exactos dentro de la subcarpeta del avatar:

1.  Haz clic en **"Abrir carpeta de avatares"** en las propiedades del plugin.
2.  Crea una nueva carpeta con el nombre de tu avatar (ej. `Mi Avatar`).
3.  Coloca tus imágenes dentro con estos nombres exactos:
    *   `idle.png` *(obligatoria)*
    *   `talk_a.png`, `talk_b.png`, `talk_c.png`
    *   `blink.png`
    *   `action.png` *(Cupo 1)* y `action_2.png` hasta `action_10.png` *(Cupos adicionales)*
    *   *(Opcional)* `talk_a_blink.png`, `talk_b_blink.png`, `talk_c_blink.png` para parpadear mientras hablas.
4.  En OBS, pulsa **"Actualizar lista de avatares"**, elige tu carpeta y haz clic en **"Cargar y aplicar avatar"**.

## Créditos y Licencia

*   **Autor original:** [justflood](https://github.com)
*   **Modificación y mejoras (`flood-tuber-mod-es`):** [twistedwolfyt00](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

Este proyecto está licenciado bajo la **GNU General Public License v2.0 (GPLv2)**.
