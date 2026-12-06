#include QMK_KEYBOARD_H
#include "print.h"

/****************
 MARK: Variables
****************/

// Do I need to switch the positions of Ctrl and Win/Cmd?
// In other words, am I on an Apple device?
bool ctrl_meta_switched = false;

// Which of the RH homerow keys are pressed down?
// 8-bit integer, in order from left -> right: JKL; or NEIO.
uint8_t homerow_held = 0;

/***************
 MARK: Mod-taps
***************/

// Colemak RH homerow
#define SFT_N RSFT_T(KC_N)
#define CTL_E LT(0, KC_E)
#define ALT_I RALT_T(KC_I)
#define META_O LT(0, KC_O)

// QWERTY RH homerow
#define SFT_J RSFT_T(KC_J)
#define CTL_K LT(0, KC_K)
#define ALT_L RALT_T(KC_L)
#define MTA_SCL LT(0, KC_SCLN)

// Esc/Ctrl mod-tap
#define ESC_CTL LCTL_T(KC_ESC)

/*************
 MARK: Layers
*************/

// Keyboard layers
enum custom_layers { _BASE = 0, _QWERTY, _NAV, _MEDIA, _SYMBOL, _NUM, _FUN };

/*****************************
 MARK: Layer hold/toggles
*****************************/

// Thumb keys
#define SPC_NAV LT(_NAV, KC_SPC)
#define ESC_MED LT(_MEDIA, KC_ESC)
#define ENT_SYM LT(_SYMBOL, KC_ENT)
#define TAB_NUM LT(_NUM, KC_TAB)
#define DEL_FUN LT(_FUN, KC_DEL)

// Whatever's on the Backspace key
#define QWERTY TG(_QWERTY)

/**************
 MARK: Encoder
**************/

// Do I even need this still?
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},   [_QWERTY] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)}, [_NAV] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)}, [_MEDIA] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_SYMBOL] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)}, [_NUM] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},    [_FUN] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
};
#endif

/*********************
 MARK: Encoder Button
*********************/

// ok i'm aware a keyboard is meant to be pressed with fingers
// i couldn't find a suitable name for this lmfao
#if defined(ENCODER_MAP_ENABLE)
#    define R_YUBI KC_MUTE
#else
#    define R_YUBI KC_RALT
#endif

/*************
 MARK: Macros
*************/
enum custom_keycodes {
    NAV_CPY = SAFE_RANGE,
    NAV_PST,
    NAV_UND,
    NAV_RDO,
    NAV_CUT,
    CGUI_TG,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // shift
        case SFT_N:
        case SFT_J:
            if (!record->tap.count && record->event.pressed) {
                homerow_held |= (1 << 3);
            } else {
                homerow_held &= ~(1 << 3);
            }
            break;
        // ctrl/meta
        case CTL_E:
        case CTL_K:
            if (!record->tap.count && record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_DOWN(X_LGUI));
                } else {
                    SEND_STRING(SS_DOWN(X_LCTL));
                }

                homerow_held |= (1 << 2);
            } else if (!record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_UP(X_LGUI));
                } else {
                    SEND_STRING(SS_UP(X_LCTL));
                }

                homerow_held &= ~(1 << 2);
            }
            break;
        // alt/option
        case ALT_I:
        case ALT_L:
            if (!record->tap.count && record->event.pressed) {
                homerow_held |= (1 << 1);
            } else {
                homerow_held &= ~(1 << 1);
            }
            break;
        // meta/ctrl
        case META_O:
        case MTA_SCL:
            if (!record->tap.count && record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_DOWN(X_LCTL));
                } else {
                    SEND_STRING(SS_DOWN(X_LGUI));
                }

                homerow_held |= (1);
            } else if (!record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_UP(X_LCTL));
                } else {
                    SEND_STRING(SS_UP(X_LGUI));
                }

                homerow_held &= ~(1);
            }
            break;
        // empy do you even use the nav layer shortcuts
        case NAV_CPY:
            if (record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_LGUI("c"));
                } else {
                    SEND_STRING(SS_LCTL("c"));
                }
            }
            break;
        case NAV_PST:
            if (record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_LGUI("v"));
                } else {
                    SEND_STRING(SS_LCTL("v"));
                }
            }
            break;
        case NAV_UND:
            if (record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_LGUI("z"));
                } else {
                    SEND_STRING(SS_LCTL("z"));
                }
            }
            break;
        case NAV_RDO:
            if (record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_LGUI("y"));
                } else {
                    SEND_STRING(SS_LCTL("y"));
                }
            }
            break;
        case NAV_CUT:
            if (record->event.pressed) {
                if (ctrl_meta_switched) {
                    SEND_STRING(SS_LGUI("x"));
                } else {
                    SEND_STRING(SS_LCTL("x"));
                }
            }
            break;
        case CGUI_TG:
            if (record->event.pressed) {
                ctrl_meta_switched = !ctrl_meta_switched;
            }
            return false;
    }

    return true;
}

