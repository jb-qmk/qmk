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

/*
 * Driver for the Keychron CKBT51 Bluetooth module (UART).
 *
 * Derived from keyboards/jbanaszczyk/bluetooth/ckbt51.c of the Keychron QMK fork
 * (branch wls_2025q1), reduced to the protocol handling needed by QMK's
 * Bluetooth driver API: no raw HID, module DFU or factory test support.
 */

#include <string.h>
#include "quantum.h"
#include "hal.h"
#include "bt_module.h"

#if (HAL_USE_SERIAL != TRUE)
#    error "CKBT51 needs HAL_USE_SERIAL"
#endif

#ifndef CKBT51_UART_DRIVER
#    define CKBT51_UART_DRIVER SD2
#endif
#ifndef CKBT51_UART_TX_PIN
#    define CKBT51_UART_TX_PIN A2
#endif
#ifndef CKBT51_UART_RX_PIN
#    define CKBT51_UART_RX_PIN A3
#endif
#ifndef CKBT51_UART_TX_PAL_MODE
#    define CKBT51_UART_TX_PAL_MODE 7
#endif
#ifndef CKBT51_UART_RX_PAL_MODE
#    define CKBT51_UART_RX_PAL_MODE 7
#endif
#ifndef CKBT51_UART_BAUDRATE
#    define CKBT51_UART_BAUDRATE 460800
#endif

#ifndef CKBT51_INT_INPUT_PIN
#    error "CKBT51_INT_INPUT_PIN is not defined"
#endif

/* CKBT51 disables its uart peripheral to save power if the uart is inactive for 3s, we need to
 * toggle this pin and wait some time for its uart getting ready before sending data */
#define CKBT51_WAKE_WAIT_TIME 3000 // us

#define PACKET_HEADER_LEN 5

enum {
    /* Bluetooth connections */
    CKBT51_CMD_PAIRING        = 0x21,
    CKBT51_CMD_CONNECT        = 0x22,
    CKBT51_CMD_DISCONNECT     = 0x23,
    CKBT51_CMD_SWITCH_HOST    = 0x24,
    CKBT51_CMD_READ_STATE_REG = 0x25,
    /* Battery */
    CKBT51_CMD_UPDATE_BAT_LVL = 0x32,
    /* Event */
    CKBT51_CONNECTION_EVT_ACK = 0xA4,
};

enum {
    CKBT51_EVT_ACK           = 0xA1,
    CKBT51_EVT_QUERY_RSP     = 0xA2,
    CKBT51_EVT_OTA_RSP       = 0xA3,
    CKBT51_EVT_RESET         = 0xB0,
    CKBT51_EVT_LE_CONNECTION = 0xB1,
    CKBT51_EVT_HOST_TYPE     = 0xB2,
    CKBT51_EVT_CONNECTION    = 0xB3,
    CKBT51_EVT_HID_EVENT     = 0xB4,
    CKBT51_EVT_BATTERY       = 0xB5,
};

static uint8_t payload[BT_MODULE_PACKET_MAX_LEN];
static uint8_t reg_offset = 0xFF;

void bt_module_init(void) {
#ifdef CKBT51_RESET_PIN
    /* The reset line is not used, just keep the module out of reset */
    gpio_set_pin_output_push_pull(CKBT51_RESET_PIN);
    gpio_write_pin_high(CKBT51_RESET_PIN);
#endif

    static const SerialConfig config = {CKBT51_UART_BAUDRATE, 0, USART_CR2_STOP1_BITS, 0};

    sdStart(&CKBT51_UART_DRIVER, &config);
    palSetLineMode(CKBT51_UART_TX_PIN, PAL_MODE_ALTERNATE(CKBT51_UART_TX_PAL_MODE));
    palSetLineMode(CKBT51_UART_RX_PIN, PAL_MODE_ALTERNATE(CKBT51_UART_RX_PAL_MODE));

    gpio_set_pin_output_push_pull(CKBT51_INT_INPUT_PIN);
    gpio_write_pin_high(CKBT51_INT_INPUT_PIN);

#ifdef CKBT51_INT_OUTPUT_PIN
    gpio_set_pin_input_high(CKBT51_INT_OUTPUT_PIN);
#endif
}

static uint8_t sn = 0;

uint8_t bt_module_last_sn(void) {
    return sn;
}

