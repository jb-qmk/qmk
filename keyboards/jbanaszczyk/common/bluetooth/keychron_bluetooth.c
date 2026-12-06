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
 * Glue between the Keychron Bluetooth modules and QMK's Bluetooth driver API.
 *
 * Replaces the transport/wireless/report_buffer/indicator stack of the Keychron
 * QMK fork: the host selection is done by QMK's connection subsystem, this file
 * only tracks the state of the module and feeds it with reports.
 */

#include <string.h>
#include "quantum.h"
#include "hal.h"
#include "usb_main.h"
#include "bluetooth.h"
#include "connection.h"
#include "keychron_bluetooth.h"
#include "bt_module.h"
#ifdef BATTERY_DRIVER_CUSTOM
#    include "battery_driver.h"
#endif

/* With the led_state_machine module the indication goes through a token, otherwise straight to the pin */
#if defined(COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE) && defined(KEYCHRON_BT_LED_STATES_INDEX)
#    include "led_state_machine.h"
#    define KEYCHRON_BT_INDICATE_WITH_LED_STATES
static led_states_token_t indication_token;
#endif

#ifndef USB_GETSTATUS_REMOTE_WAKEUP_ENABLED
#    define USB_GETSTATUS_REMOTE_WAKEUP_ENABLED (2U)
#endif

#ifndef KEYCHRON_BT_HOST_COUNT
#    define KEYCHRON_BT_HOST_COUNT 3
#endif

/* How long BT_PRFx has to be held to start pairing */
#ifndef KEYCHRON_BT_PAIRING_HOLD_TIME
#    define KEYCHRON_BT_PAIRING_HOLD_TIME 2000
#endif

/* Time the mode switch has to be stable */
#ifndef KEYCHRON_BT_MODE_SWITCH_DEBOUNCE
#    define KEYCHRON_BT_MODE_SWITCH_DEBOUNCE 100
#endif

/* Backlight is turned off after this time of inactivity while running on Bluetooth (seconds) */
#ifndef KEYCHRON_BT_CONNECTED_BACKLIGHT_TIMEOUT
#    define KEYCHRON_BT_CONNECTED_BACKLIGHT_TIMEOUT 600
#endif
#ifndef KEYCHRON_BT_DISCONNECTED_BACKLIGHT_TIMEOUT
#    define KEYCHRON_BT_DISCONNECTED_BACKLIGHT_TIMEOUT 40
#endif

/* Parameters of the module */
#ifndef KEYCHRON_BT_CONNECTED_IDLE_TIMEOUT
#    define KEYCHRON_BT_CONNECTED_IDLE_TIMEOUT 7200
#endif
#ifndef KEYCHRON_BT_PAIRING_TIMEOUT
#    define KEYCHRON_BT_PAIRING_TIMEOUT 180
#endif
#ifndef KEYCHRON_BT_RECONNECT_TIMEOUT
#    define KEYCHRON_BT_RECONNECT_TIMEOUT 5
#endif

/* The report queue makes sure reports are not sent faster than the module can take them
 * (macros, send_string). Each entry takes about 34 bytes of RAM. */
#ifndef KEYCHRON_BT_REPORT_QUEUE_SIZE
#    define KEYCHRON_BT_REPORT_QUEUE_SIZE 64
#endif
#ifndef KEYCHRON_BT_REPORT_RETRY_COUNT
#    define KEYCHRON_BT_REPORT_RETRY_COUNT 30
#endif

#if defined(KEYCHRON_BT_MODULE_LKBT51)
#    define REPORT_INTERVAL_DEFAULT 1
#    define REPORT_RETRY_INTERVAL 2
/* Host index used by the Keychron firmware to reconnect after switching to Bluetooth */
#    define RECONNECT_HOST_INDEX 30
#else
#    define REPORT_INTERVAL_DEFAULT 3
#    define REPORT_RETRY_INTERVAL 7
#    define RECONNECT_HOST_INDEX 0
#endif

/* Battery voltages, in mV */
#ifndef KEYCHRON_BT_BATTERY_FULL_VOLTAGE
#    define KEYCHRON_BT_BATTERY_FULL_VOLTAGE 4100
#endif
#ifndef KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE
#    define KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE 3500
#endif
#ifndef KEYCHRON_BT_BATTERY_SHUTDOWN_VOLTAGE
#    define KEYCHRON_BT_BATTERY_SHUTDOWN_VOLTAGE 3300
#endif
#ifndef KEYCHRON_BT_BATTERY_MEASURE_INTERVAL
#    define KEYCHRON_BT_BATTERY_MEASURE_INTERVAL 3000
#endif

