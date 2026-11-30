# Getting Started With VoiceKit — Your First ESP32-S3 AI Voice Conversation

---

## Introduction

Have you ever wanted to build your own standalone AI voice assistant on an ESP32 — without wiring up external microphones, amplifiers, or struggling through hundreds of lines of WebSocket and audio buffer code?

In this step-by-step guide, you will set up **VoiceKit** on an **M5Stack CoreS3** and have your very first real-time AI voice conversation using **OpenAI Realtime** and a clean **LVGL 9** touchscreen interface.

By the end of this tutorial, your CoreS3 will:
- Connect automatically to your Wi-Fi network and OpenAI Realtime over TLS.
- Let you talk to an AI assistant with a reliable two-tap Push-to-Talk flow (**TALK** → speak → **SEND**).
- Filter out accidental silent taps and brief desk noises locally before sending anything to the cloud.
- Stop the AI immediately whenever you tap **STOP**, then let you ask your next question right away.

> **[IMAGE PLACEHOLDER — Hero Photo]**
> *Recommended photo: M5Stack CoreS3 on a desk displaying the GettingStarted `READY` screen (`Tap TALK to start`) with a USB-C cable connected.*

---

## Supplies

You only need a few items — no soldering, no breadboard, and no external modules:

- **1× M5Stack CoreS3** (ESP32-S3 with PSRAM, 320×240 capacitive touchscreen, built-in dual microphones and speaker)
- **1× USB-C data cable** (make sure it carries data, not power-only)
- **1× Computer** (Windows, macOS, or Linux)
- **A 2.4 GHz Wi-Fi network** with Internet access
- **An OpenAI API key** with Realtime API access and billing enabled

> **[IMAGE PLACEHOLDER — Supplies Flat-Lay]**
> *Recommended photo: M5Stack CoreS3 next to a USB-C data cable.*

---

## Step 1 — What Is VoiceKit?

Building a reliable embedded voice assistant usually means wrestling with I2S audio drivers, microphone/speaker switching, resampling (16 kHz mic input vs. 24 kHz AI audio output), TLS certificates, WebSocket framing, and touch UI responsiveness — all at the same time.

