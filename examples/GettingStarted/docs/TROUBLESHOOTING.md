# Troubleshooting — VoiceKit GettingStarted v0.1.0

This guide helps diagnose and resolve the most common setup, network, audio, and flashing issues on the **M5Stack CoreS3**.

Always keep the serial monitor open (`pio device monitor` at `115200` baud) when troubleshooting — every step of the startup and conversation lifecycle is logged clearly.

---

## 1. Compilation & PlatformIO Issues

### "secrets.h not found" or placeholder warning at boot
- Copy `include/secrets.example.h` to `include/secrets.h`.
- Replace `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, and `sk-proj-YOUR_OPENAI_API_KEY` with your real values.
- Note: The project still compiles without `secrets.h` (it falls back to `secrets.example.h`), but it will log `[ERROR] [CONFIG]` warnings and fail to connect.

### Opened the wrong folder in VS Code
- You must open `VoiceKit/examples/GettingStarted` directly in VS Code, **not** the `VoiceKit` repository root.
- Verify that `platformio.ini` is visible at the top level of the VS Code Explorer sidebar.

### Missing library or wrong PlatformIO environment
- Check that you have an Internet connection during the first build so PlatformIO can download `espressif32@6.9.0`, `M5CoreS3@1.0.0`, `M5Unified@0.2.23`, and `lvgl@9.2.2`.
- Do not move `examples/GettingStarted` out of the `VoiceKit` folder without updating `symlink://../..` in `platformio.ini`.

---

## 2. Flashing & Serial Port Issues

### CoreS3 is not detected by PlatformIO
1. Confirm your USB-C cable is a **data cable** (many charging cables have no data wires).
2. Try a different USB port directly on your computer (avoid unpowered hubs).
3. Enter **USB Download Mode** manually:
   - Press and hold the **RESET** button on the side of the CoreS3 for 2–3 seconds until the internal green LED turns on, then release.
   - Run `pio run -t upload` again.
   - After flashing finishes, press **RESET** briefly once to boot the new firmware.

---

## 3. Wi-Fi Connection Issues

### Stuck on `Connecting Wi-Fi...`
- **2.4 GHz only:** The ESP32-S3 inside M5Stack CoreS3 only supports **2.4 GHz** Wi-Fi (802.11 b/g/n). It cannot connect to 5 GHz-only networks.
- **Credentials:** Double-check spelling and case sensitivity of `WIFI_SSID` and `WIFI_PASSWORD` in `include/secrets.h`.
- **Captive portals:** Public/hotel Wi-Fi networks that require a browser login page are not supported.
- **Phone hotspot tip:** If testing with a smartphone hotspot, enable the **"Maximize Compatibility"** (2.4 GHz) option.

---

## 4. OpenAI Realtime Connection Issues

### Wi-Fi connects (`Wi-Fi` amber dot), but stuck on `Connecting AI...` or `Connection error`
- **API Key:** Verify that `OPENAI_API_KEY` in `include/secrets.h` starts with `sk-` and has no extra spaces or line breaks.
- **Billing / Credits:** The OpenAI Realtime API requires an active payment method / prepaid credit balance on [https://platform.openai.com/](https://platform.openai.com/). A free ChatGPT subscription does not include API credits.
- **Model access:** Verify that `AppConfig::OPENAI_MODEL` (`gpt-realtime-2.1-mini`) is enabled for your OpenAI project.
- **Firewall / Clock:** VoiceKit synchronizes time via SNTP before opening the TLS WebSocket. Ensure your router allows outbound NTP (UDP port 123) and HTTPS/WSS (TCP port 443).

---

## 5. Audio, Microphone & VAD Issues

### Every capture shows `No speech detected`
Look at the `[VAD]` line in the serial monitor:
```text
[INFO] [VAD] Capture REJECTED (SILENCE) (duration=1420 ms, speech=64 ms, peak=290, thr=380)
```
- Speak clearly at a normal conversational volume about 20–40 cm from the CoreS3.
- Make sure you speak for at least half a second before tapping **SEND**.
- If you speak softly in a very quiet room and `peak` is consistently below `thr=380`, you can lower `SPEECH_THRESHOLD_FLOOR_RMS` slightly (for example, from `380` to `300`) in `include/AppConfig.h`.

### No sound from the speaker
- Check `AppConfig::AUDIO_VOLUME` in `include/AppConfig.h` (default `75`, range `0..100`).
- Confirm in the serial monitor that `[RESPONSE] AI audio playback STARTED` and `FINISHED` appear.
- If the CoreS3 is running on a very weak USB port, try powering it from a standard computer USB port or powered hub.

### Screen appears rotated or cropped
- Never change `AppConfig::SCREEN_ROTATION` from `0` to `1` on CoreS3. On CoreS3's ILI9342C panel, `0` is native `320×240` landscape.

---

## 6. Enabling More Detailed Logs

In `include/AppConfig.h`, change:

```cpp
#define APP_LOG_LEVEL 2
```

Rebuild and upload to see detailed engine state transitions alongside VAD and memory logs.
