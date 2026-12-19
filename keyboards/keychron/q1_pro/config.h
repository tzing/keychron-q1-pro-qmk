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

#include "eeconfig_kb.h"

/* Turn off effects when suspended */
#define RGB_MATRIX_SLEEP

/* DIP switch for Mac/win OS switch */
#define DIP_SWITCH_PINS { A8 }

#ifdef KC_BLUETOOTH_ENABLE
/* Hardware configuration */
#    define BT_MODE_SELECT_PIN C15
/* A15 uses EXTI15 for matrix wake. Poll C15 when awake, as on the original board. */
#    define BT_MODE_SELECT_NO_WAKE

#    define CKBT51_RESET_PIN A9
#    define KEYCHRON_BATTERY_REPORT_ENABLE
#    define MCU_TO_WIRELESS_INT_PIN A5
#    define WIRELESS_TO_MCU_INT_PIN A6

#    define USB_POWER_SENSE_PIN B1
#    define USB_POWER_CONNECTED_LEVEL 0

#    define HOST_DEVICES_COUNT 3
#    define WIRELESS_NKRO_ENABLE

#    if defined(RGB_MATRIX_ENABLE)

#        define SNLED27351_SDB_PIN C14

/* Retain the Q1 Pro cutoff and voltage compensation for the SNLED27351. */
#        undef RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL
#        define RGB_MATRIX_BRIGHTNESS_TURN_OFF_VAL 32
#        define VOLTAGE_TRIM_LED_MATRIX 60

#        define BT_INDCATION_LED_MATRIX_LIST \
            { 16, 17, 18 }

#        define BAT_LEVEL_LED_LIST \
            { 16, 17, 18, 19, 20, 21, 22, 23, 24, 25 }

/* Backlit disable timeout when keyboard is disconnected(unit: second) */
#        define DISCONNECTED_BACKLIGHT_DISABLE_TIMEOUT 40

/* Backlit disable timeout when keyboard is connected(unit: second) */
#        define CONNECTED_BACKLIGHT_DISABLE_TIMEOUT 600
#    endif

/* Keep USB connection in Bluetooth mode */
#    define KEEP_USB_CONNECTION_IN_WIRELESS_MODE

#endif

/* Emulated EEPROM configuration */
#define WEAR_LEVELING_LOGICAL_SIZE 2048
#define WEAR_LEVELING_BACKING_SIZE (WEAR_LEVELING_LOGICAL_SIZE * 2)
#define DYNAMIC_KEYMAP_EEPROM_MAX_ADDR 2047

/* Encoder Configuration */
#ifdef ENCODER_ENABLE
#    define ENCODER_DEFAULT_POS 0x3
#endif

/* Factory test keys */
#define FN_KEY_1 MO(1)
#define FN_KEY_2 MO(3)
#define BL_TRIG_KEY KC_END

#define INVERT_OS_SWITCH_STATE
