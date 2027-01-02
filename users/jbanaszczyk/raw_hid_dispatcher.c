// The modules share one Raw HID interface. Each one takes only the reports that start with its protocol identifier.

#include QMK_KEYBOARD_H
#include "print.h"
#include "secrets.h"
#include "statistics_raw_hid.h"

#if defined(CONSOLE_ENABLE) && defined(RAW_HID_DISPATCHER_DEBUG)
#    define debug_log(format, ...) dprintf("raw_hid_dispatcher: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("raw_hid_dispatcher: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

void raw_hid_receive(uint8_t* data, uint8_t length) {
    if (!secrets_raw_hid_receive(data, length) && !ac_statistics_raw_hid_receive(data, length))
        debug_warning("report of %u bytes taken by no module", length);
}
