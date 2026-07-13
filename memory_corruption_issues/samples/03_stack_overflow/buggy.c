#include "demo.h"
#include <stdio.h>

#ifndef DEMO_DANGEROUS
#define DEMO_DANGEROUS 0
#endif

/*
 * BUG: unbounded recursion consumes stack frames until the stack limit
 * is exceeded (stack overflow). On embedded targets this often HardFaults
 * or corrupts memory below the stack.
 *
 * Default build is SAFE: recursion stops at a depth limit so the machine
 * does not hang. Compile with -DDEMO_DANGEROUS=1 to remove the guard
 * (not recommended).
 */
static int recurse(int depth)
{
    volatile char frame[256]; /* enlarge each frame */
    frame[0] = (char)depth;

#if !DEMO_DANGEROUS
    if (depth >= 64) {
        demo_note("Stopped at depth 64 (safe demo guard).");
        demo_note("Rebuild with -DDEMO_DANGEROUS=1 to remove the guard.");
        return depth;
    }
#endif

    return recurse(depth + 1);
}

int main(void)
{
    demo_banner("03 Stack Overflow — BUGGY");
    demo_note("Educational demo of deep recursion / large frames.");

    printf("Recursion depth reached: %d\n", recurse(0));
    return 0;
}
