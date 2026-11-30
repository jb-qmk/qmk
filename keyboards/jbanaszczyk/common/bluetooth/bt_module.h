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

/*
 * Interface between the Keychron Bluetooth module drivers (CKBT51 over UART,
 * LKBT51 over SPI) and the glue in keychron_bluetooth.c which implements
 * QMK's `bluetooth_*` driver API.
 *
 * Both modules speak the same command set, only the framing and the physical
 * transport differ.
 */

#define BT_MODULE_PACKET_MAX_LEN 64

/* Report commands, echoed back by the module in ACK events */
enum {
    BT_MODULE_CMD_SEND_KB       = 0x11,
    BT_MODULE_CMD_SEND_KB_NKRO  = 0x12,
    BT_MODULE_CMD_SEND_CONSUMER = 0x13,
    BT_MODULE_CMD_SEND_SYSTEM   = 0x14,
    BT_MODULE_CMD_SEND_MOUSE    = 0x16,
    BT_MODULE_CMD_SET_CONFIG    = 0x41,
    BT_MODULE_CMD_SET_NAME      = 0x45,
};

/* ACK status reported by the module */
enum {
    BT_MODULE_ACK_SUCCESS = 0x00,
    BT_MODULE_ACK_CHECKSUM_ERROR,
    BT_MODULE_ACK_FIFO_HALF_WARNING,
    BT_MODULE_ACK_FIFO_FULL_ERROR,
};

/* Connection states reported by the module */
enum {
    BT_MODULE_CONNECTED          = 0x20,
    BT_MODULE_DISCOVERABLE       = 0x21,
    BT_MODULE_RECONNECTING       = 0x22,
    BT_MODULE_DISCONNECTED       = 0x23,
    BT_MODULE_PINCODE_ENTRY      = 0x24,
    BT_MODULE_EXIT_PINCODE_ENTRY = 0x25,
    BT_MODULE_SLEEP              = 0x26,
};

enum {
    BT_MODULE_PAIRING_MODE_DEFAULT = 0x00,
    BT_MODULE_PAIRING_MODE_JUST_WORK,
    BT_MODULE_PAIRING_MODE_PASSKEY_ENTRY,
    BT_MODULE_PAIRING_MODE_LESC_OR_SSP,
};

enum {
    BT_MODULE_MODE_DEFAULT,
    BT_MODULE_MODE_CLASSIC,
    BT_MODULE_MODE_LE,
};

typedef struct {
    uint8_t  event_mode; /* Must be 0x02 */
    uint16_t connected_idle_timeout;
    uint16_t pairing_timeout;   /* Range: 30 ~ 3600 second, 0 for default */
    uint8_t  pairing_mode;      /* 0: default, 1: Just Works, 2: Passkey Entry */
    uint16_t reconnect_timeout; /* 0: default, 0xFF: Unlimited time, 2 ~ 254 seconds */
    uint8_t  report_rate;       /* 90 or 133 */
    uint8_t  rsvd1;
    uint8_t  rsvd2;
    uint8_t  vendor_id_source; /* 0: From Bluetooth SIG, 1: From USB-IF */
    uint16_t vendor_id;
    uint16_t product_id;
    /* Below parameters are only available for BLE modules */
    uint16_t le_connection_interval_min;
    uint16_t le_connection_interval_max;
    uint16_t le_connection_interval_timeout;
} __attribute__((packed)) bt_module_param_t;

/* -------- Implemented by the module driver -------- */

void bt_module_init(void);
void bt_module_task(void);

/* Sequence number of the last command sent to the module */
uint8_t bt_module_last_sn(void);

void bt_module_send_keyboard(const uint8_t *report); /* 8 bytes: mods, reserved, 6 keys */
void bt_module_send_nkro(const uint8_t *report);     /* 20 bytes: mods, 19 bytes of key bitmap */
void bt_module_send_consumer(uint16_t usage);
void bt_module_send_system(uint16_t usage);
void bt_module_send_mouse(uint8_t buttons, int8_t x, int8_t y, int8_t v, int8_t h);

void bt_module_pairing(uint8_t host_idx);
void bt_module_connect(uint8_t host_idx, uint16_t timeout);
void bt_module_disconnect(void);
void bt_module_read_state_reg(uint8_t reg, uint8_t len);
void bt_module_set_param(const bt_module_param_t *param);
void bt_module_set_local_name(const char *name);
void bt_module_update_battery_level(uint8_t percent);

/* Convert the raw battery reading of the module into millivolts */
uint16_t bt_module_battery_raw_to_mv(uint16_t raw);

/* -------- Implemented by keychron_bluetooth.c, called by the module driver -------- */

void keychron_bluetooth_on_reset(uint8_t reason);
void keychron_bluetooth_on_connection_state(uint8_t module_state, uint8_t host_idx);
void keychron_bluetooth_on_leds(uint8_t leds);
/* sn: sequence number of the acknowledged command, 0 if the module does not report it */
void keychron_bluetooth_on_ack(uint8_t cmd, uint8_t status, uint8_t sn);
void keychron_bluetooth_on_battery(uint16_t raw);
void keychron_bluetooth_on_report_interval(uint8_t interval_ms);
