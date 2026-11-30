# SNLED27351 LED drivers are connected with SPI, which the core driver does not support
SPI_DRIVER_REQUIRED = yes
SRC += keyboards/jbanaszczyk/common/snled27351_spi.c
VPATH += keyboards/jbanaszczyk/common
