// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#define DYNAMIC_KEYMAP_LAYER_COUNT 3

// Bootmagic uses the middle-right key.
#define BOOTMAGIC_ROW 1
#define BOOTMAGIC_COLUMN 2

// 128 KiB flash, final 8 KiB backing 4 KiB logical EEPROM.
// The linker script reserves exactly the same range, 0x0801E000..0x0801FFFF.
#define WEAR_LEVELING_BACKING_SIZE 8192
#define WEAR_LEVELING_LOGICAL_SIZE 4096
#define WEAR_LEVELING_EFL_FLASH_SIZE (128 * 1024)
#define WEAR_LEVELING_EFL_FIRST_SECTOR 120

// PA8 drives the GRB LED chain via TIM1 channel 1.
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_CUSTOM_LAYER_COLORS
#define RGB_MATRIX_LED_COUNT 9
#define WS2812_PWM_DRIVER PWMD1
#define WS2812_PWM_CHANNEL 1
#define WS2812_PWM_DMA_STREAM STM32_DMA1_STREAM5
#define WS2812_PWM_DMA_CHANNEL 5
#define WS2812_BYTE_ORDER WS2812_BYTE_ORDER_GRB
#define WS2812_TIMING 1250
#define WS2812_T0H 350
#define WS2812_T1H 900

// The inherited board disables JTAG and retains SWD, freeing A15 for scanning.
