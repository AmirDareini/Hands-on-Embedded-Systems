# Memory Corruption Issues — Sample Code

Educational C samples for the memory-corruption topics covered in:

- [Memory_Corruption_in_Embedded_Systems.md](Memory_Corruption_in_Embedded_Systems.md)
- [Memory-corruption-issues.png](Memory-corruption-issues.png)

Each sample folder has:

| File | Purpose |
|------|---------|
| `README.md` | Full explanation (what / why / symptoms / prevention) |
| `buggy.c` | Minimal demo of the issue |
| `fixed.c` | Safer corrected pattern |

These are **local educational demos** of unsafe patterns and fixes — not
exploit PoCs or attack tooling.

## Project layout

```text
common/           Shared demo helpers
samples/01_...    One folder per issue (buggy + fixed + README)
CMakeLists.txt    Builds every sample executable
```

## Build

```bash
cmake -S . -B build
cmake --build build
```

Optional AddressSanitizer (Clang/GCC):

```bash
cmake -S . -B build-asan -DENABLE_ASAN=ON
cmake --build build-asan
```

On Windows with Visual Studio generators, open the solution under `build/`
or:

```powershell
cmake -S . -B build -G "Ninja"
cmake --build build
```

## Run examples

After building, binaries are under `build/` (exact path depends on the
generator):

```text
01_buffer_overflow_buggy
01_buffer_overflow_fixed
...
18_race_fixed
```

Example:

```powershell
.\build\Debug\01_buffer_overflow_buggy.exe
.\build\Debug\01_buffer_overflow_fixed.exe
```

### Dangerous demos

Some `buggy.c` files can crash or hang if fully enabled. By default they
use a compile-time guard. To exercise the real fault (not recommended on
shared machines):

```bash
cmake -S . -B build -DCMAKE_C_FLAGS="-DDEMO_DANGEROUS=1"
cmake --build build
```

Guarded samples: stack overflow (03), double free (07), null deref (10),
wild pointer (11), invalid pointer (13).

## Sample index

| # | Issue | Folder |
|---|--------|--------|
| 01 | Buffer Overflow | [samples/01_buffer_overflow](samples/01_buffer_overflow) |
| 02 | Buffer Underflow | [samples/02_buffer_underflow](samples/02_buffer_underflow) |
| 03 | Stack Overflow | [samples/03_stack_overflow](samples/03_stack_overflow) |
| 04 | Stack Corruption | [samples/04_stack_corruption](samples/04_stack_corruption) |
| 05 | Heap Overflow | [samples/05_heap_overflow](samples/05_heap_overflow) |
| 06 | Use-After-Free | [samples/06_use_after_free](samples/06_use_after_free) |
| 07 | Double Free | [samples/07_double_free](samples/07_double_free) |
| 08 | Memory Leak | [samples/08_memory_leak](samples/08_memory_leak) |
| 09 | Dangling Pointer | [samples/09_dangling_pointer](samples/09_dangling_pointer) |
| 10 | Null Pointer Dereference | [samples/10_null_pointer_dereference](samples/10_null_pointer_dereference) |
| 11 | Wild / Uninitialized Pointer | [samples/11_wild_pointer](samples/11_wild_pointer) |
| 12 | Out-of-Bounds Read | [samples/12_out_of_bounds_read](samples/12_out_of_bounds_read) |
| 13 | Invalid Pointer Dereference | [samples/13_invalid_pointer_dereference](samples/13_invalid_pointer_dereference) |
| 14 | Integer Overflow → Corruption | [samples/14_integer_overflow](samples/14_integer_overflow) |
| 15 | Uninitialized Memory | [samples/15_uninitialized_memory](samples/15_uninitialized_memory) |
| 16 | Misaligned Memory Access | [samples/16_misaligned_access](samples/16_misaligned_access) |
| 17 | Memory Fragmentation | [samples/17_memory_fragmentation](samples/17_memory_fragmentation) |
| 18 | Race Condition | [samples/18_race_condition](samples/18_race_condition) |

## Learning path

1. Read the overview markdown and skim the infographic.
2. Open one sample `README.md`.
3. Compare `buggy.c` vs `fixed.c`.
4. Build with ASAN where available and re-run heap/stack overflow samples.

## Key takeaway

Reliable embedded software depends on understanding both **memory
management** and **memory safety**. Preventing corruption is essential for
Edge AI, IoMT, medical, automotive, and industrial systems.
