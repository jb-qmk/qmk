#include "quantum.h"
#include "chat_mode.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

// What happened to the Enter key that is physically held down right now.
typedef enum {
    ENTER_IDLE, // not captured, QMK handles it as usual
    ENTER_PENDING, // captured, tap vs. hold is decided on key release
    ENTER_CONSUMED, // captured and already acted upon, the key release is only swallowed
} enter_state_t;

static bool enabled = true; // persisted in EEPROM
static bool active = false; // a multi-line message is being typed
static enter_state_t enter_state = ENTER_IDLE;
static keypos_t enter_position;
static uint32_t enter_pressed_at;

// ---- Public API ----------------------------------------------------------------------------------

void chat_mode_reset(void) {
    active = false;

    if (enter_state == ENTER_PENDING) {
        enter_state = ENTER_CONSUMED;
    }
}

static void set_enabled(bool enable) {
    enabled = enable;

    if (!enabled) {
        chat_mode_reset();
    }

    const uint8_t stored = enabled;
    eeconfig_update_chat_mode_datablock(&stored, 0, sizeof(stored));

    dprintf("Chat mode: %d\n", enabled);
}

void chat_mode_on(void) {
    set_enabled(true);
}

void chat_mode_off(void) {
    set_enabled(false);
}

void chat_mode_toggle(void) {
    set_enabled(!enabled);
}

bool chat_mode_is_enabled(void) {
    return enabled;
}

bool chat_mode_is_active(void) {
    return active;
}

// ---- Helpers -------------------------------------------------------------------------------------

static uint8_t effective_mods(void) {
    uint8_t mods = get_mods() | get_weak_mods();

#ifndef NO_ACTION_ONESHOT
    mods |= get_oneshot_mods();
#endif

    return mods;
}

// At least one modifier from `mask` is held and none from outside of it.
static bool only_mods(uint8_t mods, uint8_t mask) {
    return (mods & mask) && !(mods & ~mask);
}

static void release_ctrl(void) {
    del_weak_mods(MOD_MASK_CTRL);

#ifndef NO_ACTION_ONESHOT
    del_oneshot_mods(MOD_MASK_CTRL);
#endif

    unregister_mods(MOD_MASK_CTRL);
}

static void submit(void) {
    chat_mode_reset();
    tap_code(KC_ENT);
}

static void newline(void) {
    tap_code16(S(KC_ENT));
}

static void capture_enter(keypos_t position, enter_state_t state) {
    enter_position = position;
    enter_state = state;
}

// ---- Key processing ------------------------------------------------------------------------------
// The handlers follow the QMK convention: `false` means the event was consumed.

static bool process_switch_keycode(uint16_t keycode, bool pressed) {
    switch (keycode) {
        case CHAT_MODE_ON:
            if (pressed) chat_mode_on();
            return false;

        case CHAT_MODE_OFF:
            if (pressed) chat_mode_off();
            return false;

        case CHAT_MODE_TOGGLE:
            if (pressed) chat_mode_toggle();
            return false;

        default:
            return true;
    }
}

// The captured Enter comes back: on release a pending one resolves into newline (tap) or submit (hold).
static bool process_captured_enter(keyevent_t event) {
    if (enter_state == ENTER_IDLE || !KEYEQ(enter_position, event.key)) {
        return true;
    }

    const bool was_pending = enter_state == ENTER_PENDING;
    enter_state = ENTER_IDLE;

    if (event.pressed) {
        return true; // its release got lost; treat this as a fresh press
    }

    if (was_pending) {
        if (timer_elapsed32(enter_pressed_at) >= CHAT_MODE_TAPPING_TERM) {
            submit();
        } else {
            newline();
        }
    }

    return false;
}

//   Shift+Enter  passes through and starts a multi-line message
// While the message is being typed:
//   Enter        tap = newline, hold = submit
//   Ctrl+Enter   submit
//   Alt+Enter    leave the multi-line message without sending anything
static bool process_enter_press(keypos_t position) {
    const uint8_t mods = effective_mods();

    if (only_mods(mods, MOD_MASK_SHIFT)) {
        active = true;
        return true;
    }

    if (!active) {
        return true;
    }

    if (mods == 0) {
        capture_enter(position, ENTER_PENDING);
        enter_pressed_at = timer_read32();
        return false;
    }

    if (only_mods(mods, MOD_MASK_CTRL)) {
        capture_enter(position, ENTER_CONSUMED);
        release_ctrl();
        submit();
        return false;
    }

    if (only_mods(mods, MOD_MASK_ALT)) {
        capture_enter(position, ENTER_CONSUMED);
        chat_mode_reset();
        return false;
    }

    return true;
}

bool process_record_chat_mode(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_chat_mode_kb(keycode, record)) {
        return false;
    }

    if (!process_switch_keycode(keycode, record->event.pressed)) {
        return false;
    }

    if (!enabled) {
        return true;
    }

    if (!process_captured_enter(record->event)) {
        return false;
    }

    if (!record->event.pressed) {
        return true;
    }

    if (keycode == KC_ESC) {
        chat_mode_reset();
        return true;
    }

    // Another key pressed while Enter is still undecided: Enter was a tap.
    if (enter_state == ENTER_PENDING) {
        newline();
        enter_state = ENTER_CONSUMED;
    }

    if (keycode != KC_ENT) {
        return true;
    }

    return process_enter_press(record->event.key);
}

// ---- QMK hooks -----------------------------------------------------------------------------------

void eeconfig_init_chat_mode_datablock(void) {
    const uint8_t stored = true;
    eeconfig_update_chat_mode_datablock(&stored, 0, sizeof(stored));
}

void keyboard_post_init_chat_mode(void) {
    uint8_t stored;
    eeconfig_read_chat_mode_datablock(&stored, 0, sizeof(stored));
    enabled = stored != 0;

    keyboard_post_init_chat_mode_kb();
}

#if CHAT_MODE_IDLE_TIMEOUT_MS > 0
void housekeeping_task_chat_mode(void) {
    housekeeping_task_chat_mode_kb();

    if (active && last_input_activity_elapsed() >= CHAT_MODE_IDLE_TIMEOUT_MS) {
        chat_mode_reset();
    }
}
#endif

void suspend_wakeup_init_chat_mode(void) {
    chat_mode_reset();
    suspend_wakeup_init_chat_mode_kb();
}
