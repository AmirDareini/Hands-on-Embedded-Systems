# Memory Fragmentation

## What it is

**Memory fragmentation** happens when repeated allocate/free cycles leave
many small free holes. Total free memory may look sufficient, but a large
contiguous allocation still fails.

This does not always “corrupt” bytes, but it breaks availability — a
critical reliability issue on small heaps.

## Why it matters in embedded systems

MCU heaps are tiny and often lack compaction. Fragmentation after hours of
`malloc`/`free` is a frequent cause of field failures.

## How to prevent

- Prefer static allocation and fixed-size memory pools
- Allocate large/long-lived blocks first
- Avoid allocating in hot paths / ISRs
- Monitor free-block statistics in debug builds
- Consider heap-less designs for safety-critical firmware

## This sample

| File | Role |
|------|------|
| `buggy.c` | Checkerboard free pattern then large `malloc` |
| `fixed.c` | Fixed pool + static large buffer |

Build targets: `17_fragmentation_buggy`, `17_fragmentation_fixed`
