# Keymap: jbanaszczyk (tkl_ansi)

Shared by both keyboards. Behaviour that is not tied to the layout lives in `users/jbanaszczyk/`.

| File           | Contents                                                     |
|----------------|--------------------------------------------------------------|
| `keymap.h`     | Layer names and the custom keycodes of the RightAlt layer    |
| `keymap.c`     | The three layers and the entries of the `help` module        |
| `ralt_layer.c` | Behaviour of the RightAlt layer: hold, lock, left-button drag |

## Layers

| Layer        | Reached by                  | Contents                                                     |
|--------------|-----------------------------|--------------------------------------------------------------|
| `LAYER_BASE` | -                           | Plain ANSI; Caps Lock is Caps Word                           |
| `LAYER_RALT` | RightAlt (`RA_LAYER`)       | Polish letters, mouse buttons and pointer, rarely used keys  |
| `LAYER_FN`   | Fn (`MO(LAYER_FN)`)         | RGB, Bluetooth hosts, macro recording, media                 |

## RightAlt layer

### Why

The host uses the Polish Programmer's layout, where RightAlt (AltGr) gives only nine letters: `ąćęłńóśżź`. Every other
RightAlt combination is free. So RightAlt is not a modifier here but a layer key: the nine letters stay where they are
(`PL_*` keycodes from `keymap_polish.h`, which the host turns back into AltGr + letter), and the free keys get other
jobs.

The main job is mouse buttons for a trackball placed below the keyboard, next to the space bar: the ball moves the
pointer, the fingers near RightAlt click. Next come keys that should be hard to hit by accident: bootloader, EEPROM
clear, help, secrets, chat mode, power.

### Behaviour

- **Hold** RightAlt: the layer is on while the key is held, like `MO()`.
- **Lock**: hold RightAlt alone for at least `RALT_LAYER_LOCK_MS` (half a second) and release. The layer stays on, so the
  mouse buttons can be used with one finger while the other hand is on the ball. The status LED blinks slowly.
- **Unlock**: RightAlt again. Or simply start typing: the first key that is not a mouse key, a modifier or one of the
  `RA_*` keys still works as a key of this layer (a Polish letter, for example), and then the layer unlocks. No key
  press is lost.
- **Dangerous keys** (bootloader, EEPROM clear, debug, power, sleep, help, chat mode, secrets) work only while RightAlt
  is physically held. Pressed on a locked layer they only unlock it, because nothing says the user meant them.
- **Clicks**: `.` left, `;` and `/` right, `'` middle. `RA_BTN1` is the left button.
- **Drag lock**: on a locked layer, RightShift or Enter toggles a latch that keeps the left button down. Moving the ball
  then drags: selecting text, moving windows. The LED blinks fast while latched. While RightAlt is merely held, these two
  keys are an ordinary RightShift (for capital Polish letters) and Enter.
- **Pointer**: the arrows move it, slowly on purpose (`MOUSEKEY_*` in `users/jbanaszczyk/config.h`, a tap is 1 px):
  fine positioning, not travel.
- However the layer goes away (RightAlt, another key, the idle reset of `users/jbanaszczyk`), the lock and the drag
  latch go with it, and the left button is released.

Selecting text with the trackball:

1. Hold RightAlt alone for half a second, release: locked.
2. RightShift or Enter: left button down.
3. Move the ball: the selection grows.
4. RightShift or Enter: left button up. The layer stays locked for the next click.

### Implementation

`ralt_layer.c` implements the keymap-level hooks that `users/jbanaszczyk/jbanaszczyk.c` calls:

| Hook                           | Role                                                                     |
|--------------------------------|--------------------------------------------------------------------------|
| `pre_process_record_keymap()`  | Drops dangerous keys on a locked layer, before modules and core see them |
| `process_record_keymap()`      | `RA_LAYER` (hold / lock / unlock), `RA_BTN1`, `RA_DRAG_*`                |
| `post_process_record_keymap()` | Unlocks after the first ordinary key, so that key still works once      |
| `layer_state_set_keymap()`     | Leaving the layer drops the lock and the latch                          |
| `keyboard_post_init_keymap()`  | Takes the reserved slot of the status LED (`led_state_machine`)         |

The left button is down while `RA_BTN1` is held or the latch is set, whichever comes first; it is registered once and
released once. Lock and latch changes are logged with `dprintf` (prefix `ralt layer:`).
