// Caps Word with Polish letters; Backspace/Left before the start of the word ends it.

#include QMK_KEYBOARD_H
#include "keymap_extras/keymap_polish.h"
#include "caps.h"
#include "print.h"

#if defined(CONSOLE_ENABLE) && defined(CAPS_DEBUG)
#    define debug_log(format, ...) dprintf("caps: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("caps: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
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
        debug_log("stray Caps Lock released");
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

// The Caps Word key switches a stray Caps Lock off instead, so one key gets out of both.
bool process_record_caps(uint16_t keycode, keyrecord_t* record) {
    if (keycode == CW_TOGG && record->event.pressed && host_keyboard_led_state().caps_lock) {
        debug_log("Caps Lock released by the Caps Word key");
        tap_code(KC_CAPS);
        return false;
    }
    return true;
}

// ---- Caps Word ---------------------------------------------------------------------------------

static uint16_t caps_word_position;

void caps_word_set_user(bool active) {
    debug_log("Caps Word %s", active ? "on" : "off");
    if (active) {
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

        case KC_MINS:
        case KC_A ... KC_Z:
        case ALGR(KC_A) ... ALGR(KC_Z):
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
