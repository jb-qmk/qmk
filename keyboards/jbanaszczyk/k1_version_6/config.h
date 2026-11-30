/* Copyright 2025 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma once

/* I2C Driver Configuration */
#define I2C1_SCL_PIN B8
#define I2C1_SDA_PIN B9
#define I2C1_CLOCK_SPEED 400000
#define I2C1_DUTY_CYCLE FAST_DUTY_CYCLE_2
#define I2C1_OPMODE OPMODE_I2C

/* EEPROM Driver Configuration */
#define EXTERNAL_EEPROM_BYTE_COUNT 2048
#define EXTERNAL_EEPROM_PAGE_SIZE 32
#define EXTERNAL_EEPROM_WRITE_TIME 3
#define EXTERNAL_EEPROM_I2C_BASE_ADDRESS 0b10100010

/* SPI Driver Configuration, the bus is shared by the LED drivers and the Bluetooth module */
#define SPI_DRIVER SPIDQ
#define SPI_SCK_PIN A5
#define SPI_MISO_PIN A6
#define SPI_MOSI_PIN A7

/* LED driver shutdown pin */
#define SNLED27351_SDB_PIN B7
#define SNLED27351_SPI_DIVISOR 16

/* Bluetooth module (LKBT51 on SPI) */
#define LKBT51_RESET_PIN C4
#define LKBT51_INT_INPUT_PIN A4
#define LKBT51_INT_OUTPUT_PIN B1

/* Mode switch, low: Bluetooth, high: cable */
#define KEYCHRON_BT_MODE_SELECT_PIN A10

/* Bluetooth indication LED */
#define KEYCHRON_BT_LED_PIN B15
#define KEYCHRON_BT_LED_ON_STATE 0

/* Battery low indication LED, turned off */
#define BAT_LOW_LED_PIN B11
#define BAT_LOW_LED_PIN_ON_STATE 1

/* Power LED, turned off */
#define POWER_LED_PIN A3
#define POWER_LED_PIN_ON_STATE 0

/* Status LED used by users/jbanaszczyk (power-on, macro recording) */
#define INDICATOR_LED_PIN POWER_LED_PIN
#define INDICATOR_LED_ON_STATE POWER_LED_PIN_ON_STATE
