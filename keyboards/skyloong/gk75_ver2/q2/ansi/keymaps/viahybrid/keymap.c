//  Copyright 2023 NaturalZh (@NaturalZh)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "print.h"
#include "features/socd_cleaner.h"

enum custom_keycodes {
    ORGB = SAFE_RANGE,
    SOCD_TOGGLE,
};

// SOCD Cleaner instances for WASD gaming keys
socd_cleaner_t socd_v = {{KC_W, KC_S}, SOCD_CLEANER_LAST};
socd_cleaner_t socd_h = {{KC_A, KC_D}, SOCD_CLEANER_LAST};

// WASD LED indices (from q2.c LED mapping)
#define LED_W 30
#define LED_A 44
#define LED_S 45
#define LED_D 46

// Blink counter for mode indication (OpenRGB/VIA toggle)
static uint8_t blink_count = 0;
static bool blink_on = false;
static uint32_t blink_timer = 0;
static bool is_blinking = false;

// SOCD blink state
static uint8_t socd_blink_count = 0;
static bool socd_blink_on = false;
static uint32_t socd_blink_timer = 0;
static bool socd_is_blinking = false;

// Store previous RGB mode to restore when leaving OpenRGB mode
static uint8_t saved_rgb_mode = 0;

extern uint8_t is_orgb_mode;

void keyboard_post_init_user(void) {
    // Set default to OpenRGB mode (required for OpenRGB detection)
    is_orgb_mode = true;
    
    // Save current mode and switch to OpenRGB Direct mode
    saved_rgb_mode = rgb_matrix_get_mode();
    
    // Set to OpenRGB Direct mode (mode 1) - disables all other effects
    rgb_matrix_mode_noeeprom(RGB_MATRIX_OPENRGB_DIRECT);
    
#ifdef CONSOLE_ENABLE
    print("GK75: OpenRGB mode enabled, RGB effects disabled\n");
#endif
}

void matrix_scan_user(void) {
    // Handle OpenRGB/VIA blinking animation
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
    
    // Handle SOCD toggle blinking animation
    if (socd_is_blinking && socd_blink_count > 0) {
        if (timer_elapsed32(socd_blink_timer) > 150) {
            socd_blink_timer = timer_read32();
            socd_blink_on = !socd_blink_on;
            if (!socd_blink_on) {
                socd_blink_count--;
            }
            if (socd_blink_count == 0) {
                socd_is_blinking = false;
            }
        }
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Blink spacebar keys when switching OpenRGB/VIA modes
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
    
    // Blink WASD keys when toggling SOCD
    if (socd_is_blinking && socd_blink_on) {
        if (socd_cleaner_enabled) {
            // Green = SOCD enabled
            rgb_matrix_set_color(LED_W, 0, 255, 0);
            rgb_matrix_set_color(LED_A, 0, 255, 0);
            rgb_matrix_set_color(LED_S, 0, 255, 0);
            rgb_matrix_set_color(LED_D, 0, 255, 0);
        } else {
            // Red = SOCD disabled
            rgb_matrix_set_color(LED_W, 255, 0, 0);
            rgb_matrix_set_color(LED_A, 255, 0, 0);
            rgb_matrix_set_color(LED_S, 255, 0, 0);
            rgb_matrix_set_color(LED_D, 255, 0, 0);
        }
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Handle SOCD_TOGGLE custom keycode
    switch (keycode) {
        case SOCD_TOGGLE:
            if (record->event.pressed) {
                socd_cleaner_enabled = !socd_cleaner_enabled;
                // Start WASD blinking animation
                socd_blink_count = 3;  // Blink 3 times
                socd_blink_on = true;
                socd_blink_timer = timer_read32();
                socd_is_blinking = true;
            }
            return false;
    }

    // Process SOCD cleaner for WASD keys
    if (!process_socd_cleaner(keycode, record, &socd_v)) { 
        return false; 
    }
    if (!process_socd_cleaner(keycode, record, &socd_h)) { 
        return false; 
    }
    
    // Block ALL RGB keys when in OpenRGB mode to prevent interference
    if (is_orgb_mode) {
        switch (keycode) {
            case RM_TOGG:
            case RM_NEXT:
            case RM_PREV:
            case RM_VALU:
            case RM_VALD:
            case RM_HUEU:
            case RM_HUED:
            case RM_SATU:
            case RM_SATD:
            case RM_SPDU:
            case RM_SPDD:
                // Block these keys - do nothing
                return false;
        }
    }
    
    if (keycode == ORGB && record->event.pressed) {
        is_orgb_mode = !is_orgb_mode;
        
        if (is_orgb_mode) {
            // Entering OpenRGB mode - save current mode and switch to Direct
            saved_rgb_mode = rgb_matrix_get_mode();
            rgb_matrix_mode_noeeprom(RGB_MATRIX_OPENRGB_DIRECT);
#ifdef CONSOLE_ENABLE
            print("GK75: Switched to OpenRGB mode - RGB keys disabled\n");
#endif
        } else {
            // Leaving OpenRGB mode - restore previous RGB effect
            rgb_matrix_mode_noeeprom(saved_rgb_mode);
#ifdef CONSOLE_ENABLE
            print("GK75: Switched to VIA mode, RGB effects restored\n");
#endif
        }
        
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
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,    _______,  _______,    RM_TOGG,     RM_PREV,   RM_NEXT,   KC_DEL,    KC_END,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,   _______,  _______,    _______,      _______,  _______,  _______,   KC_INS,
        _______,  _______,  _______,  _______,  _______,  _______,     _______,   _______,   _______,  _______,    _______,      _______,            _______,   KC_PGDN,
        _______,  _______,  _______,  _______, SOCD_TOGGLE, _______,   _______,   _______,   _______,  _______,    _______,      _______,            RM_VALU,
        _______,  _______,  _______,            _______,  _______,     _______,                        _______,    _______,      _______,  RM_SPDD,  RM_VALD,   RM_SPDU
    ),
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(C(MS_WHLD), C(MS_WHLU)), ENCODER_CCW_CW(G(C(KC_LEFT)),G(C(KC_RGHT))) },
    [1] = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(RM_HUED, RM_HUEU), ENCODER_CCW_CW(RM_SPDD, RM_SPDU), ENCODER_CCW_CW(RM_SATD, RM_SATU) }
};

// Block encoder RGB controls in OpenRGB mode
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (is_orgb_mode) {
        // In OpenRGB mode, only allow volume control (encoder 0, layer 0)
        // Block all RGB-related encoder actions
        uint8_t layer = get_highest_layer(layer_state);
        if (layer == 1 || index > 0) {
            // Block layer 1 encoders and encoders 1-3 (RGB controls)
            return false;
        }
    }
    return true;  // Allow default encoder behavior
}
#endif
