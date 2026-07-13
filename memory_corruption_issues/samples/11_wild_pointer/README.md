# Wild / Uninitialized Pointer

## What it is

A **wild pointer** (uninitialized pointer) holds whatever leftover bits
were on the stack/register — not a known-valid address.

```c
int *p;
*p = 5;  /* writes to a random address */
```

## Why it matters in embedded systems

Uninitialized automatic storage is common when warnings are ignored.
A wild write can hit peripheral MMIO, another task’s stack, or flash-mapped
regions — catastrophic on devices without an MMU.

## How to prevent

- Always initialize: `int *p = NULL;` or `int *p = &obj;`
- Enable `-Wuninitialized` / treat warnings as errors
- Prefer declaration at first assignment (C99)

## This sample

| File | Role |
|------|------|
| `buggy.c` | Declares `int *p` without init (deref guarded) |
| `fixed.c` | Points `p` at a real `int` |

Build targets: `11_wild_pointer_buggy`, `11_wild_pointer_fixed`
