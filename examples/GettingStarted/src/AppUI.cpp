#include "AppUI.h"
#include "AppConfig.h"

/**
 * @file AppUI.cpp
 * @brief Implementation of the minimal LVGL 9 interface for VoiceKit GettingStarted v0.1.0.
 *
 * Layout (320x240 landscape, no scrolling, no continuous animations):
 *   - Header      : y=0..33   (Title "VoiceKit", small version, connection dot & text)
 *   - Center card : y=38..174 (Activity icon badge, state label, short instruction)
 *   - Bottom bar  : y=182..232 (Large TALK/SEND button + STOP button)
 */

namespace {
    // High-contrast dark palette tuned for CoreS3 IPS display
    constexpr uint32_t COL_BG          = 0x0F141E;
    constexpr uint32_t COL_HEADER_BG   = 0x161D2B;
    constexpr uint32_t COL_CARD_BG     = 0x182130;
    constexpr uint32_t COL_CARD_BORDER = 0x2A364B;

    constexpr uint32_t COL_TEXT_PRI    = 0xF5F7FA;
    constexpr uint32_t COL_TEXT_SEC    = 0xB8C4D4;
    constexpr uint32_t COL_TEXT_MUTED  = 0x7A889E;

    constexpr uint32_t COL_BLUE        = 0x1E88E5;
    constexpr uint32_t COL_GREEN       = 0x2E7D32;
    constexpr uint32_t COL_GREEN_DOT   = 0x00E676;
    constexpr uint32_t COL_AMBER       = 0xFFA000;
    constexpr uint32_t COL_RED         = 0xD32F2F;
    constexpr uint32_t COL_PURPLE      = 0x8E24AA;
    constexpr uint32_t COL_CYAN        = 0x00ACC1;
    constexpr uint32_t COL_DISABLED_BG = 0x2C3545;
    constexpr uint32_t COL_DISABLED_FG = 0x6F7D91;

    // UI string table (English default; French available via APP_LANGUAGE_FR=1)
#if APP_LANGUAGE_FR
    constexpr const char* STR_CONN_ONLINE    = "En ligne";
    constexpr const char* STR_CONN_WIFI_ONLY = "Wi-Fi";
    constexpr const char* STR_CONN_OFFLINE   = "Hors ligne";

    constexpr const char* STR_ST_INIT        = "DEMARRAGE";
    constexpr const char* STR_ST_WIFI        = "WI-FI";
    constexpr const char* STR_ST_AI          = "SERVICE IA";
    constexpr const char* STR_ST_READY       = "PRET";
    constexpr const char* STR_ST_LISTENING   = "ECOUTE";
    constexpr const char* STR_ST_PROCESSING  = "TRAITEMENT";
    constexpr const char* STR_ST_SPEAKING    = "REPONSE";
    constexpr const char* STR_ST_RECONNECT   = "RECONNEXION";
    constexpr const char* STR_ST_ERROR       = "ERREUR";

    constexpr const char* STR_MSG_INIT       = "Demarrage...";
    constexpr const char* STR_MSG_WIFI       = "Connexion Wi-Fi...";
    constexpr const char* STR_MSG_AI         = "Connexion IA...";
    constexpr const char* STR_MSG_READY      = "Appuyez sur PARLER";
    constexpr const char* STR_MSG_LISTENING  = "Parlez maintenant";
    constexpr const char* STR_MSG_PROCESSING = "Veuillez patienter";
    constexpr const char* STR_MSG_SPEAKING   = "L'IA repond";
    constexpr const char* STR_MSG_RECONNECT  = "Reconnexion...";
    constexpr const char* STR_MSG_ERROR      = "Erreur de connexion";

    constexpr const char* STR_BTN_TALK       = "PARLER";
    constexpr const char* STR_BTN_SEND       = "ENVOYER";
    constexpr const char* STR_BTN_RETRY      = "REESSAYER";
    constexpr const char* STR_BTN_STOP       = "STOP";
#else
    constexpr const char* STR_CONN_ONLINE    = "Online";
    constexpr const char* STR_CONN_WIFI_ONLY = "Wi-Fi";
    constexpr const char* STR_CONN_OFFLINE   = "Offline";

