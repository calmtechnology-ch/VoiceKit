# Architecture — VoiceKit GettingStarted v0.1.0

This document explains how `GettingStarted` is structured and how it uses the public APIs of **VoiceKit v0.6.7.2** without adding unnecessary abstraction layers or duplicating audio/network state machines.

---

## 1. High-Level Overview

```text
+-------------------------------------------------------------------+
|                        M5Stack CoreS3                             |
|  320x240 IPS Touch (ILI9342C) | ES7210 Mics | AW88298 Speaker     |
+-------------------------------------------------------------------+
              |                        ^                 |
        Touch & Display          PCM 16 kHz / 24 kHz   Wi-Fi 2.4 GHz
              v                        |                 v
+---------------------------+  +------------------------------------+
|       AppUI (LVGL 9)      |  |        VoiceKit v0.6.7.2           |
|  - Header (title + conn)  |  |  - VoxCoreVoice (engine + audio)   |
|  - Center status card     |  |  - LiveSessionController (TLS WS)  |
|  - TALK/SEND + STOP btns  |  |  - VoiceInteractionController      |
+---------------------------+  |  - VoiceCaptureValidator (VAD)     |
              ^                +------------------------------------+
              |                                  ^
              +------- src/main.cpp -------------+
                 (wiring, state projection,
                  non-blocking loop, logs)
```

---

## 2. File Responsibilities

| File | Responsibility |
|---|---|
| `include/AppConfig.h` | Single place for all user-editable settings (language, model, voice, system prompt, VAD parameters, timeouts, volume, log level). |
| `include/secrets.example.h` | Template for `WIFI_SSID`, `WIFI_PASSWORD`, and `OPENAI_API_KEY`. Copied locally to `include/secrets.h` (Git-ignored). |
| `include/lv_conf.h` | Minimal LVGL 9 configuration (RGB565, 32 KB static pool, Montserrat fonts 12–24, only `obj`, `button`, and `label` widgets enabled). |
| `src/AppUI.h` / `src/AppUI.cpp` | Purely presentational LVGL 9 UI. Caches state and connectivity flags to avoid redundant redraws. |
| `src/main.cpp` | Hardware init (`M5.begin`, rotation `0`), LVGL 9 driver setup, VoiceKit wiring, pure state projection (`resolveUiState`), non-blocking `loop()`, and serial diagnostics. |

---

## 3. State Projection (No Competing Audio State Machine)

`GettingStarted` does **not** run a second audio state machine. Instead, `resolveUiState()` in `src/main.cpp` reads the real-time states of:

- `VoiceInteractionController::getState()` (`VoiceInteractionState`)
- `VoxCoreVoice::getState()` (`VoiceState`)
- `VoxCoreVoice::getSession().getState()` (`LiveSessionState`)
- `WiFi.status()`

and projects them directly onto the 9 screen states:

| UI State (`AppUiState`) | Source VoiceKit / Network Condition | On-Screen Instruction | Main Button | STOP Button |
|---|---|---|---|---|
| `INITIALIZING` | Before `s_voice.begin()` completes | `Starting...` | Disabled | Disabled |
| `WIFI_CONNECTING` | `DISABLED` + Wi-Fi not connected (initial boot) | `Connecting Wi-Fi...` | Disabled | Disabled |
| `AI_CONNECTING` | `DISABLED` + Wi-Fi connected, session connecting (initial boot) | `Connecting AI...` | Disabled | Disabled |
| `READY` | `VoiceInteractionState::READY` | `Tap TALK to start` | `TALK` (Enabled) | Disabled |
| `LISTENING` | `VoiceInteractionState::STARTING` or `LISTENING` | `Speak now` | `SEND` (Enabled) | Enabled |
| `PROCESSING` | `VoiceInteractionState::STOPPING_CAPTURE` or `PROCESSING` | `Please wait` | Disabled | Enabled |
| `SPEAKING` | `VoiceInteractionState::SPEAKING` | `AI is speaking` | Disabled | Enabled |
| `RECONNECTING` | `LiveSessionState::RECONNECTING`, `INTERRUPTING`, `RECOVERING`, or post-connection drop | `Reconnecting...` | Disabled | Disabled |
| `ERROR` | `VoiceInteractionState::ERROR_STATE` or `VoiceState::ERROR_STATE` | `Connection error` | `RETRY` (if Wi-Fi OK) / Disabled | Disabled |

---

## 4. Two-Click PTT, Local VAD, and STOP Flow

1. **First click (`TALK`):** `AppUI` calls `onTalkButtonPressed()` → `s_interaction.onTalkClick()`. `VoiceInteractionController` validates readiness, starts `VoiceCaptureValidator`, and calls `VoxCoreVoice::startListening()`.
2. **During listening:** VoiceKit's audio task streams 16 kHz PCM chunks and invokes `onAudioChunk`, which feeds chunk RMS values into `s_interaction.processAudioChunk()`.
3. **Second click (`SEND`):** `s_interaction.onTalkClick()` evaluates `VoiceCaptureValidator`:
   - **Valid speech:** calls `VoxCoreVoice::stopListening()` to commit the audio buffer and request an OpenAI Realtime response.
   - **Silence / brief noise:** calls `VoxCoreVoice::cancelListening()`, does **not** trigger an AI response, fires `onSilenceDetected()`, shows a brief `"No speech detected"` hint, and returns to `READY`.
4. **Priority `STOP`:** `onStopButtonPressed()` calls `s_interaction.triggerStop()`, which calls `cancelListening()` (if listening) and `VoxCoreVoice::stop()`. Audio playback and capture stop immediately while keeping the WebSocket session alive whenever possible.

---

## 5. Display & Memory Choices

- **Orientation:** CoreS3's ILI9342C display is natively `320x240` landscape at `M5.Display.setRotation(0)`.
- **LVGL buffer:** Single partial draw buffer of `320 × 20` pixels (`12.8 KB` in internal RAM), flushed via `M5.Display.setAddrWindow()` + `M5.Display.writePixels(..., true)` (RGB565 byte-swapped for ILI9342C).
- **No continuous animations:** Screen updates occur only on state/connection transitions or temporary hint expiration, keeping CPU and SPI bus usage minimal so real-time audio remains smooth.
