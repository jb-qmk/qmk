#include "quantum.h"
#include "help.h"
#include <stdio.h>
#include <string.h>

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

_Static_assert(HELP_MAX_KEYS > 0, "HELP_MAX_KEYS must be positive");
_Static_assert(HELP_MAX_STATES > 0, "HELP_MAX_STATES must be positive");
_Static_assert(HELP_VALUE_BUFFER_SIZE >= 16, "HELP_VALUE_BUFFER_SIZE is too small");
_Static_assert(HELP_TAP_DELAY_MS >= 0 && HELP_TAP_DELAY_MS <= UINT8_MAX, "Invalid HELP_TAP_DELAY_MS");

typedef enum {
    REPORT_IDLE,
    REPORT_KEYS,
    REPORT_STATE
} report_type_t;

typedef struct {
    const char *text;
    size_t length;
    bool in_progmem;
} segment_t;

static help_key_record_t keys[HELP_MAX_KEYS];
static help_state_record_t states[HELP_MAX_STATES];
static size_t key_count;
static size_t state_count;
static size_t max_shortcut_length;
static size_t max_name_length;

static report_type_t report;
static bool header_pending;
static size_t record_index;
static uint32_t last_char_at;
static char value_buffer[HELP_VALUE_BUFFER_SIZE];
static segment_t segments[6];
static size_t segment_count;
static size_t segment_index;
static size_t segment_offset;

bool help_register_key_(help_key_record_t record) {
    if (report != REPORT_IDLE || key_count >= HELP_MAX_KEYS || !record.shortcut || !record.description) {
        return false;
    }

    const size_t length = strlen_P(record.shortcut);
    if (length > max_shortcut_length) {
        max_shortcut_length = length;
    }

    keys[key_count++] = record;
    return true;
}

bool help_register_state(help_state_record_t record) {
    if (report != REPORT_IDLE || state_count >= HELP_MAX_STATES || !record.name) {
        return false;
    }

    switch (record.type) {
        case HELP_STATE_BOOL:
            if (!record.getter.get_bool) return false;
            break;
        case HELP_STATE_LONG:
            if (!record.getter.get_long) return false;
            break;
        case HELP_STATE_ULONG:
            if (!record.getter.get_ulong) return false;
            break;
        case HELP_STATE_STRING:
            if (!record.getter.get_string) return false;
            break;
        default:
            return false;
    }

    const size_t length = strlen(record.name);
    if (length > max_name_length) {
        max_name_length = length;
    }

    states[state_count++] = record;
    return true;
}

bool help_register_bool(const char *name, bool (*getter)(void)) {
    return help_register_state((help_state_record_t){
        .name = name,
        .type = HELP_STATE_BOOL,
        .getter.get_bool = getter
    });
}

bool help_register_long(const char *name, const char *format, long (*getter)(void)) {
    return help_register_state((help_state_record_t){
        .name = name,
        .format = format,
        .type = HELP_STATE_LONG,
        .getter.get_long = getter
    });
}

bool help_register_ulong(const char *name, const char *format, unsigned long (*getter)(void)) {
    return help_register_state((help_state_record_t){
        .name = name,
        .format = format,
        .type = HELP_STATE_ULONG,
        .getter.get_ulong = getter
    });
}

bool help_register_string(const char *name, const char *(*getter)(void)) {
    return help_register_state((help_state_record_t){
        .name = name,
        .type = HELP_STATE_STRING,
        .getter.get_string = getter
    });
}

void help_cancel(void) {
    report = REPORT_IDLE;
}

static void start_report(report_type_t type) {
    if (report != REPORT_IDLE) {
        help_cancel();
        return;
    }

    report = type;
    header_pending = true;
    record_index = 0;
    segment_count = 0;
    segment_index = 0;
    segment_offset = 0;
    last_char_at = timer_read32();
}

static void append_segment(const char *text, size_t length, bool in_progmem) {
    segments[segment_count++] = (segment_t){text, length, in_progmem};
}

static void append_text(const char *text) {
    append_segment(text, strlen(text), false);
}

static void append_progmem(const char *text) {
    append_segment(text, strlen_P(text), true);
}

static void append_spaces(size_t count) {
    append_segment(NULL, count, false);
}

static const char *format_value(const help_state_record_t *record) {
    int length;

    switch (record->type) {
        case HELP_STATE_BOOL:
            return record->getter.get_bool() ? "true" : "false";
        case HELP_STATE_LONG:
            length = snprintf(value_buffer, sizeof(value_buffer),
                              record->format ? record->format : "%ld", record->getter.get_long());
            break;
        case HELP_STATE_ULONG:
            length = snprintf(value_buffer, sizeof(value_buffer),
                              record->format ? record->format : "%lu", record->getter.get_ulong());
            break;
        case HELP_STATE_STRING: {
            const char *value = record->getter.get_string();
            return value ? value : "?";
        }
        default:
            return "?";
    }

    return length < 0 || (size_t) length >= sizeof(value_buffer) ? "?" : value_buffer;
}