#ifndef KEYCHRON_BT_LED_ON_STATE
#    define KEYCHRON_BT_LED_ON_STATE 1
#endif

enum {
    REPORT_TYPE_NONE,
    REPORT_TYPE_KB,
    REPORT_TYPE_NKRO,
    REPORT_TYPE_CONSUMER,
};

typedef struct {
    uint8_t type;
    union {
        uint8_t  keyboard[8];
        uint8_t  nkro[20];
        uint16_t consumer;
    };
} bt_report_t;

static keychron_bt_state_t bt_state         = KEYCHRON_BT_RESET;
static uint32_t            state_time       = 0;
static uint8_t             host_index       = 0;
static uint8_t             led_state        = 0;
static bool                pincode_entry    = false;
static bool                bt_active        = false; /* Bluetooth is the host selected by the connection subsystem */
static bool                first_disconnect = true;
static uint32_t            connect_time     = 0;

static bt_report_t report_queue[KEYCHRON_BT_REPORT_QUEUE_SIZE];
static uint16_t    report_queue_head = 0;
static uint16_t    report_queue_tail = 0;
static bt_report_t current_report;
static uint8_t     report_retry        = 0;
static uint8_t     report_interval     = REPORT_INTERVAL_DEFAULT;
static uint8_t     connection_interval = REPORT_INTERVAL_DEFAULT;
static uint32_t    report_time         = 0;
static uint32_t    report_retry_time   = 0;
static uint8_t     report_first_sn     = 0;
static uint8_t     report_last_sn      = 0;

static uint8_t  pairing_key_host  = 0;
static uint32_t pairing_key_timer = 0;

static uint16_t battery_mv = 0;

__attribute__((weak)) void keychron_bluetooth_state_changed_kb(keychron_bt_state_t state, uint8_t host_idx) {}
__attribute__((weak)) void keychron_bluetooth_state_changed_user(keychron_bt_state_t state, uint8_t host_idx) {}

/* ---------------------------------------------------------------------------
 * State handling
 * ------------------------------------------------------------------------- */

static void report_queue_reset(void) {
    report_queue_head = 0;
    report_queue_tail = 0;
    report_retry      = 0;
    report_interval   = connection_interval;
    report_time       = timer_read32();
}

static void set_state(keychron_bt_state_t state) {
    if (bt_state != state) {
        dprintf("Bluetooth state %d -> %d, host %d\n", bt_state, state, host_index);
        bt_state   = state;
        state_time = timer_read32();
        keychron_bluetooth_state_changed_user(state, host_index);
        keychron_bluetooth_state_changed_kb(state, host_index);
    }
}

static inline bool can_send_reports(void) {
    return bt_state == KEYCHRON_BT_CONNECTED || (bt_state == KEYCHRON_BT_PAIRING && pincode_entry);
}

static void module_set_param(void) {
    bt_module_param_t param = {
        .event_mode             = 0x02,
        .connected_idle_timeout = KEYCHRON_BT_CONNECTED_IDLE_TIMEOUT,
        .pairing_timeout        = KEYCHRON_BT_PAIRING_TIMEOUT,
        .pairing_mode           = 0,
        .reconnect_timeout      = KEYCHRON_BT_RECONNECT_TIMEOUT,
        .report_rate            = 90,
        .vendor_id_source       = 1,
#if defined(KEYCHRON_BT_MODULE_LKBT51)
        .vendor_id = VENDOR_ID,
#else
        .vendor_id = 0, /* The module always reports 0x3434 */
#endif
        .product_id = PRODUCT_ID,
    };
    bt_module_set_param(&param);
}

static void module_param_init(void) {
    bt_module_set_local_name(PRODUCT);
    wait_ms(10);
    module_set_param();
    wait_ms(10);
}

keychron_bt_state_t keychron_bluetooth_get_state(void) {
    return bt_state;
}

uint8_t keychron_bluetooth_get_host(void) {
    return host_index;
}

