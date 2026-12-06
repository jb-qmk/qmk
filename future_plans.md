
# TODO: `~/DM/repo/qmk`

Ten plik zapisuje ustalenia z rozmów z AI, pisane bez kompilacji. Traktować jako sugestie, nie specyfikację.

Zaimplementowane inaczej, niż zapisano poniżej:
- Caps: `CW_TOGG` przy włączonym Caps Locku tylko wyłącza Caps Lock i nie włącza Caps Worda; Caps Lock nie jest zwalniany przy włączeniu Caps Worda.
- `endless`: `count == 0` traktowane jako 1, nie jako wyłączenie diody.
- `keymap.c`: guardy `#ifdef COMMUNITY_MODULE_*` zostają.
- `dynamic_macro` zostaje w `features` w `keymap.json`.

Wartości `*_BLINK_COUNT` dobierasz sam. Nie znam limitów czasu parowania ani ponownego łączenia w modułach CKBT51 i
LKBT51. W kodzie stałe istnieją z wartością 10 (placeholder).

## C. Projekt

**9. Pin CAPS z jednym pisarzem. Na później.** W `k1_*.c`, wewnątrz istniejącego bloku
`#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE`:

```c
// led_state_machine owns the CAPS LED pin, set up by led_states_init() in keyboard_pre_init_kb()
void led_init_ports(void) {}
```

## D. Dokumentacja

**12. Na później:** publikacja modułów jako osobnych repozytoriów z linkiem w awesome-qmk i bardziej entuzjastyczne
README. Diagram led_state_machine jest gotowy i zapisany.

---

## F. Planowanie: nowe funkcje

Ustalona kolejność: **Secure → Enter w chat_mode → Key Lock → kolory warstwy według funkcji → ciemność po przełączniku DIP**.

### 17b. Enter w chat_mode
- Enter podświetlony, dopóki `chat_mode_is_active()`.
- Błysk Entera przy Shift+Enter, gdy tryb jest już aktywny (to pod pamięć mięśniową). Wykrywanie w `pre_process_record_user()`, bo moduł chat_mode połyka Enter przed `process_record_user()`.

### 19. Key Lock do przeciągania trackballem
- `KEY_LOCK_ENABLE = yes` i `QK_LOCK` na WIN_PL obok przycisków myszy. `MS_BTN1` (0x00D1) to zwykły kod, więc Key Lock go utrzyma.
- `QK_LOCK` trzeba dopisać do wyjątków blokady WIN_PL, bo ona połyka wszystko oprócz przycisków myszy i modyfikatorów.
- `cancel_key_lock()` w `reset_transient_state()`, żeby po bezczynności nie został wciśnięty lewy przycisk.
- Podświetlenie zablokowanego klawisza przez RGB pojedynczych klawiszy (moduł z punktu 17).

### 17a. RGB pojedynczych klawiszy, roboczo moduł `key_lights`
- **Widok warstwy:** na warstwie innej niż bazowa świecą tylko klawisze, które coś na niej robią, w kolorze według funkcji. Reszta jest czarna. Liczone automatycznie z keymapy (`KC_TRNS` i `KC_NO` gasną). Odpowiada na pytanie „gdzie są klawisze od RGB?”.
- **API po kodzie klawisza** (`key_lights_set` i `key_lights_flash`): moduł sam znajduje pozycje, pod którymi kod teraz działa. Zastosowania:
    - Enter w chat_mode;
    - `DM_PLY1/2` na czerwono podczas nagrywania („wciśnij, żeby zakończyć”);
    - zablokowany klawisz z Key Lock.
- **Technicznie:** hak `rgb_matrix_indicators_advanced_<module>`, `rgb_matrix_set_color()` i `g_led_config.matrix_co[][]`.

### 17c. Ciemność po przełączniku DIP
- Przełącznik DIP oznacza, że nic nie świeci. `rgb_matrix_disable_noeeprom()` wyłącza już pod-klawiszowe podświetlenie, bo wskaźniki nie są rysowane.
- Osobne diody: nowe API `led_states_set_dark(bool)` na istniejącej ścieżce „ukryj przy uśpieniu”.
- **Do decyzji:** czy dioda CAPS też ma gasnąć? Osierocony Caps Lock i tak zwolni reset.

### Otwarty temat na osobną rozmowę
- `led_state_machine` jako zależność innych modułów. Jak sygnalizacja z secrets, a docelowo z innych modułów, ma docierać do diod bez twardej zależności.

### Odrzucone, żeby nie wracało
- autokorekta (to robią AutoHotkey i Espanso);
- statystyki pisania i WPM;
- MicroPython, Lua, VIA;
- logger w stylu Javy (wystarcza `dprintf`);
- sygnalizacja BT i baterii (99% pracy jest na kablu);
- Leader Key (wymaga pamiętania sekwencji, aliasy na hoście robią to samo);
- Alt Repeat;
- OS Detection (myli się: korpo-Windows służy tylko do zdalnej pracy i ssh);
- `keycode_string` i `select_word` (Ctrl+W w JetBrains jest lepsze);
- statystyki hosta przez Raw HID (praca zdalna);
- home-row mods, combos, Auto Shift, tap-hold na literach (przy wolnym pisaniu dają fałszywe trafienia).
