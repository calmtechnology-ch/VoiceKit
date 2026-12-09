# WakeWordConversation — VoiceKit v0.6.5.2

**[English](#english)** | **[Français](#français)**

---

## English

Official full hands-free voice dialogue example: offline acoustic wake-up via "**Bonjour ESP**" followed by multi-turn conversation with **Gemini Live** or **OpenAI Realtime** on **M5Stack CoreS3**.

---

### 1. Objective

Demonstrate and validate the complete hands-free lifecycle on a microcontroller:
$$\text{WAKE\_ARMED} \overset{\text{"Bonjour ESP"}}{\longrightarrow} \text{DETECTED} \longrightarrow \text{CONNECTING} \longrightarrow \text{LISTENING} \rightleftarrows \text{SPEAKING} \longrightarrow \text{RETURNING\_TO\_WAKE} \longrightarrow \text{WAKE\_ARMED}$$
This example guarantees exclusive arbitration of the ES7210 hardware microphone between the local WakeNet engine and the bidirectional cloud session, with no capture conflicts or memory leaks.

---

### 2. Features

- **Real acoustic activation ("Bonjour ESP")**: Ultra-fast local offline detection powered by the ESP-SR WakeNet model.
- **Seamless microphone handoff**: Controlled release of the microphone by WakeNet before handing it over to the conversational stream.
- **Multi-provider support**: Compatible with Google Gemini Live (default) and OpenAI Realtime.
- **Natural multi-turn dialogue**: Once woken up, the assistant handles back-to-back questions and answers without requiring you to repeat the wake word.
- **Smart automatic session close**: Ends the session after 30 s of inactivity, a closing voice command (*"Au revoir"*), or the touch STOP button.
- **Automatic return to WakeNet**: Silent re-arming of the local wake-word detector when the cloud session closes.
- **Dynamic M5GFX display**: 320 × 240 visual interface with a real-time RMS audio meter and color-coded status banners.

---

### 3. Hardware Requirements

- **Board**: M5Stack CoreS3 (ESP32-S3).
- **Memory**: 8 MB OPI PSRAM required.
- **Audio**: Dual ES7210 microphones and AW88298 speaker.
- **Power**: USB-C 5V / 1A.

---

### 4. Configuration

1. Copy the secrets file:
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Edit `include/secrets.h` with your credentials:
   ```cpp
   #define WIFI_SSID     "Your_WiFi_SSID"
   #define WIFI_PASSWORD "Your_Password"
   #define GEMINI_KEY    "Your_Google_Gemini_API_Key"
   // or #define OPENAI_API_KEY "Your_OpenAI_API_Key"
   ```

---

### 5. Build

Build with PlatformIO:
```bash
pio run -d examples/WakeWordConversation
```

---

### 6. Upload

1. Upload the firmware:
   ```bash
   pio run -d examples/WakeWordConversation -t upload
   ```
2. Open the serial console:
   ```bash
   pio device monitor -d examples/WakeWordConversation -b 115200
   ```

---

### 7. Usage

1. The screen shows a green banner: `EN ATTENTE — « Bonjour ESP »` (Waiting — "Bonjour ESP"). The microphone listens locally without consuming any network bandwidth.
2. Clearly say: **"Bonjour ESP"**.
3. The banner turns bright orange (`BONJOUR ESP DÉTECTÉ`), then cyan (`CONNEXION...`), then light green (`PRÊT — PARLEZ`).
4. Ask your question (e.g., *"Quel temps fait-il aujourd'hui ?"*).
5. The assistant responds vocally (sky-blue banner `RÉPONSE VOCALE`).
6. Follow up immediately with another question without repeating "Bonjour ESP".
7. To end the conversation: say *"Au revoir"*, wait 30 seconds in silence, or tap the STOP button on screen.
8. The system briefly displays `RETOUR EN ÉCOUTE` (Returning to listening) and returns to local standby for "Bonjour ESP".

---

### 8. Tests to Perform

| # | Test | Procedure | Expected Result |
|---|---|---|---|
| 1 | Acoustic wake-up | Say *"Bonjour ESP"* | Detection confirmed, cloud connection initiated immediately. |
| 2 | Multi-turn voice exchange | Ask 2 questions in a row | Smooth exchanges, complete spoken answers without cutoffs. |
| 3 | Keyword termination | Clearly say *"Au revoir"* | Cloud session closes, returns to "Bonjour ESP" listening. |
| 4 | Timeout termination | Leave 30 s of silence after a response | Session closes automatically, WakeNet re-arms. |
| 5 | Manual STOP | Tap STOP during a response | Immediate cutoff, disconnection, and local re-arming. |

---

### 9. Expected Results

- No hardware conflicts on the microphone (arbitration without double I2S initialization).
- Complete absence of duplicate WebSocket sessions.
- Consistent, stable automatic re-arming across dozens of consecutive cycles.

---

### 10. Known Limitations

- The initial network connection transition (TLS handshake) typically takes between 800 ms and 1.8 s depending on Wi-Fi conditions.
- The wake word "Bonjour ESP" must be pronounced clearly with natural articulation.

[Passer en Français ↓](#français)

---

## Français

Exemple officiel de dialogue vocal mains libres complet : réveil acoustique hors ligne par « **Bonjour ESP** » puis conversation multi-tours avec **Gemini Live** ou **OpenAI Realtime** sur **M5Stack CoreS3**.

---

### 1. Objectif

Démontrer et valider l'intégralité du cycle de vie mains libres sur microcontrôleur :
$$\text{WAKE\_ARMED} \overset{\text{« Bonjour ESP »}}{\longrightarrow} \text{DETECTED} \longrightarrow \text{CONNECTING} \longrightarrow \text{LISTENING} \rightleftarrows \text{SPEAKING} \longrightarrow \text{RETURNING\_TO\_WAKE} \longrightarrow \text{WAKE\_ARMED}$$
Cet exemple garantit l'arbitrage exclusif du microphone matériel ES7210 entre le moteur local WakeNet et la session cloud bidirectionnelle, sans conflit d'acquisition ni fuite mémoire.

---

### 2. Fonctionnalités

- **Activation acoustique réelle « Bonjour ESP »** : Détection locale hors ligne ultra-rapide par modèle WakeNet ESP-SR.
- **Passation sans coupure du microphone** : Libération contrôlée du microphone par WakeNet avant son assignation au flux conversationnel.
- **Support multi-fournisseurs** : Compatible Google Gemini Live (par défaut) et OpenAI Realtime.
- **Dialogue multi-tours naturel** : Une fois réveillé, l'assistant enchaîne les questions et réponses sans avoir à répéter le mot de réveil.
- **Clôture automatique intelligente** : Fin de session après 30 s d'inactivité, commande vocale finale (*« Au revoir »*) ou bouton tactile STOP.
- **Retour automatique à WakeNet** : Réarmement silencieux du détecteur local à la clôture de la session cloud.
- **Affichage M5GFX dynamique** : Rendu visuel 320 × 240 avec vumètre audio RMS temps réel et code couleur par état.

---

### 3. Matériel requis

- **Carte** : M5Stack CoreS3 (ESP32-S3).
- **Mémoire** : 8 Mo OPI PSRAM requise.
- **Audio** : Microphone double ES7210 et haut-parleur AW88298.
- **Alimentation** : USB-C 5V / 1A.

---

### 4. Configuration

1. Copier le fichier des secrets :
   ```bash
   cp include/secrets.example.h include/secrets.h
   ```
2. Éditer `include/secrets.h` avec vos identifiants :
   ```cpp
   #define WIFI_SSID     "Votre_SSID_WiFi"
   #define WIFI_PASSWORD "Votre_Mot_De_Passe"
   #define GEMINI_KEY    "Votre_Cle_API_Google_Gemini"
   // ou #define OPENAI_API_KEY "Votre_Cle_API_OpenAI"
   ```

---

### 5. Compilation

Compiler avec PlatformIO :
```bash
pio run -d examples/WakeWordConversation
```

---

### 6. Téléversement

1. Téléverser le programme :
   ```bash
   pio run -d examples/WakeWordConversation -t upload
   ```
2. Ouvrir la console série :
   ```bash
   pio device monitor -d examples/WakeWordConversation -b 115200
   ```

---

### 7. Mode d'utilisation

1. L'écran affiche un bandeau vert : `EN ATTENTE — « Bonjour ESP »`. Le microphone écoute localement sans consommer de bande passante réseau.
2. Dire à voix intelligible : **« Bonjour ESP »**.
3. Le bandeau passe en orange vif (`BONJOUR ESP DÉTECTÉ`), puis en cyan (`CONNEXION...`), puis en vert clair (`PRÊT — PARLEZ`).
4. Poser votre question (ex: *« Quel temps fait-il aujourd'hui ? »*).
5. L'assistant répond vocalement (bandeau bleu ciel `RÉPONSE VOCALE`).
6. Enchaîner immédiatement avec une autre question sans répéter « Bonjour ESP ».
7. Pour clore la conversation : dire *« Au revoir »*, attendre 30 secondes de silence ou toucher le bouton STOP sur l'écran.
8. Le système affiche brièvement `RETOUR EN ÉCOUTE` puis revient en veille locale sur « Bonjour ESP ».

---

### 8. Tests à effectuer

| # | Test | Procédure | Résultat attendu |
|---|---|---|---|
| 1 | Réveil acoustique | Dire *« Bonjour ESP »* | Détection confirmée, connexion cloud initiée immédiatement. |
| 2 | Échange vocal multi-tours | Poser 2 questions à la suite | Échanges fluides, réponses orales complètes sans coupure. |
| 3 | Fin par mot-clé | Dire distinctement *« Au revoir »* | Clôture de la session cloud, retour à l'écoute « Bonjour ESP ». |
| 4 | Fin par timeout | Laisser 30 s de silence après une réponse | Fermeture automatique de la session, réarmement de WakeNet. |
| 5 | Arrêt manuel STOP | Toucher STOP pendant la réponse | Coupure immédiate, déconnexion et réarmement local. |

---

### 9. Résultats attendus

- Aucun conflit matériel sur le microphone (arbitrage sans double initialisation I2S).
- Absence totale de double session WebSocket.
- Réarmement automatique systématique et stable sur des dizaines de cycles successifs.

---

### 10. Limitations connues

- La transition de connexion réseau initiale (TLS handshake) prend généralement entre 800 ms et 1,8 s selon le Wi-Fi.
- Le mot de réveil « Bonjour ESP » doit être prononcé clairement avec une articulation naturelle.
