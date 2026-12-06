#pragma once

// Caps Word off and Caps Lock released; called from reset_transient_state().
void caps_reset(void);

// Call from housekeeping_task_user().
void caps_task(void);
