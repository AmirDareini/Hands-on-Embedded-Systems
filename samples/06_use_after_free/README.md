# Use-After-Free

## What it is

**Use-after-free (UAF)** means reading or writing memory after it was
released with `free()` (or returned to a pool).

```c
free(p);
*p = 'A';  /* UAF */
```

Closely related: **dangling pointers** still hold the old address; using
them *is* use-after-free.

## Why it matters in embedded systems

After `free`, the same address may be handed to another module (e.g. a
network buffer). A late write then corrupts unrelated state — classic
source of Heisenbugs in long-running firmware.

## What gets corrupted

- Whatever newly owns the recycled block
- Heap metadata if the write hits headers

## Symptoms

- ASAN: heap-use-after-free
- Intermittent corruption after reallocations
- HardFault if the page/region was unmapped (rare on bare metal)

## How to prevent

- Set pointers to `NULL` after `free`
- Single ownership; clear all aliases
- Prefer static pools with explicit “in use” flags
- Lifetime reviews for callbacks / ISRs holding pointers

## This sample

| File | Role |
|------|------|
| `buggy.c` | Writes through `p` after `free(p)` |
| `fixed.c` | NULLs the pointer and guards access |

Build targets: `06_use_after_free_buggy`, `06_use_after_free_fixed`