**VoiceKit** ([github.com/calmtechnology-ch/VoiceKit](https://github.com/calmtechnology-ch/VoiceKit)) is an open-source C++17 / Arduino library for the M5Stack CoreS3 that takes care of all of that for you.

In this `GettingStarted` example, our application only needs two public VoiceKit components:
1. **`VoxCoreVoice`** — manages the CoreS3 audio hardware, Wi-Fi connection, and real-time streaming session with OpenAI.
2. **`VoiceInteractionController`** — manages the two-click Push-to-Talk flow, local speech validation (VAD), safety timeouts, and immediate `STOP` interruption.

On top of those two components, we add a small, easy-to-read LVGL 9 screen (`AppUI`) that simply displays VoiceKit's live state.

> **[DIAGRAM PLACEHOLDER — System Architecture]**
> *Recommended diagram: Simple block diagram showing CoreS3 (Touchscreen + Mic + Speaker) ↔ GettingStarted (`main.cpp` + `AppUI`) ↔ VoiceKit (`VoxCoreVoice` + `VoiceInteractionController`) ↔ OpenAI Realtime API over 2.4 GHz Wi-Fi.*

---

## Step 2 — Preparing Your Hardware

1. Inspect your **M5Stack CoreS3** and locate:
   - The **USB-C port** on the bottom/side edge.
   - The **RESET** button on the side.
   - The **dual microphones** near the top bezel and the **built-in speaker**.
2. Connect the M5Stack CoreS3 to your computer with your **USB-C data cable**.
3. Make sure you know the exact name (SSID) and password of a **2.4 GHz Wi-Fi network** (the ESP32-S3 does not support 5 GHz Wi-Fi).

> **[IMAGE PLACEHOLDER — Hardware Callout]**
> *Recommended photo: Annotated close-up of the M5Stack CoreS3 highlighting the USB-C port, RESET button, microphone holes, and 320×240 touchscreen.*

---

## Step 3 — Installing the Development Environment

We will use **Visual Studio Code** and **PlatformIO**, which automatically download the exact ESP32-S3 compiler and libraries needed for VoiceKit.

1. Download and install **Visual Studio Code** from [code.visualstudio.com](https://code.visualstudio.com/).
2. Open VS Code and click the **Extensions** icon on the left sidebar (`Ctrl+Shift+X` or `Cmd+Shift+X`).
3. Search for **PlatformIO IDE** and click **Install**.
4. Wait for the installation to finish and restart VS Code if asked.
5. Download **VoiceKit** from GitHub:
   ```bash
   git clone https://github.com/calmtechnology-ch/VoiceKit.git
   ```
   *(Or click **Code → Download ZIP** on GitHub and extract it to a simple folder like `C:\Projects\VoiceKit`.)*

> **[SCREENSHOT PLACEHOLDER — PlatformIO Extension & Folder Open]**
> *Recommended screenshot: VS Code Extensions panel showing PlatformIO IDE installed, plus File → Open Folder selecting `VoiceKit/examples/GettingStarted`.*

---

## Step 4 — Configuring VoiceKit

1. In VS Code, click **File → Open Folder...** and select **`VoiceKit/examples/GettingStarted`** (make sure you open the `GettingStarted` folder, not the root `VoiceKit` folder).
2. In the VS Code Explorer sidebar, open the `include/` folder.
3. Duplicate `secrets.example.h` and name the copy **`secrets.h`**.
4. Open `include/secrets.h` and fill in your 2.4 GHz Wi-Fi credentials and your OpenAI API key:

```cpp
#define WIFI_SSID      "Your_2.4GHz_WiFi_Name"
#define WIFI_PASSWORD  "Your_WiFi_Password"
#define OPENAI_API_KEY "sk-proj-Your_OpenAI_API_Key"
```

> **Note on API keys and costs:** You can create an API key at [platform.openai.com](https://platform.openai.com/). OpenAI Realtime is a paid, usage-based API — we recommend setting a small monthly budget limit in your OpenAI billing settings while experimenting. Never share `include/secrets.h` publicly.

5. *(Optional)* Open `include/AppConfig.h` to explore the settings you can customize later:
   - `SYSTEM_PROMPT` — controls how the AI behaves (concise two-sentence replies by default).
   - `OPENAI_VOICE` — choose from `alloy`, `echo`, `shimmer`, `ash`, `ballad`, `coral`, `sage`, or `verse`.
   - `APP_LANGUAGE_FR` — set to `1` to switch both the conversation and the screen labels to French.

> **[SCREENSHOT PLACEHOLDER — Editing secrets.h and AppConfig.h]**
> *Recommended screenshot: VS Code showing `include/AppConfig.h` (with `secrets.h` redacted/blurred if shown).*

---

## Step 5 — Compiling and Uploading

1. With `examples/GettingStarted` open in VS Code, click the **Build** button (`✓`) in the bottom PlatformIO toolbar (or run `pio run` in the terminal).
   - The first build downloads the ESP32-S3 toolchain, M5Unified, M5CoreS3, and LVGL 9 packages, so allow a few minutes.
2. Once the build succeeds, click the **Upload** button (`→`) in the bottom toolbar (or run `pio run -t upload`).
   - *Tip:* If upload does not start automatically, hold the CoreS3 **RESET** button for 2–3 seconds until the green LED lights up, then click **Upload** again.
3. Click the **Serial Monitor** plug icon (or run `pio device monitor`) at `115200` baud to watch the live startup logs.

> **[SCREENSHOT PLACEHOLDER — PlatformIO Build & Serial Monitor]**
> *Recommended screenshot: PlatformIO terminal showing a successful build/upload and clean serial monitor startup logs (with no secrets printed).*

---

## Step 6 — Your First Voice Conversation

Watch the CoreS3 screen as it boots:

1. **Starting...** → **Connecting Wi-Fi...** → **Connecting AI...**
2. When the top-right badge turns green (**Online**) and the center shows **READY — Tap TALK to start**, you are ready!
3. Tap **TALK**. The badge turns red (**LISTENING — Speak now**) and the main button switches to **SEND**.
4. Ask a question in a normal voice, such as:
   > *"Hello! Tell me one fun fact about the ESP32 microcontroller."*
5. Tap **SEND**.
   - VoiceKit checks locally that you actually spoke.
   - The screen shows **PROCESSING — Please wait**, then **SPEAKING — AI is speaking**, and you will hear the AI reply through the CoreS3 speaker!
6. Try the **STOP** button: ask a longer question and tap **STOP** while the AI is speaking. Playback stops immediately and the device returns to **READY** for your next turn.
7. Try a **silent capture**: tap **TALK**, stay silent for two seconds, and tap **SEND**. VoiceKit rejects the empty capture locally (**No speech detected**) without wasting an API call.

> **[IMAGE PLACEHOLDER — UI State Progression]**
> *Recommended photo sequence (4-panel grid): CoreS3 screen in `READY`, `LISTENING` (`SEND` + `STOP` active), `PROCESSING`, and `SPEAKING` states.*

---

## Conclusion — What Comes Next?

Congratulations — you now have a working, responsive AI voice assistant running on an M5Stack CoreS3!

From here, you can:
- **Customize the personality:** Edit `AppConfig::SYSTEM_PROMPT` in `include/AppConfig.h` to turn your CoreS3 into a language tutor, trivia host, or workshop helper.
- **Try a different voice or language:** Change `OPENAI_VOICE` or enable `APP_LANGUAGE_FR 1` in `include/AppConfig.h`.
- **Explore more VoiceKit examples:** Once you are comfortable with `GettingStarted`, check out the other official examples in the [VoiceKit repository](https://github.com/calmtechnology-ch/VoiceKit/tree/main/examples), including transcription display (`TwoClickConversationLVGL`), voice profile settings (`VoiceSettingsDemo`), local hardware tool commands (`LocalToolRegistryDemo`), and offline wake word detection (`WakeWordConversation`).

If you run into any issue, check [docs/TROUBLESHOOTING.md](TROUBLESHOOTING.md) or open a discussion on the VoiceKit GitHub repository. Happy building!
