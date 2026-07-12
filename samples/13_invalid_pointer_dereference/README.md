# Invalid Pointer Dereference

## What it is

An **invalid pointer dereference** accesses an address that is not a
valid object of the program — not merely NULL, but forged, truncated, or
stale in a way that points outside owned memory.

```c
uint32_t *p = (uint32_t *)0x1;
*p = 123;  /* invalid */
```

On MCUs, casting integers to pointers is common for MMIO — that is valid
*only* for documented peripheral bases.

## Why it matters in embedded systems

Wrong peripheral base addresses, bad DMA destination pointers, or
corrupted function pointers cause HardFaults or silent hardware misconfig.

## How to prevent

- Obtain pointers from objects, allocators, or verified MMIO maps
- Validate DMA addresses against SRAM ranges
- Use the MPU to catch stray accesses in debug builds

## This sample

| File | Role |
|------|------|
| `buggy.c` | Casts `0x1` to a pointer (access guarded) |
| `fixed.c` | Uses the address of a real local |

Build targets: `13_invalid_pointer_buggy`, `13_invalid_pointer_fixed`
