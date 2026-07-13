# Buffer Underflow

## What it is

A **buffer underflow** writes (or reads) *before* the beginning of a
buffer, corrupting memory that precedes it.

```c
char buf[5];
*(buf - 1) = 'X';  /* write before start */
```

## Why it matters in embedded systems

Underflows often come from off-by-one pointer math, reverse loops that
decrement past zero, or DMA descriptors with wrong base addresses.
Preceding memory may hold another variable, a canary, or a linked-list
header used by a memory pool.

## What gets corrupted

- Locals allocated “before” the buffer in the stack frame
- Heap chunk headers when the buffer is dynamically allocated
- Neighboring fields in a packed structure

## Symptoms

- Data that “shouldn’t change” suddenly changes
- HardFault if the address falls outside mapped SRAM
- Subtle protocol / state-machine bugs

## How to detect

- AddressSanitizer (detects underflows on heap; stack depends on tooling)
- Unit tests with known neighbor patterns

## How to prevent

- Index only in `[0, length)`
- Prefer indexed access over raw `ptr - n` adjustments
- Validate loop bounds when iterating backwards
- For DMA, assert base address and length before start

## This sample

| File | Role |
|------|------|
| `buggy.c` | Writes `*(buf - 1)` |
| `fixed.c` | Writes only at a validated index |

Build targets: `02_buffer_underflow_buggy`, `02_buffer_underflow_fixed`
