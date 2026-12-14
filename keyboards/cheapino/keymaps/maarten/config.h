#pragma once
#define COMBO_ONLY_FROM_LAYER 0   // combos are read from base layer keycodes, whatever layer is active

// The onboard LED expects GRB data. With the board default (RGB), red and green come out swapped.
#undef WS2812_BYTE_ORDER
#define WS2812_BYTE_ORDER WS2812_BYTE_ORDER_GRB

// Both Shifts toggle Caps Lock instead (see caps_lock.c).
#undef BOTH_SHIFTS_TURNS_ON_CAPS_WORD

// macOS ignores very short Caps Lock presses; hold the tapped KC_CAPS longer (default 80 ms).
#undef TAP_HOLD_CAPS_DELAY
#define TAP_HOLD_CAPS_DELAY 200
