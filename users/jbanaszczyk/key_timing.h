#pragma once

#include QMK_KEYBOARD_H

// Fixed, from the end of the user range: keymaps keep counting their own keycodes from SAFE_RANGE.
#define KT_TOGG QK_USER_MAX

void key_timing_init(void);
void key_timing_pre_process_record(uint16_t keycode, const keyrecord_t* record);
bool key_timing_is_on(void);
