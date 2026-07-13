# Null Pointer Dereference

## What it is

A **null pointer dereference** reads or writes through a pointer whose
value is `NULL` (address 0).

```c
int *p = NULL;
*p = 10;  /* HardFault / segfault */
```

## Why it matters in embedded systems

On many MCUs, address 0 is the interrupt vector table or is unmapped.
Dereferencing NULL is an immediate HardFault — a common failure mode when
`malloc` returns NULL and the code does not check.

## How to prevent

- Check `malloc` / driver `get` results
- Check function arguments that are pointers
- Use assertions in debug builds (`assert(p != NULL)`)
- Static analysis for unchecked pointer use

## This sample

| File | Role |
|------|------|
| `buggy.c` | Sets `p = NULL` (dereference guarded by default) |
| `fixed.c` | Allocates and checks before use |

Build targets: `10_null_pointer_buggy`, `10_null_pointer_fixed`
