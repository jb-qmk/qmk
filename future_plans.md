## F. Planowanie: nowe funkcje

### Os autorepeat prediction

Przewidywanie os autorepeat - czyli za długo trzymane klawisze edycyjne inwalidują bufor, to samo w caps (niech się wyłącza)


### Autocorrect stats

Jakieś statusy skuteczności `autocorrect`, zapisywane w EEPROM, nie wiem jak, pewnie w clustrach albo co, bo się nie zmieści.

### 17c. Ciemność po przełączniku DIP
- Przełącznik DIP oznacza, że nic nie świeci. `rgb_matrix_disable_noeeprom()` wyłącza już pod-klawiszowe podświetlenie, bo wskaźniki nie są rysowane.
- Osobne diody: nowe API `led_states_set_dark(bool)` na istniejącej ścieżce „ukryj przy uśpieniu”.
- **Do decyzji:** czy dioda CAPS też ma gasnąć? Osierocony Caps Lock i tak zwolni reset.

### Selective USB Remote Wakeup

Restrict USB Remote Wakeup to keys assigned `KC_PWR`, `KC_SLEP` or `KC_WAKE`.

- Scan the entire matrix during USB suspend.
- Consider key assignments across layers; determine the exact layer semantics during implementation.
- Preserve QMK's existing wakeup key suppression to prevent unintended system power actions after resume.
- Investigate linker wrapping of `suspend_wakeup_condition()`.
- Implement entirely within External Userspace / External Overlay, without modifying upstream QMK.

### Odrzucone, żeby nie wracało
- statystyki pisania i WPM;
- MicroPython, Lua, VIA;
- Leader Key (wymaga pamiętania sekwencji, aliasy na hoście robią to samo);
- Alt Repeat;
- `keycode_string` i `select_word` (Ctrl+W w JetBrains jest lepsze);
- statystyki hosta przez Raw HID (praca zdalna);
- home-row mods, combos, Auto Shift, tap-hold na literach (przy wolnym pisaniu dają fałszywe trafienia).
