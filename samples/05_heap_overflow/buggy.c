#include "demo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * BUG: writing past a malloc'd block corrupts neighboring heap data or
 * allocator metadata (heap overflow).
 */
int main(void)
{
    char *p;
    char *q;

    demo_banner("05 Heap Overflow — BUGGY");

    p = (char *)malloc(20);
    q = (char *)malloc(20);
    if (!p || !q) {
        fprintf(stderr, "malloc failed\n");
        free(p);
        free(q);
        return 1;
    }

    memset(q, 'B', 20);
    q[19] = '\0';
    printf("q before: \"%s\"\n", q);

    /* BAD: allocated 20 bytes but write 40. */
    memset(p, 'A', 40);

    printf("q after (may be corrupted): \"%s\"\n", q);
    demo_note("Neighboring chunk or heap metadata may be damaged.");

    free(p);
    free(q);
    return 0;
}
