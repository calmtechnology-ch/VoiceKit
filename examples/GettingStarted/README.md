# VoiceKit GettingStarted v0.1.0 — First Voice Conversation

Official beginner example for **[VoiceKit](https://github.com/calmtechnology-ch/VoiceKit)** (`v0.6.7.2`) on the **M5Stack CoreS3**.

This project walks you through building, flashing, and running your very first real-time AI voice conversation on an ESP32-S3 embedded device using **OpenAI Realtime** and **LVGL 9**.

---

## 1. What Is VoiceKit?

**VoiceKit** is an open-source C++17 / Arduino library for the M5Stack CoreS3 that handles the complex parts of embedded voice AI:

- 16 kHz microphone capture (ES7210) and 24 kHz speaker playback (AW88298)
- Managed Wi-Fi connection and TLS clock synchronization (SNTP)
- Direct WebSocket TLS streaming with **OpenAI Realtime** (and Google Gemini Live)
- Two-click Push-to-Talk (`VoiceInteractionController`), local speech validation (`VoiceCaptureValidator`), and immediate `STOP` interruption

This `GettingStarted` example shows how to connect these building blocks with a minimal, clean LVGL 9 touchscreen interface.

---

## 2. Expected Result

Once flashed and powered on, your M5Stack CoreS3 will:

1. Display **Starting...**, then connect to your 2.4 GHz Wi-Fi network (**Connecting Wi-Fi...**).
2. Open a secure session with OpenAI Realtime (**Connecting AI...**).
3. Enter **READY** mode (**Tap TALK to start**) with a green **Online** indicator in the top-right corner.
4. Let you hold a voice conversation with two taps:
   - Tap **TALK** to start listening (**Speak now**).
   - Speak your question clearly, then tap **SEND**.
   - Listen to the AI's voice reply through the built-in speaker.
5. Let you tap **STOP** at any moment while listening, processing, or speaking to cancel immediately and return to **READY**.

---

## 3. Hardware Requirements

- **M5Stack CoreS3** (ESP32-S3 with PSRAM, 320×240 IPS touchscreen, built-in dual microphones and speaker)
- **USB-C data cable** (make sure it supports data transfer, not power-only)
- **Computer** running Windows, macOS, or Linux
- **2.4 GHz Wi-Fi network** with Internet access (ESP32-S3 does not support 5 GHz Wi-Fi)

No external sensors, breadboards, or extra audio modules are required.

---

## 4. Installing VS Code

1. Download **Visual Studio Code** from [https://code.visualstudio.com/](https://code.visualstudio.com/).
2. Run the installer with default options.
3. Launch VS Code.

---

## 5. Installing PlatformIO

1. In VS Code, open the **Extensions** view (`Ctrl+Shift+X` on Windows/Linux or `Cmd+Shift+X` on macOS).
2. Search for **PlatformIO IDE** (by PlatformIO).
3. Click **Install** and wait until the installation finishes.
4. Restart VS Code if prompted. You should see the PlatformIO alien-head icon in the left Activity Bar.

---

## 6. Downloading VoiceKit

Option A — Using Git:

```bash
git clone https://github.com/calmtechnology-ch/VoiceKit.git
```

Option B — Download ZIP:

1. Go to [https://github.com/calmtechnology-ch/VoiceKit](https://github.com/calmtechnology-ch/VoiceKit).
2. Click **Code → Download ZIP** and extract the archive to a simple path without special characters (for example, `C:\Projects\VoiceKit` or `~/Projects/VoiceKit`).

---

## 7. Opening the Right Folder

> **Important:** Open the `examples/GettingStarted` folder directly in VS Code — not the repository root.

1. In VS Code, select **File → Open Folder...**
2. Navigate to `VoiceKit/examples/GettingStarted` and click **Select Folder**.
3. Wait a few seconds for PlatformIO to detect `platformio.ini` and initialize the project.

`platformio.ini` automatically links the local VoiceKit library via `symlink://../..`.

---

## 8. Configuring Wi-Fi

1. Inside `examples/GettingStarted/include/`, copy `secrets.example.h` and rename the copy to `secrets.h`.
2. Open `include/secrets.h` and enter your **2.4 GHz** Wi-Fi network name and password:

```cpp
#define WIFI_SSID      "MyHomeWiFi_2.4G"
#define WIFI_PASSWORD  "MyWiFiPassword"
```

> `include/secrets.h` is listed in `.gitignore` so your credentials will never be committed to Git.

---

## 9. Getting and Configuring an OpenAI API Key

1. Sign in to the OpenAI Platform at [https://platform.openai.com/](https://platform.openai.com/).
2. Open **API Keys** and click **Create new secret key**.
3. Copy the key (it starts with `sk-...`) and ensure your OpenAI account has active billing / credit for the **Realtime API**.
4. Paste your key into `include/secrets.h`:

```cpp
#define OPENAI_API_KEY "sk-proj-..."
```

> **Security:** Never share `include/secrets.h` or post screenshots containing your API key. This example never prints your API key or Wi-Fi password to the serial monitor.

---

## 10. Building the Firmware

- In VS Code, click the **PlatformIO: Build** checkmark icon (`✓`) in the bottom status bar, **or**
- Open a terminal inside `examples/GettingStarted` and run:

```bash
pio run
```

The first build downloads the ESP32-S3 toolchain, M5Unified, M5CoreS3, and LVGL 9 packages and may take a few minutes. Subsequent builds are fast.

---

## 11. Uploading to the M5Stack CoreS3

1. Connect the M5Stack CoreS3 to your computer using a USB-C data cable.
2. Click the **PlatformIO: Upload** arrow icon (`→`) in the bottom status bar, **or** run:

```bash
pio run -t upload
```

3. To view live diagnostics, open the Serial Monitor (`115200` baud):

```bash
pio device monitor
```

If upload does not start automatically, hold the **RESET** button on the CoreS3 for 2–3 seconds until the green LED lights up (USB download mode), then run the upload again.

---

## 12. Your First Voice Conversation

1. Wait until the top-right indicator turns green (**Online**) and the screen shows **READY — Tap TALK to start**.
2. Tap **TALK**. The screen changes to **LISTENING — Speak now** and the main button changes to **SEND**.
3. Speak clearly toward the CoreS3 (e.g., *"Hello! What can you help me with today?"*).
4. Tap **SEND**. VoiceKit validates locally that real speech was captured:
   - If speech is detected, the screen shows **PROCESSING — Please wait**, then **SPEAKING — AI is speaking** as the response plays.
   - If you stayed silent or only tapped the table, the capture is rejected locally (**No speech detected**) without calling the AI, and the device returns to **READY**.
5. Once the AI finishes speaking, the screen returns to **READY** for your next question.

---

## 13. Using STOP

Whenever the device is **LISTENING**, **PROCESSING**, or **SPEAKING**, the red **STOP** button is enabled:

- During **LISTENING**: cancels the microphone capture without sending anything to OpenAI.
- During **PROCESSING** or **SPEAKING**: interrupts the AI response immediately and stops speaker playback cleanly.
- After **STOP**, the CoreS3 returns to **READY** without forcing a full reconnection, so you can start a new conversation right away.

---

## 14. Customizing the System Prompt (and Switching to French)

Open [include/AppConfig.h](include/AppConfig.h) to customize the assistant without touching `main.cpp`:

- **System prompt:** Edit `AppConfig::SYSTEM_PROMPT` to change the assistant's persona, tone, or answer length.
- **Voice & model:** Edit `AppConfig::OPENAI_VOICE` (`alloy`, `echo`, `shimmer`, `ash`, `ballad`, `coral`, `sage`, `verse`) or `AppConfig::OPENAI_MODEL`.
- **French preset:** Set `#define APP_LANGUAGE_FR 1` in `include/AppConfig.h` to switch the conversation language (`fr-FR`), system prompt, and on-screen labels to French.
- **Volume & timeouts:** Adjust `AUDIO_VOLUME`, `MIC_TIMEOUT_MS`, or VAD thresholds in `AppConfig.h`.

After editing `AppConfig.h`, rebuild and upload (`pio run -t upload`).

---

## 15. Troubleshooting Common Issues

| Symptom | Most Likely Cause | Quick Fix |
|---|---|---|
| Stuck on **Connecting Wi-Fi...** | 5 GHz network or wrong password | Use a 2.4 GHz SSID and verify `include/secrets.h` |
| Stuck on **Connecting AI...** or **Connection error** | Invalid API key or no OpenAI billing credit | Verify `OPENAI_API_KEY` and Realtime API billing |
| **No speech detected** every time | Speaking too quietly or tapping SEND too fast | Speak for at least 0.5 s at normal distance |
| No audio output | Volume too low | Increase `AUDIO_VOLUME` in `include/AppConfig.h` |
| Upload fails / port not found | Charge-only cable or missing USB driver | Use a data USB-C cable or enter CoreS3 download mode |

For detailed diagnostics, see [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md), [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), and [docs/HARDWARE_TESTS.md](docs/HARDWARE_TESTS.md).

---

## 16. API Cost Information

This example connects directly to the **OpenAI Realtime API**, which is a paid usage-based service billed to your OpenAI account per audio input/output token.

To keep costs predictable while experimenting:

- Keep answers concise (the default system prompt limits replies to two short sentences).
- Local VAD rejects silent captures so accidental taps do not trigger billable API responses.
- Set a monthly spending limit in your OpenAI billing dashboard.
- Check current Realtime API pricing at [https://openai.com/api/pricing/](https://openai.com/api/pricing/).

---

## 17. License

This example is part of the **VoiceKit** project and is distributed under the **MIT License**. See [../../LICENSE](../../LICENSE) for full license text.
