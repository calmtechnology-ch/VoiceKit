# IntegratedVoiceDemo — VoiceKit v0.6.5.2

**[English](#english)** | **[Français](#français)**

---

## English

Main official example and integration showcase for **VoiceKit v0.6.5.2**, illustrating full orchestration via `IntegratedVoicePipeline` with a graphical **LVGL 9** touch interface on **M5Stack CoreS3**.

---

### 1. Objective

Demonstrate complete end-to-end integration of the voice chain without duplicating the state machine or orchestration logic in application code:
$$\text{PTT} \longrightarrow \text{STT} \longrightarrow \text{ROUTING} \longrightarrow \text{LOCAL\_TOOL / AI} \longrightarrow \text{TTS} \longrightarrow \text{READY}$$

The example shows how to wire `IntegratedVoicePipeline` together with the secure local tool registry `ToolRegistry`, the French local intent router `VoiceCommandDispatcher`, and the real-time conversational provider (Google Gemini Live or OpenAI Realtime).

---

### 2. Features

- **Modern LVGL 9 interface**: Designed for the M5Stack CoreS3 320 × 240 resolution with a dynamic status badge, auto-wrapping transcription/response areas, and a confirmation modal dialog.
- **Reliable PTT button**: Robust press-and-hold and release handling with immediate visual feedback (synchronized color and label).
- **Priority STOP button**: Instant interruption at any point in the cycle (listening, thinking, or voice playback).
- **Hybrid voice routing**:
  - *Immediate local commands*: Zero network latency execution for registered tools.
  - *Streaming AI conversation*: Automatic redirection to Gemini Live or OpenAI Realtime for general questions.
- **Secure handling of sensitive actions (`SENSITIVE`)**: Touch dialog requesting explicit confirmation before any irreversible execution.
- **Conversational memory (`ReplyMemory`)**: Stores recent responses with native support for local repeat intents (*"Répète"*).
- **Pipeline pause and resume**: Suspends execution of ordinary commands (`PAUSE` / `RESUME`) via voice or serial command. The PARLER button remains usable when audio resources are available to capture resume (`RESUME`) or priority stop (`STOP`) commands, while ordinary commands are not executed during pause.
- **Full serial control**: Injection of simulated transcriptions, PTT control, and live screen rotation.

---

### 3. Hardware Requirements

- **Board**: M5Stack CoreS3 (ESP32-S3FN8, dual-core Xtensa LX7 @ 240 MHz).
- **Memory**: 16 MB SPI Flash, 8 MB OPI PSRAM (required for PCM buffers).
- **Peripherals**: 2.0" capacitive touchscreen LCD (320 × 240 ILI9342C + FT6336U), AW88298 I2S audio amplifier, and ES7210 dual microphone.
- **Power supply**: USB-C cable connected to a port providing at least 1A (5V).

---

### 4. Configuration

1. Copy the example credentials file:
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Edit `include/secrets.h` with your settings:
   ```cpp
   #define WIFI_SSID     "Your_WiFi_SSID"
   #define WIFI_PASSWORD "Your_WiFi_Password"

   // Uncomment only one line depending on the desired provider:
   #define USE_GEMINI      // <-- Google Gemini Live (default)
   // #define USE_OPENAI   // <-- OpenAI Realtime

   // Enter the API key for your selected provider:
   #define GEMINI_KEY    "Your_Google_Gemini_API_Key"
   #define GEMINI_API_KEY GEMINI_KEY
   #define OPENAI_API_KEY "Your_OpenAI_API_Key"
   ```
   *Note: `secrets.example.h` is provided as a template only. If `secrets.h` is missing or placeholder keys are detected, the application boots with an explicit `ERR CONFIG` badge without initiating a network connection.*

---

### 5. Build

Build the example using PlatformIO Core CLI:
```bash
pio run -d examples/IntegratedVoiceDemo
```
The project uses the `partitions_16MB.csv` partition table to allocate sufficient space for the application and LVGL 9.

---

### 6. Upload

1. Connect the M5Stack CoreS3 via USB-C.
2. Upload the compiled binary:
   ```bash
   pio run -d examples/IntegratedVoiceDemo -t upload
   ```
3. Open the serial monitor at 115,200 baud:
   ```bash
   pio device monitor -d examples/IntegratedVoiceDemo -b 115200
   ```

---

### 7. Usage

#### 7.1 Touch Usage

1. Wait for the green **PRÊT** badge to appear in the top bar.
2. **Speak**: Press and hold the blue **Parler (PTT)** button. Speak clearly facing the CoreS3.
3. **Send**: Release the button. The user transcription appears at the top of the screen.
4. **Interrupt**: Press the red **STOP** button at any time to cancel the current turn.
5. **Confirm**: When a sensitive command is triggered, a modal dialog appears. Press **Confirmer** or **Refuser**.

#### 7.2 Serial Console Commands

The serial console accepts the following interactive commands:
- `p`: Start voice listening (PTT ON).
- `r`: Stop voice listening (PTT OFF -> transcription).
- `s`: Priority STOP interruption.
- `k`: Toggle pipeline Pause / Resume state.
- `c`: Approve the pending sensitive confirmation.
- `x`: Reject the pending sensitive confirmation.
- `t <phrase>`: Inject a simulated test phrase (e.g., `t statut`, `t repete`).
- `o <0..3>`: Set LCD screen rotation.

---

### 8. Tests to Perform

| # | Type | Action / Spoken Phrase | Expected Result |
|---|---|---|---|
| 1 | Local Tool (Read-Only) | *"Statut"* or `t statut` | Spoken and textual announcement of battery level and system status. |
| 2 | Local Tool (Read-Only) | *"Mémoire"* or `t memoire` | Announcement of available internal RAM and PSRAM in KB. |
| 3 | Local Tool (Write) | *"Règle la luminosité à 50"* | Actual LCD backlight adjustment and spoken confirmation. |
| 4 | Local Tool (Sensitive) | *"Réinitialise l'écran"* | Confirmation modal dialog appears. No execution until confirmed. |
| 5 | Confirmation Accepted | Press *Confirmer* button or key `c` | Screen cleared, display refreshed, and spoken confirmation. |
| 6 | Local Intent (Memory) | *"Répète"* or `t repete` | Immediate spoken playback of the last generated response. |
| 7 | AI Conversation | *"Pourquoi le ciel est-il bleu ?"* | Routed to AI, full text response, and 24 kHz PCM audio synthesis. |
| 8 | STOP Interruption | Press *STOP* during AI response | Immediate audio cutoff and return to `READY` state. |
| 9 | Pause / Resume | Key `k` (or *"Pause"*), then *"Statut"* or *"Reprends"* | Ordinary commands suspended (*"Statut"* rejected without execution). The PARLER button remains usable when audio resources are available; *"Reprends"* exits pause (RESUME) and STOP retains priority. |

---

### 9. Expected Results

- **State transitions**:
  $$\text{READY} \longrightarrow \text{LISTENING} \longrightarrow \text{TRANSCRIBING} \longrightarrow \begin{cases} \text{LOCAL\_TOOL} \longrightarrow \text{SPEAKING} \\ \text{WAITING\_CONFIRMATION} \\ \text{AI\_PROCESSING} \longrightarrow \text{SPEAKING} \end{cases} \longrightarrow \text{READY}$$
- **Tool execution verification**: No local command is validated until its actual execution returns `ToolResult::success()`.
- **PAUSE / RESUME handling**: While paused, processing of ordinary commands is suspended. The PARLER button remains usable when audio resources are available to receive the resume command (`RESUME`) or priority stop (`STOP`). Ordinary commands are never executed during pause.
- **Memory & responsiveness**: No blocking of the LVGL graphics loop (maintained at ~50 FPS), no memory leaks after dozens of consecutive turns.

---

### 10. Known Limitations

- Requires a stable 2.4 GHz Wi-Fi connection for the streaming conversational mode.
- The CoreS3 built-in microphone requires speaking within 40 cm in a quiet environment for optimal transcription.
- The embedded fonts (`FrenchFonts`) cover the full ISO-8859-1 / UTF-8 French character set but exclude CJK Asian glyphs to keep Flash footprint low.

[Passer en Français ↓](#français)

---

## Français

Exemple officiel principal et vitrine d'intégration de **VoiceKit v0.6.5.2** illustrant l'orchestration complète par `IntegratedVoicePipeline` avec interface tactile graphique **LVGL 9** sur **M5Stack CoreS3**.

---

### 1. Objectif

Démontrer l'intégration complète de la chaîne vocale sans recopier la machine à états ni l'orchestration dans l'application :
$$\text{PTT} \longrightarrow \text{STT} \longrightarrow \text{ROUTING} \longrightarrow \text{LOCAL\_TOOL / AI} \longrightarrow \text{TTS} \longrightarrow \text{READY}$$

L'exemple montre comment brancher `IntegratedVoicePipeline` avec le registre d'outils locaux sécurisés `ToolRegistry`, le routeur d'intentions locales en français `VoiceCommandDispatcher`, et le fournisseur conversationnel temps réel (Google Gemini Live ou OpenAI Realtime).

---

### 2. Fonctionnalités

- **Interface LVGL 9 moderne** : Conçue pour la résolution 320 × 240 du M5Stack CoreS3 avec badge d'état dynamique, zones de transcription/réponse avec retour à la ligne automatique et fenêtre modale de confirmation.
- **Bouton PTT fiable** : Gestion robuste de l'appui maintenu et du relâchement avec retour visuel immédiat (couleur et libellé synchronisés).
- **Bouton STOP prioritaire** : Interruption instantanée à tout moment du cycle (écoute, réflexion ou restitution vocale).
- **Routage vocal hybride** :
  - *Commandes locales immédiates* : Exécution sans latence réseau pour les outils enregistrés.
  - *Conversation IA en streaming* : Redirection automatique vers Gemini Live ou OpenAI Realtime pour les questions générales.
- **Gestion sécurisée des actions sensibles (`SENSITIVE`)** : Boîte de dialogue tactile demandant une confirmation explicite avant toute exécution irréversible.
- **Mémoire conversationnelle (`ReplyMemory`)** : Mémorisation des dernières réponses avec support natif des intentions locales de répétition (*« Répète »*).
- **Pause et reprise du pipeline** : Suspension du traitement des commandes ordinaires (`PAUSE` / `RESUME`) via commande vocale ou série. Le bouton PARLER reste utilisable lorsque les ressources audio sont disponibles pour capter les ordres de reprise (`RESUME`) ou d'arrêt prioritaire (`STOP`), tandis que les commandes ordinaires ne sont pas exécutées pendant la pause.
- **Contrôle série complet** : Injection de transcriptions simulées, pilotage PTT et rotation écran à chaud.

---

### 3. Matériel requis

- **Carte** : M5Stack CoreS3 (ESP32-S3FN8, double cœur Xtensa LX7 à 240 MHz).
- **Mémoire** : 16 Mo Flash SPI, 8 Mo OPI PSRAM (obligatoire pour les tampons PCM).
- **Périphériques** : Écran LCD tactile capacitif 2.0" (320 × 240 ILI9342C + FT6336U), amplificateur audio I2S AW88298 et microphone double ES7210.
- **Alimentation** : Câble USB-C connecté à un port fournissant au moins 1A (5V).

---

### 4. Configuration

1. Copier le fichier d'exemple des identifiants :
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Éditer `include/secrets.h` avec vos paramètres :
   ```cpp
   #define WIFI_SSID     "Votre_SSID_WiFi"
   #define WIFI_PASSWORD "Votre_Mot_De_Passe"

   // Décommenter une seule ligne selon le fournisseur souhaité :
   #define USE_GEMINI      // <-- Google Gemini Live (par défaut)
   // #define USE_OPENAI   // <-- OpenAI Realtime

   // Renseigner la clé de votre fournisseur sélectionné :
   #define GEMINI_KEY    "Votre_Cle_API_Google_Gemini"
   #define GEMINI_API_KEY GEMINI_KEY
   #define OPENAI_API_KEY "Votre_Cle_API_OpenAI"
   ```
   *Note : Le fichier `secrets.example.h` sert uniquement de modèle. Si `secrets.h` est absent ou si des clés d'exemple sont détectées, l'application démarre avec un badge explicite `ERR CONFIG` sans initier de connexion réseau.*

---

### 5. Compilation

Compiler l'exemple via PlatformIO Core CLI :
```bash
pio run -d examples/IntegratedVoiceDemo
```
Le projet utilise le fichier de partition `partitions_16MB.csv` pour allouer l'espace nécessaire à l'application et à LVGL 9.

---

### 6. Téléversement

1. Connecter le M5Stack CoreS3 en USB-C.
2. Téléverser le binaire compilé :
   ```bash
   pio run -d examples/IntegratedVoiceDemo -t upload
   ```
3. Ouvrir le moniteur série à 115 200 baud :
   ```bash
   pio device monitor -d examples/IntegratedVoiceDemo -b 115200
   ```

---

### 7. Mode d'utilisation

#### 7.1 Utilisation tactile

1. Attendre l'apparition du badge vert **PRÊT** dans le bandeau supérieur.
2. **Parler** : Maintenir le bouton bleu **Parler (PTT)** enfoncé. Parler distinctement face au CoreS3.
3. **Envoyer** : Relâcher le bouton. La transcription utilisateur apparaît en haut de l'écran.
4. **Interrompre** : Appuyer à tout moment sur le bouton rouge **STOP** pour annuler le tour en cours.
5. **Confirmer** : Lors d'une commande sensible, une fenêtre modale apparaît. Appuyer sur **Confirmer** ou **Refuser**.

#### 7.2 Commandes console série

La console série accepte les commandes interactives suivantes :
- `p` : Démarrer l'écoute vocale (PTT ON).
- `r` : Arrêter l'écoute vocale (PTT OFF -> transcription).
- `s` : Interruption STOP prioritaire.
- `k` : Basculer l'état Pause / Reprise du pipeline.
- `c` : Valider la confirmation sensible en attente.
- `x` : Refuser la confirmation sensible en attente.
- `t <phrase>` : Injecter une phrase de test simulée (ex: `t statut`, `t repete`).
- `o <0..3>` : Régler la rotation de l'écran LCD.

---

### 8. Tests à effectuer

| # | Type | Action / Phrase prononcée | Résultat attendu |
|---|---|---|---|
| 1 | Outil Local (Read-Only) | *« Statut »* ou `t statut` | Annonce vocale et textuelle du niveau de batterie et de l'état système. |
| 2 | Outil Local (Read-Only) | *« Mémoire »* ou `t memoire` | Annonce de la RAM interne et de la PSRAM disponible en Ko. |
| 3 | Outil Local (Write) | *« Règle la luminosité à 50 »* | Modification effective du rétroéclairage LCD et confirmation vocale. |
| 4 | Outil Local (Sensible) | *« Réinitialise l'écran »* | Apparition de la fenêtre modale de confirmation. Pas d'exécution tant que non confirmé. |
| 5 | Confirmation Acceptée | Appui sur bouton *Confirmer* ou touche `c` | Effacement de l'écran, rafraîchissement graphique, et confirmation vocale. |
| 6 | Intention Locale (Mémoire) | *« Répète »* ou `t repete` | Restitution vocale immédiate de la dernière réponse générée. |
| 7 | Conversation IA | *« Pourquoi le ciel est-il bleu ? »* | Routage vers l'IA, réponse textuelle complète et synthèse audio PCM 24 kHz. |
| 8 | Interruption STOP | Appui sur *STOP* pendant la réponse IA | Coupure audio immédiate et retour à l'état `READY`. |
| 9 | Pause / Reprise | Touche `k` (ou *« Pause »*), puis *« Statut »* ou *« Reprends »* | Suspension des commandes ordinaires (*« Statut »* rejeté sans exécution). Le bouton PARLER reste utilisable lorsque les ressources audio sont disponibles ; *« Reprends »* quitte la pause (RESUME) et STOP reste prioritaire. |

---

### 9. Résultats attendus

- **Transitions d'état** :
  $$\text{READY} \longrightarrow \text{LISTENING} \longrightarrow \text{TRANSCRIBING} \longrightarrow \begin{cases} \text{LOCAL\_TOOL} \longrightarrow \text{SPEAKING} \\ \text{WAITING\_CONFIRMATION} \\ \text{AI\_PROCESSING} \longrightarrow \text{SPEAKING} \end{cases} \longrightarrow \text{READY}$$
- **Vérification d'exécution des outils** : Aucune commande locale n'est validée tant que son exécution effective n'a pas produit de `ToolResult::success()`.
- **Gestion PAUSE / RESUME** : En pause, le traitement des commandes ordinaires est suspendu. Le bouton PARLER reste utilisable lorsque les ressources audio sont disponibles afin de recevoir la commande de reprise (`RESUME`) ou d'arrêt prioritaire (`STOP`). Les commandes ordinaires ne sont jamais exécutées pendant la pause.
- **Mémoire & fluidité** : Aucun blocage de la boucle graphique LVGL (maintien à ~50 FPS), aucune fuite de mémoire après des dizaines de tours consécutifs.

---

### 10. Limitations connues

- Requiert une connexion Wi-Fi stable à 2.4 GHz pour la partie conversationnelle en streaming.
- Le microphone interne du CoreS3 requiert de parler à moins de 40 cm dans un environnement calme pour une transcription optimale.
- Les polices embarquées (`FrenchFonts`) couvrent l'intégralité du jeu de caractères français ISO-8859-1 / UTF-8 mais n'embarquent pas les glyphes asiatiques CJK afin de limiter l'empreinte Flash.
