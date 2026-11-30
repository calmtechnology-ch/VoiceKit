# Rapport d'Audit Firmware — VoiceKit & Exemples

## Synthèse opérationnelle (< 1 minute)

- **Évaluation globale** : La bibliothèque **VoiceKit (`v0.6.7.2`)** présente une architecture modulaire riche, une bonne hygiène des logs série (aucun secret imprimé) et aucun secret en clair dans les fichiers suivis à `HEAD`. Toutefois, l'audit statique identifie **4 anomalies `CRITICAL` confirmées** (secrets encore présents dans l'historique Git, 2 certificats racine corrompus dans `OpenAIRoots.h`, condition de concurrence / use-after-free dans `EspWebSocketTransport`, et risque de dépassement de tampon pile par underflow `size_t` dans `LiveAudioStreamer`) ainsi que **3 anomalies `HIGH` confirmées** (dont `M5.Display.setRotation(1)` sur 6 exemples CoreS3 au lieu de `0`, et exécution de callbacks utilisateur/rollback directement depuis `websocket_task`).
- **Décompte des constats par sévérité** :
  - `CONFIRMED` : `CRITICAL: 4 | HIGH: 3 | MEDIUM: 6 | LOW: 2`
  - `POTENTIAL` : `CRITICAL: 0 | HIGH: 1 | MEDIUM: 2 | LOW: 1`
  - `NOT VERIFIED` : `4` | `RECOMMENDATION` : `3`
- **Top 3 des corrections prioritaires** :
  1. **Sécurité & TLS (`AUD-001`, `AUD-002`)** : Purger l'historique Git des commits exposant des secrets (`aae5465`, `6a0a32c`, `f3ee433`, `3d8610e`) après révocation des clés, et remplacer les 2 certificats PEM DigiCert corrompus dans `src/core/OpenAIRoots.h:L52-L99`.
  2. **Stabilité mémoire & FreeRTOS (`AUD-003`, `AUD-004`, `AUD-006`)** : Sécuriser la destruction de `_client`/`_rxAccum` sous mutex dans `EspWebSocketTransport`, protéger `recCount` contre l'underflow dans `LiveAudioStreamer::micTaskLoop()`, et dispatcher systématiquement les callbacks/rollbacks sur `loopTask`.
  3. **Affichage CoreS3 dans les exemples (`AUD-005`)** : Corriger `M5.Display.setRotation(1)` en `setRotation(0)` (orientation paysage native `320x240` sur CoreS3) dans les 6 exemples affectés.
- **Risques nécessitant une mesure matérielle** : `AUD-016` (marge de pile `uxTaskGetStackHighWaterMark()` sur `live_tx_task` / `live_mic_task` / `websocket_task`, pic SRAM interne et fragmentation tas sur sessions longues), `AUD-017` (latence de blocage `feedPcm` / `LiveAudioStreamer::stop()`), `AUD-002` (validation réelle du handshake TLS OpenAI après correction des certificats DigiCert).
- **Prochaine action recommandée** : Corriger en priorité `AUD-002`, `AUD-003`, `AUD-004` et `AUD-005`, exécuter la purge Git `AUD-001` avant toute ouverture publique, puis autoriser une campagne de compilation PlatformIO (`pio run`) suivie d'une validation matérielle ciblée sur CoreS3.

---

## 1. Métadonnées d'audit & Traçabilité

