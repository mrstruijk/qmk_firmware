#include QMK_KEYBOARD_H

// Pressing left and right Shift together turns Caps Lock on.
// While Caps Lock is on, pressing any key in caps_lock_off_keys turns it off,
// and so do both Shifts together if BOTH_SHIFTS_TURN_CAPS_LOCK_OFF is true.

// Keys that turn Caps Lock off. Add or remove entries here.
// A layer-tap or mod-tap counts when it is tapped and its tap key is in this list,
// so KC_ESC also matches LT(L_MOUSE, KC_ESC).
static const uint16_t caps_lock_off_keys[] = {
    KC_ESC,
};

// Both Shifts together also turn Caps Lock off. Set to false to disable.
#define BOTH_SHIFTS_TURN_CAPS_LOCK_OFF true

// Set once a Shift press has toggled Caps Lock; cleared when all Shifts are released.
// Stops the second Shift of a pair from toggling it straight back.
static bool shift_toggled_caps = false;

static void toggle_caps_lock(void) {
    uint8_t mods = get_mods();
    del_mods(MOD_MASK_SHIFT);  // send a clean Caps Lock, without Shift
    tap_code(KC_CAPS);
    set_mods(mods);
}

// The key this press sends: the tap key of a tapped layer-tap or mod-tap, else the keycode itself.
static uint16_t pressed_keycode(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_LAYER_TAP(keycode) && record->tap.count > 0) return QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    if (IS_QK_MOD_TAP(keycode) && record->tap.count > 0) return QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    return keycode;
}

static bool is_caps_lock_off_key(uint16_t keycode, keyrecord_t *record) {
    uint16_t sent = pressed_keycode(keycode, record);
    for (uint8_t i = 0; i < ARRAY_SIZE(caps_lock_off_keys); i++) {
        if (caps_lock_off_keys[i] == sent) return true;
    }
    return false;
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        if (!(get_mods() & MOD_MASK_SHIFT)) shift_toggled_caps = false;
        return;
    }

    if (is_caps_lock_off_key(keycode, record)) {
        if (host_keyboard_led_state().caps_lock) toggle_caps_lock();
        return;
    }

    // Only react to the Shift key being pressed, not to other keys typed while a Shift is held.
    bool is_shift_key = keycode == KC_LSFT || keycode == KC_RSFT ||
                        (IS_QK_MOD_TAP(keycode) && record->tap.count == 0 &&
                         (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT));
    if (!is_shift_key || shift_toggled_caps) return;

    // Both Shifts held: turn Caps Lock on, or off if enabled above.
    // A single Shift does nothing to Caps Lock.
    if ((get_mods() & MOD_MASK_SHIFT) == MOD_MASK_SHIFT) {
        if (host_keyboard_led_state().caps_lock && !BOTH_SHIFTS_TURN_CAPS_LOCK_OFF) return;
        toggle_caps_lock();
        shift_toggled_caps = true;
    }
}
