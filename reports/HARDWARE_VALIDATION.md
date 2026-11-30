# Rapport de Validation Matérielle — VoiceKit

## 1. Métadonnées de validation & Traçabilité

| Champ | Valeur |
| :--- | :--- |
| Projet | `VoiceKit` (`GettingStarted v0.1.0`, `TwoClickConversationLVGL`, `VoiceSettingsDemo`) |
| Version déclarée | `0.6.7.2` (`src/core/VoiceHubConfig.h`, `library.json`, `library.properties`) |
| Version du Skill | `cores3-hardware-validation v0.1.0.1` |
| Date de génération | `2026-11-30` |
| Commit Git analysé | `adc5d75` (branche `main` ; dernier commit source : `b5fc511`) |
| État de l'arbre de travail | `CLEAN` (aucune modification Git suivie ; fichiers locaux ignorés `examples/*/include/secrets.h` et dossiers `.pio/` présents sur disque) |
| Matériel cible | `M5Stack CoreS3 (ESP32-S3 + PSRAM, écran IPS 320x240 ILI9342C/E, micro ES7210, haut-parleur AW88298)` |
| Mode de validation | `QUICK` |
| Dépendances locales / Config non versionnée | `symlink://../..` vers VoiceKit ; `m5stack/M5CoreS3@1.0.0`, `m5stack/M5Unified@0.2.23`, `lvgl/lvgl@9.2.2` / `^9.2.2` ; `libesp_sr_wakenet_s3.a` ; `examples/*/include/secrets.h` (`REDACTED`) |
| Opérateur / Source de preuve | `NOT YET EXECUTED` (aucun essai matériel exécuté ni log matériel produit dans cette session) |
| Validité d'un rapport antérieur | `N/A` (premier rapport `reports/HARDWARE_VALIDATION.md` ; les validations antérieures `v0.6.6.2`/`v0.6.7.1` dans `docs/release/` sont `STALE` et consignées en section 7) |
| Rapport d'audit associé | `reports/FIRMWARE_AUDIT.md` (`CURRENT`) |
| Plan et fiche associés | `reports/HARDWARE_TEST_PLAN.md`, `reports/HARDWARE_TEST_CHECKLIST.md` |

---

## 2. Synthèse des résultats

| Statut | Nombre |
| :--- | :--- |
| `PASS` | `0` |
| `FAIL` | `0` |
| `NOT TESTED` (Mode actif `QUICK`) | `8` |
| `NOT TESTED` (Différés hors mode `QUICK`) | `16` *(dont `5` critiques `P0`)* |
| `NOT APPLICABLE` | `5` |
| **Total applicable** | `24` |

> **Règle de vérification** : Seuls les tests disposant d'une preuve réelle observée par l'utilisateur ou mesurée directement par un instrument sont marqués `PASS` ou `FAIL`. Tous les tests non encore exécutés restent `NOT TESTED`. L'absence de retour n'est jamais interprétée comme un `PASS`.

---

## 3. Matrice de validation détaillée (Mode actif : `QUICK`)

