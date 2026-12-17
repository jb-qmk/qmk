## F. Planowanie: nowe funkcje

### OS autorepeat prediction

Wspólny mechanizm dla Autocorrect i Caps Word. Przytrzymanie klawisza edycyjnego ponad konfigurowalny timeout oznacza
potencjalną utratę synchronizacji z hostem:

- Autocorrect — invalidation bufora.
- Caps Word — zakończenie trybu.

Nie trzeba odtwarzać auto-repeat hosta. Wystarczy wykryć moment, od którego nie możemy ufać własnemu modelowi
edytowanego tekstu.

### Autocorrect stats

Jakieś statusy skuteczności `autocorrect`, zapisywane w EEPROM, nie wiem jak, pewnie w clustrach albo co, bo się nie
zmieści.

- Globalne — liczba sprawdzonych słów i wykonanych korekcji.
- Per-rule — identyfikacja rzeczywiście wykorzystywanych reguł, potencjalnie z agregacją lub ograniczeniem do
  najczęściej używanych.

Drugi poziom jest szczególnie interesujący.

- Pozwoliłby zamknąć pętlę pomiędzy generatorem słownika a jego rzeczywistym wykorzystaniem.
- Ranking oparty obecnie na częstotliwości występowania słów i modelu literówek zostałby uzupełniony o empiryczne dane z
  pisania.

### 17c. Ciemność po przełączniku DIP

- Przełącznik DIP oznacza, że nic nie świeci. `rgb_matrix_disable_noeeprom()` wyłącza już pod-klawiszowe podświetlenie,
  bo wskaźniki nie są rysowane.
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
- home-row mods, combos, Auto Shift, tap-hold na literach (przy wolnym pisaniu dają fałszywe trafienia).
