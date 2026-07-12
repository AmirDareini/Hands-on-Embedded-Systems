#include "demo.h"
#include <stdio.h>
#include <stdint.h>

/*
 * FIX: only dereference pointers obtained from valid objects / mapped MMIO
 * that the platform documents. Never invent addresses from integers unless
 * they are known peripheral bases from the datasheet / linker script.
 */
int main(void)
{
    uint32_t local = 0;
    volatile uint32_t *reg = &local; /* valid object */

    demo_banner("13 Invalid Pointer Dereference — FIXED");

    *reg = 0x12345678u;
    printf("wrote to valid object: 0x%08X\n", (unsigned)*reg);
    demo_note("Pointer refers to a real object in this program.");

    return 0;
}
