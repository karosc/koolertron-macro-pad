// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "color.h"

enum layer_names { WINDOWS, VS_CODE, EXCEL };

// Each row reads left to right as viewed from above the pad.
// A cell accepts a QMK color such as {RGB_RED} or a custom {red, green, blue}.
static const rgb_t layer_colors[][MATRIX_ROWS][MATRIX_COLS] = {
    [WINDOWS] = {
        {{RGB_ORANGE}, {RGB_ORANGE}, {RGB_ORANGE}},
        {{RGB_ORANGE}, {RGB_ORANGE}, {RGB_ORANGE}},
        {{RGB_ORANGE}, {RGB_ORANGE}, {RGB_ORANGE}},
    },
    [VS_CODE] = {
        {{RGB_WHITE}, {RGB_BLUE},  {RGB_WHITE}},
        {{RGB_BLUE},  {RGB_ORANGE}, {RGB_BLUE}},
        {{RGB_WHITE}, {RGB_BLUE},  {RGB_WHITE}},
    },
    [EXCEL] = {
        {{RGB_GREEN}, {RGB_GREEN}, {RGB_GREEN}},
        {{RGB_GREEN}, {RGB_GREEN}, {RGB_GREEN}},
        {{RGB_GREEN}, {RGB_GREEN}, {RGB_GREEN}},
    },
};
