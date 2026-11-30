// SPDX-License-Identifier: GPL-2.0-or-later
RGB_MATRIX_EFFECT(LAYER_COLORS)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
#include "layers.h"
#include "action_layer.h"

static bool LAYER_COLORS(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    uint8_t value = rgb_matrix_get_val();

    if (layer >= ARRAY_SIZE(layer_colors)) {
        layer = WINDOWS;
    }
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led < led_min || led >= led_max || !HAS_ANY_FLAGS(g_led_config.flags[led], params->flags)) {
                continue;
            }
            rgb_t color = layer_colors[layer][row][col];
            rgb_matrix_set_color(led, color.r * value / 255, color.g * value / 255, color.b * value / 255);
        }
    }
    return rgb_matrix_check_finished_leds(led_max);
}
#endif
