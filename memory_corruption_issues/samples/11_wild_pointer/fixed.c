#include "demo.h"
#include <stdio.h>

/*
 * FIX: initialize pointers before use — to a real object or to NULL.
 */
int main(void)
{
    int value = 0;
    int *p = &value; /* valid initialization */

    demo_banner("11 Wild / Uninitialized Pointer — FIXED");

    *p = 5;
    printf("value via pointer: %d\n", value);
    demo_note("Pointer was initialized to a known object.");

    return 0;
}
