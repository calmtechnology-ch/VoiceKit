# Third-Party Notices & Licenses — VoiceKit · Notices de Licences & Composants Tiers — VoiceKit

**[English](#english)** | **[Français](#français)**

---

## English

The **VoiceKit** library is distributed under the **[MIT License](LICENSE)** (Copyright (c) 2026 Philippe AD / VoxCore Project).

However, this repository includes certain third-party components governed by their own licenses. **VoiceKit's MIT License does not apply to these third-party components.**

---

### 1. Espressif ESP-SR / WakeNet 9 ("Bonjour ESP" Wake Word)

- **Files concerned in this repository:**
  - `src/esp_sr/lib/esp32s3/libesp_sr_wakenet_s3.a` (precompiled ESP32-S3 static library)
  - `src/esp_sr/srmodels_bonjouresp.c` (`wn9l_fr_bonjouresp_tts3` acoustic model)
  - `src/esp_sr/include/*.h` (ESP-SR interface headers)
- **Author / Owner:** Espressif Systems (Shanghai) Co., Ltd.
- **Official source:** https://github.com/espressif/esp-sr
- **License:** **Espressif ESP-SR** license terms (including Espressif's proprietary binary/model license for precompiled WakeNet libraries and associated models).
- **Key terms to respect:**
  - The precompiled libraries and WakeNet models provided by Espressif are intended for use **exclusively on Espressif hardware chips** (here ESP32-S3 / M5Stack CoreS3).
  - Any redistribution or commercial use must comply with the full terms of the official license published in the `espressif/esp-sr` repository (`LICENSE`).

---

### 2. cJSON (Native Test Suite Only)

- **Files concerned:** `tests/native_mock/cJSON.c`, `tests/native_mock/cJSON.h`
- **Author:** Dave Gamble and cJSON contributors
- **Official source:** https://github.com/DaveGamble/cJSON
- **License:** MIT License

---

### 3. External Dependencies (Not Bundled, Downloaded by PlatformIO)

The following libraries are not redistributed in this repository but are declared as dependencies in `library.json` / `platformio.ini`:
- **M5CoreS3**, **M5Unified**, **M5GFX** (M5Stack) — MIT License.
- **LVGL 9** (used in certain graphical examples and showcases) — MIT License.
- **Arduino-ESP32 / ESP-IDF** (Espressif Systems) — Apache 2.0 / LGPL 2.1 License depending on components.

[Passer en Français ↓](#français)

---

## Français

La bibliothèque **VoiceKit** est distribuée sous **[licence MIT](LICENSE)** (Copyright (c) 2026 Philippe AD / VoxCore Project).

Cependant, le dépôt inclut certains composants tiers régis par leurs propres licences. **La licence MIT de VoiceKit ne s'applique pas à ces composants tiers.**

---

### 1. Espressif ESP-SR / WakeNet 9 (Mot de réveil « Bonjour ESP »)

- **Fichiers concernés dans ce dépôt :**
  - `src/esp_sr/lib/esp32s3/libesp_sr_wakenet_s3.a` (bibliothèque statique précompilée ESP32-S3)
  - `src/esp_sr/srmodels_bonjouresp.c` (modèle acoustique `wn9l_fr_bonjouresp_tts3`)
  - `src/esp_sr/include/*.h` (en-têtes d'interface ESP-SR)
- **Auteur / Propriétaire :** Espressif Systems (Shanghai) Co., Ltd.
- **Source officielle :** https://github.com/espressif/esp-sr
- **Licence :** Conditions de licence **Espressif ESP-SR** (incluant la licence binaire/modèles propriétaire d'Espressif pour les bibliothèques précompilées WakeNet et les modèles associés).
- **Conditions principales à respecter :**
  - Les bibliothèques précompilées et modèles WakeNet fournis par Espressif sont destinés à être utilisés **exclusivement sur les puces matérielles Espressif** (ici ESP32-S3 / M5Stack CoreS3).
  - Toute redistribution ou utilisation commerciale doit respecter les termes complets de la licence officielle publiée dans le dépôt `espressif/esp-sr` (`LICENSE`).

---

### 2. cJSON (Suite de tests natifs uniquement)

- **Fichiers concernés :** `tests/native_mock/cJSON.c`, `tests/native_mock/cJSON.h`
- **Auteur :** Dave Gamble et contributeurs cJSON
- **Source officielle :** https://github.com/DaveGamble/cJSON
- **Licence :** MIT License

---

### 3. Dépendances externes (non embarquées, téléchargées par PlatformIO)

Les bibliothèques suivantes ne sont pas redistribuées dans ce dépôt mais déclarées comme dépendances dans `library.json` / `platformio.ini` :
- **M5CoreS3**, **M5Unified**, **M5GFX** (M5Stack) — Licence MIT.
- **LVGL 9** (utilisée dans certains exemples graphiques et showcases) — Licence MIT.
- **Arduino-ESP32 / ESP-IDF** (Espressif Systems) — Licence Apache 2.0 / LGPL 2.1 selon composants.
