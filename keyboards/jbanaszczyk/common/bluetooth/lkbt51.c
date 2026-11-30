/* Copyright 2023 ~ 2025 @ lokher (https://www.keychron.com)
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
 * Driver for the Keychron LKBT51 wireless module (SPI).
 *
 * Derived from keyboards/jbanaszczyk/common/wireless/lkbt51.c of the Keychron QMK
 * fork (branch 2025q3), reduced to the protocol handling needed by QMK's
 * Bluetooth driver API: no 2.4G, raw HID, module DFU or factory test support.
 *
 * The SPI bus is shared with other devices (e.g. the LED drivers), so all
 * transfers go through QMK's spi_master instead of using the HAL directly.
 */

#include <string.h>
#include "quantum.h"
#include "hal.h"
#include "spi_master.h"
#include "bt_module.h"

#ifndef LKBT51_INT_INPUT_PIN
#    error "LKBT51_INT_INPUT_PIN (MCU to module, also SPI chip select) is not defined"
#endif
#ifndef LKBT51_INT_OUTPUT_PIN
#    error "LKBT51_INT_OUTPUT_PIN (module to MCU) is not defined"
#endif

#ifndef LKBT51_SPI_MODE
#    define LKBT51_SPI_MODE 0
#endif
#ifndef LKBT51_SPI_DIVISOR
#    define LKBT51_SPI_DIVISOR 8
#endif

/* Reset the module if it doesn't answer for this long after a report was sent */
#ifndef LKBT51_COMM_TIMEOUT_MS
#    define LKBT51_COMM_TIMEOUT_MS 2000
#endif

/* Dump the SPI traffic with the module to the console */
#ifndef LKBT51_DEBUG
#    define LKBT51_DEBUG 0
#endif
#if LKBT51_DEBUG
#    define lk_dprintf(...) dprintf(__VA_ARGS__)
#else
#    define lk_dprintf(...) \
        do {                \
        } while (0)
#endif

#define SPI_HEADER_LEN 4
/* Status and event data of the module, the read length must match what the module sends,
 * otherwise the rest is left in its buffer and corrupts the next read */
#define READ_LEN_DEFAULT 22
#define READ_LEN_AFTER_CMD 64
#define BUFFER_SIZE (SPI_HEADER_LEN + READ_LEN_AFTER_CMD)

enum {
    /* Bluetooth connections */
    LKBT51_CMD_PAIRING        = 0x21,
    LKBT51_CMD_CONNECT        = 0x22,
    LKBT51_CMD_DISCONNECT     = 0x23,
    LKBT51_CMD_SWITCH_HOST    = 0x24,
    LKBT51_CMD_READ_STATE_REG = 0x25,
    /* Battery */
    LKBT51_CMD_UPDATE_BAT_LVL = 0x32,
    /* Event */
    LKBT51_CONNECTION_EVT_ACK = 0xA4,
};

enum {
    LKBT51_EVT_ACK           = 0xA1,
    LKBT51_EVT_QUERY_RSP     = 0xA2,
    LKBT51_EVT_OTA_RSP       = 0xA3,
    LKBT51_EVT_RESET         = 0xB0,
    LKBT51_EVT_LE_CONNECTION = 0xB1,
    LKBT51_EVT_HOST_TYPE     = 0xB2,
    LKBT51_EVT_HID_EVENT     = 0xB4,
};

enum {
    LK_EVT_MSK_CONNECTION   = 0x01 << 0,
    LK_EVT_MSK_LED          = 0x01 << 1,
    LK_EVT_MSK_BATT         = 0x01 << 2,
    LK_EVT_MSK_RESET        = 0x01 << 3,
    LK_EVT_MSK_RPT_INTERVAL = 0x01 << 4,
};

static uint8_t  payload[BT_MODULE_PACKET_MAX_LEN];
static uint8_t  expect_len  = READ_LEN_DEFAULT;
static uint8_t  last_evt_sn = 0;
static uint32_t wake_time;
#ifdef LKBT51_RESET_PIN
/* Time of the first unanswered command. A separate flag is used on purpose: tagging the
 * timestamp with "| 1" may put it 1 ms in the future, the elapsed time then wraps around
 * and the module was reset right after sending a report. */
static bool     waiting_answer = false;
static uint32_t last_comm_time = 0;
#endif

static bool lkbt51_spi_start(void) {
    if (!spi_start(LKBT51_INT_INPUT_PIN, false, LKBT51_SPI_MODE, LKBT51_SPI_DIVISOR)) {
        spi_stop();
        return false;
    }
    return true;
}

