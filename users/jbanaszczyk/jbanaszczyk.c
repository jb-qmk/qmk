#include QMK_KEYBOARD_H
#include "print.h"

#ifndef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    error "CHAT_MODE module is required"
#endif

#ifndef COMMUNITY_MODULE_HELP_ENABLE
#    error "HELP module is required"
#endif

#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    error "LED_STATE_MACHINE modules is required"
#endif

#ifndef COMMUNITY_MODULE_RGB_STATE_MACHINE_ENABLE
#    error "RGB_STATE_MACHINE modules is required"
#endif

#ifndef COMMUNITY_MODULE_SECRETS_ENABLE
#    error "SECRETS modules is required"
#endif

#ifndef DYNAMIC_MACRO_ENABLE
#    error "DYNAMIC_MACRO feature is required"
#endif

#ifndef CAPS_WORD_ENABLE
#    error "CAPS_WORD feature is required"
#endif

#ifndef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
#    error "AUTOCORRECT module is required"
#endif

#include "deferred_exec.h"
#include "keymap_introspection.h"

#include "led_state_machine.h"
#include "rgb_state_machine.h"
#include "autocorrect.h"
#include "chat_mode.h"
#include "help.h"
#include "secrets.h"
#include "macro_feedback.h"
#include "caps.h"

#include "palettes/cerakey_palettes.h"

static led_states_token_t power_on_led_token;
static led_states_token_t secrets_led_token;

RGB_STATES_KEYCODES(chat_mode_keys, KC_ENT);
CERAKEY_YELLOW_RED(chat_mode_color, 4000);

static rgb_states_token_t chat_mode_rgb_token;

// RGB_STATES_KEYCODES(chat_mode_keys, RA_DRAG_ENT, RA_DRAG_RSFT, MS_BTN2, MS_BTN3, MS_DOWN, MS_LEFT, MS_RGHT, MS_UP, RA_BTN1);
// RGB_STATES_ANIMATION(chat_mode_color, 4000, {HSV_YELLOW}, {HSV_RED});
//
//  ---- Generic hooks -----------------------------------------------------------------------------

// Keymap-level hooks: the keymap owns the layer names, so layer-specific keys are handled there.

__attribute__((weak)) void keyboard_post_init_keymap(void) {
}

__attribute__((weak)) bool pre_process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    return true;
}

__attribute__((weak)) bool process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    return true;
}

__attribute__((weak)) void post_process_record_keymap(uint16_t keycode, keyrecord_t* record) {
}

__attribute__((weak)) layer_state_t layer_state_set_keymap(layer_state_t state) {
    return state;
}

__attribute__((weak)) void housekeeping_task_keymap(void) {
}

// ---- Init --------------------------------------------------------------------------------------

static uint32_t startup_info(uint32_t trigger_time, void* cb_arg) {
    dprintf("-- Keyboard initialized --\n");
    dprintf("Free core memory: %lu B\n", (unsigned long)chCoreGetStatusX());
    return 0;
}

void keyboard_post_init_user(void) {
    debug_enable = true;

    power_on_led_token = led_states_allocate();
    led_states_flash(power_on_led_token);
    secrets_led_token = led_states_allocate();
    chat_mode_rgb_token = rgb_states_allocate_keycodes(&chat_mode_keys, &chat_mode_color);
    keyboard_post_init_keymap();

    defer_exec(1000, startup_info, NULL);
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    if (keycode == CW_TOGG && record->event.pressed && host_keyboard_led_state().caps_lock) {
        tap_code(KC_CAPS);
        return false;
    }

    return process_record_keymap(keycode, record);
}

static unsigned long last_pre_process_record_user = 0;
bool pre_process_record_user(uint16_t keycode, keyrecord_t* record) {
    const unsigned long now = timer_read32();
    dprintf("KT %8lu, %lu %c %04X\n", now - last_pre_process_record_user, now, record->event.pressed ? '+' : '-', keycode);
    last_pre_process_record_user = now;

    return pre_process_record_keymap(keycode, record);
}

void post_process_record_user(uint16_t keycode, keyrecord_t* record) {
    post_process_record_keymap(keycode, record);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    return layer_state_set_keymap(state);
}

static void chat_mode_indication_task(void) {
    if (chat_mode_is_active())
        rgb_states_on(chat_mode_rgb_token);
    else
        rgb_states_off(chat_mode_rgb_token);
}

// ---- Secrets password guard --------------------------------------------------------------------
// Flash on the play key and on every key of the password, blink twice when given up, three times when locked.

void raw_hid_receive(uint8_t* data, uint8_t length) {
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

// ---- Dynamic macros ----------------------------------------------------------------------------
// Feedback on the indicator LED: long flash = start, short flash per recorded key, double flash = end.

// Never record a secret playback or erase trigger into a macro.
bool dynamic_macro_valid_key_user(uint16_t keycode, keyrecord_t* record) {
    return !secrets_is_keycode(keycode);
}

// ---- Dip switch --------------------------------------------------------------------------------
// Keychron's Win/Mac switch is unused by the keymap; working idea: switch on = RGB off.

#if defined(DIP_SWITCH_ENABLE) && defined(RGB_MATRIX_ENABLE)
bool dip_switch_update_user(uint8_t index, bool active) {
    if (index == 0) {
        if (active)
            rgb_matrix_disable_noeeprom();
        else
            rgb_matrix_reload_from_eeprom();
    }
    return true;
}
#endif

// ---- Reset of transient state ------------------------------------------------------------------

static void reset_transient_state(void) {
    dprintf("-- reset_transient_state -- %ld\n", timer_read32() / 1000UL);
    macro_feedback_reset();
    clear_keyboard();
    layer_clear();
    default_layer_set(1UL << 0);

    ac_reset();
    caps_reset();
    chat_mode_reset();
    secrets_reset();
}

// After a period of inactivity bring the keyboard back to a known state: no stuck modifiers,
// no active layers. Caps Lock is left alone, it may belong to another keyboard.
static bool idle_reset_done = false;

void housekeeping_task_user(void) {
    housekeeping_task_keymap();
    caps_task();

    chat_mode_indication_task();

    if (last_input_activity_elapsed() < IDLE_RESET_TIMEOUT_MS) {
        idle_reset_done = false;
        return;
    }
    if (idle_reset_done)
        return;
    idle_reset_done = true;
    reset_transient_state();
}

void suspend_wakeup_init_user(void) {
    reset_transient_state();
}
