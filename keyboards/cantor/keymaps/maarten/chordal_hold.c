// Chordal Hold handedness (used when CHORDAL_HOLD is defined in config.h).
// Built via SRC += chordal_hold.c in rules.mk.

#include QMK_KEYBOARD_H
#include "layers.h"

// One entry per key in LAYOUT_split_3x6_3 order.
// 'L' = left hand, 'R' = right hand, '*' = exempt (may be held together with any key).
// Thumbs are '*' so the thumb layer-taps (NAV, MOUSE, NUM, FUN) and the thumb Shift
// still work with keys on the same hand.
// clang-format off
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_split_3x6_3(
    'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L',      'R', 'R', 'R', 'R', 'R', 'R',
                        '*', '*', '*', '*', '*', '*'
);
// clang-format on

// Is the Space/NUM thumb key physically down right now?
// Set in pre_process_record_user(): that runs BEFORE the tap-hold decision, so it
// already sees Space while Space is still undecided (process_record_user would not).
static bool num_space_down = false;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LT(L_NUM, KC_SPACE)) {
        num_space_down = record->event.pressed;
    }
    return true;
}

// Chordal Hold exception: while Space/NUM is down, the right Shift (N) may be held
// together with right-hand keys, so Shift + 9 gives "(" instead of "n9", whatever
// order N and Space are pressed in. Everything else keeps the opposite-hands rule.
// Risk: a fast "n", Space, "y" roll ("can you") can give "Y" if N is still down.
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    if (tap_hold_keycode == RSFT_T(KC_N) && num_space_down) {
        return true; // settle N as Shift
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}
