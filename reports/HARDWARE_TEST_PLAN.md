# Plan de Tests Matériels — VoiceKit (`QUICK`)

## 1. Métadonnées de campagne & Traçabilité

| Champ | Valeur |
| :--- | :--- |
| Projet | `VoiceKit` (exemple principal : `examples/GettingStarted v0.1.0` ; exemples complémentaires : `examples/TwoClickConversationLVGL`, `examples/VoiceSettingsDemo`) |
| Version déclarée | `0.6.7.2` (`src/core/VoiceHubConfig.h`, `library.json`, `library.properties`) |
| Version du Skill | `cores3-hardware-validation v0.1.0.1` |
| Date de génération | `2026-11-30` |
| Commit Git analysé | `adc5d75` (branche `main` ; dernier commit de code source : `b5fc511`, `adc5d75` ajoutant uniquement `reports/FIRMWARE_AUDIT.md`) |
| État de l'arbre de travail | `CLEAN` (aucune modification Git suivie ; fichiers locaux non suivis `examples/*/include/secrets.h` et dossiers `.pio/` présents sur disque) |
| Matériel cible | `M5Stack CoreS3 (ESP32-S3 + PSRAM, écran IPS tactile 320x240 ILI9342C/E paysage natif rotation 0, micro ES7210, haut-parleur AW88298)` |
| Mode de validation | `QUICK` |
| Périmètre indicatif | `8 scénarios actifs (HW-001 à HW-008), ~9–11 min estimées` *(inclut 3 firmwares d'exemples pour couvrir OpenAI, Gemini et le changement de fournisseur)* |
| Dépendances locales / Config non versionnée | `symlink://../..` vers VoiceKit ; `m5stack/M5CoreS3@1.0.0`, `m5stack/M5Unified@0.2.23`, `lvgl/lvgl@9.2.2` (`GettingStarted`) et `lvgl/lvgl@^9.2.2` (`TwoClickConversationLVGL`, `VoiceSettingsDemo`) ; binaire précompilé `src/esp_sr/lib/esp32s3/libesp_sr_wakenet_s3.a` ; fichiers locaux ignorés `examples/*/include/secrets.h` (`REDACTED`) |
| Rapport d'audit référencé | `reports/FIRMWARE_AUDIT.md` (`CURRENT` — audité sur `b5fc511`, aucune modification de code ou configuration entre `b5fc511` et `adc5d75`) |

> **Note de traçabilité** : Le SHA Git `adc5d75` ne garantit pas à lui seul la reproductibilité complète à l'exécution, car les fichiers locaux non versionnés `examples/*/include/secrets.h` (`REDACTED`) et la dépendance `symlink://../..` influencent la compilation et les connexions cloud.

---

## 2. Fichiers examinés, exemples retenus & fonctionnalités détectées

- **Fichiers examinés** :
  - `reports/FIRMWARE_AUDIT.md`
  - `src/core/VoiceHubConfig.h`
  - `examples/README.md`
  - `examples/GettingStarted/platformio.ini`, `examples/GettingStarted/include/AppConfig.h`, `examples/GettingStarted/src/main.cpp`, `examples/GettingStarted/src/AppUI.cpp`
  - `examples/TwoClickConversationLVGL/include/app_config.h`, `examples/TwoClickConversationLVGL/src/main.cpp`
  - `examples/VoiceSettingsDemo/src/main.cpp`
  - `examples/MinimalConversation/src/main.cpp`
- **Stratégie de sélection des exemples** :
  - **Référence principale — `examples/GettingStarted`** : couvre le démarrage, l'affichage paysage natif `320x240` (`SCREEN_ROTATION = 0`), la conversation **OpenAI Realtime** (`gpt-realtime-2.1-mini`, voix `alloy`), le PTT 2 clics (`TALK`/`SEND` ou `PARLER`/`ENVOYER` si `APP_LANGUAGE_FR=1`), le bouton `STOP`, la validation VAD locale (`debounceMs = 120`, `minCaptureDurationMs = 350`), et la déconnexion/reconnexion Wi-Fi/WSS.
  - **Complément 1 — `examples/TwoClickConversationLVGL`** : retenu pour la **conversation Gemini Live** (configuré par défaut `#define USE_GEMINI 1` dans `app_config.h`, conservation de la rotation native `0`, interface PTT 2 clics `PARLER`/`TERMINER` + `STOP`), tout en exposant l'anomalie `AUD-013` (`GEMINI_MODEL = "models/gemini-3.8-live"`).
  - **Complément 2 — `examples/VoiceSettingsDemo`** : retenu pour le **changement de fournisseur à chaud** (Gemini Live ↔ OpenAI Realtime via l'onglet 1 et le bouton `Appliquer` de l'onglet 4), tout en exposant directement les anomalies `AUD-005` (`M5.Display.setRotation(1)` sur CoreS3), `AUD-006` (callbacks/rollback sur `websocket_task`) et `AUD-019`.
- **Matériel et fonctionnalités détectés** : Écran IPS tactile `320x240` (LVGL 9 + M5GFX), microphone DMA ES7210 (`16 kHz`), haut-parleur AW88298 (`24 kHz`), Wi-Fi 2.4 GHz managé, WebSocket TLS/WSS (OpenAI Realtime + Google Gemini Live), contrôleur PTT 2 clics & VAD locale (`VoiceInteractionController`), persistance NVS (`Preferences` via `VoiceProfileManager`), détection mot de réveil hors ligne (`WakeNet` dans les exemples dédiés).
- **Exclus (`NOT APPLICABLE`)** : Carte SD (`SD`/`SD_MMC`), capteurs externes/IMU/proximité/lumière, BLE/MQTT/ESP-NOW, OTA, boutons physiques façade A/B/C.

---

## 3. Prérequis de banc

- **Matériel** : M5Stack CoreS3 connecté par câble USB-C fiable à un PC avec PlatformIO et moniteur série configuré à `115200 bauds`.
- **Réseau** : Réseau Wi-Fi 2.4 GHz opérationnel avec accès Internet sortant (TLS port 443 vers OpenAI et Google Gemini), avec possibilité de couper temporairement le point d'accès (ou le partage de connexion) pour `HW-008`.
- **Configuration locale (`REDACTED`)** :
  - `examples/GettingStarted/include/secrets.h` renseigné (`WIFI_SSID`, `WIFI_PASSWORD`, `OPENAI_API_KEY` — ne jamais divulguer les valeurs).
  - `examples/TwoClickConversationLVGL/include/secrets.h` renseigné (`WIFI_SSID`, `WIFI_PASSWORD`, `GEMINI_API_KEY`).
  - `examples/VoiceSettingsDemo/include/secrets.h` renseigné (`WIFI_SSID`, `WIFI_PASSWORD`, `GEMINI_API_KEY`, `OPENAI_API_KEY`).
- **Règle d'observation** : Garder le moniteur série ouvert (`115200 bauds`) pendant chaque test afin de relever tout crash (`Guru Meditation`, `LoadProhibited`, `Stack canary`), échec TLS (`mbedtls`) ou erreur de reconnexion.

---

## 4. Scénarios de test actifs (Mode actif : `QUICK`)

### HW-001 — Démarrage à froid, affichage CoreS3, Wi-Fi et connexion TLS OpenAI (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Boot / Display / Wi-Fi / TLS`
- **Durée estimée** : `1 min`
- **Référence d'audit** : `AUD-002` (`CRITICAL` — 2 certificats DigiCert corrompus dans `OpenAIRoots.h`)
- **Objectif** : Vérifier le démarrage propre de `GettingStarted`, l'orientation paysage `320x240` (`rotation=0`), la connexion Wi-Fi et l'établissement réel du handshake TLS/WSS vers OpenAI Realtime.
- **Prérequis** : `examples/GettingStarted` flashé sur CoreS3 ; moniteur série `115200 bauds` ouvert ; Wi-Fi 2.4 GHz actif.
- **Instructions courtes** :
  1. Redémarrer le CoreS3 (reset ou reconnexion USB-C).
  2. Observer l'écran et les logs série jusqu'à stabilisation.
- **Résultat attendu** : Aucun crash ni boucle de redémarrage ; affichage net en paysage `320x240` sans troncature ; transition d'états `STARTING` → `WI-FI` → `AI SERVICE` → `READY` (ou `PRET`) avec indicateur `Online` / `En ligne` ; logs `[WIFI] Connected` et `[AI] OpenAI Realtime session READY` sans erreur TLS `mbedtls`.
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-002 — Conversation vocale complète OpenAI (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Voice / Microphone / Speaker / OpenAI`
- **Durée estimée** : `1 min`
- **Référence d'audit** : `AUD-002`, `AUD-004`, `AUD-007`
- **Objectif** : Valider un tour conversationnel complet OpenAI Realtime (capture micro ES7210 → validation VAD → envoi → réponse vocale AW88298 → retour à `READY`).
- **Prérequis** : `GettingStarted` en état `READY` (`Online` / `En ligne`).
- **Instructions courtes** :
  1. Toucher `TALK` (`PARLER`).
  2. Dire clairement une question courte (ex. « Donne-moi une phrase simple pour tester la voix »).
  3. Toucher `SEND` (`ENVOYER`) et écouter la réponse jusqu'à la fin.
- **Résultat attendu** : Passage `READY` → `LISTENING` → `PROCESSING` → `SPEAKING` → `READY` ; log `[VAD] Speech VALID` ; voix audible et claire sur le haut-parleur CoreS3 (volume configuré `75 %`) sans coupure prématurée ; log `[RESPONSE] AI audio playback FINISHED (turn #1)` ; retour propre à `READY`.
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-003 — Conversation vocale complète Gemini (`TwoClickConversationLVGL`)
- **Priorité** : `P0`
- **Catégorie** : `Voice / Gemini / TLS / Regression`
- **Durée estimée** : `2 min` *(inclut flash de l'exemple)*
- **Référence d'audit** : `AUD-013` (`MEDIUM` — `GEMINI_MODEL = "models/gemini-3.8-live"`), `AUD-012` (`MEDIUM` — rafraîchissement LVGL non mis en cache)
- **Objectif** : Vérifier la connexion TLS/WSS et un tour complet de conversation sur Google Gemini Live, tout en observant si le modèle configuré dans `app_config.h` (`models/gemini-3.8-live`) est accepté par le serveur.
- **Prérequis** : `examples/TwoClickConversationLVGL` flashé sur CoreS3 avec `GEMINI_API_KEY` valide dans `secrets.h` ; moniteur série `115200 bauds` ouvert.
- **Instructions courtes** :
  1. Laisser l'appareil se connecter jusqu'à `ÉTAT : PRÊT (2 clics)`.
  2. Toucher `PARLER`, poser une question courte en français, puis toucher `TERMINER`.
  3. Observer l'affichage des transcriptions, la restitution audio et les logs série.
- **Résultat attendu** : Affichage paysage `320x240` correct ; connexion Gemini établie sans erreur de modèle inconnu ; transitions `PRÊT` → `ÉCOUTE EN COURS...` → `TRAITEMENT IA...` → restitution audio Gemini claire → retour à `PRÊT` sans gel UI ni crash. *(Tout rejet serveur lié à `models/gemini-3.8-live` doit être consigné comme `FAIL` lié à `AUD-013`.)*
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-004 — Interruption `STOP` pendant une réponse vocale (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Voice / Interruption / Concurrency`
- **Durée estimée** : `1 min`
- **Référence d'audit** : `AUD-003` (`CRITICAL` — UAF/race `EspWebSocketTransport`), `AUD-007` (`HIGH` — concurrence `OpenAIRealtimeClient`/`LiveAudioPlayer`), `AUD-017` (`MEDIUM` — latence `STOP`)
- **Objectif** : Vérifier que le bouton `STOP` interrompt immédiatement une réponse audio en cours sans crash, sans audio résiduel et sans bloquer le tour suivant.
- **Prérequis** : `GettingStarted` en état `READY`.
- **Instructions courtes** :
  1. Toucher `TALK`, demander une réponse un peu longue (ex. « Compte lentement de un à vingt »), puis toucher `SEND`.
  2. Dès que l'IA parle (`SPEAKING`), toucher `STOP`.
  3. Après retour à `READY`, lancer un nouveau tour court pour vérifier la reprise.
- **Résultat attendu** : Coupure immédiate de la sortie haut-parleur sans reprise parasite ni fuite d'audio ; aucun crash (`Guru Meditation` / `LoadProhibited`) ; retour propre à `READY` sans reconnexion forcée de session ; le tour vocal suivant fonctionne normalement.
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-005 — Annulation `STOP` pendant l'écoute microphone (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Voice / Cancellation / Audio Pipeline`
- **Durée estimée** : `1 min`
- **Référence d'audit** : `AUD-003` (`CRITICAL`), `AUD-004` (`CRITICAL` — `LiveAudioStreamer::micTaskLoop()`), `AUD-007` (`HIGH` — `HardwareManager`), `AUD-017`
- **Objectif** : Vérifier qu'un appui sur `STOP` pendant la capture micro annule proprement l'écoute sans envoyer de requête IA ni verrouiller le bus I2S.
- **Prérequis** : `GettingStarted` en état `READY`.
- **Instructions courtes** :
  1. Toucher `TALK` et commencer à parler 1 à 2 secondes (`LISTENING`).
  2. Toucher `STOP` avant d'appuyer sur `SEND`.
  3. Attendre 3 secondes puis effectuer un tour normal (`TALK` → parler → `SEND`).
- **Résultat attendu** : Arrêt propre de la capture micro ; aucune réponse IA déclenchée après annulation ; retour à `READY` sans blocage ; le tour suivant capte et restitue le son normalement (bus I2S micro/haut-parleur sain).
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-006 — Double clic accidentel et clics rapides en rafale (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Touch / Voice / Robustness`
- **Durée estimée** : `1 min`
- **Référence d'audit** : `AUD-004` (`CRITICAL`), `AUD-007` (`HIGH` — concurrence `VoiceCaptureValidator`)
- **Objectif** : Vérifier le comportement face à un double clic rapide sur `TALK` et à une rafale de clics (`TALK`/`SEND`/`STOP`) compte tenu du debounce (`120 ms`) et de la durée minimale de capture (`350 ms`).
- **Prérequis** : `GettingStarted` en état `READY`.
- **Instructions courtes** :
  1. Faire un double clic très rapide (< 250 ms) sur `TALK` et observer l'état.
  2. Revenir à `READY` (via `STOP` si nécessaire), puis effectuer une rafale de 5 à 8 clics rapides alternés sur `TALK`/`SEND` et `STOP`.
  3. Attendre 2 secondes et vérifier qu'un tour vocal normal reste fonctionnel.
- **Résultat attendu** : Aucune session dupliquée, aucun crash ni watchdog reset, aucun blocage dans un état transitoire (`STARTING`/`STOPPING_CAPTURE`) ; les captures trop courtes (`< 350 ms`) sont rejetées localement par le VAD ; l'appareil se stabilise sur un état cohérent et revient à `READY`.
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-007 — Changement de fournisseur à chaud Gemini ↔ OpenAI (`VoiceSettingsDemo`)
- **Priorité** : `P0`
- **Catégorie** : `Provider Switch / Display / Concurrency`
- **Durée estimée** : `2 min` *(inclut flash de l'exemple)*
- **Référence d'audit** : `AUD-005` (`HIGH` — `setRotation(1)` sur CoreS3), `AUD-006` (`HIGH` — callbacks/rollback sur `websocket_task`), `AUD-002` (`CRITICAL`), `AUD-019` (`LOW` — `rebuildVoiceList()` dans callback)
- **Objectif** : Vérifier le basculement dynamique entre Google Gemini Live et OpenAI Realtime avec confirmation serveur et essai audio, tout en constatant l'impact réel de `setRotation(1)` sur CoreS3.
- **Prérequis** : `examples/VoiceSettingsDemo` flashé avec `GEMINI_API_KEY` et `OPENAI_API_KEY` valides dans `secrets.h` ; moniteur série `115200 bauds` ouvert.
- **Instructions courtes** :
  1. Au démarrage, noter l'orientation réelle de l'écran et l'alignement tactile (`AUD-005`).
  2. Depuis l'onglet 1 (Fournisseur), basculer du fournisseur actif (Gemini par défaut) vers l'autre fournisseur (OpenAI), puis ouvrir l'onglet 4 et toucher `Appliquer`.
  3. Une fois le profil confirmé, lancer un essai audio (`Tester` / `Écouter`), puis rebasculer vers le fournisseur initial et répéter `Appliquer` + essai audio.
- **Résultat attendu** : Bascule effective vers OpenAI puis retour vers Gemini avec message « Profil appliqué (confirmé par le fournisseur) », essai audio audible sur les deux fournisseurs et aucun deadlock/crash FreeRTOS. *(Si l'écran apparaît tourné à 90° en portrait `240x320` ou tronqué avec zones tactiles décalées, consigner `FAIL` sur le volet affichage en référence à `AUD-005`.)*
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

### HW-008 — Déconnexion réseau et reconnexion automatique (`GettingStarted`)
- **Priorité** : `P0`
- **Catégorie** : `Wi-Fi / Reconnection / Resilience`
- **Durée estimée** : `1–2 min`
- **Référence d'audit** : `AUD-003` (`CRITICAL` — UAF/race `EspWebSocketTransport`), `AUD-008` (`MEDIUM` — haut-parleur muet après échec précoce `startListening()`)
- **Objectif** : Vérifier que la perte de Wi-Fi/WSS ne fige pas l'interface, que l'appareil se reconnecte automatiquement au retour du réseau (`LIVE_RECONNECT_INTERVAL_MS = 2000 ms`) et que l'audio reste fonctionnel après reprise.
- **Prérequis** : `GettingStarted` connecté en état `READY` sur un point d'accès contrôlable (ex. hotspot téléphone ou routeur).
- **Instructions courtes** :
  1. Couper le Wi-Fi / point d'accès pendant que l'appareil est en `READY` (ou juste après le début d'une interaction) et observer l'écran et les logs série pendant ~10 s.
  2. Rétablir le Wi-Fi / point d'accès et attendre la reconnexion automatique.
  3. Effectuer un tour vocal complet (`TALK` → parler → `SEND`).
- **Résultat attendu** : Passage propre vers `RECONNECTING` (ou `ERROR` récupérable) sans gel LVGL ni crash ; logs `[WIFI] Disconnected` puis `[WIFI] Connected` et `[AI] Session connected` / `READY` au retour du réseau ; le tour vocal suivant produit une réponse audio audible (haut-parleur non muet).
- **Résultat observé** : `En attente d'exécution`
- **Statut** : `NOT TESTED`

---

## 5. Scénarios applicables différés (Hors mode `QUICK`)

> Aucun test applicable — et en particulier aucun test critique (`P0`) — n'est masqué. Les scénarios critiques qui ne peuvent pas être couverts de façon fiable en mode `QUICK` sont isolés en section 5.1.

### 5.1 Tests critiques (`P0` / risques `CRITICAL`–`HIGH`) non couverts en mode `QUICK`

| ID | Priorité | Scénario critique différé | Réf. Audit | Pourquoi non couvert en mode `QUICK` |
| :--- | :--- | :--- | :--- | :--- |
| `HW-009` | `P0` | Stress-test de saturation file TX / 10–20 tours vocaux enchaînés (détection underflow `recCount` dans `LiveAudioStreamer::micTaskLoop()` et dérive SRAM) | `AUD-004`, `AUD-007`, `AUD-016` | Durée et sollicitation répétée incompatibles avec une passe `QUICK` ; à exécuter en `STANDARD`/`FULL`. |
| `HW-010` | `P0` | Échec provoqué de changement de fournisseur/profil avec rollback forcé (clé invalide ou coupure réseau synchronisée pendant `Appliquer` dans `VoiceSettingsDemo`) | `AUD-006`, `AUD-003` | Exige une configuration volontairement erronée (clé invalide ou coupure synchronisée) pour déclencher le chemin `rollbackPendingProfileChange()` sur `websocket_task`. |
| `HW-011` | `P0` | Vérification de l'orientation d'affichage (`setRotation(1)` vs `0`) sur les 5 autres exemples CoreS3 affectés (`MinimalConversation`, `MinimalSTT`, `OpenAIConversationLVGL`, `VoiceDiagnostics`, `WakeWordConversation`) | `AUD-005` | Nécessite 5 compilations/flashs supplémentaires hors périmètre `QUICK`. |
| `HW-012` | `P0` | Instrumentation mémoire & latences runtime (`uxTaskGetStackHighWaterMark()` des tâches FreeRTOS, `heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)`, latence max `loop()` lors de `STOP`) | `AUD-016`, `AUD-017` | Exige une collecte télémétrique prolongée / instrumentée (mode `FULL` ou diagnostic dédié). |
| `HW-013` | `P0` | *(Contrôle dépôt / sécurité hors banc CoreS3)* Révocation des clés historiques et purge Git des 4 commits exposant des secrets (`aae5465`, `6a0a32c`, `f3ee433`, `3d8610e`) | `AUD-001` | Non vérifiable par un test matériel CoreS3 ; prérequis bloquant avant toute publication publique. |

### 5.2 Autres scénarios applicables différés (`P1` / `P2` — modes `STANDARD` et `FULL`)

| ID | Priorité | Scénario | Réf. Audit | Raison du report |
| :--- | :--- | :--- | :--- | :--- |
| `HW-014` | `P1` | Silence complet pendant l'écoute (`GettingStarted` — rejet VAD local `SPEECH_THRESHOLD_FLOOR_RMS = 380`, indice « No speech detected » / « Aucune parole détectée ») | `None` | Cas limite secondaire reporté en mode `STANDARD`. |
| `HW-015` | `P1` | Bruit bref / tapotement / toux (`< 120 ms` continu dans `GettingStarted`) — rejet anti-faux-positif VAD | `AUD-007` | Cas limite secondaire reporté en mode `STANDARD`. |
| `HW-016` | `P1` | Timeout microphone (`MIC_TIMEOUT_MS = 15000 ms` dans `GettingStarted`) — arrêt automatique propre | `None` | Reporté en mode `STANDARD`. |
| `HW-017` | `P1` | Timeout STT (`sttFinalTimeoutMs`) et absence de livraison tardive hors tour (`MinimalSTT`) | `AUD-009` | Exige un exemple dédié (`MinimalSTT`) et une latence réseau simulée ; reporté en `STANDARD`/`FULL`. |
| `HW-018` | `P1` | Échec précoce `startListening()` (Wi-Fi/session indisponible) suivi d'un essai `say()` — vérification haut-parleur muet | `AUD-008` | Scénario d'erreur ciblé reporté en mode `STANDARD`. |
| `HW-019` | `P1` | Double déclenchement tactile `wasPressed() \|\| wasClicked()` dans `MinimalTTS` | `AUD-012` | Nécessite le flash de `MinimalTTS` ; reporté en `STANDARD`. |
| `HW-020` | `P1` | Blocage série `Serial.readStringUntil('\n')` (jusqu'à 1000 ms) sur entrée sans retour ligne (`IntegratedVoiceDemo`, `VoiceDiagnostics`, `WakeWordConversation`, `WakeWordFoundation`) | `AUD-011` | Multi-exemples ; reporté en `STANDARD`/`FULL`. |
| `HW-021` | `P1` | Persistance NVS des profils vocaux après coupure d'alimentation (`VoiceSettingsDemo`) | `None` | Reporté en mode `STANDARD`. |
| `HW-022` | `P1` | Cycles démarrage/arrêt Wake Word hors ligne « Bonjour ESP » + conversation (`WakeWordFoundation` / `WakeWordConversation`) | `AUD-018` | Exemples expérimentaux dédiés ; reporté en `FULL`. |
| `HW-023` | `P1` | Appel `WiFiManager::end()` pendant une connexion Wi-Fi active (`vTaskDelete`) | `AUD-010` | Scénario bas niveau reporté en `FULL`. |
| `HW-024` | `P2` | Test d'endurance prolongé (soak test 30–60 min veille + tours périodiques avec logs `MEM` toutes les `30000 ms`) | `AUD-016` | Test d'endurance explicitement exclu du mode `QUICK` (mode `FULL`). |

---

## 6. Scénarios exclus (`NOT APPLICABLE`)

| ID | Catégorie | Raison d'exclusion | Statut |
| :--- | :--- | :--- | :--- |
| `HW-NA-01` | Carte SD (`SD` / `SD_MMC`) | Aucun support ni initialisation carte SD dans VoiceKit ou les exemples. | `NOT APPLICABLE` |
| `HW-NA-02` | Capteurs (IMU, proximité, lumière, I2C/SPI externes) | Aucun capteur environnemental ou inertiel exploité par le firmware VoiceKit. | `NOT APPLICABLE` |
| `HW-NA-03` | BLE / MQTT / ESP-NOW | Non présents dans la pile réseau VoiceKit (Wi-Fi + WebSocket TLS uniquement). | `NOT APPLICABLE` |
| `HW-NA-04` | Mise à jour OTA | Partitions `no_ota.csv` / `partitions_16MB.csv` sans client OTA applicatif. | `NOT APPLICABLE` |
| `HW-NA-05` | Boutons physiques façade (A/B/C) | Le M5Stack CoreS3 utilise un écran tactile capacitif (pas de boutons physiques façade ; uniquement reset/alimentation). | `NOT APPLICABLE` |
