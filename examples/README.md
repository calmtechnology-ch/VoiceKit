# Examples Catalog · Catalogue Pédagogique des Exemples — VoiceKit v0.6.7.2

**[English](#english)** | **[Français](#français)**

---

## English

This directory contains the **12 official examples** of VoiceKit (11 PlatformIO projects and 1 Arduino IDE example), organized in progressive order of discovery for **M5Stack CoreS3**.

> **How to get started?** For all examples requiring Internet access, copy `include/secrets.example.h` to `include/secrets.h` in the example's folder, fill in your 2.4 GHz Wi-Fi credentials and API key, then run `pio run -t upload`. See the **[Quick Start Guide](../docs/QUICK_START.md)**.

---

### Which Entry Point Should You Choose: `VoiceKit.h` or `VoxCoreVoice.h`?

In the VoiceKit library, two public headers coexist without redundancy:

- **`<VoiceKit.h>` (recommended for any new project)**: high-level, unified facade. It delegates to the internal `VoxCoreVoice` engine while providing a simplified API for TTS (`say`), STT (`listen`), continuous listening, conversation, Wake Word, and voice profiles.
- **`<VoxCoreVoice.h>` (direct engine / advanced use)**: used directly by several historical examples and by low-level integrations with `VoiceInteractionController` or `IntegratedVoicePipeline` (also accessible via `VoiceKit::getEngine()`).

Both headers are stable, maintained public APIs. For a new, simple application project, start with `<VoiceKit.h>`.

---

### Level 1 — Beginner

Ideal for verifying your hardware and performing your first voice interaction step by step.

| Example | Main Function | Provider | Interface | Extra Hardware | Internet | Difficulty | Validation Status | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`MinimalTTS`](MinimalTTS/) | Make the CoreS3 speak (24 kHz TTS speech synthesis) | Google Gemini Live | M5GFX + Serial | None | Yes | Beginner | PlatformIO build validated (`v0.6.7.2`) | [README](MinimalTTS/README.md) |
| [`MinimalSTT`](MinimalSTT/) | Recognize speech via Push-to-Talk (16 kHz STT) | Google Gemini Live | M5GFX + Serial | None | Yes | Beginner | PlatformIO build validated (`v0.6.7.2`) | [README](MinimalSTT/README.md) |
| [`MinimalConversation`](MinimalConversation/) | First bidirectional voice conversation | Google Gemini Live | M5GFX + Serial | None | Yes | Beginner | PlatformIO build validated (`v0.6.7.2`) | [README](MinimalConversation/README.md) |
| [`TwoClickConversationLVGL`](TwoClickConversationLVGL/) | Two-click touch PTT conversation (`PARLER` / `TERMINER`), local VAD validation, and `STOP` button | OpenAI Realtime *(default)* & Google Gemini Live *(configurable)* | LVGL 9 + M5GFX + Serial | None | Yes | Beginner | PlatformIO build validated (`v0.6.7.2`); 8/8 CoreS3 MAT validated in v0.6.7.1 | [README](TwoClickConversationLVGL/README.md) |

---

### Level 2 — Intermediate

To use OpenAI Realtime, customize voices/languages, diagnose the system, or test the offline wake word.

| Example | Main Function | Provider | Interface | Extra Hardware | Internet | Difficulty | Validation Status | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`OpenAIConversationLVGL`](OpenAIConversationLVGL/) | Real-time conversation with OpenAI Realtime and LVGL 9 touch interface | OpenAI Realtime | LVGL 9 + Serial | None | Yes | Intermediate | PlatformIO build validated (`v0.6.7.2`) | [README](OpenAIConversationLVGL/README.md) |
| [`VoiceSettingsDemo`](VoiceSettingsDemo/) | Multilingual selection, voice profiles (20 voices), and NVS persistence | Google Gemini Live & OpenAI Realtime | LVGL 9 + M5GFX + Serial | None | Yes | Intermediate | PlatformIO build validated (`v0.6.7.2`) | [README](VoiceSettingsDemo/README.md) |
| [`VoiceDiagnostics`](VoiceDiagnostics/) | Telemetry, latency, and system diagnostics dashboard | Google Gemini Live | M5GFX + Serial | None | Yes | Intermediate | PlatformIO build validated (`v0.6.7.2`) | [README](VoiceDiagnostics/README.md) |
| [`WakeWordFoundation`](WakeWordFoundation/) | Local offline detection of the wake word "Bonjour ESP" (WakeNet 9) *(experimental)* | Offline (ESP-SR WakeNet) | Serial | None | No | Intermediate | PlatformIO build validated (`v0.6.7.2`) | [README](WakeWordFoundation/README.md) |

---

### Level 3 — Advanced

Complete architectures combining voice pipeline, secure local commands, or hands-free wake-up.

