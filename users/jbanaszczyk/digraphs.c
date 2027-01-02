// Puts the letters of Polish digraphs in the right order when fast typing overlaps the two keys: the second key goes
// down before the first one is up, and "zs" is almost always a mistyped "sz". See readme.md in this folder.

#include QMK_KEYBOARD_H
#include "print.h"

#if defined(CONSOLE_ENABLE) && defined(DIGRAPHS_DEBUG)
#    define debug_log(format, ...) dprintf("digraphs: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("digraphs: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

enum digraphs {
    DIGRAPH_SZ,
    DIGRAPH_CZ,
    DIGRAPH_DZ,
};

static const uint16_t PROGMEM letters_sz[] = {KC_S, KC_Z, COMBO_END};
static const uint16_t PROGMEM letters_cz[] = {KC_C, KC_Z, COMBO_END};
static const uint16_t PROGMEM letters_dz[] = {KC_D, KC_Z, COMBO_END};

// The overlapping keys are also the letters to type, in this order.
combo_t key_combos[] = {
    [DIGRAPH_SZ] = COMBO_ACTION(letters_sz),
    [DIGRAPH_CZ] = COMBO_ACTION(letters_cz),
    [DIGRAPH_DZ] = COMBO_ACTION(letters_dz),
};

static bool only_shift_may_be_held(void) {
    const uint8_t mods = get_mods() | get_weak_mods() | get_oneshot_mods();
    return !(mods & ~MOD_MASK_SHIFT);
}

bool combo_should_trigger(uint16_t combo_index, combo_t* combo, uint16_t keycode, keyrecord_t* record) {
    return !is_caps_word_on() && only_shift_may_be_held();
}

// tap_code() would talk to the host behind the back of dynamic macros, Dropshift, Autocorrect and Chat Mode.
// They all have to see the letters as ordinary key presses.
static void type_letter_as_key_press(uint16_t keycode) {
    keyrecord_t record = {.event = MAKE_COMBOEVENT(true), .keycode = keycode};
    process_record(&record);

    record.event.pressed = false;
    process_record(&record);
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (!pressed)
        return;

    const uint16_t* letters = key_combos[combo_index].keys;
    debug_log("typed %c%c", 'a' + letters[0] - KC_A, 'a' + letters[1] - KC_A);
    for (uint16_t letter; (letter = pgm_read_word(letters)) != COMBO_END; ++letters)
        type_letter_as_key_press(letter);
}
