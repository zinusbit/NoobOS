#include <stdint.h>
#include "time.h"
#include "util.h"

#define CMOS_PORT 0x70
#define CMOS_MODE 0x71

uint8_t cmos_read(uint8_t reg) {
    outb(CMOS_PORT, reg);
    return inb(0x71);
}

uint8_t bcd_to_binary(uint8_t value) {
    return (value & 0x0F) +
           ((value >> 4) * 10);
}

uint8_t rtc_seconds(void)
{
    return cmos_read(0x00);
}

uint8_t rtc_minutes(void)
{
    return cmos_read(0x02);
}

uint8_t rtc_hours(void)
{
    return cmos_read(0x04);
}






