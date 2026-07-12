#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * BUG: strcpy copies past the end of a fixed-size buffer.
 * Adjacent stack memory (canary, saved registers, return address, or
 * neighboring locals) can be overwritten.
 */
int main(void)
{
    char adjacent[8] = "SAFE!!!!";
    char buf[5];

    demo_banner("01 Buffer Overflow — BUGGY");
    demo_note("Educational demo: intentional out-of-bounds write.");

    printf("adjacent before: \"%s\"\n", adjacent);

    /* BAD: "HelloWorld" needs 11 bytes including NUL; buf only has 5. */
    strcpy(buf, "HelloWorld");

    printf("buf after overflow: \"%s\"\n", buf);
    printf("adjacent after:     \"%s\"\n", adjacent);
    demo_note("If adjacent changed, neighboring memory was corrupted.");

    return 0;
}
