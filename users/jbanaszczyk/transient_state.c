#include QMK_KEYBOARD_H
#include "transient_state.h"
#include "print.h"

#include "autocorrect.h"
#include "chat_mode.h"
#include "correction_statistics.h"
#include "macro_feedback.h"
#include "secrets.h"

#include "caps.h"

#if defined(CONSOLE_ENABLE) && defined(TRANSIENT_STATE_DEBUG)
#    define debug_log(format, ...) dprintf("transient_state: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("transient_state: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

void transient_state_reset(void) {
    debug_log("reset, %lu s after startup", (unsigned long)(timer_read32() / 1000));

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
