#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * BUG: use-after-free — access memory after free().
 * The block may be reused; writes corrupt a new owner of that memory.
 */
int main(void)
{
    char *p = (char *)malloc(16);
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("06 Use-After-Free — BUGGY");

    p[0] = 'A';
    printf("before free: p[0]=%c\n", p[0]);

    free(p);

    /* BAD: p is no longer valid. */
    p[0] = 'Z';
    printf("after free (UB): wrote through freed pointer\n");
    demo_note("ASAN would flag this as heap-use-after-free.");

    return 0;
}
