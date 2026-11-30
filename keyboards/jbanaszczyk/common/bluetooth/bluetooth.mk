# Bluetooth support for Keychron keyboards with a CKBT51 (UART) or LKBT51 (SPI) module.
#
# Set KEYCHRON_BT_MODULE to `ckbt51` or `lkbt51` and include this file from the
# keyboard's rules.mk.

KEYCHRON_BT_DIR := keyboards/jbanaszczyk/common/bluetooth

BLUETOOTH_ENABLE = yes
BLUETOOTH_DRIVER = custom

# Battery level as measured by the module, see battery_get_percent()
BATTERY_ENABLE = yes
BATTERY_DRIVER = custom

ifeq ($(strip $(KEYCHRON_BT_MODULE)), ckbt51)
    OPT_DEFS += -DKEYCHRON_BT_MODULE_CKBT51
    SRC += $(KEYCHRON_BT_DIR)/ckbt51.c
else ifeq ($(strip $(KEYCHRON_BT_MODULE)), lkbt51)
    OPT_DEFS += -DKEYCHRON_BT_MODULE_LKBT51
    SPI_DRIVER_REQUIRED = yes
    SRC += $(KEYCHRON_BT_DIR)/lkbt51.c
else
    $(call CATASTROPHIC_ERROR,Invalid KEYCHRON_BT_MODULE,KEYCHRON_BT_MODULE="$(KEYCHRON_BT_MODULE)" is not a valid Keychron Bluetooth module)
endif

SRC += $(KEYCHRON_BT_DIR)/keychron_bluetooth.c
VPATH += $(KEYCHRON_BT_DIR)
