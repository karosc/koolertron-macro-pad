// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include_next <board.h>

// 16 MHz HSE divided by two feeds the 9x PLL.
#undef STM32_HSECLK
#define STM32_HSECLK 16000000U