void bt_module_init(void) {
#ifdef LKBT51_RESET_PIN
    gpio_set_pin_output_push_pull(LKBT51_RESET_PIN);
    gpio_write_pin_low(LKBT51_RESET_PIN);
    wait_ms(1);
    gpio_write_pin_high(LKBT51_RESET_PIN);
#endif

    gpio_set_pin_output_push_pull(LKBT51_INT_INPUT_PIN);
    gpio_write_pin_high(LKBT51_INT_INPUT_PIN);

    gpio_set_pin_input_high(LKBT51_INT_OUTPUT_PIN);

    spi_init();
}

static inline void lkbt51_wake(void) {
    if (timer_elapsed32(wake_time) > 3000) {
        wake_time = timer_read32();

        gpio_write_pin_low(LKBT51_INT_INPUT_PIN);
        wait_ms(10);
        gpio_write_pin_high(LKBT51_INT_INPUT_PIN);
        wait_ms(300);
    }
}

static inline void lkbt51_expect_answer(void) {
#ifdef LKBT51_RESET_PIN
    if (!waiting_answer) {
        waiting_answer = true;
        last_comm_time = timer_read32();
    }
#endif
}

static uint8_t sn = 0;

uint8_t bt_module_last_sn(void) {
    return sn;
}

static void lkbt51_send_cmd(const uint8_t *data, uint8_t len, bool ack_enable) {
    uint8_t i;
    uint8_t pkt[BT_MODULE_PACKET_MAX_LEN] = {0};

    if (len > BT_MODULE_PACKET_MAX_LEN - 11) return;

    if (++sn == 0) ++sn;

    uint16_t checksum = 0;
    for (i = 0; i < len; i++)
        checksum += data[i];

    i        = 0;
    pkt[i++] = 0x84;
    pkt[i++] = 0x7e;
    pkt[i++] = 0x00;
    pkt[i++] = 0x00;
    pkt[i++] = 0xAA;
    pkt[i++] = ack_enable ? 0x56 : 0x55;
    pkt[i++] = len + 2;
    pkt[i++] = ~(len + 2) & 0xFF;
    pkt[i++] = sn;

    memcpy(pkt + i, data, len);
    i += len;
    pkt[i++] = checksum & 0xFF;
    pkt[i++] = (checksum >> 8) & 0xFF;

    expect_len = READ_LEN_AFTER_CMD;

    lk_dprintf("LK tx cmd %02X sn %d len %d int %d\n", data[0], sn, len, (int)gpio_read_pin(LKBT51_INT_OUTPUT_PIN));

    if (lkbt51_spi_start()) {
        spi_transmit(pkt, i);
        spi_stop();
    } else {
        lk_dprintf("LK tx: spi_start failed\n");
    }
}

static bool lkbt51_read(uint8_t *data, uint8_t len) {
    uint8_t pkt[BUFFER_SIZE] = {0};

    pkt[0] = 0x84;
    pkt[1] = 0x7f;
    pkt[2] = 0x00;
    pkt[3] = 0x80;

    if (len > READ_LEN_AFTER_CMD) len = READ_LEN_AFTER_CMD;

    if (!lkbt51_spi_start()) return false;
    spiExchange(&SPI_DRIVER, SPI_HEADER_LEN + len, pkt, data);
    spi_stop();

    return true;
}

void bt_module_send_keyboard(const uint8_t *report) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_KB;
    memcpy(payload + i, report, 8);
    i += 8;

    lkbt51_send_cmd(payload, i, true);
    lkbt51_expect_answer();
}

void bt_module_send_nkro(const uint8_t *report) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_KB_NKRO;
    memcpy(payload + i, report, 20); // NKRO report length is limited to 20 bytes
    i += 20;

    lkbt51_send_cmd(payload, i, true);
    lkbt51_expect_answer();
}

void bt_module_send_consumer(uint16_t usage) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_CONSUMER;
    payload[i++] = usage & 0xFF;
    payload[i++] = (usage >> 8) & 0xFF;
    i += 4; // QMK doesn't send multiple consumer reports, just skip 2nd and 3rd consumer reports

    lkbt51_send_cmd(payload, i, true);
    lkbt51_expect_answer();
}

void bt_module_send_system(uint16_t usage) {
    uint8_t hid_usage = usage & 0xFF;

    if ((hid_usage < 0x81 || hid_usage > 0x83) && hid_usage != 0x9B && hid_usage != 0x00) return;

    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_SYSTEM;
    if (hid_usage == 0x00) {
        payload[i++] = 0x00;
    } else if (hid_usage >= 0x81 && hid_usage <= 0x83) {
        payload[i++] = 0x01 << (hid_usage - 0x81);
    } else if (hid_usage == 0x9B) {
        payload[i++] = 0x08;
    }

    lkbt51_send_cmd(payload, i, true);
    lkbt51_expect_answer();
}

