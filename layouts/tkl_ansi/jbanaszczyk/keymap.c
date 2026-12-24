/* Copyright 2024 ~ 2025 @ Keychron (https://www.keychron.com)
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

#include "keymap.h"
#include "keymap_extras/keymap_polish.h"

#ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    include "chat_mode.h"
#endif

#ifdef COMMUNITY_MODULE_PL_TILDE_ENABLE
#    include "pl_tilde.h"
#endif

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    include "help.h"
#endif

#ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
#    include "autocorrect.h"

bool ac_is_transparent_keycode(uint16_t keycode) {
    return keycode == RA_LAYER;
}
#endif

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [LAYER_BASE] = LAYOUT_tkl_ansi(
        KC_ESC,                   KC_F1,       KC_F2,       KC_F3,       KC_F4,       KC_F5,       KC_F6,       KC_F7,       KC_F8,       KC_F9,       KC_F10,      KC_F11,      KC_F12,      KC_PSCR,     DM_PLY1,     DM_PLY2,
        KC_GRV,      KC_1,        KC_2,        KC_3,        KC_4,        KC_5,        KC_6,        KC_7,        KC_8,        KC_9,        KC_0,        KC_MINS,     KC_EQL,      KC_BSPC,     KC_INS,      KC_HOME,     KC_PGUP,
        KC_TAB,      KC_Q,        KC_W,        KC_E,        KC_R,        KC_T,        KC_Y,        KC_U,        KC_I,        KC_O,        KC_P,        KC_LBRC,     KC_RBRC,     KC_BSLS,     KC_DEL,      KC_END,      KC_PGDN,
        CW_TOGG,     KC_A,        KC_S,        KC_D,        KC_F,        KC_G,        KC_H,        KC_J,        KC_K,        KC_L,        KC_SCLN,     KC_QUOT,                  KC_ENT,
        KC_LSFT,                  KC_Z,        KC_X,        KC_C,        KC_V,        KC_B,        KC_N,        KC_M,        KC_COMM,     KC_DOT,      KC_SLSH,                  KC_RSFT,                  KC_UP,
        KC_LCTL,     KC_LWIN,     KC_LALT,                                            KC_SPC,                                             RA_LAYER,    KC_RGUI,     MO(LAYER_FN),KC_RCTL,     KC_LEFT,     KC_DOWN,     KC_RGHT),

    [LAYER_RALT] = LAYOUT_tkl_ansi(
        QK_BOOT,                  HLP_KEY,     HLP_ST,      _______,     _______,     SEC_CLR,     SEC_3,       SEC_2,       SEC_1,       SEC_LCK,     XXXXXXX,     XXXXXXX,     KT_TOGG,     XXXXXXX,     KC_PWR,      KC_SLEP,
        _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     EE_CLR,      _______,     DB_TOGG,
        _______,     _______,     _______,     PL_EOGO,     _______,     _______,     _______,     _______,     _______,     PL_OACU,     _______,     _______,     _______,     _______,     _______,     _______,     _______,
        _______,     PL_AOGO,     PL_SACU,     _______,     _______,     _______,     _______,     _______,     _______,     PL_LSTR,     MS_BTN2,     MS_BTN3,                  _______,
        _______,                  PL_ZDOT,     PL_ZACU,     PL_CACU,     _______,     _______,     PL_NACU,     _______,     _______,     RA_BTN1,     MS_BTN2,                  _______,                  MS_UP,
        _______,     _______,     _______,                                            _______,                                            _______,     _______,     _______,     _______,     MS_LEFT,     MS_DOWN,     MS_RGHT),

    [LAYER_RALT_LOCKED] = LAYOUT_tkl_ansi(
        _______,                  _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,
        _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,
        _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,
        _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,                  RA_DRAG_ENT,
        _______,                  _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,     _______,                  RA_DRAG_RSFT,             _______,
        _______,     _______,     _______,                                            _______,                                            _______,     _______,     _______,     _______,     _______,     _______,     _______),

    [LAYER_FN] = LAYOUT_tkl_ansi(
        XXXXXXX,                  XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     DM_RSTP,     DM_REC1,     DM_REC2,
        PLT_TOG,     BT_PRF1,     BT_PRF2,     BT_PRF3,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,
        RM_TOGG,     RM_NEXT,     RM_HUEU,     RM_SATU,     RM_VALU,     RM_SPDU,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,
        XXXXXXX,     RM_PREV,     RM_HUED,     RM_SATD,     RM_VALD,     RM_SPDD,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,                  CHM_TOG,
        XXXXXXX,                  XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,                  XXXXXXX,                  KC_VOLU,
        XXXXXXX,     XXXXXXX,     XXXXXXX,                                            ACX_TOG,                                            XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     KC_MUTE,     KC_VOLD,     KC_MPLY)

};
// clang-format on

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    if defined(BLUETOOTH_ENABLE) && __has_include("keychron_bluetooth.h")
#        include "keychron_bluetooth.h"
#        define HELP_KEYCHRON_BLUETOOTH

static const char* help_get_bluetooth_state(void) {
    switch (keychron_bluetooth_get_state()) {
        case KEYCHRON_BT_RESET:
            return "reset";
        case KEYCHRON_BT_INITIALIZED:
            return "initialized";
        case KEYCHRON_BT_DISCONNECTED:
            return "disconnected";
        case KEYCHRON_BT_RECONNECTING:
            return "reconnecting";
        case KEYCHRON_BT_PAIRING:
            return "pairing";
        case KEYCHRON_BT_CONNECTED:
            return "connected";
        case KEYCHRON_BT_SUSPEND:
            return "suspended";
        default:
            return "?";
    }
}
#    endif

void keyboard_post_init_help_user(void) {
    help_register_key("RightAlt: F1", "--help");
    help_register_key("RightAlt: F2", "Keyboard status");

    help_register_key("RightAlt: Pause", "Sleep");
    help_register_key("RightAlt: ScrLk", "Power down");
    help_register_key("RightAlt: Esc", "Keyboard bootloader");

#    ifdef DYNAMIC_MACRO_ENABLE
    help_register_key("ScrLk, Pause", "Macros: play");
    help_register_key("Fn: ScrLk, Pause", "Macros: record");
    help_register_key("Fn: PrtSc", "Macros: stop");
#    endif

    help_register_ulong("Uptime", "%lu s", help_get_uptime);
    // help_register_ulong("Debug flags", "0x%02lX", help_get_debug_mask);
    // help_register_ulong("Keymap config", "0x%04lX", help_get_keymap_config);

    help_register_ulong("Free core memory", "%lu", help_get_free_core_memory);

    // help_register_long("Active layer", NULL, help_get_active_layer);
    // help_register_ulong("Layer mask", "0x%08lx", help_get_layer_mask);

    help_register_key("Fn: Up, Down", "Volume");
    help_register_key("Fn: Left, Right", "Mute, Play");

    help_register_key("RightAlt: PgUp", "Toggle debug mode");
    help_register_key("RightAlt: F12", "Toggle key timing log");
    help_register_bool("Key timing log", key_timing_is_on);
    help_register_key("RightAlt: Insert", "Clear EEPROM");

    // help_register_string("Firmware", help_get_firmware_version);
    // help_register_string("Build date", help_get_build_date);
    help_register_string("Keyboard", help_get_keyboard_name);
    help_register_string("Keymap", help_get_keymap_name);

#    ifdef OS_DETECTION_ENABLE
    help_register_string("Host OS", help_get_host_os);
#    endif

    help_register_string("USB state", help_get_usb_state);
    help_register_string("USB protocol", help_get_usb_protocol);
#    ifdef HELP_KEYCHRON_BLUETOOTH
    help_register_key("Fn: 1, 2, 3", "Bluetooth host: tap connects, hold pairs");
    help_register_string("Bluetooth", help_get_bluetooth_state);
#    endif
#    ifdef BATTERY_ENABLE
    help_register_long("Battery", "%ld %%", help_get_battery_percent);
#    endif

#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
    help_register_key("Fn: Space", "Toggle Autocorrect");
    help_register_bool("Autocorrect enabled", ac_is_enabled);
#    endif

#    ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
    help_register_key("Fn: Enter", "Toggle Chat Mode");
    help_register_bool("Chat Mode enabled", chat_mode_is_enabled);
#    endif

#    ifdef COMMUNITY_MODULE_PL_TILDE_ENABLE
    help_register_key("Fn: `", "Toggle PL Tilde ~");
    help_register_bool("PL Tilde ~ enabled", pl_tilde_is_enabled);
#    endif

#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
    help_register_bool("Autocorrect enabled", ac_is_enabled);
#    endif

#    ifdef RGB_MATRIX_ENABLE
    help_register_key("Fn: TAB", "RGB Toggle");
    help_register_key("Dip switch", "RGB Toggle");
    help_register_key("Fn: Q, A", "RGB animations");
    help_register_key("Fn: W, S", "RGB hue / FX effect");
    help_register_key("Fn: E, D", "RGB saturation");
    help_register_key("Fn: R, F", "RGB brightness");
    help_register_key("Fn: T, G", "RGB speed");
    help_register_bool("RGB active", help_get_rgb_active);
    help_register_bool("RGB suspend", help_get_rgb_suspended);
#        ifdef RGB_MATRIX_MODE_NAME_ENABLE
    help_register_string("RGB animation", help_get_rgb_mode_name);
#        endif
    help_register_long("RGB hue", NULL, help_get_rgb_hue);
    // help_register_long("RGB saturation", NULL, help_get_rgb_saturation);
    // help_register_long("RGB speed", NULL, help_get_rgb_speed);
#    endif

#    ifdef DEBUG_MATRIX_SCAN_RATE
    help_register_ulong("Matrix scan rate", "%lu Hz", help_get_matrix_scan_rate);
#    endif

    // #ifdef NKRO_ENABLE
    //     help_register_bool("NKRO active", help_get_nkro_active);
    // #endif

#    ifdef DYNAMIC_TAPPING_TERM_ENABLE
    help_register_long("Tapping term", "%ld ms", help_get_tapping_term);
#    endif
#    ifdef SWAP_HANDS_ENABLE
    help_register_bool("Swap hands", help_get_swap_hands);
#    endif

    help_register_key("RightAlt: long press", "Lock mouse layer, first typed key unlocks");
    help_register_key("Mouse layer: RightShift, Enter", "Toggle drag lock");
    help_register_key("RightAlt: . ; / '", "Mouse click: left, right, right, middle");
    help_register_key("RightAlt: arrows", "Mouse movement, slow");
}
#endif
