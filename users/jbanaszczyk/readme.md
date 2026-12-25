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

### Order-insensitive digraphs

> `sz` `cz` are frequent polish digraphs.

The `sz` and `cz` digraphs can be typed as chords, regardless of the order in which the two keys are pressed.

Holding Shift capitalizes only the first letter. Combos are disabled during Caps Word and when Ctrl, Alt or GUI
modifiers are active.

The timing window is configurable through `COMBO_TERM` (default: 50 ms).

Individual S, C and Z keystrokes may be delayed by the combo term. Legitimate `zs` and `zc` sequences typed within that
window may be reordered.

## Dropshift customizations

The Dropshift Community Module corrects unintended consecutive uppercase letters caused by releasing Shift too late.

This userspace extends its behaviour with:

- Support for letters `ąćęłńóśżź` (international layouts with RightAlt) represented by `ALGR(KC_A)` through
  `ALGR(KC_Z)`.
- Configurable exceptions for intentionally uppercase sequences, particularly technical acronyms.

Exceptions are defined in `private/dropshift_exceptions.inc` as a list of string literals. Uppercase ASCII characters
represent ordinary letter keys, while lowercase ASCII characters represent their AltGr counterparts.

For longer acronyms,

- intermediate prefixes must also be listed, e.g. `"TC", "TCP"`.
- It enables all intermediate prefixes.
- example: `API` requires `AP`, it enables "APlication" too (probably not wanted)

The maximum sequence length is defined by `DROPSHIFT_PREFIX_LENGTH` (default: 8).

The private repository is an optional Git submodule. Without it, the exception list is empty.

### Examples `private/dropshift_exceptions.inc`:

- AI: `"AI",`
- USB: `"US", "USB",`
- ŻÓŁW: `"zo", "zol", "zolW",`

## Personal configuration

Optional personal configuration files are stored in `users/jbanaszczyk/private/`.

If you do not have access to the private repository, you can create your own configuration files in this directory.

### Dropshift exceptions

The Dropshift customization supports international letters entered using AltGr and configurable exceptions for
intentional uppercase sequences.

From the repository root:

```bash
mkdir -p users/jbanaszczyk/private
```

Create `users/jbanaszczyk/private/dropshift_exceptions.inc`, for example:

```c
"AI",
"TC", "TCP",
"IP",
```

Each entry is a string literal representing an uppercase sequence that should be preserved.

- `A`-`Z` represent ordinary letter keys.
- `a`-`z` represent their AltGr counterparts, not lowercase letters.
- Intermediate prefixes must be listed explicitly, e.g. `"TC", "TCP"`.
- Each entry must not exceed `DROPSHIFT_PREFIX_LENGTH` characters (default: 8).
- Empty entries and entries longer than DROPSHIFT_PREFIX_LENGTH are ignored.

If the file is absent, Dropshift remains enabled and working, including international letter support, but no acronym
exceptions are
applied.
