# Fiche de Tests Matériels — `VoiceKit` (`QUICK`)

> Fiche banc simplifiée correspondant à `reports/HARDWARE_TEST_PLAN.md` (version `0.6.7.2`, commit testé `adc5d75`, matériel `M5Stack CoreS3`, date `2026-12-01`, skill `cores3-hardware-validation v0.1.0.1`, audit `reports/FIRMWARE_AUDIT.md` `CURRENT`).  
> **État `QUICK`** : `8 PASS`, `0 FAIL`, `0 NOT TESTED` (exécuté le `2026-12-01`). Les tests différés ci-dessous restent `NOT TESTED` et la réussite du mode `QUICK` ne résout pas les anomalies statiques de `reports/FIRMWARE_AUDIT.md`.

## Tests actifs (`8` scénarios — est. `~9–11 min`, 3 exemples)

### Partie A — Exemple de référence : `examples/GettingStarted` (OpenAI Realtime)
- [x] **HW-001 (`P0`, ~1 min) — `PASS` (`2026-12-01`)** — Redémarrer le CoreS3 et observer le boot + écran + logs série → **Attendu** : Écran net en paysage `320x240`, état `READY` (`Online`/`En ligne`), log `[AI] OpenAI Realtime session READY`, aucune erreur TLS `mbedtls` (`AUD-002`).
- [x] **HW-002 (`P0`, ~1 min) — `PASS` (`2026-12-01`)** — Toucher `TALK`, dire une phrase courte, toucher `SEND` → **Attendu** : `LISTENING` → `PROCESSING` → `SPEAKING` → `READY`, réponse vocale OpenAI claire et complète, log `[VAD] Speech VALID` (`AUD-002`, `AUD-004`, `AUD-007`).
- [x] **HW-004 (`P0`, ~1 min) — `PASS` (`2026-12-01`)** — Lancer une réponse longue (« Compte de 1 à 20 ») puis toucher `STOP` pendant que l'IA parle, puis faire un tour court → **Attendu** : Audio coupé immédiatement sans résidu ni crash, retour à `READY`, tour suivant OK (`AUD-003`, `AUD-007`, `AUD-017`).
- [x] **HW-005 (`P0`, ~1 min) — `PASS` (`2026-12-01`)** — Toucher `TALK`, parler 1–2 s puis toucher `STOP` avant `SEND`, attendre 3 s puis faire un tour normal → **Attendu** : Écoute annulée, aucune réponse IA envoyée, retour `READY`, tour suivant OK (`AUD-003`, `AUD-004`, `AUD-007`).
- [x] **HW-006 (`P0`, ~1 min) — `PASS` (`2026-12-01`)** — Faire un double clic rapide sur `TALK`, puis 5–8 clics rapides alternés (`TALK`/`SEND`/`STOP`), puis un tour normal → **Attendu** : Pas de double session, pas de freeze/reset, captures `< 350 ms` rejetées, retour stable à `READY` (`AUD-004`, `AUD-007`).
- [x] **HW-008 (`P0`, ~1–2 min) — `PASS` (`2026-12-01`)** — Couper le Wi-Fi/hotspot en `READY` (~10 s), le rétablir, puis faire un tour vocal complet → **Attendu** : Passage `RECONNECTING` sans gel ni crash, reconnexion automatique à `READY`, audio audible au tour suivant (`AUD-003`, `AUD-008`).

### Partie B — Exemple complémentaire Gemini : `examples/TwoClickConversationLVGL`
- [x] **HW-003 (`P0`, ~2 min) — `PASS` (`2026-12-01`)** — Flasher `TwoClickConversationLVGL`, attendre `ÉTAT : PRÊT (2 clics)`, toucher `PARLER`, poser une question en français, toucher `TERMINER` → **Attendu** : Connexion Gemini établie (vérifier si `models/gemini-3.8-live` est accepté, `AUD-013`), réponse vocale Gemini claire, retour à `PRÊT` sans gel (`AUD-012`).

