#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * FIX: free once, then NULL the pointer so a second free is a no-op.
 */
static void safe_free(void **pp)
{
    if (pp && *pp) {
        free(*pp);
        *pp = NULL;
    }
}

int main(void)
{
    char *p = (char *)malloc(32);
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("07 Double Free — FIXED");

    safe_free((void **)&p);
    safe_free((void **)&p); /* harmless — p is already NULL */

    demo_note("Both free paths are safe because p is NULL after the first.");
    return 0;
}
