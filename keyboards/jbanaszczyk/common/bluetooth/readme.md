# Keychron Bluetooth

Bluetooth support for Keychron keyboards with a CKBT51 (UART) or LKBT51 (SPI) module, built on QMK's
[Bluetooth](https://docs.qmk.fm/features/bluetooth) driver API (`BLUETOOTH_DRIVER = custom`), the connection
subsystem and the [battery](https://docs.qmk.fm/features/battery) driver API. Nothing outside of
`keyboards/jbanaszczyk` is touched.

| File                   | Purpose                                                                   |
|------------------------|---------------------------------------------------------------------------|
| `bluetooth.mk`         | Include it from the keyboard's `rules.mk` after setting `KEYCHRON_BT_MODULE` |
| `keychron_bluetooth.c` | `bluetooth_*()`, host selection, report queue, indication, battery level  |
| `ckbt51.c`             | CKBT51 protocol, `KEYCHRON_BT_MODULE = ckbt51`                             |
| `lkbt51.c`             | LKBT51 protocol, `KEYCHRON_BT_MODULE = lkbt51`                             |
| `bt_module.h`          | Interface between the two layers                                          |

## Usage

* The mode switch selects the host, it calls `connection_set_host_noeeprom()`. `OU_USB`, `OU_BT` and `OU_AUTO` work
  as well until the switch is toggled the next time.
* `BT_PRF1` ~ `BT_PRF3`: tap to connect to host 1 ~ 3, hold for 2 seconds to pair that slot with a new host.
* The Bluetooth LED blinks slowly while pairing, quickly while reconnecting and lights up for 2 seconds once connected.
* Pressing a key while disconnected reconnects to the last host.
* `battery_get_percent()` returns the battery level, `keychron_bluetooth_battery_voltage()` the voltage in mV. The
  module measures the battery only while it is connected to a host, 100% is reported until then.
* `keychron_bluetooth_get_state()` and `keychron_bluetooth_state_changed_user()` give access to the state of the link.

## Configuration

| Define                                       | Default | Description                                          |
|----------------------------------------------|---------|------------------------------------------------------|
| `KEYCHRON_BT_MODE_SELECT_PIN`                | *n/a*   | Mode switch, low: Bluetooth, high: cable             |
| `KEYCHRON_BT_LED_PIN`                        | *n/a*   | Bluetooth indication LED, set up by the keyboard     |
| `KEYCHRON_BT_LED_ON_STATE`                   | `1`     | Level turning the LED on                             |
| `KEYCHRON_BT_LED_STATES_INDEX`               | *n/a*   | Index of that LED in the `led_state_machine` module  |
| `KEYCHRON_BT_HOST_COUNT`                     | `3`     | Number of host slots                                 |
| `KEYCHRON_BT_PAIRING_HOLD_TIME`              | `2000`  | Hold time of `BT_PRFx` to start pairing (ms)         |
| `KEYCHRON_BT_CONNECTED_BACKLIGHT_TIMEOUT`    | `600`   | Backlight timeout on Bluetooth, connected (s)        |
| `KEYCHRON_BT_DISCONNECTED_BACKLIGHT_TIMEOUT` | `40`    | Backlight timeout on Bluetooth, not connected (s)    |
| `KEYCHRON_BT_CONNECTED_IDLE_TIMEOUT`         | `7200`  | The module drops the link after this idle time (s)   |
| `KEYCHRON_BT_REPORT_QUEUE_SIZE`              | `64`    | Number of buffered reports                           |

Module pins: `CKBT51_RESET_PIN`, `CKBT51_INT_INPUT_PIN`, `CKBT51_INT_OUTPUT_PIN`, `CKBT51_UART_DRIVER`,
`CKBT51_UART_TX_PIN`, `CKBT51_UART_RX_PIN` or `LKBT51_RESET_PIN`, `LKBT51_INT_INPUT_PIN`, `LKBT51_INT_OUTPUT_PIN`.

## Limitations compared to the Keychron firmware

* No low power mode: the MCU never sleeps, so the battery drains faster. Only the backlight is turned off when idle.
* No low battery indication and no shutdown on an empty battery.
* No 2.4G, no VIA/raw HID over Bluetooth, no module firmware update, no factory reset of the module.
* NKRO reports are limited to the first 152 keycodes.

## Hardware

| Keyboard          | Module | Bus                                              | Notes                                                         |
|-------------------|--------|--------------------------------------------------|---------------------------------------------------------------|
| K1 Pro            | CKBT51 | USART2 (TX `A2`, RX `A3`), wake `A5`, INT `A6`   | Mode switch `A10` has an external pull-down, no internal pull |
| K1 Version 6      | LKBT51 | SPI shared with the LED drivers, CS `A4`, INT `B1` | All transfers go through QMK's `spi_master`                   |

## How it works

* Reports are queued and sent one by one. Each report is resent until the module acknowledges it, the ACK must carry
  the sequence number of that report (or of one of its retries). LKBT51 leaves its last event in the read buffer, events
  with the same sequence number are processed only once.
* A report the module doesn't answer within 2 seconds (LKBT51 only) resets the module, it then reconnects to the last
  host.
* After a (re)connection an empty keyboard and consumer report is sent, so the host never keeps a stuck key.

## Debugging

Enable `"console": true` in the keyboard's `features`, set `debug_enable = true` (e.g. in `keyboard_post_init_user()`)
and run `qmk console`. State changes of the link (`Bluetooth state X -> Y`) and module resets are logged, the state
numbers follow `keychron_bt_state_t`. `#define LKBT51_DEBUG 1` additionally dumps every SPI transfer with the LKBT51.

## Origin

The module protocol was taken from the Keychron QMK fork (`github.com/Keychron/qmk_firmware`):
`keyboards/keychron/bluetooth/ckbt51.c` on branch `wls_2025q1` and `keyboards/keychron/common/wireless/lkbt51.c` on
branch `2025q3`. The rest of Keychron's wireless stack (transport, report buffer, indicators, low power mode) is
replaced by QMK's Bluetooth and connection subsystems.

