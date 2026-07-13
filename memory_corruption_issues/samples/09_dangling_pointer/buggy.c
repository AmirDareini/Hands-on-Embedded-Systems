#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * BUG: dangling pointer — after free(), p still holds the old address.
 * Any later dereference is use-after-free / undefined behavior.
 */
int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("09 Dangling Pointer — BUGGY");

    *p = 42;
    printf("value before free: %d\n", *p);

    free(p);
    /* p is now dangling — still non-NULL but invalid */

    printf("dangling address still held: %p\n", (void *)p);

    /* BAD: dereference of dangling pointer */
    *p = 5;
    printf("wrote via dangling pointer (UB): %d\n", *p);

    return 0;
}
