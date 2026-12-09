# MinimalTTS_Arduino — VoiceKit v0.6.5.2

**[English](#english)** | **[Français](#français)**

---

## English

Standalone speech synthesis example for the official **Arduino IDE** on the **M5Stack CoreS3** board.

---

### 1. Objective

Enable users of the official Arduino IDE (v2.x) environment to compile and run a VoiceKit project without using PlatformIO.
It demonstrates engine initialization and standalone speech synthesis via the `MinimalTTS_Arduino.ino` sketch.

---

### 2. Features

- Direct compatibility with Arduino IDE 2.x and the official `esp32` board package (Espressif).
- CoreS3 hardware initialization using the official `M5Unified` and `M5CoreS3` libraries.
- 24 kHz PCM speech synthesis via the simplified `voice.say()` API.
- Automatic playback of the welcome phrase upon connection.
- Touch-triggered speech synthesis when tapping the screen.
- No hardcoded sensitive credentials by default (explicit placeholders).

---

### 3. Hardware Requirements

- **Board**: M5Stack CoreS3.
- **Cable**: Data-capable USB-C to USB-A/C cable.
- **Software environment**: Arduino IDE 2.3+ with Espressif ESP32 board support.

---

### 4. Configuration

#### 4.1 Arduino IDE Settings

In the **Tools** menu of Arduino IDE:
- **Board**: `ESP32S3 Dev Module` or `M5Stack-CoreS3`
- **PSRAM**: `OPI PSRAM` *(Critical: required for audio buffers)*
- **Partition Scheme**: `Huge APP (3MB No OTA)` or `16M Flash (3MB APP/9.9MB FATFS)`
- **Flash Size**: `16MB (128Mb)`
- **Upload Speed**: `460800` or `921600`
- **Core Debug Level**: `None` or `Info`

#### 4.2 Libraries to Install

Via the Arduino IDE *Library Manager*:
1. `M5Unified` (version >= 0.2.23)
2. `M5CoreS3` (version >= 1.0.0)
3. The `VoiceKit` library (place the root folder inside the `libraries/` directory of your Arduino sketchbook).

#### 4.3 Entering Credentials

In `MinimalTTS_Arduino.ino`, replace the constants:
```cpp
static const char* WIFI_SSID     = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
static const char* GEMINI_KEY    = "YOUR_GEMINI_API_KEY";
```

---

### 5. Build

In Arduino IDE:
1. Open `MinimalTTS_Arduino.ino`.
2. Click the **Verify** button (checkmark icon) or press `Ctrl + R`.
3. Verify that compilation finishes without memory errors or missing symbols.

---

### 6. Upload

1. Connect the M5Stack CoreS3 via USB.
2. Select the corresponding COM port in the IDE dropdown menu.
3. Click the **Upload** button (arrow icon) or press `Ctrl + U`.
4. Open the **Serial Monitor** at `115200` baud.

---

### 7. Usage

1. The screen displays connection progress.
2. As soon as the engine is ready, an initial welcome phrase is spoken.
3. Tap the CoreS3 screen to trigger a new spoken announcement.

---

### 8. Tests to Perform

| # | Test | Procedure | Expected Result |
|---|---|---|---|
| 1 | IDE Compilation | Verify the sketch in the IDE | Successful compilation with PSRAM detected. |
| 2 | Connection & Sync | Upload and watch the console | Connection to Wi-Fi access point and SNTP sync succeed. |
| 3 | Initial synthesis | Wait for setup to finish | Audible spoken playback of the welcome phrase. |
| 4 | Touch synthesis | Tap the touchscreen | Spoken playback of the confirmation phrase. |

---

### 9. Expected Results

- No `out of memory` errors (PSRAM must be properly allocated).
- Clean, intelligible sound through the built-in speaker.
- Structured serial log with clear status messages.

---

### 10. Known Limitations

- Arduino IDE does not provide PlatformIO's automatic per-project dependency management.
- Credentials are placed in the main `.ino` file: make sure not to commit this file with your real credentials.
- Compilation is slower in Arduino IDE without PlatformIO's optimized object cache.

[Passer en Français ↓](#français)

---

## Français

Exemple autonome de synthèse vocale pour **l'IDE Arduino** officiel sur carte **M5Stack CoreS3**.

---

### 1. Objectif

Permettre aux utilisateurs de l'environnement officiel Arduino IDE (v2.x) de compiler et d'exécuter un projet VoiceKit sans utiliser PlatformIO.
Il démontre l'initialisation du moteur et la synthèse vocale unitaire via l'esquisse `MinimalTTS_Arduino.ino`.

---

### 2. Fonctionnalités

- Compatibilité directe avec Arduino IDE 2.x et le package de cartes officiel `esp32` (Espressif).
- Initialisation matérielle CoreS3 avec les bibliothèques officielles `M5Unified` et `M5CoreS3`.
- Synthèse vocale PCM 24 kHz via l'API simplifiée `voice.say()`.
- Déclenchement automatique de la phrase de bienvenue à la connexion.
- Déclenchement tactile d'une synthèse par toucher de l'écran.
- Absence d'identifiants sensibles codés en dur par défaut (placeholders explicites).

---

### 3. Matériel requis

- **Carte** : M5Stack CoreS3.
- **Câble** : USB-C vers USB-A/C compatible données.
- **Environnement logiciel** : Arduino IDE 2.3+ avec le support des cartes ESP32 par Espressif.

---

### 4. Configuration

#### 4.1 Configuration de l'IDE Arduino

Dans le menu **Outils** de l'IDE Arduino :
- **Type de carte** : `ESP32S3 Dev Module` ou `M5Stack-CoreS3`
- **PSRAM** : `OPI PSRAM` *(Critique : indispensable pour les tampons audio)*
- **Partition Scheme** : `Huge APP (3MB No OTA)` ou `16M Flash (3MB APP/9.9MB FATFS)`
- **Flash Size** : `16MB (128Mb)`
- **Upload Speed** : `460800` ou `921600`
- **Core Debug Level** : `None` ou `Info`

#### 4.2 Bibliothèques à installer

Via le *Gestionnaire de bibliothèques* de l'IDE Arduino :
1. `M5Unified` (version >= 0.2.23)
2. `M5CoreS3` (version >= 1.0.0)
3. La bibliothèque `VoiceKit` (déposer le dossier racine dans le répertoire `libraries/` de votre sketchbook Arduino).

#### 4.3 Renseignement des identifiants

Dans le fichier `MinimalTTS_Arduino.ino`, remplacer les constantes :
```cpp
static const char* WIFI_SSID     = "VOTRE_SSID_WIFI";
static const char* WIFI_PASSWORD = "VOTRE_MOT_DE_PASSE_WIFI";
static const char* GEMINI_KEY    = "VOTRE_CLE_API_GEMINI";
```

---

### 5. Compilation

Dans Arduino IDE :
1. Ouvrir le fichier `MinimalTTS_Arduino.ino`.
2. Cliquer sur le bouton **Vérifier** (icône coche) ou raccourci `Ctrl + R`.
3. Vérifier que la compilation s'achève sans erreur de mémoire ni symbole manquant.

---

### 6. Téléversement

1. Connecter le M5Stack CoreS3 en USB.
2. Sélectionner le port COM correspondant dans le menu déroulant de l'IDE.
3. Cliquer sur le bouton **Téléverser** (icône flèche) ou raccourci `Ctrl + U`.
4. Ouvrir le **Moniteur série** à `115200` baud.

---

### 7. Mode d'utilisation

1. L'écran affiche l'état d'avancement de la connexion.
2. Dès que le moteur est prêt, une première synthèse vocale est prononcée.
3. Toucher l'écran du CoreS3 pour déclencher une nouvelle annonce vocale.

---

### 8. Tests à effectuer

| # | Test | Procédure | Résultat attendu |
|---|---|---|---|
| 1 | Compilation IDE | Vérifier l'esquisse dans l'IDE | Succès de compilation avec détection de la PSRAM. |
| 2 | Connexion & Sync | Téléverser et observer la console | Connexion au point d'accès Wi-Fi et synchronisation SNTP réussie. |
| 3 | Synthèse initiale | Attendre la fin du setup | Restitution vocale audible de la phrase d'accueil. |
| 4 | Synthèse au toucher | Toucher l'écran tactile | Restitution de la phrase de confirmation. |

---

### 9. Résultats attendus

- Aucune erreur de mémoire `out of memory` (la PSRAM doit être correctement allouée).
- Son propre et intelligible via le haut-parleur intégré.
- Journal série structuré avec logs d'état clairs.

---

### 10. Limitations connues

- L'environnement Arduino IDE ne dispose pas de la gestion automatique des dépendances par projet de PlatformIO.
- Les identifiants sont renseignés dans le fichier principal `.ino` : veillez à ne pas commiter ce fichier avec vos identifiants réels.
- La compilation est plus lente sous Arduino IDE sans le cache d'objets optimisé de PlatformIO.
