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

void keyboard_pre_init_kb(void) {
    /* Done by the Keychron firmware, B2 must not float */
    gpio_set_pin_input_low(B2);

    gpio_set_pin_output_push_pull(POWER_LED_PIN);
    gpio_write_pin(POWER_LED_PIN, !POWER_LED_PIN_ON_STATE);

    gpio_set_pin_output_push_pull(BAT_LOW_LED_PIN);
    gpio_write_pin(BAT_LOW_LED_PIN, !BAT_LOW_LED_PIN_ON_STATE);

    keyboard_pre_init_user();
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_user(keycode, record)) {
        return false;
    }
    return process_record_keychron_bluetooth(keycode, record);
}
