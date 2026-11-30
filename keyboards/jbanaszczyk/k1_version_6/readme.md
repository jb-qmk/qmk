# Keychron K1 Version 6

![Keychron K1 Version 6](https://cdn.shopify.com/s/files/1/0059/0630/1017/files/K1_Version_6_6.jpg)

A customizable low profile 87 keys TKL keyboard with Bluetooth.

* Keyboard Maintainer: [jbanaszczyk](https://github.com/jbanaszczyk)
* Hardware Supported: Keychron K1 Version 6 (ANSI, RGB)
* Hardware Availability: [Keychron K1 Version 6 QMK/VIA Wireless Custom Mechanical Keyboard](https://www.keychron.com/products/keychron-k1-qmk-wireless-mechanical-keyboard-version-6)

Make example for this keyboard (after setting up your build environment):

    make jbanaszczyk/k1_version_6/ansi/rgb:default

Flashing example for this keyboard:

    make jbanaszczyk/k1_version_6/ansi/rgb:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in two ways:

* **Bootmagic reset**: Toggle the mode switch to "Cable" and hold down the *Esc* key while connecting the USB cable.
* **Physical reset button**: Same as above, but hold the reset button underneath the space bar instead of *Esc*.

## Bluetooth

The mode switch selects the host: "Cable" for USB, "BT" for Bluetooth. See [Keychron Bluetooth](../common/bluetooth/readme.md) for pairing, the keycodes and the limitations.
