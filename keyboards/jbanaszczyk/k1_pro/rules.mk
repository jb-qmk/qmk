# Enter lower-power sleep mode when on the ChibiOS idle thread
OPT_DEFS += -DCORTEX_ENABLE_WFI_IDLE=TRUE

SRC += matrix.c

KEYCHRON_BT_MODULE = ckbt51
include keyboards/jbanaszczyk/common/bluetooth/bluetooth.mk
