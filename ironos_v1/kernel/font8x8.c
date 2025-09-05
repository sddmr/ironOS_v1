#include "font8x8.h"

// Public domain 8x8 bitmap font (subset sufficient for ASCII)
const uint8_t font8x8_basic[256][8] = {
    #include "font8x8_basic.inc"
};
