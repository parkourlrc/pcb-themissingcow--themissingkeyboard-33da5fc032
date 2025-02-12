/*
 * Copyright 2022 GEIST @geigeigeist
 * Copyright 2023 Tom Cowland
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include <stdio.h>
#include <string.h>
#include "themissingkeyboard.h"

#ifdef DISABLE_BITC_LED
#include "bit-c_led.h"
#endif


enum themissingkeyboard_layers {
    _QWERTY,
    _COLEMAK,
    _LOWER,
    _UPPER,
    _ADJUST,
};

enum custom_keycodes {
    QWERTY = SAFE_RANGE,
	COLEMAK,
};


// Mods on keys

#define CTL_ESC MT(MOD_LCTL, KC_ESC)
#define SFT_TAB MT(OSM(MOD_LSFT), KC_TAB)
#define GUI_SPC MT(OSM(MOD_LGUI), KC_SPC)
#define GUI_GRV MT(OSM(MOD_LGUI), KC_GRV)

//
// Home row mods
//

#ifdef HOMEROW_MODS

// qwerty

#define CTL_A LCTL_T(KC_A)
#define GUI_S LGUI_T(KC_S)
#define ALT_D LALT_T(KC_D)
#define SFT_F LSFT_T(KC_F)

#define SFT_J   RSFT_T(KC_J)
#define ALT_K   RALT_T(KC_K)
#define GUI_L   RGUI_T(KC_L)
#define CTL_QUO RCTL_T(KC_QUOT)


// colemak

#define GUI_R LGUI_T(KC_R)
#define ALT_S LALT_T(KC_S)
#define SHFT_T LSFT_T(KC_T)

#define SFT_N RSFT_T(KC_N)
#define ALT_E RALT_T(KC_E)
#define GUI_I RGUI_T(KC_I)
#define CTL_O RCTL_T(KC_O)

// thumbs

#define LTHM_1 GUI_GRV
#define LTHM_2 KC_SPC
#define LTHM_3 TL_UPPR
#define LTHM_4 KC_BKSPC

#define RTHM_1 TL_LOWR
#define RTHM_2 KC_MINS
#define RTHM_3 KC_ENT
#define RTHM_4 KC_3s

#else

#define CTL_A KC_A
#define GUI_S KC_S
#define ALT_D KC_D
#define SFT_F KC_F

#define SFT_J   KC_J
#define ALT_K   KC_K
#define GUI_L   KC_L
#define CTL_QUO KC_QUOT


// colemak

#define GUI_R KC_R
#define ALT_S KC_S
#define SHFT_T KC_T

#define SFT_N KC_N
#define ALT_E KC_E
#define GUI_I KC_I
#define CTL_O KC_O

// thumbs

#define LTHM_1 KC_LGUI
#define LTHM_2 LCTL_T(KC_SPC)
#define LTHM_3 KC_LSFT
#define LTHM_4 LALT_T(KC_BSPC)
#define LTHM_4L KC_RALT

#define RTHM_1 TL_LOWR
#define RTHM_2 TL_UPPR
#define RTHM_3 KC_ENT
#define RTHM_4 KC_MINS

#endif


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

 /*
  * QWERTY
  *
             ┌─────────┬─────────┬─────────┬─────────┬─────────┐                    ┌─────────┬─────────┬─────────┬─────────┬─────────┐
             │    Q    │    W    │    E    │    R    │    T    │                    │    Y    │    U    │    I    │    O    │    P    │
   ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┐
   │ GUI/ESC │    A    │    S    │    D    │    F    │    G    │                    │    H    │    J    │    K    │    L    │    '    │    \    │
   ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
   │ SHIF/TA │    Z    │    X    │    C    │    V    │    B    │                    │    N    │    M    │    ,    │    .    │    ;    │    /    │
   └─────────┴─────────┴─────────┼─────────┼─────────┼─────────┼─────────┐┌─────────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┘
                                 │    `    │   SPC   │ RAISE   │ BKSP    ││  LOWER  │    -    │  enter  │    3    │
                                 └─────────┴─────────┴─────────┴─────────┘└─────────┴─────────┴─────────┴─────────┘
   */

   [_QWERTY] = LAYOUT(
              KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,                          KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
    CTL_ESC,  CTL_A,    GUI_S,    ALT_D,    SFT_F,    KC_G,                          KC_H,     SFT_J,    ALT_K,    GUI_L,    CTL_QUO,  KC_BSLS,
    SFT_TAB,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                          KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SCLN,  KC_SLSH,
                                  LTHM_1,  LTHM_2,   LTHM_3,  LTHM_4,      RTHM_1,  RTHM_2,  RTHM_3,   RTHM_4
 ),