| ID | Priorité | Exemple cible | Scénario | Durée est. | Réf. Audit | Résultat attendu | Résultat observé | Statut |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `HW-001` | `P0` | `GettingStarted` | Démarrage à froid, affichage `320x240`, Wi-Fi et TLS OpenAI | `1 min` | `AUD-002` | Boot propre, paysage `320x240`, `READY`/`Online`, log `[AI] OpenAI Realtime session READY`, sans erreur `mbedtls` | `En attente d'exécution` | `NOT TESTED` |
| `HW-002` | `P0` | `GettingStarted` | Conversation vocale complète OpenAI | `1 min` | `AUD-002`, `AUD-004`, `AUD-007` | `READY` → `LISTENING` → `PROCESSING` → `SPEAKING` → `READY`, `[VAD] Speech VALID`, audio clair | `En attente d'exécution` | `NOT TESTED` |
| `HW-003` | `P0` | `TwoClickConversationLVGL` | Conversation vocale complète Gemini | `2 min` | `AUD-013`, `AUD-012` | Connexion Gemini OK (modèle `app_config.h` accepté), réponse vocale claire, retour `PRÊT` sans gel | `En attente d'exécution` | `NOT TESTED` |
| `HW-004` | `P0` | `GettingStarted` | Interruption `STOP` pendant une réponse vocale | `1 min` | `AUD-003`, `AUD-007`, `AUD-017` | Coupure audio immédiate, aucun crash ni résidu, retour `READY`, tour suivant OK | `En attente d'exécution` | `NOT TESTED` |
| `HW-005` | `P0` | `GettingStarted` | Annulation `STOP` pendant l'écoute microphone | `1 min` | `AUD-003`, `AUD-004`, `AUD-007`, `AUD-017` | Capture annulée sans réponse IA, retour `READY`, bus I2S sain au tour suivant | `En attente d'exécution` | `NOT TESTED` |
| `HW-006` | `P0` | `GettingStarted` | Double clic accidentel et rafale de clics rapides | `1 min` | `AUD-004`, `AUD-007` | Pas de double session ni freeze/reset, captures `< 350 ms` rejetées, retour stable à `READY` | `En attente d'exécution` | `NOT TESTED` |
| `HW-007` | `P0` | `VoiceSettingsDemo` | Changement de fournisseur à chaud Gemini ↔ OpenAI | `2 min` | `AUD-005`, `AUD-006`, `AUD-002`, `AUD-019` | Profil confirmé serveur + audio sur les 2 fournisseurs, aucun deadlock ; relever orientation (`AUD-005`) | `En attente d'exécution` | `NOT TESTED` |
| `HW-008` | `P0` | `GettingStarted` | Déconnexion réseau et reconnexion automatique | `1–2 min` | `AUD-003`, `AUD-008` | Passage `RECONNECTING` sans crash/gel, reconnexion auto à `READY`, audio audible après reprise | `En attente d'exécution` | `NOT TESTED` |

---

## 4. Tests différés restants (Hors mode `QUICK`)

### 4.1 Tests critiques (`P0`) non couverts en mode `QUICK`

| ID | Priorité | Scénario critique différé | Réf. Audit | Statut |
| :--- | :--- | :--- | :--- | :--- |
| `HW-009` | `P0` | Stress-test 10–20 tours enchaînés / saturation file TX (`LiveAudioStreamer::micTaskLoop()`) | `AUD-004`, `AUD-007`, `AUD-016` | `NOT TESTED` |
| `HW-010` | `P0` | Échec provoqué de changement de profil + rollback forcé (`VoiceSettingsDemo`, `websocket_task`) | `AUD-006`, `AUD-003` | `NOT TESTED` |
| `HW-011` | `P0` | Vérification rotation d'écran (`setRotation(1)`) sur les 5 autres exemples affectés | `AUD-005` | `NOT TESTED` |
| `HW-012` | `P0` | Instrumentation runtime `uxTaskGetStackHighWaterMark()`, SRAM interne et latence max `loop()` | `AUD-016`, `AUD-017` | `NOT TESTED` |
| `HW-013` | `P0` | *(Hors banc matériel)* Révocation clés + purge historique Git des 4 commits exposant des secrets | `AUD-001` | `NOT TESTED` |

### 4.2 Autres tests applicables différés (`P1` / `P2` — `STANDARD` / `FULL`)

