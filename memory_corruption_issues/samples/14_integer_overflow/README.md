# Integer Overflow Leading to Corruption

## What it is

An **integer overflow** during a size calculation produces a value smaller
than intended. The following allocation is too small, and a later write
based on the original count overflows the buffer.

```c
size_t size = count * sizeof(T);  /* may wrap */
T *p = malloc(size);
memset(p, 0, count * sizeof(T));  /* overflow */
```

## Why it matters in embedded systems

Untrusted `count` from a packet length field is a classic path to heap
overflow on constrained devices. Wrapping `size_t` is easy when
`count` is large.

## How to prevent

- Check `count > SIZE_MAX / elem_size` before multiplying
- Use saturating or checked arithmetic helpers
- Cap protocol lengths to sane maxima
- Prefer fixed-size buffers for untrusted input

## This sample

| File | Role |
|------|------|
| `buggy.c` | Overflowing size then oversized `memset` |
| `fixed.c` | `checked_mul_size` before `malloc` |

Build targets: `14_integer_overflow_buggy`, `14_integer_overflow_fixed`