/**************
 MARK: Keymaps
**************/
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
        KC_GRV,   KC_1,   KC_2,    KC_3,    KC_4,    KC_5,                               KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    QWERTY,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
        KC_TAB,  KC_Q,    KC_W,    KC_F,    KC_P,    KC_G,                               KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_BSLS,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
        ESC_CTL, KC_A,    KC_R,    KC_S,    KC_T,    KC_D,                               KC_H,    SFT_N,   CTL_E,   ALT_I,   META_O,  KC_QUOT,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,   KC_LCTL,           R_YUBI,  KC_K,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      ESC_MED, SPC_NAV, TAB_NUM,                   ENT_SYM, KC_BSPC, DEL_FUN
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_QWERTY] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                               KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,   _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                               KC_H,    SFT_J,   CTL_K,   ALT_L,  MTA_SCL, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______,  KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,   _______,          _______,  KC_N,    KC_M,   KC_COMM, KC_DOT,  KC_SLSH, _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      _______, _______, _______,                   _______, _______, _______
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_NAV] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
    //                                                                                    yank     undo                      paste
       _______, _______, _______, _______, _______, _______,                            NAV_CPY, NAV_UND, NAV_RDO, NAV_CUT, NAV_PST, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, CGUI_TG,                            KC_LEFT, KC_DOWN,  KC_UP,  KC_RGHT, KC_CAPS,  _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______, _______, _______, _______, _______, _______, _______,          _______, KC_HOME, KC_PGDN, KC_PGUP,  KC_END,  KC_INS, _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      _______, _______, _______,                   _______, _______, _______
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_MEDIA] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,                            _______, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______, _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      _______, _______, _______,                   KC_MSTP,  KC_MPLY, KC_MUTE
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_SYMBOL] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS,                            _______, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_TILD, KC_EXLM,  KC_AT,  KC_HASH, KC_PIPE, _______,          _______, _______, _______, _______, _______, _______, _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      KC_LPRN, KC_RPRN, KC_UNDS,                   _______, _______, _______
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_NUM] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, _______, _______, _______, _______, _______,                            KC_LBRC,  KC_7,    KC_8,    KC_9,   KC_RBRC, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,                            KC_EQL,   KC_4,    KC_5,    KC_6,   KC_SCLN, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______, _______, _______, _______, _______, _______, _______,          _______, KC_BSLS,  KC_1,    KC_2,    KC_3,   KC_GRV,  _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      _______, _______, _______,                   KC_MINS,   KC_0,  KC_DOT
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),

    [_FUN] = LAYOUT(
    //┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
       _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_F12,   KC_F7,   KC_F8,   KC_F9,  KC_PSCR,                            _______, _______, _______, _______, _______, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_F11,   KC_F4,   KC_F5,   KC_F6,  KC_SCRL,                            _______, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, _______,
    //├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
       _______, KC_F10,   KC_F1,   KC_F2,   KC_F3,  KC_PAUS, _______,          _______, _______, _______, _______, _______, _______, _______,
    //└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                      _______, _______, _______,                   _______, _______, _______
    //                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
    ),
};
// clang-format on

/***************
 MARK: Colours!
***************/
#define HSV_FOCUS_PINK 232, 87, 243         // rgb(243, 160, 204)
#define HSV_FOCUS_BLUE 163, 132, 214        // rgb(103, 122, 214)
#define HSV_FRMX_PURPLE 182, 109, 248       // rgb(171, 142, 248)
#define HSV_RUDE_GRASS 64, 80, 146          // rgb(123, 146, 100)
#define HSV_RUDE_BROWN 20, 83, 172          // rgb(172, 142, 116)
#define HSV_RUDE_BLUE 142, 139, 253         // rgb(115, 206, 253)
#define HSV_LEMON_YELLOW 29, 103, 238       // rgb(238, 207, 142)
#define HSV_PIP_BLUE 147, 196, 213          // rgb(49, 139, 213)