void keychron_bluetooth_connect(uint8_t host_idx) {
    if (host_idx != 0) {
        /* Do nothing when trying to connect to the currently connected host */
        if (host_index == host_idx && bt_state == KEYCHRON_BT_CONNECTED) return;

        host_index = host_idx;
        led_state  = 0;
    }
    bt_module_connect(host_idx, 0);
    connect_time = timer_read32();
    set_state(KEYCHRON_BT_RECONNECTING);
}

void keychron_bluetooth_pair(uint8_t host_idx) {
    bt_module_pairing(host_idx);
    host_index = host_idx;
    set_state(KEYCHRON_BT_PAIRING);
}

void keychron_bluetooth_disconnect(void) {
    bt_module_disconnect();
}

/* Reports are only accepted when connected, otherwise key presses try to bring the link back */
static bool ready_to_send(void) {
    if (!bt_active) return false;
    if (can_send_reports()) return true;

    switch (bt_state) {
        case KEYCHRON_BT_RESET:
        case KEYCHRON_BT_PAIRING:
            break;
        case KEYCHRON_BT_RECONNECTING:
            /* The module gives up after KEYCHRON_BT_RECONNECT_TIMEOUT and reports a disconnection,
             * retry by ourselves only if that event got lost. */
            if (timer_elapsed32(connect_time) < (KEYCHRON_BT_RECONNECT_TIMEOUT + 2) * 1000) break;
            /* fallthrough */
        default:
            keychron_bluetooth_connect(0);
            break;
    }
    return false;
}

static void report_enqueue(const bt_report_t *report);

/* ---------------------------------------------------------------------------
 * Events from the module
 * ------------------------------------------------------------------------- */

void keychron_bluetooth_on_reset(uint8_t reason) {
    /* Reports pending in the module are lost, do not keep retrying the last one */
    report_queue_reset();
    set_state(KEYCHRON_BT_RESET);
#if defined(KEYCHRON_BT_MODULE_LKBT51)
    module_param_init();
#else
    /* As after boot: the parameters go out on the next disconnected event, then the link is restored */
    first_disconnect = true;
#endif
}

void keychron_bluetooth_on_connection_state(uint8_t module_state, uint8_t host_idx) {
    switch (module_state) {
        case BT_MODULE_CONNECTED:
            host_index    = host_idx;
            pincode_entry = false;
            set_state(KEYCHRON_BT_CONNECTED);
            if (bt_active) {
                clear_keyboard();
                /* QMK does not send unchanged reports, release everything on the host explicitly */
                bt_report_t r = {.type = REPORT_TYPE_KB};
                report_enqueue(&r);
                bt_report_t c = {.type = REPORT_TYPE_CONSUMER, .consumer = 0};
                report_enqueue(&c);
            }
#ifdef BATTERY_DRIVER_CUSTOM
            if (battery_mv) bt_module_update_battery_level(battery_driver_sample_percent());
#endif
            break;
        case BT_MODULE_DISCOVERABLE:
            host_index = host_idx;
            set_state(KEYCHRON_BT_PAIRING);
            break;
        case BT_MODULE_RECONNECTING:
            host_index   = host_idx;
            connect_time = timer_read32();
            set_state(KEYCHRON_BT_RECONNECTING);
            break;
        case BT_MODULE_DISCONNECTED:
        case BT_MODULE_SLEEP:
            led_state     = 0;
            pincode_entry = false;
            report_queue_reset();
            set_state(module_state == BT_MODULE_SLEEP ? KEYCHRON_BT_SUSPEND : KEYCHRON_BT_DISCONNECTED);
            if (bt_active) led_update_kb((led_t){.raw = led_state});

            /* The module enters the disconnected state after boot, it is ready to take its parameters now */
            if (module_state == BT_MODULE_DISCONNECTED && first_disconnect) {
                first_disconnect = false;
                module_param_init();
                if (bt_active) keychron_bluetooth_connect(0);
            }
            break;
        case BT_MODULE_PINCODE_ENTRY:
            pincode_entry = true;
            break;
        case BT_MODULE_EXIT_PINCODE_ENTRY:
            pincode_entry = false;
            break;
    }
}

void keychron_bluetooth_on_leds(uint8_t leds) {
    led_state = leds;
}

