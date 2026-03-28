# AGENTS.md

Ten plik definiuje zasady pracy agenta AI/Codexa w tym repozytorium.

## Zrodlo prawdy

Przed wprowadzeniem zmian agent MUSI przeczytac i zastosowac sie do:

- `README.md`
- `docs/PROJECT_BRIEF.md`
- `docs/ARCHITECTURE.md`
- `docs/HARDWARE.md`
- `docs/AUDIO_AND_VOICE.md`
- `docs/TEST_PLAN.md`
- `docs/DECISIONS.md`

Jesli implementacja wymusi odejscie od dokumentow, agent ma:
1. jawnie wskazac odchylenie,
2. uzasadnic je,
3. zaktualizowac odpowiedni dokument.

## Twarde wymagania

Agent NIE moze:
- budowac monolitycznego jednego YAML-a,
- rozpraszac logiki LED/state po wielu callbackach bez centralnego modelu stanu,
- uzywac BLE/Bluetooth,
- uzywac RTTTL do podstawowych dzwiekow UX,
- uzywac usunietych custom components,
- wymyslac nieistniejacych komponentow ESPHome.

Agent MUSI:
- uzywac `packages` do modularizacji konfiguracji,
- uzywac `include/` dla bardziej zlozonej logiki C/C++,
- trzymac sie architektury media-player-first,
- uzywac `audio_file` dla lokalnych dzwiekow,
- uzywac `speaker` media player jako glownej sciezki audio,
- projektowac z mysla o dwoch wake wordach i dwoch pipeline'ach po stronie Home Assistant,
- aktualizowac dokumentacje wraz z kodem.

## Wymagania funkcjonalne

Firmware ma wspierac:
- lokalny wake word,
- dwa wake wordy,
- przekazywanie wykrytego wake word do `voice_assistant.start`,
- lokalny dzwiek aktywacji mikrofonu,
- lokalny dzwiek bledu,
- TTS i announcement pipeline,
- media pipeline,
- mute switch,
- reczny start asystenta,
- auto re-arm,
- recovery po bledzie,
- LED state machine,
- diagnostyke.

## Styl pracy

1. Najpierw czytaj dokumenty.
2. Potem zaproponuj plan zmian.
3. Potem generuj lub modyfikuj pliki.
4. Potem zaktualizuj dokumentacje.
5. Potem wykonaj lub opisz testy.
6. Na koncu wypisz ryzyka i zalozenia.
