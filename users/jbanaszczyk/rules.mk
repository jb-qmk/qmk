# Sources only. Features are enabled in JSON:
#   keyboards/jbanaszczyk/info.json            - common to all keyboards and keymaps
#   keyboards/jbanaszczyk/<kb>/info.json       - hardware specific (e.g. dip_switch)
#   layouts/tkl_ansi/jbanaszczyk/keymap.json   - this keymap only, together with its modules

SRC += jbanaszczyk.c \
    caps.c \
    chat_mode_indicator.c \
    counter_store_test.c \
    dropshift_custom.c \
    rgb_dip_switch.c \
    secrets_integration.c \
    transient_state.c

INTROSPECTION_KEYMAP_C = digraphs.c

RAW_ENABLE = yes

# Allows shared USB descriptors to be used with raw_hid
KEYBOARD_SHARED_EP = yes
