#pragma once

#include <stdint.h>
#include <stddef.h>

/**
 * @file AppConfig.h
 * @brief Centralized configuration for VoiceKit GettingStarted v0.1.0.
 *
 * Edit the settings in this file to customize the assistant language,
 * OpenAI Realtime model and voice, system prompt, capture sensitivity,
 * timeouts, and serial log verbosity.
 */

// =============================================================================
// 1. Application Identity
// =============================================================================

#define APP_NAME    "VoiceKit GettingStarted"
#define APP_VERSION "0.1.0"

// =============================================================================
// 2. Language Preset (0 = English [default], 1 = French)
// =============================================================================
// Set APP_LANGUAGE_FR to 1 to switch both the conversation language and
// on-screen labels to French.
#ifndef APP_LANGUAGE_FR
#define APP_LANGUAGE_FR 0
#endif

// =============================================================================
// 3. Serial Logging Level
// =============================================================================
//   0 = Errors only
//   1 = Info (lifecycle, state transitions, capture, memory) [default]
//   2 = Verbose (includes detailed VAD metrics and periodic memory stats)
#ifndef APP_LOG_LEVEL
#define APP_LOG_LEVEL 1
#endif

namespace AppConfig {

    // =========================================================================
    // Display & Hardware (M5Stack CoreS3 — 320x240 IPS landscape)
    // =========================================================================
    // Note: On CoreS3 (ILI9342C), native landscape 320x240 is rotation 0.
    // Do NOT use rotation 1 (that rotates to 240x320 portrait).
    constexpr uint32_t SCREEN_WIDTH       = 320;
    constexpr uint32_t SCREEN_HEIGHT      = 240;
    constexpr uint8_t  SCREEN_ROTATION    = 0;
    constexpr uint8_t  DISPLAY_BRIGHTNESS = 200; // 0..255
    constexpr size_t   LVGL_BUFFER_PIXELS = 320 * 20; // 12.8 KB in internal RAM

    // Speaker output volume (0..100%)
    constexpr uint8_t  AUDIO_VOLUME       = 75;

    // =========================================================================
    // OpenAI Realtime Configuration
    // =========================================================================
    // Supported OpenAI Realtime voices:
    //   "alloy", "echo", "shimmer", "ash", "ballad", "coral", "sage", "verse"
    constexpr const char* OPENAI_MODEL    = "gpt-realtime-2.1-mini";
    constexpr const char* OPENAI_VOICE    = "alloy";

#if APP_LANGUAGE_FR
    // French conversation configuration
    constexpr const char* CONVERSATION_LANGUAGE = "fr-FR";
    constexpr const char* SYSTEM_PROMPT =
        "Tu es un assistant vocal embarque utile. "
        "Reponds clairement et de maniere concise en francais. "
        "Utilise au maximum deux phrases courtes, sauf si "
        "l'utilisateur demande explicitement plus de details.";
#else
    // Default English conversation configuration (for international publication)
    constexpr const char* CONVERSATION_LANGUAGE = "en-US";
    constexpr const char* SYSTEM_PROMPT =
        "You are a helpful embedded voice assistant.\n"
        "Answer clearly and concisely.\n"
        "Use no more than two short sentences unless\n"
        "the user explicitly asks for more details.";
#endif

    // =========================================================================
    // Two-Click PTT & Local Speech Validation (VAD) Parameters
    // =========================================================================
    // These defaults are calibrated for the CoreS3 ES7210 microphone array
    // and directly configure VoiceKit's VoiceInteractionController.
    constexpr uint32_t BUTTON_DEBOUNCE_MS         = 120;   // Touch debounce (ms)
    constexpr uint32_t MIC_TIMEOUT_MS             = 15000; // Max listening duration (ms)
    constexpr uint32_t SERVER_RESPONSE_TIMEOUT_MS = 15000; // Max wait for AI response (ms)

    constexpr uint32_t MIN_CAPTURE_DURATION_MS    = 350;   // Reject ultra-short taps (ms)
    constexpr uint32_t MIN_SPEECH_DURATION_MS     = 250;   // Minimum cumulative speech (ms)
    constexpr uint32_t MIN_CONSECUTIVE_SPEECH_MS  = 120;   // Reject brief clicks/knocks (ms)
    constexpr uint32_t SPEECH_THRESHOLD_FLOOR_RMS = 380;   // Minimum RMS floor for ES7210
    constexpr float    VAD_NOISE_MULTIPLIER       = 1.8f;  // Adaptive noise multiplier
    constexpr uint32_t VAD_NOISE_OFFSET_RMS       = 150;   // Adaptive RMS offset
    constexpr float    VAD_INITIAL_NOISE_FLOOR    = 180.0f;// Initial ambient noise estimate

    // =========================================================================
    // Diagnostics & UI Timing
    // =========================================================================
    constexpr uint32_t CONNECTION_POLL_MS         = 500;   // Header status refresh (ms)
    constexpr uint32_t MEMORY_LOG_INTERVAL_MS     = 30000; // Periodic heap log (ms)
    constexpr uint32_t HINT_DISPLAY_DURATION_MS   = 2500;  // Temporary feedback hint (ms)

} // namespace AppConfig
