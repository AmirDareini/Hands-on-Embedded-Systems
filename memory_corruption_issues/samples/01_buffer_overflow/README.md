# Buffer Overflow

## What it is

A **buffer overflow** happens when software writes past the end of a
fixed-size buffer and overwrites adjacent memory.

Classic example:

```c
char buf[5];
strcpy(buf, "HelloWorld");  /* needs 11 bytes including NUL */
```

## Why it matters in embedded systems

On MCUs (Cortex-M, RISC-V, ESP32, STM32), there is often no MMU and
limited RAM. Overwriting stack locals, RTOS task control blocks, or
peripheral register mirrors can cause HardFaults, silent data corruption,
or unsafe device behavior.

## What gets corrupted

- Neighboring local variables on the stack
- Saved frame pointer / return address (stack-based overflows)
- Heap allocator metadata (if the buffer lives on the heap)
- RTOS structures placed next to the buffer

## Symptoms

- HardFault / Segmentation fault
- Corrupted sensor readings or configuration
- Delayed crashes (corruption now, fail later)
- Security issues if attacker-controlled input reaches the buffer

## How to detect

- AddressSanitizer / Valgrind (desktop)
- Stack canaries
- MPU / MPU-backed stack guards on Cortex-M

## How to prevent

- Always know destination capacity
- Prefer `snprintf`, `strncpy` + explicit NUL, or `memcpy` with length
- Validate input lengths before copying
- Avoid `strcpy`, `gets`, unbounded `scanf("%s")`

## This sample

| File | Role |
|------|------|
| `buggy.c` | `strcpy` past `buf[5]` may smash `adjacent` |
| `fixed.c` | Bounded `strncpy` keeps neighbors intact |

Build targets: `01_buffer_overflow_buggy`, `01_buffer_overflow_fixed`