/*
 * COLEMAK
 *
             ┌─────────┬─────────┬─────────┬─────────┬─────────┐                    ┌─────────┬─────────┬─────────┬─────────┬─────────┐
             │    Q    │    W    │    F    │    P    │    G    │                    │    J    │    L    │    U    │    Y    │    '    │
   ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┐
   │         │    A    │    R    │    S    │    T    │    D    │                    │    H    │    N    │    E    │    I    │    O    │    \    │
   ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
   │         │    Z    │    X    │    C    │    V    │    B    │                    │    K    │    M    │    ,    │    .    │    ;    │    /    │
   └─────────┴─────────┴─────────┼─────────┼─────────┼─────────┼─────────┐┌─────────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┘
                                 │         │         │         │         ││         │         │         │         │
                                 └─────────┴─────────┴─────────┴─────────┘└─────────┴─────────┴─────────┴─────────┘
 */

   [_COLEMAK] = LAYOUT(
              KC_Q,     KC_W,     KC_F,     KC_P,     KC_G,                          KC_J,     KC_L,     KC_U,     KC_Y,     KC_QUOT,
    CTL_ESC,  CTL_A,    GUI_R,    ALT_S,    SHFT_T,   KC_D,                          KC_H,     SFT_N,    ALT_E,    GUI_I,    CTL_O,    KC_BSLS,
    SFT_TAB,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                          KC_K,     KC_M,     KC_COMM,  KC_DOT,   KC_SCLN,  KC_SLSH,
                                  LTHM_1,  LTHM_2,   LTHM_3,  LTHM_4,      RTHM_1,  RTHM_2,  RTHM_3,   RTHM_4
),

 /*
  * LOWER
  *
             ┌─────────┬─────────┬─────────┬─────────┬─────────┐                    ┌─────────┬─────────┬─────────┬─────────┬─────────┐
             │         │         │         │    (    │    )    │                    │    7    │    8    │    9    │    +    │         │
   ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┐
   │         │         │         │         │    {    │    }    │                    │    4    │    5    │    6    │    -    │    _    │         │
   ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
   │         │         │         │         │    [    │    ]    │                    │    1    │    2    │    3    │         │    =    │         │
   └─────────┴─────────┴─────────┼─────────┼─────────┼─────────┼─────────┐┌─────────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┘
                                 │         │         │         │         ││         │         │    0    │         │
                                 └─────────┴─────────┴─────────┴─────────┘└─────────┴─────────┴─────────┴─────────┘
  */

   [_LOWER] = LAYOUT(
              XXXXXXX,  XXXXXXX,  XXXXXXX,  KC_LPRN,  KC_RPRN,                       KC_7,   KC_8,    KC_9,    KC_PPLS,    _______,
	_______,  KC_LCTL,  KC_LGUI,  KC_LALT,  KC_LCBR,  KC_RCBR,                       KC_4,   KC_5,    KC_6,    KC_PMNS, LSFT(KC_MINS),  _______,
	_______,  XXXXXXX,  XXXXXXX,  XXXXXXX,  KC_LBRC,  KC_RBRC,                       KC_1,   KC_2,    KC_3,    _______ , KC_EQL ,  _______,
                                  _______,  _______,  _______, LTHM_4L,   _______,  _______,   KC_0, _______

 ),

 /*
  * UPPER
  *
             ┌─────────┬─────────┬─────────┬─────────┬─────────┐                    ┌─────────┬─────────┬─────────┬─────────┬─────────┐
             │    !    │    @    │    #    │    $    │    %    │                    │    ^    │    &    │    *    │    (    │    )    │
   ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┐
   │         │   [     │    ]    │   (     │   )     │    *    │                    │  left   │ down    │   up    │ right   │    :    │    +    │
   ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
   │         │   [     │    ]    │  ( /{   │   )/}   │         │                    │  home   │ pgdn    │ pgup    │ end     │         │    =    │
   └─────────┴─────────┴─────────┼─────────┼─────────┼─────────┼─────────┐┌─────────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┘
								 │         │         │         │   DEL   ││         │         │    `    │         │
                                 └─────────┴─────────┴─────────┴─────────┘└─────────┴─────────┴─────────┴─────────┘
  */

   [_UPPER] = LAYOUT(
              LSFT(KC_1), LSFT(KC_2), LSFT(KC_3), LSFT(KC_4), LSFT(KC_5),            LSFT(KC_6), LSFT(KC_7), LSFT(KC_8), KC_LPRN, KC_RPRN,
#ifdef HOMEROW_MODS
	_______,  KC_LCTL,  KC_LGUI,  KC_LALT,  KC_LSFT,  LSFT(KC_8),                    KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT, LSFT(KC_SCLN),  KC_PLUS,
    _______,  KC_LBRC,  KC_RBRC,  KC_LPRN,  KC_RPRN,  _______,                       KC_HOME,  KC_PGDN,  KC_PGUP,  KC_END,   _______,  KC_EQL,
                                  _______,  _______,  _______,  KC_DEL,    _______,  _______, KC_LCBR,   KC_RCBR
#else
	_______,  KC_LBRC,  KC_RBRC,  KC_LPRN,  KC_RPRN,  LSFT(KC_8),                    KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT, LSFT(KC_SCLN),  KC_PLUS,
	_______,  _______,  _______,  _______, KC_LCBR,  KC_RCBR,                       KC_HOME,  KC_PGDN,  KC_PGUP,  KC_END,   _______,  KC_EQL,
								  _______,  _______,  _______,  KC_DEL,    _______,  _______, KC_GRV,   _______
#endif
 ),
 /*
  * ADJUST
  *
             ┌─────────┬─────────┬─────────┬─────────┬─────────┐                    ┌─────────┬─────────┬─────────┬─────────┬─────────┐
             │ QWERTY  │         │         │  ee clr │         │                    │   F7    │   F8    │   F9    │ rgb vd  │  rgb vi │
   ┌─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┐
   │         │         │         │         │         │         │                    │   F4    │   F5    │   F6    │ rgb tog │         │         │
   ├─────────┼─────────┼──────── ┼─────────┼─────────┼─────────┤                    ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
   │         │         │         │ COLEMAK │         │         │                    │   F1    │   F2    │   F3    │    F12  │         │         │
   └─────────┴─────────┴─────────┼─────────┼─────────┼─────────┼─────────┐┌─────────┼─────────┼─────────┼─────────┼─────────┴─────────┴─────────┘
                                 │    ▼    │    ▼    │    ▼    │    ▼    ││    ▼    │         │   F10   │   F11   │
                                 └─────────┴─────────┴─────────┴─────────┘└─────────┴─────────┴─────────┴─────────┘
  */

   [_ADJUST] = LAYOUT(
			  QWERTY,   XXXXXXX,  XXXXXXX,  EE_CLR,   XXXXXXX,                       KC_F7,    KC_F8,    KC_F9,  RGB_VAD,  RGB_VAI,
    XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,                       KC_F4,    KC_F5,    KC_F6,  RGB_TOG,  XXXXXXX,   XXXXXXX,
	XXXXXXX,  XXXXXXX,  XXXXXXX,  COLEMAK,  XXXXXXX,  XXXXXXX,                       KC_F1,    KC_F2,    KC_F3,  KC_F12,  XXXXXXX,   XXXXXXX,
								  _______,  _______,  _______,  _______,   _______,  _______,   KC_F10,   KC_F11
 )

};


