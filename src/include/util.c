#include <stdint.h>

#define PS2_STATUS 0x64
#define PS2_PORT 0x60

char inPortB(uint16_t port) {
    uint8_t value;

    __asm__ volatile (
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}

uint8_t ps2_read_status(void) {
    return inPortB(PS2_STATUS);
}

uint8_t ps2_read_data(void) {
    return inPortB(PS2_PORT);
}
