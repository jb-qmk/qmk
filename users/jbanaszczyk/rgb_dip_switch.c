// The Windows/Mac switch of the Keychron keyboards has no job in this keymap, so it turns the RGB off.

#include QMK_KEYBOARD_H
#include "print.h"

#if defined(CONSOLE_ENABLE) && defined(RGB_DIP_SWITCH_DEBUG)
#    define debug_log(format, ...) dprintf("rgb_dip_switch: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("rgb_dip_switch: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

#if defined(DIP_SWITCH_ENABLE) && defined(RGB_MATRIX_ENABLE)

#    define WINDOWS_MAC_SWITCH_INDEX 0

bool dip_switch_update_user(uint8_t index, bool active) {
    if (index != WINDOWS_MAC_SWITCH_INDEX)
        return true;

    debug_log("RGB %s", active ? "off" : "restored");
    if (active)
        rgb_matrix_disable_noeeprom();
    else
        rgb_matrix_reload_from_eeprom();
    return true;
}

#endif
