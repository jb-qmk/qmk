# users/jbanaszczyk

Hardware-agnostic part of the `jbanaszczyk` keymap; loaded automatically for every keymap named `jbanaszczyk`
(`USER_NAME` defaults to the keymap name).

* `jbanaszczyk.c` - init, dynamic-macro feedback, dip switch (RGB off), reset of layers / Caps Lock after inactivity
  and on wake-up

## Keymap hooks

`jbanaszczyk.c` forwards `keyboard_post_init`, `pre_process_record`, `process_record`, `post_process_record`,
`layer_state_set` and `housekeeping_task` to weak `*_keymap()` functions. The RightAlt (mouse) layer implements them,
see `layouts/tkl_ansi/jbanaszczyk/README.md`.

The mouse keys are deliberately slow (`MOUSEKEY_*` in `config.h`): a tap is 1 px, holding ramps from about 60 px/s to
250 px/s.

## Indicator LED

A keyboard exposes its status LED in `config.h`:

```c
#define INDICATOR_LED_PIN      A3
#define INDICATOR_LED_ON_STATE 0
```

Without it all LED calls are no-ops. Keychron-specific code (Bluetooth, LED drivers) lives in
`keyboards/jbanaszczyk/common/`, not here.
