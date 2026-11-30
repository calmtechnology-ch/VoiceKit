/**
 * @file main.cpp
 * @brief VoiceKit GettingStarted v0.1.0 — First Voice Conversation
 *
 * Official beginner example for M5Stack CoreS3 (ESP32-S3 + PSRAM) using
 * VoiceKit, OpenAI Realtime, LVGL 9, two-click Push-to-Talk (TALK -> SEND),
 * local speech validation (VAD), and immediate STOP interruption.
 *
 * All audio streaming, WebSocket TLS, Wi-Fi management, VAD validation,
 * and STOP cleanup are handled directly by VoiceKit's public components:
 *   - VoxCoreVoice               (audio HAL, Wi-Fi, OpenAI Realtime session)
 *   - VoiceInteractionController (two-click PTT, local VAD, timeouts, STOP)
 */

#include <Arduino.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <esp_heap_caps.h>

#if __has_include("secrets.h")
    #include "secrets.h"
#else
    #include "secrets.example.h"
#endif

#ifndef WIFI_SSID
    #define WIFI_SSID ""
#endif
#ifndef WIFI_PASSWORD
    #define WIFI_PASSWORD ""
#endif
#ifndef OPENAI_API_KEY
    #define OPENAI_API_KEY ""
#endif

#include <VoxCoreVoice.h>
#include <VoiceInteractionController.h>
#include <lvgl.h>

#include "AppConfig.h"
#include "AppUI.h"

// =============================================================================
// Logging Helpers (respects APP_LOG_LEVEL, never prints credentials)
// =============================================================================

#if APP_LOG_LEVEL >= 1
    #define LOG_INFO(fmt, ...) Serial.printf("[INFO] " fmt "\n", ##__VA_ARGS__)
#else
    #define LOG_INFO(fmt, ...) ((void)0)
#endif

#if APP_LOG_LEVEL >= 2
    #define LOG_DEBUG(fmt, ...) Serial.printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define LOG_DEBUG(fmt, ...) ((void)0)
#endif

#define LOG_ERR(fmt, ...) Serial.printf("[ERROR] " fmt "\n", ##__VA_ARGS__)

// =============================================================================
// Global VoiceKit & UI Instances
// =============================================================================

static VoxCoreVoice               s_voice;
static VoiceInteractionConfig     s_interactionConfig;
static VoiceInteractionController s_interaction(s_voice, s_interactionConfig);
static AppUI                      s_ui;

// LVGL 9 partial draw buffer in internal RAM (320 x 20 px RGB565 = 12.8 KB)
alignas(4) static uint8_t s_lvglDrawBuf[AppConfig::LVGL_BUFFER_PIXELS * sizeof(uint16_t)];

// Runtime tracking for diagnostics and UI projection
static bool     s_voiceStarted       = false;
static bool     s_hasEverConnectedAi = false;
static bool     s_lastWifiConnected  = false;
static bool     s_lastAiConnected    = false;
static uint32_t s_turnCounter        = 0;

// Lowest observed memory watermarks (updated throughout runtime)
static uint32_t s_minObservedSram  = UINT32_MAX;
static uint32_t s_minObservedPsram = UINT32_MAX;

// =============================================================================
// Memory Diagnostics
// =============================================================================

static void logMemorySnapshot(const char* tag) {
    uint32_t freeSram    = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
    uint32_t minFreeSram = heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL);
    uint32_t freePsram   = ESP.getFreePsram();
    uint32_t minPsram    = ESP.getMinFreePsram();

    if (freeSram < s_minObservedSram)   s_minObservedSram  = freeSram;
    if (freePsram < s_minObservedPsram) s_minObservedPsram = freePsram;

    LOG_INFO("[MEM][%s] SRAM free=%u B (min=%u B) | PSRAM free=%u B (min=%u B)",
             tag,
             static_cast<unsigned>(freeSram),
             static_cast<unsigned>(minFreeSram),
             static_cast<unsigned>(freePsram),
             static_cast<unsigned>(minPsram));
}

// =============================================================================
// LVGL 9 Hardware Driver Callbacks (M5Stack CoreS3 Display + Touch)
// =============================================================================

