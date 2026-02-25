//  Copyright 2023 NaturalZh (@NaturalZh)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum custom_keycodes {
    ORGB = SAFE_RANGE,
};

// Blink counter for mode indication
static uint8_t blink_count = 0;
static bool blink_on = false;
static uint32_t blink_timer = 0;
static bool is_blinking = false;

void keyboard_post_init_user(void) {
    // Set default to VIA mode
    is_orgb_mode = false;
}

void matrix_scan_user(void) {
    // Handle blinking animation
    if (is_blinking && blink_count > 0) {
        if (timer_elapsed32(blink_timer) > 150) {
            blink_timer = timer_read32();
            blink_on = !blink_on;
            if (!blink_on) {
                blink_count--;
            }
            if (blink_count == 0) {
                is_blinking = false;
            }
        }
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Blink spacebar keys when switching modes
    if (is_blinking && blink_on) {
        // Spacebar LED indices (from q2.c LED mapping - indices around 81-83 area for bottom row)
        // These are approximate - the space keys are in the bottom row
        for (uint8_t i = led_min; i < led_max; i++) {
            // Flash all keys briefly with mode color
            if (is_orgb_mode) {
                rgb_matrix_set_color(i, 0, 255, 0);  // Green = OpenRGB mode
            } else {
                rgb_matrix_set_color(i, 0, 0, 255);  // Blue = VIA mode
            }
        }
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == ORGB && record->event.pressed) {
        is_orgb_mode = !is_orgb_mode;
        // Start blinking animation
        blink_count = 3;  // Blink 3 times
        blink_on = true;
        blink_timer = timer_read32();
        is_blinking = true;
        return false;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [0] = LAYOUT_all(
         KC_ESC,              KC_F1,    KC_F2,    KC_F3,    KC_F4,       KC_F5,    KC_F6,      KC_F7,    KC_F8,       KC_F9,      KC_F10,              KC_F11,   KC_F12,   KC_MUTE,
         KC_GRV,     KC_1,     KC_2,     KC_3,     KC_4,     KC_5,        KC_6,     KC_7,       KC_8,     KC_9,        KC_0,     KC_MINS,   KC_EQL,   KC_BSPC,   KC_HOME,
         KC_TAB,     KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,        KC_Y,     KC_U,       KC_I,     KC_O,        KC_P,     KC_LBRC,  KC_RBRC,   KC_BSLS,    KC_DEL,
        KC_CAPS,     KC_A,     KC_S,     KC_D,     KC_F,     KC_G,        KC_H,     KC_J,       KC_K,     KC_L,     KC_SCLN,     KC_QUOT,              KC_ENT,   KC_PGUP,
        KC_LSFT,     KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,        KC_N,     KC_M,    KC_COMM,   KC_DOT,     KC_SLSH,     KC_RSFT,     KC_UP,
        KC_LCTL,  KC_LGUI,  KC_LALT,             KC_SPC,   KC_SPC,      KC_SPC,                        KC_RALT,       MO(1),     KC_RCTL,  KC_LEFT,   KC_DOWN,   KC_RGHT
    ),

    [1] = LAYOUT_all(
        ORGB,             KC_F14,   KC_F15, G(KC_TAB),  KC_WSCH,  G(C(KC_S)), LSG(KC_S),   KC_MPRV,  KC_MPLY,    KC_MNXT,      KC_MUTE,  KC_VOLD,  KC_VOLU,   KC_PAUS,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,    _______,  _______,    RM_TOGG,     RM_PREV,   RM_NEXT,   KC_DEL,    KC_INS,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,   _______,  _______,    _______,      _______,  _______,  _______,   KC_HOME,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,   _______,  _______,    _______,      _______,            _______,   KC_END,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,   _______,  _______,    _______,      _______,            RM_VALU,
        _______,  _______,  _______,            _______,  _______,     _______,                        _______,    _______,      _______,  RM_SPDD,  RM_VALD,   RM_SPDU
    ),
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(C(MS_WHLD), C(MS_WHLU)), ENCODER_CCW_CW(G(C(KC_LEFT)),G(C(KC_RGHT))) },
    [1] = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_HUED, RM_HUEU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU), ENCODER_CCW_CW(RM_SATD, RM_SATU) }
};
#endif
