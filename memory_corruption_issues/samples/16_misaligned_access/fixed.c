#include "demo.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/*
 * FIX: use memcpy to perform potentially unaligned loads/stores portably,
 * or align the data structure properly.
 */
int main(void)
{
    uint8_t raw[8];
    uint32_t value;

    demo_banner("16 Misaligned Memory Access — FIXED");

    memset(raw, 0, sizeof(raw));
    raw[1] = 0x11;
    raw[2] = 0x22;
    raw[3] = 0x33;
    raw[4] = 0x44;

    memcpy(&value, &raw[1], sizeof(value));

    printf("portable load result: 0x%08X\n", (unsigned)value);
    demo_note("memcpy handles unaligned sources safely on all targets.");

    return 0;
}
