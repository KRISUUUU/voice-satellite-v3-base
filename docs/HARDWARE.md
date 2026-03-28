# HARDWARE

## Platforma
- ESP32-S3
- PSRAM
- konfiguracja zorientowana na audio/voice

## Pinout

### Mikrofon I2S
- BCLK: GPIO15
- LRCLK: GPIO16
- DATA: GPIO6

### Wzmacniacz I2S
- BCLK: GPIO4
- LRCLK: GPIO5
- DATA: GPIO11

### LED ring
- GPIO21
- 12 LED

## Zasady
- zachowac obecny pinout, chyba ze pojawi sie swiadoma decyzja projektowa o jego zmianie
- zmiana pinoutu wymaga aktualizacji tego dokumentu i README
- node ma byc wyspecjalizowany do voice/audio
- unikamy BLE/Bluetooth
