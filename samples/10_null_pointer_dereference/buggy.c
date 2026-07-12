#include "demo.h"
#include <stdio.h>

#ifndef DEMO_DANGEROUS
#define DEMO_DANGEROUS 0
#endif

/*
 * BUG: null pointer dereference — accessing memory through NULL.
 * On desktop this usually segfaults; on Cortex-M it typically HardFaults
 * (address 0 may be vector table / invalid).
 *
 * Default build skips the actual dereference so the demo stays runnable.
 */
int main(void)
{
    int *p = NULL;

    demo_banner("10 Null Pointer Dereference — BUGGY");

    printf("p = %p\n", (void *)p);

#if DEMO_DANGEROUS
    *p = 10; /* BAD: HardFault / segfault */
    printf("wrote %d\n", *p);
#else
    demo_note("Dereference skipped (safe guard).");
    demo_note("Rebuild with -DDEMO_DANGEROUS=1 to trigger the fault.");
    if (p == NULL) {
        fprintf(stderr, "Would crash: *NULL = 10\n");
    }
#endif

    return 0;
}
