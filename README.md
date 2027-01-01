# QMK userspace: jbanaszczyk

Custom firmware for two Keychron keyboards. It is built on current upstream QMK and follows QMK's current
architecture: external userspace, Community Modules, the Bluetooth driver API and the connection subsystem. The
Bluetooth stack works, as do RGB, the status LEDs, the battery level and everything else, plus custom
features.

This is a personal setup, not a contribution to QMK. It is tailored to two particular keyboards, not to every K1.

## Keyboards

| Keyboard        | Build target                        | MCU       | Bluetooth module | Bootloader |
|-----------------|-------------------------------------|-----------|------------------|------------|
| Keychron K1 Pro | `jbanaszczyk/k1_pro/ansi/rgb`       | STM32L432 | CKBT51 (UART)    | stm32-dfu  |
| Keychron K1 v6  | `jbanaszczyk/k1_version_6/ansi/rgb` | WB32F3G71 | LKBT51 (SPI)     | wb32-dfu   |

Both keyboards use the community layout `tkl_ansi`, so one keymap serves both.

Bluetooth is supported with up to 3 hosts, like in the original firmware.

### Origin

The hardware code comes from Keychron's QMK
fork, [github.com/Keychron/qmk_firmware](https://github.com/Keychron/qmk_firmware):

| Branch       | Used for                                                             |
|--------------|----------------------------------------------------------------------|
| `wls_2025q1` | K1 Pro, CKBT51 protocol; K1 v6 in part                               |
| `2025q3`     | K1 v6 in part (only this keyboard is on the branch), LKBT51 protocol |

The K1 v6 is a mix of both branches: Bluetooth, pin assignments and the rest were taken from whichever fitted.

The fork is based on a very old QMK. Only the hardware-specific code and the module protocols came over. Keychron's
wireless stack (transport, report buffer, indicators, low power mode) is replaced by QMK's Bluetooth and connection
subsystems, see `keyboards/jbanaszczyk/common/bluetooth/readme.md`.

## Layout of the repository

```text
qmk.json                          userspace definition and build targets
keyboards/jbanaszczyk/
    info.json, config.h             shared by both keyboards
    common/bluetooth/               Keychron Bluetooth stack (CKBT51, LKBT51), see its readme.md
    common/snled27351_spi.*         LED driver on the SPI bus shared with LKBT51 (K1 v6)
    k1_pro/, k1_version_6/          hardware, including the `default` keymaps
users/jbanaszczyk/                behaviour shared by all keyboards (see its readme.md)
layouts/tkl_ansi/jbanaszczyk/     the `jbanaszczyk` keymap
modules/jbanaszczyk/              Community Modules (public ones are git submodules)
```

## Where the customizations live

There are three levels, each with its own rules:

1. **`keyboards/jbanaszczyk/`: hardware.** This is the port of the Keychron code to current QMK: matrix, LED
   drivers, Bluetooth, indicators. The `default` keymap must build and behave sensibly without the modules of
   this userspace, so code that depends on a module is guarded with `#ifdef COMMUNITY_MODULE_..._ENABLE`.
2. **`users/jbanaszczyk/` and `layouts/tkl_ansi/jbanaszczyk/`: the personal setup.** This is where the modules
   are wired together. It assumes every module is present and has no guards. Highlights:
    - RightAlt layer with Polish letters, mouse keys and a long-press lock (made for use next to a trackball);
    - Caps Word that handles Polish letters;
    - dynamic macros with LED feedback; PLY while recording stops the recording and then plays the macro;
    - secrets password guard: RightAlt + F9 locks it, an indicator LED flashes on every key while the password is being
      typed;
    - after 5 minutes idle and after every wake-up the keyboard resets to a known state: no layers, no mods, no
      Caps Lock or Caps Word.
3. **`modules/jbanaszczyk/`: Community Modules.** A module is a self-contained feature with its own hooks.
    - **Standalone modules** each live in their own repository and are included here as git submodules.
    - **Userspace-specific modules** live directly in this repository. They are too specific to this setup to publish.

### Standalone modules

| Module              | Purpose                                                                                                                        | Repository                                  |
|---------------------|--------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------|
| `autocorrect`       | Multilingual autocorrection with international letters, dictionaries of up to 256 kB and usage statistics                       | https://github.com/jb-qmk/autocorrect       |
| `chat_mode`         | Multi-line input in AI chats: Enter is automatically converted into Shift+Enter until you submit                               | https://github.com/jb-qmk/chat_mode         |
| `help`              | Something like `--help` for the keyboard: it types its rarely used shortcuts, or its state, into an editor                     | https://github.com/jb-qmk/help              |
| `led_state_machine` | Lets many parts of the firmware share a few status LEDs (on, off, flash, blink)                                                | https://github.com/jb-qmk/led_state_machine |
| `rgb_state_machine` | Lets independent features share RGB Matrix LEDs, each with its own colour animation                                            | https://github.com/jb-qmk/rgb_state_machine |
| `secrets`           | Stores and retrieves passwords: uploaded over Raw HID, kept in EEPROM, typed by a key, optionally only after typing a password | https://github.com/jb-qmk/secrets           |
| `pl_tilde`          | Types a literal tilde on Windows keyboard layouts where it acts as a dead key                                                  | https://github.com/jb-qmk/pl_tilde          |

Each module is checked out at `modules/jbanaszczyk/<name>` and documents itself in its own README.md.

The keyboards themselves use `led_state_machine`, so the submodules are needed for every build, `default` included.

## Setup

The userspace sits next to a plain upstream checkout of QMK:

```text
<parent>/
    qmk_firmware/    upstream QMK, + one symlink
    qmk/             this repository
```

---

The `users/jbanaszczyk/private/` directory is an optional Git submodule containing personal configuration files.

It is excluded from automatic submodule updates (`update = none`), so the recursive clone command below works without
access to the private repository. No private files are required to build the firmware.

You can create your own configuration files locally.
See [Personal configuration](users/jbanaszczyk/readme.md#personal-configuration) for available files, their format and
examples.

---

The following instructions assume a working QMK CLI.

```bash
# Clone both repositories to <parent>
cd <parent>
# This repository, with the modules 
git clone --recurse-submodules https://github.com/jb-qmk/qmk qmk
# Upstream QMK
git clone --recurse-submodules https://github.com/qmk/qmk_firmware.git qmk_firmware

# Everything else run from qmk/
cd qmk

# Tell qmk where both live
qmk config user.qmk_home="$(realpath -e ../qmk_firmware)"
qmk config user.overlay_dir="$(realpath -e .)"

# Make the keyboards visible to QMK
ln -s ../../qmk/keyboards/jbanaszczyk ../qmk_firmware/keyboards/jbanaszczyk
echo /keyboards/jbanaszczyk >> ../qmk_firmware/.git/info/exclude

qmk doctor
qmk userspace-doctor
```

The setup works as follows:

- `user.qmk_home` and `user.overlay_dir` end up in `~/.config/qmk/qmk.ini`. With them QMK finds `users/`,
  `layouts/` and `modules/` in this repository.
- QMK does not look for keyboards in a userspace, hence the symlink. It is relative, so it relies on the two
  checkouts sitting side by side. The `exclude` line keeps it out of `git status` in `qmk_firmware`.

Nothing else is copied into or changed in `qmk_firmware`.

## Build

```bash
# Both keyboards with the jbanaszczyk keymap (the targets from qmk.json)
qmk userspace-compile

# One keyboard
qmk compile -kb jbanaszczyk/k1_pro/ansi/rgb       -km jbanaszczyk
qmk compile -kb jbanaszczyk/k1_version_6/ansi/rgb -km jbanaszczyk

# The plain default keymap, to check that the hardware level still builds on its own
qmk compile -kb jbanaszczyk/k1_pro/ansi/rgb       -km default
qmk compile -kb jbanaszczyk/k1_version_6/ansi/rgb -km default
```

After a change of the keycodes in a `qmk_module.json`, also one that came with an updated module, run `qmk clean` first: a
build does not notice it by itself.

The firmware files (`jbanaszczyk_k1_pro_ansi_rgb_jbanaszczyk.bin`, ...) are copied to the root of this repository.
Git ignores them.

### Flash

```bash
qmk flash -kb jbanaszczyk/k1_pro/ansi/rgb       -km jbanaszczyk
qmk flash -kb jbanaszczyk/k1_version_6/ansi/rgb -km jbanaszczyk
```

Bootloader entry differs between the two keyboards, see `keyboards/jbanaszczyk/<keyboard>/readme.md`.
In the `jbanaszczyk` keymap, `QK_BOOT` is RightAlt + Esc.

### CLion

CLion opens a compilation database as a project:

```bash
qmk compile -kb jbanaszczyk/k1_version_6/ansi/rgb -km jbanaszczyk --compiledb
```

This writes `compile_commands.json` to the root of this repository as well. In CLion use *Open* on it, then *Open as
Project*, then *Tools → Compilation Database → Change Project Root* to `<parent>`, so that `qmk_firmware` is part
of the project. A database describes a single target: the active `#define`s are those of that keyboard and keymap.
Generate it again when switching keyboards.

## Updating

```bash
# Upstream QMK
cd ../qmk_firmware && git pull && qmk git-submodule && cd ../qmk

# Standalone modules to their latest commits
git submodule update --remote
```

## Plans

- More modules, standalone and userspace-specific.
- A third keyboard: Naked60BMP. It currently runs on a Pro Micro, whose flash is too small for this setup. The plan:
  solder in an RP2040 Pro Micro pin replacement and build it with QMK's controller converter (`CONVERT_TO`).

## Compile-time dependencies

Personal userspace and keymaps constitute a single supported feature configuration.

Required modules and QMK features are validated centrally through compile-time checks in
`users/jbanaszczyk/requirements.h`.

Implementation code assumes that all declared dependencies are available. Conditional compilation must not be used to
support alternative feature configurations that are not explicitly maintained and tested.

Keyboard implementations and reusable community modules retain conditional compilation where necessary to support their
documented configurations.
