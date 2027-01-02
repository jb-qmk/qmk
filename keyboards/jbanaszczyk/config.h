#pragma once

/* Which LED the Bluetooth and the Caps Lock indication ask for: an index into the table that every keyboard
 * registers with the led_state_machine module. The tables start with the BT LED (0) and the CAPS LED (1).
 * An indication that asks for another LED, or for one the keyboard does not have, takes a general-purpose slot. */
#define KEYCHRON_BT_LED_STATES_INDEX 0
#define CAPS_LOCK_LED_STATES_INDEX 1

/* Statistics of the autocorrect module survive a power loss */
#define AC_STATS_EEPROM_ENABLE
