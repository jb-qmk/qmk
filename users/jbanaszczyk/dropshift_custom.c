#include QMK_KEYBOARD_H
#include "print.h"

#ifdef COMMUNITY_MODULE_DROPSHIFT_ENABLE

#include "help.h"
#include "dropshift.h"

#ifndef DROPSHIFT_PREFIX_LENGTH
#define DROPSHIFT_PREFIX_LENGTH 8
#endif

static char prefix[DROPSHIFT_PREFIX_LENGTH] = {0};

static const char *const exceptions[] = {
#if __has_include("private/dropshift_exceptions.inc")
#include "private/dropshift_exceptions.inc"
#endif
};

#define ALPHABET_MIN KC_A
#define ALPHABET_MAX KC_Z

static char letter_keycode_to_char(uint16_t keycode) {
    switch (keycode) {
        case ALPHABET_MIN ... ALPHABET_MAX:
            return 'A' + keycode - ALPHABET_MIN;
        case ALGR(ALPHABET_MIN) ... ALGR(ALPHABET_MAX):
            return 'a' + keycode - ALGR(ALPHABET_MIN);
        default:
            return '\0';
    }
}

bool dropshift_consume_single(uint16_t keycode, const keyrecord_t *record) {
    return letter_keycode_to_char(keycode) != '\0' ||
           dropshift_consume_single_raw(keycode, record);
}

bool dropshift_allow_double(uint16_t keycode, const keyrecord_t *record) {
    memmove(prefix, prefix + 1, DROPSHIFT_PREFIX_LENGTH - 1);
    prefix[DROPSHIFT_PREFIX_LENGTH - 1] = letter_keycode_to_char(keycode);

    for (size_t i = 0; i < sizeof(exceptions) / sizeof(exceptions[0]); i++) {
        const size_t len = strlen(exceptions[i]);

        if (len == 0 || len > sizeof(prefix)) {
            continue;
        }

        if (strncmp(prefix + sizeof(prefix) - len, exceptions[i], len) == 0) {
            return true;
        }
    }

    return letter_keycode_to_char(keycode) == '\0' && dropshift_allow_double_raw(keycode, record);
}

#endif
