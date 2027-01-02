#pragma once

// Needs CONSOLE_ENABLE
#define TRANSIENT_STATE_DEBUG

// Back to a known state: no held keys, no layers, no caps, nothing half-typed, no macro being recorded.
// Also saves the autocorrect statistics: the keyboard may be unplugged during a break.
void transient_state_reset(void);

// Resets once after IDLE_RESET_TIMEOUT_MS without a key press. Call from housekeeping_task_user().
void transient_state_idle_task(void);
