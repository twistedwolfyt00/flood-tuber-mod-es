[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Plugin

**Flood Tuber Mod ES** is a modified and enhanced fork of the lightweight native OBS Studio plugin **Flood Tuber** (originally created by *justflood*), bringing your streams to life with reactive PNGTuber avatars. It detects your microphone's audio levels to animate your avatar with talking, blinking, idle motion, and randomized multi-slot idle actions without complex setups.

## What's New in This Fork (`flood-tuber-mod-es`)

*   **🇪🇸 Full Spanish Localization:** Added complete Spanish translation (`es-ES.ini`) alongside updated English, French, Japanese, Turkish, and Chinese locales.
*   **💤 Idle Motion Effects:** Configure dedicated motion effects (`Bounce`, `Shake`, `Oscillating`, or `None`) with adjustable speed and strength while the avatar is **not talking**.
*   **🎲 Multi-Slot Random Idle Actions (1–10):** Dynamically open from 1 up to 10 idle action slots. After remaining silent for a configurable random wait interval (e.g., 3 to 5 seconds), the avatar randomly picks and plays one of the loaded action slots.
*   **🎞️ Numbered Image Sequence Support:** In addition to animated **GIF**, **WebP**, and **APNG** files, action slots automatically detect consecutive numbered image sequences (e.g. `anim_01.png`, `anim_02.png`...) with configurable frame timing in milliseconds.

## Features

*   **🎙️ Audio Reactive:** Automatically switches between Idle and Talking states based on your microphone input.
*   **🖼️ 3-Frame Talking Animation:** Supports `Talk A`, `Talk B`, and `Talk C` frames (plus blinking variants) for smoother and more natural talking animations.
*   **📚 Avatar Library:** Built-in library system to easily load, save, and switch between different avatar presets (images + settings) with a single click or hotkeys.
*   **👀 Auto-Blink:** Adds life to your avatar with configurable automatic blinking intervals.
*   **🌊 Motion Effects (Talking & Idle):**
    *   **Shake:** Avatar vibrates/shakes.
    *   **Bounce:** Avatar bounces up and down.
    *   **Oscillating:** Avatar moves smoothly like a sine wave.
    *   **None:** Static image.
*   **🎞️ Advanced Animations:** Full support for **APNG**, **WebP**, **GIF**, and **Numbered Image Sequences**.
    *   **Smart Detection:** Automatically detects animations even if file extensions are incorrect (e.g. APNG saved as `.png`).
*   **⚡ Talking Animation Speed:** Control how fast your avatar's mouth moves (frames/sec) with a dedicated slider.
*   **↔️ Mirror Mode:** Flip your avatar horizontally with a single checkbox.
*   **🛠️ Custom Settings per Avatar:** Each avatar in the library can have its own `settings.ini` to define specific sensitivities, speeds, action slots, and timings.

## Installation

You can download the latest release from this repository:

*   **[GitHub Releases (flood-tuber-mod-es)](https://github.com)**

> **📌 OBS Studio Version Compatibility:**
> *   **OBS Studio 33.0.0 and newer:** Use builds based on **v1.2.0+**.

### Option 1: Portable / Manual (Windows)
1.  Download the release `.zip` archive.
2.  Extract the `flood-tuber` folder directly into `C:\ProgramData\obs-studio\plugins\` (so that `C:\ProgramData\obs-studio\plugins\flood-tuber\bin\64bit\flood-tuber.dll` and `C:\ProgramData\obs-studio\plugins\flood-tuber\data` exist).
3.  *(If upgrading manually from an older version)* Delete any legacy `C:\Program Files\obs-studio\obs-plugins\64bit\flood-tuber.dll` and `C:\Program Files\obs-studio\data\obs-plugins\flood-tuber` folder so OBS does not load an outdated version.
4.  Restart OBS Studio.

### Option 2: Linux (Build & Install)
1. Install dependencies (Ubuntu/Debian example):
   ```bash
   sudo apt install build-essential cmake libobs-dev libwebp-dev
   ```
2. Build the plugin:
   ```bash
   cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
   cmake --build build -j\$(nproc)
   ```
3. Install to your OBS plugin directory:
   * **Native / System OBS:**
     ```bash
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.config/obs-studio/plugins/flood-tuber/data/
     ```
   * **Flatpak OBS:**
     ```bash
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit
     mkdir -p ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data
     cp build/flood-tuber.so ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/bin/64bit/
     cp -r data/* ~/.var/app/com.obsproject.Studio/config/obs-studio/plugins/flood-tuber/data/
     ```
4. Restart OBS Studio.

## Usage

1.  Add a new **"Flood Tuber Avatar"** source to your scene.
2.  **Select Audio Source:** Choose your microphone from the properties list.
3.  **Load an Avatar:**
    *   Under "Avatar Library", select a preset (e.g., "Flood Tuber Avatar") and click **"Load & Apply Avatar"**.
    *   Or manually select your own images for Idle, Talk, Blink, and Idle Action slots.
4.  **Customize:**
    *   Adjust **Threshold** to match your voice level.
    *   Set **Idle Action Slots (1–10)** and Min/Max silence wait intervals.
    *   Choose **Talking Motion** and **Idle Motion** effects.

## Creating Your Own Avatar

### 🛠️ Easy Way: Flood Tuber Package Builder (Web Tool)
To avoid manual folder creation, strict file-naming mistakes, or alignment issues, community contributor **Mardios Lambda** ([@Poste2Travail](https://github.com)) built a lightweight, client-side web tool:

👉 **[Launch Flood Tuber Package Builder](https://github.io)** | [GitHub Repository](https://github.com)

---

### 📁 Manual Setup: Strict File Naming Guide

> **⚠️ IMPORTANT: STRICT FILE NAMING**
> When saving or loading presets from the library folder, the plugin strictly looks for exact filenames inside the avatar folder:

1.  Click **"Open Avatars Folder"** in the properties.
2.  Create a new folder with your avatar's name (e.g., `My Cool Avatar`).
3.  Place your images inside and name them exactly like this:
    *   `idle.png` *(required)*
    *   `talk_a.png`, `talk_b.png`, `talk_c.png`
    *   `blink.png`
    *   `action.png` *(Slot 1)* and `action_2.png` through `action_10.png` *(extra slots)*
    *   *(Optional)* `talk_a_blink.png`, `talk_b_blink.png`, `talk_c_blink.png` for blinking while talking.
4.  In OBS, click **"Refresh Avatar List"**, select your new folder, and click **"Load & Apply Avatar"**.

## Credits & License

*   **Original Author:** [justflood](https://github.com)
*   **Modified Fork (`flood-tuber-mod-es`):** [twistedwolfyt00](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

This project is licensed under the GNU General Public License v2.0 (GPLv2).
