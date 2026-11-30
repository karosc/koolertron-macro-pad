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
    EDITOR_MACROS(X_DOWN);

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
}