static void lvglDisplayFlush(lv_display_t* disp, const lv_area_t* area, uint8_t* pxMap) {
    uint32_t w = static_cast<uint32_t>(area->x2 - area->x1 + 1);
    uint32_t h = static_cast<uint32_t>(area->y2 - area->y1 + 1);
    // Direct SPI pixel write with RGB565 byte-swap for CoreS3 ILI9342C
    M5.Display.startWrite();
    M5.Display.setAddrWindow(area->x1, area->y1, w, h);
    M5.Display.writePixels(reinterpret_cast<const uint16_t*>(pxMap), w * h, true);
    M5.Display.endWrite();
    lv_display_flush_ready(disp);
}

static void lvglTouchRead(lv_indev_t* indev, lv_indev_data_t* data) {
    (void)indev;
    if (M5.Touch.getCount() > 0) {
        auto detail = M5.Touch.getDetail(0);
        if (detail.isPressed()) {
            data->state   = LV_INDEV_STATE_PRESSED;
            data->point.x = detail.x;
            data->point.y = detail.y;
            return;
        }
    }
    data->state = LV_INDEV_STATE_RELEASED;
}

static uint32_t lvglTickCallback() {
    return static_cast<uint32_t>(millis());
}

// =============================================================================
// Touch Button Handlers
// =============================================================================

static void onTalkButtonPressed() {
    // VoiceInteractionController handles debounce, 2-click toggle (TALK -> SEND),
    // and ERROR recovery without blocking the UI thread.
    LOG_INFO("[UI] TALK / SEND button tapped (interaction=%s)",
             voiceInteractionStateToString(s_interaction.getState()));
    s_interaction.onTalkClick();
}

static void onStopButtonPressed() {
    // Immediate, priority cancellation via VoiceKit's public API.
    // Stops capture or playback cleanly without forcing a session reconnect.
    LOG_INFO("[UI] STOP button tapped — cancelling active operation");
    s_interaction.triggerStop();
}

// =============================================================================
// Pure State Projection: VoiceKit Real States -> AppUiState
// =============================================================================
// Note: We do NOT create a second audio state machine. We read the live states
// of VoxCoreVoice, LiveSessionController, WiFi, and VoiceInteractionController
// and project them directly onto the 9 user-facing screen states.

static AppUiState resolveUiState(bool wifiOk, bool& outCanRetry) {
    outCanRetry = false;

    if (!s_voiceStarted) {
        return AppUiState::INITIALIZING;
    }

    VoiceInteractionState interState = s_interaction.getState();
    VoiceState            voiceState = s_voice.getState();
    LiveSessionState      sessState  = s_voice.getSession().getState();

    // Active interaction states take precedence
    switch (interState) {
        case VoiceInteractionState::STARTING:
        case VoiceInteractionState::LISTENING:
            return AppUiState::LISTENING;

        case VoiceInteractionState::STOPPING_CAPTURE:
        case VoiceInteractionState::PROCESSING:
            return AppUiState::PROCESSING;

        case VoiceInteractionState::SPEAKING:
            return AppUiState::SPEAKING;

        case VoiceInteractionState::INTERRUPTING:
        case VoiceInteractionState::RECOVERING:
            return AppUiState::RECONNECTING;

        case VoiceInteractionState::ERROR_STATE:
            outCanRetry = wifiOk;
            return AppUiState::ERROR;

        case VoiceInteractionState::READY:
            return AppUiState::READY;

        case VoiceInteractionState::DISABLED:
        default:
            break;
    }

    // When interaction is DISABLED, inspect VoiceKit's real connection states
    if (voiceState == VoiceState::ERROR_STATE || sessState == LiveSessionState::ERROR) {
        outCanRetry = wifiOk;
        return AppUiState::ERROR;
    }

    if (sessState == LiveSessionState::RECONNECTING) {
        return AppUiState::RECONNECTING;
    }

    if (!wifiOk || voiceState == VoiceState::CONNECTING_WIFI) {
        return s_hasEverConnectedAi ? AppUiState::RECONNECTING : AppUiState::WIFI_CONNECTING;
    }

    if (voiceState == VoiceState::CONNECTING_SERVICE || sessState == LiveSessionState::CONNECTING) {
        return s_hasEverConnectedAi ? AppUiState::RECONNECTING : AppUiState::AI_CONNECTING;
    }

    if (voiceState == VoiceState::DISCONNECTED || sessState == LiveSessionState::DISCONNECTED) {
        return s_hasEverConnectedAi ? AppUiState::RECONNECTING : AppUiState::AI_CONNECTING;
    }

    if (voiceState == VoiceState::UNINITIALIZED) {
        return AppUiState::INITIALIZING;
    }

    return AppUiState::AI_CONNECTING;
}