| Example | Main Function | Provider | Interface | Extra Hardware | Internet | Difficulty | Validation Status | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`IntegratedVoiceDemo`](IntegratedVoiceDemo/) | Complete orchestrator (`IntegratedVoicePipeline`): listening, local commands, sensitive confirmation, AI, and TTS | Google Gemini Live & OpenAI Realtime | LVGL 9 + M5GFX + Serial | None | Yes | Advanced | PlatformIO build validated (`v0.6.7.2`); 19/20 CoreS3 scenarios validated in v0.6.6.2 | [README](IntegratedVoiceDemo/README.md) |
| [`WakeWordConversation`](WakeWordConversation/) | Full hands-free cycle: local wake word → cloud conversation → return to standby *(experimental)* | Google Gemini Live & OpenAI Realtime | M5GFX + Serial | None | Yes | Advanced | PlatformIO build validated (`v0.6.7.2`) | [README](WakeWordConversation/README.md) |
| [`LocalToolRegistryDemo`](LocalToolRegistryDemo/) | Offline secure local hardware tool registry (`ToolRegistry`: `READ_ONLY`, `WRITE`, `SENSITIVE`) | Offline (no cloud) | M5GFX + Serial | None | No | Advanced | PlatformIO build validated (`v0.6.7.2`) | [README](LocalToolRegistryDemo/README.md) |

---

### Arduino IDE Section

| Example | Main Function | Provider | Interface | Extra Hardware | Internet | Difficulty | Validation Status | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`MinimalTTS_Arduino`](MinimalTTS_Arduino/) | Standalone TTS speech synthesis in Arduino IDE sketch format (`.ino`) | Google Gemini Live | M5GFX + Serial | None | Yes | Beginner (Arduino IDE) | Structure and documentation validated; Arduino CLI build not executed automatically (`NOT TESTED`) | [README](MinimalTTS_Arduino/README.md) |

> **Tip:** For any project going beyond a simple TTS test (especially with LVGL 9 or WakeNet), **PlatformIO** remains the officially recommended environment.

[Passer en Français ↓](#français)

---

## Français

Ce répertoire contient les **12 exemples officiels** de VoiceKit (11 projets PlatformIO et 1 exemple Arduino IDE), organisés par ordre progressif de découverte pour **M5Stack CoreS3**.

> **Comment démarrer ?** Pour tous les exemples nécessitant Internet, copiez `include/secrets.example.h` en `include/secrets.h` dans le dossier de l'exemple, renseignez votre Wi-Fi 2.4 GHz et votre clé API, puis lancez `pio run -t upload`. Voir le **[Guide de démarrage rapide](../docs/QUICK_START.md)**.

---

### Quel point d'entrée choisir : `VoiceKit.h` ou `VoxCoreVoice.h` ?

Dans la bibliothèque VoiceKit, deux en-têtes publics coexistent sans redondance :

- **`<VoiceKit.h>` (recommandé pour tout nouveau projet)** : façade haut niveau et unifiée. Elle délègue au moteur interne `VoxCoreVoice` tout en offrant une API simplifiée pour le TTS (`say`), le STT (`listen`), l'écoute continue, la conversation, le Wake Word et les profils vocaux.
- **`<VoxCoreVoice.h>` (moteur direct / usage avancé)** : utilisé directement par plusieurs exemples historiques et par les intégrations bas niveau avec `VoiceInteractionController` ou `IntegratedVoicePipeline` (accessible aussi depuis `VoiceKit::getEngine()`).

Les deux en-têtes sont des API publiques stables et maintenues. Pour un nouveau projet applicatif simple, commencez par `<VoiceKit.h>`.

---

### Niveau 1 — Débutant

Idéal pour vérifier votre matériel et réaliser votre première interaction vocale étape par étape.

| Exemple | Fonction principale | Fournisseur | Interface | Matériel suppl. | Internet | Difficulté | État de validation | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`MinimalTTS`](MinimalTTS/) | Faire parler le CoreS3 (synthèse vocale TTS 24 kHz) | Google Gemini Live | M5GFX + Série | Aucun | Oui | Débutant | Compilation PlatformIO validée (`v0.6.7.2`) | [README](MinimalTTS/README.md) |
| [`MinimalSTT`](MinimalSTT/) | Reconnaître la parole en Push-to-Talk (STT 16 kHz) | Google Gemini Live | M5GFX + Série | Aucun | Oui | Débutant | Compilation PlatformIO validée (`v0.6.7.2`) | [README](MinimalSTT/README.md) |
| [`MinimalConversation`](MinimalConversation/) | Première conversation vocale bidirectionnelle | Google Gemini Live | M5GFX + Série | Aucun | Oui | Débutant | Compilation PlatformIO validée (`v0.6.7.2`) | [README](MinimalConversation/README.md) |
| [`TwoClickConversationLVGL`](TwoClickConversationLVGL/) | Conversation tactile PTT à 2 clics (`PARLER` / `TERMINER`), validation VAD locale et bouton `STOP` | OpenAI Realtime *(défaut)* & Google Gemini Live *(configurable)* | LVGL 9 + M5GFX + Série | Aucun | Oui | Débutant | Compilation PlatformIO validée (`v0.6.7.2`) ; 8/8 MAT CoreS3 validés en v0.6.7.1 | [README](TwoClickConversationLVGL/README.md) |

