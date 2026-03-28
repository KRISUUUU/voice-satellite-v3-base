# Changelog

All notable changes to this project will be documented in this file.

The format is based on Keep a Changelog and this project aims to follow Semantic Versioning.

## [1.0.0] - 2025-03-28

### Added
- Full implementation of all 11 YAML packages
- Central state machine with 8 states (BOOTING, DISCONNECTED, IDLE, LISTENING, PROCESSING, RESPONDING, MUTED, ERROR)
- `set_voice_state` script as single point of state transition
- `handle_pipeline_end` and `handle_error_recovery` scripts
- Voice assistant pipeline with full callback integration
- `micro_wake_word` with two models: `okay_nabu` and `hey_jarvis`
- Per-model `on_wake_word_detected` triggers with wake word forwarding
- Embedded wake beep via `audio_file` component (`sounds/wake_word_triggered.flac`)
- Speaker media player with mixer (announcement + media pipelines)
- LED ring with `addressable_lambda` effect driven by C++ `render_leds()`
- Animated LED patterns: spin, pulse, flash, breathing per state
- Mute switch with wake word stop/start
- Manual assistant start button
- Diagnostics: WiFi signal, uptime, CPU temperature, IP, SSID, voice state text
- Full documentation update (README, ARCHITECTURE, AUDIO_AND_VOICE, TEST_PLAN)

### Changed
- Replaced skeleton `includes` list with directory include (`include/`)
- Replaced `LedStyle` struct with `render_leds()` function for animations
- Added `static constexpr int` state constants in `voice_state.h` for YAML use
- Updated `min_version` to `2025.6.0`
- Renamed `sounds/sounds_wake_word_triggered.flac` to `sounds/wake_word_triggered.flac`

## [0.1.0] - Draft
### Added
- Initial repository bootstrap
- README and AGENTS.md
- Project documentation package
- Package skeletons for ESPHome modular structure
- Include skeletons for state machine and LED renderer
- Placeholder local component
- Placeholder sounds directory
- Initial scripts and CI workflow
