// SPDX-License-Identifier: GPL-2.0-or-later
#include "../default/keymap.c"

#include "dynamic_keymap.h"
#include "send_string.h"

// Each direction uses two consecutive Vial macros, focus followed by move.
#define EDITOR_MACROS(arrow) \
    SS_LCTL(SS_TAP(X_K)) SS_LCTL(SS_TAP(arrow)) "\0" \
    SS_LCTL(SS_TAP(X_K)) SS_LALT(SS_TAP(arrow))

static const char editor_macros[] =
    EDITOR_MACROS(X_UP)    "\0"
    EDITOR_MACROS(X_LEFT)  "\0"
    EDITOR_MACROS(X_RIGHT) "\0"
    EDITOR_MACROS(X_DOWN)  "\0"
    SS_LCTL(SS_TAP(X_K)) SS_LCTL(SS_LALT(SS_TAP(X_T))) "\0"
    SS_LCTL(SS_TAP(X_K)) SS_LCTL(SS_LALT(SS_TAP(X_R)));

void dynamic_keymap_macro_reset_user(void) {
    dynamic_keymap_macro_set_buffer(0, sizeof(editor_macros), (uint8_t *)editor_macros);
}

void dynamic_keymap_reset_user(void) {
    for (uint8_t i = 0; i < EDITOR_DIRECTION_COUNT; i++) {
        uint16_t focus = QK_MACRO_0 + 2 * i;
        vial_tap_dance_entry_t entry = {
            .on_tap = focus,
            .on_double_tap = focus + 1,
            .custom_tapping_term = 200
        };
        dynamic_keymap_set_tap_dance(i, &entry);
    }
    vial_tap_dance_entry_t split = {
        .on_tap = QK_MACRO_8,
        .on_double_tap = QK_MACRO_9,
        .custom_tapping_term = 200
    };
    dynamic_keymap_set_tap_dance(EDITOR_SPLIT_DANCE, &split);

    for (uint8_t i = 0; i < ARRAY_SIZE(excel_pairs); ++i) {
        vial_tap_dance_entry_t entry = {
            .on_tap = excel_pairs[i].tap,
            .on_double_tap = excel_pairs[i].double_tap,
            .custom_tapping_term = 200
        };
        dynamic_keymap_set_tap_dance(FILTER_DANCE + i, &entry);
    }
}

// Vial's editable entries handle two taps. The firmware entries below handle three.
tap_dance_action_t vial_extra_tap_dance_actions[VIAL_EXTRA_TAP_DANCE_ENTRIES] = {
    [SORT_DANCE - VIAL_TAP_DANCE_ENTRIES] = ACTION_TAP_DANCE_FN(sort_finished),
    [EDITOR_LAYOUT_DANCE - VIAL_TAP_DANCE_ENTRIES] = ACTION_TAP_DANCE_FN(editor_layout_finished)
};