### Partie C — Exemple complémentaire multi-fournisseur : `examples/VoiceSettingsDemo`
- [x] **HW-007 (`P0`, ~2 min) — `PASS` (`2026-12-01`)** — Flasher `VoiceSettingsDemo`, vérifier l'orientation écran (`AUD-005`), basculer Gemini → OpenAI (onglet 1) → `Appliquer` (onglet 4) + essai audio, puis retour OpenAI → Gemini + `Appliquer` + essai audio → **Attendu** : Confirmation serveur + audio sur les 2 fournisseurs, aucun deadlock/crash (`AUD-006`, `AUD-002`, `AUD-019`). *(Noter si l'écran est pivoté en portrait `240x320` / tronqué : `FAIL` lié à `AUD-005`.)*

---

## Tests critiques non couverts en mode `QUICK` (à exécuter avant release — tous `NOT TESTED`)

- [ ] `HW-009` (`P0`, `AUD-004`, `AUD-007`, `AUD-016`, `NOT TESTED`) : Stress-test 10–20 tours enchaînés / saturation TX (`LiveAudioStreamer::micTaskLoop()`).
- [ ] `HW-010` (`P0`, `AUD-006`, `AUD-003`, `NOT TESTED`) : Échec provoqué de changement de profil (clé invalide ou coupure réseau pendant `Appliquer`) pour tester le rollback `websocket_task`.
- [ ] `HW-011` (`P0`, `AUD-005`, `NOT TESTED`) : Vérification rotation écran (`setRotation(1)`) sur les 5 autres exemples affectés (`MinimalConversation`, `MinimalSTT`, `OpenAIConversationLVGL`, `VoiceDiagnostics`, `WakeWordConversation`).
- [ ] `HW-012` (`P0`, `AUD-016`, `AUD-017`, `NOT TESTED`) : Mesures runtime `uxTaskGetStackHighWaterMark()`, fragmentation SRAM interne et latence max `loop()`.
- [ ] `HW-013` (`P0`, `AUD-001`, `NOT TESTED`) : *(Hors banc matériel)* Révocation clés + purge Git des 4 commits historiques avant publication publique.

## Autres tests applicables différés (`P1` / `P2` — `STANDARD` / `FULL` — tous `NOT TESTED`)

- [ ] `HW-014` (`P1`, `NOT TESTED`) : Silence complet (`GettingStarted`) — rejet VAD local.
- [ ] `HW-015` (`P1`, `AUD-007`, `NOT TESTED`) : Bruit bref `< 120 ms` (`GettingStarted`) — rejet anti-faux-positif.
- [ ] `HW-016` (`P1`, `NOT TESTED`) : Timeout micro `15000 ms` (`GettingStarted`).
- [ ] `HW-017` (`P1`, `AUD-009`, `NOT TESTED`) : Timeout STT et non-livraison tardive (`MinimalSTT`).
- [ ] `HW-018` (`P1`, `AUD-008`, `NOT TESTED`) : Échec précoce `startListening()` suivi de `say()` (haut-parleur muet).
- [ ] `HW-019` (`P1`, `AUD-012`, `NOT TESTED`) : Double déclenchement tactile dans `MinimalTTS`.
- [ ] `HW-020` (`P1`, `AUD-011`, `NOT TESTED`) : Blocage `Serial.readStringUntil('\n')` sans `\n` sur les 4 exemples concernés.
- [ ] `HW-021` (`P1`, `NOT TESTED`) : Persistance NVS des profils après redémarrage électrique (`VoiceSettingsDemo`).
- [ ] `HW-022` (`P1`, `AUD-018`, `NOT TESTED`) : Cycles Wake Word « Bonjour ESP » + conversation (`WakeWordFoundation`/`WakeWordConversation`).
- [ ] `HW-023` (`P1`, `AUD-010`, `NOT TESTED`) : Arrêt `WiFiManager::end()` pendant une connexion Wi-Fi active.
- [ ] `HW-024` (`P2`, `AUD-016`, `NOT TESTED`) : Endurance prolongée (soak test 30–60 min).

---

## Format rapide de remontée des résultats

Copiez et renvoyez uniquement les tests exécutés :

```text
HW-001 PASS
HW-002 PASS
HW-003 FAIL — <Symptôme observé / extrait log série>
HW-004 PASS
HW-005 PASS
HW-006 PASS
HW-007 FAIL — <Symptôme observé>
HW-008 PASS
```
