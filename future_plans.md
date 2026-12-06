
# TODO: `~/DM/repo/qmk`

## B. Błędy

**3. [done] Kolejność argumentów mrugania BT**
w [keychron_bluetooth.c:622-625](keyboards/jbanaszczyk/common/bluetooth/keychron_bluetooth.c#L622-L625). Poprawić razem
z punktem 4:

```c
// was: led_states_blink_with(indication_token, PAIRING_BLINK_HALF_PERIOD_MS, PAIRING_BLINK_HALF_PERIOD_MS, 0);
led_states_blink_with(indication_token, PAIRING_BLINK_COUNT, PAIRING_BLINK_HALF_PERIOD_MS, PAIRING_BLINK_HALF_PERIOD_MS);
led_states_blink_with(indication_token, RECONNECTING_BLINK_COUNT, RECONNECTING_BLINK_HALF_PERIOD_MS, RECONNECTING_BLINK_HALF_PERIOD_MS);
```

Wartości `*_BLINK_COUNT` musisz dobrać sam. Nie znam limitów czasu parowania ani ponownego łączenia w modułach CKBT51 i
LKBT51.

**4. [done] Usunięcie `endless` z led_state_machine.** Zmiany
w [led_state_machine.c](modules/jbanaszczyk/led_state_machine/led_state_machine.c):

```c
typedef struct {
    bool     output;
    bool     timed;
    uint16_t pulses_left;          // 'endless' removed
    uint32_t on_ms;
    uint32_t off_ms;
    uint32_t phase_started_at;
} fsm_t;

// tick_fsm()
    if (fsm->output && --fsm->pulses_left == 0) {
        set_steady(fsm, false);
        return false;
    }

// start_pulses()
    if (on_ms == 0 || count == 0) {
        led_states_off(token);
        return;
    }
    // ... no 'fsm->endless = ...'
```

Trzeba też poprawić komentarz w nagłówku („A count of 0 blinks until…”) i README, tak żeby `count` równy 0 oznaczał
wyłączenie diody.

**5. [done] KONIECZNIE: przerwać nagrywanie makra przy resecie.**

```c
static void reset_transient_state(void) {
    dynamic_macro_stop_recording(); // no-op when not recording; calls dynamic_macro_record_end_user()
    clear_keyboard();
    // ...
}
```

**6. [done] Dioda CAPS w keymapie `default`.** Zmiana w `led_update_ports()` w obu plikach `k1_*.c`:

```c
    bool active = led_state.caps_lock;
#ifdef CAPS_WORD_ENABLE
    active = active || is_caps_word_on();
#endif
```

## C. Projekt

**7. [done] Nowa obsługa Caps Locka.** Usunąć `enforce_caps_lock_off()` oraz `tap_code(KC_CAPS)` z resetu po bezczynności. W
zamian jedno żądanie, wykonywane z opóźnieniem. Caps Lock jest zwalniany przy **włączeniu** Caps Worda, bo Shift z
włączonym Caps Lockiem daje małe litery.

```c
#define CAPS_LOCK_RELEASE_WINDOW_MS 2000

static bool     caps_lock_release_pending;
static uint32_t caps_lock_release_requested_at;

static void request_caps_lock_off(void) {
    caps_lock_release_pending      = true;
    caps_lock_release_requested_at = timer_read32();
}

static void caps_lock_release_task(void) {
    if (!caps_lock_release_pending) {
        return;
    }
    if (host_keyboard_led_state().caps_lock) {
        caps_lock_release_pending = false; // one tap per request, never a second one
        tap_code(KC_CAPS);
    } else if (timer_elapsed32(caps_lock_release_requested_at) > CAPS_LOCK_RELEASE_WINDOW_MS) {
        caps_lock_release_pending = false;
    }
}

void caps_word_set_user(bool active) {
    if (active) {
        request_caps_lock_off();
        caps_word_position = 0;
    }
    led_update_ports(host_keyboard_led_state());
}

static void reset_transient_state(void) {
    // ... as now, plus:
    request_caps_lock_off();          // covers both the idle reset and the wake-up
}

void housekeeping_task_user(void) {
    caps_lock_release_task();
    // ... idle reset without tap_code(KC_CAPS)
}
```

Ograniczenie: QMK nie odróżnia świeżego raportu stanu diod od starej wartości sprzed uśpienia.

**8. [done] Czysty `default`.**

[keyboards/jbanaszczyk/info.json](keyboards/jbanaszczyk/info.json):

```json
{
  "maintainer": "jbanaszczyk",
  "features": {
    "bootmagic": true,
    "extrakey": true,
    "nkro": true
  },
  "modules": [
    "jbanaszczyk/led_state_machine"
  ]
}
```

[layouts/tkl_ansi/jbanaszczyk/keymap.json](layouts/tkl_ansi/jbanaszczyk/keymap.json):

```json
{
  "modules": [
    "jbanaszczyk/chat_mode",
    "jbanaszczyk/help",
    "jbanaszczyk/secrets"
  ],
  "config": {
    "features": {
      "caps_word": true,
      "console": true,
      "dynamic_macro": true,
      "mousekey": true
    },
    "rgb_matrix": {
      ...
      as
      now
      ...
    }
  }
}
```

- `deferred_exec` wylatuje, bo żaden plik `.c` go nie używa.
- **Do sprawdzenia przy kompilacji:** czy `modules` w keymap.json dopisuje się do listy z poziomu klawiatury, czy ją
  zastępuje. Jeśli zastępuje, trzeba tam wpisać wszystkie cztery moduły.
- Do rozważenia: przenieść `KEYBOARD_SHARED_EP = yes` (potrzebne dla raw HID) z `keyboards/jbanaszczyk/rules.mk` do
  `users/jbanaszczyk/rules.mk`.

**9. Pin CAPS z jednym pisarzem.** W `k1_*.c`, wewnątrz istniejącego bloku
`#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE`:

```c
// led_state_machine owns the CAPS LED pin, set up by led_states_init() in keyboard_pre_init_kb()
void led_init_ports(void) {}
```

**10. [done] Userspace: `#error` zamiast `#ifdef`.** Usunąć guardy `COMMUNITY_MODULE_*` z `jbanaszczyk.c` i `keymap.c`. Na
górze `jbanaszczyk.c` dodać:

```c
#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    error "users/jbanaszczyk requires module jbanaszczyk/led_state_machine"
#endif
#ifndef COMMUNITY_MODULE_HELP_ENABLE
#    error "users/jbanaszczyk requires module jbanaszczyk/help"
#endif
#ifndef COMMUNITY_MODULE_SECRETS_ENABLE
#    error "users/jbanaszczyk requires module jbanaszczyk/secrets"
#endif
#ifndef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    error "users/jbanaszczyk requires module jbanaszczyk/chat_mode"
#endif
```

> `keymap.c` - tu zostaje. Jest `keyboard_post_init_help_user` sporo `#ifdef` których nie używam, będzie mylące. Wystarczy, że jbanaszczyk.c się nie skompiluje z diagnostyką      

## D. Dokumentacja

**11.** [done] W [users/jbanaszczyk/readme.md](users/jbanaszczyk/readme.md) usunąć wzmiankę o zakomentowanej diagnostyce LED
pod F9–F12. Tej diagnostyki nie ma od commita `781d0fd`.

**12. Na później:** publikacja modułów jako osobnych repozytoriów z linkiem w awesome-qmk i bardziej entuzjastyczne
README. Diagram led_state_machine jest gotowy i zapisany.

---

## 13. `modules/jbanaszczyk/macro_feedback/`

**qmk_module.json**
```json
{
  "module_name": "Macro Feedback",
  "maintainer": "jbanaszczyk",
  "license": "BSL-1.0",
  "features": { "dynamic_macro": true }
}
```

**macro_feedback.h**
```c
#pragma once

// Stops a running dynamic macro recording; no-op when not recording.
void macro_feedback_reset(void);
```

**macro_feedback.c**
```c
// Dynamic macro feedback on the indicator LED: long flash = start, short flash per recorded key,
// double flash = end.
// DM_PLYx while recording stops the recording (no nesting). The release then reaches the core,
// which plays that macro: PLY1 = "stop and play what I just recorded".

#include QMK_KEYBOARD_H
#include "led_state_machine.h"
#include "macro_feedback.h"

#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    error "jbanaszczyk/macro_feedback requires module jbanaszczyk/led_state_machine"
#endif

static led_states_token_t token;
static bool               recording;

void keyboard_post_init_macro_feedback(void) {
    token = led_states_allocate();
}

bool pre_process_record_macro_feedback(uint16_t keycode, keyrecord_t *record) {
    if (recording && record->event.pressed && (keycode == DM_PLY1 || keycode == DM_PLY2)) {
        dynamic_macro_stop_recording();
        return false;
    }
    return true;
}

void macro_feedback_reset(void) {
    dynamic_macro_stop_recording();
}

// The module takes the _kb layer of the dynamic macro callbacks; nothing in keyboards/ defines them.
bool dynamic_macro_record_start_kb(int8_t direction) {
    recording = true;
    led_states_flash(token);
    return dynamic_macro_record_start_user(direction);
}

bool dynamic_macro_record_key_kb(int8_t direction, keyrecord_t *record) {
    if (record->event.pressed) {
        led_states_flash(token);
    }
    return dynamic_macro_record_key_user(direction, record);
}

bool dynamic_macro_record_end_kb(int8_t direction) {
    recording = false;
    led_states_blink(token, 2);
    return dynamic_macro_record_end_user(direction);
}
```

## 14. `users/jbanaszczyk/caps.{h,c}`

**caps.h**
```c
#pragma once

// Caps Word off and Caps Lock released; called from reset_transient_state().
void caps_reset(void);

// Call from housekeeping_task_user().
void caps_task(void);
```

**caps.c**
```c
// Caps Word with Polish letters; Backspace/Left before the start of the word ends it.
// Caps Lock is released when Caps Word turns on (Shift + Caps Lock = lowercase) and on every reset.

#include QMK_KEYBOARD_H
#include "keymap_extras/keymap_polish.h"
#include "caps.h"

#ifndef CAPS_WORD_ENABLE
#    error "users/jbanaszczyk requires feature caps_word"
#endif

// ---- Caps Lock release -------------------------------------------------------------------------
// One tap per request. Waits for the host to report Caps Lock (e.g. after plug-in or wakeup),
// gives up after the window. Limit: a stale pre-suspend LED state looks the same as a fresh one.

#define CAPS_LOCK_RELEASE_WINDOW_MS 2000

static bool     caps_lock_release_pending;
static uint32_t caps_lock_release_requested_at;

static void request_caps_lock_off(void) {
    caps_lock_release_pending      = true;
    caps_lock_release_requested_at = timer_read32();
}

void caps_task(void) {
    if (!caps_lock_release_pending) {
        return;
    }
    if (host_keyboard_led_state().caps_lock) {
        caps_lock_release_pending = false;
        tap_code(KC_CAPS);
    } else if (timer_elapsed32(caps_lock_release_requested_at) > CAPS_LOCK_RELEASE_WINDOW_MS) {
        caps_lock_release_pending = false;
    }
}

void caps_reset(void) {
    caps_word_off();
    request_caps_lock_off();
}

// ---- Caps Word ---------------------------------------------------------------------------------

static uint16_t caps_word_position;

void caps_word_set_user(bool active) {
    if (active) {
        request_caps_lock_off();
        caps_word_position = 0;
    }
    led_update_ports(host_keyboard_led_state());
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case KC_BSPC:
        case KC_LEFT:
            if (caps_word_position == 0) {
                return false;
            }
            --caps_word_position;
            return true;

        case KC_A ... KC_Z:
        case KC_MINS:
        case PL_AOGO:
        case PL_CACU:
        case PL_EOGO:
        case PL_LSTR:
        case PL_NACU:
        case PL_OACU:
        case PL_SACU:
        case PL_ZDOT:
        case PL_ZACU:
            add_weak_mods(MOD_BIT(KC_LSFT));
            ++caps_word_position;
            return true;

        case KC_1 ... KC_0:
        case KC_UNDS:
            ++caps_word_position;
            return true;

        case KC_DEL:
            return true;

        default:
            return false;
    }
}
```

**users/jbanaszczyk/rules.mk**
```make
SRC += jbanaszczyk.c caps.c
```

## Co się zmienia w `jbanaszczyk.c`

- **Usunąć:**
    - całą sekcję „Dynamic macros” poza `dynamic_macro_valid_key_user()` dla secrets;
    - DM_PLY z `pre_process_record_user()`;
    - `macro_recording_led_token` z `keyboard_post_init_user()`;
    - sekcję „Word caps”;
    - `enforce_caps_lock_off()`;
    - `tap_code(KC_CAPS)` w resecie po bezczynności.
- **Dodać:**

```c
#include "caps.h"
#include "macro_feedback.h"

static void reset_transient_state(void) {
    macro_feedback_reset();
    clear_keyboard();
    layer_clear();
    default_layer_set(1UL << 0);
    caps_reset();
    chat_mode_reset();
}

void housekeeping_task_user(void) {
    caps_task();
    if (last_input_activity_elapsed() < IDLE_RESET_TIMEOUT_MS) {
        idle_reset_done = false;
        return;
    }
    if (idle_reset_done) {
        return;
    }
    idle_reset_done = true;
    reset_transient_state();
}
```

- **W `keymap.json`:**
    - dopisać `"jbanaszczyk/macro_feedback"` do `modules`;
    - `dynamic_macro` zniknie z `features`, bo moduł włącza go sam.
    - Nadal nie wiem, czy lista `modules` z keymapy dopisuje się do listy z klawiatury, czy ją zastępuje (TODO 8). Sprawdzi to pierwsza kompilacja.

---

14. users/jbanaszczyk/caps.{c,h} (nowy plik, SRC += caps.c). Do zrobienia.
    Nie jest modułem, bo Caps Word nie ma haka _kb, a moduł musiałby przejąć caps_word_*_user. Plik zawiera:

Caps Word z polskimi literami i licznikiem pozycji (przeniesiony z jbanaszczyk.c);
zwolnienie Caps Locka z punktu 7.
Eksportuje caps_reset() (wyłącza Caps Word i zgłasza zwolnienie Caps Locka) oraz caps_task(). Plik ma #error, jeśli CAPS_WORD_ENABLE nie jest ustawione.


# TODO: `qmk`, ciąg dalszy

## E. Bluetooth

Ustalenie: od BT oczekujesz przede wszystkim poprawnego działania i to działa. Wyłapuję tylko rzeczy, które mogą zepsuć działanie. Styl pomijam.

**15. [done] Bufor odbiorczy CKBT51 (K1 Pro). ZROBIONE, bez commita.**
Domyślny `SERIAL_BUFFERS_SIZE` w ChibiOS to 16 bajtów. Nagłówek pakietu z długością > 16 blokował parser na zawsze, a przy 460800 bodów bufor może się przepełnić. Problem jest odziedziczony po Keychronie.

```c
// k1_pro/halconf.h
#define SERIAL_BUFFERS_SIZE 128
```
```c
// ckbt51.c, bt_module_task(): reject the length before waiting for the payload
if ((~hdr[0] & 0xFF) == hdr[1] && hdr[0] >= 3 && hdr[0] <= BT_MODULE_PACKET_MAX_LEN) {
```

**16. [done] CKBT51 po własnym resecie nie dostawał parametrów. ZROBIONE, bez commita.**
```c
// keychron_bluetooth.c, keychron_bluetooth_on_reset()
#if defined(KEYCHRON_BT_MODULE_LKBT51)
    module_param_init();
#else
    /* As after boot: the parameters go out on the next disconnected event, then the link is restored */
    first_disconnect = true;
#endif
```

Sprawdzone i w porządku:
- kolejność inicjalizacji (`connection_init()` jest przed `bluetooth_init()`);
- okno numerów sekwencyjnych ACK przy zawinięciu licznika;
- puszczenie klawiszy przed przejściem z BT na USB;
- `host_connect_active_driver_kb()` → `suspend_wakeup_init()`, czyli reset, zgodnie z twoją filozofią;
- `expect_len` w LKBT51 zostaje na 64 tak samo jak u Keychrona.

**Do decyzji:** keymapa `jbanaszczyk` nie ma klawiszy `BT_PRF1..3`, mają je tylko keymapy `default`. Z twoim firmware'em nie przełączysz hosta BT i nie sparujesz nowego. Działa tylko automatyczne łączenie z ostatnim hostem.

## D. Dokumentacja

- **Główne `README.md`: ZROBIONE.** Zawiera:
    - poziomy customizacji;
    - moduły publiczne jako submoduły;
    - sekcję „Origin” z Keychronem (`wls_2025q1`, `2025q3`; K1 v6 to miks obu gałęzi);
    - podlinkowanie (`<parent>`) i kompilację obu klawiatur z keymapami `jbanaszczyk` i `default`;
    - plany (moduły, Naked60BMP na RP2040).
- **11.** Wzmianka o F9–F12 w `users/jbanaszczyk/readme.md`: nadal otwarte.

## F. Planowanie: nowe funkcje

Ustalona kolejność: **Secure → Enter w chat_mode → Key Lock → kolory warstwy według funkcji → ciemność po przełączniku DIP**.

### 18. Strażnik hasła w secrets. ZROBIONE, bez commita

QMK Secure odpadł: trzyma stan tylko w RAM, startuje zablokowany i działa sesyjnie. Strażnik siedzi w samym module, bez `#ifdef`. Bez `SEC_LCK` w keymapie funkcja jest po prostu nieużywana.

- **Hasło:** slot 1, na sztywno. Pusty slot 1 oznacza brak ochrony.
- **Flaga „chronione” w EEPROM:** jeden bajt za slotami, wersja danych 2. Sekrety trzeba raz wgrać ponownie.
- **`SEC_LCK`** (RAlt + F9) włącza ochronę. Klawisza odblokowania nie ma.
- **Przy ochronie SEC_n od razu błyska diodą** i zaczyna wpisywanie hasła:
    - każdy klawisz błyska, nic nie trafia do hosta;
    - modyfikatory i zwykłe klawisze warstw przechodzą;
    - wciśnięcie jest zamieniane na ASCII tymi samymi tablicami co Send String i trafia do bufora pierścieniowego;
    - po każdym znaku końcówka bufora jest porównywana ze slotem 1. Przy zgodności slot n jest odtwarzany. Nie ma Entera ani edycji: po pomyłce piszesz hasło jeszcze raz;
    - Esc, Enter albo `SECRETS_GUARD_TIMEOUT_MS` (10000 ms od ostatniego klawisza) kończą wpisywanie bez wyniku.
- **Zapisy i kasowanie przy włączonej ochronie:**
    - zapis slotu 1 przez Raw HID czyści sloty 2..n, a ochrona trwa z nowym hasłem;
    - skasowanie slotu 1 albo `SEC_CLR` czyści wszystko i zdejmuje flagę;
    - niezmiennik: flaga jest ustawiona tylko wtedy, gdy slot 1 jest niepusty.
- **Sygnalizacja w userspace** przez `secrets_guard_event_user()`:
    - START i KEY: błysk;
    - CANCEL: 2 mrugnięcia;
    - LOCKED: 3 mrugnięcia.
- **Reset:** `secrets_reset()` w `reset_transient_state()`. Flaga zostaje.
- **Ograniczenia bezpieczeństwa przyjmujemy bez zmian:** flash da się odczytać przez bootloader. Haseł do banku tam nie trzymamy.
- `QK_BOOT` i `EE_CLR` zostają bez blokady. `QK_BOOT` jest celowo w trudnym miejscu, a `EE_CLR` i `SEC_CLR` mają być pod ręką.
- **Weryfikacja:** test na hoście (gcc i stuby, 10 scenariuszy) przechodzi. Na ARM nie było budowane.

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
