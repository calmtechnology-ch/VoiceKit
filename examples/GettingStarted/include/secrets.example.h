#pragma once

/**
 * @file secrets.example.h
 * @brief Template for Wi-Fi and OpenAI API credentials.
 *
 * HOW TO USE:
 *   1. Copy this file to:  include/secrets.h
 *   2. Replace the placeholder values below with your own credentials.
 *   3. Never commit include/secrets.h to Git (it is excluded by .gitignore).
 */

// 2.4 GHz Wi-Fi network credentials (ESP32-S3 does not support 5 GHz Wi-Fi)
#define WIFI_SSID      "YOUR_WIFI_SSID"
#define WIFI_PASSWORD  "YOUR_WIFI_PASSWORD"

// OpenAI API key with Realtime API access (starts with "sk-...")
#define OPENAI_API_KEY "sk-proj-YOUR_OPENAI_API_KEY"
