#pragma once

// Needs CONSOLE_ENABLE
// #define RALT_LAYER_DEBUG

#include QMK_KEYBOARD_H

enum layers {
    LAYER_BASE,
    LAYER_RALT,
    LAYER_RALT_LOCKED,
    LAYER_FN,
};

// Keys of the RightAlt layer, see ralt_layer.c
enum ralt_layer_keycodes {
    RA_LAYER = SAFE_RANGE, // on the RightAlt position: holds or locks LAYER_RALT
    RA_BTN1,               // left mouse button, combined with the drag latch
    RA_DRAG_RSFT,          // toggles the drag latch, on the RightShift position of LAYER_RALT_LOCKED
    RA_DRAG_ENT,           // toggles the drag latch, on the Enter position of LAYER_RALT_LOCKED
};
