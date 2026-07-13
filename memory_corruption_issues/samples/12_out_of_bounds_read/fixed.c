#include "demo.h"
#include <stdio.h>
#include <stddef.h>

/*
 * FIX: validate index against array length before reading.
 */
int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    size_t index = 10;
    int x = -1;

    demo_banner("12 Out-of-Bounds Read — FIXED");

    if (index < (sizeof(a) / sizeof(a[0]))) {
        x = a[index];
        printf("a[%zu] = %d\n", index, x);
    } else {
        printf("index %zu rejected (length=%zu)\n",
               index, sizeof(a) / sizeof(a[0]));
        demo_note("No out-of-bounds read performed.");
    }

    return 0;
}
