#include QMK_KEYBOARD_H
#include "print.h"
#include "led_states.h"

#ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    include "chat_mode.h"
#endif

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    include "help.h"
#endif

#ifdef COMMUNITY_MODULE_SECRETS_ENABLE
#    include "secrets.h"

void raw_hid_receive(uint8_t *data, uint8_t length) {
    uprintf("Raw HID RX: %u\n", length);
    secrets_raw_hid_receive(data, length);
}

#    ifdef DYNAMIC_MACRO_ENABLE
// Never record a secret playback or erase trigger into a macro.
bool dynamic_macro_valid_key_user(uint16_t keycode, keyrecord_t *record) {
    return !secrets_is_keycode(keycode);
}
#    endif
#endif

// ---- Deferred execution example ----------------------------------------------------------------

// Runs once, a few seconds after power-on. Return 0 to stop, or a delay in ms to be called again.
static uint32_t banner_cb(uint32_t trigger_time, void *cb_arg) {
    ledStartFlashingNTimes(led_get(LED_INDICATOR), 3);
    return 0;
}

// ---- Init --------------------------------------------------------------------------------------

void keyboard_post_init_user(void) {
    debug_enable = true;
    initialize_leds();
    ledFlashOnceFor(led_get(LED_INDICATOR), POWER_ON_LED_DURATION_MS);
    defer_exec(3000, banner_cb, NULL);
}

// ---- Diagnostics -------------------------------------------------------------------------------

// Keymap-level hooks: the keymap owns the layer names, so layer-specific keys are handled there.
__attribute__((weak)) bool pre_process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    return true;
}

__attribute__((weak)) bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // uprintf("___ process_record_user\n");
    // if (record->event.pressed) {
    //     led_id_t led = LED_INDICATOR;
    //     if (keycode == KC_F9) {
    //         uprintf("_______ led off\n");
    //         ledOff(led_get(led));
    //         return false;
    //     }
    //     if (keycode == KC_F10) {
    //         uprintf("_______ ledOn\n");
    //         ledOn(led_get(led));
    //         return false;
    //     }
    //     if (keycode == KC_F11) {
    //         uprintf("_______ ledStartFlashing\n");
    //         ledStartFlashing(led_get(led));
    //         return false;
    //     }
    //     if (keycode == KC_F12) {
    //         uprintf("_______ ledFlashOnce\n");
    //         ledStartFlashingNTimes(led_get(led), 3);
    //         return false;
    //     }
    // }

    return process_record_keymap(keycode, record);
}

// ---- Dynamic macros ----------------------------------------------------------------------------
// Feedback on the indicator LED: long flash = start, short flash per recorded key, double flash = end.

static bool macro_recording = false;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!pre_process_record_keymap(keycode, record)) {
        return false;
    }
    if (record->event.pressed) {
        if (macro_recording && (keycode == DM_PLY1 || keycode == DM_PLY2)) {
            dynamic_macro_stop_recording();
            return false;
        }
    }
    return true;
}

bool dynamic_macro_record_start_user(int8_t direction) {
    macro_recording = true;
    ledFlashOnceFor(led_get(LED_INDICATOR), 400);
    return true;
}

bool dynamic_macro_record_end_user(int8_t direction) {
    macro_recording = false;
    ledStartFlashingNTimes(led_get(LED_INDICATOR), 2);
    return true;
}

bool dynamic_macro_record_key_user(int8_t direction, keyrecord_t *record) {
    if (record->event.pressed) {
        ledFlashOnce(led_get(LED_INDICATOR));
    }
    return true;
}

// ---- Dip switch --------------------------------------------------------------------------------
// Keychron's Win/Mac switch is unused by the keymap; working idea: switch on = RGB off.

#if defined(DIP_SWITCH_ENABLE) && defined(RGB_MATRIX_ENABLE)
bool dip_switch_update_user(uint8_t index, bool active) {
    if (index == 0) {
        if (active) {
            rgb_matrix_disable_noeeprom();
        } else {
            rgb_matrix_reload_from_eeprom();
        }
    }
    return true;
}
#endif

// ---- Reset of transient state ------------------------------------------------------------------

static void reset_transient_state(void) {
    clear_keyboard();
    layer_clear();
    default_layer_set(1UL << 0);
#ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
    chat_mode_reset();
#endif
}

// After a period of inactivity bring the keyboard back to a known state: no stuck modifiers,
// no active layers, Caps Lock off.
static bool idle_reset_done = false;

void housekeeping_task_user(void) {
    if (last_input_activity_elapsed() < IDLE_RESET_TIMEOUT_MS) {
        idle_reset_done = false;
        return;
    }
    if (idle_reset_done) {
        return;
    }
    idle_reset_done = true;
    reset_transient_state();
    if (host_keyboard_led_state().caps_lock) {
        tap_code(KC_CAPS);
    }
}

void suspend_wakeup_init_user(void) {
    reset_transient_state();
}
