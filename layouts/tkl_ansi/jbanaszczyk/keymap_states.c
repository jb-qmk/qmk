#include QMK_KEYBOARD_H
#include "keymap_states.h"
#include "print.h"
#include "led_state_machine.h"

#define MOUSE_LAYER_LED_STATES_INDEX 0

static led_states_token_t mouse_layer_token = LED_STATES_TOKEN_NONE;

static bool mouse_layer_locked = false;
static bool left_button_latched = false;

enum mouse_layer_led_state {
    OFF,
    FAST,
    SLOW
};

enum mouse_layer_led_state last_mouse_layer_led_state = OFF;

enum mouse_layer_led_state get_mouse_layer_led_state(bool layer_locked, bool button_latched) {
    if (!layer_locked) {
        return OFF;
    }
    if (button_latched) {
        return FAST;
    }
    return SLOW;
}

static void notify_mouse_layer_locked(void) {
    enum mouse_layer_led_state led_state = get_mouse_layer_led_state(mouse_layer_locked, left_button_latched);
    dprintf("mouse layer: locked: %d, left button: %d\n", mouse_layer_locked, left_button_latched);

    if (last_mouse_layer_led_state != led_state) {
        last_mouse_layer_led_state = led_state;
        switch (led_state) {
            case OFF: led_states_off(mouse_layer_token);
                break;
            case FAST: led_states_blink_with(mouse_layer_token, LED_STATES_MAX_COUNT,
                                             LED_STATES_DEFAULT_BLINK_ON_MS,
                                             LED_STATES_DEFAULT_BLINK_OFF_MS);
                break;
            case SLOW: led_states_blink_with(mouse_layer_token, LED_STATES_MAX_COUNT,
                                             3 * LED_STATES_DEFAULT_BLINK_ON_MS,
                                             3 * LED_STATES_DEFAULT_BLINK_OFF_MS);
                break;
            default:
                break;
        }
    }
}

void keyboard_post_init_keymap(void) {
    mouse_layer_token = led_states_allocate_reserved(MOUSE_LAYER_LED_STATES_INDEX);
}

void set_mouse_layer_locked(const bool locked) {
    mouse_layer_locked = locked;
    notify_mouse_layer_locked();
}

bool is_mouse_layer_locked(void) {
    return mouse_layer_locked;
}

void set_left_button_latched(const bool latched) {
    left_button_latched = latched;
    notify_mouse_layer_locked();
}

bool is_left_button_latched(void) {
    return left_button_latched;
}