| Champ | Valeur |
| :--- | :--- |
| Projet | `VoiceKit` (bibliothèque `src/` + 13 exemples dans `examples/`) |
| Version déclarée | `0.6.7.2` (`library.json`, `library.properties`, `src/core/VoiceHubConfig.h`, `CHANGELOG.md`) |
| Version du Skill | `cores3-firmware-audit v0.1.0.1` |
| Date de génération | `2026-11-30` |
| Commit Git analysé | `b5fc511` (branche `main`, 2 commits au-delà du merge PR #1 `16646c7`) |
| État de l'arbre de travail | `CLEAN` (aucune modification Git suivie ; 18 fichiers locaux ignorés `secrets.h`/`wifi_config.h` et dossiers `.pio/` présents sur disque) |
| Matériel cible | `m5stack-cores3` (ESP32-S3, dalle ILI9342C/E `320x240` paysage natif à rotation `0`, micro ES7210, haut-parleur AW88298) |
| Mode d'audit | `Statique en lecture seule (aucun fichier source ou de configuration modifié)` |
| Framework / Chaîne d'outils | `Arduino` (`framework-arduinoespressif32@3.20017.241212+sha.dcc1105b`) / `PlatformIO` (`espressif32@6.9.0`, C++17) + 1 sketch Arduino IDE |
| Dépendances locales / Config non versionnée | Tous les 12 exemples PlatformIO utilisent `symlink://../..` vers VoiceKit ; dépendances `m5stack/M5CoreS3@1.0.0`, `m5stack/M5Unified@0.2.23`, `lvgl/lvgl@9.2.2` ou `^9.2.2`, binaire précompilé `src/esp_sr/lib/esp32s3/libesp_sr_wakenet_s3.a` ; 10 fichiers locaux non suivis `examples/*/include/secrets.h` (et 8 autres dans `showcases/`, `tests/`, `archive/`) |
| Vérification de compilation | `BUILD NOT EXECUTED` (compilation `pio run` non autorisée explicitement par l'utilisateur) |
| Mesures mémoire | `NOT MEASURED` (audit statique uniquement ; aucun journal de compilation ou métrique runtime fourni) |
| Validité d'un rapport antérieur | `N/A (premier rapport reports/FIRMWARE_AUDIT.md)` |

> **Note de traçabilité** : Le SHA Git `b5fc511` ne suffit pas à lui seul à garantir la reproductibilité complète, car des fichiers locaux non versionnés (`examples/*/include/secrets.h`) et la dépendance locale `symlink://../..` influencent directement la compilation et le comportement à l'exécution.

---

## 2. Périmètre et fichiers examinés

### Sous-systèmes actifs détectés
- Initialisation matérielle (`M5Unified`, `M5CoreS3`, `HardwareManager`, bus I2S partagé micro/haut-parleur)
- Affichage & UI (`M5GFX`, `LVGL 9.2.2`, polices françaises personnalisées, écran tactile capacitif)
- Pipeline audio (capture microphone DMA `LiveAudioStreamer`, lecture PCM 24 kHz `LiveAudioPlayer`, `AudioResampler`, détection de mot de réveil hors ligne `WakeNet` / `esp_sr`)
- Réseau & Cloud (`WiFiManager`, `EspWebSocketTransport` TLS/WSS sur ESP-IDF, `OpenAIRealtimeClient`, `GeminiLiveClient`, certificats racine `OpenAIRoots.h` & `GoogleRoots.h`)
- Concurrence FreeRTOS (`live_mic_task`, `live_tx_task`, `live_audio_task`, `websocket_task`, tâche worker Wi-Fi, `loopTask`)
- Persistance (`Preferences`/NVS via `VoiceProfileManager` et `WiFiManager`)
- Interaction & outils locaux (`VoiceInteractionController`, `VoiceCaptureValidator`, `IntegratedVoicePipeline`, `ToolRegistry`)
- Secrets & configuration externe (`secrets.example.h`, clés API OpenAI/Gemini, identifiants Wi-Fi)

### Sous-systèmes non applicables
- Carte SD (`SD` / `SD_MMC`) : `Not applicable`
- MQTT / BLE / ESP-NOW : `Not applicable`
- OTA (partitions `no_ota.csv` / `partitions_16MB.csv` sans client OTA applicatif) : `Not applicable`

### Fichiers examinés (97 fichiers)
- **Racine & CI / Sécurité / Métadonnées** : `.gitignore`, `.github/workflows/ci.yml`, `CHANGELOG.md`, `extra_script.py`, `library.json`, `library.properties`, `no_ota.csv`, `README.md`, `SECURITY.md`, `test_out.txt` (L1-L30), `docs/release/v0.6.7.2/SECURITY_AUDIT.md`, `examples/README.md`, `tests/test_v066_universal_voice_profiles_suites.h` (L470-L485).
- **Bibliothèque `src/` (38 fichiers)** : `src/VoiceKit.h`, `src/VoiceKit.cpp`, `src/VoxCoreVoice.h`, `src/VoxCoreVoice.cpp`, `src/VoiceProfileManager.h`, `src/VoiceProfileManager.cpp`, `src/hal/HardwareManager.h`, `src/hal/M5AudioInput.h`, `src/hal/M5AudioInput.cpp`, `src/hal/M5AudioOutput.h`, `src/hal/M5AudioOutput.cpp`, `src/core/WiFiManager.h`, `src/core/WiFiManager.cpp`, `src/core/EspWebSocketTransport.h`, `src/core/OpenAIRealtimeClient.h`, `src/core/OpenAIRealtimeClient.cpp`, `src/core/GeminiLiveClient.h`, `src/core/GeminiLiveClient.cpp`, `src/core/LiveAudioPlayer.h`, `src/core/LiveAudioPlayer.cpp`, `src/core/LiveAudioStreamer.h`, `src/core/LiveAudioStreamer.cpp`, `src/core/LiveSessionController.h`, `src/core/LiveSessionController.cpp`, `src/core/interaction/VoiceInteractionController.h`, `src/core/interaction/VoiceInteractionController.cpp`, `src/core/interaction/VoiceCaptureValidator.h`, `src/core/interaction/VoiceCaptureValidator.cpp`, `src/core/WakeWordManager.h`, `src/core/WakeWordManager.cpp`, `src/core/WakeWordAudioBridge.cpp`, `src/core/WakeWordConversationController.cpp`, `src/core/WakeNetEngine.h`, `src/core/pipeline/IntegratedVoicePipeline.cpp`, `src/core/tools/ToolRegistry.cpp`, `src/core/VoiceHubConfig.h`, `src/core/GoogleRoots.h`, `src/core/OpenAIRoots.h`.
- **Exemples `examples/` (46 fichiers couvrant les 13 exemples)** :
  - `GettingStarted` (`platformio.ini`, `partitions_16MB.csv`, `.gitignore`, `include/AppConfig.h`, `include/lv_conf.h`, `include/secrets.example.h`, `src/AppUI.h`, `src/AppUI.cpp`, `src/main.cpp`)
  - `IntegratedVoiceDemo` (`platformio.ini`, `include/lv_conf.h`, `include/secrets.example.h`, `src/main.cpp`)
  - `LocalToolRegistryDemo` (`platformio.ini`, `src/main.cpp`)
  - `MinimalConversation` (`platformio.ini`, `include/secrets.example.h`, `src/main.cpp`)
  - `MinimalSTT` (`platformio.ini`, `include/secrets.example.h`, `src/main.cpp`)
  - `MinimalTTS` (`platformio.ini`, `no_ota.csv`, `include/secrets.example.h`, `src/main.cpp`)
  - `MinimalTTS_Arduino` (`MinimalTTS_Arduino.ino`)
  - `OpenAIConversationLVGL` (`platformio.ini`, `include/AppConfig.h`, `include/lv_conf.h`, `include/secrets.example.h`, `src/Diagnostics.cpp`, `src/PTTController.cpp`, `src/VoiceOrb.cpp`, `src/VoiceUI.cpp`, `src/main.cpp`)
  - `TwoClickConversationLVGL` (`platformio.ini`, `include/app_config.h`, `include/lv_conf.h`, `include/secrets.example.h`, `src/main.cpp`)
  - `VoiceDiagnostics` (`platformio.ini`, `include/secrets.example.h`, `src/main.cpp`)
  - `VoiceSettingsDemo` (`platformio.ini`, `include/lv_conf.h`, `include/secrets.example.h`, `src/main.cpp`)
  - `WakeWordConversation` (`platformio.ini`, `include/secrets.example.h`, `src/main.cpp`)
  - `WakeWordFoundation` (`platformio.ini`, `src/main.cpp`)
  *(Aucun fichier local `secrets.h` n'a été lu afin de préserver la confidentialité des identifiants locaux.)*

---

## 3. Anomalies confirmées (`CONFIRMED`)

### AUD-001 — Secrets historiques toujours présents dans l'historique Git
- **Classification** : `CONFIRMED`
- **Sévérité** : `CRITICAL`
- **Fichier & Lignes** : Historique Git (commits `aae5465`, `6a0a32c`, `f3ee433`, `3d8610e`) ; documenté dans `docs/release/v0.6.7.2/SECURITY_AUDIT.md`
- **Description** : Bien qu'aucun secret réel ne subsiste dans les fichiers suivis au commit `HEAD` (`b5fc511`), la vérification directe par `git cat-file -t` confirme que les 4 commits historiques identifiés dans `SECURITY_AUDIT.md` comme contenant des clés API (Gemini / OpenAI) et identifiants Wi-Fi (`REDACTED`) sont toujours présents dans l'objet-store Git du dépôt.
- **Conséquences potentielles** : Toute publication ou clonage du dépôt en l'état exposerait ces anciens identifiants dans l'historique Git (sans que leur validité actuelle ne soit présumée sans vérification externe).
- **Preuve** : `git cat-file -t aae5465 6a0a32c f3ee433 3d8610e` retourne `commit` pour les 4 références ; valeur des secrets `REDACTED`.
- **Correction proposée** : Révoquer/renouveler les identifiants concernés, puis exécuter la procédure `git-filter-repo` décrite dans `docs/release/v0.6.7.2/SECURITY_AUDIT.md` sur toutes les branches, tags et remotes avant toute diffusion.

### AUD-002 — Deux certificats racine PEM corrompus dans `OpenAIRoots.h`
- **Classification** : `CONFIRMED`
- **Sévérité** : `CRITICAL`
- **Fichier & Lignes** : `src/core/OpenAIRoots.h:L52-L99`
- **Description** : Dans le bundle `OPENAI_ROOTS`, deux des cinq certificats racine présentent un encodage Base64 invalide et des octets corrompus :
  - Certificat #3 (`DigiCert Global Root G2`, `L54-L75`) : longueur Base64 de 1221 caractères (`1221 % 4 == 1`, impossible en Base64 valide).
  - Certificat #4 (`DigiCert Global Root CA`, `L79-L99`) : longueur Base64 de 1170 caractères (`1170 % 4 == 2`) avec texte littéral corrompu `"Internal51GNOiYY..."` à la ligne 95.
  *(À titre de comparaison, les 5 certificats de `src/core/GoogleRoots.h` et les 3 autres certificats de `OpenAIRoots.h` sont bien formés en Base64/DER.)*
- **Conséquences potentielles** : `mbedtls_x509_crt_parse()` échoue sur ces deux entrées lors de l'initialisation TLS de `esp_websocket_client`, rendant les deux racines DigiCert inutilisables voire empêchant l'établissement de connexions WSS vers OpenAI si la chaîne serveur dépend de DigiCert ou si ESP-IDF rejette le bundle complet.
- **Preuve** :
  ```text
  src/core/OpenAIRoots.h:L94-L96
  CzJBTrwizSzCcCSwmksICEBYBgPlKkovEptK6MrElFJhCris4SFiN0dq4GuswaVb
  Internal51GNOiYYLYvgdfKEu3SpMBsbzc9hGl4VOt44eQjMrQxzVI65WZiPPpei
  BeLh3CVWHPoSeqqENzn644bflK886U1UH179KIwCwgAjNAZaQQUWMoP0PEmAakIY
  ```
- **Correction proposée** : Remplacer les blocs PEM de `DigiCert Global Root G2` et `DigiCert Global Root CA` par les certificats officiels vérifiés (ex. via `openssl x509 -noout -text` / Mozilla NSS) et ajouter un test unitaire/CI validant le décodage PEM de tous les certificats de `OpenAIRoots.h` et `GoogleRoots.h`.

### AUD-003 — Use-After-Free et conditions de concurrence dans `EspWebSocketTransport`
- **Classification** : `CONFIRMED`
- **Sévérité** : `CRITICAL`
- **Fichier & Lignes** : `src/core/EspWebSocketTransport.h:L100-L146`, `L167-L180`, `L291-L308`
- **Description** :
  1. `send()` vérifie `isConnected()` hors mutex puis appelle `esp_websocket_client_send_text(_client, ...)` sous `_sendMutex` (`L168-L178`), mais `disconnect()` (`L100-L112`) et `pollDisconnect()` (`L131-L146`) appellent `esp_websocket_client_stop(_client); esp_websocket_client_destroy(_client); _client = nullptr;` **sans prendre `_sendMutex`**.
  2. `requestDisconnect()` (`L118`) exécute `std::string().swap(_rxAccum);` depuis `loopTask` alors que `eventHandler()` (`L298-L305`) lit et concatène `_rxAccum` depuis `websocket_task` sans aucune synchronisation.
- **Conséquences potentielles** : Corruption mémoire, déréférencement de pointeur nul ou use-after-free (`LoadProhibited` / crash Guru Meditation) lors d'une déconnexion ou d'un `STOP` pendant une émission audio active (`live_tx_task`) ou une réception fragmentée (`websocket_task`).
- **Preuve** :
  ```cpp
  // src/core/EspWebSocketTransport.h:L137-L139 (sans _sendMutex)
  esp_websocket_client_stop(_client);
  esp_websocket_client_destroy(_client);
  _client = nullptr;
  ```
- **Correction proposée** : Protéger le cycle de vie de `_client` (`disconnect`, `pollDisconnect`, `send`) par `_sendMutex` (en revérifiant `_client && !_disconnectPending` après prise du mutex dans `send()`), et réserver la manipulation/libération de `_rxAccum` au seul thread `websocket_task` (ou après `esp_websocket_client_stop()`).

### AUD-004 — Risque de dépassement de tampon pile par underflow `size_t` dans `LiveAudioStreamer::micTaskLoop()`
- **Classification** : `CONFIRMED`
- **Sévérité** : `CRITICAL`
- **Fichier & Lignes** : `src/core/LiveAudioStreamer.cpp:L386-L398`, `L451-L467`
- **Description** : La variable locale `size_t recCount` est initialisée à 2, décrémentée inconditionnellement à chaque itération (`recCount--` à `L398`), mais ré-incrémentée (`recQueue[recCount++] = (size_t)freeSlot;` à `L464`) uniquement si un slot `FREE` est disponible et que `_audioInput->record(...)` réussit. Si deux réarmements échouent consécutivement, `recCount` atteint `0` : à l'itération suivante, `(int)(recCount - 1)` vaut `-1` (provoquant un timeout DMA systématique de 120 ms), puis `recCount--` passe `recCount` à `SIZE_MAX` (`0xFFFFFFFF`). Un réarmement ultérieur écrit alors hors bornes dans `recQueue[recCount++]` sur la pile de `live_mic_task`.
- **Conséquences potentielles** : Corruption de la pile de `live_mic_task` et plantage immédiat du firmware (`Stack canary watchpoint triggered` ou `StoreProhibited`) sous saturation de la file TX ou erreur transitoire du microphone.
- **Preuve** :
  ```cpp
  // src/core/LiveAudioStreamer.cpp:L386, L398, L464
  while ((_isStreaming || _isLocalCapture) && !_localCaptureStopRequested && _audioInput->isRecording() > (int)(recCount - 1)) {
  ...
  recCount--;
  ...
  recQueue[recCount++] = (size_t)freeSlot;
  ```
- **Correction proposée** : Ne décrémenter `recCount` et dépiler `recQueue[0]` que si `recCount > 0`, et garder `recCount < 2` avant toute écriture dans `recQueue[recCount++]`. Si `recCount == 0`, tenter directement de réarmer le double-buffering (ou terminer proprement la boucle en cas d'échec répété).

### AUD-005 — Rotation d'écran incorrecte `M5.Display.setRotation(1)` sur M5Stack CoreS3 dans 6 exemples
- **Classification** : `CONFIRMED`
- **Sévérité** : `HIGH`
- **Fichier & Lignes** :
  - `examples/MinimalConversation/src/main.cpp:L213`
  - `examples/MinimalSTT/src/main.cpp:L201`
  - `examples/OpenAIConversationLVGL/src/VoiceUI.cpp:L106`
  - `examples/VoiceDiagnostics/src/main.cpp:L480`
  - `examples/VoiceSettingsDemo/src/main.cpp:L781`
  - `examples/WakeWordConversation/src/main.cpp:L215`
- **Description** : Sur M5Stack CoreS3 (dalle ILI9342C/E avec M5Unified/M5GFX), l'orientation native paysage `320x240` correspond à `setRotation(0)` (rotation par défaut). Ces 6 exemples appellent `M5.Display.setRotation(1)`, qui bascule l'écran de 90° en **portrait `240x320`**, alors que leurs interfaces sont conçues en paysage `320x240` (boutons de largeur `280`–`300 px`, onglets jusqu'à `x = 315`–`317 px`, et dans `VoiceSettingsDemo:L788` un affichage LVGL déclaré `320x240` sur un écran matériel `240x320`).
- **Conséquences potentielles** : Interface tronquée horizontalement, affichage pivote à 90° en portrait et zones tactiles décalées sur M5Stack CoreS3 réel.
- **Preuve** :
  ```cpp
  // examples/OpenAIConversationLVGL/src/VoiceUI.cpp:L106 (layout AppConfig.h:L32 SCREEN_WIDTH=320)
  M5.Display.setRotation(1);
  // examples/VoiceSettingsDemo/src/main.cpp:L781 & L788 (SCREEN_WIDTH=320, SCREEN_HEIGHT=240)
  M5.Display.setRotation(1);
  ...
  s_disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
  ```
- **Correction proposée** : Remplacer `M5.Display.setRotation(1);` par `M5.Display.setRotation(0);` (ou supprimer l'appel pour conserver la rotation native de `M5.begin()`) dans ces 6 exemples, à l'instar de `GettingStarted` (`SCREEN_ROTATION = 0`) et `IntegratedVoiceDemo` (`setRotation(0)`).

### AUD-006 — Exécution de callbacks utilisateur sur `websocket_task`/`live_audio_task` et risque d'interblocage (self-destroy) dans `VoxCoreVoice`
- **Classification** : `CONFIRMED`
- **Sévérité** : `HIGH`
- **Fichier & Lignes** : `src/VoiceKit.h:L48-L50`, `src/core/EspWebSocketTransport.h:L233, L244, L294, L303, L314`, `src/VoxCoreVoice.cpp:L337-L539, L1279, L1369`, `src/core/LiveAudioPlayer.cpp:L668-L671`
- **Description** :
  1. Le contrat public dans `src/VoiceKit.h:L48-L50` indique que tous les callbacks événementiels (hormis `onAudioChunk`) s'exécutent sur `loopTask` (et sont donc compatibles LVGL). En pratique, `EspWebSocketTransport::eventHandler()` invoque synchronement `_onConnect`/`_onDisconnect`/`_onData`/`_onError` depuis `websocket_task`, qui propagent directement jusqu'aux callbacks utilisateur (`onReady`, `onStateChanged`, `onError`, `onTranscription`, `onUserText`, `onAssistantText`). De même, `LiveAudioPlayer::submitNextChunk()` appelle `_onFirstAudio()` depuis `live_audio_task`.
  2. Dans `VoxCoreVoice.cpp:L400`, le rollback différé a été ajouté sur `RECONNECTING` précisément pour éviter un deadlock FreeRTOS lors de l'appel à `_session.deactivate()` depuis `websocket_task`. Pourtant, dans le même callback pour `LiveSessionState::ERROR` (`L417-L420`) et dans `_session.setOnError` (`L510-L512`), `rollbackPendingProfileChange()` est appelé directement, entraînant `bindProviderForConfig()` (`L1369`) → `_activeProvider->disconnect()` (`L1279`) → `esp_websocket_client_stop()`/`destroy()` **depuis l'intérieur de `websocket_task`**.
- **Conséquences potentielles** : Deadlock ou crash FreeRTOS lors d'un échec de changement de profil (auto-arrêt de `websocket_task`), et corruption d'état/UI dans les applications appelant LVGL ou `M5.Display` depuis les callbacks VoiceKit (ex. `VoiceSettingsDemo`, `MinimalTTS`).
- **Preuve** :
  ```cpp
  // src/VoxCoreVoice.cpp:L417-L420 (exécuté dans le callback d'état issu de websocket_task)
  if (_profileChangePending) {
      rollbackPendingProfileChange("Connexion echouee lors du changement de profil");
  }
  ```
- **Correction proposée** : Toujours différer `rollbackPendingProfileChange()` via un drapeau atomique traité dans `VoxCoreVoice::update()`, et acheminer les notifications réseau/audio vers une file d'événements consommée sur `loopTask` afin de respecter le contrat `VoiceKit.h:L48-L50`.

### AUD-007 — Accès inter-tâches non synchronisés dans `OpenAIRealtimeClient`, `LiveAudioPlayer`, `HardwareManager` et `VoiceCaptureValidator`
- **Classification** : `CONFIRMED`
- **Sévérité** : `HIGH`
- **Fichier & Lignes** :
  - `src/core/OpenAIRealtimeClient.h:L167-L171, L189` & `.cpp:L516-L567, L647-L691, L753-L758`
  - `src/core/LiveAudioPlayer.h:L256-L326` & `.cpp:L278-L319, L346-L483, L590-L742`
  - `src/hal/HardwareManager.h:L40-L106, L117-L122`
  - `src/core/interaction/VoiceInteractionController.cpp:L228-L234, L459, L488-L490` & `src/core/interaction/VoiceCaptureValidator.h:L89-L97`
- **Description** :
  1. `OpenAIRealtimeClient` lit et modifie sans mutex des objets `String` et `std::vector<String>` (`_currentResponseId`, `_cancelledResponseId`, `_cancelledResponseIds`, `_lastDoneTranscript`, `_lastError`) entre `websocket_task` et `loopTask`.
  2. `LiveAudioPlayer` ne protège que les index du ring buffer par `_mux`, mais partage de nombreux champs non atomiques (`_isPlaying`, `_isBuffering`, `_turnComplete`, `_playbackAllowed`, `_dmaIndex`, `_dmaBufferGeneration[]`) entre `websocket_task`, `live_audio_task`, `loopTask` et `spk_task`.
  3. `HardwareManager` n'a aucune synchronisation alors que `restoreSpeakerAfterMic()` peut être appelé depuis `websocket_task` (`LiveAudioPlayer::feedPcm` → `startPlaybackHardware`) en concurrence avec `prepareMicCapture()` sur `loopTask`.
  4. `VoiceInteractionController::feedChunkRms()` appelle `_validator.feedChunk(rms)` depuis `live_mic_task` (`onAudioChunk`) pendant que `loopTask` appelle `start()`/`evaluate()`/`stop()`/`reset()` sur les champs non synchronisés de `VoiceCaptureValidator`.
- **Conséquences potentielles** : Corruption de `std::vector<String>`/`String` (crash heap), décisions VAD incohérentes (faux rejets ou faux positifs), ou bascule micro/haut-parleur I2S corrompue sur CoreS3.
- **Preuve** : `src/core/OpenAIRealtimeClient.cpp:L516-L567` (mutation de `_cancelledResponseIds` dans `sendInterruption()` sur `loopTask` et lecture/nettoyage dans `handleIncomingMessage()` sur `websocket_task`).
- **Correction proposée** : Protéger les structures partagées (`OpenAIRealtimeClient`, `HardwareManager`, `VoiceCaptureValidator`) par `portMUX_TYPE` / `SemaphoreHandle_t`, utiliser `std::atomic` pour les drapeaux de `LiveAudioPlayer`, et éviter d'appeler `restoreSpeakerAfterMic()` depuis `websocket_task`.

### AUD-008 — Haut-parleur laissé muet en cas d'échec précoce de `VoxCoreVoice::startListening()`
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `src/VoxCoreVoice.cpp:L1813-L1845`
- **Description** : `_player.setPlaybackAllowed(false)` est exécuté dès la ligne 1814, **avant** la vérification du Wi-Fi/NTP (`L1818-L1830`), de la clé API (`L1833-L1838`) et de la connexion du fournisseur (`L1840-L1845`). En cas de `return false;` sur l'un de ces contrôles, `_player.setPlaybackAllowed(true)` n'est jamais restauré.
- **Conséquences potentielles** : Sortie audio silencieuse jusqu'à un appel ultérieur à `say()`, `stop()` ou `cancelListening()`.
- **Preuve** : `src/VoxCoreVoice.cpp:L1814` (`_player.setPlaybackAllowed(false);`) suivi de `return false;` à `L1822`, `L1837`, `L1844`.
- **Correction proposée** : Déplacer `_player.setPlaybackAllowed(false)` après tous les pré-contrôles, ou rétablir `_player.setPlaybackAllowed(true)` avant chaque retour anticipé d'erreur.

### AUD-009 — `_pendingTranscriptionTurnId` non réinitialisé lors d'un timeout STT
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `src/VoxCoreVoice.cpp:L763-L771`, `L2006-L2008`
- **Description** : Lorsque `sttFinalTimeoutMs` expire dans `VoxCoreVoice::update()`, `_transcriptionPending` repasse à `false` et l'état revient à `READY`, mais `_pendingTranscriptionTurnId` conserve sa valeur non nulle.
- **Conséquences potentielles** : Une transcription tardive reçue après le timeout satisfait `if (_pendingTranscriptionTurnId != 0)` (`L2006`) et peut être livrée à l'application comme un résultat valide hors tour.
- **Preuve** : `src/VoxCoreVoice.cpp:L763-L771` ne contient pas `_pendingTranscriptionTurnId = 0;`.
- **Correction proposée** : Réinitialiser `_pendingTranscriptionTurnId = 0;` dans la branche de timeout STT (`L763-L771`).

### AUD-010 — Terminaison forcée (`vTaskDelete`) de la tâche worker dans `WiFiManager::end()`
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `src/core/WiFiManager.h:L105`, `src/core/WiFiManager.cpp:L129, L134-L157`
- **Description** : `_workerTaskHandle` est un champ non atomique/non volatile. Dans `WiFiManager::end()`, si la tâche worker ne s'arrête pas dans les 100 ms (`50 * 2 ms`), `vTaskDelete(_workerTaskHandle)` (`L146`) la détruit de force alors qu'elle peut être bloquée dans `WiFi.begin()` ou une écriture NVS (`Preferences`).
- **Conséquences potentielles** : Verrous internes lwIP/Wi-Fi/NVS laissés verrouillés, fuites mémoire ou blocage ultérieur de la pile réseau.
- **Preuve** : `src/core/WiFiManager.cpp:L146` (`vTaskDelete(_workerTaskHandle);`).
- **Correction proposée** : Remplacer la destruction forcée par une notification/annulation coopérative avec délai d'attente suffisant ou attente sur sémaphore de fin de tâche.

### AUD-011 — Appels bloquants `Serial.readStringUntil('\n')` et boucles `loop()` sans `delay()` dans plusieurs exemples
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** :
  - `Serial.readStringUntil('\n')` : `examples/IntegratedVoiceDemo/src/main.cpp:L908-L909`, `examples/VoiceDiagnostics/src/main.cpp:L647-L648`, `examples/WakeWordConversation/src/main.cpp:L347-L348`, `examples/WakeWordFoundation/src/main.cpp:L447-L448`
  - `loop()` sans `delay()`/`vTaskDelay()` : `examples/OpenAIConversationLVGL/src/main.cpp:L207-L296`, `examples/VoiceDiagnostics/src/main.cpp:L642-L727`
- **Description** : Par défaut sous Arduino, `Serial.readStringUntil('\n')` bloque jusqu'à 1000 ms si un octet arrive sans retour ligne, figeant `voice.update()`, LVGL et le tactile. De plus, `OpenAIConversationLVGL` et `VoiceDiagnostics` exécutent `loop()` en boucle serrée sans temporisation.
- **Conséquences potentielles** : Gel perceptible de l'UI (jusqu'à 1 s) sur entrée série partielle et consommation CPU inutile sur Core 1 dans les 2 exemples sans `delay()`.
- **Preuve** : `examples/IntegratedVoiceDemo/src/main.cpp:L908` (`if (Serial.available()) { String cmd = Serial.readStringUntil('\n'); ... }`).
- **Correction proposée** : Lire le port série caractère par caractère dans un tampon fixe jusqu'à `\n` (non bloquant) et ajouter `delay(5)` en fin de `loop()` dans `OpenAIConversationLVGL` et `VoiceDiagnostics`.

### AUD-012 — Double déclenchement tactile dans `MinimalTTS` et rafraîchissement LVGL non mis en cache dans `TwoClickConversationLVGL`
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `examples/MinimalTTS/src/main.cpp:L137`, `examples/TwoClickConversationLVGL/src/main.cpp:L220-L285, L520`
- **Description** :
  1. `MinimalTTS` teste `if (detail.wasClicked() || detail.wasPressed())` (`L137`). Sur un seul appui tactile, `wasPressed()` se déclenche à l'appui (lançant `voice.say()`) puis `wasClicked()` au relâchement (pouvant déclencher immédiatement `voice.stop()` ou un rejet occupé).
  2. `TwoClickConversationLVGL` appelle `updateUiState(s_interaction.getState())` à chaque tour de `loop()` (~200 Hz, `L520`) sans mémoriser le dernier état affiché, ré-exécutant `lv_label_set_text()` et `lv_obj_set_style_*_color()` en continu.
- **Conséquences potentielles** : Coupure involontaire de la synthèse vocale au relâchement du doigt dans `MinimalTTS`, et charge CPU/invalidation LVGL superflue dans `TwoClickConversationLVGL`.
- **Preuve** : `examples/MinimalTTS/src/main.cpp:L137` (`if (detail.wasClicked() || detail.wasPressed()) {`).
- **Correction proposée** : Utiliser uniquement `detail.wasPressed()` (ou `wasClicked()`) dans `MinimalTTS`, et ajouter un cache `static VoiceInteractionState lastUiState` dans `TwoClickConversationLVGL` (comme dans `GettingStarted/src/AppUI.cpp:L255`).

### AUD-013 — Incohérence de configuration fournisseur/modèle dans `TwoClickConversationLVGL/include/app_config.h`
- **Classification** : `CONFIRMED`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `examples/TwoClickConversationLVGL/include/app_config.h:L11-L13, L27` (introduit par commit `1337c62`)
- **Description** : Le commit `1337c62` a basculé `#define USE_OPENAI 0` / `#define USE_GEMINI 1` alors que le commentaire de la ligne 11 et `examples/README.md:L29` indiquent OpenAI Realtime par défaut, et a défini `GEMINI_MODEL = "models/gemini-3.8-live"` (`L27`) au lieu de `models/gemini-2.0-flash-exp`.
- **Conséquences potentielles** : Comportement inattendu pour l'utilisateur suivant la documentation (échec si seule une clé OpenAI est configurée, ou échec de connexion si le nom de modèle `models/gemini-3.8-live` n'est pas reconnu par l'endpoint Gemini Live).
- **Preuve** :
  ```cpp
  // examples/TwoClickConversationLVGL/include/app_config.h:L11-L13, L27
  // Fournisseur IA actif (OpenAI Realtime par défaut)
  #define USE_OPENAI 0
  #define USE_GEMINI 1
  ...
  static constexpr const char* GEMINI_MODEL = "models/gemini-3.8-live";
  ```
- **Correction proposée** : Aligner `app_config.h` avec la documentation (`USE_OPENAI 1` / `USE_GEMINI 0` ou mise à jour explicite du README et des commentaires) et vérifier la validité exacte du nom de modèle Gemini Live.

### AUD-014 — Dépendances `lib_deps` non figées (plages `^`) et fichiers `.gitignore` locaux incomplets dans certains exemples
- **Classification** : `CONFIRMED`
- **Sévérité** : `LOW`
- **Fichier & Lignes** :
  - `examples/{IntegratedVoiceDemo,OpenAIConversationLVGL,TwoClickConversationLVGL,VoiceSettingsDemo}/platformio.ini:L27` (`lvgl/lvgl@^9.2.2`)
  - `examples/WakeWordConversation/platformio.ini:L30-L31` (`ArduinoJson@^6.21.5`, `WebSockets@^2.4.1`)
  - `examples/TwoClickConversationLVGL/.gitignore` (omet `include/secrets.h`), `examples/VoiceDiagnostics/` et `examples/VoiceSettingsDemo/` (absence de `.gitignore` local malgré `include/secrets.example.h`)
- **Description** : Quatre exemples LVGL et `WakeWordConversation` utilisent des plages `^` (contrairement à `GettingStarted` qui fige `lvgl/lvgl@9.2.2`). Par ailleurs, bien que le `.gitignore` racine protège `**/secrets.h`, trois exemples contenant des secrets locaux n'ont pas de protection `.gitignore` autonome en cas de copie hors dépôt.
- **Conséquences potentielles** : Dérive de compilation lors de futures mises à jour mineures de LVGL/ArduinoJson/WebSockets, et risque de commit accidentel de `secrets.h` si un exemple est copié comme projet indépendant.
- **Preuve** : `examples/OpenAIConversationLVGL/platformio.ini:L27` (`lvgl/lvgl@^9.2.2`).
- **Correction proposée** : Figer les versions exactes (`@9.2.2`, etc.) dans tous les `platformio.ini` et doter chaque exemple réseau d'un `.gitignore` local incluant `.pio/`, `.vscode/` et `include/secrets.h`.

### AUD-015 — Artefact `test_out.txt` obsolète suivi par Git et dérive de versions/catalogue d'exemples
- **Classification** : `CONFIRMED`
- **Sévérité** : `LOW`
- **Fichier & Lignes** : `test_out.txt:L1-L30`, `examples/README.md:L1-L3`, `.github/workflows/ci.yml:L152`, bannières `v0.5.3.1`/`v0.6.5.2`/`v0.6.6` dans plusieurs `examples/*/src/main.cpp`
- **Description** : Le fichier `test_out.txt` (résultat de tests natifs datant de `v0.6.4.1`) est suivi par Git à la racine. De plus, depuis l'ajout de `examples/GettingStarted` (`b5fc511`), `examples/README.md` mentionne encore 12 exemples (11 PlatformIO + 1 Arduino IDE) au lieu de 13, et `.github/workflows/ci.yml:L152` indique encore 11 exemples PlatformIO.
- **Conséquences potentielles** : Confusion documentaire et oubli potentiel de `GettingStarted` dans la validation CI si la liste n'est pas synchronisée.
- **Preuve** : `test_out.txt:L2` (`SUITE COMPLETE DE TESTS AUTOMATISES — VoiceKit v0.6.4.1`) ; `git ls-files test_out.txt` retourne `test_out.txt`.
- **Correction proposée** : Retirer `test_out.txt` du suivi Git (et ajouter `test_out.txt` au `.gitignore` si généré localement), mettre à jour `examples/README.md` et `.github/workflows/ci.yml` pour inclure `GettingStarted`, et utiliser `VOICEKIT_VERSION` dans les bannières des exemples.

---

## 4. Risques potentiels (`POTENTIAL`) & Zones non vérifiées (`NOT VERIFIED`)

### AUD-016 — Pression SRAM interne, pile des tâches FreeRTOS et fragmentation tas
- **Classification** : `POTENTIAL`
- **Sévérité** : `HIGH`
- **Fichier & Lignes** : `src/core/OpenAIRealtimeClient.cpp:L465` (`char msgBuf[3072]`), `src/core/GeminiLiveClient.cpp:L327` (`char msgBuf[2048]`), `src/core/LiveAudioPlayer.h:L277` (7,68 Ko), `src/core/LiveAudioStreamer.h:L309-L313` (8,19 Ko), `src/core/WakeWordAudioBridge.cpp:L47` (8,3 Ko en SRAM interne), `src/core/EspWebSocketTransport.h:L330` (`_rxAccum` sans plafond), `examples/MinimalConversation/src/main.cpp:L146` (`efontJA_12` sur partition 2 Mo `no_ota.csv`)
- **Description** : L'objet `VoxCoreVoice` embarque > 20 Ko de tampons statiques en SRAM interne, `live_tx_task` (pile 10 Ko) alloue jusqu'à 3 Ko sur la pile à chaque paquet audio, `websocket_task` alloue des arbres `cJSON`, `std::vector<uint8_t>` et `_rxAccum` (non borné) sur le tas interne, et `WakeWordAudioBridge` alloue ~8,3 Ko en SRAM interne plutôt qu'en PSRAM.
- **Conséquences potentielles** : Débordement de pile ou fragmentation du tas interne lors de sessions vocales longues ou avec WakeNet + LVGL actifs simultanément ; dépassement possible de la partition `app0` (2 Mo) dans `MinimalConversation` selon les options de compilation.
- **Preuve** : `src/core/OpenAIRealtimeClient.cpp:L465` (`char msgBuf[3072];`), `src/core/EspWebSocketTransport.h:L330` (`std::string _rxAccum;`).
- **Vérification / Mesure requise** : Mesurer sur CoreS3 `uxTaskGetStackHighWaterMark()` pour `live_tx_task`, `live_mic_task`, `live_audio_task`, `websocket_task` et `loopTask`, ainsi que `heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)` sur un test d'endurance (soak test).

### AUD-017 — Latences bloquantes sur `loopTask` et `websocket_task`
- **Classification** : `POTENTIAL`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `src/core/LiveAudioPlayer.cpp:L385, L456-L461`, `src/core/LiveAudioStreamer.cpp:L1104-L1128`, `src/hal/HardwareManager.h:L51-L53, L84-L86`, `src/core/EspWebSocketTransport.h:L131-L146`
- **Description** : `LiveAudioPlayer::feedPcm()` peut attendre jusqu'à `2000 ms` dans `websocket_task` lorsque le ring buffer RX est plein ; `LiveAudioStreamer::stop()` peut bloquer `loopTask` jusqu'à ~1,6 s dans le pire cas ; `EspWebSocketTransport::pollDisconnect()` exécute de façon synchrone `stop()` + `destroy()`.
- **Conséquences potentielles** : Saccades d'animation LVGL lors des transitions `STOP`/fin d'écoute, ou retard de traitement ping/pong WebSocket lors de rafales audio serveur.
- **Preuve** : `src/core/LiveAudioPlayer.cpp:L456-L461` (`vTaskDelay(pdMS_TO_TICKS(5))` jusqu'à 2000 ms).
- **Vérification / Mesure requise** : Mesurer sur matériel la durée maximale de `loop()` (`millis()`) lors des transitions `STOP` / `startListening()` / fin de tour et vérifier l'absence de déconnexion WebSocket sous charge audio.

### AUD-018 — Usage de `volatile` au lieu de `std::atomic` et attente active courte dans `WakeWordAudioBridge`
- **Classification** : `POTENTIAL`
- **Sévérité** : `MEDIUM`
- **Fichier & Lignes** : `src/core/LiveAudioStreamer.h:L265-L320`, `src/core/interaction/VoiceInteractionController.h:L151`, `src/core/WakeWordAudioBridge.cpp:L10-L15, L61`
- **Description** : Plusieurs drapeaux inter-tâches sont déclarés `volatile` plutôt que `std::atomic` (sans garantie de barrière mémoire sur ESP32-S3 bicœur). De plus, `WakeWordAudioBridge::waitForActiveWriters()` effectue une boucle de 2000 itérations (~10–20 µs) sans `vTaskDelay`, puis `begin()`/`~WakeWordAudioBridge()` réalloue/détruit `_slots` même si `_activeWriters > 0`.
- **Conséquences potentielles** : Réordonnancement mémoire subtil entre Core 0 et Core 1 ou use-after-free si `WakeWordAudioBridge` est réinitialisé pendant une écriture audio active.
- **Preuve** : `src/core/WakeWordAudioBridge.cpp:L10-L15` (boucle `for (int i = 0; i < 2000; ++i)` sans yield).
- **Vérification / Mesure requise** : Stress-test de cycles démarrage/arrêt WakeWord + conversation sur CoreS3.

### AUD-019 — Mutations UI directes depuis callbacks dans les exemples et cas limites mineurs (`strncpy`, RFC 6455, `M5AudioOutput`)
- **Classification** : `POTENTIAL`
- **Sévérité** : `LOW`
- **Fichier & Lignes** : `examples/VoiceSettingsDemo/src/main.cpp:L822-L852` (`rebuildVoiceList()`), `examples/MinimalTTS/src/main.cpp:L89-L111`, `examples/MinimalTTS_Arduino/MinimalTTS_Arduino.ino:L67-L79`, `examples/IntegratedVoiceDemo/src/main.cpp:L101-L132`, `src/hal/M5AudioOutput.cpp:L35-L41`, `src/core/LiveAudioStreamer.cpp:L58`, `src/core/EspWebSocketTransport.h:L297-L306`
- **Description** : Plusieurs exemples mettent à jour LVGL ou `M5.Display` directement dans des callbacks VoiceKit (risqué tant que `AUD-006` n'est pas corrigé). Par ailleurs : `M5AudioOutput::begin()` appelle `setVolume()` même si `M5.Speaker.begin()` échoue ; plusieurs `strncpy(..., sizeof(_lastError))` n'imposent pas de `'\0'` final ; la réassemblage WebSocket suppose un seul frame RFC 6455 par message JSON.
- **Conséquences potentielles** : Instabilité UI si un callback survient hors `loopTask`, ou troncature de message JSON si un serveur fragmente sur plusieurs frames RFC 6455 (`op == 0x00`).
- **Preuve** : `examples/VoiceSettingsDemo/src/main.cpp:L835` (`rebuildVoiceList();` dans `onProfileApplied`).
- **Vérification / Mesure requise** : Vérifier après résolution de `AUD-006` que toutes les mutations UI s'exécutent exclusivement sur `loopTask`.

### Vérifications non effectuées (`NOT VERIFIED`)
- **Compilation PlatformIO (`pio run`)** : `BUILD NOT EXECUTED` (non autorisée explicitement ; aucune génération `.pio/` effectuée).
- **Métriques mémoire runtime** : `NOT MEASURED` (consommation SRAM/PSRAM réelle, fragmentation tas, `uxTaskGetStackHighWaterMark()`).
- **Comportement matériel réel** : `NOT VERIFIED` (qualité audio I2S ES7210/AW88298, handshake TLS OpenAI/Gemini en conditions réseau réelles, reconnexion Wi-Fi RF, réactivité tactile LVGL).
- **Licence du binaire précompilé `src/esp_sr/lib/esp32s3/libesp_sr_wakenet_s3.a`** : `NOT VERIFIED` (point P1 déjà signalé dans `docs/release/v0.6.7.2/SECURITY_AUDIT.md`).

---

## 5. Recommandations optionnelles (`RECOMMENDATION`)

- **REC-001** — Ajouter un garde-fou de taille maximale sur `EspWebSocketTransport::_rxAccum` (`src/core/EspWebSocketTransport.h:L330`) et envisager le placement en PSRAM des tampons `WakeWordAudioBridge` (`src/core/WakeWordAudioBridge.cpp:L47`) lorsque `psramFound()` est vrai.
- **REC-002** — Déplacer `char msgBuf[3072]` (`src/core/OpenAIRealtimeClient.cpp:L465`) et `char msgBuf[2048]` (`src/core/GeminiLiveClient.cpp:L327`) en tampon membre pré-alloué (ou PSRAM) pour réduire l'empreinte pile de `live_tx_task`.
- **REC-003** — Aligner `OpenAIConversationLVGL/src/main.cpp:L251-L253` (3 tampons de 512 octets alloués sur la pile à chaque tour de `loop()`) vers des tampons `static` ou membres de classe, et unifier les constantes de version des exemples via `VOICEKIT_VERSION`.

---

## 6. Synthèse par domaine

| Domaine | Statut | Notes |
| :--- | :--- | :--- |
| Architecture & organisation des fichiers | `Findings` | Architecture modulaire solide (`src/core`, `src/hal`, `src/esp_sr`) ; artefact `test_out.txt` obsolète suivi (`AUD-015`). |
| Configuration PlatformIO & dépendances | `Findings` | `platform` et `M5CoreS3`/`M5Unified` bien figés ; plages `^` sur LVGL/ArduinoJson/WebSockets (`AUD-014`) ; `symlink://../..` dans les 12 exemples. |
| Initialisation matérielle | `Findings` | `M5.begin()` cohérent ; `setRotation(1)` erroné sur CoreS3 dans 6 exemples (`AUD-005`) ; `M5AudioOutput::begin()` appelle `setVolume()` sur échec (`AUD-019`). |
| SRAM / PSRAM & sécurité mémoire | `Findings` | Risque stack OOB confirmé (`AUD-004`) ; forte pression SRAM/pile potentielle (`AUD-016`) ; mesures runtime `NOT MEASURED`. |
| Tampons audio & pipeline | `Findings` | Double-buffering et handoff I2S bien structurés, mais underflow `recCount` (`AUD-004`) et accès concurrents `LiveAudioPlayer`/`HardwareManager` (`AUD-007`). |
| FreeRTOS, blocages & Watchdog | `Findings` | UAF/race `EspWebSocketTransport` (`AUD-003`), callbacks/self-deadlock sur `websocket_task` (`AUD-006`), `vTaskDelete` (`AUD-010`), `Serial.readStringUntil` / `loop()` serré (`AUD-011`). |
| Gestion d'erreurs & machine à états | `Findings` | Bonne robustesse globale (`VoiceInteractionController`), mais haut-parleur muet sur échec `startListening()` (`AUD-008`) et `_pendingTranscriptionTurnId` non purgé (`AUD-009`). |
| Wi-Fi, TLS & reconnexion | `Findings` | Aucun `setInsecure()` ; mais 2 certificats DigiCert corrompus dans `OpenAIRoots.h` (`AUD-002`) et `vTaskDelete` dans `WiFiManager::end()` (`AUD-010`). |
| LVGL / M5GFX & tactile | `Findings` | `GettingStarted` propre ; `setRotation(1)` dans 6 exemples (`AUD-005`), double-clic `MinimalTTS` et rafraîchissement 200 Hz `TwoClickConversationLVGL` (`AUD-012`). |
| Risques de régression | `Findings` | Changement de fournisseur/modèle dans `TwoClickConversationLVGL` (`AUD-013`) ; dérive catalogue/CI après ajout de `GettingStarted` (`AUD-015`). |
| Clés API & secrets (suivis vs locaux) | `Findings` | **Fichiers suivis à `HEAD`** : 0 secret réel, 0 secret imprimé en Serial. **Historique Git** : 4 commits exposant des secrets toujours présents (`AUD-001`). **Environnement local non suivi** : 18 fichiers `secrets.h`/`wifi_config.h` ignorés par `.gitignore` racine (3 exemples sans `.gitignore` local complet, `AUD-014`). |

---

## 7. Plan d'action priorisé

1. **[Immédiat]** Révoquer les clés exposées et purger l'historique Git (`AUD-001`) ; remplacer les 2 certificats DigiCert corrompus dans `src/core/OpenAIRoots.h` (`AUD-002`).
2. **[Immédiat]** Corriger le risque d'underflow/overflow pile dans `LiveAudioStreamer::micTaskLoop()` (`AUD-004`) et la synchronisation `_client`/`_rxAccum` dans `EspWebSocketTransport` (`AUD-003`).
3. **[Court terme]** Découpler les callbacks et rollbacks hors de `websocket_task`/`live_audio_task` (`AUD-006`), synchroniser les champs partagés (`AUD-007`), et corriger `setRotation(1)` → `setRotation(0)` dans les 6 exemples CoreS3 (`AUD-005`).
4. **[Court terme]** Corriger les bugs d'état (`AUD-008`, `AUD-009`), la terminaison `WiFiManager::end()` (`AUD-010`), les exemples (`AUD-011`, `AUD-012`, `AUD-013`) et l'hygiène dépôt/CI (`AUD-014`, `AUD-015`).
5. **[Durcissement & Validation]** Autoriser une compilation complète (`pio run`) de tous les exemples, puis mesurer sur CoreS3 les marges de pile et la SRAM interne (`AUD-016`, `AUD-017`, `REC-001`–`REC-003`).

---

## 8. Limites de l'audit

- **Audit strictement statique et en lecture seule** : aucun fichier source, de configuration ou de build n'a été modifié.
- **Compilation non exécutée (`BUILD NOT EXECUTED`)** : aucune commande `pio run` n'a été lancée sans autorisation explicite afin de ne pas altérer `.pio/` ni télécharger de dépendances.
- **Métriques matérielles non mesurées (`NOT MEASURED`)** : l'occupation réelle Flash/SRAM/PSRAM, les `uxTaskGetStackHighWaterMark()`, la stabilité RF Wi-Fi, le handshake TLS réel et la qualité audio I2S devront être vérifiés sur un M5Stack CoreS3 physique.
- **Secrets locaux non inspectés** : les 18 fichiers locaux ignorés `secrets.h`/`wifi_config.h` n'ont pas été lus ; aucune affirmation n'est portée quant à la validité ou la compromission d'une clé API locale ou historique.
