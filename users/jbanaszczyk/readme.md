# users/jbanaszczyk

Hardware-agnostic part of the `jbanaszczyk` keymap; loaded automatically for every keymap named `jbanaszczyk`
(`USER_NAME` defaults to the keymap name).

| File                     | Contents                                                                          |
|--------------------------|-----------------------------------------------------------------------------------|
| `jbanaszczyk.c`          | The QMK hooks; connects the features below, has no logic of its own               |
| `requirements.h`         | Build checks for the modules and QMK features that all the code here relies on    |
| `keymap_hooks.h`         | Hooks that a keymap may implement                                                 |
| `caps.c`                 | Caps Word with Polish letters, release of a stray Caps Lock                       |
| `chat_mode_indicator.c`  | Enter glows while Chat Mode is active                                             |
| `digraphs.c`             | Puts overlapping `sz`, `cz`, `dz` in the right order                              |
| `dropshift_custom.c`     | Dropshift with Polish letters and acronyms                                        |
| `raw_hid_dispatcher.c`   | Hands Raw HID reports over to the modules that use them                           |
| `rgb_dip_switch.c`       | The Windows/Mac switch turns the RGB off                                          |
| `secrets_integration.c`  | LED feedback and dynamic macro exclusion for the `secrets` module                 |
| `transient_state.c`      | After inactivity and on wake-up: reset of layers, mods, caps and half-typed state, saving of the autocorrect statistics |

## Keymap hooks

`jbanaszczyk.c` forwards `keyboard_post_init`, `pre_process_record`, `process_record` and `layer_state_set` to
the weak `*_keymap()` functions of `keymap_hooks.h`. The RightAlt (mouse) layer implements them, see
`layouts/tkl_ansi/jbanaszczyk/README.md`.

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

> `sz` `cz` `dz` are frequent polish digraphs.

In fast typing two keys often overlap: the second one goes down before the first one is up. With these digraphs the
order then tends to be wrong, and `zs`, `zc` and `zd` are rare in both Polish and English. So when S, C or D overlaps
with Z, the digraph is typed with Z last, whichever key went down first. QMK combos do the detection, but this is a
typo correction, not a set of chords to be learned.

The letters are sent through the regular QMK key processing, so dynamic macros, Dropshift, Autocorrect and Chat Mode
treat them like letters typed one by one. In particular, it is Dropshift that capitalizes only the first letter while
Shift is held, unless one of its exceptions says otherwise.

Combos are disabled during Caps Word and when Ctrl, Alt or GUI
modifiers are active.

The timing window is configurable through `COMBO_TERM` (120 ms in `config.h`).

Individual S, C, D and Z keystrokes may be delayed by the combo term. Legitimate `zs`, `zc` and `zd` sequences typed
within that window are reordered too.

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

### Autocorrect dictionary

`autocorrect_dictionary.h`, `autocorrect_replacements.h` and `autocorrect_metadata.h` in `users/jbanaszczyk/private/` are
generated, see the README of the `autocorrect` module. Without them the firmware is built with a small sample dictionary,
and the compiler prints a message about it.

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