void bt_module_send_mouse(uint8_t buttons, int8_t x, int8_t y, int8_t v, int8_t h) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SEND_MOUSE;
    payload[i++] = buttons;
    payload[i++] = (uint8_t)x;
    payload[i++] = (x < 0) ? 0xff : 0x00; // the module uses 16bit reports, set high byte
    payload[i++] = (uint8_t)y;
    payload[i++] = (y < 0) ? 0xff : 0x00; // the module uses 16bit reports, set high byte
    payload[i++] = (uint8_t)v;
    payload[i++] = (uint8_t)h;

    lkbt51_send_cmd(payload, i, false);
}

/* Send ack to connection event, the module will retry 2 times if no ack is received */
static void lkbt51_send_conn_evt_ack(void) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CONNECTION_EVT_ACK;

    lkbt51_send_cmd(payload, i, false);
}

void bt_module_pairing(uint8_t host_idx) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CMD_PAIRING;
    payload[i++] = host_idx;
    payload[i++] = 0; // Timeout, 0 for default
    payload[i++] = 0;
    payload[i++] = BT_MODULE_PAIRING_MODE_LESC_OR_SSP;
    payload[i++] = BT_MODULE_MODE_CLASSIC; // BR/LE
    payload[i++] = 0;                      // LE TX power

    lkbt51_wake();
    lkbt51_send_cmd(payload, i, true);
}

/* Timeout : 2 ~ 255 seconds */
void bt_module_connect(uint8_t host_idx, uint16_t timeout) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CMD_CONNECT;
    payload[i++] = host_idx;
    payload[i++] = timeout & 0xFF;
    payload[i++] = (timeout >> 8) & 0xFF;

    lkbt51_wake();
    lkbt51_send_cmd(payload, i, true);
    lkbt51_expect_answer();
}

void bt_module_disconnect(void) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CMD_DISCONNECT;
    payload[i++] = 0; // Sleep mode

    /* Keep the chip select asserted for a while to make sure the module is awake */
    gpio_write_pin_low(LKBT51_INT_INPUT_PIN);
    wait_ms(100);

    lkbt51_send_cmd(payload, i, true);
}

void bt_module_read_state_reg(uint8_t reg, uint8_t len) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CMD_READ_STATE_REG;
    payload[i++] = reg;
    payload[i++] = len;

    lkbt51_send_cmd(payload, i, false);
}

void bt_module_set_param(const bt_module_param_t *param) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = BT_MODULE_CMD_SET_CONFIG;
    memcpy(payload + i, param, sizeof(bt_module_param_t));
    i += sizeof(bt_module_param_t);

    lkbt51_send_cmd(payload, i, false);
}

void bt_module_set_local_name(const char *name) {
    uint8_t i   = 0;
    uint8_t len = strlen(name);
    memset(payload, 0, sizeof(payload));

    if (len > 32) len = 32;

    payload[i++] = BT_MODULE_CMD_SET_NAME;
    memcpy(payload + i, name, len);
    i += len;

    lkbt51_send_cmd(payload, i, false);
}

void bt_module_update_battery_level(uint8_t percent) {
    uint8_t i = 0;
    memset(payload, 0, sizeof(payload));

    payload[i++] = LKBT51_CMD_UPDATE_BAT_LVL;
    payload[i++] = percent;

    lkbt51_send_cmd(payload, i, false);
}

/* Battery voltage resistive voltage divider on the module side */
#ifndef LKBT51_RVD_R1
#    define LKBT51_RVD_R1 560
#endif
#ifndef LKBT51_RVD_R2
#    define LKBT51_RVD_R2 499
#endif

uint16_t bt_module_battery_raw_to_mv(uint16_t raw) {
    return ((uint32_t)raw) * (LKBT51_RVD_R1 + LKBT51_RVD_R2) / LKBT51_RVD_R2;
}

static void lkbt51_event_handler(uint8_t evt_type, uint8_t *data, uint8_t len) {
    switch (evt_type) {
        case LKBT51_EVT_ACK:
            if (len >= 3) keychron_bluetooth_on_ack(data[1], data[2], data[0]);
            break;
        case LKBT51_EVT_RESET:
            dprintf("LKBT51_EVT_RESET\n");
            keychron_bluetooth_on_reset(data[0]);
            break;
        case LKBT51_EVT_HID_EVENT:
            dprintf("LKBT51_EVT_HID_EVENT\n");
            keychron_bluetooth_on_leds(data[0]);
            break;
        case LKBT51_EVT_QUERY_RSP:
        case LKBT51_EVT_LE_CONNECTION:
        case LKBT51_EVT_HOST_TYPE:
        case LKBT51_EVT_OTA_RSP:
            break;
        default:
            dprintf("LKBT51: unknown event %02X\n", evt_type);
            break;
    }
}

