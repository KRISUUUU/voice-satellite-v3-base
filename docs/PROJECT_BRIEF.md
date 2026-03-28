# PROJECT BRIEF

## Nazwa projektu
ESP32-S3 Voice Satellite v3

## Problem
Dotychczasowa wersja projektu byla zbyt monolityczna, trudna do utrzymania i oparta o jeden duzy plik YAML.

## Cel
Zaprojektowac od nowa najlepsza mozliwa wersje satelity glosowego dla Home Assistant, zachowujac:
- nowoczesnosc
- modularnosc
- wysoka jakosc kodu
- dobry UX audio
- zgodnosc z aktualnym stosem ESPHome + Home Assistant

## Wymagania glowne
- modularny podzial na pliki
- media-player-first
- lokalny wake word
- dwa wake wordy
- obsluga dwoch pipeline'ow w Home Assistant
- lokalny dzwiek aktywacji mikrofonu
- LED state machine
- brak BLE
- dokumentacja i test plan od poczatku
