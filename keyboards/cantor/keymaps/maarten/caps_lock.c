#include QMK_KEYBOARD_H

// Pressing left and right Shift together turns Caps Lock on.
// While Caps Lock is on, pressing either Shift or Esc turns it off.

// Set once a Shift press has toggled Caps Lock; cleared when all Shifts are released.
// Stops the second Shift of a pair from toggling it straight back.
static bool shift_toggled_caps = false;

static void toggle_caps_lock(void) {
    uint8_t mods = get_mods();
    del_mods(MOD_MASK_SHIFT);  // send a clean Caps Lock, without Shift
    tap_code(KC_CAPS);
    set_mods(mods);
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        if (!(get_mods() & MOD_MASK_SHIFT)) shift_toggled_caps = false;
        return;
    }

    // Esc (plain, or the tap of a layer-tap like LT(L_MOUSE, KC_ESC)) turns Caps Lock off.
    bool is_esc = keycode == KC_ESC ||
                  (IS_QK_LAYER_TAP(keycode) && record->tap.count > 0 &&
                   QK_LAYER_TAP_GET_TAP_KEYCODE(keycode) == KC_ESC);
    if (is_esc) {
        if (host_keyboard_led_state().caps_lock) toggle_caps_lock();
        return;
    }

    // Only react to the Shift key being pressed, not to other keys typed while a Shift is held.
    bool is_shift_key = keycode == KC_LSFT || keycode == KC_RSFT ||
                        (IS_QK_MOD_TAP(keycode) && record->tap.count == 0 &&
                         (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT));
    if (!is_shift_key || shift_toggled_caps) return;

    bool caps_on   = host_keyboard_led_state().caps_lock;
    bool both_held = (get_mods() & MOD_MASK_SHIFT) == MOD_MASK_SHIFT;

    if (caps_on || both_held) {
        toggle_caps_lock();
        shift_toggled_caps = true;
    }
}
