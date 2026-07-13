#include "demo.h"

void demo_banner(const char *title)
{
    printf("\n========================================\n");
    printf("  %s\n", title);
    printf("========================================\n\n");
}

void demo_section(const char *label)
{
    printf("--- %s ---\n", label);
}

void demo_note(const char *message)
{
    printf("[note] %s\n", message);
}
