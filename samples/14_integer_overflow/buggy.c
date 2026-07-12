#include "demo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * BUG: integer overflow in size calculation.
 * count * sizeof(int) wraps to a tiny value, so malloc undersizes the
 * buffer. A later write that trusts the original count overflows the heap.
 *
 * The overflowed write is intentionally small (extra 32 bytes) so the demo
 * remains educational without thrashing the machine.
 */
int main(void)
{
    size_t count = (SIZE_MAX / sizeof(int)) + 8;
    size_t size = count * sizeof(int); /* wraps */
    int *p;
    size_t i;

    demo_banner("14 Integer Overflow Leading to Corruption — BUGGY");

    printf("count=%zu\n", count);
    printf("sizeof(int)=%zu\n", sizeof(int));
    printf("count * sizeof(int) wrapped to size=%zu\n", size);

    if (size == 0) {
        size = 1; /* malloc(0) is awkward; still far smaller than needed */
    }

    p = (int *)malloc(size);
    if (!p) {
        fprintf(stderr, "malloc failed for wrapped size %zu\n", size);
        return 1;
    }

    demo_note("Allocator received a tiny size due to wraparound.");
    demo_note("Writing a few ints past the block simulates trusting 'count'.");

    /* BAD: treat the block as if it held many ints — overflow past 'size'. */
    for (i = 0; i < (size / sizeof(int)) + 8; i++) {
        p[i] = (int)i;
    }

    printf("Wrote past allocated block (heap overflow via bad size math).\n");
    free(p);
    return 0;
}
