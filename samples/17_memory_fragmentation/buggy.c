#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * BUG pattern: memory fragmentation — many small allocations interleaved
 * with frees leave free holes that are too small for a large request,
 * even when total free bytes would be enough in theory.
 *
 * This desktop demo illustrates the allocation pattern; whether a large
 * malloc fails depends on the host allocator (which may coalesce).
 */
int main(void)
{
    enum { N = 32, SMALL = 64, LARGE = 1024 };
    void *blocks[N];
    void *big;
    int i;

    demo_banner("17 Memory Fragmentation — BUGGY PATTERN");

    for (i = 0; i < N; i++) {
        blocks[i] = malloc(SMALL);
        if (!blocks[i]) {
            fprintf(stderr, "small malloc failed at %d\n", i);
            break;
        }
    }

    /* Free every other block — creates a checkerboard of holes. */
    for (i = 0; i < N; i += 2) {
        free(blocks[i]);
        blocks[i] = NULL;
    }

    big = malloc(LARGE);
    if (!big) {
        demo_note("Large allocation FAILED — classic fragmentation symptom.");
    } else {
        demo_note("Host allocator coalesced or had enough contiguous space.");
        demo_note("On a tiny embedded heap, this pattern often fails.");
        free(big);
    }

    for (i = 0; i < N; i++) {
        free(blocks[i]);
    }

    return 0;
}
