/* Copyright 2023 ~ 2025 @ Keychron (https://www.keychron.com)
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

#define HAL_USE_I2C TRUE
#define HAL_USE_SERIAL TRUE

/* CKBT51 RX queue. The ChibiOS default of 16 bytes fills up in ~0.35 ms at 460800 baud,
 * and must hold a whole packet (up to BT_MODULE_PACKET_MAX_LEN) for bt_module_task(). */
#define SERIAL_BUFFERS_SIZE 128

#include_next <halconf.h>
