// Dropshift lowercases the second letter typed with one Shift ("SZkoła"). It knows only A-Z, so this adds the Polish
// letters, and the acronyms that are uppercase on purpose. See readme.md in this folder.

#include QMK_KEYBOARD_H
#include <string.h>
#include "dropshift.h"
#include "print.h"

#if defined(CONSOLE_ENABLE) && defined(DROPSHIFT_CUSTOM_DEBUG)
#    define debug_log(format, ...) dprintf("dropshift_custom: " format "\n", ##__VA_ARGS__)
#else
#    define debug_log(format, ...) \
        do {                         \
        } while (0)
#endif

#if defined(CONSOLE_ENABLE)
#    define debug_warning(format, ...) dprintf("dropshift_custom: warning: " format "\n", ##__VA_ARGS__)
#else
#    define debug_warning(format, ...) \
        do {                             \
        } while (0)
#endif

#ifndef DROPSHIFT_PREFIX_LENGTH
#    define DROPSHIFT_PREFIX_LENGTH 8
#endif

#define NOT_A_LETTER '\0'

// In the notation of recent_letters: 'A' is the key A, 'a' is RightAlt + A.
static const char* const uppercase_sequences[] = {
#if __has_include("private/dropshift_exceptions.inc")
#    include "private/dropshift_exceptions.inc"
#endif
};

static char recent_letters[DROPSHIFT_PREFIX_LENGTH];

static char letter_of(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_Z:
            return 'A' + (keycode - KC_A);
        case ALGR(KC_A) ... ALGR(KC_Z):
            return 'a' + (keycode - ALGR(KC_A));
        default:
            return NOT_A_LETTER;
    }
}

static void remember_letter(char letter) {
    memmove(recent_letters, recent_letters + 1, sizeof(recent_letters) - 1);
    recent_letters[sizeof(recent_letters) - 1] = letter;
}

static bool recent_letters_end_with(const char* sequence) {
    const size_t length = strlen(sequence);
    if (length == 0 || length > sizeof(recent_letters))
        return false;
    return memcmp(recent_letters + sizeof(recent_letters) - length, sequence, length) == 0;
}

static bool uppercase_sequence_was_typed(void) {
    for (size_t i = 0; i < ARRAY_SIZE(uppercase_sequences); ++i)
        if (recent_letters_end_with(uppercase_sequences[i])) {
            debug_log("\"%s\" stays uppercase", uppercase_sequences[i]);
            return true;
        }
    return false;
}

bool dropshift_consume_single(uint16_t keycode, const keyrecord_t* record) {
    return letter_of(keycode) != NOT_A_LETTER || dropshift_consume_single_raw(keycode, record);
}

// Dropshift asks exactly once for every pressed key that is not a modifier or a layer key, shifted or not.
// It has no other hook that runs before its decision, so the letters are remembered here.
bool dropshift_allow_double(uint16_t keycode, const keyrecord_t* record) {
    const char letter = letter_of(keycode);
    remember_letter(letter);

    if (letter == NOT_A_LETTER)
        return dropshift_allow_double_raw(keycode, record);
    return uppercase_sequence_was_typed();
}
