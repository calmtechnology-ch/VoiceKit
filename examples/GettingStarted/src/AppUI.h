#pragma once

#include <stdint.h>
#include <lvgl.h>

/**
 * @file AppUI.h
 * @brief Simple, readable LVGL 9 user interface for VoiceKit GettingStarted v0.1.0.
 *
 * Designed for the M5Stack CoreS3 320x240 landscape touchscreen.
 * This module is purely presentational: it projects VoiceKit's real states
 * onto the screen without maintaining a competing audio state machine.
 */

/**
 * @enum AppUiState
 * @brief Visual states projected directly from VoiceKit and VoiceInteractionController.
 */
enum class AppUiState : uint8_t {
    INITIALIZING = 0,
    WIFI_CONNECTING,
    AI_CONNECTING,
    READY,
    LISTENING,
    PROCESSING,
    SPEAKING,
    RECONNECTING,
    ERROR
};

/**
 * @brief Returns a short ASCII name for serial diagnostics.
 */
const char* appUiStateToString(AppUiState state);

class AppUI {
public:
    using ButtonCallback = void (*)();

    /**
     * @brief Builds the 320x240 LVGL 9 layout on the active screen.
     * @param onTalkClicked Callback invoked when the TALK / SEND / RETRY button is tapped.
     * @param onStopClicked Callback invoked when the STOP button is tapped.
     */
    void begin(ButtonCallback onTalkClicked, ButtonCallback onStopClicked);

    /**
     * @brief Updates the center area and buttons to reflect the current system state.
     *        Only touches LVGL widgets when the state or retry flag actually changes.
     * @param state    Current projected application state.
     * @param canRetry When state == ERROR, enables the main button as RETRY if true.
     */
    void setState(AppUiState state, bool canRetry = false);

    /**
     * @brief Updates the top-right header connection dot and label.
     * @param wifiConnected True when ESP32 Wi-Fi is connected.
     * @param aiConnected   True when the OpenAI Realtime session is connected.
     */
    void setConnectionStatus(bool wifiConnected, bool aiConnected);

    /**
     * @brief Displays a short temporary message in the instruction line
     *        (for example, when a silent capture is rejected).
     * @param message    Short text to display.
     * @param nowMs      Current millis() timestamp.
     * @param durationMs How long to show the hint before reverting to the state prompt.
     */
    void showHint(const char* message, uint32_t nowMs, uint32_t durationMs);

    /**
     * @brief Periodic non-blocking UI maintenance (handles hint expiration).
     */
    void update(uint32_t nowMs);

    AppUiState getState() const { return _currentState; }

private:
    static void handleTalkEvent(lv_event_t* e);
    static void handleStopEvent(lv_event_t* e);

    void applyStateVisuals(AppUiState state, bool canRetry);
    const char* getInstructionText(AppUiState state) const;

    ButtonCallback _onTalkClicked = nullptr;
    ButtonCallback _onStopClicked = nullptr;

    // Header widgets
    lv_obj_t* _connDot   = nullptr;
    lv_obj_t* _connLabel = nullptr;

    // Center card widgets
    lv_obj_t* _iconBadge  = nullptr;
    lv_obj_t* _iconLabel  = nullptr;
    lv_obj_t* _stateLabel = nullptr;
    lv_obj_t* _hintLabel  = nullptr;

    // Bottom action buttons
    lv_obj_t* _btnTalk      = nullptr;
    lv_obj_t* _lblBtnTalk   = nullptr;
    lv_obj_t* _btnStop      = nullptr;
    lv_obj_t* _lblBtnStop   = nullptr;

    // Cached state to avoid redundant LVGL invalidations
    AppUiState _currentState   = AppUiState::INITIALIZING;
    bool       _stateApplied   = false;
    bool       _canRetry       = false;
    bool       _connApplied    = false;
    bool       _wifiConnected  = false;
    bool       _aiConnected    = false;

    // Temporary feedback hint
    bool       _hintActive     = false;
    uint32_t   _hintExpireMs   = 0;
};
