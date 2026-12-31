// QMK hooks of the userspace. Each feature lives in its own file, this one only connects them.

#include QMK_KEYBOARD_H
#include "requirements.h"

#include "deferred_exec.h"
#include "print.h"

#include "led_state_machine.h"

#include "caps.h"
#include "chat_mode_indicator.h"
#include "key_timing.h"
#include "keymap_hooks.h"
#include "secrets_integration.h"
#include "transient_state.h"

__attribute__((weak)) void keyboard_post_init_keymap(void) {
}

__attribute__((weak)) bool pre_process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    return true;
}

__attribute__((weak)) bool process_record_keymap(uint16_t keycode, keyrecord_t* record) {
    return true;
}

__attribute__((weak)) layer_state_t layer_state_set_keymap(layer_state_t state) {
    return state;
}

static uint32_t print_startup_info(uint32_t trigger_time, void* cb_arg) {
    dprintf("-- Keyboard initialized --\n");
    dprintf("Free core memory: %lu B\n", (unsigned long)chCoreGetStatusX());
    return 0;
}

static void flash_power_on_led(void) {
    led_states_flash(led_states_allocate());
}

void keyboard_post_init_user(void) {
    debug_enable = true;

    flash_power_on_led();
    secrets_integration_init();
    chat_mode_indicator_init();
    key_timing_init();
    keyboard_post_init_keymap();

    defer_exec(1000, print_startup_info, NULL);
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t* record) {
    key_timing_pre_process_record(keycode, record);
    return pre_process_record_keymap(keycode, record);
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    return process_record_caps(keycode, record) && process_record_keymap(keycode, record);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    return layer_state_set_keymap(state);
}

void housekeeping_task_user(void) {
    caps_task();
    chat_mode_indicator_task();
    transient_state_idle_task();
}

void suspend_wakeup_init_user(void) {
    transient_state_reset();
}
