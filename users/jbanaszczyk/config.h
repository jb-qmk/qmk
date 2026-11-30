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