static void ckbt51_send_cmd(const uint8_t *data, uint8_t len, bool ack_enable) {
    uint8_t i;
    uint8_t pkt[BT_MODULE_PACKET_MAX_LEN] = {0};

    if (len > BT_MODULE_PACKET_MAX_LEN - PACKET_HEADER_LEN - 2) return;

    if (++sn == 0) ++sn;

    /* Wake up the uart of the module */
    for (i = 0; i < 3; i++) {
        gpio_write_pin(CKBT51_INT_INPUT_PIN, i % 2);
        wait_us(CKBT51_WAKE_WAIT_TIME / 3);
    }
    gpio_write_pin_high(CKBT51_INT_INPUT_PIN);

    uint16_t checksum = 0;
    for (i = 0; i < len; i++)
        checksum += data[i];

    i        = 0;
    pkt[i++] = 0xAA;
    pkt[i++] = ack_enable ? 0x56 : 0x55;
    pkt[i++] = len + 2;
    pkt[i++] = ~(len + 2) & 0xFF;
    pkt[i++] = sn;
    memcpy(pkt + i, data, len);
    i += len;
    pkt[i++] = checksum & 0xFF;
    pkt[i++] = (checksum >> 8) & 0xFF;

    sdWrite(&CKBT51_UART_DRIVER, pkt, i);
}

void bt_module_send_keyboard(const uint8_t *report) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_KB;
    memcpy(payload + i, report, 8);
    i += 8;

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_send_nkro(const uint8_t *report) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_KB_NKRO;
    memcpy(payload + i, report, 20); // NKRO report length is limited to 20 bytes
    i += 20;

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_send_consumer(uint16_t usage) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_CONSUMER;
    payload[i++] = usage & 0xFF;
    payload[i++] = (usage >> 8) & 0xFF;
    i += 4; // QMK doesn't send multiple consumer reports, just skip 2nd and 3rd consumer reports

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_send_system(uint16_t usage) {
    /* CKBT51 supports only System Sleep */
    if ((usage & 0xFF) != 0x82) return;

    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_SYSTEM;
    payload[i++] = 0x01 << ((usage & 0xFF) - 0x82);

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_send_mouse(uint8_t buttons, int8_t x, int8_t y, int8_t v, int8_t h) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_MOUSE;
    payload[i++] = buttons;
    payload[i++] = (uint8_t)x;
    payload[i++] = (x < 0) ? 0xff : 0x00; // ckbt51 uses 16bit reports, set high byte
    payload[i++] = (uint8_t)y;
    payload[i++] = (y < 0) ? 0xff : 0x00; // ckbt51 uses 16bit reports, set high byte
    payload[i++] = (uint8_t)v;
    payload[i++] = (uint8_t)h;

    ckbt51_send_cmd(payload, i, false);
}

/* Send ack to connection event, the module will retry 2 times if no ack is received */
static void ckbt51_send_conn_evt_ack(void) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = CKBT51_CONNECTION_EVT_ACK;

    ckbt51_send_cmd(payload, i, false);
}

void bt_module_pairing(uint8_t host_idx) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = CKBT51_CMD_PAIRING;
    payload[i++] = host_idx;
    payload[i++] = 0; // Timeout, 0 for default
    payload[i++] = 0;
    payload[i++] = BT_MODULE_PAIRING_MODE_LESC_OR_SSP;
    payload[i++] = BT_MODULE_MODE_CLASSIC; // BR/LE
    payload[i++] = 0;                      // LE TX power

    ckbt51_send_cmd(payload, i, true);
}

/* Timeout : 2 ~ 255 seconds */
void bt_module_connect(uint8_t host_idx, uint16_t timeout) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = CKBT51_CMD_CONNECT;
    payload[i++] = host_idx;
    payload[i++] = timeout & 0xFF;
    payload[i++] = (timeout >> 8) & 0xFF;

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_disconnect(void) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = CKBT51_CMD_DISCONNECT;
    payload[i++] = 0; // Sleep mode

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_read_state_reg(uint8_t reg, uint8_t len) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = CKBT51_CMD_READ_STATE_REG;
    payload[i++] = reg_offset = reg;
    payload[i++]              = len;

    ckbt51_send_cmd(payload, i, false);
}

