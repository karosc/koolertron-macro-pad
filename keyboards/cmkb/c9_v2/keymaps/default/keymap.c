// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum layer_names { BASE, VS_CODE };

enum editor_keys {
    EDITOR_UP = QK_KB_0,
    EDITOR_LEFT,
    EDITOR_RIGHT,
    EDITOR_DOWN
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_ortho_3x3(
        UG_PREV, UG_NEXT, UG_TOGG,
        KC_4,    LT(VS_CODE, KC_5), KC_6,
        KC_1,    KC_2,    KC_3
    ),
    [VS_CODE] = LAYOUT_ortho_3x3(
        _______,     EDITOR_UP,   _______,
        EDITOR_LEFT, _______,     EDITOR_RIGHT,
        _______,     EDITOR_DOWN, _______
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

#define EDITOR_DOUBLE_TAP_MS 200

static uint8_t pending_arrow = KC_NO;
static uint16_t first_press_time;

static void send_editor_chord(uint8_t arrow, bool move) {
    tap_code16(C(KC_K));
    tap_code16(move ? A(arrow) : C(arrow));
}

static void finish_single_tap(void) {
    if (pending_arrow != KC_NO) {
        send_editor_chord(pending_arrow, false);
        pending_arrow = KC_NO;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static const uint8_t arrows[] = {KC_UP, KC_LEFT, KC_RIGHT, KC_DOWN};
    bool editor_key = keycode >= EDITOR_UP && keycode <= EDITOR_DOWN;
    if (!record->event.pressed) {
        return !editor_key;
    }
    if (!editor_key) {
        finish_single_tap();
        return true;
    }

    uint8_t arrow = arrows[keycode - EDITOR_UP];
    if (pending_arrow == arrow && timer_elapsed(first_press_time) < EDITOR_DOUBLE_TAP_MS) {
        pending_arrow = KC_NO;
        send_editor_chord(arrow, true);
    } else {
        finish_single_tap();
        pending_arrow = arrow;
        first_press_time = timer_read();
    }
    return false;
}

void matrix_scan_user(void) {
    if (pending_arrow != KC_NO && timer_elapsed(first_press_time) >= EDITOR_DOUBLE_TAP_MS) {
        finish_single_tap();
    }
}
