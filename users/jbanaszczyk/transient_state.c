#include QMK_KEYBOARD_H
#include "transient_state.h"
#include "print.h"

#include "autocorrect.h"
#include "chat_mode.h"
#include "correction_statistics.h"
#include "macro_feedback.h"
#include "secrets.h"

#include "caps.h"

void transient_state_reset(void) {
    dprintf("-- transient_state_reset -- %lu\n", (unsigned long)(timer_read32() / 1000));

    macro_feedback_reset();
    clear_keyboard();
    layer_clear();
    default_layer_set((layer_state_t)1 << 0);

    ac_reset();
    caps_reset();
    chat_mode_reset();
    secrets_reset();

    ac_statistics_flush();
}

void transient_state_idle_task(void) {
    static bool already_reset = false;

    const bool idle = last_input_activity_elapsed() >= IDLE_RESET_TIMEOUT_MS;
    if (idle && !already_reset)
        transient_state_reset();
    already_reset = idle;
}
