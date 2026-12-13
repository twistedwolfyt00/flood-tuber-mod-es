[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Plugin (Forked from Flood Tuber by justflood)

**Flood Tuber Mod ES** is a free, modified, and enhanced fork of the native OBS Studio plugin **[Flood Tuber](https://github.com/justflood/flood-tuber)**, originally created by **justflood**.

* **Purpose of this mod:** Add full Spanish localization alongside updated multi-language support and new idle animation mechanics (idle movement while silent and multi-slot random idle actions) while keeping the lightness of the original plugin.
* **Base version used:** Built on **Flood Tuber v1.3.0+** (compatible with OBS Studio 33.0.0 and newer, as well as older versions when compiled from source).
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
## Quick Usage in OBS

1. Create a new **Flood Tuber Avatar** source in your scene.
2. Select your microphone under **Audio Source** and calibrate the **Activation Threshold (dB)**.
3. Load an avatar from the library or assign your images manually (`idle.png` is required).
4. Configure **Talking Motion**, **Idle Motion**, and **Idle Action Slots (1–10)**.

## Creating Your Own Avatars

* **Web Tool:** Use Mardios Lambda's [Package Builder](https://github.com/justflood/flood-tuber) to assemble your `.zip` without filename errors.
* **Manual Folder:** Create a subfolder inside `avatars/` containing `idle.png`, `talk_a.png` (`_b`, `_c`), `blink.png`, and `action.png` (`action_2.png` through `action_10.png`).

## Support the Project (Donations)

This plugin is completely free and open-source. If you find these improvements useful and would like to support ongoing development:

* **Donate via StreamElements:** https://streamelements.com/twistedwolfyt00-f4f00/tip

## Credits & License

* **Original Author:** justflood — https://github.com/justflood/flood-tuber
* **Modification (`flood-tuber-mod-es`):** twistedwolfyt00 — https://github.com/twistedwolfyt00/flood-tuber-mod-es


Derivative work distributed under the **GNU General Public License v2.0 (GPLv2)**. See `LICENSE` for details.
