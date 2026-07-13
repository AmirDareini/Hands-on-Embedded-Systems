# Stack Corruption

## What it is

**Stack corruption** means writing inside a stack frame in a way that
damages other locals, saved registers, or the return address — often via
a stack-based buffer overflow — *without* necessarily overflowing the
entire stack allocation.

```c
char buf[8];
strcpy(buf, "VeryLongString");
```

## Relationship to other issues

- A stack-based **buffer overflow** is a common *cause* of stack corruption.
- **Stack overflow** means the stack *region* is exhausted (depth/size).
- Both can HardFault; the root causes differ.

## Why it matters in embedded systems

Corrupting a return address yields jumps to garbage addresses (HardFault).
Corrupting a local `enum`/flag can silently take a wrong control path in
safety-critical firmware.

## What gets corrupted

- Adjacent locals in the same frame
- Saved LR / return address
- Callee-saved registers in the prologue/epilogue

## Symptoms

- Crash on function return
- Impossible flag values
- ASAN / stack canary failures

## How to prevent

- Bounded copies (`snprintf`, length-checked `memcpy`)
- Enable stack canaries where available
- Keep secrets and critical flags away from untrusted buffers when possible

## This sample

| File | Role |
|------|------|
| `buggy.c` | `strcpy` into small stack buffer near other locals |
| `fixed.c` | `snprintf` with buffer size |

Build targets: `04_stack_corruption_buggy`, `04_stack_corruption_fixed`
