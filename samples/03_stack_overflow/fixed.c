#include "demo.h"
#include <stdio.h>

/*
 * FIX: avoid unbounded recursion; use an iterative algorithm and keep
 * large buffers off the stack (static/BSS or heap with care).
 */
static int sum_iterative(int n)
{
    int total = 0;
    int i;

    for (i = 0; i < n; i++) {
        total += i;
    }
    return total;
}

int main(void)
{
    int result;

    demo_banner("03 Stack Overflow — FIXED");

    result = sum_iterative(10000);
    printf("Iterative result: %d\n", result);
    demo_note("Constant stack usage — no deep call chain.");

    return 0;
}
