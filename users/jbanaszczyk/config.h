#pragma once

#define DYNAMIC_MACRO_NO_NESTING

// Need CONSOLE_ENABLE. CAPS_DEBUG, RALT_LAYER_DEBUG and TRANSIENT_STATE_DEBUG are in the headers of their features.
#define STARTUP_DEBUG
// #define DIGRAPHS_DEBUG
// #define DROPSHIFT_CUSTOM_DEBUG
// #define RAW_HID_DISPATCHER_DEBUG
// #define RGB_DIP_SWITCH_DEBUG

// The same switches are in config.h of each module. Here they can be used without touching the submodules.
// #define AC_DEBUG
// #define CHAT_MODE_DEBUG
// #define HELP_DEBUG
// #define LED_STATES_DEBUG
// #define MACRO_FEEDBACK_DEBUG
// #define PL_TILDE_DEBUG
// #define RGB_STATES_DEBUG
// #define SECRETS_DEBUG

// Human readable RGB mode names in console / debug output (core: rgb_matrix_get_mode_name)
#define RGB_MATRIX_MODE_NAME_ENABLE

// After this much time without any key activity: release keys, drop layers
#ifndef IDLE_RESET_TIMEOUT_MS
#    define IDLE_RESET_TIMEOUT_MS (5 * 60 * 1000)
#endif

// A key held this long is assumed to be repeating on the host. Hosts are set to the shortest repeat delay, about 250 ms.
#define AUTOREPEAT_SUSPECTED_AFTER_MS 200

// Mouse keys are used only to fine-tune the pointer position next to a trackball, so they are slow on purpose.
// A tap moves exactly 1 px. Holding repeats after 200 ms at 1 px per 16 ms (about 60 px/s) for the first second,
// then ramps up to 4 px per 16 ms (about 250 px/s) after two seconds.
#define MOUSEKEY_MOVE_DELTA 1
#define MOUSEKEY_DELAY 200
#define MOUSEKEY_INTERVAL 16
#define MOUSEKEY_MAX_SPEED 4
#define MOUSEKEY_TIME_TO_MAX 120

#ifndef CAPS_WORD_TOGGLE_KEY
#    define CAPS_WORD_TOGGLE_KEY
#endif

#ifndef CAPS_WORD_INVERT_ON_SHIFT
#    define CAPS_WORD_INVERT_ON_SHIFT
#endif

#define CAPS_WORD_IDLE_TIMEOUT 0

#ifdef RGB_MATRIX_ENABLE

#    define RGB_MATRIX_KEYPRESSES

// #define PALETTEFX_GRADIENT_ENABLE
#    define PALETTEFX_FLOW_ENABLE
#    define PALETTEFX_RIPPLE_ENABLE
// #define PALETTEFX_SPARKLE_ENABLE
// #define PALETTEFX_VORTEX_ENABLE
#    define PALETTEFX_REACTIVE_ENABLE
// #define PALETTEFX_ENABLE_ALL_EFFECTS

// #define PALETTEFX_AFTERBURN_ENABLE
// #define PALETTEFX_AMBER_ENABLE
#    define PALETTEFX_BADWOLF_ENABLE
// #define PALETTEFX_CARNIVAL_ENABLE
// #define PALETTEFX_CLASSIC_ENABLE
// #define PALETTEFX_DRACULA_ENABLE
// #define PALETTEFX_GROOVY_ENABLE
#    define PALETTEFX_NOTPINK_ENABLE
#    define PALETTEFX_PHOSPHOR_ENABLE
#    define PALETTEFX_POLARIZED_ENABLE
// #define PALETTEFX_ROSEGOLD_ENABLE
// #define PALETTEFX_SPORT_ENABLE
#    define PALETTEFX_SYNTHWAVE_ENABLE
#    define PALETTEFX_THERMAL_ENABLE
// #define PALETTEFX_VIRIDIS_ENABLE
#    define PALETTEFX_WATERMELON_ENABLE
// #define PALETTEFX_ENABLE_ALL_PALETTES

#endif // RGB_MATRIX_ENABLE

#define LUMINO_NO_EEPROM

#define RGB_STATES_NO_CIE

#define COMBO_SHOULD_TRIGGER
#define COMBO_TERM 120