void keychron_bluetooth_on_ack(uint8_t cmd, uint8_t status, uint8_t sn) {
    switch (cmd) {
        case BT_MODULE_CMD_SEND_KB:
        case BT_MODULE_CMD_SEND_KB_NKRO:
        case BT_MODULE_CMD_SEND_CONSUMER:
        case BT_MODULE_CMD_SEND_SYSTEM:
        case BT_MODULE_CMD_SEND_MOUSE:
            /* Only an ACK of the report being sent (or one of its retries) means it was delivered */
            if (sn != 0 && (uint8_t)(sn - report_first_sn) > (uint8_t)(report_last_sn - report_first_sn)) {
                dprintf("BT ack ignored, expecting sn %d..%d\n", report_first_sn, report_last_sn);
                break;
            }
            switch (status) {
                case BT_MODULE_ACK_SUCCESS:
                    report_retry    = 0;
                    report_interval = connection_interval;
                    break;
                case BT_MODULE_ACK_FIFO_HALF_WARNING:
                    report_retry    = 0;
                    report_interval = connection_interval + 5;
                    break;
                case BT_MODULE_ACK_FIFO_FULL_ERROR:
#if defined(KEYCHRON_BT_MODULE_LKBT51)
                    report_interval = connection_interval + 10;
#else
                    report_retry = 10;
#endif
                    break;
            }
            break;
#if !defined(KEYCHRON_BT_MODULE_LKBT51)
        case BT_MODULE_CMD_SET_NAME:
            /* CKBT51 may drop the parameters sent right after the name, send them again */
            module_set_param();
            break;
#endif
        default:
            break;
    }
}

void keychron_bluetooth_on_report_interval(uint8_t interval_ms) {
    connection_interval = interval_ms ? interval_ms : 1;
    report_interval     = connection_interval;
}

void keychron_bluetooth_on_battery(uint16_t raw) {
    battery_mv = bt_module_battery_raw_to_mv(raw);
}

/* ---------------------------------------------------------------------------
 * Report queue
 * ------------------------------------------------------------------------- */

static inline bool report_queue_is_empty(void) {
    return report_queue_head == report_queue_tail;
}

static inline bool report_queue_is_full(void) {
    return ((report_queue_head + 1) % KEYCHRON_BT_REPORT_QUEUE_SIZE) == report_queue_tail;
}

static void report_send(const bt_report_t *report) {
    switch (report->type) {
        case REPORT_TYPE_KB:
            bt_module_send_keyboard(report->keyboard);
            break;
        case REPORT_TYPE_NKRO:
            bt_module_send_nkro(report->nkro);
            break;
        case REPORT_TYPE_CONSUMER:
            bt_module_send_consumer(report->consumer);
            break;
        default:
            break;
    }
    report_time = timer_read32();
}

static void report_queue_task(void) {
    if (!can_send_reports()) return;
    if (!report_retry && report_queue_is_empty()) return;
    if (timer_elapsed32(report_time) <= report_interval) return;

    if (report_retry == 0) {
        /* Next report, it is sent again until the module acknowledges it */
        current_report    = report_queue[report_queue_tail];
        report_queue_tail = (report_queue_tail + 1) % KEYCHRON_BT_REPORT_QUEUE_SIZE;
        report_retry      = KEYCHRON_BT_REPORT_RETRY_COUNT;
        report_retry_time = timer_read32();
        report_send(&current_report);
        report_first_sn = bt_module_last_sn();
        report_last_sn  = report_first_sn;
    } else if (timer_elapsed32(report_retry_time) > REPORT_RETRY_INTERVAL) {
        --report_retry;
        report_retry_time = timer_read32();
        report_send(&current_report);
        report_last_sn = bt_module_last_sn();
    }
}

static void report_enqueue(const bt_report_t *report) {
    if (report_queue_is_full()) {
        /* Give the module some time to take the pending reports, this is what happens with long macros */
        uint32_t start = timer_read32();
        while (report_queue_is_full() && can_send_reports() && timer_elapsed32(start) < 500) {
            bt_module_task();
            report_queue_task();
        }
        if (report_queue_is_full()) return;
    }

    report_queue[report_queue_head] = *report;
    report_queue_head               = (report_queue_head + 1) % KEYCHRON_BT_REPORT_QUEUE_SIZE;

    report_queue_task();
}

/* ---------------------------------------------------------------------------
 * QMK Bluetooth driver API
 * ------------------------------------------------------------------------- */

