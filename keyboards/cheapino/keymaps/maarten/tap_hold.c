// Per-key tap-hold tuning: home row Shift keys (T and N) and the Space/NUM thumb key.
// Built via SRC += tap_hold.c in rules.mk. Global settings live in config.h.

#include QMK_KEYBOARD_H
#include "layers.h"

// Flow Tap (FLOW_TAP_TERM in config.h) forces a tap when a mod-tap follows another
// key quickly. A capital letter always comes right after Space, so Flow Tap kept
// turning Shift into a plain "t"/"n" ("tover", "nfox"). The Shift keys are exempt;
// Ctrl/Alt/GUI keep the protection.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    switch (keycode) {
        case LSFT_T(KC_T):
        case RSFT_T(KC_N):
            return 0; // 0 = Flow Tap off for this key

        // Space/NUM thumb: shorter window so a hold for "!" etc. right after a
        // letter turns on the NUM layer. Value and tuning notes: config.h.
        case LT(L_NUM, KC_SPACE):
            if (is_flow_tap_key(prev_keycode)) {
                return FLOW_TAP_TERM_SPACE;
            }
            return 0;
    }
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        return FLOW_TAP_TERM;
    }
    return 0;
}

// Optional: settle the Shift keys as held as soon as another key is pressed.
// With only PERMISSIVE_HOLD, a fast roll (Shift down, Y down, Shift up, Y up) still
// gives "ty". This makes it "Y". Chordal Hold still turns same-hand rolls into taps.
// To enable: uncomment this function AND #define HOLD_ON_OTHER_KEY_PRESS_PER_KEY in config.h.
// bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
//     switch (keycode) {
//         case LSFT_T(KC_T):
//         case RSFT_T(KC_N):
//             return true;
//     }
//     return false;
// }