// RGBLIGHT layers

const rgblight_segment_t PROGMEM rgblight_layer_lower[] = RGBLIGHT_LAYER_SEGMENTS(
    {24, 6, HSV_GREEN}, {31, 3, HSV_GREEN}, {23, 1, HSV_GREEN},
    {6, 3, HSV_BLUE}, {3, 3, HSV_BLUE} // Brackets
);

#ifdef HOMEROW_MODS
const rgblight_segment_t PROGMEM rgblight_layer_upper[] = 
RGBLIGHT_LAYER_SEGMENTS(
    {25, 1, HSV_RED}, {28, 1, HSV_RED}, {32, 1, HSV_RED}, {35, 1, HSV_RED}, // arrow keys
    {15, 2, HSV_BLUE}, {10, 1, HSV_BLUE}, {8, 1, HSV_BLUE}, {4, 1, HSV_BLUE}, {23, 1, HSV_BLUE}, {30, 1, HSV_BLUE}, {34, 1, HSV_BLUE}, {39, 1, HSV_BLUE}, // Brackets
    {38, 1, HSV_GOLD} // Colon
);
#else
const rgblight_segment_t PROGMEM rgblight_layer_upper[] = 
RGBLIGHT_LAYER_SEGMENTS(
    {25, 1, HSV_RED}, {28, 1, HSV_RED}, {32, 1, HSV_RED}, {35, 1, HSV_RED}, // arrow keys
	{17, 1, HSV_BLUE}, {14, 1, HSV_BLUE}, {3, 1, HSV_BLUE}, {8, 1, HSV_BLUE}, {11, 1, HSV_BLUE}, {7, 1, HSV_BLUE}, {34, 1, HSV_BLUE}, {39, 1, HSV_BLUE}, // Brackets
	{38, 1, HSV_GOLD}, {23, 1, HSV_GOLD}, {4, 1, HSV_GOLD} // Colon
);
#endif /* ifdef HOMEROW_MODS */

