# Stack Overflow

## What it is

A **stack overflow** occurs when the call stack grows beyond its allocated
region — typically from deep/infinite recursion or very large local
arrays.

```c
void recurse(void) { recurse(); }
```

This is different from *stack corruption* (overwriting within a frame):
here the *entire stack region* is exhausted.

## Why it matters in embedded systems

RTOS tasks often have small fixed stacks (1–4 KiB). One large `uint8_t
buf[2048]` on the stack, or recursive parsing, can exhaust the task stack
and smash into another task’s stack or the heap.

## What gets corrupted

- Memory below the stack (heap, globals, another task stack)
- Exception stack / MSP on Cortex-M if the main stack overflows
- Watchdog / HardFault handlers may not recover cleanly

## Symptoms

- HardFault with stacked PC deep in recursion
- Random resets under load
- Stack watermark tools show 100% usage

## How to detect

- Stack high-water marks (FreeRTOS `uxTaskGetStackHighWaterMark`)
- MPU stack guards
- Limit recursion depth in design reviews

## How to prevent

- Prefer iteration over recursion
- Keep large buffers in static storage or carefully sized heap pools
- Size RTOS stacks with margin; measure under worst-case load
- Avoid VLAs and large automatic arrays

## This sample

| File | Role |
|------|------|
| `buggy.c` | Deep recursion with large frames (guarded by default) |
| `fixed.c` | Equivalent work done iteratively |

Build targets: `03_stack_overflow_buggy`, `03_stack_overflow_fixed`
