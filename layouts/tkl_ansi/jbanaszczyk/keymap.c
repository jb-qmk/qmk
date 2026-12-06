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
#include "print.h"
#include "keymap_states.h"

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
    WIN_PL,
    WIN_FN
};

enum mouse_layer_keycodes {
    PL_LAYER = SAFE_RANGE,
    PL_MOUSE_LEFT,
    PL_DRAG_OR_SHIFT,
    PL_DRAG_OR_ENTER,
    PL_LAST_KEYCODE = PL_DRAG_OR_ENTER
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = LAYOUT_tkl_ansi(
        KC_ESC,                           KC_F1,           KC_F2,           KC_F3,           KC_F4,           KC_F5,           KC_F6,           KC_F7,           KC_F8,           KC_F9,           KC_F10,          KC_F11,          KC_F12,          KC_PSCR,         DM_PLY1,         DM_PLY2,
        KC_GRV,          KC_1,            KC_2,            KC_3,            KC_4,            KC_5,            KC_6,            KC_7,            KC_8,            KC_9,            KC_0,            KC_MINS,         KC_EQL,          KC_BSPC,         KC_INS,          KC_HOME,         KC_PGUP,
        KC_TAB,          KC_Q,            KC_W,            KC_E,            KC_R,            KC_T,            KC_Y,            KC_U,            KC_I,            KC_O,            KC_P,            KC_LBRC,         KC_RBRC,         KC_BSLS,         KC_DEL,          KC_END,          KC_PGDN,
        CW_TOGG,         KC_A,            KC_S,            KC_D,            KC_F,            KC_G,            KC_H,            KC_J,            KC_K,            KC_L,            KC_SCLN,         KC_QUOT,                          KC_ENT,
        KC_LSFT,                          KC_Z,            KC_X,            KC_C,            KC_V,            KC_B,            KC_N,            KC_M,            KC_COMM,         KC_DOT,          KC_SLSH,                          KC_RSFT,                          KC_UP,
        KC_LCTL,         KC_LWIN,         KC_LALT,                                                            KC_SPC,                                                             PL_LAYER,        KC_RGUI,         MO(WIN_FN),      KC_RCTL,         KC_LEFT,         KC_DOWN,         KC_RGHT),
                                                                                                                                                         
    [WIN_PL] = LAYOUT_tkl_ansi(
        QK_BOOT,                          HLP_KEY,         HLP_ST,          CHM_TOG,         _______,         SEC_CLR,         SEC_3,           SEC_2,           SEC_1,           SEC_LCK,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         KC_PWR,          KC_SLEP,
        _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         _______,         EE_CLR,          _______,         DB_TOGG,
        _______,         _______,         _______,         PL_EOGO,         _______,         _______,         _______,         _______,         _______,         PL_OACU,         _______,         _______,         _______,         _______,         _______,         _______,         _______,
        XXXXXXX,         PL_AOGO,         PL_SACU,         _______,         _______,         _______,         _______,         _______,         _______,         PL_LSTR,         MS_BTN2,         MS_BTN3,                          PL_DRAG_OR_ENTER,
        _______,                          PL_ZDOT,         PL_ZACU,         PL_CACU,         _______,         _______,         PL_NACU,         _______,         _______,         PL_MOUSE_LEFT,   MS_BTN2,                          PL_DRAG_OR_SHIFT,                 MS_UP,
        _______,         _______,         _______,                                                            _______,                                                            _______,         _______,         _______,         _______,         MS_LEFT,         MS_DOWN,         MS_RGHT),
    
    [WIN_FN] = LAYOUT_tkl_ansi(
        XXXXXXX,                          XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         DM_RSTP,         DM_REC1,         DM_REC2,
        XXXXXXX,         BT_PRF1,         BT_PRF2,         BT_PRF3,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,
        RM_TOGG,         RM_NEXT,         RM_VALU,         RM_HUEU,         RM_SATU,         RM_SPDU,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,
        XXXXXXX,         RM_PREV,         RM_VALD,         RM_HUED,         RM_SATD,         RM_SPDD,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,                          XXXXXXX,
        XXXXXXX,                          XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,                          XXXXXXX,                          KC_VOLU,
        XXXXXXX,         XXXXXXX,         XXXXXXX,                                                            XXXXXXX,                                                            XXXXXXX,         XXXXXXX,         XXXXXXX,         XXXXXXX,         KC_MUTE,         KC_VOLD,         KC_MPLY)

};
// clang-format on

