#include QMK_KEYBOARD_H
#include "print.h"

#ifndef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#error "CHAT_MODE module is required"
#endif

#ifndef COMMUNITY_MODULE_HELP_ENABLE
#error "HELP modules is required"
#endif

#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#error "LED_STATE_MACHINE modules is required"
#endif

#ifndef COMMUNITY_MODULE_SECRETS_ENABLE
#error "SECRETS modules is required"
#endif

#ifndef DYNAMIC_MACRO_ENABLE
#error "DYNAMIC_MACRO feature is required"
#endif

#ifndef CAPS_WORD_ENABLE
#error "CAPS_WORD feature is required"
#endif

#include "chat_mode.h"
#include "help.h"
#include "secrets.h"
#include "led_state_machine.h"

static led_states_token_t power_on_led_token;
static led_states_token_t macro_recording_led_token;
static led_states_token_t secrets_led_token;


// ---- Init --------------------------------------------------------------------------------------

void keyboard_post_init_user(void) {
    debug_enable = true;

    power_on_led_token = led_states_allocate();
    led_states_flash(power_on_led_token);
    macro_recording_led_token = led_states_allocate();
    secrets_led_token = led_states_allocate();
}

// ---- Secrets password guard --------------------------------------------------------------------
// Flash on the play key and on every key of the password, blink twice when given up, three times when locked.

void raw_hid_receive(uint8_t *data, uint8_t length) {
    secrets_raw_hid_receive(data, length);
}

void secrets_guard_event_user(secrets_guard_event_t event) {
    switch (event) {
        case SECRETS_GUARD_START:
        case SECRETS_GUARD_KEY:
            led_states_flash(secrets_led_token);
            break;
        case SECRETS_GUARD_CANCEL:
            led_states_blink(secrets_led_token, 2);
            break;
        case SECRETS_GUARD_LOCKED:
            led_states_blink(secrets_led_token, 3);
            break;
        case SECRETS_GUARD_MATCH:
            led_states_off(secrets_led_token);
            break;
    }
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
    return process_record_keymap(keycode, record);
}

// ---- Dynamic macros ----------------------------------------------------------------------------
// Feedback on the indicator LED: long flash = start, short flash per recorded key, double flash = end.

static bool macro_recording = false;

// Never record a secret playback or erase trigger into a macro.
bool dynamic_macro_valid_key_user(uint16_t keycode, keyrecord_t *record) {
    return !secrets_is_keycode(keycode);
}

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
    led_states_flash(macro_recording_led_token);
    return true;
}

bool dynamic_macro_record_end_user(int8_t direction) {
    macro_recording = false;
    led_states_blink(macro_recording_led_token, 2);
    return true;
}

bool dynamic_macro_record_key_user(int8_t direction, keyrecord_t *record) {
    if (record->event.pressed) {
        led_states_flash(macro_recording_led_token);
    }
    return true;
}

// ---- Word caps --------------------------------------------------------------------------------

#include "keymap_extras/keymap_polish.h"

static uint16_t caps_word_position = 0;

void caps_word_set_user(bool active) {
    led_update_ports(host_keyboard_led_state());
    if (active) {
        caps_word_position = 0;
    }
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

    caps_word_off();
    chat_mode_reset();
    secrets_reset();
}

// After a period of inactivity bring the keyboard back to a known state: no stuck modifiers,
// no active layers, Caps Lock off.
static bool idle_reset_done = false;

static void enforce_caps_lock_off(void) {
    static bool detected = false;
    static bool toggle_sent = false;
    static uint32_t detected_at;

    if (!host_keyboard_led_state().caps_lock) {
        detected = false;
        toggle_sent = false;
        return;
    }

    if (!detected) {
        detected = true;
        detected_at = timer_read32();
    }

    if (!toggle_sent && timer_elapsed32(detected_at) >= 500) {
        toggle_sent = true;
        tap_code(KC_CAPS);
    }
}

void housekeeping_task_user(void) {
    enforce_caps_lock_off();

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
