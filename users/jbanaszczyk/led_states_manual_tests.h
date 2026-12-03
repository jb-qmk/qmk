#pragma once

#include "quantum.h"

// Manual tests of the led_state_machine module on F1..F12, enabled by LED_STATES_MANUAL_TESTS in config.h.
// While enabled, the function keys do not reach the host.
//   F1..F3  select one of the three producers allocated at startup
//   F4      allocate one more general-purpose producer and select it
//   F5      allocate a reserved producer on the LED chosen with F6 and select it
//   F6      next LED index for F5
//   F7      blink until stopped, 300/300 ms     F8   three pulses, 300/300 ms
//   F9      off                                 F10  on
//   F11     flash 500 ms                        F12  flash 2000 ms

#if defined(LED_STATES_MANUAL_TESTS) && defined(COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE)
#    define LED_STATES_MANUAL_TESTS_ACTIVE

void led_states_manual_tests_init(void);

// Returns false when the key belongs to the tests.
bool led_states_manual_tests_process_record(uint16_t keycode, keyrecord_t *record);
#else
static inline void led_states_manual_tests_init(void) {}

static inline bool led_states_manual_tests_process_record(uint16_t keycode, keyrecord_t *record) {
    return true;
}
#endif