// =============================================================================
// Helper: Check for placeholder credentials (without ever logging secrets)
// =============================================================================

static void warnIfPlaceholderSecrets() {
    String ssid(WIFI_SSID);
    String key(OPENAI_API_KEY);
    if (ssid.isEmpty() || ssid == "YOUR_WIFI_SSID") {
        LOG_ERR("[CONFIG] Wi-Fi SSID is not configured! Copy include/secrets.example.h to include/secrets.h.");
    }
    if (key.isEmpty() || key.indexOf("YOUR_OPENAI_API_KEY") >= 0) {
        LOG_ERR("[CONFIG] OpenAI API key is not configured! Edit include/secrets.h before uploading.");
    }
}

// =============================================================================
// Arduino setup()
// =============================================================================

void setup() {
    // 1. Initialize M5Stack CoreS3 hardware (display, touch, ES7210 mic, AW88298 speaker)
    auto m5cfg = M5.config();
    M5.begin(m5cfg);

    Serial.begin(115200);
    delay(200);

    Serial.println();
    Serial.println("============================================================");
    Serial.printf("  %s v%s\n", APP_NAME, APP_VERSION);
    Serial.printf("  VoiceKit Library : %s\n", VOICEKIT_VERSION);
    Serial.println("  Target Hardware  : M5Stack CoreS3 (ESP32-S3 + PSRAM)");
    Serial.println("============================================================");

    // Configure CoreS3 IPS display in native 320x240 landscape (rotation 0)
    M5.Display.setRotation(AppConfig::SCREEN_ROTATION);
    M5.Display.waitDisplay();
    M5.Display.setBrightness(AppConfig::DISPLAY_BRIGHTNESS);
    M5.Display.fillScreen(TFT_BLACK);
    LOG_INFO("[HW] CoreS3 display initialized (%ux%u, rotation=%u)",
             static_cast<unsigned>(AppConfig::SCREEN_WIDTH),
             static_cast<unsigned>(AppConfig::SCREEN_HEIGHT),
             static_cast<unsigned>(AppConfig::SCREEN_ROTATION));

    logMemorySnapshot("BOOT");
    warnIfPlaceholderSecrets();

    // 2. Initialize LVGL 9 and build the GettingStarted interface
    lv_init();
    lv_tick_set_cb(lvglTickCallback);

    lv_display_t* disp = lv_display_create(AppConfig::SCREEN_WIDTH, AppConfig::SCREEN_HEIGHT);
    lv_display_set_buffers(disp, s_lvglDrawBuf, nullptr, sizeof(s_lvglDrawBuf), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(disp, lvglDisplayFlush);

    lv_indev_t* indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, lvglTouchRead);

    s_ui.begin(onTalkButtonPressed, onStopButtonPressed);
    lv_timer_handler(); // Render "Starting..." immediately
    LOG_INFO("[UI] LVGL 9 interface initialized");

    // 3. Configure VoiceKit's two-click PTT & local VAD controller
    s_interactionConfig.debounceMs              = AppConfig::BUTTON_DEBOUNCE_MS;
    s_interactionConfig.micTimeoutMs            = AppConfig::MIC_TIMEOUT_MS;
    s_interactionConfig.serverResponseTimeoutMs = AppConfig::SERVER_RESPONSE_TIMEOUT_MS;
    s_interactionConfig.minCaptureDurationMs    = AppConfig::MIN_CAPTURE_DURATION_MS;
    s_interactionConfig.minSpeechDurationMs     = AppConfig::MIN_SPEECH_DURATION_MS;
    s_interactionConfig.minConsecutiveSpeechMs  = AppConfig::MIN_CONSECUTIVE_SPEECH_MS;
    s_interactionConfig.speechThresholdFloorRms = AppConfig::SPEECH_THRESHOLD_FLOOR_RMS;
    s_interactionConfig.noiseMultiplier         = AppConfig::VAD_NOISE_MULTIPLIER;
    s_interactionConfig.noiseOffsetRms          = AppConfig::VAD_NOISE_OFFSET_RMS;
    s_interactionConfig.initialNoiseFloor       = AppConfig::VAD_INITIAL_NOISE_FLOOR;
    s_interaction.setConfig(s_interactionConfig);
    s_interaction.begin();

    // Observe interaction transitions, local VAD validation, and silence rejections
    s_interaction.onStateChanged([](VoiceInteractionState oldSt, VoiceInteractionState newSt) {
        LOG_INFO("[STATE] Interaction: %s -> %s",
                 voiceInteractionStateToString(oldSt),
                 voiceInteractionStateToString(newSt));
    });

    s_interaction.onCaptureValidated([](const VoiceCaptureMetrics& m) {
        if (m.isValid) {
            LOG_INFO("[VAD] Speech VALID (duration=%u ms, speech=%u ms, maxContig=%u ms, peak=%u, thr=%u)",
                     static_cast<unsigned>(m.captureDurationMs),
                     static_cast<unsigned>(m.cumulativeSpeechMs),
                     static_cast<unsigned>(m.maxConsecutiveSpeechMs),
                     static_cast<unsigned>(m.peakRms),
                     static_cast<unsigned>(m.speechThreshold));
        } else {
            LOG_INFO("[VAD] Capture REJECTED (%s) (duration=%u ms, speech=%u ms, peak=%u, thr=%u)",
                     m.rejectReason ? m.rejectReason : "UNKNOWN",
                     static_cast<unsigned>(m.captureDurationMs),
                     static_cast<unsigned>(m.cumulativeSpeechMs),
                     static_cast<unsigned>(m.peakRms),
                     static_cast<unsigned>(m.speechThreshold));
        }
    });

    s_interaction.onSilenceDetected([](const char* reason) {
        LOG_INFO("[VAD] No speech sent to AI (reason=%s) — returning to READY",
                 reason ? reason : "SILENCE");
#if APP_LANGUAGE_FR
        s_ui.showHint("Aucune parole detectee", millis(), AppConfig::HINT_DISPLAY_DURATION_MS);
#else
        s_ui.showHint("No speech detected", millis(), AppConfig::HINT_DISPLAY_DURATION_MS);
#endif
    });

    // 4. Configure VoiceKit for OpenAI Realtime voice conversation
    VoiceKitConfig vConfig;
    vConfig.provider                = VoiceProviderType::OPENAI;
    vConfig.apiKey                  = OPENAI_API_KEY;
    vConfig.openAiApiKey            = OPENAI_API_KEY;
    vConfig.model                   = AppConfig::OPENAI_MODEL;
    vConfig.voice                   = AppConfig::OPENAI_VOICE;
    vConfig.language                = AppConfig::CONVERSATION_LANGUAGE;
    vConfig.wifiMode                = WiFiMode::MANAGED_WIFI;
    vConfig.wifiSSID                = WIFI_SSID;
    vConfig.wifiPassword            = WIFI_PASSWORD;
    vConfig.enableFastConnect       = true;
    vConfig.volume                  = AppConfig::AUDIO_VOLUME;
    vConfig.enableConversation      = true;
    vConfig.conversationInstruction = AppConfig::SYSTEM_PROMPT;

    LOG_INFO("[VOICE] Provider=OPENAI | Model=%s | Voice=%s | Lang=%s | Vol=%u%%",
             AppConfig::OPENAI_MODEL,
             AppConfig::OPENAI_VOICE,
             AppConfig::CONVERSATION_LANGUAGE,
             static_cast<unsigned>(AppConfig::AUDIO_VOLUME));

    // 5. Connect VoiceKit callbacks to VoiceInteractionController and serial logs
    // Audio chunks run on the audio FreeRTOS task: keep this callback tiny and non-blocking.
    s_voice.onAudioChunk([](const int16_t* samples, size_t count, uint32_t rms) {
        s_interaction.processAudioChunk(samples, count, rms);
    });

    s_voice.onReady([]() {
        s_hasEverConnectedAi = true;
        LOG_INFO("[AI] OpenAI Realtime session READY");
        logMemorySnapshot("AI_READY");
        s_interaction.notifyReady();
    });

    s_voice.onStateChanged([](VoiceState st) {
        LOG_DEBUG("[VOICE] Engine state -> %s", voiceStateToString(st));
        s_interaction.notifyVoiceStateChanged(st);
    });

    s_voice.onListeningStarted([]() {
        LOG_INFO("[CAPTURE] Microphone capture STARTED");
        s_interaction.notifyListeningStarted();
    });

    s_voice.onListeningFinished([]() {
        LOG_INFO("[CAPTURE] Microphone capture FINISHED");
        s_interaction.notifyListeningFinished();
    });

    s_voice.onSpeechStarted([]() {
        LOG_INFO("[RESPONSE] AI audio playback STARTED");
        s_interaction.notifySpeechStarted();
    });

    s_voice.onSpeechFinished([]() {
        s_turnCounter++;
        LOG_INFO("[RESPONSE] AI audio playback FINISHED (turn #%u)",
                 static_cast<unsigned>(s_turnCounter));
        logMemorySnapshot("TURN_END");
        s_interaction.notifySpeechFinished();
    });

    s_voice.onError([](const String& err) {
        LOG_ERR("[VOICE] %s", err.c_str());
        s_interaction.notifyError(err);
    });

    // 6. Start VoiceKit (begins managed Wi-Fi and OpenAI Realtime connection)
    if (!s_voice.begin(vConfig)) {
        LOG_ERR("[MAIN] VoiceKit begin() failed: %s", s_voice.getLastError().c_str());
        s_interaction.notifyError(s_voice.getLastError());
    } else {
        s_voiceStarted = true;
        LOG_INFO("[MAIN] VoiceKit started — connecting to Wi-Fi and OpenAI...");
    }
}

