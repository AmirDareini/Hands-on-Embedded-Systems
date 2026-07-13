#include "demo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * FIX: never write more bytes than were allocated; track capacity.
 */
int main(void)
{
    const size_t cap = 20;
    char *p;
    char *q;

    demo_banner("05 Heap Overflow — FIXED");

    p = (char *)malloc(cap);
    q = (char *)malloc(cap);
    if (!p || !q) {
        fprintf(stderr, "malloc failed\n");
        free(p);
        free(q);
        return 1;
    }

    memset(q, 'B', cap);
    q[cap - 1] = '\0';

    memset(p, 'A', cap);
    p[cap - 1] = '\0';

    printf("p: \"%s\"\n", p);
    printf("q: \"%s\"\n", q);
    demo_note("Both blocks remain intact.");

    free(p);
    free(q);
    return 0;
}
