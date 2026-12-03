#pragma once

#define DYNAMIC_MACRO_NO_NESTING

// Human readable RGB mode names in console / debug output (core: rgb_matrix_get_mode_name)
#define RGB_MATRIX_MODE_NAME_ENABLE

// After this much time without any key activity: release keys, drop layers, switch Caps Lock off
#ifndef IDLE_RESET_TIMEOUT_MS
#    define IDLE_RESET_TIMEOUT_MS (5 * 60 * 1000)
#endif

// Power-on flash of the indicator LED
#ifndef POWER_ON_LED_DURATION_MS
#    define POWER_ON_LED_DURATION_MS 1500
#endif

// Mouse keys are used only to fine-tune the pointer position next to a trackball, so they are slow on purpose.
// A tap moves exactly 1 px. Holding repeats after 200 ms at 1 px per 16 ms (about 60 px/s) for the first second,
// then ramps up to 4 px per 16 ms (about 250 px/s) after two seconds.
#define MOUSEKEY_MOVE_DELTA 1
#define MOUSEKEY_DELAY 200
#define MOUSEKEY_INTERVAL 16
#define MOUSEKEY_MAX_SPEED 4
#define MOUSEKEY_TIME_TO_MAX 120

// Manual tests of the led_state_machine module on F1..F12, see led_states_manual_tests.h.
// #define LED_STATES_MANUAL_TESTS
