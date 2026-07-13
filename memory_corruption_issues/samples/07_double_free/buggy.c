#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

#ifndef DEMO_DANGEROUS
#define DEMO_DANGEROUS 0
#endif

/*
 * BUG: double free — calling free() twice on the same allocation corrupts
 * heap metadata and may crash in the allocator.
 *
 * Default build demonstrates the pattern but skips the second free so the
 * process stays stable. Use -DDEMO_DANGEROUS=1 to perform the double free.
 */
int main(void)
{
    char *p = (char *)malloc(32);
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("07 Double Free — BUGGY");

    free(p);
    demo_note("First free completed.");

#if DEMO_DANGEROUS
    free(p); /* BAD: second free of same block */
    demo_note("Second free executed (dangerous).");
#else
    demo_note("Second free skipped (safe guard).");
    demo_note("Rebuild with -DDEMO_DANGEROUS=1 to trigger double free.");
    (void)p; /* still dangling — do not free again */
#endif

    return 0;
}
