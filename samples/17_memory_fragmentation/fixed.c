#include "demo.h"
#include <stdio.h>
#include <string.h>

/*
 * FIX (embedded-oriented): avoid general-purpose heap churn.
 * Use fixed-size pools / static buffers so free space stays predictable.
 */
enum { POOL_SLOTS = 32, SLOT_SIZE = 64 };

static unsigned char pool[POOL_SLOTS][SLOT_SIZE];
static int used[POOL_SLOTS];

static void *pool_alloc(void)
{
    int i;
    for (i = 0; i < POOL_SLOTS; i++) {
        if (!used[i]) {
            used[i] = 1;
            return pool[i];
        }
    }
    return NULL;
}

static void pool_free(void *p)
{
    int i;
    for (i = 0; i < POOL_SLOTS; i++) {
        if (p == pool[i]) {
            used[i] = 0;
            return;
        }
    }
}

int main(void)
{
    void *a;
    void *b;
    unsigned char large_static[1024];

    demo_banner("17 Memory Fragmentation — FIXED");

    a = pool_alloc();
    b = pool_alloc();
    if (!a || !b) {
        fprintf(stderr, "pool exhausted\n");
        return 1;
    }

    memset(a, 1, SLOT_SIZE);
    memset(b, 2, SLOT_SIZE);
    pool_free(a);
    pool_free(b);

    memset(large_static, 0, sizeof(large_static));
    printf("large buffer is static (%zu bytes) — no heap fragmentation\n",
           sizeof(large_static));
    demo_note("Pools and static buffers keep memory layout deterministic.");

    return 0;
}
