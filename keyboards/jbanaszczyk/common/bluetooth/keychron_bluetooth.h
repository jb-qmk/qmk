/* Copyright 2022 ~ 2025 @ lokher (https://www.keychron.com)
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

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "action.h"

/*
 * Bluetooth support for Keychron keyboards with a CKBT51 or LKBT51 module,
 * built on top of QMK's `BLUETOOTH_DRIVER = custom` and connection subsystem.
 *
 * Keycodes:
 *   BT_PRF1 ~ BT_PRF3  tap: connect to host 1 ~ 3, hold: pair with a new host
 *   OU_USB/OU_BT/...   as usual, but the mode switch overrides them when toggled
 */

typedef enum {
    KEYCHRON_BT_RESET,
    KEYCHRON_BT_INITIALIZED,
    KEYCHRON_BT_DISCONNECTED,
    KEYCHRON_BT_RECONNECTING,
    KEYCHRON_BT_PAIRING,
    KEYCHRON_BT_CONNECTED,
    KEYCHRON_BT_SUSPEND,
} keychron_bt_state_t;

/* Current state of the link */
keychron_bt_state_t keychron_bluetooth_get_state(void);

/* Index (1 ~ 3) of the host we are connected/connecting to, 0 if unknown */
uint8_t keychron_bluetooth_get_host(void);

/* Connect to a previously paired host (1 ~ 3), 0 for the last one */
void keychron_bluetooth_connect(uint8_t host_idx);

/* Start pairing on the given host slot (1 ~ 3) */
void keychron_bluetooth_pair(uint8_t host_idx);

/* Drop the current connection */
void keychron_bluetooth_disconnect(void);

/* Battery voltage in mV as measured by the module, 0 if not known yet.
 * The percentage is available through QMK's battery API, battery_get_percent(). */
uint16_t keychron_bluetooth_battery_voltage(void);

/* To be called from process_record_kb() */
bool process_record_keychron_bluetooth(uint16_t keycode, keyrecord_t *record);

/* Called on every state change */
void keychron_bluetooth_state_changed_kb(keychron_bt_state_t state, uint8_t host_idx);
void keychron_bluetooth_state_changed_user(keychron_bt_state_t state, uint8_t host_idx);