    constexpr const char* STR_ST_INIT        = "STARTING";
    constexpr const char* STR_ST_WIFI        = "WI-FI";
    constexpr const char* STR_ST_AI          = "AI SERVICE";
    constexpr const char* STR_ST_READY       = "READY";
    constexpr const char* STR_ST_LISTENING   = "LISTENING";
    constexpr const char* STR_ST_PROCESSING  = "PROCESSING";
    constexpr const char* STR_ST_SPEAKING    = "SPEAKING";
    constexpr const char* STR_ST_RECONNECT   = "RECONNECTING";
    constexpr const char* STR_ST_ERROR       = "ERROR";

    constexpr const char* STR_MSG_INIT       = "Starting...";
    constexpr const char* STR_MSG_WIFI       = "Connecting Wi-Fi...";
    constexpr const char* STR_MSG_AI         = "Connecting AI...";
    constexpr const char* STR_MSG_READY      = "Tap TALK to start";
    constexpr const char* STR_MSG_LISTENING  = "Speak now";
    constexpr const char* STR_MSG_PROCESSING = "Please wait";
    constexpr const char* STR_MSG_SPEAKING   = "AI is speaking";
    constexpr const char* STR_MSG_RECONNECT  = "Reconnecting...";
    constexpr const char* STR_MSG_ERROR      = "Connection error";

    constexpr const char* STR_BTN_TALK       = "TALK";
    constexpr const char* STR_BTN_SEND       = "SEND";
    constexpr const char* STR_BTN_RETRY      = "RETRY";
    constexpr const char* STR_BTN_STOP       = "STOP";
#endif
} // namespace

const char* appUiStateToString(AppUiState state) {
    switch (state) {
        case AppUiState::INITIALIZING:    return "INITIALIZING";
        case AppUiState::WIFI_CONNECTING: return "WIFI_CONNECTING";
        case AppUiState::AI_CONNECTING:   return "AI_CONNECTING";
        case AppUiState::READY:           return "READY";
        case AppUiState::LISTENING:       return "LISTENING";
        case AppUiState::PROCESSING:      return "PROCESSING";
        case AppUiState::SPEAKING:        return "SPEAKING";
        case AppUiState::RECONNECTING:    return "RECONNECTING";
        case AppUiState::ERROR:           return "ERROR";
        default:                          return "UNKNOWN";
    }
}

void AppUI::handleTalkEvent(lv_event_t* e) {
    auto* ui = static_cast<AppUI*>(lv_event_get_user_data(e));
    if (ui && ui->_onTalkClicked) {
        ui->_onTalkClicked();
    }
}

void AppUI::handleStopEvent(lv_event_t* e) {
    auto* ui = static_cast<AppUI*>(lv_event_get_user_data(e));
    if (ui && ui->_onStopClicked) {
        ui->_onStopClicked();
    }
}

