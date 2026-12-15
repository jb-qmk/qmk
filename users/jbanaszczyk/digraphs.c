#include QMK_KEYBOARD_H
#include "caps_word.h"

#ifdef COMBO_ENABLE

enum digraph_combos {
    CMB_SZ,
    CMB_CZ
};

static const uint16_t PROGMEM sz_keys[] = {
    KC_S, KC_Z, COMBO_END
};

static const uint16_t PROGMEM cz_keys[] = {
    KC_C, KC_Z, COMBO_END
};

combo_t key_combos[] = {
    [CMB_SZ] = COMBO_ACTION(sz_keys),
    [CMB_CZ] = COMBO_ACTION(cz_keys)
};

bool combo_should_trigger(uint16_t combo_index, combo_t *combo,
                          uint16_t keycode, keyrecord_t *record) {
    uint8_t mods = get_mods() | get_weak_mods();

#ifndef NO_ACTION_ONESHOT
    mods |= get_oneshot_mods();
#endif

    return !is_caps_word_on() &&
           !(mods & ~MOD_MASK_SHIFT);
}

static void digraph(uint8_t first) {
    const uint8_t mods = get_mods();
    const uint8_t weak_mods = get_weak_mods();

    tap_code(first);

    del_mods(MOD_MASK_SHIFT);
    del_weak_mods(MOD_MASK_SHIFT);

    tap_code(KC_Z);

    set_mods(mods);
    set_weak_mods(weak_mods);
    send_keyboard_report();
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed) {
        return;
    }

    switch (combo_index) {
        case CMB_SZ:
            digraph(KC_S);
            break;

        case CMB_CZ:
            digraph(KC_C);
            break;
    }
}

#endif
