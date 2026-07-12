#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * FIX: check for NULL before every dereference; handle allocation failure.
 */
int main(void)
{
    int *p = (int *)malloc(sizeof(int));

    demo_banner("10 Null Pointer Dereference — FIXED");

    if (p == NULL) {
        fprintf(stderr, "allocation failed — refusing to dereference\n");
        return 1;
    }

    *p = 10;
    printf("value: %d\n", *p);
    demo_note("NULL check passed before write.");

    free(p);
    return 0;
}