// =============================================================================
// Arduino loop() — Fully Non-Blocking
// =============================================================================

void loop() {
    M5.update();
    uint32_t nowMs = millis();

    // 1. Advance VoiceKit and the two-click interaction controller
    s_voice.update();
    s_interaction.update(nowMs);

    // 2. Monitor Wi-Fi and OpenAI session connectivity (periodic)
    static uint32_t s_lastConnPollMs = 0;
    if (nowMs - s_lastConnPollMs >= AppConfig::CONNECTION_POLL_MS) {
        s_lastConnPollMs = nowMs;

        bool wifiOk = (WiFi.status() == WL_CONNECTED);
        bool aiOk   = (s_voice.getSession().getState() == LiveSessionState::CONNECTED);

        if (wifiOk != s_lastWifiConnected) {
            s_lastWifiConnected = wifiOk;
            if (wifiOk) {
                LOG_INFO("[WIFI] Connected (IP=%s, RSSI=%d dBm)",
                         WiFi.localIP().toString().c_str(),
                         WiFi.RSSI());
            } else {
                LOG_INFO("[WIFI] Disconnected — waiting for automatic recovery");
            }
        }

        if (aiOk != s_lastAiConnected) {
            s_lastAiConnected = aiOk;
            if (aiOk) {
                LOG_INFO("[AI] Session connected");
            } else if (s_hasEverConnectedAi) {
                LOG_INFO("[AI] Session disconnected — recovering");
            }
        }

        s_ui.setConnectionStatus(wifiOk, aiOk);
    }

    // 3. Project VoiceKit's live state onto the LVGL 9 screen
    bool canRetry = false;
    AppUiState uiState = resolveUiState(WiFi.status() == WL_CONNECTED, canRetry);
    s_ui.setState(uiState, canRetry);
    s_ui.update(nowMs);

    // 4. Periodic memory diagnostics
    static uint32_t s_lastMemLogMs = 0;
    if (nowMs - s_lastMemLogMs >= AppConfig::MEMORY_LOG_INTERVAL_MS) {
        s_lastMemLogMs = nowMs;
        logMemorySnapshot("PERIODIC");
    }

    // 5. Render LVGL 9 and yield briefly to FreeRTOS tasks
    lv_timer_handler();
    delay(5);
}
