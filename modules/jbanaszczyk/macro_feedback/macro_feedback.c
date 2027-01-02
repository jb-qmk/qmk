// Dynamic macro feedback on the indicator LED: long flash = start, short flash per recorded key,
// double flash = end.
// DM_PLYx while recording stops the recording (no nesting). The release then reaches the core,
// which plays that macro: PLY1 = "stop and play what was just recorded".

#include QMK_KEYBOARD_H
#include "led_state_machine.h"
#include "macro_feedback.h"

#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    error "jbanaszczyk/macro_feedback requires module jbanaszczyk/led_state_machine"
#endif

#if defined(CONSOLE_ENABLE) && defined(MACRO_FEEDBACK_DEBUG)
#    define debug_log(format, ...) dprintf("macro_feedback: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("macro_feedback: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

static led_states_token_t token;
static bool recording;

void keyboard_post_init_macro_feedback(void) {
    token = led_states_allocate();
}

bool pre_process_record_macro_feedback(uint16_t keycode, keyrecord_t* record) {
    if (recording && record->event.pressed && (keycode == DM_PLY1 || keycode == DM_PLY2)) {
        debug_log("play key stops the recording");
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
    debug_log("recording of macro %u started", direction > 0 ? 1 : 2);
    recording = true;
    led_states_flash(token);
    return dynamic_macro_record_start_user(direction);
}

bool dynamic_macro_record_key_kb(int8_t direction, keyrecord_t* record) {
    if (record->event.pressed)
        led_states_flash(token);
    return dynamic_macro_record_key_user(direction, record);
}

bool dynamic_macro_record_end_kb(int8_t direction) {
    debug_log("recording of macro %u ended", direction > 0 ? 1 : 2);
    recording = false;
    led_states_blink(token, 2);
    return dynamic_macro_record_end_user(direction);
}
