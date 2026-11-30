# Changelog — VoiceKit GettingStarted

All notable changes to the `examples/GettingStarted` example are documented in this file.

## [0.1.0] — Initial Release (First Voice Conversation)

### Added
- Official beginner example for **M5Stack CoreS3** targeting **VoiceKit v0.6.7.2** and **OpenAI Realtime**.
- Minimal, high-contrast **LVGL 9** touchscreen interface (320×240 landscape, rotation `0`, zero scrolling, zero continuous animations) in `src/AppUI.h` and `src/AppUI.cpp`.
- Two-click Push-to-Talk (`TALK` → `SEND`) with local speech validation (VAD) and priority `STOP` interruption powered directly by VoiceKit's `VoxCoreVoice` and `VoiceInteractionController`.
- Direct UI projection of real VoiceKit states (`INITIALIZING`, `WIFI_CONNECTING`, `AI_CONNECTING`, `READY`, `LISTENING`, `PROCESSING`, `SPEAKING`, `RECONNECTING`, `ERROR`).
- Centralized configuration in `include/AppConfig.h` (English default + one-flag French preset, model, voice, system prompt, VAD thresholds, microphone timeout, logging level).
- Credential template in `include/secrets.example.h` with `include/secrets.h` excluded via `.gitignore`.
- Structured serial diagnostics including SRAM/PSRAM availability and minimum observed watermarks, with zero secret exposure.
- Complete documentation set: `README.md`, `docs/ARCHITECTURE.md`, `docs/HARDWARE_TESTS.md`, `docs/TROUBLESHOOTING.md`, and `docs/INSTRUCTABLES.md`.
