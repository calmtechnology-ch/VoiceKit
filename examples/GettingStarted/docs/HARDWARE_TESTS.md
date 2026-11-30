# Hardware Validation Plan — VoiceKit GettingStarted v0.1.0

This document defines the physical validation test suite for **VoiceKit GettingStarted v0.1.0** on a real **M5Stack CoreS3**.

> **Important:** A successful PlatformIO compilation does **not** constitute hardware validation. Every scenario below must be executed physically on a real M5Stack CoreS3 and verified via both the touchscreen UI and the `115200` baud serial monitor before marking it `PASS`.

---

## 1. Test Environment

| Item | Value |
|---|---|
| Target board | M5Stack CoreS3 (ESP32-S3 + PSRAM) |
| VoiceKit library version | `v0.6.7.2` |
| Example version | `GettingStarted v0.1.0` |
| AI provider | OpenAI Realtime (`gpt-realtime-2.1-mini`, voice `alloy`) |
| Serial monitor | `115200` baud (`pio device monitor`) |
| Test date | *To be filled during hardware test* |
| Tester | *To be filled during hardware test* |

---

## 2. Hardware Test Matrix

| ID | Test | Action / Procedure | Expected Result | Status | Notes |
|---|---|---|---|---|---|
| **GS-01** | Boot & Initialization | Power on or reset the CoreS3 with USB serial monitor attached. | Clean initialization: banner prints app v0.1.0 + VoiceKit v0.6.7.2, display is 320×240 landscape, initial SRAM/PSRAM snapshot logged, screen shows `Starting...`. | `NOT TESTED` | |
| **GS-02** | Wi-Fi Connection | Wait for Wi-Fi connection using valid 2.4 GHz credentials in `include/secrets.h`. | Screen shows `Connecting Wi-Fi...` then header dot turns amber (`Wi-Fi`), serial logs `[WIFI] Connected (IP=..., RSSI=...)` without printing password. | `NOT TESTED` | |
| **GS-03** | OpenAI Connection | Wait for OpenAI Realtime WebSocket TLS handshake and setup completion. | Screen transitions `Connecting AI...` → `READY` (`Tap TALK to start`), header shows green `Online`, `TALK` enabled, `STOP` disabled, serial logs `[AI] OpenAI Realtime session READY`. | `NOT TESTED` | |
| **GS-04** | First Conversation | Tap `TALK`, speak a clear question (e.g., *"Hello, what is the capital of Switzerland?"*), tap `SEND`. | State transitions `LISTENING` (`Speak now`, button `SEND`) → `PROCESSING` (`Please wait`) → `SPEAKING` (`AI is speaking`) → `READY`; audible clear reply from speaker. | `NOT TESTED` | |
| **GS-05** | Second Conversation | Immediately after GS-04 returns to `READY`, tap `TALK`, ask a follow-up question, tap `SEND`. | Normal second turn with valid VAD log and clean audio playback; turn counter increments (`turn #2`). | `NOT TESTED` | |
| **GS-06** | Silent Capture | Tap `TALK`, remain completely silent for 2–3 seconds, tap `SEND`. | Local VAD rejects capture (`[VAD] Capture REJECTED`), brief `"No speech detected"` hint appears, no AI response is triggered, device returns cleanly to `READY`. | `NOT TESTED` | |
| **GS-07** | Brief Noise | Tap `TALK`, make a short tap/click sound (< 120 ms) on the desk or casing, wait 1 s, tap `SEND`. | Local VAD rejects capture (`BRIEF_NOISE` or `LOW_ENERGY`), no AI response triggered, device returns to `READY`. | `NOT TESTED` | |
| **GS-08** | STOP During Listening | Tap `TALK`, start speaking, then tap `STOP` instead of `SEND`. | Capture is cancelled immediately, no AI response is triggered, device returns to `READY` without forcing a full Wi-Fi/AI reconnect. | `NOT TESTED` | |
| **GS-09** | STOP During Response | Ask a question that produces a multi-sentence reply; while `SPEAKING`, tap `STOP`. | Speaker audio stops immediately, playback resources are cleaned up, device returns to `READY` without systematic reconnection. | `NOT TESTED` | |
| **GS-10** | Conversation After STOP | Immediately after GS-09 returns to `READY`, tap `TALK`, ask a new question, tap `SEND`. | Normal voice conversation works cleanly with no stale audio from the cancelled turn. | `NOT TESTED` | |
| **GS-11** | Rapid Taps | Tap `TALK` rapidly 3–4 times in under 500 ms. | Debounce and state guards prevent double capture or crash; system stays in a coherent state. | `NOT TESTED` | |
| **GS-12** | Microphone Timeout | Tap `TALK` and do not tap `SEND` or `STOP` for > 15 seconds (stay silent). | Watchdog expires at `MIC_TIMEOUT_MS` (15 s), VAD rejects silent capture, device returns cleanly to `READY`. | `NOT TESTED` | |
| **GS-13** | Wi-Fi Disconnection | Disable the Wi-Fi hotspot/router while the device is `READY`. | Header turns `Offline` (red), screen shows `Reconnecting...` (or `Connection error`), `TALK` button is disabled so no broken capture can start. | `NOT TESTED` | |
| **GS-14** | Automatic Reconnection | Re-enable the Wi-Fi hotspot/router after GS-13. | CoreS3 reconnects to Wi-Fi and OpenAI Realtime automatically, header returns to green `Online`, screen returns to `READY`, next voice turn succeeds. | `NOT TESTED` | |
| **GS-15** | Ten Consecutive Conversations | Perform 10 complete voice turns back-to-back while monitoring `[MEM][TURN_END]` serial logs. | All 10 turns succeed cleanly; no audio degradation, UI freeze, or obvious SRAM/PSRAM leak across turns. | `NOT TESTED` | |

---

## 3. Memory Tracking Table (For GS-15)

Record the `[MEM]` serial lines observed during physical testing:

| Checkpoint | Free SRAM (B) | Min SRAM (B) | Free PSRAM (B) | Min PSRAM (B) |
|---|---|---|---|---|
| `BOOT` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` |
| `AI_READY` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` |
| `TURN_END #1` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` |
| `TURN_END #5` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` |
| `TURN_END #10` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` | `NOT TESTED` |
