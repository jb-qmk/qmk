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

## Dropshift customizations

The Dropshift Community Module corrects unintended consecutive uppercase letters caused by releasing Shift too late.

My userspace extends its behaviour with:

- Support for letters `ąćęłńóśżź` (international layouts with RightAlt) represented by `ALGR(KC_A)` through
  `ALGR(KC_Z)`.
- Configurable exceptions for intentionally uppercase sequences, particularly technical acronyms.

Exceptions are defined in `private/dropshift_exceptions.inc` as a list of string literals. Uppercase ASCII characters
represent ordinary letter keys, while lowercase ASCII characters represent their AltGr counterparts.

For longer acronyms,

- intermediate prefixes must also be listed, e.g. `"TC", "TCP"`.
- It enables all intermediate prefixes.
- example: `API` requires `AP`, it enables "APlication" too (probably no wanted)

The maximum sequence length is defined by `DROPSHIFT_PREFIX_LENGTH` (default: 8).

The private repository is an optional Git submodule. Without it, the exception list is empty.

### Examples `private/dropshift_exceptions.inc`:

- AI: `"AI",`
- USB: `"US", "USB",`
- ŻÓŁW: `"zo", "zol", "zolW",`
