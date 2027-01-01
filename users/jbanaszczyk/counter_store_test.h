#pragma once

#include QMK_KEYBOARD_H

// From the end of the user range: the keymap counts its own keycodes from SAFE_RANGE.
#define COUNTER_STORE_TEST QK_USER_MAX

bool process_record_counter_store_test(uint16_t keycode, keyrecord_t* record);
