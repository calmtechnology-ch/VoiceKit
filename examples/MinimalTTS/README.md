# MinimalTTS — VoiceKit v0.6.5.2

**[English](#english)** | **[Français](#français)**

---

## English

Minimalist standalone high-fidelity 24 kHz PCM speech synthesis (TTS — Text-to-Speech) example on **M5Stack CoreS3**.

---

### 1. Objective

Provide the most direct and readable entry point for testing standalone speech synthesis with VoiceKit and Google Gemini Live.
The code demonstrates network connection, TLS negotiation, VoxCore engine initialization in dedicated FreeRTOS mode (Mode 2 DMA), and smooth speech playback without audio dropouts.

---

### 2. Features

- Simplified M5Stack CoreS3 hardware initialization (I2C, AXP2101 PMIC, AW88298 audio amplifier).
- Standalone Wi-Fi connection management and SNTP system clock synchronization.
- High-fidelity 24 kHz / 16-bit mono PCM audio playback.
- Automatic welcome announcement spoken as soon as the connection is established.
- Touch-triggered playback of a series of test phrases (short, medium, long).
- Support for STOP interruption by tapping the screen during playback.
- Simple graphical display with no LVGL dependency (M5Unified / M5GFX).

---

### 3. Hardware Requirements

- **Board**: M5Stack CoreS3 (ESP32-S3).
- **Memory**: 8 MB OPI PSRAM required for the PCM streaming buffer.
- **Audio**: Built-in CoreS3 speaker.
- **Power supply**: 5V / 1A USB-C.

---

### 4. Configuration

1. Copy the credentials template:
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Fill in your credentials in `include/secrets.h`:
   ```cpp
   #define WIFI_SSID     "Your_WiFi_SSID"
   #define WIFI_PASSWORD "Your_WiFi_Password"
   #define GEMINI_KEY    "Your_Google_Gemini_API_Key"
   ```

---

### 5. Build

Build with PlatformIO:
```bash
pio run -d examples/MinimalTTS
```

---

### 6. Upload

1. Upload to the connected board:
   ```bash
   pio run -d examples/MinimalTTS -t upload
   ```
2. Open the serial console:
   ```bash
   pio device monitor -d examples/MinimalTTS -b 115200
   ```

---

### 7. Usage

1. On power-up, the screen displays `Statut: DEMARRAGE...`.
2. Once connected, the status changes to `Statut: PRET (Touchez l'ecran)` and the welcome phrase is spoken: *"Bonjour, je suis VoiceKit."*.
3. Each tap on the touchscreen triggers playback of the next test phrase in the list.
4. If the screen is tapped while a phrase is being spoken, playback stops immediately via `voice.stop()`.

---

### 8. Tests to Perform

| # | Test | Procedure | Expected Result |
|---|---|---|---|
| 1 | Boot & Connection | Power on the device | Wi-Fi connects, NTP time is acquired, status switches to PRÊT. |
| 2 | Welcome phrase | Wait for the ready state | Clear, audible playback of *"Bonjour, je suis VoiceKit"*. |
| 3 | Short phrase | Tap the screen | Smooth playback of phrase #1 without cutoff. |
| 4 | Long phrase | Tap the screen 3 times to reach test #4 | ~20 s playback without clipping or buffer drift. |
| 5 | STOP interruption | Tap the screen during playback | Immediate audio cutoff, return to PRÊT state. |

---

### 9. Expected Results

- Clear audio playback free of crackling or cutoff on the final syllable.
- Clean state transitions:
  $$\text{UNINITIALIZED} \longrightarrow \text{CONNECTING\_WIFI} \longrightarrow \text{CONNECTING\_SERVICE} \longrightarrow \text{READY} \rightleftarrows \text{SPEAKING}$$
- Stable memory consumption with no heap leaks.

---

### 10. Known Limitations

- Requires a 2.4 GHz Wi-Fi network with Internet access.
- Does not support speech recognition (STT) or bidirectional dialogue (see `MinimalSTT` and `MinimalConversation`).

[Passer en Français ↓](#français)

---

## Français

Exemple minimaliste de synthèse vocale unitaire (TTS — Text-to-Speech) haute fidélité PCM 24 kHz sur **M5Stack CoreS3**.

---

### 1. Objectif

Fournir le point d'entrée le plus direct et lisible pour tester la synthèse vocale autonome avec VoiceKit et Google Gemini Live.
Le code démontre la connexion réseau, la négociation TLS, l'initialisation du moteur VoxCore en mode dédié FreeRTOS (Mode 2 DMA) et l'énonciation de texte fluide sans coupure sonore.

---

### 2. Fonctionnalités

- Initialisation matérielle simplifiée du M5Stack CoreS3 (I2C, PMIC AXP2101, amplificateur audio AW88298).
- Gestion autonome de la connexion Wi-Fi et de la synchronisation de l'horloge système SNTP.
- Restitution audio PCM 24 kHz / 16-bit mono haute fidélité.
- Énonciation d'une annonce automatique d'accueil dès la connexion effective.
- Déclenchement tactile d'une série de phrases de test (courtes, moyennes, longues).
- Support de l'interruption STOP par appui tactile pendant la restitution.
- Affichage graphique simple sans dépendance LVGL (M5Unified / M5GFX).

---

### 3. Matériel requis

- **Carte** : M5Stack CoreS3 (ESP32-S3).
- **Mémoire** : 8 Mo OPI PSRAM requise pour le tampon de streaming PCM.
- **Audio** : Haut-parleur interne CoreS3.
- **Alimentation** : USB-C 5V / 1A.

---

### 4. Configuration

1. Copier le modèle d'identifiants :
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Renseigner vos identifiants dans `include/secrets.h` :
   ```cpp
   #define WIFI_SSID     "Votre_SSID_WiFi"
   #define WIFI_PASSWORD "Votre_Mot_De_Passe"
   #define GEMINI_KEY    "Votre_Cle_API_Google_Gemini"
   ```

---

### 5. Compilation

Compiler avec PlatformIO :
```bash
pio run -d examples/MinimalTTS
```

---

### 6. Téléversement

1. Téléverser sur la carte connectée :
   ```bash
   pio run -d examples/MinimalTTS -t upload
   ```
2. Ouvrir la console série :
   ```bash
   pio device monitor -d examples/MinimalTTS -b 115200
   ```

---

### 7. Mode d'utilisation

1. À la mise sous tension, l'écran indique `Statut: DEMARRAGE...`.
2. Une fois connecté, le statut passe à `Statut: PRET (Touchez l'ecran)` et la phrase d'accueil est prononcée : *« Bonjour, je suis VoiceKit. »*.
3. Chaque appui sur l'écran tactile déclenche l'énonciation de la phrase de test suivante dans la liste.
4. Si l'écran est touché pendant qu'une phrase est prononcée, la restitution est immédiatement stoppée via `voice.stop()`.

---

### 8. Tests à effectuer

| # | Test | Procédure | Résultat attendu |
|---|---|---|---|
| 1 | Démarrage & Connexion | Mettre sous tension | Le Wi-Fi se connecte, l'heure NTP est acquise, le statut passe à PRÊT. |
| 2 | Phrase d'accueil | Attendre le passage à l'état prêt | Restitution audible et claire de *« Bonjour, je suis VoiceKit »*. |
| 3 | Phrase courte | Appuyer sur l'écran | Énonciation fluide sans coupure de la phrase #1. |
| 4 | Phrase longue | Appuyer 3 fois sur l'écran pour atteindre le test #4 | Restitution de ~20 s sans saturation ni décalage de buffer. |
| 5 | Interruption STOP | Toucher l'écran pendant une restitution | Coupure sonore immédiate, retour à l'état PRÊT. |

---

### 9. Résultats attendus

- Restitution audio claire et exempte de craquements ou de coupures sur la dernière syllabe.
- Transition propre des états :
  $$\text{UNINITIALIZED} \longrightarrow \text{CONNECTING\_WIFI} \longrightarrow \text{CONNECTING\_SERVICE} \longrightarrow \text{READY} \rightleftarrows \text{SPEAKING}$$
- Consommation mémoire stable sans fuite de heap.

---

### 10. Limitations connues

- Nécessite un réseau Wi-Fi 2.4 GHz connecté à Internet.
- Ne prend pas en charge la reconnaissance vocale (STT) ni le dialogue bidirectionnel (consulter `MinimalSTT` et `MinimalConversation`).
