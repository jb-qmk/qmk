// What the secrets module leaves to its user: Raw HID, feedback of the password guard, dynamic macros.

#include QMK_KEYBOARD_H
#include "secrets_integration.h"

#include "led_state_machine.h"
#include "secrets.h"

static led_states_token_t led_token;

void secrets_integration_init(void) {
    led_token = led_states_allocate();
}

void raw_hid_receive(uint8_t* data, uint8_t length) {
    secrets_raw_hid_receive(data, length);
}

void secrets_guard_event_user(secrets_guard_event_t event) {
    switch (event) {
        case SECRETS_GUARD_START:
        case SECRETS_GUARD_KEY:
            led_states_flash(led_token);
            break;
        case SECRETS_GUARD_CANCEL:
            led_states_blink(led_token, 2);
            break;
        case SECRETS_GUARD_LOCKED:
            led_states_blink(led_token, 3);
            break;
        case SECRETS_GUARD_MATCH:
            led_states_off(led_token);
            break;
    }
}

// A macro must never replay a secret or erase them all.
bool dynamic_macro_valid_key_user(uint16_t keycode, keyrecord_t* record) {
    return !secrets_is_keycode(keycode);
}
