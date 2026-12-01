# Chat Mode

A QMK Community Module for convenient multiline input in AI chats and similar applications.

Chat Mode is activated by pressing `Shift+Enter`. Subsequent Enter presses insert newlines instead of submitting the
message.

## Controls

| Key         | Action in Chat Mode             |
|-------------|---------------------------------|
| Enter       | Insert newline                  |
| Shift+Enter | Insert newline                  |
| Hold Enter  | Submit Enter and exit chat mode |
| Ctrl+Enter  | Submit Enter and exit chat mode |
| Alt+Enter   | Exit chat mode silently         |
| Escape      | Exit chat mode and send Escape  |

Outside Chat Mode, standard keyboard behavior is preserved, except for activation with `Shift+Enter`.

## Keycodes

| Keycode            | Alias     | Action             |
|--------------------|-----------|--------------------|
| `CHAT_MODE_ON`     | `CHM_ON`  | Enable the module  |
| `CHAT_MODE_OFF`    | `CHM_OFF` | Disable the module |
| `CHAT_MODE_TOGGLE` | `CHM_TOG` | Toggle the module  |

The enabled state is persisted in EEPROM. The active chat session state is transient.

## Configuration

| Option                      | Default              |
|-----------------------------|----------------------|
| `CHAT_MODE_TAPPING_TERM`    | 300 ms               |
| `CHAT_MODE_IDLE_TIMEOUT_MS` | 0 (timeout disabled) |

Use `chat_mode_reset()` to reset the transient state from external code.

The module is entirely firmware-based and requires no host-side integration.

## License

Boost Software License 1.0 (`BSL-1.0`).
