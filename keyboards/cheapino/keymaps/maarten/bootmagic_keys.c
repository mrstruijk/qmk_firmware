#include QMK_KEYBOARD_H

// Bootmagic: hold one of these keys while plugging in to jump to the bootloader
// (and clear EEPROM).
// The Cheapino runs on one controller, so QMK's built-in bootmagic checks only one
// key (BOOTMAGIC_ROW/COLUMN, default [0,0] = top-left of the right half).
// This override also accepts the top-right key of the left half.
// Matrix positions come from keyboards/cheapino/keyboard.json.

#define BOOTMAGIC_LEFT_ROW 4  // left half, top row
#define BOOTMAGIC_LEFT_COL 6  // left half, inner column (top-right key)
#define BOOTMAGIC_RIGHT_ROW 0 // right half, top row
#define BOOTMAGIC_RIGHT_COL 0 // right half, inner column (top-left key)

static bool key_down(uint8_t row, uint8_t col) {
    return matrix_get_row(row) & ((matrix_row_t)1 << col);
}

bool bootmagic_should_reset(void) {
    return key_down(BOOTMAGIC_LEFT_ROW, BOOTMAGIC_LEFT_COL) || key_down(BOOTMAGIC_RIGHT_ROW, BOOTMAGIC_RIGHT_COL);
}
