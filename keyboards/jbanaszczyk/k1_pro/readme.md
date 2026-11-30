# Keychron K1 Pro

![Keychron K1 Pro](https://github.com/Keychron/ProductImage/blob/main/K_Pro/k1_pro.jpg?raw=true)

A customizable low profile 80% TKL keyboard with Bluetooth.

* Keyboard Maintainer: [jbanaszczyk](https://github.com/jbanaszczyk)
* Hardware Supported: Keychron K1 Pro (ANSI, RGB)
* Hardware Availability: [Keychron K1 Pro QMK/VIA Wireless Custom Mechanical Keyboard](https://www.keychron.com/products/keychron-k1-pro-qmk-via-wireless-custom-mechanical-keyboard)

Make example for this keyboard (after setting up your build environment):

    make jbanaszczyk/k1_pro/ansi/rgb:default

Flashing example for this keyboard:

    make jbanaszczyk/k1_pro/ansi/rgb:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in two ways:

* **Bootmagic reset**: Connect the USB cable, toggle the mode switch to "Off", hold down the *Esc* key and toggle the switch to "Cable".
* **Physical reset button**: Same as above, but hold the reset button underneath the space bar instead of *Esc*.

## Bluetooth

The mode switch selects the host: "Cable" for USB, "BT" for Bluetooth. See [Keychron Bluetooth](../common/bluetooth/readme.md) for pairing, the keycodes and the limitations.
