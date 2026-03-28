# ARCHITECTURE

## Design principle

The project is organized like modern embedded firmware while leveraging ESPHome's strengths: declarative YAML for hardware/config, C++ includes for logic, and packages for modularity.

## System layers

### 1. Configuration layer (`packages/*.yaml`)

YAML files define hardware, components, and high-level automation:

| Package              | Responsibility                                   |
|----------------------|--------------------------------------------------|
| `00_base.yaml`       | ESPHome metadata, project info, C++ includes     |
| `10_device.yaml`     | ESP32-S3 variant, board, flash, PSRAM            |
| `20_network.yaml`    | WiFi, API encryption, OTA, logger, safe mode     |
| `30_audio_input.yaml`| I2S mic bus, microphone component                |
| `31_audio_output.yaml`| I2S amp bus, speaker, mixer, media player, audio files |
| `40_voice_assist.yaml`| Voice assistant pipeline, callbacks, state transitions |
| `41_wake_words.yaml` | micro_wake_word with two models + per-model triggers |
| `50_led_ring.yaml`   | WS2812 LED strip, addressable_lambda effect      |
| `60_buttons.yaml`    | Mute switch, manual start button, restart button |
| `70_diagnostics.yaml`| Sensors: WiFi, uptime, temperature, voice state  |
| `80_state_machine.yaml`| Global state variable, transition + recovery scripts |

### 2. Logic layer (`include/*.h`, `include/*.cpp`)

C++ files implement logic that is too complex or repetitive for YAML lambdas:

- **`voice_state.h/cpp`** – `VoiceState` enum, `to_string()`, integer constants for YAML use.
- **`led_renderer.h/cpp`** – `render_leds()` function called from the LED addressable_lambda. Contains all animation logic (spin, pulse, flash) keyed to the current state.

### 3. Extension layer (`my_components/`)

Reserved for a full local ESPHome component if YAML + includes become insufficient. Currently unused.

## State machine

Central model: a single `int` global (`current_voice_state`) mapped to `VoiceState` enum values.

**States:**

| Value | State        | Meaning                                  |
|-------|--------------|------------------------------------------|
| 0     | BOOTING      | Device starting, waiting for HA          |
| 1     | DISCONNECTED | WiFi or API connection lost              |
| 2     | IDLE         | Ready, wake word detection active        |
| 3     | LISTENING    | Microphone capturing user speech         |
| 4     | PROCESSING   | STT / intent processing on HA side       |
| 5     | RESPONDING   | TTS audio playing                        |
| 6     | MUTED        | Mute active, wake word disabled          |
| 7     | ERROR        | Transient error, auto-recovers in 3 s    |

**Rules:**

- All transitions go through the `set_voice_state` script.
- LED renderer reads `current_voice_state` but never writes it.
- Wake word arm/disarm is centralized in scripts, not scattered across callbacks.
- Error recovery uses a restart-mode script with a 3-second delay.

## Audio pipeline

```
I2S Mic Bus ──► microphone (mic_i2s)
                   │
                   ├──► micro_wake_word (okay_nabu, hey_jarvis)
                   └──► voice_assistant (va)
                              │
                              ▼
                        media_player (voice_media_player)
                              │
                     ┌────────┴────────┐
                     ▼                 ▼
              announcement_input   media_input
                     │                 │
                     └────────┬────────┘
                              ▼
                     main_speaker_mixer
                              │
                              ▼
                   physical_speaker_output
                              │
                              ▼
                        I2S Amp Bus
```

## Cross-reference map (IDs used across packages)

| ID                        | Defined in        | Used by                    |
|---------------------------|-------------------|----------------------------|
| `mic_i2s`                 | 30_audio_input    | 40_voice_assist, 41_wake_words |
| `voice_media_player`      | 31_audio_output   | 40_voice_assist            |
| `announcement_input`      | 31_audio_output   | 41_wake_words              |
| `wake_beep`               | 31_audio_output   | 41_wake_words              |
| `va`                      | 40_voice_assist   | 60_buttons                 |
| `mww`                     | 41_wake_words     | 40_voice_assist, 60_buttons, 80_state_machine |
| `mute_switch`             | 60_buttons        | 40_voice_assist, 41_wake_words, 80_state_machine |
| `led_ring`                | 50_led_ring       | 00_base (on_boot)          |
| `current_voice_state`     | 80_state_machine  | 50_led_ring, 60_buttons, 70_diagnostics |
| `set_voice_state`         | 80_state_machine  | 40_voice_assist, 41_wake_words, 60_buttons |
| `handle_pipeline_end`     | 80_state_machine  | 40_voice_assist            |
| `handle_error_recovery`   | 80_state_machine  | 40_voice_assist            |
