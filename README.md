[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Plugin (Forked from Flood Tuber by justflood)

**Flood Tuber Mod ES** is a free, modified, and enhanced fork of the native OBS Studio plugin **[Flood Tuber](https://github.com/justflood/flood-tuber)**, originally created by **justflood**.

* **Purpose of this mod:** Add full Spanish localization alongside updated multi-language support and new idle animation mechanics (idle movement while silent and multi-slot random idle actions) while keeping the lightness of the original plugin.
* **Current version:** **v1.3.1** (Built on **Flood Tuber v1.3.0+**, compatible with OBS Studio 33.0.0 and newer, as well as older versions when compiled from source).
* **Support the original project:** If you are looking for the official standard version or want to support the original creator directly, we invite you to visit and star the official **[justflood/flood-tuber](https://github.com/justflood/flood-tuber)** repository.
* **Transparency & Security (100% Open Source):** This plugin is completely free of viruses, trackers, or malicious code. All modified source code is openly published in this repository under the **GNU GPLv2** license so any user or developer can inspect and compile it themselves. *(Note: Since this is a community project without a paid commercial digital certificate, Windows SmartScreen may display an "Unknown Publisher" warning the first time you run it; this is completely normal for open-source software).*

---

## What's New in This Fork (`flood-tuber-mod-es`)

* **🇪🇸 Full Spanish Localization & Multi-Language Support:** Interface and tooltips fully translated into Spanish (`es-ES.ini`), plus updates in English (`en-US.ini`), French (`fr-FR.ini`), Japanese (`ja-JP.ini`), Turkish (`tr-TR.ini`), and Chinese (`zh-CN.ini`).
* **💤 Idle Motion Effects:** Configure independent visual effects (`Bounce`, `Shake`, `Oscillating`, or `None`) with adjustable speed (%) and strength (px) while the avatar is **not talking**.
* **🎲 Multi-Slot Random Idle Actions (1 to 10):** Dynamically open from 1 up to 10 idle action slots. After remaining silent for a configurable random interval (for example, between 3 and 5 seconds), the avatar randomly picks one of the loaded slots and plays it.
* **🎞️ Numbered Image Sequence Support:** In addition to animated files (**GIF**, **WebP**, and **APNG**), each action slot lets you load lists or folders of consecutive images (for example `anim_01.png`, `anim_02.png`...) with configurable frame timing in milliseconds and automatic full-cycle duration calculation.
* **ℹ️ Built-in "About" Panel:** Direct access from the plugin properties in OBS to the original `justflood` repository, this repository, and the project support page.

---

## Features

* **🎙️ Audio Reactive:** Automatically switches between Idle and Talking states based on the volume threshold (dB) and release delay configured for your microphone.
* **🖼️ 3-Frame Talking Animation + Blinking:** Supports `Talk A`, `Talk B`, and `Talk C`, plus dedicated closed-eye variants (`talk_a_blink.png`, etc.) for natural lip-sync.
* **📚 Avatar Library & Hotkeys:** Save, load, and switch across up to **10 quick avatar slots** (images + `settings.ini` configuration) with a single click or via OBS hotkeys.
* **👀 Auto-Blink:** Configurable random min/max intervals and adjustable duration.
* **🌊 Independent Motion Effects (Talking & Idle):**
  * **Shake:** Dynamic vibration.
  * **Bounce:** Smooth vertical bounce.
  * **Oscillating:** Fluid sine-wave movement.
  * **None:** Static avatar.
* **🎞️ Smart Format Detection:** Supports **PNG**, **APNG**, **WebP**, **GIF**, **JPG**, **BMP**, **TGA**, and **Image Sequences**, detecting real animations even if the file extension is misnamed.
* **📐 Size Normalization & Mirror Mode:** Lets you set a common reference height so all your avatars keep the same size on screen when switching between them, plus flip them horizontally with a single checkbox.

---

## Installation

Grab **v1.3.1** from the [Releases page](https://github.com/twistedwolfyt00/flood-tuber-mod-es).

* **OBS 33.0.0+:** Use the prebuilt **v1.3.1** release.
* **OBS 32.x or older:** Compile manually from source.

### Windows Installer (Recommended)
1. Download the `flood-tuber-mod-es` `.exe` setup from Releases.
2. Run it (if SmartScreen appears, select **More Info** -> **Run Anyway**).
3. Complete the setup; it deploys files to `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es` and cleans up legacy directories.

### Windows Portable
1. Download the `.zip` archive from Releases.
2. Extract the `flood-tuber-mod-es` folder into `C:\ProgramData\obs-studio\plugins\`.
3. Delete any old `flood-tuber` folders or `.dll` files in `ProgramData` or `Program Files\obs-studio` to prevent conflicts, then restart OBS.

### Linux Build
1. Install build tools (`build-essential`, `cmake`, `libobs-dev`, `libwebp-dev`).
2. Compile with CMake (`cmake -B build -S . -DCMAKE_BUILD_TYPE=Release && cmake --build build`).
3. Move the compiled `.so` binary and `data` folder into `~/.config/obs-studio/plugins/flood-tuber-mod-es/` (or the Flatpak equivalent), then restart OBS.

---

## Usage in OBS

1. Add a **Flood Tuber Avatar** source to your scene.
2. Pick your microphone under **Audio Source** and tune the **Activation Threshold (dB)**.
3. Select a preset in **Avatar Library** and click **Load & Apply Avatar**, or assign custom sprites manually (`idle.png` is mandatory).
4. Set your **Talking Motion**, **Idle Motion**, **Mirror** toggle, and **Idle Action Slots (1–10)**.

---

## Creating Your Own Avatars

* **Web Package Builder:** Use Mardios Lambda's [Package Builder](https://poste2travail.github.io/flood-tuber-package-builder/) ([GitHub](https://github.com/Poste2Travail)) to align sprites and export a ready-to-use `.zip`.
* **Manual Setup:** Open `C:\ProgramData\obs-studio\plugins\flood-tuber-mod-es\data\avatars`, create a character folder, and place your files using exact names: `idle.png` (required), `talk_a.png`, `talk_b.png`, `talk_c.png`, `blink.png`, `action.png` (up to `action_10.png` or numbered sequences), and optional `talk_*_blink.png` frames. Reload from **Avatar Library** in OBS.

---

## Support the Project (Donations)

This plugin is completely free and open-source. If you find these improvements useful and would like to support ongoing development:

[![Donate via StreamElements](https://img.shields.io/badge/StreamElements-Donate-0077FF?style=for-the-badge&logo=streamelements&logoColor=white)](https://streamelements.com/twistedwolfyt00-f4f00/tip)

## Credits & License

* **Original Author:** justflood — [Flood Tuber](https://github.com/justflood/flood-tuber)
* **Modification:** twistedwolfyt00 — [Flood Tuber Mod ES](https://github.com/twistedwolfyt00/flood-tuber-mod-es)

Derivative work distributed under the **GNU General Public License v2.0 (GPLv2)**. See `LICENSE` for details.
