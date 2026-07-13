#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * BUG: overflow inside a stack frame corrupts neighboring locals and can
 * smash the saved return address — stack corruption without necessarily
 * exhausting the whole stack region.
 */
int main(void)
{
    int magic = 0x11223344;
    char buf[8];
    int flag = 0;

    demo_banner("04 Stack Corruption — BUGGY");

    printf("magic before: 0x%08X  flag=%d\n", (unsigned)magic, flag);

    /* BAD: string longer than buf; may overwrite flag / magic / return addr. */
    strcpy(buf, "VeryLongString");

    printf("buf: \"%s\"\n", buf);
    printf("magic after:  0x%08X  flag=%d\n", (unsigned)magic, flag);
    demo_note("Corrupted locals illustrate in-frame stack corruption.");

    return 0;
}