// ---- WIN_PL layer ---------------------------------------------------------------------------------
// PL_LAYER is the RightAlt key. WIN_PL gives Polish letters and, next to a trackball, mouse buttons.
// - Held with another key: the layer lasts as long as the key is held.
// - Held at least POLISH_LAYER_LOCK_HOLD_MS with no other key: the layer stays on after release (locked).
// - Locked: PL_LAYER unlocks. Mouse keys, modifiers and the keys of this file keep the lock; any other key
//   works once as a WIN_PL key and then unlocks, so the key itself is never lost.
// - The left mouse button is held by PL_MOUSE_LEFT or by the drag lock latch, whichever is down.
// - PL_DRAG_OR_* toggle the latch when locked and act as their ordinary key otherwise.
// - Leaving the layer in any way, idle reset included, drops the lock and the latch.
// - Keys listed in keycode_needs_mouse_layer_key_held() work only while PL_LAYER is held. Pressed from a locked
//   layer they unlock it and do nothing else.

#ifndef POLISH_LAYER_LOCK_HOLD_MS
#    define MOUSE_LAYER_LOCK_HOLD_MS 500
#endif

#define POLISH_LEFT_BUTTON_KEYCODE MS_BTN1

typedef struct {
    uint16_t keycode;
    uint16_t keycode_when_not_locked;
    bool keycode_when_not_locked_is_down;
} drag_lock_key_t;

static drag_lock_key_t drag_lock_keys[] = {
    {PL_DRAG_OR_SHIFT, KC_RSFT, false},
    {PL_DRAG_OR_ENTER, KC_ENT, false},
};

static uint32_t mouse_layer_pressed_at;
static bool mouse_layer_key_down;
static bool mouse_layer_used;

static bool left_button_key_down;
static bool left_button_registered;

static bool is_polish_layer_keycode(uint16_t keycode) {
    return keycode >= PL_LAYER && keycode <= PL_LAST_KEYCODE;
}

static bool keycode_keeps_mouse_layer_locked(uint16_t keycode) {
    return IS_MOUSE_KEYCODE(keycode) || IS_MODIFIER_KEYCODE(keycode) || is_polish_layer_keycode(keycode);
}

// Keys that must not fire from a locked layer, where nothing says the user is aiming at them.
static bool keycode_needs_mouse_layer_key_held(uint16_t keycode) {
    switch (keycode) {
        case QK_BOOT:
        case EE_CLR:
        case DB_TOGG:
        case KC_PWR:
        case KC_SLEP:
        case HLP_KEY:
        case HLP_ST:
        case CHM_TOG:
        case SEC_CLR:
        case SEC_1:
        case SEC_2:
        case SEC_3:
        case SEC_LCK:
            return true;
        default:
            return false;
    }
}

static drag_lock_key_t *find_drag_lock_key(uint16_t keycode) {
    for (uint8_t index = 0; index < ARRAY_SIZE(drag_lock_keys); index++) {
        if (drag_lock_keys[index].keycode == keycode) {
            return &drag_lock_keys[index];
        }
    }
    return NULL;
}

static void apply_left_button_state(void) {
    const bool should_be_down = is_left_button_latched() || left_button_key_down;
    if (should_be_down == left_button_registered) {
        return;
    }

    left_button_registered = should_be_down;
    if (should_be_down) {
        register_code(POLISH_LEFT_BUTTON_KEYCODE);
    } else {
        unregister_code(POLISH_LEFT_BUTTON_KEYCODE);
    }
    dprintf("mouse layer: left button %s (latched=%d, key down=%d)\n", should_be_down ? "down" : "up",
            is_left_button_latched(), left_button_key_down);
}

static void process_drag_lock_key(uint16_t keycode, bool pressed) {
    drag_lock_key_t *key = find_drag_lock_key(keycode);
    if (key == NULL) {
        return;
    }

    if (pressed) {
        if (is_mouse_layer_locked()) {
            set_left_button_latched(!is_left_button_latched());
            apply_left_button_state();
        } else {
            key->keycode_when_not_locked_is_down = true;
            register_code(key->keycode_when_not_locked);
            dprintf("mouse layer: drag key acts as 0x%04X while not locked\n", key->keycode_when_not_locked);
        }
    } else if (key->keycode_when_not_locked_is_down) {
        key->keycode_when_not_locked_is_down = false;
        unregister_code(key->keycode_when_not_locked);
    }
}

