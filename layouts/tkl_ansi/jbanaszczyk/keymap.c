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

#include QMK_KEYBOARD_H
#include <stdint.h>
#include "quantum.h"
#include "keymap_extras/keymap_polish.h"

#ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    include "chat_mode.h"
#endif

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    include "help.h"
#endif

#ifdef COMMUNITY_MODULE_SECRETS_ENABLE
#    include "secrets.h"
#endif

enum layers {
    WIN_BASE,
    WIN_FN,
    WIN_PL
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = LAYOUT_tkl_ansi(
        KC_ESC,             KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,     KC_F12,    KC_PSCR,  DM_PLY1,  DM_PLY2,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,     KC_BSPC,   KC_INS,   KC_HOME,  KC_PGUP,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,    KC_BSLS,   KC_DEL,   KC_END,   KC_PGDN,
        CW_TOGG,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,              KC_ENT,
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,              KC_RSFT,             KC_UP,
        KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                                 MO(WIN_PL),KC_RGUI, MO(WIN_FN), KC_RCTL,   KC_LEFT,  KC_DOWN,  KC_RGHT),

    [WIN_FN] = LAYOUT_tkl_ansi(
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   DM_RSTP,    DM_REC1,  DM_REC2,
        _______,  BT_PRF1,  BT_PRF2,  BT_PRF3,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,    _______,  _______,
        RM_TOGG,  RM_NEXT,  RM_VALU,  RM_HUEU,  RM_SATU,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,    _______,  _______,
        _______,  RM_PREV,  RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
        _______,            _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,               KC_VOLU,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,   KC_MUTE,    KC_VOLD,  KC_MPLY),

    [WIN_PL] = LAYOUT_tkl_ansi(
        QK_BOOT,            HLP_KEY,  HLP_ST,   CHM_TOG,  XXXXXXX,  SEC_CLR,  SEC_3,    SEC_2,    SEC_1,    SEC_LCK,  XXXXXXX,  XXXXXXX,  XXXXXXX,   _______,    KC_PWR,   KC_SLEP,
        XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  _______,   EE_CLR,     XXXXXXX,  DB_TOGG,
        _______,  XXXXXXX,  XXXXXXX,  PL_EOGO,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  PL_OACU,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,   XXXXXXX,    XXXXXXX,  XXXXXXX,
        _______,  PL_AOGO,  PL_SACU,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  PL_LSTR,  MS_BTN2,  MS_BTN3,            _______,
        _______,            PL_ZDOT,  PL_ZACU,  PL_CACU,  XXXXXXX,  XXXXXXX,  PL_NACU,  XXXXXXX,  XXXXXXX,  MS_BTN1,  MS_BTN2,            MS_BTN3,             MS_UP,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,   MS_LEFT,  MS_DOWN,  MS_RGHT)
};
// clang-format on

// ---- WIN_PL layer key ---------------------------------------------------------------------------
// MO(WIN_PL) with a lock, used as a mouse-button mode next to a trackball.
// - A short press, or a press used together with any other key, is momentary.
// - A long press on its own locks WIN_PL.
// - While locked, only the mouse buttons and modifiers work. The layer key returns to WIN_BASE;
//   any other key returns to WIN_BASE too and is dropped.

#define PL_LOCK_TERM_MS 500

static uint32_t pl_pressed_at;
static bool     pl_momentary;   // the current press turned the layer on (it was not an unlock press)
static bool     pl_used;        // another key was pressed during the current press
static bool     pl_locked;      // WIN_PL was left on by a long press
static bool     pl_key_dropped; // the key that ended the lock is still down
static keypos_t pl_dropped_key;

static bool pl_is_locked(void) {
    // The layer may have been cleared behind our back, e.g. by an idle reset.
    if (pl_locked && !layer_state_is(WIN_PL)) {
        pl_locked = false;
    }
    return pl_locked;
}

static bool pl_works_while_locked(uint16_t keycode) {
    return IS_MOUSE_KEYCODE(keycode) || IS_MODIFIER_KEYCODE(keycode);
}

// Runs before the Community Modules, so a key dropped here reaches nothing at all.
bool pre_process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    if (keycode == MO(WIN_PL)) {
        return true;
    }

    if (!record->event.pressed) {
        if (pl_key_dropped && KEYEQ(record->event.key, pl_dropped_key)) {
            pl_key_dropped = false;
            return false;
        }
        return true;
    }

    pl_used = true;

    if (pl_is_locked() && !pl_works_while_locked(keycode)) {
        pl_locked = false;
        layer_off(WIN_PL);
        pl_key_dropped = true;
        pl_dropped_key = record->event.key;
        return false;
    }
    return true;
}

bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    if (keycode != MO(WIN_PL)) {
        return true;
    }

    if (record->event.pressed) {
        pl_momentary = !pl_is_locked();
        if (pl_momentary) {
            layer_on(WIN_PL);
            pl_pressed_at = timer_read32();
            pl_used       = false;
        } else {
            pl_locked = false;
            layer_off(WIN_PL);
        }
    } else if (pl_momentary) {
        if (pl_used || timer_elapsed32(pl_pressed_at) < PL_LOCK_TERM_MS) {
            layer_off(WIN_PL);
        } else {
            pl_locked = true;
        }
    }
    return false;
}

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    if defined(BLUETOOTH_ENABLE) && __has_include("keychron_bluetooth.h")
#        include "keychron_bluetooth.h"
#        define HELP_KEYCHRON_BLUETOOTH