static void mode_switch_task(bool force);

void bluetooth_init(void) {
#ifdef KEYCHRON_BT_MODE_SELECT_PIN
    /* IMPORTANT: DO NOT enable the internal pull-up resistor, there is an external pull-down resistor */
    gpio_set_pin_input(KEYCHRON_BT_MODE_SELECT_PIN);
#endif
#ifdef KEYCHRON_BT_INDICATE_WITH_LED_STATES
    indication_token = led_states_allocate_reserved(KEYCHRON_BT_LED_STATES_INDEX);
#endif
    bt_module_init();
    report_queue_reset();
    set_state(KEYCHRON_BT_INITIALIZED);

    mode_switch_task(true);
}

bool bluetooth_is_connected(void) {
    return bt_state == KEYCHRON_BT_CONNECTED;
}

bool bluetooth_can_send_nkro(void) {
    /* Pin codes have to be entered with the boot protocol */
    return !pincode_entry;
}

uint8_t bluetooth_keyboard_leds(void) {
    return bt_state == KEYCHRON_BT_CONNECTED ? led_state : 0;
}

void bluetooth_send_keyboard(report_keyboard_t *report) {
    if (!ready_to_send()) return;

    bt_report_t r = {.type = REPORT_TYPE_KB};
    r.keyboard[0] = report->mods;
    r.keyboard[1] = 0;
    memcpy(&r.keyboard[2], report->keys, MIN(sizeof(report->keys), 6));
    report_enqueue(&r);
}

void bluetooth_send_nkro(report_nkro_t *report) {
    if (!ready_to_send()) return;

    bt_report_t r = {.type = REPORT_TYPE_NKRO};
    r.nkro[0]     = report->mods;
    memcpy(&r.nkro[1], report->bits, MIN(sizeof(report->bits), sizeof(r.nkro) - 1));
    report_enqueue(&r);
}

void bluetooth_send_mouse(report_mouse_t *report) {
    if (!ready_to_send()) return;

    bt_module_send_mouse(report->buttons, report->x, report->y, report->v, report->h);
}

void bluetooth_send_consumer(uint16_t usage) {
    if (!ready_to_send()) return;

    bt_report_t r = {.type = REPORT_TYPE_CONSUMER, .consumer = usage};
    report_enqueue(&r);
}

void bluetooth_send_system(uint16_t usage) {
    if (!ready_to_send()) return;

    bt_module_send_system(usage);
}

/* ---------------------------------------------------------------------------
 * Host selection
 * ------------------------------------------------------------------------- */

/* Position of the mode switch selects the host */
static void mode_switch_task(bool force) {
#ifdef KEYCHRON_BT_MODE_SELECT_PIN
    static uint8_t  mode = 0xFF;
    static uint8_t  last = 0xFF;
    static uint32_t time = 0;

    uint8_t pin = gpio_read_pin(KEYCHRON_BT_MODE_SELECT_PIN);

    if (pin != last) {
        last = pin;
        time = timer_read32();
    }

    if (pin != mode && (force || timer_elapsed32(time) > KEYCHRON_BT_MODE_SWITCH_DEBOUNCE)) {
        mode = pin;
        /* Low: Bluetooth, high: cable */
        connection_set_host_noeeprom(mode ? CONNECTION_HOST_USB : CONNECTION_HOST_BLUETOOTH);
    }
#endif
}

void host_connect_active_driver_kb(connection_host_t host) {
    if (host != CONNECTION_HOST_BLUETOOTH) return;

    bt_active = true;

    /* The keyboard may have been suspended by USB */
    suspend_wakeup_init();

    /* Disconnect and reconnect to sync the state with the module */
    bt_module_disconnect();
    uint32_t start = timer_read32();
    while (timer_elapsed32(start) < 100) {
        bt_module_task();
    }
    keychron_bluetooth_connect(RECONNECT_HOST_INDEX);
}

void host_disconnect_active_driver_kb(connection_host_t host) {
    if (host != CONNECTION_HOST_BLUETOOTH) return;

    /* Release all keys on the Bluetooth host before leaving it */
    if (can_send_reports()) {
        clear_keyboard();
        uint32_t start = timer_read32();
        while ((report_retry || !report_queue_is_empty()) && can_send_reports() && timer_elapsed32(start) < 100) {
            bt_module_task();
            report_queue_task();
        }
    }

    bt_active        = false;
    pairing_key_host = 0;
    bt_module_disconnect();

#ifdef RGB_MATRIX_ENABLE
    rgb_matrix_set_suspend_state(false);
#endif
#ifdef LED_MATRIX_ENABLE
    led_matrix_set_suspend_state(false);
#endif
}

