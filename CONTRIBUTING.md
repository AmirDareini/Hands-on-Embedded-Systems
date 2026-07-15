# Contributing

Thanks for helping grow this hands-on embedded systems curriculum.

## Ways to help

- Add a new sample or topic area
- Clarify or fix an existing sample README
- Make an example clearer or more accurate without changing its lesson

## Adding a sample

1. Pick the next number and a `snake_case` topic name under `samples/`:

   ```
   samples/19_your_topic/
     buggy.c
     fixed.c
     README.md
   ```

   Not every topic needs code. If a sample is documentation-first, still provide a clear `README.md` and say so in the PR.

2. When you include code, keep the pair focused: one clear bug in `buggy.c`, one clear fix in `fixed.c`. Prefer short, self-contained examples.

3. Write `README.md` with the same structure as existing samples where it fits:

   - **What it is**
   - **Why it matters in embedded systems**
   - **What gets corrupted** (when relevant)
   - **Symptoms**
   - **How to detect**
   - **How to prevent**
   - **This sample** (table of `buggy.c` / `fixed.c` roles, when code is present)

4. Update the sample index in the root [README.md](README.md). New topic areas beyond memory safety should get their own section there as the repo grows.

## Code conventions

- `#include "demo.h"` and use the helpers in `common/` when writing C demos.
- Call `demo_banner(...)` at startup; use `demo_note(...)` for short teaching hints.
- Put a short `/* BUG: ... */` or `/* FIX: ... */` comment at the top of each file.
- Prefer portable, readable C aimed at teaching — not production firmware scaffolding.
- Stay educational: show the failure mode, not a weaponized exploit.

## Pull request workflow

1. Fork the repository (or create a branch if you have write access).
2. Create a focused branch for one change.
3. Open a pull request that explains **what** you added or fixed and **why**.

Keep PRs small. Do not mix a new sample with unrelated refactors of other topics.

## What not to do

- Do not add real exploit payloads or attack tooling beyond the intentional educational buggy demos.
- Do not remove or weaken the teaching comments that explain the bug and the fix.
- Do not change the license or add generated binaries to the tree.
