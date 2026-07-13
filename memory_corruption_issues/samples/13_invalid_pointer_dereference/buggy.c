#include "demo.h"
#include <stdio.h>
#include <stdint.h>

#ifndef DEMO_DANGEROUS
#define DEMO_DANGEROUS 0
#endif

/*
 * BUG: invalid pointer dereference — address is non-NULL but does not
 * belong to a valid object of the program (e.g. forged absolute address).
 *
 * Default build does not touch the fake address.
 */
int main(void)
{
    /* Fabricated address — not a valid object in this process. */
    volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)0x1;

    demo_banner("13 Invalid Pointer Dereference — BUGGY");

    printf("forged pointer: %p\n", (void *)reg);

#if DEMO_DANGEROUS
    *reg = 0x12345678u; /* BAD: invalid address access */
#else
    demo_note("Would write to an address outside program objects.");
    demo_note("Skipped (safe guard). Use -DDEMO_DANGEROUS=1 to fault.");
#endif

    return 0;
}
