// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

#include "layers.h"

enum editor_keys {
    EDITOR_UP,
    EDITOR_LEFT,
    EDITOR_RIGHT,
    EDITOR_DOWN,
    EDITOR_DIRECTION_COUNT,
    FILTER_DANCE = EDITOR_DIRECTION_COUNT,
    FORMAT_DANCE,
    COLUMN_DANCE,
    EDITOR_SPLIT_DANCE,
#ifdef VIAL_ENABLE
    SORT_DANCE = VIAL_TAP_DANCE_ENTRIES,
#else
    SORT_DANCE,
#endif
    EDITOR_LAYOUT_DANCE
};

// Keep this order aligned with the Custom keycodes in vial.json.
enum excel_commands {
    XL_DUPLICATES = QK_KB_0, XL_NEW_WINDOW, XL_FREEZE, XL_FILTER,
    XL_CLEAR_FILTERS, XL_WRAP, XL_MERGE, XL_COLUMNS, XL_DELETE,
    XL_CUSTOM_SORT, XL_SORT_ASC, XL_SORT_DESC
};

// Letter keys are tapped in order after a separate tap of left Alt.
static const uint8_t ribbon_keys[][4] = {
    [XL_DUPLICATES - XL_DUPLICATES] = {KC_H, KC_L, KC_H, KC_D},
    [XL_NEW_WINDOW - XL_DUPLICATES] = {KC_W, KC_N},
    [XL_FREEZE - XL_DUPLICATES] = {KC_W, KC_F, KC_F},
    [XL_FILTER - XL_DUPLICATES] = {KC_A, KC_T},
    [XL_CLEAR_FILTERS - XL_DUPLICATES] = {KC_A, KC_C},
    [XL_WRAP - XL_DUPLICATES] = {KC_H, KC_W},
    [XL_MERGE - XL_DUPLICATES] = {KC_H, KC_M, KC_M},
    [XL_COLUMNS - XL_DUPLICATES] = {KC_A, KC_E},
    [XL_CUSTOM_SORT - XL_DUPLICATES] = {KC_A, KC_S, KC_S},
    [XL_SORT_ASC - XL_DUPLICATES] = {KC_A, KC_S, KC_A},
    [XL_SORT_DESC - XL_DUPLICATES] = {KC_A, KC_S, KC_D}
};

static const struct { uint16_t tap, double_tap; } excel_pairs[] = {
    [FILTER_DANCE - FILTER_DANCE] = {XL_FILTER, XL_CLEAR_FILTERS},
    [FORMAT_DANCE - FILTER_DANCE] = {XL_WRAP, XL_MERGE},
    [COLUMN_DANCE - FILTER_DANCE] = {XL_COLUMNS, XL_DELETE}
};

static void send_excel_command(uint16_t command) {
    if (command == XL_DELETE) {
        tap_code16_delay(C(KC_MINUS), 10);
        return;
    }
    const uint8_t *keys = ribbon_keys[command - XL_DUPLICATES];
    tap_code16_delay(KC_LALT, 10);
    for (uint8_t i = 0; i < sizeof(ribbon_keys[0]) && keys[i]; ++i) {
        wait_ms(10);
        tap_code16_delay(keys[i], 10);
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode < XL_DUPLICATES || keycode > XL_SORT_DESC) {
        return true;
    }
    if (record->event.pressed) {
        send_excel_command(keycode);
    }
    return false;
}

static void sort_finished(tap_dance_state_t *state, void *user_data) {
    static const uint16_t sorts[] = {XL_CUSTOM_SORT, XL_SORT_ASC, XL_SORT_DESC};
    if (state->count >= 1 && state->count <= ARRAY_SIZE(sorts)) {
        send_excel_command(sorts[state->count - 1]);
    }
}

static void editor_layout_finished(tap_dance_state_t *state, void *user_data) {
    static const uint16_t shortcuts[] = {LCA(KC_1), LCA(KC_2), LCA(KC_3)};
    if (state->count >= 1 && state->count <= ARRAY_SIZE(shortcuts)) {
        tap_code16(shortcuts[state->count - 1]);
    }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WINDOWS] = LAYOUT_ortho_3x3(
        G(S(KC_S)), C(S(KC_ESC)), G(KC_D),
        G(KC_E),    G(KC_TAB),    A(KC_TAB),
        TO(EXCEL),  G(A(KC_K)),   TO(VS_CODE)
    ),
    [VS_CODE] = LAYOUT_ortho_3x3(
        TD(EDITOR_SPLIT_DANCE), TD(EDITOR_UP), _______,
        TD(EDITOR_LEFT), TD(EDITOR_LAYOUT_DANCE), TD(EDITOR_RIGHT),
        TO(WINDOWS),        TD(EDITOR_DOWN), TO(EXCEL)
    ),
    [EXCEL] = LAYOUT_ortho_3x3(
        XL_DUPLICATES,    TD(SORT_DANCE),   XL_NEW_WINDOW,
        TD(FILTER_DANCE), TD(FORMAT_DANCE), XL_FREEZE,
        TO(VS_CODE),      TD(COLUMN_DANCE), TO(WINDOWS)
    )
};

void keyboard_post_init_user(void) {
    rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_LAYER_COLORS);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    if (get_highest_layer(state) != get_highest_layer(layer_state)) {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_LAYER_COLORS);
    }
    return state;
}

#ifndef VIAL_ENABLE
static void editor_dance_finished(tap_dance_state_t *state, void *user_data) {
    uint8_t arrow = (uintptr_t)user_data;
    tap_code16(C(KC_K));
    tap_code16(state->count == 1 ? C(arrow) : A(arrow));
}

static void editor_split_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1 || state->count == 2) {
        tap_code16(C(KC_K));
        tap_code16(state->count == 1 ? LCA(KC_T) : LCA(KC_R));
    }
}

static void excel_pair_finished(tap_dance_state_t *state, void *user_data) {
    uint8_t pair = (uintptr_t)user_data;
    if (state->count == 1) {
        send_excel_command(excel_pairs[pair].tap);
    } else if (state->count == 2) {
        send_excel_command(excel_pairs[pair].double_tap);
    }
}

#define EXCEL_PAIR(dance) { .fn.on_dance_finished = excel_pair_finished, .user_data = (void *)(uintptr_t)((dance) - FILTER_DANCE) }
#define EDITOR_DANCE(arrow) { .fn.on_dance_finished = editor_dance_finished, .user_data = (void *)(uintptr_t)(arrow) }

tap_dance_action_t tap_dance_actions[] = {
    [EDITOR_UP]    = EDITOR_DANCE(KC_UP),
    [EDITOR_LEFT]  = EDITOR_DANCE(KC_LEFT),
    [EDITOR_RIGHT] = EDITOR_DANCE(KC_RIGHT),
    [EDITOR_DOWN]  = EDITOR_DANCE(KC_DOWN),
    [FILTER_DANCE] = EXCEL_PAIR(FILTER_DANCE),
    [FORMAT_DANCE] = EXCEL_PAIR(FORMAT_DANCE),
    [COLUMN_DANCE] = EXCEL_PAIR(COLUMN_DANCE),
    [EDITOR_SPLIT_DANCE] = ACTION_TAP_DANCE_FN(editor_split_finished),
    [SORT_DANCE]   = ACTION_TAP_DANCE_FN(sort_finished),
    [EDITOR_LAYOUT_DANCE] = ACTION_TAP_DANCE_FN(editor_layout_finished)
};
#endif
