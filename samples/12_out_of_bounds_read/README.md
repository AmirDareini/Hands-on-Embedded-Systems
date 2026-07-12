# Out-of-Bounds Read

## What it is

An **out-of-bounds read** accesses an array or buffer past its valid
range. It may not crash, but it can expose adjacent data.

```c
int a[5];
int x = a[10];  /* OOB read */
```

## Why it matters in embedded systems

Adjacent stack/heap may hold keys, session tokens, or PHI in medical
devices. OOB reads are a classic information-disclosure class even when
writes are “safe.”

## How to prevent

- Check indices against length
- Pass length with every buffer
- Prefer safer APIs that take capacity
- Fuzz parsers that index into receive buffers

## This sample

| File | Role |
|------|------|
| `buggy.c` | Reads `a[10]` from a 5-element array |
| `fixed.c` | Rejects the index with a bounds check |

Build targets: `12_oob_read_buggy`, `12_oob_read_fixed`
