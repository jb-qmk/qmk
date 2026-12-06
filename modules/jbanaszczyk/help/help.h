#pragma once

#include <stdbool.h>
#include "progmem.h"

typedef struct {
    const char *shortcut;
    const char *description;
} help_key_record_t;

typedef enum {
    HELP_STATE_BOOL,
    HELP_STATE_LONG,
    HELP_STATE_ULONG,
    HELP_STATE_STRING
} help_state_type_t;

typedef struct {
    const char *name;
    const char *format;
    help_state_type_t type;

    union {
        bool (*get_bool)(void);

        long (*get_long)(void);

        unsigned long (*get_ulong)(void);

        const char *(*get_string)(void);
    } getter;
} help_state_record_t;

bool help_register_key_(help_key_record_t record);

bool help_register_state(help_state_record_t record);

bool help_register_bool(const char *name, bool (*getter)(void));

bool help_register_long(const char *name, const char *format, long (*getter)(void));

bool help_register_ulong(const char *name, const char *format, unsigned long (*getter)(void));

bool help_register_string(const char *name, const char *(*getter)(void));

void help_cancel(void);

#define help_register_key(shortcut_, description_) \
    help_register_key_((help_key_record_t){PSTR(shortcut_), PSTR(description_)})


// ==[ Some helpers ]=========

#include "quantum.h"
#include "version.h"
#include "usb_device_state.h"

bool help_get_debug_enabled(void);

long help_get_active_layer(void);

long help_get_default_layer(void);

unsigned long help_get_layer_mask(void);

bool help_get_caps_lock(void);

bool help_get_num_lock(void);

#ifdef NKRO_ENABLE
bool help_get_nkro_enabled(void);
#endif

static inline bool help_get_debug_matrix(void) { return debug_matrix; }
static inline bool help_get_debug_keyboard(void) { return debug_keyboard; }
static inline bool help_get_debug_mouse(void) { return debug_mouse; }
static inline unsigned long help_get_debug_mask(void) { return debug_config.raw; }

static inline bool help_get_gui_disabled(void) { return keymap_config.no_gui; }
static inline unsigned long help_get_keymap_config(void) { return keymap_config.raw; }

static inline bool help_get_scroll_lock(void) { return host_keyboard_led_state().scroll_lock; }
static inline unsigned long help_get_host_led_mask(void) { return host_keyboard_leds(); }
static inline unsigned long help_get_default_layer_mask(void) { return default_layer_state; }

static inline unsigned long help_get_uptime(void) { return timer_read32() / 1000UL; }

#ifdef DEBUG_MATRIX_SCAN_RATE
static inline unsigned long help_get_matrix_scan_rate(void) { return get_matrix_scan_rate(); }
#endif

#ifdef NKRO_ENABLE
static inline bool help_get_nkro_active(void) { return host_can_send_nkro() && keymap_config.nkro; }
#endif

#ifdef RGB_MATRIX_ENABLE
bool help_get_rgb_enabled(void);
long help_get_rgb_mode(void);
long help_get_rgb_brightness(void);
#ifdef RGB_MATRIX_MODE_NAME_ENABLE
static inline const char *help_get_rgb_mode_name(void) { return rgb_matrix_get_mode_name(rgb_matrix_get_mode()); }
#endif

static inline bool help_get_rgb_suspended(void) { return rgb_matrix_get_suspend_state(); }
static inline bool help_get_rgb_active(void) { return rgb_matrix_is_enabled() && !rgb_matrix_get_suspend_state(); }
static inline long help_get_rgb_hue(void) { return rgb_matrix_get_hue(); }
static inline long help_get_rgb_saturation(void) { return rgb_matrix_get_sat(); }
static inline long help_get_rgb_speed(void) { return rgb_matrix_get_speed(); }
static inline unsigned long help_get_rgb_flags(void) { return rgb_matrix_get_flags(); }
#endif

#ifdef CAPS_WORD_ENABLE
static inline bool help_get_caps_word_active(void) { return is_caps_word_on(); }
#endif

#ifdef AUTOCORRECT_ENABLE
static inline bool help_get_autocorrect_enabled(void) { return autocorrect_is_enabled(); }
#endif

#ifdef AUTO_SHIFT_ENABLE
static inline bool help_get_auto_shift_enabled(void) { return get_autoshift_state(); }
static inline long help_get_auto_shift_timeout(void) { return get_generic_autoshift_timeout(); }
#endif

#ifdef COMBO_ENABLE
static inline bool help_get_combo_enabled(void) { return is_combo_enabled(); }
#endif

#ifdef KEY_OVERRIDE_ENABLE
static inline bool help_get_key_override_enabled(void) { return key_override_is_enabled(); }
#endif

#ifndef NO_ACTION_ONESHOT
static inline bool help_get_oneshot_enabled(void) { return is_oneshot_enabled(); }
#endif

#ifdef BATTERY_ENABLE
static inline long help_get_battery_percent(void) { return battery_get_percent(); }
#endif

#ifdef WPM_ENABLE
static inline long help_get_wpm(void) { return get_current_wpm(); }
#endif

// What is actually flashed
static inline const char *help_get_firmware_version(void) { return QMK_VERSION; }
static inline const char *help_get_build_date(void) { return QMK_BUILDDATE; }
static inline const char *help_get_keyboard_name(void) { return QMK_KEYBOARD; }
static inline const char *help_get_keymap_name(void) { return QMK_KEYMAP; }

// USB link: explains "keyboard works in BIOS only" / "NKRO does not work" cases
static inline const char *help_get_usb_state(void) {
    switch (usb_device_state_get_configure_state()) {
        case USB_DEVICE_STATE_INIT:       return "init";
        case USB_DEVICE_STATE_CONFIGURED: return "configured";
        case USB_DEVICE_STATE_SUSPEND:    return "suspended";
        default:                          return "not initialized";
    }
}

static inline const char *help_get_usb_protocol(void) {
    return usb_device_state_get_protocol() == USB_PROTOCOL_BOOT ? "boot" : "report";
}

#ifdef OS_DETECTION_ENABLE
static inline const char *help_get_host_os(void) {
    switch (detected_host_os()) {
        case OS_LINUX:   return "Linux";
        case OS_WINDOWS: return "Windows";
        case OS_MACOS:   return "macOS";
        case OS_IOS:     return "iOS";
        default:         return "unknown";
    }
}
#endif

#ifdef DYNAMIC_TAPPING_TERM_ENABLE
static inline long help_get_tapping_term(void) { return g_tapping_term; }
#endif

#ifdef SWAP_HANDS_ENABLE
static inline bool help_get_swap_hands(void) { return is_swap_hands_on(); }
#endif
