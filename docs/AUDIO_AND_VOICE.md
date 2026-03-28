# AUDIO AND VOICE

## Goals

The audio and voice layer provides:
- Fast wake word activation with audible + visual feedback
- Clear voice UX (state-driven LED + local sounds)
- Correct Assist pipeline operation (capture → STT → intent → TTS)
- Predictable behavior on errors and disconnects
- Support for two wake words routing to different HA pipelines

## Architecture

### Media-player-first

Audio output uses a **speaker media player** with a mixer:

```
announcement_input ──┐
                     ├── main_speaker_mixer ──► physical_speaker_output ──► I2S Amp
media_input ─────────┘
```

- **Announcement pipeline** – carries TTS responses and local UX sounds.
- **Media pipeline** – carries media/music playback from Home Assistant.
- The mixer combines both streams to the physical speaker.

### Microphone

- I2S external ADC, 16-bit, 16 kHz, left channel.
- Shared between `micro_wake_word` and `voice_assistant` (exclusive at any given time).

### Voice assistant

- `voice_assistant` component with `media_player` output (not raw speaker).
- `use_wake_word: false` – wake word handled externally by `micro_wake_word`.
- Audio processing: noise suppression level 2, auto gain 31 dBFS, volume multiplier 2.0.

### Wake word detection

- `micro_wake_word` runs on-device with TensorFlow Lite.
- Two models: `okay_nabu` and `hey_jarvis`.
- Each model has a per-model `on_wake_word_detected` trigger.
- On detection:
  1. Stop `micro_wake_word` (release microphone).
  2. Set state to LISTENING.
  3. Play embedded wake beep via `speaker.play_audio_file`.
  4. Start `voice_assistant` with the `wake_word` parameter.
- After pipeline ends: re-arm `micro_wake_word` (unless muted).

## Embedded audio files

Local UX sounds are embedded in firmware via the `audio_file` component (no network dependency, no RTTTL).

| ID              | File                              | Purpose                    |
|-----------------|-----------------------------------|----------------------------|
| `wake_beep`     | `sounds/wake_word_triggered.flac` | Played on wake word detect |
| `error_beep`    | *(placeholder)*                   | Played on error            |
| `timer_done_beep`| *(placeholder)*                  | Played on timer expiry     |

To add error/timer sounds:
1. Place the audio file in `sounds/` (FLAC or WAV, short, mono, 16 kHz).
2. Uncomment the corresponding entry in `packages/31_audio_output.yaml`.
3. Add a playback action where needed (e.g., in `handle_error_recovery`).

## UX flow

```
Wake word detected
  ├── LED → LISTENING (bright blue pulse)
  ├── Speaker → wake beep (FLAC)
  └── voice_assistant.start(wake_word=...)

User speaks...
  └── LED → LISTENING

Speech ends (VAD)
  └── LED → PROCESSING (spinning light-blue)

STT + intent processing on HA...

TTS starts
  └── LED → RESPONDING (purple pulse)

TTS audio plays through announcement pipeline...

Pipeline ends
  ├── LED → IDLE (subtle green breathing)
  └── micro_wake_word.start() (re-arm)

On error:
  ├── LED → ERROR (flashing red, 3 s)
  └── auto-recover → IDLE + re-arm
```

## Home Assistant multi-pipeline setup

The ESPHome device sends the detected wake word name as part of the voice pipeline start request. Home Assistant can use this to select the appropriate pipeline.

**Option A – Native mapping (preferred if supported):**
In Home Assistant Settings > Voice assistants, map wake words to pipelines directly.

**Option B – Automation:**
Create an automation triggered by `assist_satellite_wake_word_detected` that checks the `wake_word` field and calls the appropriate pipeline.

## Deviations and rationale

- **`min_version` set to `2025.6.0`** instead of `2026.3.1` from the original skeleton, to use a version within ESPHome's known release history. Adjust upward once the target ESPHome version is confirmed.
- **`speaker.play_audio_file` action** – the exact action name for playing embedded audio files through a speaker may vary between ESPHome versions. Verify against the ESPHome changelog for the version in use. The architectural approach (embedded file → announcement speaker) is stable regardless of the exact action name.
