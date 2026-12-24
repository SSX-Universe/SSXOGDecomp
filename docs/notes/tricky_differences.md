# How this game's code differs from SSX Tricky's

Found while matching `util/menu` (2026-12-24). Code ported from Tricky's decomp misses all of this, so check
these first when a ported function is a near-match.

1. **Assertions survive in this build.** The original assert compiled to
   `if (!(cond)) <empty inline function>()`, and the compiler left the test in place: a dead `lw` for a one-field
   test, an unused `slt`/`sltiu` for a compare, the whole branch chain for `a && b && c`, float compares, and
   any calls inside the condition. Tricky's build has none. A plain `if (!(cond)) {}` does not reproduce it; use
   `ASSERT(cond)` from `include/bxassert.h` (descriptive name). An assert also changes the register allocation
   of nearby code even when it leaves no instruction. This was the cause of most of util/menu's non-matches.
2. **There is no application pointer.** Tricky reaches systems through `D_00337C58->...` (`cApplication`); here
   they are global objects addressed directly: the pad cache is `D_00285290`, the language is `D_00285308`
   (Japanese is `== 1`; Tricky uses 4), the graphics manager is `D_00295E90` with plain non-virtual methods
   (`func_0011ECD8`, `func_0011ED18`, `func_0011ED28`, `func_0011ED48`) that forward to a second object
   `D_002913B0` (`func_001C5048`, `func_001C5148`, `func_001C5238`, `func_001C52E8`).
3. **Inline functions are emitted per file.** Each file holds its own out-of-line copy of the header inlines it
   uses, at its tail, and calls go to the lowest-address copy. Following Tricky's precedent each copy is a
   separately named member defined in the unit's `.cpp`.
4. **No `__tf` type-info functions** (`-fno-rtti`), so a unit here has fewer functions than Tricky's and
   `port_tricky_unit.py` cannot pair by order across them: pair the leftover stubs by hand (sizes and order).
5. **Small data matters** (`-G8`): an `extern` object of 8 bytes or less is addressed through `$gp`. A
   placeholder class needs its real size, or padding, or the access comes out wrong.
6. **Layouts shift.** Members move between the games (`cMenu::MenuSys` is at 0x110 here, 0x4 in Tricky;
   `cPadDevice`'s button mask and key are four bytes lower). Check each offset against the assembly.
7. **Signatures change.** `cFont::text` is `text(int x, int y, const char*)` here (no scale);
   `cUnknown337FE8::func_0019F868` takes its four `tARGB` by value where Tricky takes references.
8. **Two `sprintf`s**: `func_0025B630` (float formats, probably libc's) and `func_0023E498` (`%d`).
   **Two memory pools**, `D_00298590` and `D_0028AC20`, freed with `func_002108C0`; other blocks go to
   `func_0023A998`. Tricky has one of each.
9. **Float literals are not shared between functions**: the same constant at two `.lit4` addresses is normal.
10. **Constants differ** (colours, sizes, clamp tests). Read them from the assembly; don't trust Tricky's.