| ID | Priorité | Scénario différé | Réf. Audit | Statut |
| :--- | :--- | :--- | :--- | :--- |
| `HW-014` | `P1` | Silence complet pendant l'écoute (`GettingStarted`, rejet VAD local) | `None` | `NOT TESTED` |
| `HW-015` | `P1` | Bruit bref `< 120 ms` (`GettingStarted`, rejet anti-faux-positif) | `AUD-007` | `NOT TESTED` |
| `HW-016` | `P1` | Timeout microphone `15000 ms` (`GettingStarted`) | `None` | `NOT TESTED` |
| `HW-017` | `P1` | Timeout STT et absence de transcription tardive hors tour (`MinimalSTT`) | `AUD-009` | `NOT TESTED` |
| `HW-018` | `P1` | Échec précoce `startListening()` suivi d'un essai `say()` (haut-parleur muet) | `AUD-008` | `NOT TESTED` |
| `HW-019` | `P1` | Double déclenchement tactile `wasPressed() \|\| wasClicked()` (`MinimalTTS`) | `AUD-012` | `NOT TESTED` |
| `HW-020` | `P1` | Entrée série partielle sans `\n` (`Serial.readStringUntil('\n')` sur 4 exemples) | `AUD-011` | `NOT TESTED` |
| `HW-021` | `P1` | Persistance NVS des profils après redémarrage électrique (`VoiceSettingsDemo`) | `None` | `NOT TESTED` |
| `HW-022` | `P1` | Cycles Wake Word hors ligne « Bonjour ESP » + conversation (`WakeWordFoundation`/`WakeWordConversation`) | `AUD-018` | `NOT TESTED` |
| `HW-023` | `P1` | Arrêt `WiFiManager::end()` pendant une connexion Wi-Fi active (`vTaskDelete`) | `AUD-010` | `NOT TESTED` |
| `HW-024` | `P2` | Endurance prolongée (soak test 30–60 min veille + tours périodiques) | `AUD-016` | `NOT TESTED` |

---

## 5. Tests en échec (`FAIL`) et anomalies observées

- Aucun échec enregistré à ce stade (aucun test matériel encore exécuté).

---

## 6. Faits observés vs. zones non vérifiées

- **Faits vérifiés sur matériel** : Aucun pour le candidat actuel (`VoiceKit v0.6.7.2`, commit `adc5d75`).
- **Zones non vérifiées / en attente** :
  - L'ensemble des 8 scénarios actifs `QUICK` (`HW-001` à `HW-008`) reste `NOT TESTED`.
  - Les 5 scénarios critiques différés (`HW-009` à `HW-013`, couvrant `AUD-001`, `AUD-004`, `AUD-005`, `AUD-006`, `AUD-016`, `AUD-017`) et les 11 scénarios `P1`/`P2` (`HW-014` à `HW-024`) restent `NOT TESTED`.
  - La compilation PlatformIO (`pio run`) n'a pas été exécutée dans cette session.
- **Recommandations pour l'opérateur** :
  1. Exécuter les 8 tests de `reports/HARDWARE_TEST_CHECKLIST.md` sur le CoreS3 avec le moniteur série ouvert (`115200 bauds`).
  2. Porter une attention particulière aux points à haut risque identifiés dans `reports/FIRMWARE_AUDIT.md` : handshake TLS OpenAI (`HW-001` / `AUD-002`), modèle Gemini `models/gemini-3.8-live` (`HW-003` / `AUD-013`), rotation écran `setRotation(1)` dans `VoiceSettingsDemo` (`HW-007` / `AUD-005`), et stabilité lors de `STOP`/déconnexion (`HW-004`, `HW-005`, `HW-008` / `AUD-003`).
  3. Renvoyer les résultats au format compact (`HW-001 PASS`, `HW-003 FAIL — ...`) pour mettre à jour ce rapport.

---

## 7. Résultats historiques (versions antérieures / campagnes `STALE`)

- Des résultats matériels antérieurs existent dans le dépôt pour des versions précédentes (non repris en `PASS` actif pour `v0.6.7.2` / commit `adc5d75`, statut `STALE`) :
  - `docs/release/v0.6.6.2/VALIDATION_CORES3.md` : 19/20 scénarios CoreS3 sur `IntegratedVoiceDemo` (`v0.6.6.2`).
  - `examples/README.md` : mention de 8/8 MAT CoreS3 sur `TwoClickConversationLVGL` en `v0.6.7.1` (antérieur au commit `1337c62` qui a modifié `app_config.h` vers `USE_GEMINI 1` / `models/gemini-3.8-live` et antérieur à l'ajout de `GettingStarted` en `b5fc511`).
