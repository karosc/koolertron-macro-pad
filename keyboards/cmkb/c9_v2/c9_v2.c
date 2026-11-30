// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"

#ifdef RGB_MATRIX_ENABLE
// The middle LED row runs right to left.
led_config_t g_led_config = {
    {
        {0, 1, 2},
        {5, 4, 3},
        {6, 7, 8}
    },
    {
        {0, 0}, {112, 0}, {224, 0},
        {224, 32}, {112, 32}, {0, 32},
        {0, 64}, {112, 64}, {224, 64}
    },
    {4, 4, 4, 4, 4, 4, 4, 4, 4}
};
#endif
