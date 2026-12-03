#include QMK_KEYBOARD_H
#include "print.h"

#ifdef LED_STATES_MANUAL_TESTS_ACTIVE
#include "led_states_manual_tests.h"
#endif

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

#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    include "led_state_machine.h"

static led_states_token_t power_on_led_token;
#    ifdef DYNAMIC_MACRO_ENABLE
static led_states_token_t macro_recording_led_token;
#endif
#endif

// ---- Init --------------------------------------------------------------------------------------

void keyboard_post_init_user(void) {
    debug_enable = true;
#ifdef LED_STATES_MANUAL_TESTS_ACTIVE
    led_states_manual_tests_init();
#endif

#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
    power_on_led_token = led_states_allocate();
    led_states_flash_with(power_on_led_token, POWER_ON_LED_DURATION_MS);
    
#    ifdef DYNAMIC_MACRO_ENABLE
    macro_recording_led_token = led_states_allocate();
#    endif
#endif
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
#ifdef LED_STATES_MANUAL_TESTS_ACTIVE
    if (!led_states_manual_tests_process_record(keycode, record)) {
        return false;
    }
#endif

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