static void process_mouse_layer_key(bool pressed) {
    if (pressed) {
        if (is_mouse_layer_locked()) {
            dprintf("mouse layer: layer key pressed while locked, unlocking\n");
            layer_off(WIN_PL);
        } else {
            mouse_layer_key_down = true;
            mouse_layer_used = false;
            mouse_layer_pressed_at = timer_read32();
            layer_on(WIN_PL);
            dprintf("mouse layer: on while the layer key is held\n");
        }
        return;
    }

    if (!mouse_layer_key_down) {
        return;
    }
    mouse_layer_key_down = false;

    const uint32_t held_ms = timer_elapsed32(mouse_layer_pressed_at);
    if (mouse_layer_used || held_ms < MOUSE_LAYER_LOCK_HOLD_MS) {
        dprintf("mouse layer: off, other key used=%d\n", mouse_layer_used);
        layer_off(WIN_PL);
    } else {
        set_mouse_layer_locked(true);
    }
}

bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;

    switch (keycode) {
        case PL_LAYER:
            process_mouse_layer_key(pressed);
            return false;
        case PL_MOUSE_LEFT:
            left_button_key_down = pressed;
            apply_left_button_state();
            return false;
        case PL_DRAG_OR_SHIFT:
        case PL_DRAG_OR_ENTER:
            process_drag_lock_key(keycode, pressed);
            return false;
        default:
            return true;
    }
}

// A dropped press never reaches process_record, so neither the Community Modules nor the core see it.
bool pre_process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || mouse_layer_key_down || !layer_state_is(WIN_PL) || !
        keycode_needs_mouse_layer_key_held(keycode)) {
        return true;
    }

    dprintf("mouse layer: key 0x%04X needs the layer key held, unlocking and dropping it\n", keycode);
    layer_off(WIN_PL);
    return false;
}

// Runs after the key was handled, so the first key after the lock still works once as a WIN_PL key.
void post_process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || keycode == PL_LAYER) {
        return;
    }

    mouse_layer_used = true;
    if (is_mouse_layer_locked() && !keycode_keeps_mouse_layer_locked(keycode)) {
        dprintf("mouse layer: key 0x%04X used once, unlocking\n", keycode);
        layer_off(WIN_PL);
    }
}

layer_state_t layer_state_set_keymap(layer_state_t state) {
    if (!layer_state_cmp(state, WIN_PL)) {
        if (is_mouse_layer_locked() || mouse_layer_key_down || is_left_button_latched()) {
            dprintf("mouse layer: left, dropped lock=%d, layer key down=%d, drag latch=%d\n", is_mouse_layer_locked(),
                    mouse_layer_key_down, is_left_button_latched());
        }
        set_mouse_layer_locked(false);
        set_left_button_latched(false);
        mouse_layer_key_down = false;
        apply_left_button_state();
    }
    return state;
}

#ifdef COMMUNITY_MODULE_HELP_ENABLE
#    if defined(BLUETOOTH_ENABLE) && __has_include("keychron_bluetooth.h")
#        include "keychron_bluetooth.h"
#        define HELP_KEYCHRON_BLUETOOTH

static const char *help_get_bluetooth_state(void) {
    switch (keychron_bluetooth_get_state()) {
        case KEYCHRON_BT_RESET: return "reset";
        case KEYCHRON_BT_INITIALIZED: return "initialized";
        case KEYCHRON_BT_DISCONNECTED: return "disconnected";
        case KEYCHRON_BT_RECONNECTING: return "reconnecting";
        case KEYCHRON_BT_PAIRING: return "pairing";
        case KEYCHRON_BT_CONNECTED: return "connected";
        case KEYCHRON_BT_SUSPEND: return "suspended";
        default: return "?";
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
    help_register_key("RightAlt: Insert", "Clear EEPROM");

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

    help_register_key("RightAlt: long press", "Lock mouse layer, first typed key unlocks");
    help_register_key("Mouse layer: RightShift, Enter", "Toggle drag lock");
    help_register_key("RightAlt: . ; / '", "Mouse click: left, right, right, middle");
    help_register_key("RightAlt: arrows", "Mouse movement, slow");
}
#endif
