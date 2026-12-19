// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include <stdio.h>

#define LIGHT_VAL 128

static uint16_t held = 0;

enum layers { L_HID, L_MIDI, L_3, L_4 };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [L_HID] = LAYOUT_numpad_4x4(
        KC_F13, KC_F14, KC_F15, KC_F16, 
        KC_F17, KC_F18, KC_F19, KC_F20, 
        KC_F21, KC_F22, KC_F23, KC_F24, 
        C(KC_F13), C(KC_F14), C(KC_F15), C(KC_F16)
    ),

    [L_MIDI] = LAYOUT_numpad_4x4(
        MI_C1, MI_Cs1, MI_D1, MI_Ds1,
        MI_Gs, MI_A, MI_As, MI_B,
        MI_E, MI_F, MI_Fs, MI_G,
        MI_C, MI_Cs, MI_D, MI_Ds
    ),

    [L_3] = LAYOUT_numpad_4x4(
        _______, _______, _______, _______, 
        _______, _______, _______, _______, 
        _______, _______, _______, _______, 
        _______, _______, _______, _______
    ),

    [L_4] = LAYOUT_numpad_4x4(
        _______, _______, _______, _______, 
        _______, _______, _______, _______, 
        _______, _______, _______, _______, 
        _______, _______, _______, _______
    )
};

const uint16_t PROGMEM combo_to_midi[] = {KC_F13, C(KC_F16), COMBO_END};
const uint16_t PROGMEM combo_to_hid[] = {MI_C1, MI_Ds, COMBO_END};

combo_t key_combos[] = {
    COMBO(combo_to_midi, TO(L_MIDI)),
    COMBO(combo_to_hid, TO(L_HID)),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    uint8_t bit = record->event.key.row * 4 + record->event.key.col;
    if (record->event.pressed) {
        held |= (1 << bit);
    } else {
        held &= ~(1 << bit);
    }
    return true;
}

void keyboard_post_init_user(void) {
    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv_noeeprom(0, 0, 0);
}

bool rgb_matrix_indicators_user(void) {
    uint8_t hue = (get_highest_layer(layer_state) == L_MIDI) ? 213 : 170;
    RGB cross = hsv_to_rgb((HSV){hue, 255, LIGHT_VAL});
    RGB center = hsv_to_rgb((HSV){0, 0, LIGHT_VAL});

    for (uint8_t i = 0; i < 16; i++) {
        if (!(held & (1 << i))) continue;
        uint8_t row = i / 4, col = i % 4;
        for (uint8_t n = 0; n < 4; n++) {
            rgb_matrix_set_color(row * 4 + n, cross.r, cross.g, cross.b);
            rgb_matrix_set_color(n * 4 + col, cross.r, cross.g, cross.b);
        }
    }
    for (uint8_t i = 0; i < 16; i++) {
        if (held & (1 << i)) rgb_matrix_set_color(i, center.r, center.g, center.b);
    }
    return false;
}

#ifdef OLED_ENABLE

static const char PROGMEM star_top[16] = {0x00, 0x40, 0xC0, 0xC0, 0xC0, 0xC0, 0xF8, 0xFE, 0xF8, 0xC0, 0xC0, 0xC0, 0xC0, 0x40, 0x00, 0x00};
static const char PROGMEM star_bottom[16] = {0x00, 0x00, 0x00, 0x31, 0x3F, 0x1F, 0x0F, 0x0F, 0x0F, 0x1F, 0x3F, 0x31, 0x00, 0x00, 0x00, 0x00};

bool oled_task_user(void) {
    oled_set_cursor(0, 0);
    oled_write_ln_P(PSTR("SEQUENCER"), false);
    oled_write_ln_P(get_highest_layer(layer_state) == L_MIDI ? PSTR("MIDI     ") : PSTR("HID       "), false);

    uint32_t secs = timer_read32() / 1000;
    char buf[22];
    snprintf(buf, sizeof(buf), "UP %02u:%02u:%02u", (unsigned)(secs / 3600), (unsigned)((secs / 60) % 60), (unsigned)(secs % 60));
    oled_set_cursor(0, 2);
    oled_write(buf, false);

    oled_set_cursor(17, 0);
    oled_write_raw_P(star_top, sizeof(star_top));
    oled_set_cursor(17, 1);
    oled_write_raw_P(star_bottom, sizeof(star_bottom));
    return false;
}
#endif