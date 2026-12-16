#pragma once
#define COMBO_ONLY_FROM_LAYER 0   // combos are read from base layer keycodes, whatever layer is active

// Both Shifts toggle Caps Lock instead (see caps_lock.c).
#undef BOTH_SHIFTS_TURNS_ON_CAPS_WORD

// macOS ignores very short Caps Lock presses; hold the tapped KC_CAPS longer (default 80 ms).
#undef TAP_HOLD_CAPS_DELAY
#define TAP_HOLD_CAPS_DELAY 200

// ---------------------------------------------------------------------------
// Home row mods: tap-hold tuning
// TAPPING_TERM itself is set in keyboards/cantor/config.h (150 ms; QMK default 200).
// Chordal Hold and Permissive Hold only act inside that window.
// ---------------------------------------------------------------------------

// Permissive Hold: a mod-tap counts as held if another key is pressed AND released
// while the mod-tap is still down, even before TAPPING_TERM is over.
// Chordal Hold is designed to work together with this (or with HOLD_ON_OTHER_KEY_PRESS);
// without one of them, Chordal Hold barely changes anything.
// Default: off. On/off switch, no value. Remove this line to go back to plain behaviour.
#define PERMISSIVE_HOLD

// Hold On Other Key Press, per key: chosen keys count as held the moment another key
// is pressed (no need to release it first). Used only for the Shift keys, see
// get_hold_on_other_key_press() in tap_hold.c. Default: off.
// To enable: uncomment the line below AND the function in tap_hold.c.
// #define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Chordal Hold ("opposite hands rule"): if you press a mod-tap and then, within
// TAPPING_TERM, another key on the SAME hand, the mod-tap is settled as a TAP.
// Example: rolling S then T on the left hand gives "st", never Alt+t.
// Mod + key on OPPOSITE hands still works as a hold (via PERMISSIVE_HOLD above).
// Several same-hand mods together (e.g. Ctrl+Shift) still work, and combos are exempt.
// Which key belongs to which hand is set in chordal_hold_layout in keymap.c.
// Default: off. On/off switch, no value. No effect after TAPPING_TERM has passed.
#define CHORDAL_HOLD

// Flow Tap: a mod-tap/layer-tap pressed within FLOW_TAP_TERM ms of the previous key
// is always a TAP. It turns holds off while you are typing fast, and the letter is
// sent at once (less lag). Only applies when both keys are letters, , . ; / or Space,
// and not while Ctrl/GUI/Alt is already held (so hotkeys keep working).
// Default: off (undefined). QMK recommends 150 as a starting point.
// Lower value  (e.g. 80-100): mods trigger more easily right after typing; fewer
//              accidental mods are filtered out. Good if you are fast and precise.
// Higher value (e.g. 175-200): stronger protection against accidental mods, but you
//              must pause a little longer after typing before holding a mod or the
//              Space/NUM layer.
// Reasonable range: min 50, max about TAPPING_TERM (150 here). Values far above
// TAPPING_TERM make deliberate mods after typing feel sluggish.
// Set to 0 or remove the line to disable.
#define FLOW_TAP_TERM 150

// Flow Tap term for the Space/NUM thumb key, LT(L_NUM, KC_SPACE) only (see tap_hold.c).
// Typing "!" etc. means: letter, then hold Space for NUM right away. With the full
// FLOW_TAP_TERM (150) that Space was often forced to a plain space ("He Q" instead
// of "He!"). This shorter window still blocks fast space-to-letter rolls from
// turning into digits ("he2ent"), but lets a deliberate hold through sooner.
// Default: none (Space would use FLOW_TAP_TERM, 150).
// Lower value  (e.g. 50-70): NUM layer is reachable almost right after a letter;
//              fast typists may get stray digits/symbols when rolling off Space.
// Higher value (e.g. 110-150): fewer stray digits, but you must pause longer
//              after a letter before holding Space; at 150 it behaves as before.
// 0 disables Flow Tap for Space entirely (most accidental digits).
// Reasonable range: min 50, max FLOW_TAP_TERM (150).
// Set to 0: at 90, symbols typed mid-word (I'm, "(") still often failed, because
// any window blocks a fast Space-hold right after a letter. If stray digits appear
// when rolling off Space, try 50.
#define FLOW_TAP_TERM_SPACE 0

// ---------------------------------------------------------------------------
// Bootmagic: hold this key while plugging in a half to jump to the bootloader
// (and clear EEPROM). The outer columns are broken off, so the keyboard default
// (outer top corners, [0,0] and [4,5]) is unreachable.
// Use the inner top keys instead: top-right of the left half, top-left of the right half.
// Matrix positions come from keyboards/cantor/keyboard.json.
// ---------------------------------------------------------------------------
#undef BOOTMAGIC_ROW
#undef BOOTMAGIC_COLUMN
#define BOOTMAGIC_ROW 0        // left half, top row
#define BOOTMAGIC_COLUMN 5     // left half, inner column (top-right key)

#undef BOOTMAGIC_ROW_RIGHT
#undef BOOTMAGIC_COLUMN_RIGHT
#define BOOTMAGIC_ROW_RIGHT 4    // right half, top row (right-half rows are 4-7)
#define BOOTMAGIC_COLUMN_RIGHT 0 // right half, inner column (top-left key)


// ---------------------------------------------------------------------------
// Mouse wheel (MS_WHLU/D/L/R), accelerated mode (QMK default mode).
// QMK defaults in brackets.
// ---------------------------------------------------------------------------
#define MOUSEKEY_WHEEL_DELAY 10         // ms before first scroll step after press [10]
#define MOUSEKEY_WHEEL_INTERVAL 120     // ms between scroll steps; lower = faster [80]
#define MOUSEKEY_WHEEL_DELTA 1          // lines per step [1]
#define MOUSEKEY_WHEEL_MAX_SPEED 3      // max steps per scroll action [8]
#define MOUSEKEY_WHEEL_TIME_TO_MAX 60   // steps until max speed; lower = reaches max sooner [40]


