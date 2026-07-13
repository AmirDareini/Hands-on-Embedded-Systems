# Dangling Pointer

## What it is

A **dangling pointer** still stores the address of memory that is no
longer valid (freed, returned stack frame, or remapped region).

```c
free(p);
*p = 5;  /* p dangles; this is use-after-free */
```

Dangling pointers often *lead to* use-after-free when dereferenced.

## Why it matters in embedded systems

Callbacks, ISR deferred work, and RTOS queues frequently stash pointers.
If the object is freed while a message is still queued, the consumer
holds a dangling pointer.

## How to prevent

- `p = NULL` after `free`
- Invalidate all aliases (struct fields, globals)
- Lifetime rules: owner frees; others only borrow while owner lives
- For stack addresses: never return `&local` to callers

## This sample

| File | Role |
|------|------|
| `buggy.c` | Frees then writes through dangling `p` |
| `fixed.c` | Sets `p = NULL` after free |

Build targets: `09_dangling_pointer_buggy`, `09_dangling_pointer_fixed`
