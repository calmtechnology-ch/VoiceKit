# Security & Privacy Policy — VoiceKit · Politique de Sécurité & Confidentialité — VoiceKit

**[English](#english)** | **[Français](#français)**

---

## English

The VoiceKit project places top priority on protecting end-user privacy and securing API credentials used on microcontrollers.

---

### 1. Secrets & API Key Management

#### 1.1 Configuration Template via `secrets.example.h`
- No real secrets file must ever be committed to the Git repository.
- All examples use a `secrets.example.h` template file containing only placeholder values (`YOUR_WIFI_SSID`, `AIzaSy...`, `sk-proj...`).
- Local `secrets.h` files created by developers are systematically excluded by `.gitignore` rules.

#### 1.2 Serial Log Masking (Secure Telemetry)
- VoiceKit and all of its official examples enforce a strict log sanitization policy: **no API key, Wi-Fi password, or authorization token is printed to the serial port**.
- Initialization messages exclusively display `Clé API : [CONFIGURÉE]` or `[NON CONFIGURÉE]` (configured / not configured).

#### 1.3 Strict Exclusion of API Keys from NVS Persistence (Invariant INV-10)
- The voice profile manager (`VoiceProfileManager` and `VoxCoreVoice`) saves language, voice, and style preferences in the ESP32 NVS memory.
- **API keys are NEVER stored in NVS memory.** In the event of physical analysis of the Flash chip, no cloud secret can be extracted from NVS.

---

### 2. Audio Stream & Cloud Service Privacy

- **Nature of transmitted data:**
  - In STT or Conversation mode, audio data captured by the M5Stack CoreS3 microphone (16 kHz PCM) is streamed to the selected cloud provider (Google Gemini Live or OpenAI Realtime).
  - No audio data is recorded locally on the SD card or Flash memory.
- **Transport encryption:**
  - All communications with cloud providers use strong TLS 1.2 / 1.3 encryption with verification against official root CA certificates (`GoogleRoots.h` and `OpenAIRoots.h`).
- **Third-party providers and billing:**
  - Using cloud APIs may incur costs according to Google AI Studio or OpenAI pricing schedules. The user is solely responsible for monitoring their quotas and access costs.

---

### 3. Local Hardware Command Security (ToolRegistry)

- VoiceKit includes a secure hardware tool registry (`ToolRegistry`) and a deterministic dispatcher (`VoiceCommandDispatcher`).
- Each local command has an explicit security policy:
  - `READ_ONLY`: passive query with no hardware impact (e.g., reading temperature, status).
  - `WRITE`: non-critical modification (e.g., screen brightness, volume).
  - `SENSITIVE`: action with irreversible or critical hardware impact (e.g., factory reset, relay switching).
- **Mandatory rule (Invariant INV-08):** Any command marked `SENSITIVE` requires explicit confirmation (touch press or serial command `'c'`) before physical execution.

---

### 4. Precautions Before Sharing Compiled Firmware

- **Warning:** When compiling firmware with `secrets.h`, API keys and Wi-Fi credentials are embedded in the binary data sections (`firmware.bin` or `firmware.elf`).
- **Recommendation:** Never distribute a `firmware.bin` binary compiled with your own personal credentials. If you share a precompiled binary, ensure the user can configure their credentials separately or use an offline demonstration firmware (`LocalToolRegistryDemo` or `WakeWordFoundation`).

---

### 5. Reporting a Security Vulnerability

If you discover a security flaw or potential vulnerability in VoiceKit:

1. **Do not create a public issue on GitHub.**
2. Send a detailed report by email to the project maintainer:
   - **Contact:** `philippe@voxcore.org` or via the maintainer's GitHub profile [Philippe-AD](https://github.com/Philippe-AD).
3. Include in your message:
   - A precise description of the vulnerability.
   - Steps to reproduce the issue.
   - The potential impact on users or hardware.
4. A response will be sent within 48 hours to acknowledge receipt and coordinate the release of a fix.

[Passer en Français ↓](#français)

---

## Français

Le projet VoiceKit accorde une priorité absolue à la protection de la vie privée des utilisateurs finaux et à la sécurité des identifiants d'API utilisés sur microcontrôleur.

---

### 1. Gestion des Secrets & Clés d'API

#### 1.1 Modèle de configuration par `secrets.example.h`
- Aucun fichier de secrets réels ne doit être commité dans le dépôt Git.
- Tous les exemples utilisent un fichier modèle `secrets.example.h` contenant uniquement des valeurs factices (`VOTRE_WIFI_SSID`, `AIzaSy...`, `sk-proj...`).
- Les fichiers `secrets.h` créés localement par les développeurs sont systématiquement exclus par les règles du fichier `.gitignore`.

#### 1.2 Masquage dans les journaux série (Télémétrie Sécurisée)
- VoiceKit et l'ensemble de ses exemples officiels appliquent une politique stricte d'assainissement des journaux : **aucune clé d'API, mot de passe Wi-Fi ou token d'autorisation n'est imprimé sur le port série**.
- Les messages d'initialisation affichent exclusivement `Clé API : [CONFIGURÉE]` ou `[NON CONFIGURÉE]`.

#### 1.3 Exclusion absolue des clés API dans la persistance NVS (Invariant INV-10)
- Le gestionnaire de profils vocaux (`VoiceProfileManager` et `VoxCoreVoice`) sauvegarde les préférences de langue, de voix et de style dans la mémoire NVS de l'ESP32.
- **Les clés d'API ne sont JAMAIS stockées en mémoire NVS.** En cas d'analyse physique de la puce Flash, aucun secret cloud ne peut être extrait de la NVS.

---

### 2. Confidentialité des Flux Audio et Services Cloud

- **Nature des données transmises :**
  - En mode STT ou Conversation, les données audio captées par le microphone du M5Stack CoreS3 (PCM 16 kHz) sont diffusées en streaming vers le fournisseur cloud sélectionné (Google Gemini Live ou OpenAI Realtime).
  - Aucune donnée audio n'est enregistrée localement sur la carte SD ou la mémoire Flash.
- **Chiffrement du transport :**
  - Toutes les communications avec les fournisseurs cloud utilisent un chiffrement fort TLS 1.2 / 1.3 avec vérification des certificats d'autorité racine officiels (`GoogleRoots.h` et `OpenAIRoots.h`).
- **Fournisseurs tiers et facturation :**
  - L'utilisation des API cloud peut engendrer des coûts selon les grilles tarifaires de Google AI Studio ou d'OpenAI. L'utilisateur est seul responsable de la surveillance de ses quotas et coûts d'accès.

---

### 3. Sécurité des Commandes Matérielles Locales (ToolRegistry)

- VoiceKit intègre un registre d'outils matériels sécurisé (`ToolRegistry`) et un répartiteur déterministe (`VoiceCommandDispatcher`).
- Chaque commande locale dispose d'une politique de sécurité explicite :
  - `READ_ONLY` : consultation passive sans impact matériel (ex. lecture de température, statut).
  - `WRITE` : modification non critique (ex. luminosité d'écran, volume).
  - `SENSITIVE` : action à impact matériel irréversible ou critique (ex. réinitialisation, commutation de relais).
- **Règle impérative (Invariant INV-08) :** Toute commande marquée `SENSITIVE` exige une confirmation explicite (appui tactile ou commande série 'c') avant exécution physique.

---

### 4. Précautions Avant Partage de Firmware Compilé

- **Attention :** Lors de la compilation d'un firmware avec `secrets.h`, les clés d'API et identifiants Wi-Fi sont incorporés dans les sections de données du binaire (`firmware.bin` ou `firmware.elf`).
- **Recommandation :** Ne distribuez jamais un binaire `firmware.bin` compilé avec vos propres identifiants personnels. Si vous partagez un binaire pré-compilé, veillez à ce que l'utilisateur puisse configurer ses identifiants séparément ou utilisez un firmware de démonstration hors ligne (`LocalToolRegistryDemo` ou `WakeWordFoundation`).

---

### 5. Signalement d'une Vulnérabilité de Sécurité

Si vous découvrez une faille de sécurité ou une vulnérabilité potentielle dans VoiceKit :

1. **Ne créez pas d'issue publique sur GitHub.**
2. Envoyez un rapport détaillé par courriel au mainteneur du projet :
   - **Contact :** `philippe@voxcore.org` ou via le profil GitHub du mainteneur [Philippe-AD](https://github.com/Philippe-AD).
3. Incluez dans votre message :
   - La description précise de la vulnérabilité.
   - Les étapes pour reproduire le problème.
   - L'impact potentiel sur les utilisateurs ou le matériel.
4. Une réponse vous sera adressée sous 48 heures pour accuser réception et coordonner la publication d'un correctif.
