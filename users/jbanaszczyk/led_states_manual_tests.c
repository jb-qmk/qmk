#include "led_states_manual_tests.h"

#ifdef LED_STATES_MANUAL_TESTS_ACTIVE
#    include "print.h"
#    include "led_state_machine.h"

#define STARTUP_TEST_PRODUCERS 3

static led_states_token_t test_tokens[LED_STATES_MAX_LEDS * LED_STATES_MAX_FSMS_PER_LED];
static uint8_t            test_token_count;
static uint8_t            selected_test_token;
static uint8_t            reserved_led_index;

static void select_test_token(uint8_t index) {
    if (index < test_token_count) {
        selected_test_token = index;
        uprintf("test: selected producer %u, token %u\n", index, test_tokens[index]);
    } else {
        uprintf("test: no producer %u\n", index);
    }
}

static void keep_test_token(led_states_token_t token) {
    if (token == LED_STATES_TOKEN_NONE || test_token_count >= ARRAY_SIZE(test_tokens)) {
        uprintf("test: nothing allocated\n");
        return;
    }
    test_tokens[test_token_count++] = token;
    select_test_token(test_token_count - 1);
}

void led_states_manual_tests_init(void) {
    led_states_debug_enabled = true;
    for (uint8_t i = 0; i < STARTUP_TEST_PRODUCERS; ++i) {
        keep_test_token(led_states_allocate());
    }
    select_test_token(0);
}

bool led_states_manual_tests_process_record(uint16_t keycode, keyrecord_t *record) {
    if (keycode < KC_F1 || keycode > KC_F12) {
        return true;
    }
    if (!record->event.pressed) {
        return false;
    }

    const led_states_token_t token = test_token_count ? test_tokens[selected_test_token] : LED_STATES_TOKEN_NONE;

    switch (keycode) {
        case KC_F1 ... KC_F3:
            select_test_token(keycode - KC_F1);
            break;
        case KC_F4:
            keep_test_token(led_states_allocate());
            break;
        case KC_F5:
            keep_test_token(led_states_allocate_reserved(reserved_led_index));
            break;
        case KC_F6:
            reserved_led_index = (reserved_led_index + 1) % LED_STATES_MAX_LEDS;
            uprintf("test: reserved allocations go to LED %u\n", reserved_led_index);
            break;
        case KC_F7:
            led_states_blink(token, 300, 300, 0);
            break;
        case KC_F8:
            led_states_blink(token, 300, 300, 3);
            break;
        case KC_F9:
            led_states_off(token);
            break;
        case KC_F10:
            led_states_on(token);
            break;
        case KC_F11:
            led_states_flash(token, 500);
            break;
        case KC_F12:
            led_states_flash(token, 2000);
            break;
    }
    return false;
}
#endif
