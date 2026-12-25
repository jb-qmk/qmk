#pragma once

#include QMK_KEYBOARD_H

// Fixed, from the end of the user range: keymaps keep counting their own keycodes from SAFE_RANGE.
#define KT_TOGG QK_USER_MAX

bool key_timing_is_on(void);
