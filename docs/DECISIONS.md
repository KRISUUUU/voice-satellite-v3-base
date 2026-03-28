# DECISIONS

## Swiadome decyzje projektowe

### 1. Zostajemy przy ESPHome, ale w wersji modularnej
Powod:
- szybki rozwoj
- dobra integracja z Home Assistant
- nowoczesny stos oparty na ESP-IDF
- mniejszy koszt niz pelny rewrite do czystego ESP-IDF

### 2. Projekt jest media-player-first
Powod:
- lepsza architektura audio
- lepsza sciezka do lokalnych dzwiekow
- wieksza elastycznosc dla UX i mediow

### 3. Lokalne dzwieki sa oparte o osadzone pliki audio
Powod:
- lepsza jakosc i przewidywalnosc UX
- brak zaleznosci od RTTTL
- mozliwosc uzywania spojnych assetow audio

### 4. Brak BLE/Bluetooth
Powod:
- node ma byc zoptymalizowany pod audio/voice
- ograniczenie ryzyka problemow zasobowych
- uproszczenie firmware
