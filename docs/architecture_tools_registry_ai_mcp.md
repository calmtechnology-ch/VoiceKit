# Architecture: Local Tool Registry, AI Tool Calling, and MCP · Architecture : Registre Local d'Outils, Appel d'Outils IA et MCP

**[English](#english)** | **[Français](#français)**

---

## English

This document clarifies the fundamental architectural distinction between:
1. **The Local Tool Registry** — Native component introduced in **VoiceKit v0.6.4**.
2. **AI Tool Calling (*AI Function Calling / Tool Calling*)** — Future orchestration mechanism driven by a language model.
3. **MCP (*Model Context Protocol*)** — Client-server communication standard for AI agents.

> [!IMPORTANT]
> **Version notice (VoiceKit v0.6.4)**:
> This version implements **exclusively the Local Tool Registry**. It **does not implement** an embedded MCP server and **does not enable** automatic tool calls from Gemini Live or OpenAI Realtime. This strict separation guarantees stability, determinism, and zero regressions on the embedded M5Stack CoreS3 hardware.

---

### 1. Overview of the Three Layers

```mermaid
flowchart TD
    subgraph S3["Layer 3 — External Protocol"]
        MCP["Model Context Protocol (MCP)\n- JSON-RPC standard (stdio / SSE / WS)\n- Schema and resource negotiation\n- Designed for distributed agents / servers"]
    end

    subgraph S2["Layer 2 — Language Model (Remote)"]
        LLM["Generative AI / LLM\n(Gemini Live / OpenAI Realtime)\n- Natural language understanding\n- Decision to invoke a function\n- JSON argument generation"]
    end

    subgraph S1["Layer 1 — Deterministic Embedded Foundation (VoiceKit v0.6.4)"]
        TR["ToolRegistry (Local on ESP32-S3)\n- Typed registration (INT, FLOAT, BOOL, STR)\n- Strict bounds and type validation\n- Unknown argument rejection\n- Security policy (READ_ONLY, WRITE, SENSITIVE)\n- Anti-replay & expiring confirmation token\n- Re-entrancy protection (BUSY)\n- State events for UI\n- Controlled hardware execution"]
        HW["M5Stack CoreS3 Hardware\n(Display, Speaker, Power, Sensors)"]
    end

    LLM -.->|"Call suggestion (future)"| TR
    MCP -.->|"Protocol bridge (future)"| TR
    TR -->|"Validated & secure execution"| HW
```

---

### 2. The Local Tool Registry — v0.6.4

#### Role and Scope
The Local Tool Registry is a **100% embedded, autonomous, and deterministic** component residing in ESP32-S3 memory (`src/core/tools/`). It operates independently of any Wi-Fi network, voice provider, or AI model.

#### Responsibilities
- **Structured inventory**: Registration of commands with a unique identifier (e.g., `audio.set_volume`), readable description, and typed parameters.
- **Strict contractual validation**: Before any execution, verification of required parameters, type conformance (`INT`, `FLOAT`, `BOOLEAN`, `STRING`), min/max value bounds, and immediate rejection of unknown parameters (unless explicitly allowed).
- **3-level security policy**:
  - `READ_ONLY`: Read-only query without state alteration (e.g., `system.get_status`).
  - `WRITE`: State-modifying action allowed without confirmation (e.g., `audio.set_volume`).
  - `SENSITIVE`: Sensitive action requiring **mandatory explicit confirmation** (e.g., `system.factory_reset`).
- **Anti-replay and expiration protection**: Sensitive commands generate a unique timestamped token (`CONF-xxx`) with a configurable lifetime. Any already-consumed or expired token is strictly rejected.
- **Controlled application context**: Execution takes place in the main loop or via a non-blocking deferred mechanism — never inside a hardware interrupt, an audio callback, or a critical network task.
- **Event telemetry**: Ordered emission of events (`TOOL_REQUESTED`, `TOOL_STARTED`, `TOOL_COMPLETED`, `TOOL_FAILED`, `TOOL_CONFIRMATION_REQUIRED`) for clean decoupling from the user interface.

---

### 3. AI Tool Calling — Future Horizon

#### Role and Scope
AI tool calling (often called *Function Calling*) is the ability of a language model (such as Gemini 2.0 Live or OpenAI Realtime) to:
1. Receive the JSON description of available tools in its configuration.
2. Detect the user's intent to trigger an action from their speech.
3. Emit a structured frame (`ToolCall`) containing the function name and inferred arguments.

#### Integration with the Local Registry
The AI has **no direct execution authority** over the hardware. It is treated as an untrusted emitter:
- The AI may hallucinate nonexistent arguments, out-of-range values, or wrong types.
- The **Local Registry serves as a mandatory safeguard**: it intercepts the request, validates every parameter against strict specifications, checks permissions, and enforces user confirmation for any command classified as `SENSITIVE`.
- **In v0.6.4**: This automatic bridge is not yet enabled so that the local deterministic foundation can be validated first without depending on the remote API.

---

### 4. The MCP Protocol (*Model Context Protocol*) — Future Horizon

#### Role and Scope
The Model Context Protocol (MCP) is an open standard designed by Anthropic to unify how applications provide context (resources, tools, prompts) to AI models through a formalized client-server protocol (typically based on JSON-RPC 2.0).

#### Key Differences from the Local Registry

| Criterion | Local Registry (VoiceKit v0.6.4) | Model Context Protocol (MCP) |
|---|---|---|
| **Nature** | Native embedded C++ API for microcontroller | Client-server application communication protocol |
| **Execution target** | ESP32-S3 (FreeRTOS / Arduino, 320 KB RAM) | Local or remote servers (Node.js, Python, IPC) |
| **Exchange format** | In-memory C++ objects and types (`ToolArgs`, `ToolResult`) | Serialized JSON-RPC 2.0 messages |
| **Network / Transport** | None required (100% offline) | Requires a transport channel (stdio, SSE, WebSockets) |
| **Role** | Execute and validate deterministic hardware actions | Standardize tool catalog and context exchange |
| **v0.6.4 status** | **Implemented and tested** | **Not implemented (future)** |

In a future evolution of VoiceKit, an embedded MCP server or gateway bridge could expose the `ToolRegistry` catalog to an external MCP client, while `ToolRegistry` will always remain the local execution engine guaranteeing hardware safety.

---

### 5. Summary Comparison Matrix

| Feature | Local Registry (v0.6.4) | AI Tool Calling (Future) | MCP (Future) |
|---|---|---|---|
| **Offline execution** | **Yes** (100%) | No (requires LLM connection) | Depends on network topology |
| **Strict determinism** | **Yes** (C++ rules) | No (probabilistic / LLM) | Protocol-level |
| **Bounds validation** | **Yes** (min / max) | Declarative only | Declarative (JSON schemas) |
| **Sensitive confirmation** | **Yes** (anti-replay token) | Delegated to application | Delegated to client |
| **RAM consumption** | $< 4$ KB | Remote WebSocket buffers | Remote JSON-RPC stack |
| **VoiceKit v0.6.4 status** | **Available** | Prepared (foundation ready) | Not included |

[Passer en Français ↓](#français)

---

## Français

Ce document clarifie la distinction architecturale fondamentale entre :
1. **Le Registre Local d'Outils (*Local Tool Registry*)** — Composant natif introduit en **VoiceKit v0.6.4**.
2. **L'Appel d'Outils IA (*AI Function Calling / Tool Calling*)** — Mécanisme futur d'orchestration par modèle de langage.
3. **Le Protocole MCP (*Model Context Protocol*)** — Standard de communication client-serveur pour agents IA.

> [!IMPORTANT]
> **Avertissement de version (VoiceKit v0.6.4)** :
> Cette version implémente **exclusivement le Registre Local d'Outils**. Elle **n'implémente pas** de serveur MCP embarqué et **n'active pas** d'appels d'outils automatiques depuis Gemini Live ou OpenAI Realtime. Cette séparation stricte garantit la stabilité, le déterminisme et l'absence totale de régression sur le matériel embarqué M5Stack CoreS3.

---

### 1. Vue d'Ensemble des Trois Niveaux

```mermaid
flowchart TD
    subgraph S3["Niveau 3 — Protocole Externe"]
        MCP["Model Context Protocol (MCP)\n- Standard JSON-RPC (stdio / SSE / WS)\n- Négociation de schéma et ressources\n- Orienté agents distribués / serveurs"]
    end

    subgraph S2["Niveau 2 — Modèle de Langage (Distant)"]
        LLM["IA Générative / LLM\n(Gemini Live / OpenAI Realtime)\n- Compréhension du langage naturel\n- Décision d'appeler une fonction\n- Génération des arguments JSON"]
    end

    subgraph S1["Niveau 1 — Socle Embarqué Déterministe (VoiceKit v0.6.4)"]
        TR["ToolRegistry (Local sur ESP32-S3)\n- Enregistrement typé (INT, FLOAT, BOOL, STR)\n- Validation stricte des bornes et types\n- Rejet des arguments inconnus\n- Politique de sécurité (READ_ONLY, WRITE, SENSITIVE)\n- Jeton de confirmation anti-rejeu et expiration\n- Protection anti-réentrance (BUSY)\n- Événements d'état pour l'UI\n- Exécution matérielle contrôlée"]
        HW["Matériel M5Stack CoreS3\n(Écran, Haut-parleur, Alimentation, Capteurs)"]
    end

    LLM -.->|"Suggestion d'appel (futur)"| TR
    MCP -.->|"Pont de protocole (futur)"| TR
    TR -->|"Exécution validée & sécurisée"| HW
```

---

### 2. Le Registre Local d'Outils (*Local Tool Registry*) — v0.6.4

#### Rôle et Périmètre
Le Registre Local est un composant **100% embarqué, autonome et déterministe** résidant dans la mémoire de l'ESP32-S3 (`src/core/tools/`). Il fonctionne indépendamment de tout réseau Wi-Fi, de tout fournisseur vocal ou de tout modèle d'IA.

#### Responsabilités
- **Inventaire structuré** : Enregistrement de commandes avec identifiant unique (ex: `audio.set_volume`), description lisible et typage des paramètres.
- **Validation contractuelle stricte** : Avant toute exécution, vérification de la présence des paramètres requis, conformité des types (`INT`, `FLOAT`, `BOOLEAN`, `STRING`), respect des plages de valeurs minimales/maximales, et rejet immédiat des paramètres inconnus (sauf autorisation explicite).
- **Politique de sécurité à 3 niveaux** :
  - `READ_ONLY` : Consultation sans altération d'état (ex: `system.get_status`).
  - `WRITE` : Action modifiant l'état autorisée sans confirmation (ex: `audio.set_volume`).
  - `SENSITIVE` : Action sensible nécessitant une **confirmation explicite obligatoire** (ex: `system.factory_reset`).
- **Protection anti-rejeu et expiration** : Les commandes sensibles génèrent un jeton unique (`CONF-xxx`) horodaté avec une durée de vie configurable. Tout jeton déjà consommé ou expiré est formellement refusé.
- **Contexte applicatif contrôlé** : L'exécution a lieu dans la boucle principale ou via un mécanisme différé non bloquant, jamais dans une interruption matérielle, un callback audio ou une tâche réseau critique.
- **Télémétrie événementielle** : Émission ordonnée d'événements (`TOOL_REQUESTED`, `TOOL_STARTED`, `TOOL_COMPLETED`, `TOOL_FAILED`, `TOOL_CONFIRMATION_REQUIRED`) pour découplage avec l'interface utilisateur.

---

### 3. L'Appel d'Outils par l'IA (*AI Tool Calling*) — Horizon Futur

#### Rôle et Périmètre
L'appel d'outil par IA (souvent appelé *Function Calling*) est la capacité d'un modèle de langage (tel que Gemini 2.0 Live ou OpenAI Realtime) à :
1. Recevoir en configuration la description JSON des outils disponibles.
2. Détecter dans les propos de l'utilisateur l'intention de déclencher une action.
3. Émettre une trame structurée (`ToolCall`) contenant le nom de la fonction et les arguments inférés.

#### Articulation avec le Registre Local
L'IA ne possède **aucune autorité d'exécution directe** sur le matériel. Elle est considérée comme un émetteur non fiable :
- L'IA peut halluciner des arguments inexistants, des valeurs hors limites ou des types erronés.
- Le **Registre Local sert de garde-fou impératif** : il intercepte la demande, valide chaque paramètre selon les spécifications strictes, vérifie les autorisations et impose la confirmation de l'utilisateur pour toute commande classée `SENSITIVE`.
- **En v0.6.4** : Ce pont automatique n'est pas encore activé afin de valider préalablement le socle déterministe local sans dépendre de l'API distante.

---

### 4. Le Protocole MCP (*Model Context Protocol*) — Horizon Futur

#### Rôle et Périmètre
Le Model Context Protocol (MCP) est un standard ouvert conçu par Anthropic, visant à unifier la manière dont les applications fournissent du contexte (ressources, outils, invites) aux modèles d'IA via un protocole client-serveur formalisé (généralement basé sur JSON-RPC 2.0).

#### Différences Clés avec le Registre Local

| Critère | Registre Local (VoiceKit v0.6.4) | Model Context Protocol (MCP) |
|---|---|---|
| **Nature** | API C++ native embarquée pour microcontrôleur | Protocole applicatif de communication client-serveur |
| **Cible d'exécution** | ESP32-S3 (FreeRTOS / Arduino, 320 KB RAM) | Serveurs locaux ou distants (Node.js, Python, IPC) |
| **Format des échanges** | Objets et types C++ en mémoire (`ToolArgs`, `ToolResult`) | Messages sérialisés JSON-RPC 2.0 |
| **Réseau / Transport** | Aucun requis (100% hors ligne) | Nécessite un canal de transport (stdio, SSE, WebSockets) |
| **Rôle** | Exécuter et valider des actions matérielles déterministes | Standardiser l'échange de catalogue d'outils et de contexte |
| **Présence v0.6.4** | **Implémenté et testé** | **Non implémenté (futur)** |

Dans une future évolution de VoiceKit, un serveur MCP embarqué ou un pont passerelle pourrait exposer le catalogue d'`ToolRegistry` vers un client MCP externe, mais `ToolRegistry` restera toujours le moteur d'exécution local garant de la sécurité matérielle.

---

### 5. Matrice Comparative Synthétique

| Fonctionnalité | Registre Local (v0.6.4) | Appel d'Outil IA (Futur) | MCP (Futur) |
|---|---|---|---|
| **Exécution hors ligne** | **Oui** (100%) | Non (requiert connexion LLM) | Dépend de la topologie réseau |
| **Déterminisme strict** | **Oui** (règles C++) | Non (probabiliste / LLM) | Protocolaire |
| **Validation des bornes** | **Oui** (min / max) | Déclarative uniquement | Déclarative (schémas JSON) |
| **Confirmation sensible** | **Oui** (jeton anti-rejeu) | Déléguée à l'application | Déléguée au client |
| **Consommation RAM** | $< 4$ KB | Tampons WebSocket distants | Pile JSON-RPC distante |
| **Statut VoiceKit v0.6.4** | **Disponible** | Préparé (fondation prête) | Non inclus |
