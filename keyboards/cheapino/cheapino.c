#include "wait.h"
#include "quantum.h"

// This is to keep state between callbacks, when it is 0 the
// initial RGB flash is finished
static uint8_t hue_countdown = 50;

// These are to keep track of user selected color, so we
// can restore it after RGB flash
uint8_t _hue;
uint8_t _saturation;
uint8_t _value;

// Do a little 2.5 seconds display of the different colors
// Use the deferred executor so the LED flash dance does not
// stop us from using the keyboard.
// https://docs.qmk.fm/#/custom_quantum_functions?id=deferred-executor-registration
uint32_t flash_led(uint32_t next_trigger_time, void *cb_arg) {
    rgblight_sethsv(hue_countdown * 5, 230, 70);
    hue_countdown--;
    if (hue_countdown == 0) {
        // Finished, reset to user chosen led color
        rgblight_sethsv(_hue, _saturation, _value);
        return 0;
    } else {
        return 50;
    }
}

void keyboard_post_init_user(void) {
    //debug_enable=true;
    //debug_matrix=true;
    //debug_keyboard=true;
    //debug_mouse=true;

    // Store user selected rgb hsv:
    _hue = rgblight_get_hue();
    _saturation = rgblight_get_sat();
    //_value = rgblight_get_val();
    _value = 15; // set intentionally low because it is a bright little light

    // Flash a little on start
    defer_exec(50, flash_led, NULL);
}

// Make the builtin RGB led show different colors per layer:
// Kanagawa color palette
// L_BASE (0): Wave Blue
// L_GAME (1): Samurai Red
// L_NAV (2): Spring Green
// L_NUM (3): Autumn Yellow
// L_MOUSE (4): Sakura Pink
// L_FUN (5): Winter Purple
uint8_t get_hue(uint8_t layer) {
    switch (layer) {
        case 5:  // L_FUN - Winter Purple
            return 191;  // ~270° in 0-255 scale
        case 4:  // L_MOUSE - Sakura Pink
            return 234;  // ~330° in 0-255 scale
        case 3:  // L_NUM - Autumn Yellow
            return 28;   // ~40° in 0-255 scale
        case 2:  // L_NAV - Spring Green
            return 85;   // ~120° in 0-255 scale
        case 1:  // L_GAME - Samurai Red
            return 0;    // ~0° in 0-255 scale
        default: // L_BASE - Wave Blue
            return 142;  // ~200° in 0-255 scale
    }
}

// Set the LED to the layer color. While Caps Lock is on, the color is
// washed out to white (saturation 0), so Caps Lock is visible on every layer.
static void update_led(layer_state_t state, bool caps_lock) {
    // Ignore color changes while the startup animation runs
    if (hue_countdown > 0) {
        return;
    }

    uint8_t sat = caps_lock ? 0 : _saturation;
    uint8_t val = rgblight_get_val();
    uint8_t hue = get_hue(get_highest_layer(state));
    rgblight_sethsv_noeeprom(hue, sat, val);  // noeeprom: no flash write on every layer change
}

layer_state_t layer_state_set_user(layer_state_t state) {
    update_led(state, host_keyboard_led_state().caps_lock);
    return state;
}

// Called when the host reports a new Caps Lock / Num Lock state.
bool led_update_user(led_t led_state) {
    update_led(layer_state, led_state.caps_lock);
    return true;
}
