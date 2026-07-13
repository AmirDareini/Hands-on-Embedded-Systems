# Memory Leak

## What it is

A **memory leak** allocates memory that is never released. It does not
directly overwrite other data, but it shrinks available RAM until
`malloc` fails or the system becomes unstable.

```c
char *p = malloc(1024);
/* forgot free(p) */
```

## Why it matters in embedded systems

Devices may run for months. A leak of a few dozen bytes per request will
eventually exhaust SRAM. Embedded systems often minimize or avoid the
heap for this reason.

## Consequences

- Allocation failures under long uptime
- Watchdog resets when a critical alloc fails
- Increased fragmentation risk (see sample 17)

## How to detect

- Heap high-water metrics
- Valgrind / LeakSanitizer on host
- Pair alloc/free counts in debug builds

## How to prevent

- Match every `malloc` with `free` on all paths (including errors)
- Prefer static pools with fixed lifetimes
- RAII-like patterns in C++ firmware; ownership comments in C
- Avoid allocating in interrupt context

## This sample

| File | Role |
|------|------|
| `buggy.c` | Allocates in a loop without freeing |
| `fixed.c` | Frees each block before the next iteration |

Build targets: `08_memory_leak_buggy`, `08_memory_leak_fixed`
