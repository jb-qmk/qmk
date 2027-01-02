## F. Planowanie: nowe funkcje

### OS autorepeat prediction

Wspólny mechanizm dla Autocorrect i Caps Word. Przytrzymanie klawisza edycyjnego ponad konfigurowalny timeout oznacza
potencjalną utratę synchronizacji z hostem:

- Autocorrect — invalidation bufora.
- Caps Word — zakończenie trybu.

Nie trzeba odtwarzać auto-repeat hosta. Wystarczy wykryć moment, od którego nie możemy ufać własnemu modelowi
edytowanego tekstu.

### Selective USB Remote Wakeup

Restrict USB Remote Wakeup to keys assigned `KC_PWR`, `KC_SLEP` or `KC_WAKE`.

- Scan the entire matrix during USB suspend.
- Consider key assignments across layers; determine the exact layer semantics during implementation.
- Preserve QMK's existing wakeup key suppression to prevent unintended system power actions after resume.
- Investigate linker wrapping of `suspend_wakeup_condition()`.
- Implement entirely within External Userspace / External Overlay, without modifying upstream QMK.

### Generator ćwiczeń poprawnego pisania (luźny pomysł)

Cel: celne trafianie w klawisze, nie WPM. Ćwiczenia układane z własnych słów (`own_*.txt`) pod własne błędy, a postęp
mierzony w normalnej pracy, nie w programie do ćwiczeń. Źródła pomiaru: log czasów klawiszy z konsoli QMK, liczniki
użycia reguł Autocorrect, `seed_*.tsv`. Istniejące trenery (keybr, Monkeytype, Amphetype) mierzą tylko w trakcie
ćwiczeń i optymalizują WPM.

Najpierw diagnoza, skąd jest błąd, dopiero potem kurs:

- przestawienie "z palców": oba klawisze idą w dół prawie jednocześnie i się nakładają (odwrócone `zs`, `zd`:
  odstęp 11-28 ms);
- przestawienie "z głowy": zła kolejność w normalnym rytmie, bez nakładki (`an` zamiast `na`, odstęp 212 ms). Zdarza
  się też w piśmie ręcznym;
- pominięta litera, hipoteza niesprawdzona: podwójna przerwa w miejscu litery oznacza klawisz, który nie zaskoczył,
  normalny rytm oznacza literę, która wypadła w głowie.

Ćwiczenia mają szansę pomóc na część "z palców". Dla reszty zostaje Autocorrect.

Wyniki robocze z krótkiego logu (33 minuty pisania, 1926 par kolejnych liter):

- 19% par liter się nakłada (następny klawisz w dół, zanim poprzedni wróci). To normalna technika, nie błąd: z 365
  nakładek 360 wyszło w dobrej kolejności;
- błędów kolejności było 5: trzy odwrócone dwuznaki i dwa przestawienia poprawione Backspace'em;
- par z odstępem do 30 ms było 43, wszystkie odwrócone dwuznaki są wśród nich;
- innych kandydatów na combo poza `sz`, `cz`, `dz` nie ma: `st` odpada przez angielskie `ts` (`tests`), `ch` przez
  `chce`;
- `COMBO_TERM`: każda wartość od 30 do 160 ms daje na tym logu ten sam wynik. Koszt to wstrzymanie każdego `s`, `c`,
  `d`, `z`: średnio 83 ms przy 100, 48 ms przy 50 (wyliczone, nie zmierzone);
- profil z `calibrate.py` (400 literówek): pominięta litera 30%, przestawienie 25%, pomyłki z AltGr 14%, zamiana
  `a`/`e` 4% (klawisze nie sąsiadują, więc to nie jest błąd motoryczny).

Możliwy pierwszy krok, bez nowej aplikacji do pisania: trzy skrypty offline. Profil błędów, generator lekcji (plik
tekstowy do istniejącego trenera) i porównanie profilu po kilku tygodniach. AI tylko do układania zdań z listy słów
docelowych. Log nie opuszcza komputera: zawiera wszystko, co zostało wpisane.

Do rozstrzygnięcia:

- pisanie dziesięcioma palcami od nowa czy celniejsze trafianie obecną techniką (log nie widzi, którym palcem);
- czy lista słów docelowych może wyjść do modelu w chmurze;
- istniejący trener czy własny, który sam zbiera czasy;
- przed czymkolwiek: diagnoza na długim logu.

### Odrzucone, żeby nie wracało

- statystyki pisania i WPM;
- MicroPython, Lua, VIA;
- Leader Key (wymaga pamiętania sekwencji, aliasy na hoście robią to samo);
- Alt Repeat;
- `keycode_string` i `select_word` (Ctrl+W w JetBrains jest lepsze);
- home-row mods, combos, Auto Shift, tap-hold na literach (przy wolnym pisaniu dają fałszywe trafienia).
