#include QMK_KEYBOARD_H

// Based on the Keebio Iris default keymap, adapted to the Lily58.
enum layers { _BASE, _LOWER, _UPPER };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        QK_GESC,    KC_1,       KC_2,       KC_3,       KC_4,       KC_5,                               KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_BSPC,
        KC_TAB,     KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,                               KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,       KC_DEL,
        KC_LCTL,    KC_A,       KC_S,       KC_D,       KC_F,       KC_G,                               KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,    KC_QUOT,
        KC_LSFT,    KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,       KC_HOME,    KC_END,     KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    KC_RSFT,
                                KC_LALT,    KC_LGUI,    MO(_LOWER), KC_ENT,     KC_SPC,     MO(_UPPER), KC_RALT,    KC_BSPC
    ),

    [_LOWER] = LAYOUT(
        KC_TILD,    KC_EXLM,    KC_AT,      KC_HASH,    KC_DLR,     KC_PERC,                            KC_CIRC,    KC_AMPR,    KC_ASTR,    KC_LPRN,    KC_RPRN,    KC_PGUP,
        KC_GRV,     _______,    KC_UP,      _______,    QK_BOOT,    _______,                            _______,    KC_P7,      KC_P8,      KC_P9,      KC_P0,      KC_PGDN,
        KC_DEL,     KC_LEFT,    KC_DOWN,    KC_RGHT,    _______,    KC_LBRC,                            KC_RBRC,    KC_P4,      KC_P5,      KC_P6,      KC_PLUS,    KC_PIPE,
        UG_NEXT,    EE_CLR,     _______,    _______,    _______,    KC_LCBR,    KC_LPRN,    KC_RPRN,    KC_RCBR,    KC_P1,      KC_P2,      KC_P3,      KC_MINS,    _______,
                                _______,    _______,    _______,    KC_DEL,     KC_DEL,     _______,    KC_P0,      _______
    ),

    [_UPPER] = LAYOUT(
        KC_F12,     KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,                              KC_F6,      KC_F7,      KC_F8,      KC_F9,      KC_F10,     KC_F11,
        UG_TOGG,    KC_EXLM,    KC_AT,      KC_HASH,    KC_DLR,     KC_PERC,                            KC_CIRC,    KC_AMPR,    KC_ASTR,    KC_LPRN,    KC_RPRN,    QK_BOOT,
        UG_NEXT,    KC_MPRV,    KC_MNXT,    KC_VOLU,    KC_PGUP,    KC_UNDS,                            KC_EQL,     KC_HOME,    UG_HUEU,    UG_SATU,    UG_VALU,    KC_BSLS,
        KC_MUTE,    KC_MSTP,    KC_MPLY,    KC_VOLD,    KC_PGDN,    KC_MINS,    KC_LPRN,    _______,    KC_PLUS,    KC_END,     UG_HUED,    UG_SATD,    UG_VALD,    EE_CLR,
                                _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    )
};

#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270; // vertical; use OLED_ROTATION_90 if upside down
}

// Vertical screen is 5 characters wide. The active layer is highlighted.
bool oled_task_user(void) {
    uint8_t layer = get_highest_layer(layer_state);

    oled_set_cursor(0, 1);
    oled_write_P(PSTR("LAYER"), false);
    oled_set_cursor(0, 4);
    oled_write_P(PSTR("BASE "), layer == _BASE);
    oled_set_cursor(0, 6);
    oled_write_P(PSTR("LOWER"), layer == _LOWER);
    oled_set_cursor(0, 8);
    oled_write_P(PSTR("UPPER"), layer == _UPPER);
    return false;
}
#endif
