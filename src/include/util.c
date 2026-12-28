#include <stdint.h>
#include "util.h"

#define PS2_STATUS 0x64
#define PS2_PORT 0x60

/*
Keyboard Util
basic keyboard implementation
Dec 28, 2026
*/

uint8_t ps2_read_status(void) {
    return inb(PS2_STATUS);
}

uint8_t ps2_read_data(void) {
    return inb(PS2_PORT);
}


