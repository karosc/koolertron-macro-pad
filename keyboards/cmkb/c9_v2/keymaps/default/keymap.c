// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum layer_names { BASE, VS_CODE };

enum editor_keys {
    EDITOR_UP,
    EDITOR_LEFT,
    EDITOR_RIGHT,
    EDITOR_DOWN,
    EDITOR_DIRECTION_COUNT
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_ortho_3x3(
        UG_PREV, UG_NEXT, UG_TOGG,
        KC_4,    LT(VS_CODE, KC_5), KC_6,
        KC_1,    KC_2,    KC_3
    ),
    [VS_CODE] = LAYOUT_ortho_3x3(
        _______,         TD(EDITOR_UP),   _______,
        TD(EDITOR_LEFT), _______,         TD(EDITOR_RIGHT),
        _______,         TD(EDITOR_DOWN), _______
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

#ifndef VIAL_ENABLE
static void editor_dance_finished(tap_dance_state_t *state, void *user_data) {
    uint8_t arrow = (uintptr_t)user_data;
    tap_code16(C(KC_K));
    tap_code16(state->count == 1 ? C(arrow) : A(arrow));
}

#define EDITOR_DANCE(arrow) { .fn.on_dance_finished = editor_dance_finished, .user_data = (void *)(uintptr_t)(arrow) }

tap_dance_action_t tap_dance_actions[] = {
    [EDITOR_UP]    = EDITOR_DANCE(KC_UP),
    [EDITOR_LEFT]  = EDITOR_DANCE(KC_LEFT),
    [EDITOR_RIGHT] = EDITOR_DANCE(KC_RIGHT),
    [EDITOR_DOWN]  = EDITOR_DANCE(KC_DOWN)
};
#endif
