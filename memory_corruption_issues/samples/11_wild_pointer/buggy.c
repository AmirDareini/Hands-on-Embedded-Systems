#include "demo.h"
#include <stdio.h>

#ifndef DEMO_DANGEROUS
#define DEMO_DANGEROUS 0
#endif

/*
 * BUG: wild / uninitialized pointer — p contains an indeterminate address.
 * Writing through it corrupts arbitrary memory.
 *
 * Default build prints the issue without dereferencing.
 */
int main(void)
{
    int *p; /* uninitialized — wild pointer */

    demo_banner("11 Wild / Uninitialized Pointer — BUGGY");

#if DEMO_DANGEROUS
    *p = 5; /* BAD: write to random address */
    printf("wrote via wild pointer\n");
#else
    demo_note("p was never assigned a valid address.");
    printf("indeterminate pointer bits (do not trust): %p\n", (void *)p);
    demo_note("Dereference skipped (safe guard). Use -DDEMO_DANGEROUS=1 to fault.");
#endif

    return 0;
}