---

### Niveau 2 — Intermédiaire

Pour utiliser OpenAI Realtime, personnaliser les voix/langues, diagnostiquer le système ou tester le mot de réveil hors ligne.

| Exemple | Fonction principale | Fournisseur | Interface | Matériel suppl. | Internet | Difficulté | État de validation | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`OpenAIConversationLVGL`](OpenAIConversationLVGL/) | Conversation temps réel avec OpenAI Realtime et interface tactile LVGL 9 | OpenAI Realtime | LVGL 9 + Série | Aucun | Oui | Intermédiaire | Compilation PlatformIO validée (`v0.6.7.2`) | [README](OpenAIConversationLVGL/README.md) |
| [`VoiceSettingsDemo`](VoiceSettingsDemo/) | Sélection multilingue, profils vocaux (20 voix) et persistance NVS | Google Gemini Live & OpenAI Realtime | LVGL 9 + M5GFX + Série | Aucun | Oui | Intermédiaire | Compilation PlatformIO validée (`v0.6.7.2`) | [README](VoiceSettingsDemo/README.md) |
| [`VoiceDiagnostics`](VoiceDiagnostics/) | Tableau de bord de télémétrie, latences et diagnostics système | Google Gemini Live | M5GFX + Série | Aucun | Oui | Intermédiaire | Compilation PlatformIO validée (`v0.6.7.2`) | [README](VoiceDiagnostics/README.md) |
| [`WakeWordFoundation`](WakeWordFoundation/) | Détection locale hors ligne du mot de réveil « Bonjour ESP » (WakeNet 9) *(expérimental)* | Hors ligne (ESP-SR WakeNet) | Série | Aucun | Non | Intermédiaire | Compilation PlatformIO validée (`v0.6.7.2`) | [README](WakeWordFoundation/README.md) |

---

### Niveau 3 — Avancé

Architectures complètes combinant pipeline vocal, commandes locales sécurisées ou réveil mains libres.

| Exemple | Fonction principale | Fournisseur | Interface | Matériel suppl. | Internet | Difficulté | État de validation | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`IntegratedVoiceDemo`](IntegratedVoiceDemo/) | Orchestrateur complet (`IntegratedVoicePipeline`) : écoute, commandes locales, confirmation sensible, IA et TTS | Google Gemini Live & OpenAI Realtime | LVGL 9 + M5GFX + Série | Aucun | Oui | Avancé | Compilation PlatformIO validée (`v0.6.7.2`) ; 19/20 scénarios CoreS3 validés en v0.6.6.2 | [README](IntegratedVoiceDemo/README.md) |
| [`WakeWordConversation`](WakeWordConversation/) | Cycle mains libres complet : mot de réveil local → conversation cloud → retour en veille *(expérimental)* | Google Gemini Live & OpenAI Realtime | M5GFX + Série | Aucun | Oui | Avancé | Compilation PlatformIO validée (`v0.6.7.2`) | [README](WakeWordConversation/README.md) |
| [`LocalToolRegistryDemo`](LocalToolRegistryDemo/) | Registre local d'outils matériels sécurisés (`ToolRegistry` : `READ_ONLY`, `WRITE`, `SENSITIVE`) hors ligne | Hors ligne (aucun cloud) | M5GFX + Série | Aucun | Non | Avancé | Compilation PlatformIO validée (`v0.6.7.2`) | [README](LocalToolRegistryDemo/README.md) |

---

### Rubrique Arduino IDE

| Exemple | Fonction principale | Fournisseur | Interface | Matériel suppl. | Internet | Difficulté | État de validation | Documentation |
|---|---|---|---|---|---|---|---|---|
| [`MinimalTTS_Arduino`](MinimalTTS_Arduino/) | Synthèse vocale TTS autonome au format sketch Arduino IDE (`.ino`) | Google Gemini Live | M5GFX + Série | Aucun | Oui | Débutant (Arduino IDE) | Structure et documentation validées ; compilation Arduino CLI non exécutée automatiquement (`NOT TESTED`) | [README](MinimalTTS_Arduino/README.md) |

> **Conseil :** Pour tout projet dépassant un test TTS simple (notamment avec LVGL 9 ou WakeNet), **PlatformIO** reste l'environnement officiellement recommandé.
