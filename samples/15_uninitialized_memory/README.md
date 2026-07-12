# Uninitialized Memory

## What it is

**Uninitialized memory** is storage that has not been assigned a value.
Reading it yields indeterminate data.

```c
int value;
use(value);  /* garbage */
```

`malloc` memory is also uninitialized until written (`calloc` zeros).

## Why it matters in embedded systems

Garbage values can take invalid `enum`/state-machine paths, produce wrong
DAC/PWM outputs, or fail CRC checks intermittently after power cycles
(stack contents differ).

## How to prevent

- Initialize at declaration
- `memset` / `calloc` for buffers
- Enable compiler warnings for uninitialized use
- Static analysis

## This sample

| File | Role |
|------|------|
| `buggy.c` | Passes uninitialized `int` to `use` |
| `fixed.c` | Initializes scalar and zeros a buffer |

Build targets: `15_uninit_memory_buggy`, `15_uninit_memory_fixed`
