#include "demo.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * FIX: never use a pointer after free; set it to NULL immediately.
 */
int main(void)
{
    char *p = (char *)malloc(16);
    if (!p) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    demo_banner("06 Use-After-Free — FIXED");

    p[0] = 'A';
    printf("before free: p[0]=%c\n", p[0]);

    free(p);
    p = NULL;

    if (p != NULL) {
        p[0] = 'Z';
    } else {
        demo_note("Pointer is NULL; access skipped.");
    }

    return 0;
}
