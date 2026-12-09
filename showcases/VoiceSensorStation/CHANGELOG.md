# Changelog — VoiceSensorStation

**[English](#english)** | **[Français](#français)**

---

## English

### [v0.1.0.1] — 2026-11-19

#### Diagnosis and Fix (OpenAI ↔ Gemini Switching)
- **Removed redundant double disconnection**: `StationVoiceController` no longer triggers `requestDisconnectSession()` + a `DISCONNECTING_SESSION` wait (180 ms) before `applyVoiceProfile()` when the session is `CONNECTED`. Closing the previous session and connecting to the new provider are now delegated directly and atomically to `VoxCoreVoice::applyVoiceProfile()` (VoiceKit v0.6.7.1). `DISCONNECTING_SESSION` is only kept when VoiceKit is already in `CONNECTING` / `RECONNECTING`.
- **Fixed race condition in `beginProfileApply()`**: the `APPLYING` state is now armed *before* calling `m_voice.applyVoiceProfile()` so that a synchronous callback (`hasSameAcousticConfig`) or a fast callback on `websocket_task` is never missed or overwritten.
- **Eliminated FreeRTOS cross-task race conditions (`websocket_task` ↔ `loopTask`)**: the `onReady`, `onProfileApplied`, `onProfileError`, and `onError` callbacks now capture their events into `portMUX_TYPE`-protected buffers, which are then processed deterministically on `loopTask` inside `StationVoiceController::update()`.
- **Strict callback verification and late-event rejection**: `m_activeProfile` is never updated optimistically; late callbacks from the previous provider are ignored; the `onReady()`-without-`onProfileApplied()` case is reconciled only when VoiceKit confirms the target provider (`!isProfileChangePending()`, `CONNECTED`, matching active provider).
- **Recovery on failure, timeout, and STOP during switching**: safety watchdog aligned above native VoiceKit timeouts (18 s vs 12 s Gemini / 15 s OpenAI) forcing `m_voice.stop()` if VoiceKit remains in transition; clean cancellation when `STOP` is pressed mid-switch; consistent restoration of the previous profile and resumption of `resumeAutoReconnect()`.
- **Fixed LVGL `PARLER` button (`SensorStationUI`)**: tracked background color (`m_lastRenderedTalkBg`) so that the `PARLER` button never remains stuck in gray after a successful switch; reset status message color on a new request.
- **`[SWITCH]` serial instrumentation**: lightweight timestamped traces (`millis()`) without ever exposing any API key.
- **Software regression tests**: added `ProfileSwitchLogic.h` and 14 unit assertions in `tests/test_station_core.cpp`, as well as the `SW-01` to `SW-10` hardware matrix in `tests/TEST_PLAN.md` (CoreS3 hardware validation required).

### [v0.1.0] — 2026-11-19

#### Added
- Complete **VoiceSensorStation v0.1.0** showcase application for **M5Stack CoreS3** and **M5Stack ENV Pro U169 (BME688)**.
- Modular sensor subsystem (`SensorData`, `EnvSensor`, `SensorManager`):
  - CoreS3 Port A external I²C bus (`GPIO 2` / `GPIO 1`, addresses `0x77` / `0x76`).
  - Non-blocking periodic acquisition every 2 seconds (asynchronous forced mode).
  - Physical measurement validation, consistent timestamped snapshot, `STALE` detection (> 10 s), `ERROR`/`DISCONNECTED` handling, and controlled automatic reconnection.
- Voice subsystem (`StationVoiceController`, `SensorCommands`) on **VoiceKit v0.6.7.1** without modifying the library:
  - Two-click Push-to-Talk (`VoiceInteractionController`), local VAD validation (`VoiceCaptureValidator`), and priority `STOP` without forced reconnection.
  - 7 local environmental commands registered in `ToolRegistry` + `VoiceCommandDispatcher` with French spoken responses based solely on real sensor readings.
  - Analytical question routing to **Google Gemini Live** or **OpenAI Realtime** (`askAi`) with structured injection of real measurements.
- Light-theme **LVGL 9** touchscreen interface (`SensorStationUI`):
  - 320 × 240 dashboard with accented French fonts and flicker-free differential updates.
  - Settings screen always accessible offline (AI provider, language, voice, volume, NVS save, sensor status) and Diagnostics screen.
- Readable periodic serial diagnostics (sensor, voice, memory, measured timings).
- Native unit test suite (`tests/test_station_core.cpp`) and hardware test plan (`tests/TEST_PLAN.md`, VSS-01 to VSS-16).

[Passer en Français ↓](#français)

---

## Français

### [v0.1.0.1] — 2026-11-19

#### Diagnostic et correctif (bascule OpenAI ↔ Gemini)
- **Suppression de la double déconnexion redondante** : `StationVoiceController` ne lance plus `requestDisconnectSession()` + attente `DISCONNECTING_SESSION` (180 ms) avant `applyVoiceProfile()` lorsque la session est `CONNECTED`. La fermeture de la session précédente et la connexion au nouveau fournisseur sont désormais déléguées directement et atomiquement à `VoxCoreVoice::applyVoiceProfile()` (VoiceKit v0.6.7.1). `DISCONNECTING_SESSION` n'est conservé que si VoiceKit est déjà en `CONNECTING` / `RECONNECTING`.
- **Correction de la condition de course dans `beginProfileApply()`** : l'état `APPLYING` est désormais armé *avant* l'appel à `m_voice.applyVoiceProfile()` afin qu'un callback synchrone (`hasSameAcousticConfig`) ou rapide sur `websocket_task` ne soit jamais manqué ni écrasé.
- **Élimination des courses inter-tâches FreeRTOS (`websocket_task` ↔ `loopTask`)** : les callbacks `onReady`, `onProfileApplied`, `onProfileError` et `onError` capturent désormais leurs événements dans des tampons protégés par `portMUX_TYPE`, puis sont traités de façon déterministe sur `loopTask` dans `StationVoiceController::update()`.
- **Vérification stricte des callbacks et rejet des événements tardifs** : `m_activeProfile` n'est jamais mis à jour de manière optimiste ; les callbacks tardifs de l'ancien fournisseur sont ignorés ; le cas `onReady()` sans `onProfileApplied()` est réconcilié uniquement si VoiceKit confirme le fournisseur cible (`!isProfileChangePending()`, `CONNECTED`, fournisseur actif concordant).
- **Récupération sur échec, timeout et STOP pendant bascule** : watchdog de sécurité aligné au-dessus des timeouts natifs VoiceKit (18 s vs 12 s Gemini / 15 s OpenAI) forçant `m_voice.stop()` si VoiceKit reste en transition ; annulation propre lors d'un `STOP` en cours de bascule ; restauration cohérente du profil précédent et reprise de `resumeAutoReconnect()`.
- **Correction bouton `PARLER` LVGL (`SensorStationUI`)** : suivi de la couleur de fond (`m_lastRenderedTalkBg`) afin que le bouton `PARLER` ne reste jamais bloqué en gris après une bascule réussie ; réinitialisation de la couleur du message de statut lors d'une nouvelle demande.
- **Instrumentation série `[SWITCH]`** : traces légères horodatées (`millis()`) sans jamais exposer aucune clé API.
- **Tests logiciels de non-régression** : ajout de `ProfileSwitchLogic.h` et de 14 assertions unitaires dans `tests/test_station_core.cpp`, ainsi que de la matrice matérielle `SW-01` à `SW-10` dans `tests/TEST_PLAN.md` (validation matérielle CoreS3 requise).

### [v0.1.0] — 2026-11-19

#### Ajouté
- Application showcase complète **VoiceSensorStation v0.1.0** pour **M5Stack CoreS3** et **M5Stack ENV Pro U169 (BME688)**.
- Sous-système capteur modulaire (`SensorData`, `EnvSensor`, `SensorManager`) :
  - Bus I²C externe Port A CoreS3 (`GPIO 2` / `GPIO 1`, adresses `0x77` / `0x76`).
  - Acquisition périodique non bloquante toutes les 2 secondes (mode forcé asynchrone).
  - Validation physique des mesures, instantané cohérent horodaté, détection `STALE` (> 10 s), gestion `ERROR`/`DISCONNECTED` et reconnexion automatique contrôlée.
- Sous-système vocal (`StationVoiceController`, `SensorCommands`) sur **VoiceKit v0.6.7.1** sans modification de la bibliothèque :
  - Push-to-Talk à deux clics (`VoiceInteractionController`), validation locale VAD (`VoiceCaptureValidator`) et `STOP` prioritaire sans reconnexion forcée.
  - 7 commandes environnementales locales enregistrées dans `ToolRegistry` + `VoiceCommandDispatcher` avec réponses vocales françaises basées uniquement sur les données réelles.
  - Routage des questions analytiques vers **Google Gemini Live** ou **OpenAI Realtime** (`askAi`) avec injection structurée des mesures réelles.
- Interface tactile **LVGL 9** thème clair (`SensorStationUI`) :
  - Tableau de bord 320 × 240 avec polices françaises accentuées et mise à jour différentielle sans clignotement.
  - Écran Réglages toujours accessible hors ligne (fournisseur IA, langue, voix, volume, sauvegarde NVS, état capteur) et écran Diagnostics.
- Diagnostics série périodiques lisibles (capteur, vocal, mémoire, performances mesurées).
- Suite de tests unitaires natifs (`tests/test_station_core.cpp`) et plan de tests matériels (`tests/TEST_PLAN.md`, VSS-01 à VSS-16).
