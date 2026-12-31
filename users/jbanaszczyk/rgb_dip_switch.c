// The Windows/Mac switch of the Keychron keyboards has no job in this keymap, so it turns the RGB off.

#include QMK_KEYBOARD_H

#if defined(DIP_SWITCH_ENABLE) && defined(RGB_MATRIX_ENABLE)

#    define WINDOWS_MAC_SWITCH_INDEX 0

bool dip_switch_update_user(uint8_t index, bool active) {
    if (index != WINDOWS_MAC_SWITCH_INDEX)
        return true;

    if (active)
        rgb_matrix_disable_noeeprom();
    else
        rgb_matrix_reload_from_eeprom();
    return true;
}

#endif
