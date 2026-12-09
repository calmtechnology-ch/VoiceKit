# VoiceSensorStation v0.1.0

**[English](#english)** | **[Français](#français)**

---

## English

**Autonomous voice-enabled environmental station** for **M5Stack CoreS3** and the **M5Stack ENV Pro U169 (Bosch BME688)** sensor, built on the **VoiceKit v0.6.7.1** library.

---

### 1. Overview

**VoiceSensorStation v0.1.0** measures and displays four environmental parameters in real time (temperature, relative humidity, atmospheric pressure, and raw gas resistance), while allowing you to:
- query measurements by voice in natural French;
- ask analytical and explanatory questions to **Google Gemini Live** or **OpenAI Realtime** with real sensor measurements injected;
- continue measuring, displaying, and diagnosing the sensor even **without an Internet connection or AI service**.

The `VoiceKit/src/` library is not modified: the application exclusively uses its public APIs (`VoxCoreVoice`, `VoiceInteractionController`, `VoiceCaptureValidator`, `ToolRegistry`, `VoiceCommandDispatcher`, `VoiceProfileManager`).

---

### 2. Hardware Requirements

- **M5Stack CoreS3** (ESP32-S3, 16 MB Flash, 8 MB PSRAM, 320 × 240 touchscreen, ES7210 microphones, AW88298 speaker, Wi-Fi).
- **M5Stack Unit ENV Pro (SKU: U169)** equipped with the **Bosch BME688** sensor.
- Grove cable (4-pin) to connect to **Port A** on the CoreS3.
- USB-C cable for flashing and serial diagnostics.

---

### 3. Wiring the ENV Pro U169

Connect the **ENV Pro U169** module to **Port A (external I²C, red connector)** on the M5Stack CoreS3:

| Grove Signal | CoreS3 Pin (Port A) | Bus |
|---|---|---|
| **GND** (black) | GND | Ground |
| **5V** (red) | 5V | Power |
| **SDA** (white) | **GPIO 2** | External I²C (`Wire`, 100 kHz) |
| **SCL** (yellow) | **GPIO 1** | External I²C (`Wire`, 100 kHz) |

- Automatically probed I²C address: **`0x77`** (default address of ENV Pro U169), with automatic fallback to **`0x76`**.
- The CoreS3 internal I²C bus (`Wire1`, GPIO 12 / GPIO 11, used by AXP2101, ES7210/AW88298 audio, and touch) is never reinitialized or disturbed.

---

### 4. How Measurements Work

- **Non-blocking acquisition** every **2 seconds** using asynchronous forced mode (`beginReading()` / `endReading()`), with no long `delay()` in the main loop.
- **Physical validation** of each sample (BME688 range bounds and rejection of `NaN`/`Inf` values).
- **Consistent snapshot** (`SensorData`) monotonically timestamped (`timestampMs`): no partially updated data is ever exposed.
- **Explicit states** (`SensorState`): `INITIALIZING`, `READY`, `READING`, `STALE` (> 10 s without a fresh reading), `ERROR`, `DISCONNECTED`.
- **Controlled automatic reconnection** every 3 seconds if the sensor is unplugged and plugged back in.

> **Scientific precision on gas readings**: the BME688's raw gas resistance (expressed in `kOhm`) is an electrical quantity sensitive to the presence of volatile organic compounds. It is **not** presented as a CO₂ concentration, VOC concentration in ppm, or a certified IAQ index. Bosch BSEC is not integrated in v0.1.0.

---

### 5. User Interface Overview (LVGL 9)

**Light-theme** interface optimized for the 320 × 240 screen with accented French fonts (`font_french_12`, `font_french_14`, `font_french_bold_16`) and flicker-free differential updates:

- **Main screen**:
  - Top bar: title `VoiceSensorStation`, status `WiFi OK` / `Hors ligne`, clock `HH:MM` (when NTP is synchronized).
  - 2 × 2 grid: `TEMPÉRATURE (°C)`, `HUMIDITÉ (%)`, `PRESSION (hPa)`, `GAZ (BME688) (kOhm)`.
  - Status bar: sensor status (`Capteur OK`, `Mesure anc.`, `Capteur indisponible`) and voice status (`Assistant READY`, `Écoute...`, `Traitement...`, `Parole...`, `Hors ligne`).
  - Touch actions: `[ PARLER ]` (turns into `[ TERMINER ]` while listening), `[ STOP ]` (priority stop), `[ RÉGLAGES ]` (always accessible, even offline).
- **Settings screen (`Réglages`)**:
  - AI provider selection (`Gemini` / `OpenAI`), language (`fr-FR` by default), compatible voice, local volume control (0–100%), profile save to NVS (excluding API keys), sensor summary, and access to **Diagnostics**.
- **Diagnostics screen**:
  - Sensor state, I²C address, reading age, error counters, AI provider, PTT state, Wi-Fi, Heap/PSRAM memory, and uptime.

---

### 6. Using Voice Commands (2-Click PTT)

1. **1st click on `PARLER`**: opens the microphone (`Écoute...`); the button turns red and reads `TERMINER`.
2. **Speak your request**, then perform the **2nd click on `TERMINER`**:
   - Local speech presence validation (`VoiceCaptureValidator` / VAD). Silence and brief noise are rejected locally without contacting the server.
3. **`STOP` button**: immediately interrupts capture or speech synthesis and returns the system to a consistent state without forced reconnection.

#### Examples of Local Environmental Commands

- « Quelle est la température ? » ("What is the temperature?")
- « Quel est le taux d'humidité ? » ("What is the humidity level?")
- « Quelle est la pression atmosphérique ? » ("What is the atmospheric pressure?")
- « Quelle est la résistance de gaz ? » ("What is the gas resistance?")
- « Donne-moi toutes les mesures. » ("Give me all the readings.")
- « Est-ce que le capteur fonctionne ? » ("Is the sensor working?")
- « De quand datent les dernières mesures ? » ("How old are the latest readings?")

#### Examples of Analytical Questions (OpenAI / Gemini)

- « Comment interpréter l'humidité actuelle ? » ("How should I interpret the current humidity?")
- « Est-ce que l'air est trop sec ? » ("Is the air too dry?")
- « Pourquoi la pression atmosphérique change-t-elle ? » ("Why does atmospheric pressure change?")
- « Explique-moi le fonctionnement du BME688. » ("Explain how the BME688 works.")
- « Est-ce que les conditions de la pièce sont confortables ? » ("Are the room conditions comfortable?")

---

### 7. Difference Between Local Commands and AI Processing

| Aspect | Local Environmental Commands | Analytical / Conversational Questions |
|---|---|---|
| **Speech recognition (STT)** | Via VoiceKit (Gemini Live / OpenAI Realtime) | Via VoiceKit (Gemini Live / OpenAI Realtime) |
| **Decision & execution** | 100% local (`ToolRegistry` + `VoiceCommandDispatcher` on `SensorManager`) | Sent to AI provider (`askAi`) with injected real sensor context |
| **Numerical reliability** | Exact BME688 values formatted locally, zero hallucination | Strict system prompt forbidding fabricated values |
| **Speech synthesis (TTS)** | Verbatim synthesis (`say()`) | Natural spoken reply in French (1 to 2 sentences) |

> **Offline transparency**: no offline STT engine is embedded in v0.1.0. Without Internet access, BME688 acquisition, real-time display, local settings, and diagnostics remain fully operational, while online voice interaction is put on hold.

---

### 8. PlatformIO Installation

From the root of the VoiceKit repository:

```bash
cd showcases/VoiceSensorStation
pio run -e m5stack-cores3
```

To upload to an M5Stack CoreS3 connected via USB-C:

```bash
pio run -e m5stack-cores3 -t upload
pio device monitor -b 115200
```

---

### 9. Wi-Fi and API Key Configuration

1. Copy `include/secrets.example.h` to `include/secrets.h`.
2. Fill in your Wi-Fi credentials and at least one API key (`GEMINI_API_KEY` and/or `OPENAI_API_KEY`).
3. `include/secrets.h` is ignored by `.gitignore` and must **never** be committed to Git.

---

### 10. Diagnostics and Troubleshooting

A readable report is printed every 5 seconds on the serial port (`115200` baud): sensor state, real values, sample age, I²C error counters, voice/PTT state, free memory (Heap/PSRAM), uptime, and measured durations (`Sensor read`, `LVGL update`, `Voice update`).

- **Sensor unavailable (`Capteur indisponible`)**: check the wiring on **Port A (red)** of the CoreS3 and verify that an ENV Pro U169 is attached (address `0x77` or `0x76`).
- **Offline (`Hors ligne`)**: check `WIFI_SSID` / `WIFI_PASSWORD` in `include/secrets.h`.
- **AI error**: check the API key for the active provider in `include/secrets.h`.

---

### 11. Known Limitations of v0.1.0

- No 100% offline speech recognition (STT) or speech synthesis (TTS).
- No Bosch BSEC integration and no IAQ / equivalent CO₂ index calculation.
- Hardware validation on an actual CoreS3 + ENV Pro U169 still to be executed according to `tests/TEST_PLAN.md` (tests VSS-01 to VSS-16).

---

### 12. Hardware Testing Procedure

See the detailed plan in [tests/TEST_PLAN.md](tests/TEST_PLAN.md):
- Run the native unit tests (`tests/test_station_core.cpp`) to verify sensor logic, freshness handling, and local commands.
- Flash the CoreS3 with the ENV Pro U169 connected to Port A and run through all 16 hardware scenarios **VSS-01 to VSS-16**.

[Passer en Français ↓](#français)

---

## Français

**Station environnementale vocale autonome** pour **M5Stack CoreS3** et capteur **M5Stack ENV Pro U169 (Bosch BME688)**, construite sur la bibliothèque **VoiceKit v0.6.7.1**.

---

### 1. Présentation

**VoiceSensorStation v0.1.0** mesure et affiche en temps réel quatre paramètres environnementaux (température, humidité relative, pression atmosphérique et résistance de gaz brute), tout en permettant :
- d'interroger les mesures à la voix en français naturel ;
- de poser des questions analytiques et explicatives à **Google Gemini Live** ou **OpenAI Realtime** avec injection des mesures réelles ;
- de continuer à mesurer, afficher et diagnostiquer le capteur même **sans connexion Internet ni service IA**.

La bibliothèque `VoiceKit/src/` n'est pas modifiée : l'application utilise exclusivement ses API publiques (`VoxCoreVoice`, `VoiceInteractionController`, `VoiceCaptureValidator`, `ToolRegistry`, `VoiceCommandDispatcher`, `VoiceProfileManager`).

---

### 2. Matériel nécessaire

- **M5Stack CoreS3** (ESP32-S3, 16 Mo Flash, 8 Mo PSRAM, écran tactile 320 × 240, microphones ES7210, haut-parleur AW88298, Wi-Fi).
- **M5Stack Unit ENV Pro (SKU : U169)** équipé du capteur **Bosch BME688**.
- Câble Grove (4 broches) pour connexion sur le **Port A** du CoreS3.
- Câble USB-C pour programmation et diagnostics série.

---

### 3. Câblage du ENV Pro U169

Connecter le module **ENV Pro U169** sur le **Port A (I²C externe, connecteur rouge)** du M5Stack CoreS3 :

| Signal Grove | Broche CoreS3 (Port A) | Bus |
|---|---|---|
| **GND** (noir) | GND | Masse |
| **5V** (rouge) | 5V | Alimentation |
| **SDA** (blanc) | **GPIO 2** | I²C externe (`Wire`, 100 kHz) |
| **SCL** (jaune) | **GPIO 1** | I²C externe (`Wire`, 100 kHz) |

- Adresse I²C sondée automatiquement : **`0x77`** (adresse par défaut du ENV Pro U169), avec repli automatique sur **`0x76`**.
- Le bus I²C interne du CoreS3 (`Wire1`, GPIO 12 / GPIO 11, utilisé par AXP2101, audio ES7210/AW88298 et tactile) n'est jamais réinitialisé ni perturbé.

---

### 4. Fonctionnement des mesures

- **Acquisition non bloquante** toutes les **2 secondes** via le mode forcé asynchrone (`beginReading()` / `endReading()`), sans `delay()` long dans la boucle principale.
- **Validation physique** de chaque échantillon (bornes BME688 et rejet des valeurs `NaN`/`Inf`).
- **Instantané cohérent** (`SensorData`) horodaté de manière monotone (`timestampMs`) : aucune donnée partiellement mise à jour n'est exposée.
- **États explicites** (`SensorState`) : `INITIALIZING`, `READY`, `READING`, `STALE` (> 10 s sans mesure fraîche), `ERROR`, `DISCONNECTED`.
- **Reconnexion automatique contrôlée** toutes les 3 secondes si le capteur est débranché puis rebranché.

> **Précision scientifique sur le gaz** : la résistance de gaz brute du BME688 (exprimée en `kOhm`) est une grandeur électrique sensible à la présence de composés organiques volatils. Elle n'est **pas** présentée comme une concentration de CO₂, de COV en ppm ni comme un indice IAQ certifié. Bosch BSEC n'est pas intégré dans la v0.1.0.

---

### 5. Description de l'interface (LVGL 9)

Interface **thème clair** optimisée pour l'écran 320 × 240 avec polices françaises accentuées (`font_french_12`, `font_french_14`, `font_french_bold_16`) et mise à jour différentielle sans clignotement :

- **Écran principal** :
  - Barre supérieure : titre `VoiceSensorStation`, statut `WiFi OK` / `Hors ligne`, horloge `HH:MM` (si NTP synchronisé).
  - Grille 2 × 2 : `TEMPÉRATURE (°C)`, `HUMIDITÉ (%)`, `PRESSION (hPa)`, `GAZ (BME688) (kOhm)`.
  - Barre d'état : état capteur (`Capteur OK`, `Mesure anc.`, `Capteur indisponible`) et état vocal (`Assistant READY`, `Écoute...`, `Traitement...`, `Parole...`, `Hors ligne`).
  - Actions tactiles : `[ PARLER ]` (devient `[ TERMINER ]` pendant l'écoute), `[ STOP ]` (arrêt prioritaire), `[ RÉGLAGES ]` (toujours accessible, même hors ligne).
- **Écran Réglages** :
  - Choix du fournisseur IA (`Gemini` / `OpenAI`), langue (`fr-FR` par défaut), voix compatible, réglage local du volume (0–100 %), sauvegarde du profil en NVS (sans clés API), résumé capteur et accès aux **Diagnostics**.
- **Écran Diagnostics** :
  - État capteur, adresse I²C, âge des mesures, compteurs d'erreurs, fournisseur IA, état PTT, Wi-Fi, mémoire Heap/PSRAM et uptime.

---

### 6. Utilisation des commandes vocales (PTT à 2 clics)

1. **1er clic sur `PARLER`** : ouverture du microphone (`Écoute...`), le bouton passe en rouge `TERMINER`.
2. **Formulez votre demande** puis effectuez le **2e clic sur `TERMINER`** :
   - Validation locale de présence de parole (`VoiceCaptureValidator` / VAD). Les silences et bruits brefs sont rejetés localement sans solliciter le serveur.
3. **Bouton `STOP`** : interrompt immédiatement la capture ou la synthèse vocale et ramène le système à un état cohérent sans reconnexion forcée.

#### Exemples de commandes environnementales locales

- « Quelle est la température ? »
- « Quel est le taux d'humidité ? »
- « Quelle est la pression atmosphérique ? »
- « Quelle est la résistance de gaz ? »
- « Donne-moi toutes les mesures. »
- « Est-ce que le capteur fonctionne ? »
- « De quand datent les dernières mesures ? »

#### Exemples de questions analytiques (OpenAI / Gemini)

- « Comment interpréter l'humidité actuelle ? »
- « Est-ce que l'air est trop sec ? »
- « Pourquoi la pression atmosphérique change-t-elle ? »
- « Explique-moi le fonctionnement du BME688. »
- « Est-ce que les conditions de la pièce sont confortables ? »

---

### 7. Différence entre commandes locales et traitement IA

| Aspect | Commandes environnementales locales | Questions analytiques / conversation |
|---|---|---|
| **Reconnaissance vocale (STT)** | Via VoiceKit (Gemini Live / OpenAI Realtime) | Via VoiceKit (Gemini Live / OpenAI Realtime) |
| **Décision et exécution** | 100 % locale (`ToolRegistry` + `VoiceCommandDispatcher` sur `SensorManager`) | Envoi au fournisseur IA (`askAi`) avec contexte capteur réel injecté |
| **Fiabilité des chiffres** | Valeurs exactes du BME688 formatées localement, zéro hallucination | Prompt système strict interdisant d'inventer des valeurs |
| **Restitution vocale (TTS)** | Synthèse mot à mot (`say()`) | Réponse audio naturelle en français (1 à 2 phrases) |

> **Transparence hors ligne** : aucun moteur STT hors ligne n'est embarqué dans la v0.1.0. Sans Internet, l'acquisition BME688, l'affichage temps réel, les réglages locaux et les diagnostics restent pleinement opérationnels, tandis que l'interaction vocale en ligne est mise en attente.

---

### 8. Installation PlatformIO

Depuis la racine du dépôt VoiceKit :

```bash
cd showcases/VoiceSensorStation
pio run -e m5stack-cores3
```

Pour téléverser sur un M5Stack CoreS3 connecté en USB-C :

```bash
pio run -e m5stack-cores3 -t upload
pio device monitor -b 115200
```

---

### 9. Configuration Wi-Fi et clés API

1. Copier `include/secrets.example.h` vers `include/secrets.h`.
2. Renseigner vos identifiants Wi-Fi et au moins une clé API (`GEMINI_API_KEY` et/ou `OPENAI_API_KEY`).
3. `include/secrets.h` est ignoré par `.gitignore` et ne doit **jamais** être commité dans Git.

---

### 10. Diagnostics et dépannage

Un rapport lisible est émis toutes les 5 secondes sur le port série (`115200` bauds) : état du capteur, valeurs réelles, âge de l'échantillon, compteurs d'erreurs I²C, état vocal/PTT, mémoire libre (Heap/PSRAM), uptime et durées mesurées (`Sensor read`, `LVGL update`, `Voice update`).

- **Capteur indisponible** : vérifier le branchement sur le **Port A (rouge)** du CoreS3 et la présence d'un ENV Pro U169 (adresse `0x77` ou `0x76`).
- **Hors ligne** : vérifier `WIFI_SSID` / `WIFI_PASSWORD` dans `include/secrets.h`.
- **Erreur IA** : vérifier la clé API du fournisseur actif dans `include/secrets.h`.

---

### 11. Limites connues de la v0.1.0

- Pas de reconnaissance vocale (STT) ni de synthèse vocale (TTS) 100 % hors ligne.
- Pas d'intégration Bosch BSEC ni de calcul d'indice IAQ / CO₂ équivalent.
- Validation matérielle sur CoreS3 réel + ENV Pro U169 à exécuter selon `tests/TEST_PLAN.md` (tests VSS-01 à VSS-16).

---

### 12. Procédure de tests matériels

Consulter le plan détaillé dans [tests/TEST_PLAN.md](tests/TEST_PLAN.md) :
- Exécuter les tests unitaires natifs (`tests/test_station_core.cpp`) pour vérifier la logique capteur, fraîcheur et commandes locales.
- Téléverser sur le CoreS3 avec le ENV Pro U169 branché sur le Port A et dérouler les 16 scénarios matériels **VSS-01 à VSS-16**.
