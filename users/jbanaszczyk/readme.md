# users/jbanaszczyk

Hardware-agnostic part of the `jbanaszczyk` keymap; loaded automatically for every keymap named `jbanaszczyk`
(`USER_NAME` defaults to the keymap name).

* `jbanaszczyk.c` - init, dynamic-macro feedback, dip switch (RGB off), reset of layers / Caps Lock after inactivity
  and on wake-up

## Mouse layer

Meant for use next to a trackball: the ball moves the pointer, the keyboard clicks.

* RightAlt held: Polish letters and mouse keys. A long press of RightAlt alone (500 ms) locks the layer; RightAlt
  again unlocks it. Typing sends the first key according to WIN_PL and then unlocks the layer.
* Clicks: `.` left, `/` and `;` right, `'` middle. Mouse keys keep the layer locked.
* RightShift and Enter toggle the left-button drag lock while WIN_PL is locked. While RightAlt is merely held they are
  an ordinary RightShift (shifted Polish letters) and Enter. Leaving WIN_PL releases the drag lock.
* The first row (bootloader, help, chat mode, secrets, power, sleep) and the debug and EEPROM-clear keys work only while
  RightAlt is physically held. Pressed from a locked layer they only unlock it and do nothing else.
* Arrows move the pointer. The mouse keys are deliberately slow (`MOUSEKEY_*` in `config.h`): a tap is 1 px, holding
  ramps from about 60 px/s to 250 px/s. They are for fine-tuning the position, not for travelling across the screen.

Selecting text with the trackball:

1. Lock the layer: hold RightAlt alone for at least 500 ms and release.
2. Latch the left button: press RightShift or Enter. The keyboard presses the left mouse button and keeps it down.
3. Select with the trackball: the system sees a held left button, so moving the ball drags the selection.
4. Release the latch: press RightShift or Enter again. The layer stays locked.

The lock lives in the keymap (`process_record_keymap()`, `post_process_record_keymap()`, `layer_state_set_keymap()`),
called from `jbanaszczyk.c`. Its state changes are logged with `dprintf` (prefix `polish layer:`).

## Indicator LED

A keyboard exposes its status LED in `config.h`:

```c
#define INDICATOR_LED_PIN      A3
#define INDICATOR_LED_ON_STATE 0
```

Without it all LED calls are no-ops. Keychron-specific code (Bluetooth, LED drivers) lives in
`keyboards/jbanaszczyk/common/`, not here.
