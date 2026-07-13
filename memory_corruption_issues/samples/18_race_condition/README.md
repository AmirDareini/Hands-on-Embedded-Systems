# Race Conditions on Shared Memory

## What it is

A **race condition** (data race) occurs when concurrent threads/ISRs
access shared memory without proper synchronization, and at least one
access is a write. Results become nondeterministic or corrupted.

```c
counter = counter + 1;  /* not atomic without a lock/atomic */
```

## Why it matters in embedded systems

Firmware mixes main loops, RTOS tasks, and interrupts. Shared flags,
ring buffers, and DMA completion state must be synchronized (critical
sections, atomics, or lock-free designs with clear memory ordering).

## Symptoms

- Counters that “lose” increments
- Corrupted linked lists / queues
- Heisenbugs that vanish under the debugger

## How to prevent

- Mutexes / critical sections around shared data
- C11 `_Atomic` / `stdatomic.h` for simple scalars
- Disable interrupts briefly for tiny bare-metal shared updates
- Single-writer designs where possible
- ThreadSanitizer on host builds

## This sample

| File | Role |
|------|------|
| `buggy.c` | Two threads increment without a lock |
| `fixed.c` | Same increment protected by `mtx_t` |

Uses Win32 threads on Windows and pthreads elsewhere. Build targets:
`18_race_buggy`, `18_race_fixed`
