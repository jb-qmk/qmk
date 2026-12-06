/* Copyright 2025 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include "quantum.h"
#include "keychron_bluetooth.h"

#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    include "led_state_machine.h"

// Index 0: BT LED, blue. Index 1: CAPS LED, blue. Index 2: BT LED, green.
// The blue LEDs keep one slot each for their labelled purpose.
static const led_states_hardware_t led_states_hardware[] = {
    {KEYCHRON_BT_LED_PIN, KEYCHRON_BT_LED_ON_STATE, 2},
    {LED_CAPS_LOCK_PIN, LED_PIN_ON_STATE, 2},
    {POWER_LED_PIN, POWER_LED_PIN_ON_STATE, 0},
};

static led_states_token_t caps_lock_token;

// led_state_machine owns the CAPS LED pin, set up by led_states_init() in keyboard_pre_init_kb().
// The core's weak version would write it again from keyboard_init(), behind the module's back.
void led_init_ports(void) {}

void led_update_ports(led_t led_state) {
    bool active = led_state.caps_lock;
#ifdef CAPS_WORD_ENABLE
    active = active || is_caps_word_on();
#endif

    if (active) {
        led_states_on(caps_lock_token);
    } else {
        led_states_off(caps_lock_token);
    }
}
#endif

static void configure_led_pin_and_turn_off(pin_t pin, bool on_state) {
    gpio_set_pin_output_push_pull(pin);
    gpio_write_pin(pin, !on_state);
}

void keyboard_pre_init_kb(void) {
    /* Done by the Keychron firmware, B2 must not float */
    gpio_set_pin_input_low(B2);

    configure_led_pin_and_turn_off(POWER_LED_PIN, POWER_LED_PIN_ON_STATE);
    configure_led_pin_and_turn_off(KEYCHRON_BT_LED_PIN, KEYCHRON_BT_LED_ON_STATE);
    configure_led_pin_and_turn_off(LED_CAPS_LOCK_PIN, LED_PIN_ON_STATE);
    configure_led_pin_and_turn_off(BAT_LOW_LED_PIN, BAT_LOW_LED_PIN_ON_STATE);

#ifdef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
    led_states_init(led_states_hardware, ARRAY_SIZE(led_states_hardware));
    caps_lock_token = led_states_allocate_reserved(CAPS_LOCK_LED_STATES_INDEX);
#endif

    keyboard_pre_init_user();
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_user(keycode, record)) {
        return false;
    }
    return process_record_keychron_bluetooth(keycode, record);
}
