// Enter glows while Chat Mode is active: it does not submit the message.

#include QMK_KEYBOARD_H
#include "chat_mode_indicator.h"

#include "chat_mode.h"
#include "rgb_state_machine.h"
#include "palettes/cerakey_palettes.h"

RGB_STATES_KEYCODES(enter_key, KC_ENT);
CERAKEY_YELLOW_RED(active_color, 4000);

static rgb_states_token_t rgb_token;

void chat_mode_indicator_init(void) {
    rgb_token = rgb_states_allocate_keycodes(&enter_key, &active_color);
}

void chat_mode_indicator_task(void) {
    if (chat_mode_is_active())
        rgb_states_on(rgb_token);
    else
        rgb_states_off(rgb_token);
}
