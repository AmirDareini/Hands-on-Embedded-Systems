#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * FIX: initialize scalars at declaration; zero buffers before use.
 */
static void use(int value)
{
    printf("used value: %d\n", value);
}

int main(void)
{
    int value = 0;
    char buf[8];

    demo_banner("15 Uninitialized Memory — FIXED");

    memset(buf, 0, sizeof(buf));
    use(value);
    printf("buf[0]=%d after memset\n", (int)buf[0]);
    demo_note("All reads observe defined values.");

    return 0;
}
