#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * FIX: after free, clear the pointer so it cannot be mistaken for valid.
 */
int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("09 Dangling Pointer — FIXED");

    *p = 42;
    printf("value before free: %d\n", *p);

    free(p);
    p = NULL;

    if (p == NULL) {
        demo_note("Pointer cleared; no dangling reference remains.");
    }

    return 0;
}
