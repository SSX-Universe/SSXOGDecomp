# Matching status

Written on 2026-12-24 from `scripts/check_func.py --unit <unit>` for each unit. SSX 3's `scripts/matching_report.py`
(which writes this file and `docs/progress.svg` on every commit) hasn't been ported yet; see
[docs/manager_brief.md](docs/manager_brief.md).

| | |
|---|---|
| Target | `SLUS_200.95`, SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92` |
| Full link | byte-identical |
| Compiler | `ee-gcc 2.9-ee-991111`, `-O2 -fno-edge-lcm` ([evidence](docs/notes/compiler_versions.md)) |
| Functions | about 4,800 (the Ghidra server's count; splat labels 6,594 starts, which over-splits) |
| Split into source files | 290, in 3 units |
| With C++ | 292 |
| Matching | 289 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |

## Not matching yet

| Unit | Function | Status |
|---|---|---|
| `object/counternode` | `_GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord` | 98.3% |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 98.5% |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 99.5% |
