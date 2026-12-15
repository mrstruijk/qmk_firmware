// Layer names, shared by keymap.c and tap_hold.c.

#pragma once

enum cheapino_keymap_layers {
    L_BASE = 0,
    L_GAME,  // right above base, so the held layers below (NUM, FUN, ...) take priority over it
    L_NAV,
    L_NUM,
    L_MOUSE,
    L_FUN,
    L_GNUM,
};