static bool prepare_line(void) {
    segment_count = 0;
    segment_index = 0;
    segment_offset = 0;

    append_text(HELP_LINE_PREFIX);

    if (header_pending) {
        append_text(report == REPORT_KEYS ? "Keyboard shortcuts" : "Keyboard state");
        header_pending = false;
    } else if (report == REPORT_KEYS && record_index < key_count) {
        const help_key_record_t *record = &keys[record_index++];
        append_progmem(record->shortcut);
        append_spaces(max_shortcut_length + 1 - strlen_P(record->shortcut));
        append_progmem(record->description);
    } else if (report == REPORT_STATE && record_index < state_count) {
        const help_state_record_t *record = &states[record_index++];
        append_text(record->name);
        append_text(":");
        append_spaces(max_name_length + 1 - strlen(record->name));
        append_text(format_value(record));
    } else {
        return false;
    }

    append_segment("\n", 1, false);
    return true;
}

static bool next_char(char *result) {
    for (;;) {
        if (segment_index == segment_count && !prepare_line()) {
            return false;
        }

        const segment_t *segment = &segments[segment_index];
        if (segment_offset == segment->length) {
            ++segment_index;
            segment_offset = 0;
            continue;
        }

        if (!segment->text) {
            *result = ' ';
        } else if (segment->in_progmem) {
            *result = (char) pgm_read_byte(segment->text + segment_offset);
        } else {
            *result = segment->text[segment_offset];
        }

        if ((unsigned char) *result < 32 || (unsigned char) *result > 126) {
            if (!(segment_index == segment_count - 1 && *result == '\n')) {
                *result = '?';
            }
        }

        ++segment_offset;
        return true;
    }
}

static bool input_is_idle(void) {
    if (get_mods() || get_weak_mods()) {
        return false;
    }

#ifndef NO_ACTION_ONESHOT
    if (get_oneshot_mods() || get_oneshot_locked_mods()) {
        return false;
    }
#endif

    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        if (matrix_get_row(row)) {
            return false;
        }
    }

    return true;
}

static char compensate_caps_lock(char character) {
    if (host_keyboard_led_state().caps_lock) {
        if (character >= 'a' && character <= 'z') return character - 'a' + 'A';
        if (character >= 'A' && character <= 'Z') return character - 'A' + 'a';
    }
    return character;
}

bool pre_process_record_help(uint16_t keycode, keyrecord_t *record) {
    if (keycode == KC_ESC && record->event.pressed) {
        help_cancel();
    }
    return pre_process_record_help_kb(keycode, record);
}

bool process_record_help(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_help_kb(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case HELP_KEYS:
            if (record->event.pressed) start_report(REPORT_KEYS);
            return false;
        case HELP_STATE:
            if (record->event.pressed) start_report(REPORT_STATE);
            return false;
        default:
            return true;
    }
}

void housekeeping_task_help(void) {
    housekeeping_task_help_kb();

    if (report == REPORT_IDLE || !input_is_idle() || timer_elapsed32(last_char_at) < HELP_CHAR_INTERVAL_MS) {
        return;
    }

    char character;
    if (!next_char(&character)) {
        help_cancel();
        return;
    }

    send_char_with_delay(compensate_caps_lock(character), HELP_TAP_DELAY_MS);
    last_char_at = timer_read32();
}

void suspend_power_down_help(void) {
    help_cancel();
    suspend_power_down_help_kb();
}

void suspend_wakeup_init_help(void) {
    help_cancel();
    suspend_wakeup_init_help_kb();
}

long help_get_active_layer(void) {
#ifndef NO_ACTION_LAYER
    return get_highest_layer(layer_state | default_layer_state);
#else
    return get_highest_layer(default_layer_state);
#endif
}

long help_get_default_layer(void) {
    return get_highest_layer(default_layer_state);
}

unsigned long help_get_layer_mask(void) {
#ifndef NO_ACTION_LAYER
    return (unsigned long) layer_state;
#else
    return 0;
#endif
}

bool help_get_caps_lock(void) {
    return host_keyboard_led_state().caps_lock;
}

bool help_get_num_lock(void) {
    return host_keyboard_led_state().num_lock;
}

bool help_get_debug_enabled(void) {
    return debug_enable;
}

#ifdef NKRO_ENABLE
bool help_get_nkro_enabled(void) {
    return keymap_config.nkro;
}
#endif

#ifdef RGB_MATRIX_ENABLE
bool help_get_rgb_enabled(void) {
    return rgb_matrix_is_enabled() != 0;
}

long help_get_rgb_mode(void) {
    return rgb_matrix_get_mode();
}

long help_get_rgb_brightness(void) {
    return rgb_matrix_get_val();
}
#endif

