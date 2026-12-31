// Every key is logged to the console, passwords included. KT_TOGG pauses the log and its key stays lit until the log is
// back on. The idle reset leaves a pause alone: the first thing typed after a break is the lock screen password.

#include "key_timing.h"
#include "keymap_introspection.h"
#include "print.h"

#include "rgb_state_machine.h"
#include "palettes/cerakey_palettes.h"

CERAKEY_RED_WHITE(paused_color, 2000);

static rgb_states_token_t paused_rgb_token;
static bool is_on = true;
static uint32_t previous_event_at;

bool key_timing_is_on(void) {
    return is_on;
}

static bool find_toggle_key(keypos_t* position) {
    for (uint8_t layer = 0; layer < keymap_layer_count(); ++layer)
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row)
            for (uint8_t col = 0; col < MATRIX_COLS; ++col)
                if (keycode_at_keymap_location(layer, row, col) == KT_TOGG) {
                    *position = (keypos_t){.row = row, .col = col};
                    return true;
                }
    return false;
}

void key_timing_init(void) {
    keypos_t toggle_key;
    if (find_toggle_key(&toggle_key))
        paused_rgb_token = rgb_states_allocate_position(toggle_key, &paused_color);
}

static void toggle(void) {
    is_on = !is_on;
    dprintf("KT %s\n", is_on ? "on" : "off");
    if (is_on)
        rgb_states_off(paused_rgb_token);
    else
        rgb_states_on(paused_rgb_token);
}

static void log_event(uint16_t keycode, bool pressed) {
    const uint32_t now = timer_read32();
    dprintf("KT %8lu, %lu %c %04X\n", (unsigned long)(now - previous_event_at), (unsigned long)now, pressed ? '+' : '-', keycode);
    previous_event_at = now;
}

void key_timing_pre_process_record(uint16_t keycode, const keyrecord_t* record) {
    const bool pressed = record->event.pressed;

    if (keycode == KT_TOGG) {
        if (pressed)
            toggle();
        return;
    }

    if (is_on)
        log_event(keycode, pressed);
}
