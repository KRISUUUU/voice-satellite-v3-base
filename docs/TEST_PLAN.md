# TEST PLAN

## Stage 1 – Static validation

- [ ] All 11 package files present in `packages/`
- [ ] All 4 C++ files present in `include/`
- [ ] `sounds/wake_word_triggered.flac` present
- [ ] `secrets.yaml` created from template
- [ ] YAML syntax valid (run `esphome config voice_satellite_v3.yaml`)
- [ ] No duplicate IDs across packages
- [ ] Cross-package ID references resolve (see ARCHITECTURE.md cross-reference table)

## Stage 2 – Compilation

- [ ] Full compile succeeds: `esphome compile voice_satellite_v3.yaml`
- [ ] No compiler warnings in `include/*.cpp`
- [ ] Firmware size within ESP32-S3 flash limits
- [ ] PSRAM allocation succeeds (check build log)

## Stage 3 – Boot test

- [ ] Device boots without restart loops
- [ ] Serial log shows `State: BOOTING` on start
- [ ] LED ring shows spinning cyan (BOOTING) immediately
- [ ] WiFi connects (check serial log)
- [ ] API connects to Home Assistant
- [ ] Serial log shows `State: BOOTING -> IDLE`
- [ ] LED transitions to subtle green breathing (IDLE)
- [ ] `micro_wake_word` starts (check serial log)

## Stage 4 – Functional tests

### Wake word detection
- [ ] Say "okay nabu" → LED turns bright blue, wake beep plays
- [ ] Voice assistant starts, speech captured
- [ ] STT result received → LED shows spinning light-blue (PROCESSING)
- [ ] TTS response plays → LED shows purple pulse (RESPONDING)
- [ ] Pipeline ends → LED returns to green (IDLE)
- [ ] `micro_wake_word` re-arms automatically

### Second wake word
- [ ] Say "hey jarvis" → same flow as above
- [ ] Wake word name correctly forwarded to Home Assistant
- [ ] Correct pipeline selected (if multi-pipeline configured)

### Wake beep
- [ ] Audible FLAC beep plays on wake word detection
- [ ] Beep does not interfere with subsequent TTS playback

### Manual start
- [ ] Press "Start Assistant" button in HA → voice pipeline starts
- [ ] Only works when in IDLE state and not muted

### Mute
- [ ] Toggle mute ON in HA → LED shows dim red (MUTED)
- [ ] Wake word detection stops
- [ ] Voice assistant stops if active
- [ ] Toggle mute OFF → LED returns to IDLE, wake word re-arms

### Error recovery
- [ ] Simulate error (e.g., disconnect HA during pipeline)
- [ ] LED shows flashing red (ERROR)
- [ ] After ~3 seconds, LED returns to IDLE
- [ ] `micro_wake_word` re-arms

### Disconnect / reconnect
- [ ] Disconnect WiFi → LED shows pulsing orange (DISCONNECTED)
- [ ] Reconnect WiFi → API reconnects → LED returns to IDLE
- [ ] Wake word re-arms after reconnect

### Diagnostics
- [ ] WiFi signal sensor reports in HA
- [ ] Uptime sensor reports in HA
- [ ] CPU temperature sensor reports in HA
- [ ] Voice state text sensor shows current state name
- [ ] IP address and SSID text sensors report correctly

## Stage 5 – Stress / stability

- [ ] Leave running for 24 hours without restart
- [ ] Trigger 20+ wake word cycles without failure
- [ ] Rapid mute/unmute toggles do not crash
- [ ] WiFi disconnect/reconnect cycle does not leave device in bad state
- [ ] Memory (heap) remains stable over time (check via serial log)
