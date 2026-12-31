#include QMK_KEYBOARD_H

#ifdef COMBO_ENABLE

#    include "caps_word.h"

#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
#        include "autocorrect.h"
#    endif

#    ifndef COMBO_TERM
#        define COMBO_TERM 100
#    endif

enum digraph_combos {
    CMB_SZ,
    CMB_CZ,
    CMB_DZ,
};

static const uint16_t PROGMEM sz_keys[] = {KC_S, KC_Z, COMBO_END};
static const uint16_t PROGMEM cz_keys[] = {KC_C, KC_Z, COMBO_END};
static const uint16_t PROGMEM dz_keys[] = {KC_D, KC_Z, COMBO_END};

combo_t key_combos[] = {
    [CMB_SZ] = COMBO_ACTION(sz_keys),
    [CMB_CZ] = COMBO_ACTION(cz_keys),
    [CMB_DZ] = COMBO_ACTION(dz_keys),
};

static uint8_t get_combo_modifiers(void) {
    uint8_t mods = get_mods() | get_weak_mods();

#    ifndef NO_ACTION_ONESHOT
    mods |= get_oneshot_mods();
#    endif

    return mods;
}

bool combo_should_trigger(uint16_t combo_index, combo_t* combo,
                          uint16_t keycode, keyrecord_t* record) {
    if (is_caps_word_on())
        return false;

    const uint8_t mods = get_combo_modifiers();

    switch (combo_index) {
        case CMB_SZ:
        case CMB_CZ:
        case CMB_DZ:
            return !(mods & ~MOD_MASK_SHIFT);

        default:
            return false;
    }
}

uint16_t get_combo_term(uint16_t combo_index, combo_t* combo) {
    switch (combo_index) {
        default:
            return COMBO_TERM;
    }
}

static void tap_tracked_key(uint16_t keycode) {
#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
    ac_track_key(keycode, get_combo_modifiers());
#    endif

    tap_code16(keycode);
}

static void tap_sequence(const uint16_t* keycodes) {
    const uint8_t mods = get_mods();
    const uint8_t weak_mods = get_weak_mods();

    tap_tracked_key(pgm_read_word(keycodes++));

    del_mods(MOD_MASK_SHIFT);
    del_weak_mods(MOD_MASK_SHIFT);

    for (uint16_t keycode = pgm_read_word(keycodes++);
         keycode != COMBO_END;
         keycode = pgm_read_word(keycodes++))
        tap_tracked_key(keycode);

    set_mods(mods);
    set_weak_mods(weak_mods);
    send_keyboard_report();
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (pressed)
        tap_sequence(key_combos[combo_index].keys);
}

#endif
