// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_3x3(
        UG_PREV, UG_NEXT, UG_TOGG,
        KC_4,    KC_5,    KC_6,
        KC_1,    KC_2,    KC_3
    ),
    [1] = LAYOUT_ortho_3x3(
        UG_PREV, UG_NEXT, UG_TOGG,
        KC_4,    KC_5,    KC_6,
        KC_1,    KC_2,    KC_3
    ),
    [2] = LAYOUT_ortho_3x3(
        _______, _______, _______,
        _______, _______, _______,
        _______, _______, _______
    ),
    [3] = LAYOUT_ortho_3x3(
        _______, _______, _______,
        _______, _______, _______,
        _______, _______, _______
    )
};
