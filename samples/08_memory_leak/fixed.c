#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * FIX: every successful allocation has a matching free on all paths.
 */
int main(void)
{
    int i;
    size_t used_peak = 0;

    demo_banner("08 Memory Leak — FIXED");

    for (i = 0; i < 8; i++) {
        char *p = (char *)malloc(1024);
        if (!p) {
            fprintf(stderr, "malloc failed at iteration %d\n", i);
            break;
        }
        p[0] = (char)i;
        used_peak = 1024;
        free(p);
    }

    printf("Peak outstanding allocation: %zu bytes (freed each loop).\n",
           used_peak);
    demo_note("No leak — each block was released.");

    return 0;
}
