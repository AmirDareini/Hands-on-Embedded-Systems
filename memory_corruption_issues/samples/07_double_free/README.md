# Double Free

## What it is

A **double free** calls `free()` twice on the same allocation, corrupting
heap metadata (free lists, chunk headers).

```c
free(p);
free(p);  /* double free */
```

Often paired with use-after-free when the pointer is still used between
the two frees.

## Why it matters in embedded systems

Custom allocators and Newlib/`malloc` on MCUs may abort, HardFault, or
silently link the same chunk twice — later allocations overlap.

## Symptoms

- Crash inside `free` / `malloc`
- ASAN: double-free
- Corrupted subsequent allocations

## How to prevent

- Free once; set pointer to `NULL`
- Centralize teardown in one function
- Reference counting when ownership is shared
- Avoid freeing in both success and error paths without care

## This sample

| File | Role |
|------|------|
| `buggy.c` | Shows double-free pattern (second free guarded by default) |
| `fixed.c` | `safe_free` NULLs the pointer |

Build targets: `07_double_free_buggy`, `07_double_free_fixed`
