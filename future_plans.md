## F. Planowanie: nowe funkcje

Ustalona kolejność: **Secure → Enter w chat_mode → Key Lock → kolory warstwy według funkcji → ciemność po przełączniku DIP**.

### 17b. Enter w chat_mode
- Enter podświetlony, dopóki `chat_mode_is_active()`.
- Błysk Entera przy Shift+Enter, gdy tryb jest już aktywny (to pod pamięć mięśniową). Wykrywanie w `pre_process_record_user()`, bo moduł chat_mode połyka Enter przed `process_record_user()`.

### 17a. RGB pojedynczych klawiszy, roboczo moduł `key_lights`
- **Widok warstwy:** na warstwie innej niż bazowa świecą tylko klawisze, które coś na niej robią, w kolorze według funkcji. Reszta jest czarna. Liczone automatycznie z keymapy (`KC_TRNS` i `KC_NO` gasną). Odpowiada na pytanie „gdzie są klawisze od RGB?”.
- **API po kodzie klawisza** (`key_lights_set` i `key_lights_flash`): moduł sam znajduje pozycje, pod którymi kod teraz działa. Zastosowania:
    - Enter w chat_mode;
    - `DM_PLY1/2` na czerwono podczas nagrywania („wciśnij, żeby zakończyć”);
    - Enter podczas aktywnego Drag Lock.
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
