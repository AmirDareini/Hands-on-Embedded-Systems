#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * FIX: bound the copy to the destination size and ensure NUL termination.
 * Prefer snprintf / memcpy with an explicit length over strcpy.
 */
int main(void)
{
    char adjacent[8] = "SAFE!!!!";
    char buf[5];
    const char *src = "HelloWorld";

    demo_banner("01 Buffer Overflow — FIXED");

    printf("adjacent before: \"%s\"\n", adjacent);

    /* Copy at most sizeof(buf)-1 chars, then force NUL terminator. */
    strncpy(buf, src, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    printf("buf after safe copy: \"%s\"\n", buf);
    printf("adjacent after:      \"%s\"\n", adjacent);
    demo_note("adjacent remains intact because the copy was bounded.");

    return 0;
}