/* ---------------------------------------------------------------------------
 * Housekeeping
 * ------------------------------------------------------------------------- */

#define PAIRING_BLINK_COUNT 10
#define PAIRING_BLINK_HALF_PERIOD_MS 1000
#define RECONNECTING_BLINK_COUNT 10
#define RECONNECTING_BLINK_HALF_PERIOD_MS 100
#define CONNECTED_INDICATION_MS 2000

#if defined(KEYCHRON_BT_INDICATE_WITH_LED_STATES)
static void indicator_task(void) {
    static bool                indicated_active = false;
    static keychron_bt_state_t indicated_state  = KEYCHRON_BT_RESET;

    if (bt_active == indicated_active && bt_state == indicated_state) {
        return;
    }
    indicated_active = bt_active;
    indicated_state  = bt_state;

    if (!bt_active) {
        led_states_off(indication_token);
        return;
    }

    switch (bt_state) {
        case KEYCHRON_BT_PAIRING:
            led_states_blink_with(indication_token, PAIRING_BLINK_COUNT, PAIRING_BLINK_HALF_PERIOD_MS, PAIRING_BLINK_HALF_PERIOD_MS);
            break;
        case KEYCHRON_BT_RECONNECTING:
            led_states_blink_with(indication_token, RECONNECTING_BLINK_COUNT, RECONNECTING_BLINK_HALF_PERIOD_MS, RECONNECTING_BLINK_HALF_PERIOD_MS);
            break;
        case KEYCHRON_BT_CONNECTED: {
            const uint32_t connected_for = timer_elapsed32(state_time);
            led_states_flash_with(indication_token, connected_for < CONNECTED_INDICATION_MS ? CONNECTED_INDICATION_MS - connected_for : 0);
            break;
        }
        default:
            led_states_off(indication_token);
            break;
    }
}
#elif defined(KEYCHRON_BT_LED_PIN)
static void indicator_task(void) {
    static bool led_on = false;
    bool        on     = false;

    if (bt_active) {
        uint32_t t = timer_elapsed32(state_time);
        switch (bt_state) {
            case KEYCHRON_BT_PAIRING:
                on = (t / PAIRING_BLINK_HALF_PERIOD_MS) % 2 == 0;
                break;
            case KEYCHRON_BT_RECONNECTING:
                on = (t / RECONNECTING_BLINK_HALF_PERIOD_MS) % 2 == 0;
                break;
            case KEYCHRON_BT_CONNECTED:
                on = t < CONNECTED_INDICATION_MS;
                break;
            default:
                break;
        }
    }

    if (on != led_on) {
        led_on = on;
        gpio_write_pin(KEYCHRON_BT_LED_PIN, on ? KEYCHRON_BT_LED_ON_STATE : !KEYCHRON_BT_LED_ON_STATE);
    }
}
#else
static void indicator_task(void) {}
#endif

/* There is no low power mode, at least turn the backlight off when the keyboard is idle on battery */
static void backlight_timeout_task(void) {
#if defined(RGB_MATRIX_ENABLE) || defined(LED_MATRIX_ENABLE)
    static bool backlight_off = false;

    if (!bt_active) {
        backlight_off = false;
        return;
    }

    uint32_t timeout = (bt_state == KEYCHRON_BT_CONNECTED ? KEYCHRON_BT_CONNECTED_BACKLIGHT_TIMEOUT : KEYCHRON_BT_DISCONNECTED_BACKLIGHT_TIMEOUT) * 1000UL;
    bool     off     = last_input_activity_elapsed() > timeout;

    if (off != backlight_off) {
        backlight_off = off;
#    ifdef RGB_MATRIX_ENABLE
        rgb_matrix_set_suspend_state(off);
#    endif
#    ifdef LED_MATRIX_ENABLE
        led_matrix_set_suspend_state(off);
#    endif
    }
#endif
}