static const char *help_get_bluetooth_state(void) {
    switch (keychron_bluetooth_get_state()) {
        case KEYCHRON_BT_RESET:        return "reset";
        case KEYCHRON_BT_INITIALIZED:  return "initialized";
        case KEYCHRON_BT_DISCONNECTED: return "disconnected";
        case KEYCHRON_BT_RECONNECTING: return "reconnecting";
        case KEYCHRON_BT_PAIRING:      return "pairing";
        case KEYCHRON_BT_CONNECTED:    return "connected";
        case KEYCHRON_BT_SUSPEND:      return "suspended";
        default:                       return "?";
    }
}
#    endif

void keyboard_post_init_help_user(void) {
    help_register_key("RightAlt: F1", "--help");
    help_register_key("RightAlt: F2", "Keyboard status");

    help_register_key("RightAlt: Pause", "Sleep");
    help_register_key("RightAlt: ScrLk", "Power down");
    help_register_key("RightAlt: Esc", "Keyboard bootloader");

#ifdef DYNAMIC_MACRO_ENABLE
    help_register_key("ScrLk, Pause", "Macros: play");
    help_register_key("Fn: ScrLk, Pause", "Macros: record");
    help_register_key("Fn: PrtSc", "Macros: stop");
#endif

    help_register_ulong("Uptime", "%lu s", help_get_uptime);
    help_register_ulong("Debug flags", "0x%02lX", help_get_debug_mask);
    help_register_ulong("Keymap config", "0x%04lX", help_get_keymap_config);

    help_register_long("Active layer", NULL, help_get_active_layer);
    help_register_ulong("Layer mask", "0x%08lx", help_get_layer_mask);

    help_register_key("Fn: Up, Down", "Volume");
    help_register_key("Fn: Left, Right", "Mute, Play");

    help_register_key("RightAlt: PgUp", "Toggle debug mode");
    help_register_key("RightAlt: Insert",  "Clear EEPROM");

    help_register_string("Firmware", help_get_firmware_version);
    help_register_string("Build date", help_get_build_date);
    help_register_string("Keyboard", help_get_keyboard_name);
    help_register_string("Keymap", help_get_keymap_name);

#ifdef OS_DETECTION_ENABLE
    help_register_string("Host OS", help_get_host_os);
#endif

    help_register_string("USB state", help_get_usb_state);
    help_register_string("USB protocol", help_get_usb_protocol);
#ifdef HELP_KEYCHRON_BLUETOOTH
    help_register_key("Fn: 1, 2, 3", "Bluetooth host: tap connects, hold pairs");
    help_register_string("Bluetooth", help_get_bluetooth_state);
#endif
#ifdef BATTERY_ENABLE
    help_register_long("Battery", "%ld %%", help_get_battery_percent);
#endif

#ifdef COMMUNITY_MODULE_CHAT_MODE_ENABLE
    help_register_key("RightAlt: F3", "Toggle Chat Mode");
    help_register_bool("Chat Mode enabled", chat_mode_is_enabled);
#endif

#ifdef RGB_MATRIX_ENABLE
    help_register_key("Fn: TAB", "RGB Toggle");
    help_register_key("Dip switch", "RGB Toggle");
    help_register_key("Fn: Q, A", "RGB animations");
    help_register_key("Fn: W, S", "RGB brightness");
    help_register_key("Fn: E, D", "RGB hue");
    help_register_key("Fn: R, F", "RGB saturation");
    help_register_key("Fn: T, G", "RGB speed");
#    ifdef RGB_MATRIX_MODE_NAME_ENABLE
    help_register_string("RGB animation", help_get_rgb_mode_name);
#    endif
    help_register_bool("RGB active", help_get_rgb_active);
    help_register_bool("RGB suspend", help_get_rgb_suspended);
    help_register_long("RGB hue", NULL, help_get_rgb_hue);
    help_register_long("RGB saturation", NULL, help_get_rgb_saturation);
    help_register_long("RGB speed", NULL, help_get_rgb_speed);
#endif

#ifdef DEBUG_MATRIX_SCAN_RATE
    help_register_ulong("Matrix scan rate", "%lu Hz", help_get_matrix_scan_rate);
#endif

#ifdef NKRO_ENABLE
    help_register_bool("NKRO active", help_get_nkro_active);
#endif

#ifdef DYNAMIC_TAPPING_TERM_ENABLE
    help_register_long("Tapping term", "%ld ms", help_get_tapping_term);
#endif
#ifdef SWAP_HANDS_ENABLE
    help_register_bool("Swap hands", help_get_swap_hands);
#endif

    help_register_key("RightAlt: long press", "Lock mouse layer, any other key unlocks");
    help_register_key("RightAlt: . ; '", "Mouse click: left, right, middle");
    help_register_key("RightAlt: arrows", "Mouse movement, slow");
}
#endif
