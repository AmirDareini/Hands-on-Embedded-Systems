#include "demo.h"
#include <stdio.h>

/*
 * BUG: uninitialized memory — reading a variable before assigning a value
 * yields indeterminate ("garbage") data and undefined behavior when used.
 */
static void use(int value)
{
    printf("used value: %d (0x%08X)\n", value, (unsigned)value);
}

int main(void)
{
    int value; /* not initialized */

    demo_banner("15 Uninitialized Memory — BUGGY");

    /* BAD: value holds stack garbage. */
    use(value);

    demo_note("Do not trust the printed number — it is indeterminate.");
    return 0;
}
