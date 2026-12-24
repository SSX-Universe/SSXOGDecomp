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

## Added from object/counternode, bx/bxobjnode and object/railmannode (2026-12-24)

11. **The application is a global object at `D_002852F8`** (0x788 bytes), not reached through a pointer. Splat's
    much-used `D_002859E4` is its member at +0x6EC, the running game. `D_002852F8` has its size in
    `config/symbol_addrs.txt`, so listings show `D_002852F8+0x6EC`; C++ that declares `D_002859E4` as its own
    pointer goes through `$gp` and will not match.
12. **An assertion that leaves no instruction still matters.** `ASSERT(pointer)` on a parameter or member can
    show only as swapped registers, an argument copied through an s-register, or a load hoisted above a branch.
    Try it first on such a diff. Replay constructors have `ASSERT(XState::StateSize == sizeof(XState))` after
    `data->read`; `expire`-style functions start with `ASSERT(Instance != 0)`; `gameAlloc` in
    `include/realmem.h` asserts the block.
13. **`EA::Math::floatToInt`** (`src/math/eamath.h`) is needed wherever retail has `cvt.w.s $f4, x; mfc1 r, $f4`
    (217 sites). A plain cast gives `cvt.w.s; swc1`.
14. **Functions that end in a call are not inlined** by this compiler ("function with sibling calls cannot be
    inlined"), so units end with small `j func` wrappers; such a wrapper can also be a unit's first function.
15. **The static initialiser** sits before the tail inlines, not at the unit's end, and is named after the first
    global the file defines (`_GLOBAL_$I$_$_14cBxTypeObjNode`), which need not be Tricky's name.
16. **Script node data headers are 8 bytes** here (0xC in Tricky), so every `tMake...Data` member is 4 lower.
    `tInstanceRecord::m_pActiveNode` is at 0x100 (Tricky 0xE4). There is no `cRestoreNode`.
    `cControllerNode`'s vtable has one more slot than Tricky's. Replay markers shift by one in places.
17. **Sort indices live in the game object** (game->0x14->0x1C and 0x20), where Tricky has statics of
    `cBxSortObjNode`.
18. **`port_tricky_unit.py` drops stubs** of unreferenced empty functions; compare the stub count with splat's
    file and put lost ones back by hand (a lost stub is an undefined `func_...` at link time).
