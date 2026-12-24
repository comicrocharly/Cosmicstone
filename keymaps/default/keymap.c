// Copyright 2025 Comicrocharly
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "split_util.h"
#include "bk_pointing_device.h"
#include "breakout.h"

// Trackball custom keycodes
enum custom_keycodes {
    DPI_UP = SAFE_RANGE,
    DPI_DN,
    DPI_RST,
};

void keyboard_post_init_user(void) {
    keymap_config.nkro = true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef BREAKOUT_ENABLE
    // Breakout easter egg: let it claim the key if it wants to.
    if (breakout_on_key_record(keycode, record)) {
        return false;
    }
#endif
   switch (keycode) {

        case DPI_UP:
            if (record->event.pressed) {    
                bkpd_mode_current_cycle_dpi(true);
            }
            return false;
        case DPI_DN:
            if (record->event.pressed) {
                bkpd_mode_current_cycle_dpi(false);
            }
            return false;
        case DPI_RST:
            if (record->event.pressed) {
                bkpd_mode_current_cycle_dpi(false);
                bkpd_mode_current_cycle_dpi(false);
            }
            return false;

        case KC_TAB:
            if (record->event.pressed) {
                if (get_mods() & MOD_BIT(KC_RALT)) {
                    del_mods(MOD_BIT(KC_RALT));
                    add_mods(MOD_BIT(KC_LALT));
                    register_code(KC_TAB);
                    del_mods(MOD_BIT(KC_LALT));
                    add_mods(MOD_BIT(KC_RALT));
                    return false;
                }
            }

    }

    return true;
}

void housekeeping_task_user(void) {
#ifdef BREAKOUT_ENABLE
    // Breakout easter egg (no-op when the game is not running).
    breakout_on_housekeeping();
#endif
}

// - COMBOS 
// QMK layer shortcut: NAV key (held) + K + END.
// KC_END only exists on the NAV layer (pos. DEL), so the combo can only
// fire there — never from other layers by accident.
const uint16_t PROGMEM qmk_combo[] =  {KC_K, KC_END, COMBO_END};

combo_t key_combos[] = {
    COMBO(qmk_combo, TG(4)),
};

#define LSFT_CAPS MT(MOD_LSFT,KC_CAPS)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    //  LAYER 0 - BASE 
    [0] = LAYOUT(
        KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_EQL,
        KC_LSFT,   KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LGUI,   KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_DEL,
        KC_MUTE,   MS_BTN1, KC_LALT, KC_LCTL, KC_SPC,  KC_ENT,  KC_BSPC, KC_RALT, MO(3)
    ),

     // LAYER 1 - MEDIA
    [1] = LAYOUT(
        _______, _______, _______, _______, _______,  _______, _______, KC_1,     KC_2,     KC_3,    KC_0,    _______,
        _______, _______, _______, KC_UP,   _______,  _______, _______, KC_4,     KC_5,     KC_6,    KC_PAST, _______,
        _______, _______, KC_LEFT, KC_DOWN, KC_RIGHT, _______, _______, KC_7,     KC_8,     KC_9,    _______, KC_ENT,
        _______, _______, _______, _______, _______,  _______, _______, KC_MPRV, KC_MPLY, KC_MNXT, _______, _______,
        KC_MPLY, _______, _______, _______, _______,  _______, _______, _______,  _______
    ),

    //  LAYER 2 - GAME 
    [2] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        _______, KC_T,    KC_Q,    KC_W,    KC_E,    KC_R,    _______, _______, _______, _______, _______, _______,
        _______, KC_G,    KC_A,    KC_S,    KC_D,    KC_F,    _______, _______, _______, _______, _______, _______,
        _______, KC_B,    KC_Z,    KC_X,    KC_C,    KC_V,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),

       //  LAYER 3 - NAVIGATION 
    [3] = LAYOUT(
        _______,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        _______,   S(KC_1), S(KC_2), KC_UP,   S(KC_4), S(KC_5), S(KC_6), S(KC_7), S(KC_8), S(KC_9), S(KC_0), KC_F12,
        LSFT_CAPS, KC_GRV,  KC_LEFT, KC_DOWN, KC_RIGHT,TG(2),   KC_PSCR, _______, KC_K,    KC_LBRC, KC_RBRC, KC_HOME,
        _______,   S(KC_3), DRGSCRL, MS_BTN3, SNIPING, _______, _______, TG(1),   _______, _______, KC_BSLS, KC_END,
        DPI_RST,   MS_BTN2, _______, _______, _______, _______, _______, _______, _______ 
    ),

    //  LAYER 4 - QMK 
    [4] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, QK_BOOT, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, QK_CLEAR_EEPROM, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
};

// - ENCODER 
static char encoder_status[16] = "               ";

bool encoder_update_user(uint8_t index, bool clockwise) { 
#ifdef BREAKOUT_ENABLE
    // Breakout easter egg: encoder moves the paddle while the game is on.
    if (breakout_on_encoder(clockwise)) {
        return false;
    }
#endif
    switch (get_highest_layer(layer_state)) {
        case 0:
        case 2:                               
            if (clockwise) {
                tap_code(KC_VOLU);
                snprintf(encoder_status, sizeof(encoder_status), "VOL+");
            } else {
                tap_code(KC_VOLD);
                snprintf(encoder_status, sizeof(encoder_status), "VOL-");
            }
            break;
        
        case 1:
            if (clockwise) {
                tap_code(KC_BRIU);  // OS: monitor brightness up
                snprintf(encoder_status, sizeof(encoder_status), "BRT+");
            } else {
                tap_code(KC_BRID);  // OS: monitor brightness down
                snprintf(encoder_status, sizeof(encoder_status), "BRT-");
            }
            break;

        case 3:
            if (clockwise) {
                bkpd_mode_current_cycle_dpi(true);
                snprintf(encoder_status, sizeof(encoder_status), "DPI+\n%4d", bkpd_mode_get_dpi(bkpd_mode_get_active_id()));
            } else {
                bkpd_mode_current_cycle_dpi(false);
                snprintf(encoder_status, sizeof(encoder_status), "DPI-\n%4d", bkpd_mode_get_dpi(bkpd_mode_get_active_id()));
            }
            break;
    }
    return false;
}

// - OLED
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

bool oled_task_user(void) {
    if (is_keyboard_left()) {
        return false;
    }

#ifdef BREAKOUT_ENABLE
    // Breakout easter egg: while the game is running it owns the screen.
    if (breakout_on_oled()) {
        return false;
    }
#endif

    oled_write_P(PSTR("LYR: "), false);
    switch (get_highest_layer(layer_state)) {
        case 0: oled_write_P(PSTR("BASE "), false); break;
        case 1: oled_write_P(PSTR("MEDIA"), false); break;
        case 2: oled_write_P(PSTR("GAME "), false); break;
        case 3: oled_write_P(PSTR("NAV  "), false); break;
        case 4: oled_write_P(PSTR("QMK  "), false); break;
        default: oled_write_P(PSTR("???  "), false); break;
    }

    oled_advance_page(true);
    
    led_t led_state = host_keyboard_led_state();
    oled_write_P(led_state.caps_lock ? PSTR("CAP  ") : PSTR("     "), false);

    oled_advance_page(true);
    oled_advance_page(true);
    oled_advance_page(true);
    oled_advance_page(true);
    oled_advance_page(true);

    oled_write_P(PSTR("ENC:\n"), false);
    oled_write(encoder_status, false);

    return false;
}

#endif
