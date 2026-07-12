#include "demo.h"
#include <stdio.h>
#include <stddef.h>

/*
 * FIX: only write at valid indices [0, size).
 * Treat pointer arithmetic that goes before the base as a hard bug.
 */
int main(void)
{
    char guard[8] = "BEFORE!!";
    char buf[5] = "abcd";
    size_t index = 0;

    demo_banner("02 Buffer Underflow — FIXED");

    printf("guard before: \"%s\"\n", guard);

    /* Write only inside the buffer using a validated index. */
    if (index < sizeof(buf) - 1) {
        buf[index] = 'X';
        buf[sizeof(buf) - 1] = '\0';
    }

    printf("guard after:  \"%s\"\n", guard);
    printf("buf after:    \"%s\"\n", buf);
    demo_note("No write occurred before buf[0].");

    return 0;
}
