#include "demo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * FIX: check for overflow before multiplying; reject impossible sizes.
 */
static int checked_mul_size(size_t count, size_t elem, size_t *out)
{
    if (elem != 0 && count > SIZE_MAX / elem) {
        return -1; /* would overflow */
    }
    *out = count * elem;
    return 0;
}

int main(void)
{
    size_t count = 100;
    size_t size = 0;
    int *p;

    demo_banner("14 Integer Overflow Leading to Corruption — FIXED");

    if (checked_mul_size(count, sizeof(int), &size) != 0) {
        fprintf(stderr, "size overflow — allocation refused\n");
        return 1;
    }

    p = (int *)malloc(size);
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    memset(p, 0, size);
    printf("allocated and cleared %zu bytes for %zu ints\n", size, count);
    demo_note("Multiplication was checked before malloc.");

    free(p);
    return 0;
}
