#include "demo.h"
#include <stdio.h>

/*
 * BUG: out-of-bounds read — reading past valid array indices.
 * May return garbage or leak adjacent data (info disclosure).
 */
int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int secret = 0xDEADBEEF;
    int x;

    demo_banner("12 Out-of-Bounds Read — BUGGY");

    printf("secret nearby: 0x%08X\n", (unsigned)secret);

    /* BAD: valid indices are 0..4 */
    x = a[10];

    printf("a[10] read (UB): 0x%08X (%d)\n", (unsigned)x, x);
    demo_note("Result may reflect adjacent stack memory.");

    return 0;
}
