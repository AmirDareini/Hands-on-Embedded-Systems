#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * BUG: memory leak — allocated memory is never freed.
 * Does not directly corrupt memory, but exhausts RAM over time.
 */
int main(void)
{
    int i;
    size_t leaked = 0;

    demo_banner("08 Memory Leak — BUGGY");

    for (i = 0; i < 8; i++) {
        char *p = (char *)malloc(1024);
        if (!p) {
            fprintf(stderr, "malloc failed at iteration %d\n", i);
            break;
        }
        p[0] = (char)i;
        leaked += 1024;
        /* BAD: no free(p) — block is leaked each iteration */
    }

    printf("Leaked approximately %zu bytes (demo scale).\n", leaked);
    demo_note("On a device with little SRAM this eventually fails allocations.");

    return 0;
}
