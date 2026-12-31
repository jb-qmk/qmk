#pragma once

#include QMK_KEYBOARD_H

// Called by the *_user() hooks in jbanaszczyk.c. The defaults do nothing, a keymap implements the ones it needs.

void keyboard_post_init_keymap(void);
bool pre_process_record_keymap(uint16_t keycode, keyrecord_t* record);
bool process_record_keymap(uint16_t keycode, keyrecord_t* record);
layer_state_t layer_state_set_keymap(layer_state_t state);
