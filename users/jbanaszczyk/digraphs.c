#include QMK_KEYBOARD_H

#ifdef COMBO_ENABLE

#    include "caps_word.h"

#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
#        include "autocorrect.h"
#    endif

enum digraph_combos {
    CMB_SZ,
    CMB_CZ,
    CMB_CD_SPACE
};

static const uint16_t PROGMEM sz_keys[] = {KC_S, KC_Z, COMBO_END};
static const uint16_t PROGMEM cz_keys[] = {KC_C, KC_Z, COMBO_END};
static const uint16_t PROGMEM cd_space_keys[] = {KC_C, KC_D, COMBO_END};

combo_t key_combos[] = {
    [CMB_SZ]       = COMBO_ACTION(sz_keys),
    [CMB_CZ]       = COMBO_ACTION(cz_keys),
    [CMB_CD_SPACE] = COMBO_ACTION(cd_space_keys),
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
            return !(mods & ~MOD_MASK_SHIFT);

        case CMB_CD_SPACE:
            return mods == 0;

        default:
            return false;
    }
}

uint16_t get_combo_term(uint16_t combo_index, combo_t* combo) {
    switch (combo_index) {
        case CMB_CD_SPACE:
            return CD_SPACE_COMBO_TERM;

        default:
            return COMBO_TERM;
    }
}

static void tap_tracked_key(uint8_t keycode) {
#    ifdef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
    ac_track_key(keycode, get_combo_modifiers());
#    endif

    tap_code(keycode);
}

static void tap_sequence(const uint8_t* keycodes) {
    const uint8_t mods = get_mods();
    const uint8_t weak_mods = get_weak_mods();

    tap_tracked_key(*keycodes++);

    del_mods(MOD_MASK_SHIFT);
    del_weak_mods(MOD_MASK_SHIFT);

    while (*keycodes != KC_NO)
        tap_tracked_key(*keycodes++);

    set_mods(mods);
    set_weak_mods(weak_mods);
    send_keyboard_report();
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed)
        return;

    switch (combo_index) {
        case CMB_SZ:
            tap_sequence((const uint8_t[]){KC_S, KC_Z, KC_NO});
            break;

        case CMB_CZ:
            tap_sequence((const uint8_t[]){KC_C, KC_Z, KC_NO});
            break;

        case CMB_CD_SPACE:
            tap_sequence((const uint8_t[]){KC_C, KC_D, KC_SPC, KC_NO});
            break;
    }
}

#endif