static void pairing_key_task(void) {
    if (pairing_key_host && timer_elapsed32(pairing_key_timer) > KEYCHRON_BT_PAIRING_HOLD_TIME) {
        uint8_t host     = pairing_key_host;
        pairing_key_host = 0;
        keychron_bluetooth_pair(host);
    }
}

static void battery_measure_task(void) {
#ifdef BATTERY_DRIVER_CUSTOM
    static uint32_t measure_time = 0;
    static uint8_t  reported     = 0xFF;

    if (bt_state != KEYCHRON_BT_CONNECTED) return;
    if (timer_elapsed32(measure_time) < KEYCHRON_BT_BATTERY_MEASURE_INTERVAL) return;
    /* Do not get in the way of the reports */
    if (report_retry || !report_queue_is_empty()) return;

    measure_time = timer_read32();
    bt_module_read_state_reg(0x05, 0x02);

    if (battery_mv) {
        uint8_t percent = battery_driver_sample_percent();
        if (percent != reported) {
            reported = percent;
            bt_module_update_battery_level(percent);
        }
    }
#endif
}

/* QMK does not handle USB suspend in the main loop when Bluetooth is enabled (NO_USB_STARTUP_CHECK),
 * do it here as long as USB is the selected host. */
static void usb_suspend_task(void) {
    if (bt_active || USB_DRIVER.state != USB_SUSPENDED) return;
    if (connection_get_host() != CONNECTION_HOST_USB) return;

    while (USB_DRIVER.state == USB_SUSPENDED) {
        mode_switch_task(false);
        if (connection_get_host() != CONNECTION_HOST_USB) {
            suspend_wakeup_init();
            return;
        }

        /* Do this in the suspended state */
        suspend_power_down();
        /* Remote wakeup */
        if (suspend_wakeup_condition() && (USB_DRIVER.status & USB_GETSTATUS_REMOTE_WAKEUP_ENABLED)) {
            usbWakeupHost(&USB_DRIVER);
#if defined(USB_SUSPEND_WAKEUP_DELAY) && USB_SUSPEND_WAKEUP_DELAY > 0
            wait_ms(USB_SUSPEND_WAKEUP_DELAY);
#endif
        }
    }
}

void bluetooth_task(void) {
    mode_switch_task(false);
    bt_module_task();
    report_queue_task();
    pairing_key_task();
    indicator_task();
    backlight_timeout_task();
    battery_measure_task();
    usb_suspend_task();
}

/* ---------------------------------------------------------------------------
 * Keycodes
 * ------------------------------------------------------------------------- */

bool process_record_keychron_bluetooth(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case QK_BLUETOOTH_PROFILE1 ... QK_BLUETOOTH_PROFILE5: {
            uint8_t host = keycode - QK_BLUETOOTH_PROFILE1 + 1;
            if (host > KEYCHRON_BT_HOST_COUNT || !bt_active) return false;

            if (record->event.pressed) {
                pairing_key_host  = host;
                pairing_key_timer = timer_read32();
                keychron_bluetooth_connect(host);
            } else {
                pairing_key_host = 0;
            }
            return false;
        }
        default:
            return true;
    }
}

/* ---------------------------------------------------------------------------
 * Battery, see QMK's battery driver API
 * ------------------------------------------------------------------------- */

uint16_t keychron_bluetooth_battery_voltage(void) {
    return battery_mv;
}

#ifdef BATTERY_DRIVER_CUSTOM
void battery_driver_init(void) {}

uint8_t battery_driver_sample_percent(void) {
    /* Not measured yet, the module only reports the voltage while connected */
    if (battery_mv == 0) return 100;

    if (battery_mv > KEYCHRON_BT_BATTERY_FULL_VOLTAGE) return 100;

    if (battery_mv > KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE) {
        return ((uint32_t)battery_mv - KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE) * 80 / (KEYCHRON_BT_BATTERY_FULL_VOLTAGE - KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE) + 20;
    }

    if (battery_mv > KEYCHRON_BT_BATTERY_SHUTDOWN_VOLTAGE) {
        return ((uint32_t)battery_mv - KEYCHRON_BT_BATTERY_SHUTDOWN_VOLTAGE) * 20 / (KEYCHRON_BT_BATTERY_EMPTY_VOLTAGE - KEYCHRON_BT_BATTERY_SHUTDOWN_VOLTAGE);
    }

    return 0;
}
#endif
