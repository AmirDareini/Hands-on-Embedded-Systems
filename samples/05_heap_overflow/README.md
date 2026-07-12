# Heap Overflow

## What it is

A **heap overflow** writes past the end of a dynamically allocated block
(`malloc` / `calloc` / pool allocation), corrupting neighboring heap
objects or allocator metadata.

```c
char *p = malloc(20);
memset(p, 'A', 40);  /* overflow */
```

Heap overflow is a buffer overflow that targets heap memory.

## Why it matters in embedded systems

Many firmware heaps are simple first-fit allocators. Corrupting a free-list
pointer can crash on the *next* `malloc`/`free`, making the bug hard to
bisect. In IoMT / medical devices this can mean delayed resets under load.

## What gets corrupted

- Adjacent allocations
- Chunk size / free-list headers
- Sometimes unrelated modules that share the heap

## Symptoms

- Crash inside `malloc` / `free` unrelated to the overflowing site
- ASAN reports heap-buffer-overflow
- Intermittent failures after many alloc/free cycles

## How to prevent

- Store capacity with the pointer (or use sized APIs)
- Check lengths before `memcpy` / `memset`
- Prefer fixed pools with bounds in embedded code
- Test with AddressSanitizer on host builds

## This sample

| File | Role |
|------|------|
| `buggy.c` | `memset` 40 bytes into a 20-byte allocation |
| `fixed.c` | Writes exactly `cap` bytes |

Build targets: `05_heap_overflow_buggy`, `05_heap_overflow_fixed`
