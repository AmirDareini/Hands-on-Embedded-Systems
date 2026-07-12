#include "demo.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/*
 * BUG: misaligned memory access — loading a multi-byte value from an
 * address not aligned to its size. Some MCUs HardFault; others slow down.
 */
int main(void)
{
    uint8_t raw[8];
    uint32_t value;

    demo_banner("16 Misaligned Memory Access — BUGGY");

    memset(raw, 0, sizeof(raw));
    raw[1] = 0x11;
    raw[2] = 0x22;
    raw[3] = 0x33;
    raw[4] = 0x44;

    /* BAD on strict-alignment cores: address of raw[1] is not 4-byte aligned. */
    value = *(uint32_t *)(void *)&raw[1];

    printf("misaligned load result: 0x%08X\n", (unsigned)value);
    demo_note("May HardFault on Cortex-M0/M0+; may work slowly on M3/M4/M7.");

    return 0;
}