bool rgb_matrix_indicators_user() {
    hsv_t hsv     = rgb_matrix_get_hsv();
    hsv_t key_hsv = (hsv_t){HSV_LEMON_YELLOW};

    uint8_t highest_layer = get_highest_layer(layer_state | default_layer_state);

    // change colour based on active layer
    switch (highest_layer) {
        case _BASE:
            hsv = (hsv_t){HSV_FRMX_PURPLE};
            break;
        case _QWERTY:
            hsv = (hsv_t){HSV_FOCUS_BLUE};
            break;
        case _NAV:
            hsv = (hsv_t){HSV_RUDE_BLUE};
            break;
        case _MEDIA:
            hsv = (hsv_t){HSV_RUDE_BROWN};
            break;
        case _SYMBOL:
            hsv = (hsv_t){HSV_FOCUS_PINK};
            break;
        case _NUM:
            hsv = (hsv_t){HSV_PIP_BLUE};
            break;
        case _FUN:
            hsv = (hsv_t){HSV_RUDE_GRASS};
            break;
        default:
            break;
    }

    // brightness limits so the KB doesn't crash
    if (hsv.v > rgb_matrix_get_val()) {
        hsv.v = rgb_matrix_get_val();
    }

    key_hsv.v = rgb_matrix_get_val();

    rgb_t rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color_all(rgb.r, rgb.g, rgb.b);

    // individual key light overrides
    rgb_t key_rgb = hsv_to_rgb(key_hsv);

    // ctrl/meta switch
    if (IS_LAYER_ON(_NAV) && ctrl_meta_switched) {
        // index 20 is the toggle key pos (i think)
        rgb_matrix_set_color(20, key_rgb.r, key_rgb.g, key_rgb.b);
    }

    // i can't figure out why RH isn't lighting if it's not connected to computer
    // originally this would light up row 7, 4-1 (indices 53-50)
    // i'm moving this to the left hand (16-19)
    if (highest_layer < 2) {
        for (int x = 0; x < 4; x++) {
            if (homerow_held && homerow_held & (1 << x)) {
                uint8_t idx = 16 + x;
                uprintf("light %d R: %d G: %d B: %d\n", idx, key_rgb.r, key_rgb.g, key_rgb.b);
                rgb_matrix_set_color(idx, key_rgb.r, key_rgb.g, key_rgb.b);
            }
        }
    }

    return false;
}

/*******************
 MARK: OS Detection
*******************/
bool process_detected_host_os_user(os_variant_t detected_os) {
    if (is_keyboard_master()) {
        switch (detected_os) {
            case OS_IOS:
            case OS_MACOS:
                ctrl_meta_switched = true;
                break;
            default:
                ctrl_meta_switched = false;
                break;
        }
    }

    return true;
}

void keyboard_post_init_user(void) {
    set_single_persistent_default_layer(_BASE);
    debug_enable=true;
    debug_matrix=true;
}

/******************
 MARK: Other stuff
******************/

/* Iris keyboard for easy copy-pasting
//┌────────┬────────┬────────┬────────┬────────┬────────┐                          ┌────────┬────────┬────────┬────────┬────────┬────────┐
    _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
//├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
    _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
//├────────┼────────┼────────┼────────┼────────┼────────┤                          ├────────┼────────┼────────┼────────┼────────┼────────┤
    _______, _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
//├────────┼────────┼────────┼────────┼────────┼────────┼────────┐        ┌────────┼────────┼────────┼────────┼────────┼────────┼────────┤
    _______, _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______, _______,
//└────────┴────────┴────────┴───┬────┴───┬────┴───┬────┴───┬────┘        └───┬────┴───┬────┴───┬────┴───┬────┴────────┴────────┴────────┘
                                   _______, _______, _______,                   _______, _______, _______,
//                               └────────┴────────┴────────┘                 └────────┴────────┴────────┘
*/