void AppUI::begin(ButtonCallback onTalkClicked, ButtonCallback onStopClicked) {
    _onTalkClicked = onTalkClicked;
    _onStopClicked = onStopClicked;

    lv_obj_t* scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(COL_BG), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    // =========================================================================
    // 1. Header Bar (320 x 34)
    // =========================================================================
    lv_obj_t* header = lv_obj_create(scr);
    lv_obj_set_pos(header, 0, 0);
    lv_obj_set_size(header, AppConfig::SCREEN_WIDTH, 34);
    lv_obj_set_style_bg_color(header, lv_color_hex(COL_HEADER_BG), 0);
    lv_obj_set_style_border_width(header, 0, 0);
    lv_obj_set_style_radius(header, 0, 0);
    lv_obj_set_style_pad_all(header, 0, 0);
    lv_obj_remove_flag(header, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* lblTitle = lv_label_create(header);
    lv_label_set_text(lblTitle, "VoiceKit");
    lv_obj_set_style_text_font(lblTitle, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lblTitle, lv_color_hex(COL_TEXT_PRI), 0);
    lv_obj_align(lblTitle, LV_ALIGN_LEFT_MID, 12, 0);

    lv_obj_t* lblVer = lv_label_create(header);
    lv_label_set_text(lblVer, "v" APP_VERSION);
    lv_obj_set_style_text_font(lblVer, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_color(lblVer, lv_color_hex(COL_TEXT_MUTED), 0);
    lv_obj_align(lblVer, LV_ALIGN_LEFT_MID, 88, 1);

    _connLabel = lv_label_create(header);
    lv_label_set_text(_connLabel, STR_CONN_OFFLINE);
    lv_obj_set_style_text_font(_connLabel, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_color(_connLabel, lv_color_hex(COL_TEXT_SEC), 0);
    lv_obj_align(_connLabel, LV_ALIGN_RIGHT_MID, -12, 0);

    _connDot = lv_obj_create(header);
    lv_obj_set_size(_connDot, 10, 10);
    lv_obj_set_style_radius(_connDot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(_connDot, 0, 0);
    lv_obj_set_style_bg_color(_connDot, lv_color_hex(COL_AMBER), 0);
    lv_obj_align_to(_connDot, _connLabel, LV_ALIGN_OUT_LEFT_MID, -6, 0);

    // =========================================================================
    // 2. Center Zone Card (304 x 134)
    // =========================================================================
    lv_obj_t* card = lv_obj_create(scr);
    lv_obj_set_pos(card, 8, 40);
    lv_obj_set_size(card, 304, 134);
    lv_obj_set_style_bg_color(card, lv_color_hex(COL_CARD_BG), 0);
    lv_obj_set_style_border_color(card, lv_color_hex(COL_CARD_BORDER), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    // Microphone / activity circular badge
    _iconBadge = lv_obj_create(card);
    lv_obj_set_size(_iconBadge, 52, 52);
    lv_obj_set_style_radius(_iconBadge, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(_iconBadge, lv_color_hex(COL_DISABLED_BG), 0);
    lv_obj_set_style_border_width(_iconBadge, 2, 0);
    lv_obj_set_style_border_color(_iconBadge, lv_color_hex(COL_AMBER), 0);
    lv_obj_set_style_pad_all(_iconBadge, 0, 0);
    lv_obj_remove_flag(_iconBadge, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_align(_iconBadge, LV_ALIGN_TOP_MID, 0, 12);

    _iconLabel = lv_label_create(_iconBadge);
    lv_label_set_text(_iconLabel, LV_SYMBOL_AUDIO);
    lv_obj_set_style_text_font(_iconLabel, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(_iconLabel, lv_color_hex(COL_TEXT_PRI), 0);
    lv_obj_center(_iconLabel);

    // Current state title
    _stateLabel = lv_label_create(card);
    lv_label_set_text(_stateLabel, STR_ST_INIT);
    lv_obj_set_style_text_font(_stateLabel, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(_stateLabel, lv_color_hex(COL_TEXT_PRI), 0);
    lv_obj_align(_stateLabel, LV_ALIGN_TOP_MID, 0, 72);

    // Short user instruction
    _hintLabel = lv_label_create(card);
    lv_label_set_text(_hintLabel, STR_MSG_INIT);
    lv_obj_set_style_text_font(_hintLabel, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(_hintLabel, lv_color_hex(COL_TEXT_SEC), 0);
    lv_obj_align(_hintLabel, LV_ALIGN_TOP_MID, 0, 102);

    // =========================================================================
    // 3. Bottom Action Zone (TALK + STOP buttons)
    // =========================================================================
    _btnTalk = lv_button_create(scr);
    lv_obj_set_pos(_btnTalk, 8, 182);
    lv_obj_set_size(_btnTalk, 196, 50);
    lv_obj_set_style_radius(_btnTalk, 10, 0);
    lv_obj_set_style_bg_color(_btnTalk, lv_color_hex(COL_BLUE), 0);
    lv_obj_set_style_bg_color(_btnTalk, lv_color_hex(COL_DISABLED_BG), LV_STATE_DISABLED);
    lv_obj_set_style_shadow_width(_btnTalk, 0, 0);
    lv_obj_add_event_cb(_btnTalk, handleTalkEvent, LV_EVENT_CLICKED, this);

    _lblBtnTalk = lv_label_create(_btnTalk);
    lv_label_set_text(_lblBtnTalk, STR_BTN_TALK);
    lv_obj_set_style_text_font(_lblBtnTalk, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(_lblBtnTalk, lv_color_hex(COL_TEXT_PRI), 0);
    lv_obj_center(_lblBtnTalk);

    _btnStop = lv_button_create(scr);
    lv_obj_set_pos(_btnStop, 212, 182);
    lv_obj_set_size(_btnStop, 100, 50);
    lv_obj_set_style_radius(_btnStop, 10, 0);
    lv_obj_set_style_bg_color(_btnStop, lv_color_hex(COL_RED), 0);
    lv_obj_set_style_bg_color(_btnStop, lv_color_hex(COL_DISABLED_BG), LV_STATE_DISABLED);
    lv_obj_set_style_shadow_width(_btnStop, 0, 0);
    lv_obj_add_event_cb(_btnStop, handleStopEvent, LV_EVENT_CLICKED, this);

    _lblBtnStop = lv_label_create(_btnStop);
    lv_label_set_text(_lblBtnStop, STR_BTN_STOP);
    lv_obj_set_style_text_font(_lblBtnStop, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(_lblBtnStop, lv_color_hex(COL_TEXT_PRI), 0);
    lv_obj_center(_lblBtnStop);

    // Apply initial visuals
    setConnectionStatus(false, false);
    setState(AppUiState::INITIALIZING, false);
}

void AppUI::setConnectionStatus(bool wifiConnected, bool aiConnected) {
    if (_connApplied && wifiConnected == _wifiConnected && aiConnected == _aiConnected) {
        return;
    }
    _connApplied   = true;
    _wifiConnected = wifiConnected;
    _aiConnected   = aiConnected;

    if (!_connDot || !_connLabel) return;

    if (wifiConnected && aiConnected) {
        lv_label_set_text(_connLabel, STR_CONN_ONLINE);
        lv_obj_set_style_bg_color(_connDot, lv_color_hex(COL_GREEN_DOT), 0);
    } else if (wifiConnected) {
        lv_label_set_text(_connLabel, STR_CONN_WIFI_ONLY);
        lv_obj_set_style_bg_color(_connDot, lv_color_hex(COL_AMBER), 0);
    } else {
        lv_label_set_text(_connLabel, STR_CONN_OFFLINE);
        lv_obj_set_style_bg_color(_connDot, lv_color_hex(COL_RED), 0);
    }
    lv_obj_align_to(_connDot, _connLabel, LV_ALIGN_OUT_LEFT_MID, -6, 0);
}

void AppUI::setState(AppUiState state, bool canRetry) {
    if (_stateApplied && state == _currentState && canRetry == _canRetry) {
        return;
    }
    _stateApplied = true;
    _currentState = state;
    _canRetry     = canRetry;

    // Clear any temporary hint when leaving READY for an active state
    if (state != AppUiState::READY) {
        _hintActive = false;
    }

    applyStateVisuals(state, canRetry);
}

void AppUI::showHint(const char* message, uint32_t nowMs, uint32_t durationMs) {
    if (!_hintLabel || !message) return;
    _hintActive   = true;
    _hintExpireMs = nowMs + durationMs;
    lv_label_set_text(_hintLabel, message);
    lv_obj_set_style_text_color(_hintLabel, lv_color_hex(COL_AMBER), 0);
}

void AppUI::update(uint32_t nowMs) {
    if (_hintActive && static_cast<int32_t>(nowMs - _hintExpireMs) >= 0) {
        _hintActive = false;
        if (_hintLabel) {
            lv_label_set_text(_hintLabel, getInstructionText(_currentState));
            lv_obj_set_style_text_color(_hintLabel, lv_color_hex(COL_TEXT_SEC), 0);
        }
    }
}

const char* AppUI::getInstructionText(AppUiState state) const {
    switch (state) {
        case AppUiState::INITIALIZING:    return STR_MSG_INIT;
        case AppUiState::WIFI_CONNECTING: return STR_MSG_WIFI;
        case AppUiState::AI_CONNECTING:   return STR_MSG_AI;
        case AppUiState::READY:           return STR_MSG_READY;
        case AppUiState::LISTENING:       return STR_MSG_LISTENING;
        case AppUiState::PROCESSING:      return STR_MSG_PROCESSING;
        case AppUiState::SPEAKING:        return STR_MSG_SPEAKING;
        case AppUiState::RECONNECTING:    return STR_MSG_RECONNECT;
        case AppUiState::ERROR:           return STR_MSG_ERROR;
        default:                          return STR_MSG_INIT;
    }
}

void AppUI::applyStateVisuals(AppUiState state, bool canRetry) {
    if (!_stateLabel || !_hintLabel || !_btnTalk || !_btnStop) return;

    const char* stateTitle  = STR_ST_INIT;
    const char* iconSymbol  = LV_SYMBOL_AUDIO;
    uint32_t    accentColor = COL_AMBER;

    const char* talkLabel   = STR_BTN_TALK;
    uint32_t    talkColor   = COL_BLUE;
    bool        talkEnabled = false;
    bool        stopEnabled = false;

    switch (state) {
        case AppUiState::INITIALIZING:
            stateTitle  = STR_ST_INIT;
            iconSymbol  = LV_SYMBOL_REFRESH;
            accentColor = COL_AMBER;
            break;

        case AppUiState::WIFI_CONNECTING:
            stateTitle  = STR_ST_WIFI;
            iconSymbol  = LV_SYMBOL_WIFI;
            accentColor = COL_AMBER;
            break;

        case AppUiState::AI_CONNECTING:
            stateTitle  = STR_ST_AI;
            iconSymbol  = LV_SYMBOL_REFRESH;
            accentColor = COL_CYAN;
            break;

        case AppUiState::READY:
            stateTitle  = STR_ST_READY;
            iconSymbol  = LV_SYMBOL_AUDIO;
            accentColor = COL_GREEN_DOT;
            talkLabel   = STR_BTN_TALK;
            talkColor   = COL_BLUE;
            talkEnabled = true;
            stopEnabled = false;
            break;

        case AppUiState::LISTENING:
            stateTitle  = STR_ST_LISTENING;
            iconSymbol  = LV_SYMBOL_AUDIO;
            accentColor = COL_RED;
            talkLabel   = STR_BTN_SEND;
            talkColor   = COL_GREEN;
            talkEnabled = true;
            stopEnabled = true;
            break;

        case AppUiState::PROCESSING:
            stateTitle  = STR_ST_PROCESSING;
            iconSymbol  = LV_SYMBOL_REFRESH;
            accentColor = COL_CYAN;
            talkLabel   = STR_BTN_TALK;
            talkEnabled = false;
            stopEnabled = true;
            break;

        case AppUiState::SPEAKING:
            stateTitle  = STR_ST_SPEAKING;
            iconSymbol  = LV_SYMBOL_VOLUME_MAX;
            accentColor = COL_PURPLE;
            talkLabel   = STR_BTN_TALK;
            talkEnabled = false;
            stopEnabled = true;
            break;

        case AppUiState::RECONNECTING:
            stateTitle  = STR_ST_RECONNECT;
            iconSymbol  = LV_SYMBOL_REFRESH;
            accentColor = COL_AMBER;
            talkEnabled = false;
            stopEnabled = false;
            break;

        case AppUiState::ERROR:
            stateTitle  = STR_ST_ERROR;
            iconSymbol  = LV_SYMBOL_WARNING;
            accentColor = COL_RED;
            talkLabel   = canRetry ? STR_BTN_RETRY : STR_BTN_TALK;
            talkColor   = COL_AMBER;
            talkEnabled = canRetry;
            stopEnabled = false;
            break;
    }

    // Center badge and labels
    lv_label_set_text(_iconLabel, iconSymbol);
    lv_obj_set_style_border_color(_iconBadge, lv_color_hex(accentColor), 0);
    lv_obj_set_style_bg_color(
        _iconBadge,
        lv_color_hex((state == AppUiState::LISTENING) ? COL_RED : COL_DISABLED_BG),
        0
    );

    lv_label_set_text(_stateLabel, stateTitle);
    lv_obj_set_style_text_color(_stateLabel, lv_color_hex(accentColor), 0);

    if (!_hintActive) {
        lv_label_set_text(_hintLabel, getInstructionText(state));
        lv_obj_set_style_text_color(_hintLabel, lv_color_hex(COL_TEXT_SEC), 0);
    }

    // Main TALK / SEND / RETRY button
    lv_label_set_text(_lblBtnTalk, talkLabel);
    lv_obj_set_style_bg_color(_btnTalk, lv_color_hex(talkColor), 0);
    if (talkEnabled) {
        lv_obj_remove_state(_btnTalk, LV_STATE_DISABLED);
        lv_obj_set_style_text_color(_lblBtnTalk, lv_color_hex(COL_TEXT_PRI), 0);
    } else {
        lv_obj_add_state(_btnTalk, LV_STATE_DISABLED);
        lv_obj_set_style_text_color(_lblBtnTalk, lv_color_hex(COL_DISABLED_FG), 0);
    }

    // STOP button (only enabled when an active operation can be cancelled)
    if (stopEnabled) {
        lv_obj_remove_state(_btnStop, LV_STATE_DISABLED);
        lv_obj_set_style_text_color(_lblBtnStop, lv_color_hex(COL_TEXT_PRI), 0);
    } else {
        lv_obj_add_state(_btnStop, LV_STATE_DISABLED);
        lv_obj_set_style_text_color(_lblBtnStop, lv_color_hex(COL_DISABLED_FG), 0);
    }
}
