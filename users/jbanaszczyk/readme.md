# users/jbanaszczyk

Hardware-agnostic part of the `jbanaszczyk` keymap; loaded automatically for every keymap named `jbanaszczyk`
(`USER_NAME` defaults to the keymap name).

* `jbanaszczyk.c` - init, dynamic-macro feedback, dip switch (RGB off), reset of layers / Caps Lock after inactivity
  and on wake-up, commented-out LED diagnostics (F9-F12).
* `led_states.c/.h` - per-LED state machine on deferred execution (on / off / flash / flash N times).

## Mouse layer

Meant for use next to a trackball: the ball moves the pointer, the keyboard clicks.

* RightAlt held: Polish letters and mouse keys. A long press of RightAlt alone (500 ms) locks the layer; RightAlt
  again, or any other key, unlocks it. The unlocking key is dropped.
* Clicks: `.` left, `;` right, `'` middle. Modifiers keep working while locked.
* Arrows move the pointer. The mouse keys are deliberately slow (`MOUSEKEY_*` in `config.h`): a tap is 1 px, holding
  ramps from about 60 px/s to 250 px/s. They are for fine-tuning the position, not for travelling across the screen.

The lock lives in the keymap (`process_record_keymap()`, `pre_process_record_keymap()`), called from `jbanaszczyk.c`.

## Indicator LED

A keyboard exposes its status LED in `config.h`:

```c
#define INDICATOR_LED_PIN      A3
#define INDICATOR_LED_ON_STATE 0
```

Without it all LED calls are no-ops. Keychron-specific code (Bluetooth, LED drivers) lives in
`keyboards/jbanaszczyk/common/`, not here.
