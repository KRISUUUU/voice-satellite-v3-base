# sounds

Embedded audio files compiled into firmware via the `audio_file` component.

## Current files

- `wake_word_triggered.flac` – short beep played on wake word detection

## Planned (add when available)

- `error.flac` – short error indicator
- `timer_done.flac` – optional timer expiry sound

## Guidelines

- Keep files short (< 1 second)
- Use FLAC or WAV format, mono, 16 kHz
- Moderate volume (not aggressive)
- Clear, distinctive sounds for each UX event