void bt_module_set_param(const bt_module_param_t *param) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SET_CONFIG;
    memcpy(payload + i, param, sizeof(bt_module_param_t));
    i += sizeof(bt_module_param_t);

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_set_local_name(const char *name) {
    uint8_t i   = 0;
    uint8_t len = strlen(name);
    memset(payload, 0, sizeof(payload));

    if (len > 32) len = 32;

    payload[i++] = BT_MODULE_CMD_SET_NAME;
    memcpy(payload + i, name, len);
    i += len;

    ckbt51_send_cmd(payload, i, true);
}

void bt_module_update_battery_level(uint8_t percent) {
    /* Not used with CKBT51, it measures the battery itself */
    (void)percent;
}

uint16_t bt_module_battery_raw_to_mv(uint16_t raw) {
    return ((uint32_t)raw) * 2246 / 1000;
}

static void query_rsp_handler(uint8_t *data, uint8_t len) {
    if (len < 5 || data[2]) return;

    switch (data[1]) {
        case CKBT51_CMD_READ_STATE_REG:
            if (reg_offset == 0x05) {
                keychron_bluetooth_on_battery(data[3] | (data[4] << 8));
            }
            reg_offset = 0xFF;
            break;
        default:
            break;
    }
}

static void ckbt51_event_handler(uint8_t evt_type, uint8_t *data, uint8_t len) {
    switch (evt_type) {
        case CKBT51_EVT_ACK:
            if (len >= 3) keychron_bluetooth_on_ack(data[1], data[2], 0);
            break;
        case CKBT51_EVT_RESET:
            dprintf("CKBT51_EVT_RESET\n");
            keychron_bluetooth_on_reset(data[0]);
            break;
        case CKBT51_EVT_CONNECTION:
            dprintf("CKBT51_EVT_CONNECTION %d\n", data[0]);
            /* Only connection status change messages are retried 2 times if there is no ack */
            ckbt51_send_conn_evt_ack();
            keychron_bluetooth_on_connection_state(data[0], data[2]);
            break;
        case CKBT51_EVT_HID_EVENT:
            dprintf("CKBT51_EVT_HID_EVENT\n");
            keychron_bluetooth_on_leds(data[0]);
            break;
        case CKBT51_EVT_QUERY_RSP:
            query_rsp_handler(data, len);
            break;
        case CKBT51_EVT_BATTERY:
            if (data[0] == 0x01) {
                keychron_bluetooth_on_battery(data[1] | (data[2] << 8));
            }
            break;
        case CKBT51_EVT_LE_CONNECTION:
        case CKBT51_EVT_HOST_TYPE:
        case CKBT51_EVT_OTA_RSP:
            break;
        default:
            dprintf("CKBT51: unknown event %02X\n", evt_type);
            break;
    }
}

void bt_module_task(void) {
    static bool    wait_for_new_pkt = true;
    static uint8_t len              = 0xff;

    if (wait_for_new_pkt && CKBT51_UART_DRIVER.iqueue.q_counter >= PACKET_HEADER_LEN) {
        if (sdGet(&CKBT51_UART_DRIVER) == 0xAA && sdGet(&CKBT51_UART_DRIVER) == 0x57) {
            uint8_t hdr[3];
            for (uint8_t i = 0; i < 3; i++) {
                hdr[i] = sdGet(&CKBT51_UART_DRIVER);
            }
            // Check whether len is valid. Reject it before waiting for the payload: a length the
            // RX queue can't hold would never arrive and would block the parser for good.
            if ((~hdr[0] & 0xFF) == hdr[1] && hdr[0] >= 3 && hdr[0] <= BT_MODULE_PACKET_MAX_LEN) {
                len              = hdr[0];
                wait_for_new_pkt = false;
            }
        }
    }

    if (!wait_for_new_pkt && CKBT51_UART_DRIVER.iqueue.q_counter >= len) {
        uint8_t buf[BT_MODULE_PACKET_MAX_LEN] = {0};

        for (uint8_t i = 0; i < len; i++) {
            uint8_t c = sdGetTimeout(&CKBT51_UART_DRIVER, TIME_IMMEDIATE);
            if (i < sizeof(buf)) buf[i] = c;
        }

        wait_for_new_pkt = true;

        if (len < 3 || len > sizeof(buf)) return;

        uint16_t checksum = 0;
        for (uint8_t i = 0; i < len - 2; i++)
            checksum += buf[i];

        if ((checksum & 0xff) == buf[len - 2] && ((checksum >> 8) & 0xff) == buf[len - 1]) {
            ckbt51_event_handler(buf[0], buf + 1, len - 3);
        }
    }
}
