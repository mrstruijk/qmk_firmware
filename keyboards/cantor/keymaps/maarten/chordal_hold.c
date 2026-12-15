// Chordal Hold handedness (used when CHORDAL_HOLD is defined in config.h).
// Built via SRC += chordal_hold.c in rules.mk.

#include QMK_KEYBOARD_H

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