const rgblight_segment_t PROGMEM rgblight_layer_adj[] = RGBLIGHT_LAYER_SEGMENTS(
	{18, 1, HSV_GOLD}, {10, 1, HSV_GOLD}, {34, 2, HSV_GOLD}, {39, 1, HSV_GOLD},

	// F-keys
	{24, 6, HSV_TEAL}, {30, 4, HSV_TEAL}, {23, 1, HSV_TEAL},{36, 1, HSV_TEAL}

);

const rgblight_segment_t* const PROGMEM tmk_rgblight_layers[] = RGBLIGHT_LAYERS_LIST(
	rgblight_layer_lower,
    rgblight_layer_upper,
	rgblight_layer_adj
);

void keyboard_post_init_user(void) {
	rgblight_layers = tmk_rgblight_layers;
#ifdef DISABLE_BITC_LED
	set_bit_c_LED(LED_OFF);
#endif
}

layer_state_t layer_state_set_user(layer_state_t state) {
	const int adjust_active = layer_state_cmp(state, _ADJUST);
	rgblight_set_layer_state(2, adjust_active);
	rgblight_set_layer_state(0, layer_state_cmp(state, _LOWER) && !adjust_active);
	rgblight_set_layer_state(1, layer_state_cmp(state, _UPPER) && !adjust_active);
    return state;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
		case SFT_F:
        case SFT_J:
            return TAPPING_TERM;
        default:
            return TAPPING_TERM + 150;
    }
}

// Custom Keycode handling

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {

        case QWERTY:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_QWERTY);
            }
            return false;
        case COLEMAK:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_COLEMAK);
            }
            return false;
    }
    return true;
}
