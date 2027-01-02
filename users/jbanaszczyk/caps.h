#pragma once

// Needs CONSOLE_ENABLE
// #define CAPS_DEBUG

#include QMK_KEYBOARD_H

// Caps Word off and Caps Lock released.
void caps_reset(void);

// Call from housekeeping_task_user().
void caps_task(void);

bool process_record_caps(uint16_t keycode, keyrecord_t* record);