void bt_module_task(void) {
    if (gpio_read_pin(LKBT51_INT_OUTPUT_PIN) == 0) {
        uint8_t buf[BUFFER_SIZE] = {0};

        if (!lkbt51_read(buf, expect_len)) {
            lk_dprintf("LK rx: spi_start failed\n");
            return;
        }
#if LKBT51_DEBUG
        dprintf("LK rx %d:", expect_len);
        for (uint8_t k = SPI_HEADER_LEN; k < SPI_HEADER_LEN + expect_len; k++) {
            dprintf(" %02X", buf[k]);
        }
        dprintf("\n");
#endif

        /* The answer starts with the status of the module ... */
        uint8_t *pbuf = buf + SPI_HEADER_LEN;

        if (pbuf[0] == 0xAA && pbuf[1] == 0x54 && pbuf[4] == (uint8_t)(~0x54) && pbuf[5] == (uint8_t)(~0xAA)) {
            dprintf("LKBT51 protocol version: %x\n", pbuf[3] << 8 | pbuf[2]);
        } else if (pbuf[0] == 0xAA) {
            uint8_t evt_mask = pbuf[1];
#ifdef LKBT51_RESET_PIN
            waiting_answer = false;
#endif

            if (evt_mask & LK_EVT_MSK_RESET) {
                /* Event numbering restarts after a reset of the module */
                last_evt_sn = 0;
                keychron_bluetooth_on_reset(pbuf[2]);
            }

            if (evt_mask & LK_EVT_MSK_CONNECTION) {
                uint8_t state    = pbuf[2];
                uint8_t host_idx = pbuf[3];
                lkbt51_send_conn_evt_ack();
                keychron_bluetooth_on_connection_state(state, host_idx);
            }

            if (evt_mask & LK_EVT_MSK_LED) {
                keychron_bluetooth_on_leds(pbuf[4]);
            }

            if (evt_mask & LK_EVT_MSK_RPT_INTERVAL) {
                uint32_t interval;
                if (pbuf[8] & 0x80) {
                    interval = (pbuf[8] & 0x7F) * 1250;
                } else {
                    interval = (pbuf[8] & 0x7F) * 125;
                }

                interval /= 1000;
                if (interval > 7) interval /= 3;

                keychron_bluetooth_on_report_interval(interval);
            }

            if (evt_mask & LK_EVT_MSK_BATT) {
                keychron_bluetooth_on_battery(pbuf[6] << 8 | pbuf[5]);
            }
        }

        /* ... which may be followed by an event packet */
        for (uint8_t i = 10; i < BUFFER_SIZE - 5; i++) {
            if (buf[i] == 0xAA && buf[i + 1] == 0x57     // Packet head
                && (~buf[i + 2] & 0xFF) == buf[i + 3]) { // Check whether len is valid
                uint8_t len    = buf[i + 2];
                uint8_t evt_sn = buf[i + 4];
                pbuf           = &buf[i + 5];

                if (len < 3 || i + 5 + len > BUFFER_SIZE) break;

                uint16_t checksum = 0;
                for (uint8_t k = 0; k < len - 2; k++) {
                    checksum += pbuf[k];
                }

                if ((checksum & 0xff) == pbuf[len - 2] && ((checksum >> 8) & 0xff) == pbuf[len - 1]) {
                    /* The module keeps the last event in its buffer, skip it when it is read again */
                    if (evt_sn != last_evt_sn) {
                        last_evt_sn = evt_sn;
                        lkbt51_event_handler(pbuf[0], pbuf + 1, len - 3);
                    }
                }
                break;
            }
        }
    }

#ifdef LKBT51_RESET_PIN
    /* Reset the module if it stopped answering */
    if (waiting_answer && timer_elapsed32(last_comm_time) > LKBT51_COMM_TIMEOUT_MS) {
        dprintf("LKBT51 not responding, resetting\n");
        gpio_write_pin_low(LKBT51_RESET_PIN);
        wait_ms(10);
        gpio_write_pin_high(LKBT51_RESET_PIN);
        wait_ms(200);
        waiting_answer = false;
        bt_module_connect(0, 0);
        waiting_answer = false;
    }
#endif
}
