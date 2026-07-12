#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * FIX: never copy more bytes than the destination can hold.
 */
int main(void)
{
    int magic = 0x11223344;
    char buf[8];
    int flag = 0;
    const char *src = "VeryLongString";

    demo_banner("04 Stack Corruption — FIXED");

    printf("magic before: 0x%08X  flag=%d\n", (unsigned)magic, flag);

    snprintf(buf, sizeof(buf), "%s", src);

    printf("buf: \"%s\"\n", buf);
    printf("magic after:  0x%08X  flag=%d\n", (unsigned)magic, flag);
    demo_note("Locals remain intact.");

    return 0;
}
