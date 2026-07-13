# Misaligned Memory Access

## What it is

**Misaligned access** loads or stores multi-byte data at an address not
divisible by the type’s alignment (e.g. `uint32_t` at `0x1001`).

```c
uint8_t raw[8];
uint32_t v = *(uint32_t *)&raw[1];  /* often misaligned */
```

## Why it matters in embedded systems

- Cortex-M0 / M0+: unaligned access → HardFault
- M3/M4/M7: may allow unaligned access but with a performance penalty
- DMA engines often require aligned buffers

Compilers insert **padding** in structs to keep members aligned.

## How to prevent

- Use `memcpy` for unaligned wire formats
- Mark packed structs carefully; access via `memcpy` if needed
- Align DMA buffers (`alignas` / linker attributes)
- Prefer natural alignment for hot paths

## This sample

| File | Role |
|------|------|
| `buggy.c` | Casts `&raw[1]` to `uint32_t *` and loads |
| `fixed.c` | Uses `memcpy` for a portable load |

Build targets: `16_misaligned_buggy`, `16_misaligned_fixed`
