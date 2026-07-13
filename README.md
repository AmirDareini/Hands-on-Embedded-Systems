# Hands-on Embedded Systems

A hands-on educational collection for **embedded systems** engineering.

Embedded software runs close to the hardware: scarce RAM and flash, real-time deadlines, peripherals, power constraints, and often no MMU to catch mistakes. Small coding errors can become HardFaults, silent data corruption, missed deadlines, or unsafe device behavior. This repository is meant to teach those realities through focused examples — not as a single-topic crash course, but as a growing set of topics that mirror how firmware is actually written and debugged.

Today the repo covers **memory-related issues** (overflows, dangling pointers, races on shared state, and related failure modes). More areas of embedded practice are planned over time (concurrency and RTOS concerns, peripherals and drivers, timing, power, reliability, and similar themes).

Where a topic has code samples, you will usually find a **buggy** and a **fixed** variant side by side: the failure mode next to a practical mitigation, plus a short README on symptoms, detection, and prevention.

> **Disclaimer:** Buggy examples are intentional and for learning only. Do not ship them, and do not treat them as exploit recipes.

## Repository layout

```
common/                 Shared helpers used by code samples
samples/
  NN_topic_name/
    buggy.c             Intentionally broken example (when present)
    fixed.c             Corrected version (when present)
    README.md           Concept, context, detection, prevention
LICENSE                 GPL-3.0
```

## Current samples: memory safety

| Sample | Topic |
|--------|--------|
| [`01_buffer_overflow`](samples/01_buffer_overflow) | Buffer Overflow |
| [`02_buffer_underflow`](samples/02_buffer_underflow) | Buffer Underflow |
| [`03_stack_overflow`](samples/03_stack_overflow) | Stack Overflow |
| [`04_stack_corruption`](samples/04_stack_corruption) | Stack Corruption |
| [`05_heap_overflow`](samples/05_heap_overflow) | Heap Overflow |
| [`06_use_after_free`](samples/06_use_after_free) | Use-After-Free |
| [`07_double_free`](samples/07_double_free) | Double Free |
| [`08_memory_leak`](samples/08_memory_leak) | Memory Leak |
| [`09_dangling_pointer`](samples/09_dangling_pointer) | Dangling Pointer |
| [`10_null_pointer_dereference`](samples/10_null_pointer_dereference) | Null Pointer Dereference |
| [`11_wild_pointer`](samples/11_wild_pointer) | Wild / Uninitialized Pointer |
| [`12_out_of_bounds_read`](samples/12_out_of_bounds_read) | Out-of-Bounds Read |
| [`13_invalid_pointer_dereference`](samples/13_invalid_pointer_dereference) | Invalid Pointer Dereference |
| [`14_integer_overflow`](samples/14_integer_overflow) | Integer Overflow Leading to Corruption |
| [`15_uninitialized_memory`](samples/15_uninitialized_memory) | Uninitialized Memory |
| [`16_misaligned_access`](samples/16_misaligned_access) | Misaligned Memory Access |
| [`17_memory_fragmentation`](samples/17_memory_fragmentation) | Memory Fragmentation |
| [`18_race_condition`](samples/18_race_condition) | Race Conditions on Shared Memory |

## How to learn from a sample

1. Read that sample’s `README.md` for the concept and why it matters on embedded targets.
2. Compare `buggy.c` and `fixed.c` and note what changed.
3. Relate the lesson back to firmware you write: stacks, heaps, ISRs, RTOS tasks, and peripheral buffers.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for how to add samples and open pull requests.

## License

This project is licensed under the [GNU General Public License v3.0](LICENSE).
