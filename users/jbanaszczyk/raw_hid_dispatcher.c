// The modules share one Raw HID interface. Each one takes only the reports that start with its protocol identifier.

#include QMK_KEYBOARD_H
#include "secrets.h"
#include "statistics_raw_hid.h"

void raw_hid_receive(uint8_t* data, uint8_t length) {
    if (!secrets_raw_hid_receive(data, length))
        ac_statistics_raw_hid_receive(data, length);
}
