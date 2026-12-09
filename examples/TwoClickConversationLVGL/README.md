# TwoClickConversationLVGL — VoiceKit v0.6.7.1

**[English](#english)** | **[Français](#français)**

---

## English

Reference example demonstrating reusable two-click voice interaction (toggle PTT), local speech validation via holistic VAD, and priority STOP handling with **LVGL 9** on **M5Stack CoreS3**.

---

### 1. Objective

Provide a standalone reference example for stabilized conversational voice interaction (v0.6.7.1) using the reusable `VoiceInteractionController` and `VoiceCaptureValidator` components with an **LVGL 9** touch graphical interface, filtering out silent or spurious captures before any network request is sent.

---

### 2. Features

1. **Two-click Push-to-Talk paradigm (PARLER / TERMINER — Talk / Finish):**
   - **1st click:** Starts microphone capture (`startListening()`).
   - **2nd click:** Ends listening and evaluates the audio stream locally (`VoiceCaptureValidator`).
   - **If speech is confirmed:** Calls `stopListening()` to trigger AI processing and voice synthesis.
   - **If silence or brief noise:** Calls `cancelListening()` to immediately mute the microphone **without sending any network frame**, saving bandwidth and tokens.
2. **Hardware debounce filtering (120 ms):**
   - Protects against micro-bounces from the CoreS3 capacitive touchscreen.
3. **Priority STOP command:**
   - Dedicated STOP button accessible at any time.
   - Tapping the action button during audio playback or processing instantly cuts off the AW88298 speaker and realigns the session.
4. **Non-blocking monitoring (built-in watchdogs):**
   - Microphone capture timeout (15 s) with automatic VAD evaluation.
   - Server response timeout (15 s).
   - Automatic recovery after an error.
5. **Architectural independence:**
   - `VoiceInteractionController` and `VoiceCaptureValidator` are completely independent of LVGL and can be driven by a touch button, a physical M5 button, or a serial command.

---

### 3. Hardware Requirements

- **Board:** M5Stack CoreS3 (dual-core ESP32-S3 LX7 @ 240 MHz, 16 MB Flash, 8 MB PSRAM).
- **Audio:** ES7210 codec (16 kHz PCM microphone) and AW88298 (24 kHz I2S speaker).
- **Display:** ILI9342C (320 × 240) with FT6336U capacitive touchscreen.
- **Power:** USB-C cable supplying 5V / 1A.

---

### 4. Configuration

1. Copy the credentials template:
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Edit `include/secrets.h` with your credentials:
   ```cpp
   #pragma once

   #define WIFI_SSID     "YOUR_WIFI_SSID"
   #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

   // OpenAI Realtime key
   #define OPENAI_API_KEY "sk-proj-..."

   // Gemini Live key (if USE_GEMINI is enabled)
   #define GEMINI_API_KEY "AIzaSy..."
   ```
3. To switch to Gemini Live, edit `include/app_config.h`:
   ```cpp
   #define USE_OPENAI 0
   #define USE_GEMINI 1
   ```

---

### 5. Build

Build with PlatformIO:
```bash
pio run -d examples/TwoClickConversationLVGL
```

---

### 6. Upload

1. Upload to the connected board:
   ```bash
   pio run -d examples/TwoClickConversationLVGL -t upload
   ```
2. Open the serial monitor:
   ```bash
   pio device monitor -d examples/TwoClickConversationLVGL -b 115200
   ```

---

### 7. Usage

1. On power-up, the header displays Wi-Fi and WebSocket status.
2. Once the status shows **PRÊT** (Ready), tap the green **PARLER** (Talk) button.
3. The button turns amber **TERMINER** (Finish) and the status shows **ÉCOUTE EN COURS** (Listening).
4. Speak clearly into the CoreS3 microphone.
5. Tap **TERMINER** to finish capturing.
6. The validator evaluates the recording:
   - If speech is detected, status changes to **SYNTHÈSE EN COURS** (Synthesizing) followed by the assistant's spoken response.
   - If silence or a brief tap is detected, it is immediately rejected with status **SILENCE REJETÉ** (Silence rejected).
7. Tapping the red **STOP** button at any time immediately interrupts the current action.

---

### 8. Tests to Perform

| # | Test | Procedure | Expected Result |
|---|---|---|---|
| MAT-01 | Normal conversation | Tap PARLER, speak for 2–3 s, tap TERMINER | Speech validated, smooth voice response from the assistant. |
| MAT-02 | Rejected silence | Tap PARLER, remain silent, tap TERMINER | Rejected as SILENCE, microphone muted locally, 0 AI requests. |
| MAT-03 | Rejected brief noise | Tap PARLER, tap the table once, tap TERMINER | Rejected as BRIEF_NOISE, microphone muted, return to PRÊT. |
| MAT-04 | Accidental double tap | Tap twice very quickly (< 120 ms) | Hardware debounce active, listening continues. |
| MAT-05 | STOP during response | Tap STOP while the assistant is speaking | Instant audio cutoff, return to PRÊT. |
| MAT-06 | STOP during listening | Tap STOP while listening on the microphone | Immediate microphone cutoff, local cancellation. |
| MAT-07 | Rapid button taps | Tap the touch button frantically | No inconsistency or crash, stable state transitions. |
| MAT-08 | Microphone timeout | Tap PARLER, speak without tapping TERMINER for > 15 s | Automatic stop at 15 s, VAD evaluation, and transmission. |

---

### 9. Expected Results

- **8/8 PASS** on real CoreS3 hardware tests.
- Smooth LVGL 9 display without tearing (> 30 FPS).
- Zero AI frames sent on silence or spurious taps.
- Continuous memory stability with no heap leaks.

---

### 10. Known Limitations

- In extremely noisy environments (> 85 dB continuous RMS), the adaptive noise floor may take a few seconds of ambient audio to settle.
- LVGL 9 requires a board with active PSRAM (CoreS3 recommended).

[Passer en Français ↓](#français)

---

## Français

Exemple de référence démontrant l'interaction vocale réutilisable à deux clics (PTT à bascule), la validation locale de parole par VAD holistique et la commande STOP prioritaire avec **LVGL 9** sur **M5Stack CoreS3**.

---

### 1. Objectif

Fournir un exemple autonome de référence pour l'interaction vocale conversationnelle stabilisée (v0.6.7.1) utilisant les composants réutilisables `VoiceInteractionController` et `VoiceCaptureValidator`, avec interface graphique tactile **LVGL 9**, en éliminant les captures silencieuses ou parasites avant toute requête réseau.

---

### 2. Fonctionnalités

1. **Paradigme Push-to-Talk à deux clics (PARLER / TERMINER) :**
   - **1er clic :** Démarre l'acquisition microphone (`startListening()`).
   - **2ème clic :** Clôture l'écoute, évalue localement le flux audio (`VoiceCaptureValidator`).
   - **Si parole confirmée :** Invoque `stopListening()` pour déclencher la synthèse et la réponse IA.
   - **Si silence ou bruit bref :** Invoque `cancelListening()` pour couper le micro immédiatement **sans générer de trame réseau**, économisant bande passante et tokens.
2. **Filtrage anti-rebond matériel (120 ms) :**
   - Immunise contre les micro-rebonds de la dalle tactile capacitive du CoreS3.
3. **Commande STOP prioritaire :**
   - Bouton STOP dédié accessible à tout moment.
   - Un clic sur le bouton d'action pendant la lecture audio ou le traitement coupe instantanément le haut-parleur AW88298 et réaligne la session.
4. **Surveillance non bloquante (Watchdogs intégrés) :**
   - Timeout de capture micro (15 s) avec décision VAD automatique.
   - Timeout d'attente de réponse serveur (15 s).
   - Reprise automatique après anomalie.
5. **Indépendance architecturale :**
   - `VoiceInteractionController` et `VoiceCaptureValidator` sont totalement indépendants de LVGL et peuvent être pilotés par un bouton tactile, un bouton physique M5 ou une commande série.

---

### 3. Matériel requis

- **Carte :** M5Stack CoreS3 (ESP32-S3 dual-core LX7 @ 240 MHz, 16 Mo Flash, 8 Mo PSRAM).
- **Audio :** Codec ES7210 (Microphone PCM 16 kHz) et AW88298 (Haut-parleur I2S 24 kHz).
- **Écran :** ILI9342C (320 × 240) avec dalle tactile capacitive FT6336U.
- **Alimentation :** Câble USB-C fournissant 5V / 1A.

---

### 4. Configuration

1. Copier le modèle d'identifiants :
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Éditer `include/secrets.h` avec vos identifiants :
   ```cpp
   #pragma once

   #define WIFI_SSID     "VOTRE_WIFI_SSID"
   #define WIFI_PASSWORD "VOTRE_WIFI_PASSWORD"

   // Clé OpenAI Realtime
   #define OPENAI_API_KEY "sk-proj-..."

   // Clé Gemini Live (si USE_GEMINI est activé)
   #define GEMINI_API_KEY "AIzaSy..."
   ```
3. Pour basculer vers Gemini Live, modifiez `include/app_config.h` :
   ```cpp
   #define USE_OPENAI 0
   #define USE_GEMINI 1
   ```

---

### 5. Compilation

Compiler avec PlatformIO :
```bash
pio run -d examples/TwoClickConversationLVGL
```

---

### 6. Téléversement

1. Téléverser sur la carte connectée :
   ```bash
   pio run -d examples/TwoClickConversationLVGL -t upload
   ```
2. Ouvrir le moniteur série :
   ```bash
   pio device monitor -d examples/TwoClickConversationLVGL -b 115200
   ```

---

### 7. Mode d'utilisation

1. À la mise sous tension, l'en-tête affiche l'état Wi-Fi et WebSocket.
2. Dès que l'état indique **PRÊT**, toucher le bouton vert **PARLER**.
3. Le bouton devient ambre **TERMINER** et le statut indique **ÉCOUTE EN COURS**.
4. Parler clairement dans le microphone du CoreS3.
5. Toucher le bouton **TERMINER** pour clore la capture.
6. Le validateur évalue l'enregistrement :
   - Si parole détectée, statut **SYNTHÈSE EN COURS** puis élocution de l'assistant.
   - Si silence ou tapotement bref, rejet immédiat avec statut **SILENCE REJETÉ**.
7. Toucher le bouton rouge **STOP** à tout moment interrompt immédiatement l'action.

---

### 8. Tests à effectuer

| # | Test | Procédure | Résultat attendu |
|---|---|---|---|
| MAT-01 | Conversation normale | Cliquer PARLER, parler 2-3 s, cliquer TERMINER | Parole validée, réponse vocale fluide de l'assistant. |
| MAT-02 | Silence rejeté | Cliquer PARLER, rester silencieux, cliquer TERMINER | Rejet SILENCE, micro coupé localement, 0 requête IA. |
| MAT-03 | Bruit bref rejeté | Cliquer PARLER, tapoter 1 fois la table, cliquer TERMINER | Rejet BRIEF_NOISE, micro coupé, retour à PRÊT. |
| MAT-04 | Double clic accidentel | Cliquer deux fois très rapidement (< 120 ms) | Filtrage anti-rebond matériel actif, écoute maintenue. |
| MAT-05 | STOP pendant réponse | Toucher STOP pendant que l'assistant parle | Coupure audio instantanée, retour à PRÊT. |
| MAT-06 | STOP pendant écoute | Toucher STOP pendant l'écoute micro | Coupure micro immédiate, annulation locale. |
| MAT-07 | Rafale de clics | Toucher frénétiquement le bouton tactile | Aucune incohérence ni plantage, transitions stables. |
| MAT-08 | Timeout microphone | Cliquer PARLER, parler sans cliquer TERMINER pendant > 15 s | Clôture automatique à 15 s, évaluation VAD et transmission. |

---

### 9. Résultats attendus

- **8/8 PASS** sur les tests matériels CoreS3 réels.
- Affichage LVGL 9 fluide sans déchirement (> 30 FPS).
- Zéro trame IA envoyée sur silence ou tapotement parasite.
- Stabilité mémoire continue sans fuite de heap.

---

### 10. Limitations connues

- En environnement sonore extrêmement bruyant (> 85 dB RMS continu), le plancher adaptatif peut nécessiter quelques secondes d'ambiance pour se caler.
- L'utilisation de LVGL 9 requiert un modèle de carte avec PSRAM active (CoreS3 recommandé).
