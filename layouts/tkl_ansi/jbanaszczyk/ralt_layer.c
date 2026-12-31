// RightAlt layer: Polish letters plus mouse buttons for use next to a trackball. See README.md in this folder.

#include "keymap.h"
#include "led_state_machine.h"
#include "rgb_state_machine.h"
#include "palettes/cerakey_palettes.h"

#ifndef RALT_LAYER_LOCK_MS
#    define RALT_LAYER_LOCK_MS 600
#endif

#define RALT_LAYER_LED_STATES_INDEX 0

static uint32_t layer_key_pressed_at;
static bool layer_key_down;
static bool layer_key_used; // another key was pressed while the layer key was held
static bool locked;

static bool btn1_down;
static bool drag_latched;
static bool button_registered;

static led_states_token_t led_token = LED_STATES_TOKEN_NONE;

RGB_STATES_KEYCODES(ralt_mode_keys, RA_DRAG_ENT, RA_DRAG_RSFT, MS_BTN2, MS_BTN3, MS_DOWN, MS_LEFT, MS_RGHT, MS_UP,
                    RA_BTN1);
CERAKEY_GREEN_BLUE(ralt_mode_color, 4000);
static rgb_states_token_t rgb_token;

// ---- Feedback ----------------------------------------------------------------------------------

typedef enum {
    INDICATOR_OFF,
    INDICATOR_LOCKED,
    INDICATOR_DRAG
} indicator_t;

static void update_indicator(void) {
    static indicator_t shown = INDICATOR_OFF;

    const indicator_t wanted = !locked ? INDICATOR_OFF : drag_latched ? INDICATOR_DRAG
                                                                      : INDICATOR_LOCKED;
    // Restarting a blink on every call would make it stutter.
    if (wanted == shown)
        return;
    shown = wanted;

    switch (wanted) {
        case INDICATOR_OFF:
            led_states_off(led_token);
            rgb_states_off(rgb_token);
            break;
        case INDICATOR_LOCKED:
            led_states_blink_with(led_token, LED_STATES_MAX_COUNT,
                                  3 * LED_STATES_DEFAULT_BLINK_ON_MS,
                                  3 * LED_STATES_DEFAULT_BLINK_OFF_MS);
            rgb_states_on(rgb_token);
            break;
        case INDICATOR_DRAG:
            led_states_blink_with(led_token, LED_STATES_MAX_COUNT,
                                  LED_STATES_DEFAULT_BLINK_ON_MS,
                                  LED_STATES_DEFAULT_BLINK_OFF_MS);
            break;
    }
}

// ---- Left mouse button -------------------------------------------------------------------------

static void update_button(void) {
    const bool down = btn1_down || drag_latched;
    if (down == button_registered)
        return;
    button_registered = down;
    if (down)
        register_code(MS_BTN1);
    else
        unregister_code(MS_BTN1);
}

static void set_drag_latched(bool latched) {
    drag_latched = latched;
    update_button();
    update_indicator();
}

static void process_drag_key(uint16_t keycode, bool pressed) {
    if (locked) {
        if (pressed)
            set_drag_latched(!drag_latched);
        return;
    }

    // Not locked: RightAlt is held, the key is its ordinary self.
    const uint16_t fallback = keycode == RA_DRAG_RSFT ? KC_RSFT : KC_ENT;
    if (pressed)
        register_code(fallback);
    else
        unregister_code(fallback);
}

// ---- Layer key and lock ------------------------------------------------------------------------

static void process_layer_key(bool const pressed) {
    if (pressed) {
        if (locked) {
            layer_off(LAYER_RALT_LOCKED);
            layer_off(LAYER_RALT);
            return;
        }
        layer_key_down = true;
        layer_key_used = false;
        layer_key_pressed_at = timer_read32();
        layer_on(LAYER_RALT);
        return;
    }

    // The release of the press that unlocked the layer.
    if (!layer_key_down)
        return;
    layer_key_down = false;

    if (layer_key_used || timer_elapsed32(layer_key_pressed_at) < RALT_LAYER_LOCK_MS) {
        layer_off(LAYER_RALT);
    } else {
        locked = true;
        layer_on(LAYER_RALT_LOCKED);
        update_indicator();
    }
}

static bool is_ralt_layer_keycode(uint16_t keycode) {
    return keycode >= RA_LAYER && keycode <= RA_DRAG_ENT;
}

static bool keeps_lock(uint16_t keycode) {
    return IS_MOUSE_KEYCODE(keycode) || IS_MODIFIER_KEYCODE(keycode) || is_ralt_layer_keycode(keycode);
}

// Keys that must not fire from a locked layer, where nothing says the user is aiming at them.
static bool needs_layer_key_held(uint16_t keycode) {
    switch (keycode) {
        case QK_BOOT:
        case EE_CLR:
        case DB_TOGG:
        case KC_PWR:
        case KC_SLEP:
        case HLP_KEY:
        case HLP_ST:
        case CHM_TOG:
        case SEC_CLR:
        case SEC_1:
        case SEC_2:
        case SEC_3:
        case SEC_LCK:
            return true;
        default:
            return false;
    }
}

// ---- Hooks, called from users/jbanaszczyk ------------------------------------------------------

void keyboard_post_init_keymap(void) {
    led_token = led_states_allocate_reserved(RALT_LAYER_LED_STATES_INDEX);
    rgb_token = rgb_states_allocate_keycodes(&ralt_mode_keys, &ralt_mode_color);
}

// A press dropped here reaches neither process_record of the modules nor the core.
bool pre_process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    if (!record->event.pressed || keycode == RA_LAYER)
        return true;

    if (layer_key_down)
        layer_key_used = true;

    if (locked && needs_layer_key_held(keycode)) {
        layer_off(LAYER_RALT);
        return false;
    }

    return true;
}

bool process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    const bool pressed = record->event.pressed;
    switch (keycode) {
        case RA_LAYER:
            process_layer_key(pressed);
            return false;
        case RA_BTN1:
            btn1_down = pressed;
            update_button();
            return false;
        case RA_DRAG_RSFT:
        case RA_DRAG_ENT:
            process_drag_key(keycode, pressed);
            return false;
        default:
            return true;
    }
}

// After the key was handled, so the key that unlocks the layer still works once as a LAYER_RALT key.
void post_process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    if (!record->event.pressed || keycode == RA_LAYER)
        return;
    if (locked && !keeps_lock(keycode))
        layer_off(LAYER_RALT);
}

// However the layer goes away (layer key, another key, idle reset), the lock and the latch go with it.
layer_state_t layer_state_set_keymap(layer_state_t state) {
    if (!layer_state_cmp(state, LAYER_RALT)) {
        state &= ~((layer_state_t)1 << LAYER_RALT_LOCKED);
        layer_key_down = false;
        locked = false;
        set_drag_latched(false);
    }

    return state;
}
