#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * BUG: writing before the start of a buffer (underflow).
 * Memory preceding the array — often another local — is overwritten.
 */
int main(void)
{
    char guard[8] = "BEFORE!!";
    char buf[5] = "abcd";

    demo_banner("02 Buffer Underflow — BUGGY");
    demo_note("Educational demo: intentional write before buffer start.");

    printf("guard before: \"%s\"\n", guard);
    printf("buf before:   \"%s\"\n", buf);

    /* BAD: pointer arithmetic goes one byte before buf. */
    *(buf - 1) = 'X';

    printf("guard after:  \"%s\"\n", guard);
    printf("buf after:    \"%s\"\n", buf);
    demo_note("Depending on layout, guard may show the corrupted byte.");

    return 0;
}
