#pragma once

#include <stdbool.h>

void keyboard_post_init_keymap(void);

void set_mouse_layer_locked(bool locked);

bool is_mouse_layer_locked(void);

void set_left_button_latched(bool latched);

bool is_left_button_latched(void);
