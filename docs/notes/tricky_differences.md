# How this game's code differs from SSX Tricky's

Found while matching `util/menu` (2026-12-24). Code ported from Tricky's decomp misses all of this, so check
these first when a ported function is a near-match.

The points are in the order they were found, so an early one can say "still" of something done since. On 2026-12-27
the names in them were brought up to date with `config/symbol_addrs.txt`; the placeholders that are left are Tricky's
own, or names of files and functions that had not been named at the time.

1. **Assertions survive in this build.** The original assert compiled to
   `if (!(cond)) <empty inline function>()`, and the compiler left the test in place: a dead `lw` for a one-field
   test, an unused `slt`/`sltiu` for a compare, the whole branch chain for `a && b && c`, float compares, and
   any calls inside the condition. Tricky's build has none. A plain `if (!(cond)) {}` does not reproduce it; use
   `ASSERT(cond)` from `include/bxassert.h` (descriptive name). An assert also changes the register allocation
   of nearby code even when it leaves no instruction. This was the cause of most of util/menu's non-matches.
2. **There is no application pointer.** Tricky reaches systems through `D_00337C58->...` (`cApplication`); here
   they are global objects addressed directly: the pad cache is `gPadCache`, the language is `D_00285308`
   (Japanese is `== 1`; Tricky uses 4), the graphics manager is `gGraphicsMan` with plain non-virtual methods
   (`BoarderRenderSetTexture`, `SetDrawLayer`, `SetPixelTest`, `SetBlendMode`) that forward to a second object
   `gPS2GraphicsMan` (`SetTexture`, `SetBlendMode`, `SetPixelTest`, `SetDrawLayer`).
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
   `c2DRender::drawRect` takes its four `tARGB` by value where Tricky takes references.
8. **Two `sprintf`s**: `sprintf` (float formats, probably libc's) and `REAL_sprintf` (`%d`).
   **Two memory pools**, `gMemPool` and `gBlockMan`, freed with `MemPool_Free`; other blocks go to
   `REAL__MEM_free`. Tricky has one of each.
9. **Float literals are not shared between functions**: the same constant at two `.lit4` addresses is normal.
10. **Constants differ** (colours, sizes, clamp tests). Read them from the assembly; don't trust Tricky's.

## Added from object/counternode, bx/bxobjnode and object/railmannode (2026-12-24)

11. **The application is a global object at `gApplication`** (0x788 bytes), not reached through a pointer. Splat's
    much-used `D_002859E4` is its member at +0x6EC, the running game. `gApplication` has its size in
    `config/symbol_addrs.txt`, so listings show `gApplication+0x6EC`; C++ that declares `D_002859E4` as its own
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

## Added from object/railmannode (2026-12-24)

19. **Pair by vtable slot, replay marker and size**, not by order alone (`scripts/vtable_slots.py` on each
    class's vtable): it named 78 railmannode stubs that ordering could not.
20. **Classes this game lacks**: `cTubeEndBoostNode`, `cCameraNode`, `cCollideEmitterNode`, `cMovieNode`,
    `cRailManNode`, `cRestoreNode`. `cCrowdBoxNode` is a different implementation (17 functions for Tricky's 7).
21. **State classes change size and behaviour**: `cUVScrollNodeState` 0x20 (Tricky 0x24), `cTexFlipNodeState`
    0x20 (0x2C), `cUVScrollTexFlipNodeState` 0x18 (0x24), `cFlagNodeState` 0x14 (0xC). Tricky's code uses
    members that are absent here, so read the assembly; it is not only a layout shift.
22. **Replay markers are +1 from `cTexFlipNode` on** (0xDEADBF1E, timer BF22, UV scroll BF23, UV scroll tex
    flip BF24, Z boost BF27); boost, flag, lap boost, mesh anim and rail are unchanged.
23. **`cGame`**: the AI manager is at 0x14 and the broad phase at 0x28; members from `Unknown1C` on are 8 lower
    than Tricky's. **`cBoarder` is still Tricky's layout** in `src/ai/boarder.h` and is known to be wrong
    (0xD0 here for Tricky's 0x150, 0x390 for 0x460).
24. **Broad-phase call order (solved).** `cApplication::getGame()` in `src/bx/appman.h` asserts its pointer
    (`ASSERT(Unknown730 != 0)`). The empty assert function leaves a `(use)` insn in the RTL, so the branch
    survives until after scheduling and splits the block; the game load and the broad-phase load then schedule
    separately and the box argument lands in the delay slot, as in retail. Found from the RTL dumps (`-da`):
    use them when instruction order will not come right.

## Added from sound/fileparser, intersect/aifwddiff and path/basepath (2026-12-24)

25. **`t4vect` copies are opaque `lq`/`sq` pairs** (`copyQuad()` in `src/math/vector.h`, inline asm as SSX 3's
    vector code has): retail stores a vector and loads it back from the same slot for the next copy, and the
    `sq` never sits in a delay slot. Tricky's `Quad = v.Quad` gives neither. `float * t4Vector` is in line here.
26. **The allocator** (`gameAlloc` in `include/realmem.h`): flag 0x40000000 takes the first pool, either bit of
    0x0C000000 the second (`blockManAlloc`), anything else REAL; a null block asserts `flags & 0x20000000`.
    `delete` and `delete[]` are real calls to `__builtin_delete` (0x103778) and `__builtin_vec_delete`
    (0x103710); Tricky's inline `gamedelete.h` is not needed.
27. **An assertion on a pointer argument** can show only as arguments copied out of `$a0`/`$a1` at entry.
    Reading `*cursor` again can match where a local copy does not; plain `float*` access can order loads and
    stores differently from struct-member access.
28. **Units are cut differently**: `path/basepath` holds `cPath`, `cEventPath` and `cAIPath` here (Tricky has
    `cAIPath` in `path/aipath`); `FileParser` has no `SkipComment`. Event type numbers differ (the fork is 0x13
    here, 0x1F in Tricky).

## Added from intersect/riderspheretree, the particle emitter and bx/asyncbigfile (2026-12-24)

29. **Unary minus on a vector is `a * -1.0f`** and is what calls `operator*(const t4Vector&, float)` out of
    line (about fifteen units hold a copy, the first at 0x1110C0). Tricky is the other way round.
30. **Vector code asserts `w`**: `ASSERT(v.w() == 1.0f)` after position assignments and `== 0.0f` for
    directions, showing as `lwc1; c.eq.s`. A matrix operand is alignment-asserted (`andi rX, matrix, 0xF`)
    before the vector operand is built. `ASSERT(index < N)` on a table index shows as a lone `sltiu`; an
    assert on a call's result as a lone `addiu rX, zero, 1`.
31. **Each assert ends a basic block**, so even an invisible one changes instruction scheduling, and can stop
    loop strength reduction (a loop that keeps a `mult` by the element size is missing its asserts).
32. **Tail accessors are header inlines**: `#pragma interface` in the header plus `#pragma implementation` in
    the unit emits them.
33. **`bx/asyncbigfile` is a different implementation**: no lock, no reference counts, 50 requests of 0x58
    bytes, 8 vtable slots for Tricky's 16. It was written from the assembly, not ported.

## Added from the second pass over object/railmannode (2026-12-24)

34. **`ASSERT(pointer)` on a parameter that is not otherwise tested** fixes swapped s-registers; try it first.
    A wrapper that ends in a call is not inlined, so "assert, then call" is written out at the call site with
    the operands bound to locals first.
35. **World models are not Tricky's `tModelRecord`.** An instance holds a model index at 0xCC; the model table
    is at 0x18 of `gCourseData` (8-byte entries) and the materials at 0x20 (12-byte entries, texture short at 4,
    flip id short at 6); a model has its mesh count at 0 and mesh pointers from 0x24.
    (The copy of Tricky's header that kept its names for these members is gone; `src/world/coursedata.h` has the class.)
36. **Drawing goes through `gGraphicsMan`**: `ClipBoxToView(min, max)` returns 1 when culled and
    `RenderModel(model, materials, inst, &inst->Unknown40, 0, uvOffsets)` draws, bracketed by
    `gPS2GraphicsMan.SetVu1Program(5, 0)` and `(0, 0)`. `cGraphicsMan` and `cPS2GraphicsMan` are declared in both
    `util/menu.cpp` and `object/railmannode.cpp` and belong in one header.
37. **`cBoarder` offsets checked so far** (`src/ai/boarder.h`, `boarderstate.h`): 0xC0 position, 0xD0 velocity,
    0xE0 speed, 0x34C motion state, 0x390 index, 0x3A0 sphere tree, 0x8584 handler, run counts at 0x83D0. The
    handler's bucket node is at 0x868 and the rider node type is 0x1A (Tricky 0x3EF). The AI manager has the
    rider count at 0x8C and the riders at 0xC8. Everything else in those headers is still Tricky's.
38. **Many node classes are different code here**, not shifted Tricky code: `cRailNode`, `cUVScrollNode`
    (0x64), `cTexFlip` (0x30), `cTexFlipNode` (0x7C), `cUVScrollTexFlipNode` (0xD4), `cFenceNode` (0x370, another
    mesh type), `cCrowdBoxNode`. Write them from the assembly.

## Added from sound/monitor, the animated-object nodes and object/scriptnode (2026-12-24)

39. **Sound classes are huge**: `cSoundSys` is 0x32000 bytes of data followed by its vtable pointer, and
    `cSndPlayOpts` keeps its per-level arrays in the object (0x32004-0x32160).
40. **Animation frames** are a 0x70-byte class with no vtable (constructor 0x1D7DF0, update 0x1D7E00, transform
    0x1D84B0, write 0x1D8668, read 0x1D8690; matrix at 0x30). Its matrix type is 8-byte aligned with an empty
    inline constructor: copies are eight `ld`/`sd` pairs, and `new T[n]` leaves an empty countdown loop.
41. **`cGame::isPaused()`** is tested at the top of every node `update` here (nonzero means skip); Tricky
    has no such test.
42. **Virtual `onCollide` takes `(start, end, rider)`** here; `src/object/counternode.h` still declares
    Tricky's `(rider, start, end)` and two units work around it with casts. To be corrected with all overrides.
43. **Direct access or inline accessor**: a member of a global read directly gives `%hi(sym+off)`; read through
    an inline function taking the object's pointer it gives a `lui/addiu` base plus offset. Retail's form shows
    which the source used. Two adjacent `char` flags tested together become one `lhu`; that is the compiler.
44. **`cScriptNode`** has only the six-argument constructor (type 0x17); on replay it saves only the rider index
    and finds the script again from its number. `tAnimObjectData` is 0x24 bytes with shorts at 0x8 and 0xA.
    Tricky's `_Unknown/tu_0013B880` has no counterpart here.
45. **Open: 0x1243D0-0x124E00** (four functions, `cRollerNode`'s two constructors among them) has no tail
    inlines before `object/railmannode`'s first function, so it probably belongs to that file; it is still
    plain asm.

## Added from intersect/tree, intersect/treedef, bx/bxutil and cPS2IntC (2026-12-24)

46. **The sphere-tree code's assertion is a real call**, `assertTrue(bool)` (empty, in the unsplit
    bxSphereTree unit at 0x20D720-0x20E450), as Tricky's `func_002391C8` is. `ASSERT` from `bxassert.h` is wrong
    in those units.
47. **`printMemoryBlocks` (0x210AD8) is a memory dump, not Tricky's empty `debug_printf`** (paired wrongly by order); this
    game's printf is `debug_printf`. `src/ai/ai.h` and `src/render/bxps2tex.h` still declare `debug_printf`.
48. **Hand-written assembly stays assembly in the source**: the FPU save/restore functions of `cPS2IntC`
    (`saveRegisters`, `restoreRegisters`) and `EE_SYNC`/`EE_EI` use inline asm from `include/eeasm.h`, as Tricky
    and SSX 3 do. That is the only accepted use of inline asm besides the vector copy.
49. **Reading shapes**: a trailing `b` over one `ld ra` before the epilogue means
    `if (hit) { ...; return true; } return false;`; a pure s-register swap was fixed by writing `run - 1` twice
    instead of `run--`. Globals a unit defines sit in `.data` in definition order, and the static initialiser
    takes its name from the first one defined.

## Added from path/pathsys, the 2D renderer and render/font (2026-12-24)

50. **Variadic functions** store the float argument registers (`swc1 $f12/$f14/$f16/$f18`) on entry. Solved 2026-12-26
    by a one-byte change to the compiler: [compiler_versions.md](compiler_versions.md).
51. **A file can be nothing but a static initialiser**: the five 0x58-byte functions at 0x19CA90-0x19CBF0 are
    each a translation unit that only builds its copy of the `ui/overlaycolours.h` colours.
52. **A derived class that overrides nothing shares its base's vtable** (`-fno-rtti`): `new cAIPath[n]` stores
    `_vt$5cPath`.
53. **The 2D renderer** (`render/2drender`, Tricky's `cUnknown337FE8`) builds each vertex through an inline
    taking the position and colours; Tricky's flat statement order gives the wrong store order.
    **`cFont` draws its own text here** (0x34 bytes, variadic `text`/`textf`, no centred or right-aligned
    versions, colours scaled by 128). `cGraphicsMan` and `cPS2GraphicsMan` now have a header,
    `src/render/unknown295e90.h`; `util/menu.cpp` and `object/railmannode.cpp` still carry their own
    declarations and should switch to it.
54. **For adjacent zero stores, the last source statement lands first** (in the delay slot).

## Added from intersect/bxtree, bx/blockman, the memory card and cRandom (2026-12-24)

55. **`gameAlloc`'s assertion comes before the fill**: `ASSERT(block != 0 || (flags & 0x20000000));
    if (block != 0) { fill }`. If a `new[]` call sets `a0` before `a2` where retail has `a2` first, this was it.
    The pools are `cBlockMan` objects (`src/bx/blockman.h`; `tMemPool` in `include/realmem.h` has its first
    members). `bx/blockman.cpp` defines the first pool with an asm label for `gMemPool` because `realmem.h`
    declares it as a plain struct: to be cleaned up by moving `gameAlloc`/`operator new` to a game header.
56. **`t3Vector` copies go through plain `float*`**, not the `Vector` members: retail interleaves them with
    neighbouring member copies.
57. **The delete copy at a unit's tail** (`func_..__FPv`) is in every file that includes the memory header,
    whether or not it uses `delete`: a reliable end-of-file marker.
58. **Assert shapes**: `ASSERT(a % b == 0); ASSERT(a / b < n);` gives one `divu` with two `break 7` checks. Two
    range tests that retail keeps apart mean the second is an inline function; in one `||` expression the
    compiler merges them.
59. **The memory card class** (`util/bxps2memcard`, 0x210CE0-0x213400) is an earlier `cPS2MemCard`: no base
    class, no vtable, 0xC80 bytes, written from the assembly. `src/bx/appman.h` still has Tricky's `cApplication`
    layout, so that unit declares its own view of the application object.

## Added from the third pass over object/railmannode (2026-12-24)

60. **`t3Vector` and `t3Matrix` have programmer-written, member-by-member copy constructors**; `t3Matrix`'s
    assignment is the default block copy, and `t3Matrix * t3Matrix` is "copy, then `*=`". Scalar `t3Vector`
    maths is in line where Tricky calls helpers (`tquat::xform` scales in line and asserts `w == 0`).
61. **Inline or written out**: when a repeated block uses the same registers each time, the original had
    shared locals written out, not an inline per repetition. **Loop form decides registers**: counting down, a
    separate counter per loop, or a pointer stepped inside the body each fixed otherwise identical code. For
    several stores to one struct, try the statement permutations.
62. **A 4-byte `{ushort section; ushort index}` id passed by value** shows as `lwl/lwr`, `swl/swr`, then `and`
    with 0xFFFFFFFF, zero-extended (point 216): that is the compiler's by-value pass. `findCourseInstance(&gCourseData, id)` gives the instance.
    `tInstanceRecord::UnknownC4/C8` are such ids here, not pointers (`src/object/counternode.h` still says
    pointers).
63. **Open in `src/object/counternode.h`**: `cControllerNode::addScriptData` (slot 26) takes one script-data
    pointer (the crowd box declares its own virtual meanwhile), and slot `onCollide` takes
    `(start, end, rider)` (point 42).
64. **`cCrowdBoxNode`** (0x360 bytes, all 17 functions), **`cFenceNode`/`cFlagNode`** (mesh object at 0x34 of
    the game: `allocMesh`, `init`, `getColumns`, `render`) and **`cMeshAnimNode`** (0x780
    bytes, 32 meshes) are this game's own classes, written from the assembly.
65. **`check_func.py` can flag `D_00299CE0` against `gCourseData+0x18`**; `gCourseData` has `size:0xAE8` in
    `config/symbol_addrs.txt` now, so rebuild with `configure.py -c -a` if a listing still shows the bare name.

## Added from the sound units (musicsys, sndplayopts, soundsys, speechsys, streamsys; 2026-12-24)

66. **Sound code has real assertions**: a virtual call, slot 2 of `cSoundSys`, as
    `SoundSys->Unknown_2(cond, "text", "source/sound/newsound/<file>.cpp", line)`. `ASSERT` from `bxassert.h`
    is not used in these units. The test text gives original names (`FILE_size`, `MAXMPFSIZE`, `mBigHeader`,
    `mHeader`, `MAXSPCHBANKS`, `SNDMAXPATHLEN`, `Channel`).
67. **A member's type matters for scheduling**: `bool` is four bytes, and under strict aliasing `int` loads can
    move above `bool` stores but not above `int` stores. Try the member's type when loads will not hoist over
    stores (`cSndPlayOpts::mPosStatic` as `bool[4]` took `OPTS_Reset` from 73% to a match).
68. **A wrapper is a tail call only when it returns nothing**: `return f(x);` keeps its frame and `jal`; `f(x);`
    in a void function becomes `j f`. That gives a wrapper's return type.
69. **`names_from_diffs.py --apply` can give a libc function a C++-mangled name** when the unit declares it
    without `extern "C"` (it cost util/menu and render/font matches until fixed). Run `check_func.py --unit` on
    the other users of a callee after applying.
70. **No `cPS2SoundManager`/`cSoundManager`, no critical sections, no PathFinder glue** in this game's sound
    code. `cSoundSys`'s constructor starts the sound library on the 0x32000-byte heap the object begins with.
    The sound-library callees are `func_<addr>` under `extern "C"` in each `.cpp` with their likely Tricky
    names in comments; they want one shared header once the names are confirmed. Pads in
    `src/sound/bankmanager.h` and `streamsys.h` stand in for unchecked layouts of units not split yet.
71. **Not split: 0x208778-0x208850**, seven C callbacks between `sound/soundsys` and `sound/speechsys`.

## Added from the units around bx/asyncbigfile (dmautil, loadmodules, pose/spline maths, worldboarder; 2026-12-24)

72. **Reading an invisible assert**: `lui v0; addiu s0, v0, %lo(sym)` (the high part in another register than
    the address) in a function with calls means an assert splits the function into blocks. A `lui` of a global
    before the load of another argument means the address was put in a local first. `t4Matrix * t4Vector` is
    alignment-asserted at every use (two in one function show as one `andi` with an odd register).
73. **Volatile globals and members** (read by the vblank handler): the current load module `gpLoadModule`, the
    loading screens' fade and tip counter. Signs: a dead load not moved into a delay slot, store-then-reload
    pairs, busy-wait loops.
74. **Vectors are built member by member, last component first** (`W, Z, Y, X`), not with the four-float
    constructor. A loop retail ends with `bnez` counts up over a count copied to a local; `i > 0` gives `bgtz`.
75. **Float-to-int in the trigonometry functions** (`fSinCos` sincos, `fSin` sine,
    `fCos` cosine) is the `cvt.w.s / mfc1 / cvt.s.w` inline-asm block Tricky and SSX 3 use; it is the
    same accepted case as `EA::Math::floatToInt` (point 13), not a new exception.
76. **Course data**: spline segment links are references resolved on every use by `getSplineSegment(man, &ref)`;
    the spline record is the same record as railmannode's `tRailResource` (merged since: `tSplineRecord` in `src/object/spline3d.h`). `cMdrModel` (name
    from its allocation string) has no Tricky counterpart. A load module has 4 vtable slots (Tricky 7), and the
    loading screens were written from the assembly.
77. **Three more one-function files** at 0x21A270-0x21A378 are only overlay-colour static initialisers (as at
    0x19CA90). Tricky's `tu_00256188` is cut three ways here (0x21AA98, 0x21B428, 0x21B5A8); the first two
    bounds rest on the change of class alone.
78. **Tools**: `$gp` is 0x2C8FF0. `scripts/unit_bounds.py` reads function starts from `asm/`, so its sizes are
    wrong at a unit's edge once the neighbours are split. Splat writes an empty function as `void f(void) {}`
    in a new `.cpp`, which C++ mangles: turn it back into an `INCLUDE_ASM` line after a split.

## Added from the node-unit consolidation (2026-12-24)

79. **Closed**: points 42 and 63 (`cControllerNode` slot 18 is `onCollide(start, end, rider)`, slot 26 is
    `addScriptData(tMakeNodeData*)`; all overrides renamed), 45 (0x1243D0-0x124E00 is the start of
    `object/railmannode`; its four functions match), 62 (`tInstanceId` is in `counternode.h`) and 36/53
    (`util/menu.cpp`, `object/railmannode.cpp` and `tu_0019CC48.h` use `src/render/unknown295e90.h`; local
    copies remain in `render/particle.cpp`, `intersect/bxtree.cpp`, `intersect/riderspheretree.cpp`).
    Tricky's `tu_00198810.h` is gone. `tScriptPose` and `tCollideInfo` are two names for one record, still to
    be unified.
80. **Reading shapes**: an object member shows in a constructor as its address taken once and kept in a saved
    register (`cRollerNode`'s box is a `tBoundBox`, not two vectors). An alignment assert can sit inside an
    argument (`tPose pose(checkAligned(m))`). `mul.s` with the scalar first means `scale * vector`. A stray
    register copy means the expression was written twice. A load in a non-likely branch's delay slot means the
    load came before the test in the source.
81. **Script commands**: arguments start at offset 4 (Tricky 8); a node-making command is the node's
    `tMake...Data` with the kind at 4; command numbers are Tricky's minus one from 2 on, none above 17, no
    camera command; node kinds 23 and 24 do not exist. `cMeshAnimNode`'s constructor has four arguments.
82. **The three static initialisers at 98.3%** (counternode, scriptnode, tu_0019CC48) are the same instructions
    as retail: splat leaves the address of the file's `OverlayYellow` copy unsymbolised and `check_func.py`
    cannot pair it. A tool problem, not a source problem.
83. **Open, tu_0019CC48 loop order**: retail's order is what our compiler has after the first scheduling pass;
    the second pass then moves `frame = 0` into the guard's delay slot. Something constrains retail's block
    that the source does not yet have.

## Added from the sound units before sound/fileparser (2026-12-24)

84. **Corrections to points 39 and 70**: there is no `cMidiSys` and no `cCrowdSys` in this game (0x1F32B0 is
    `cAsyncSys`'s constructor; `sound/controller` runs straight into `sound/fileparser`), and the pads in the
    sound headers were alignment, not unknown members: `cBankMonitorInstance` holds a `t4vect`, so every class
    from `cBankMonitor` up is 16-byte aligned.
85. **The sound class chain** is cSoundSys, cSndPlayOpts, cMonitor, cBankMonitor, cBankManager, cBankSys,
    cAsyncSys, cStreamSys, cMusicSys, cSpeechSys, cController, cBXAudio. Every constructor takes
    `(int MaxBanks, int numStreams)` and no audio mode; `SSXAUDIO_Init()` makes `cBXAudio(7, 4)`. Vtable slots:
    1 destructor, 2 assert handler (empty in cBXAudio), 3 SndRand, 4 MONITOR_Update, 5 BANKMONITOR_Update,
    6 Calc3DPos, 7 SFX_Play2D, 8 MusicBeatCallback, 9 PlayPositional, 10 cController::Update. No MIDI.
86. **Matching lessons**: a callee's return type changes the caller's registers (`void` for `int` cost a match);
    `if (x == 1) flag = 1;` and `flag = (x == 1);` differ once inlined in a loop; a switch needs its "do nothing"
    cases written out to get retail's compare chain; under `#pragma implementation` every in-class inline gets
    a copy, so a helper retail has no copy of must be a `static inline` in the `.cpp`; a string used by an
    inline constructor in a header must stay under `#ifdef SKIP_ASM` or every including unit adds it to
    `.rodata` and the link shifts.
87. **Names taken from Tricky on role, not on a code match** (arguments differ here): `ASYNCSYS_QueueLoad`,
    `ASYNCSYS_CancelCurrent`, `ASYNCSYS_OnBeginAsyncLoad`, `ASYNCSYS_OnEndAsyncLoad`,
    `cBankInstance::OnEndAsyncLoad`. Each says so in a comment.
88. **`sound/bxaudio` has C++ for all 151 functions and `sound/bxspeech` starts at 0x1EF838** (points 104-106).

## Added from replay and its neighbours (0x193428-0x19B5E0; 2026-12-24)

89. **The replay classes are different code here**, not shifted Tricky code. `cBxReplayFrame` is a chain of
    0x400-byte blocks (allocation name "ReplayBlock") with separate write and read cursors
    (`src/bx/bxobjnode.h`). `cReplayCache` is a linked list of chunks ("CmdFrameList"). The second memory pool
    `gBlockMan` (flags 0x0C000000) is the replay's and is defined in the replay file. `cReplay`'s layout is in
    `src/replay/replay.h`; its save members after 0x5D7C are unchecked. The replay is at `game->0x38`.
90. **Drafts that do not compile yet** are kept under
    `#if 0 // SSX Tricky's source: does not compile against this game's headers yet` (23 in the replay units).
    That is the accepted form for a Tricky draft that references members this game lacks.
91. **World-instance references in a replay frame are `tInstanceId`s** (index 0xFFFF for none), resolved with
    `findCourseInstance`. Save markers: 0x11111111 frame blocks, 0x11111112 cache, 0x11111113 frame, 0x11111115
    slot; no checksum stage.
92. **Reading shapes**: which arm of `if (room >= size)` was written first shows in the branch sense; a game
    pointer held in another register than the object went away when the full
    `gApplication.getGame()->Unknown40->...` expression was written at each use instead of a local.
93. **Open**: the split at 0x193940 between `_Unknown/tu_00193428` and `replay/replay` follows Tricky and has no
    evidence here (no delete copy or static initialiser before 0x19A598), so the two may be one file.
    `_$_14cUnknown193A78` at 0x19A6C8 is probably the cache chunk's destructor. `func_001032D0__7cPostAI` is
    not named because `src/ai/aimanager.h` still carries the Tricky address.
94. **Pairing by opcode-sequence alignment** found 121 of 186 replay functions where `port_tricky_unit.py`'s
    ordering found 30, and comparing the immediates of identically shaped pairs gives the member-offset map.

## Added from world intersection and course data (0x21E000-0x224638; 2026-12-24)

95. **The game's own code ends at 0x224638** (end of `intersect/worldsphtree`); the sound library starts
    there. The Tricky "pair" at 0x224D18 is a chance match inside the library.
96. **Course data** (`gCourseData`, at least 0xAEC bytes): this game's layout of the class and its records is in
    `src/world/coursedata.h` (header 0x0, groups table 0xC, tex flips 0x1C, materials 0x20, rails 0x24,
    scripts 0x28, sphere-tree lists 0x2C, forward-difference cache 0x3C, group count 0xAE4). Groups, nodes
    (0x30 bytes), instances (0x110) and patches (0x1C0) are reached by index through 4-byte
    `{ushort, ushort Index}` references, not pointers. It is the only one: the
    copy of Tricky's header in `src/object/` is gone. `tInstanceId` is in `src/object/instanceid.h`.
97. **Tricky's tu_0025EC60, tu_0025EDF0, tu_00260B18, tu_00260FE0 and tu_00261030 are one file here**
    (`world/coursedata`; its static initialiser is named after its first function). `intersect/aifwddiff`,
    `intersect/pointqueries` and `intersect/intersect` are probably one file too (the cache classes' accessors
    are in the tail at 0x21F750, and nothing ends a file before 0x21F8C8); the cut is still Tricky's.
98. **`EA::Math::fAbs` and `__builtin_fabsf` schedule differently** though both give `abs.s`. A loop that
    jumps to its test has an assertion inside the condition (an inline getter with an assert).
    `refs[j].Index` gives retail's pointer-to-member form where a stepped `ref++` does not. A small header
    function with an assert can stay a real call with a copy per file (`isSectionEmpty`).
99. **`cWorldIntersectType`**: `IsPatchInt` is not virtual here, `IntersectSubPatch` is slot 9, and the base's
    inline virtuals have a copy in each shape file's tail (so `cWorldBoarder::IntersectSubPatch` is really the
    base's inline `IntersectSubPatch`, and that class's declared vtable is one slot off; no call uses it).
100. **`tInstanceRecord`** (`src/object/counternode.h`) still lacks the short at 0xFC (script set) and the short
     at 0xF4 (sphere-tree list index, where the header has `Audio`); `tIntersectInfo::Inst` is a `tInstanceId`.
     `getTexFlip`, `getRailResource` and `getSplineSegment` take the course data object, like the rest.
101. **`check_func.py`'s percentage is not proportional to the number of differing rows.** A source file whose
     includes fail outside `SKIP_ASM` breaks the retail-side build too.

## Added from the split of 0x1CF8B8-0x1DC530 (2026-12-24)

102. **Units**: `render/bxps2tex` (0x1CF8B8), `render/ps2bezierman` (0x1D5D98), `visualfx/fxloader` (particle
     texture loader), `object/keyframeanim` (0x1D7DA0), `main/memcard` (0x1D86C8). Two bounds are not proven:
     `drawPatchesInView` may be a file of its own, and `tu_001D7CE8` rests on the change of class alone.
     Tricky's snowfall and player-shadow code pairs with 0x1C0BB8-0x1C2828, before `cPS2IntC`.
103. **Correction to point 40**: 0x1D7DF0 is the animation frame's `init()`, not its constructor (it ends
     in a tail call); the class has an inline default constructor that calls it.

## Added from sound/bxaudio and sound/bxspeech (2026-12-24)

104. **The replay test**: an inline that does `game = gApplication.getGame(); replay = game->Unknown40;
     ASSERT(game != 0); return replay;` puts the replay pointer in `$v1` as retail does, and took many functions
     from about 98% to a match. `if (replay && replay->AutoReplay) return;` matches where the nested `if` turns
     the final call into a tail jump.
105. **Jump tables**: keep separate case bodies even when they are identical, and write empty and default cases
     out. A member reached through a `static inline` that returns a reference gives retail's two-step address
     (the settings object `gGameData`: a sub-object at 0x1278 with the track at 0x274 and the mode at 0x278).
106. **The speech code is a different implementation from Tricky's**; nothing in `sound/bxspeech` was ported.
     The settings object and the placeholder structs for the AI manager at 0x24 and the rider info at 0x394 are
     declared in the sound `.cpp` files and belong in shared headers. Not every near-match in these units has
     its `// NN%:` note yet.

## Added from the game object and program start (0x186EC8-0x18DBD0; 2026-12-24)

107. **`cGame` and `cApplication` have this game's layouts** now (`src/main/game.h`, `src/bx/appman.h`):
     `cApplication` has none of `cAppMan`'s members and no vtable; the text table is at 0x4, the language at 0x10,
     the model name list at 0x14, the running game at 0x6EC. This replaces point 59's local view of it. Reach the
     game with `getGame()`, never through the member: that alone took several functions to a match.
108. **A callee's return type shows in its caller**: an `sltu` that our code has after a call and retail lacks
     means the callee returns `bool`. The frame counter `libticks` is `volatile`.
109. **Leads, not applied**: 0x258848 is probably the compiler's float-to-unsigned helper `fptoui`;
     `_$_14cUnknown18A028` (0x18A028) is probably `cReplay`'s destructor; `cAI`'s race state is at 0x24
     (`src/ai/ai.h` has 0x1C).
110. **Calling a class's function through a C placeholder** (`RestartEvent(audio)`) matches only until the
     function gets its real name. Call it as a member when the class is known.

## Added from the rider and AI range (0x100000-0x122128; 2026-12-24)

111. **Units**: `ai/ai` (0x100130, holds Tricky's `ai/aistate` too), `ai/aiworld` (0x104018), `ai/boarder`
     (0x104C08-0x10E1D8), the air predictor (0x10E1D8), `ai/boarderrender` (0x115440, holds Tricky's
     `tu_0012C0E8` particle code too), `ai/computer` (0x11FCB8) and six unnamed ones. 0x100000-0x100130 is
     startup code.
112. **`cBoarder` in `src/ai/boarder.h` is still Tricky's layout** and blocks `ai/computer` and `ai/boarder`.
     Offsets seen: position 0xC0, velocity 0xD0, 0xF0, normal 0x220, 0x260 (Tricky 0x2E0), 0x36C.
     `src/ai/riderview.h` is a stand-in with the few proven members. `cAIWorld`'s table holds the loaded terrain
     groups. Most `// NN%:` notes in `ai/boarderrender` and `ai/computer` are shallow.

## Added from particles, the replay overlay and spline nodes (0x1E0468-0x1EF838; 2026-12-24)

113. **Units**: eleven, from `render/ps2particle` to `animation/boardermodel` (`config/ssx_us.yaml`). The cuts at
     0x1EAE80, 0x1EB0E0 and 0x1EC068 rest on class grouping and Tricky's order alone, so 0x1E9D98-0x1EF838 may be
     fewer files; 0x1E65C0/0x1E6B68 rests on a tail of inline accessors.
114. **Particles**: the pool is 500 particles (Tricky 250). **`cSplinePathNode`** is 0xB0 bytes, type 0x18
     (Tricky 0x3EA), replay marker 0xDEADBF1D, with the path index a `ushort` at 0xA of its script data; its box is
     not made into a cube and it has no colours of its own. The classes from 0x1EC068 on share a base of one word
     followed by the vtable pointer (vtable `_vt$12cMdfPoolUser`, destructor 0x1EF740).
115. **A forwarder's own code can't show its arguments**, because they pass straight through: take them from a
     caller. (`SetAlphaSort` is `(int, int)`, `DrawSprite` takes five references; both corrected.)

## Added from the bezier patches, textures and memory card screens (2026-12-24)

116. **`cPS2BezierMan`** has no virtual functions here; it is the object at `gApplication+0x6D8`, which
     `src/bx/appman.h` still calls `cPS2BezierMan`. The `asm("D_28")` labels in `render/ps2bezierman.cpp` are the
     VU1 entry points of the four patch programs (Tricky has the same table), not data addresses.
117. **Textures and draw state** (`render/bxps2tex`): 2000 texture entries of 0x58 bytes with no swizzle flag, 128
     hash buckets, a 0x44-byte draw state, 8 view states. `gPS2GraphicsMan` is 0x1460 bytes; its first word is the
     `cPS2TexMan*` and 0x8 the `cPS2DrawStateMan*`.
118. **`cMCOverlayManager`** (`main/memcard`): 26 vtable slots, vtable pointer at 0x170, mostly written from the
     assembly.
119. **`ASSERT(0)`** in a `default:` stops the compiler merging it with an identical case, and after a call at the
     end of a branch it turns a tail `j` back into retail's `jal`. A pointer that is reloaded, with its stores done
     before a call, has an `ASSERT(pointer)` in front.
120. **To tidy**: `main/memcard.cpp` reaches `getUnquotedString` (as `loadString`) and `MEM_checksum` through asm-label
     aliases. It passes `getUnquotedString` one argument, so that function's second `int` (`__Fii`) is in doubt.

## Added from the broad phase, rigid bodies and rider motion (0x12F290-0x145CC8; 2026-12-25)

121. **Units**: eighteen, all named by address (`config/ssx_us.yaml`): lesson manager 0x12F290, broad phase
     0x131BD0, human player 0x1335A8, rigid body 0x135AC0, trick naming 0x1367F8, rider controls 0x1388D0-0x13E840,
     motions 0x13E840-0x145CC8. The static-initialiser table at 0x277948 helped place the file boundaries.
122. **The control and motion classes** in `src/ai/boarderhandler.h` and `boarderstate.h` are still Tricky's
     layout, as `cBoarder` is (point 112): that blocks most of these units. Known here: `cCruiseControlState` 0x10
     bytes, `cResetWaitControlState` 0x14; rider index 0x24, speed 0xE0, floats at 0x370 and 0x374, voice handle
     0x6CF4; the player handler's saved state 0x890, input 0x8A0, rumble 0x8A4, replay cache 0x8A8.
123. **Asserts seen**: `ASSERT(a != b)` alone turned a 72% index lookup into a match; an assert inside a loop
     condition stops a load being hoisted; the broad-phase code asserts "box is in this pair" at each use, at the
     call site. The pad rumble's float-to-int is a plain cast. Wipeout replay markers are Tricky's plus 1 too.
124. **After merging a branch that named functions**, run `scripts/stale_placeholders.py` (point 110).

## Added from the second pass over the effects range (2026-12-25)

125. **128-bit register saves carry over** (found 2026-12-26). Our compiler never resets its list of registers that held a
     128-bit value: once a function keeps one in, say, `$s0`-`$s4`, every later function of the file saves those registers
     with `sq`/`lq` even for plain ints, and the others with `sd`/`ld`. In `animation/animblend`, `blendAngles8` holds
     128-bit values in `$s0`-`$s4` and `$fp`, and all functions after it (0x1EA5B8-0x1EAD68) save exactly those with `sq`.
     So they need `blendAngles8` written with 128-bit variables, not a flag. When a file's saves switch to `sq`, look at
     the first function that does it.
126. **Static initialisers are named after the file's first function**, so writing an earlier function can drop the
     initialiser from a unit's count until its stub is renamed.
127. **Shapes that matched**: `ASSERT(index >= 0)` right after `index = count - 1`; `ASSERT(i < n)` inside a loop
     body; `entries = X; entries[i]` for retail's pointer induction where `entry++` fails; `new (name, flags)
     char[n]` where a direct `REAL__MEM_alloc` call fails.
128. **0x1E0468 and 0x1E0598** are members of the draw state (Tricky's `RenderParticleEmitter` and
     `RenderSnowBoxFlakes`). The replay overlay derives from `cMCOverlayManager`; it and the model and loader
     classes of `tu_001EB0E0`/`tu_001EC068` are still partial structs in the `.cpp` files and want a header.

## Added from lights, shadows, snow and the graphics manager (0x1BD2D0-0x1CF490; 2026-12-25)

129. **Units**: `render/graphicsinit`, `render/lightman` (0x1BD888), `render/unknown295e90` (0x1BDB68),
     `object/objnodes` (fence meshes), `render/bxshadow` (`cPlayerShadow`, 0x1C0BB8; the name still has
     Tricky's address), `visualfx/snowfall` (0x1C1BE0), `render/ps2graphicsman` (0x1C2850). The first three may be
     one file: `cGraphicsMan` has methods on both sides of lightman.
130. **The graphics manager's** kick state (`gGraphicsMan`+0x280) and buffer states (0x284) are `volatile`; a view's
     0x1C is its field of view. `ShadowClearLockTexture` really takes `(int textureId, const tARGB& colour)`; the header and
     `ai/boarderrender`'s forwarder still say `(int)`. `tu_0018A278`, `tu_0018BFE0` and `tu_00186EC8` call 0x1BD2F8,
     0x1BD318, 0x1C3160 and 0x1CB670 by plain name.
131. **`visualfx/snowfall` is nearly Tricky's code**, with plain float-to-int casts instead of `floatToInt`. The
     compiler predefines `mips`, so nothing can be named that.

## Added from cameras and controller input (0x15AA48-0x185EF0; 2026-12-25)

132. **Units**: twenty-eight. Weak boundaries: 0x16C090, 0x170B68, 0x1834F0, and 0x180DF0 (`input/input` may hold a
     separate menu-screen file up to 0x1810A8). 0x185EA0 follows `bx/appman`'s delete copy, so it probably belongs
     to `bx/bxobjnode`'s file.
133. **Cameras**: the file classes take `(name, file, fallback)` with the files at `gpTrackCameraFile` and `gpCommonCameraFile`
     (Tricky takes the name alone); the camera data's position half is 0x11C bytes (Tricky 0x120), so region
     members from the radius on are 4 lower. `cOfflineObject`'s lookups are `find` and `findOfNode`.
134. **Input**: 49 button names (Tricky 47), parser arrays of 21, 15 and 15. The pad device has two fewer virtual
     slots than Tricky's.
135. **`port_tricky_unit.py` can carry Tricky's data definitions outside `SKIP_ASM`**, which shifts the link: keep
     them inside until the unit's data is split.

## Added from the HUD and overlay screens (0x1A2650-0x1BD2D0; 2026-12-25)

136. **Units**: `ui/overlayman` (0x1A2650) and `ui/hudoverlay` (0x1B72C0), each with one static initialiser and a
     delete copy at its tail.
137. **Overlay layouts** (`src/ui/overlayman.h`, this game's): `cScreenOverlay` is 0x1C bytes with the vtable pointer
     at 0x18 and 13 slots; `cOverlayMan` is 0x48 bytes with 15 overlays at 0xC (Tricky 19) and is at `cGame` 0x30;
     `cBackdropOverlay` is 0xEC bytes; `cSaveOverlay` derives from `cMCOverlayManager` with the backdrop as a virtual
     base. The title and menu fonts are in `cGame` at 0x58 and 0x5C, not in the application.
138. **Rider data seen from the overlays**: the rider pointer of a view is at `game + view * 0x80 + 0xA4`, its screen
     fade at rider 0x374. The AI object has a float time at 0x14, its state at 0x24 and an int at 0x438.
139. **An `asm("...")` alias of a C++ function hides a wrong signature from the checker**: call the member instead.
     The overlay functions have been converted; the game-data table's have not (point 141). `getUnquotedString` takes
     one argument.

## Added from animation banks and game data (0x145CC8-0x15AA48; 2026-12-25)

140. **All of the game's own code is split now** (0x100130-0x224638). Units here: `_Unknown/tu_00145CC8` (animation
     banks, pools and clip list, object `gAnimBankMan`), `ai/boarderanim` (the animation player,
     `cAnimPlayer`), `main/gamedata` (0x152380, the table of settings and records at `gGameData`),
     `_Unknown/tu_00157290` (its defaults), `main/raceprogress` (race set-up) and `sound/speechcallbacks` (sound
     callbacks).
141. **The game-data table** is `cGameData` in `src/main/gametable.h` (this game's layout). The Tricky leftovers that
     stood in `main/gamedata.h` are gone, and the file with them (2026-12-27).
     Still to convert: the local views in `src/ai/boarder.cpp` and `src/ai/computer.cpp`.

## The rider's layout (2026-12-25; replaces points 112 and 122 where they differ)

142. **`cBoarder` is 0x85A0 bytes and has this game's layout** in `src/ai/boarder.h`, `boarderstate.h` and
     `boarderhandler.h`; each member says whether it is checked. State (0x390 bytes at 0x10): position 0xC0, velocity
     0xD0, speed 0xE0, surface 0x210, normal 0x220, motion 0x34C, control 0x350, index 0x390. Rider: sphere tree
     0x3A0, animation players 0x6CF4 and 0x6CF8, event path 0x82F0, AI path 0x82F4, air predictor 0x8300, scoring
     0x8370, counts 0x83D0, handler 0x8584. The types at 0x6CC, 0x6CFC and 0x8370 are still Tricky's.
143. **The handler** has a control Tricky lacks at 0x7E0 (`cAirControl`), so control numbers from 19 up are
     Tricky's plus 1. Bases: Prewind 0x710, RailSlide 0x730, Spin 0x750, Sit 0x7C0, Getup 0x7D0, WipeOut 0x820,
     Recover 0x830, Lesson 0x840, ResetWait 0x850, bucket node 0x868.
144. **The control classes' replay pairs** are at 0x13A2C8 (Prewind), 0x13A800 (GateAnticipate) and 0x13BD80 (Spin);
     0x140AC8 is `cRailSlideMotion::gainFocus`; `CheerFinish` takes the rider. All corrected on 2026-12-25.
145. **`names_from_diffs.py --apply` traps**: it can give a name another address already has, rename a function's own
     definition along with a Tricky callee of the same placeholder, and spread a data rename into other units. Read
     its dry run first. `port_tricky_unit.py` can write empty Tricky functions outside `SKIP_ASM`, which shifts the
     link.

## Added from the front end (0x15AA48-0x185EF0; 2026-12-25)

146. **The front end is not Tricky's code**: Tricky's `fe/` classes look like a later rewrite, and the opcode
     alignment pairs only trivial accessors. Write it from the assembly. The real class names are in allocation
     strings: `FE3DStartScreen`, `FE3DModeScreen`, `FE3DPlayerScreen`, `FE3DTrackSelectScreen`, `FE3DCharSelScreen`,
     `FE3DCharCustScreen`, `FE3DCharFlipbookScreen`, `FE3DOptionScreen`, `FE3DLoadScreen`, `FEMCOverlay`.
147. **What each unit holds** (`_Unknown/`): `tu_00165A10` the front-end module, `tu_00168A48` 3D objects and cursor
     lists, `tu_0016AD28` the memory card screen, `tu_0016C090` the base screen, `tu_00170B68` the movie player and
     character select, `tu_001720C0` mode and options screens with popups and menu items, `tu_00177900` start, track
     and character screens, `tu_0017EA00` the load screen and flipbook. Not menus: `tu_0015AA48` the camera
     director, `tu_00160D98` `tCamData`, `tu_00164BD0` three `cBxObjNode` subclasses, `tu_00182A48` `cPS2Device`.
     `FE3DPlayerScreen`'s constructor (0x180DF0) is in `input/input`, so a screen file probably starts there (132).
148. **`src/fe/fe3dscreen.h`** has the screen classes: `cFE3DScreen` 0xB50 bytes with 20 vtable slots (pointer at
     0x4), `cFE3DRiderScreen` 23 slots, `cFE3DWidget` 6 (0x24), `cFE3DPopup` 6 (0x40), `cFE3DObject` 10 (0x284).
149. **Shapes**: a constructor's run of stores comes out rotated, with the last source statement in the delay slot;
     a derived destructor that is only `j base` matches with no destructor declared in the class.

## Added from the rider's controls and trick naming (2026-12-25)

150. **The rider's commands** (`src/ai/boardercmd.h`): cruise has 8 flag bits before the sticks, prewind three sticks
     from bit 4, wipe-out two sticks from bit 1. The controls read a single bit with an arithmetic shift,
     `(*(const int*)cmd >> n) & 1`, not an unsigned bitfield. `tBoarderValue::update` has `ASSERT(Y >= 0.0f)`.
151. **Still to correct**: the roster entry has a word at 0x28 (which foot is forward) where `gamedata.h` has
     `Unknown20[2]`; `riderscore.h` needs this game's `cRiderMetrix`, now declared inside
     `ai/ridermetrix.cpp`; `src/main/lessonman.h` is Tricky's layout.

## Added from ai/ai and the rest of the rider (2026-12-25)

152. **`cAI`** (`src/ai/ai.h`, `aimanager.h`, `aistatehandler.h`: this game's layout) has no lesson-selection state, so
     its states run 1 to 10; the handlers are at 0x2C-0x63 and the race state at 0x24. 0x101388 is
     `writeToReplayFrame` and 0x1013B8 `readFromReplayFrame`. Two "functions" at 0x101174 and 0x101184 were
     jump-table targets inside `startModeScripts`.
153. **Rider members with their real types**: 0x6CC the model object (`cBoarderModel`, `animation/boardermodel.h`), 0x6CFC a
     `cBoarderTextures` (`tu_001EAE80.h`), 0x8370 the scoring state (`cRiderMetrix`, this game's in
     `src/ai/riderscore.h`). The state's rotation is at 0xF4 and the word at 0x170 is an `int`. Vtable slots 0x78 and
     0x88 take no argument.
154. **`cInput`** has 48 buttons and 15 axes with the vtable pointer at 0x1FC (corrected). The settings' riders are 0x68
     bytes each with the pad number at 0x54.

## Added from the replay, animation and game data (2026-12-25)

155. **Replay**: a save has a 0x58-byte header; `cReplayCache` is a linked list of blocks of 200 commands and 200 run
     lengths (0x3EC bytes). `D_0027AD04` is the game-data table's `Unknown076C`.
156. **`gameAlloc`'s fill value tells the source form**: 0xDEADC0DE is `operator new`, 0xDEADC0ED is `new T[]`.
157. **The animation player**: `cAnimPlayer` (`ai/boarderanim`) and `cBoarderAnim` (`src/ai/ai.h`) are one
     class. Its constructor is `func_00151170`: the clip list at 0x20 (0x3B4 bytes), vtable pointers at 0x3D4, 0x3DC,
     0x3E0 and 0x3E4, the character's row at 0x3D8. The two declarations are still to be made one. `startIdle` and
     `startBackwardFast` take only the player. `startReplayCamera`'s second value is left unset by some callers.

## Added from the rider's motions and controls, second pass (2026-12-25)

158. **A small function near a unit's tail**: 0x58 bytes is usually the static initialiser of `ui/overlaycolours.h`'s
     colours, 0xE4 bytes one that also includes `ui/overlaytextcolours.h`. Include the header and name the stub
     `_GLOBAL_$I$<the unit's first function>`; it matches once that first function has C++.
159. **Shapes that matched**: out-of-line vector, quaternion and pair copies as small `extern "C"` functions whose body
     is the inline operation (`multiply(a, b)` of `math/quat.h` for the quaternion product); a clamp as a
     `static inline` `value < low ? low : (high < value ? high : value)`; `xori` then `beqz` from storing
     `a != 3 && a != 4` in a `bool` first.
160. **Members**: ground motion compares the roster's word at 0x28 (which foot is forward) with the rider's
     `Unknown1B4`; `tSurfData`'s snow damping is at 0x20, not 0x24 as `main/game.h` says. Vtable slot 0x88 is
     `endHighlight()`.

## Added from the front end, second pass (2026-12-25)

161. **The player screen is a file of its own**, `_Unknown/tu_00180DF0` (0x180DF0-0x1810B0, `cFE3DPlayerScreen`), split
     from `input/input`: `tu_0017EA00`'s tail inlines end right before it.
162. **Screens**: the vtable slot `addScreenEntries` is each screen's set-up function; `cFE3DListWidget` also derives from
     `cFE3DListBase` at 0x28; the front end's zero-filled `new` uses flags 0x80000000 | 0x10.
163. **An override's placeholder name carries the base function's address**, so renaming a stub by the address in the
     compiled symbol can put it on the wrong stub: go by the stub's own address.
164. **`cBxCamera` is the camera director** (`src/camera/camera.h`: 0xFA0 bytes, vtable pointer at 0xF9C, 16 kept shots
     at 0x4CC, three lists of 14 targets at 0xA4C). `startScript` is its member; its callers need the camera in a
     local first (`cBxCamera* camera = ...; camera->startScript(...)`), one expression loses their match.

## Added from the HUD, overlays and memory card, second pass (2026-12-25)

165. **`src/ui/replayoverlay.h`** has the replay's two overlays: `cReplayControlOverlay` (0x43C bytes, a backdrop) and
     `cReplayOverlay` (0x280 bytes, a `cSaveOverlay`). `ui/replayoverlay.cpp` still calls the destructors of the
     backdrop and screen overlays through `asm` aliases.
166. **Assert shapes**: one at the end of a void function stops the last call of a branch becoming a `j`;
     `bool waiting = ...; ...; ASSERT(waiting);` keeps retail's saved register; a stack pop is
     `ASSERT(depth > 0); x = stack[--depth];`.
167. **`check_func.py --unit` can show old figures when the unit no longer compiles**: look for `FAILED` in its output.
     An anchor text can also match a `#if 0` Tricky draft earlier in the file.

## Added from the rider's large functions (2026-12-25)

168. **`tSurfData`** (the surface records) is 0x60 bytes. The look-up is an inline with
     `ASSERT((unsigned)surface < 0x12)`. `updateGround` returns `bool`; `evWipeout` and `evTakeoff` return
     `float`.
169. **Vector maths in the motions**: `-v` calls `__ml__` out of line; `invxform` is in line in the same form as `xform`
     (local `unrotate` copies in two units; `math/quat.h` has another form); an inline component dot product, not
     `t3Vector::operator*`, turned a 72% function into a match.
170. **To tidy**: `func_00107408__8cBoarderffi`'s `int` is doubtful (the reset-wait caller sets none);
     `setupMass` looks like the function `boarderhandler.h` declares as `func_0010D6F8`; `arcTangent`,
     `isClipType`, `getSurface` and the rider's "middle" view are repeated in several units and want a shared
     header; the rail slide and spin declare local views of their command bits.
171. **A register swap between `this` and a pointer** is what is left in several of the largest functions (99%). The
     RTL dumps (`-da`, point 24) are the way to look at those together.

## Added from the large HUD and overlay functions (2026-12-25)

172. **Drawing on the overlays**: text goes through the variadic `cFont` family (`textShadowed`, `textShadowed`,
     `textShadowed`; calling them matches), wrapped text through `cTextBlock`. A full-screen view is a copy of
     the view entry, `View++`, `SetViewportWindow`, then `setOrtho`, under `ASSERT(View < 3)`. The colour object is
     `gShapeRenderer`; the HUD's layout table is `gHUDLayouts[gHUDLayout]`.
173. **Checked against the assembly** on 2026-12-25: the large functions of `ui/overlayman` and `ui/hudoverlay` under
     85%. Two behaved differently and were corrected. What is left there is registers and store order.
174. **Count stubs from `MATCHING.md`, not from the `.cpp`**: compiler-generated destructors have no C++ of their own
     but match.

## Added from cameras, input and the application, second pass (2026-12-25)

175. **`cPS2Device`** is Tricky's `_Unknown/tu_0017AD10` with its members from 0x0C on 4 lower; set-up step 4 falls to
     state 10 and step 6 sets the pressure flag to 1.
176. **Statement order**: adjacent stores often come out rotated, so permuting statements can find a match. Only keep a
     permutation that MATCHes, or that provably does the same thing: in a near-match a better score can hide a
     changed behaviour.
177. **To correct**: `ai/boarderrender`'s forwarder `ShadowClearLockTexture` should take `(int, const tARGB&)`; a one-argument
     overload of `ShadowClearLockTexture` exists only for it. Tricky's `ApplyDisplayMode` and `UploadImageRows` pair with
     `ApplyDisplayMode` and `UploadImageRows`.

## Checking a near-match for behaviour (2026-12-25)

178. **`scripts/behaviour_diff.py`** compares what the two sides of a non-match do, without regard to order or
     registers: calls, load and store offsets, constants. `--all` lists the functions of the whole project that call
     something the other side doesn't. Run it on every near-match before leaving it: a clean list means what is left
     is order, registers or spills. It can't see swapped arguments.
179. **Shapes**: where retail reloads a virtual base pointer at every use, call through the derived object, not a local
     pointer to the base; a jump table that starts at 0 with a default target needs an explicit `case 0: break;`.
     State and input logic matches much sooner than drawing code.

## Added from the rider's largest functions (2026-12-25)

180. **Name the vtables** (`_vt$...` in `config/symbol_addrs.txt`): a constructor or destructor that stores `D_002A...`
     vtables can't match until they are named. Naming 31 made the 4464-byte handler constructor match.
181. **Reading shapes**: an empty countdown loop before vtable stores is a member array with an empty inline
     constructor; an instance compared with 0xFFFFFFFF is a `tInstanceId`; an inline wrapper that ends in a call is
     not inlined, so it can't be used to force argument order.
182. **Tricky has closer drafts than the pairing shows**: its `func_00125088`, `func_00123FC8`, `func_0012B340` and
     `func_001284E0` are this game's 0x10F4D8, 0x10E6D8, 0x1148C8 and 0x112008. Look by what a function does, too.

## Added from the graphics manager and cameras (2026-12-25)

183. **`RenderPointStrip` takes `(int count, const tClipVertex*)`**, but its forwarders in `ai/boarderrender` and
     `render/boardtrail` declare it without arguments; its C++ is under `#if 0` until they are corrected together.
184. **Tricky's `ApplyDisplayMode`, `UploadImageRows`, `RunDmaKickThread` and `cLineBuilder`** carry over almost
     unchanged (`ApplyDisplayMode`, `UploadImageRows`, `RunDmaKickThread`, 0x1CF1A0). Reaching an array member straight
     from `this`, not through a local pointer, gives retail's addressing.
185. **Constructors that only build nested arrays** (`func_001BF130`, 0x1BF248, the pools in `__14cUnknown146910`)
     need the member classes defined with their empty or inline constructors, not logic.

## Added from the large menu functions (2026-12-25)

186. **Popups and menu items are built by inline constructors** inside each popup's constructor, so inline
     constructors in the `.cpp` carry most of those functions. The pause menu's options page is close to Tricky's
     logic (item fields Value 0x8, Max 0xC, Wraps 0x10).
187. **`cGame`'s member names carry other offsets**: `Unknown38` (the overlay manager) is at 0x30, `Unknown1C` (the AI
     manager) at 0x14, `Unknown54` at 0x44. Go by the offset comments in `src/main/game.h`, not by the names.

## Added from the rider's drawing and trick naming (2026-12-25)

188. **The rider's bone matrices** are `cBoarder::Unknown4AE0` (0x7630), not the model's. Where Tricky takes the length of
     the velocity, this game often reads the speed member. The surface record's float at 0x54 is Tricky's `Unknown58`,
     and the two after it are 4 lower too.
189. **Tricky's particle drafts** nearly match once `cPS2GraphicsMan` calls become `gGraphicsMan.func_0011EDxx` and
     `func_00250C10` becomes `fSinCos`. There is no `cVisualAnger` in `cBoarderRender` here.

## Added from animation and the replay, large functions (2026-12-25)

190. **A very large switch can be generated** by reading the jump table and the case blocks (the 12496-byte
     `play` matches that way): keep each description as its own symbol and write `&player->member` at each
     call, not in a local. Cases whose bodies come in another order in retail were written in that order.
191. **Clearing many bitfields** matches as direct statements; through an inline member function each word is reloaded
     after every store.
192. **Replay sizes**: `cHighlight` is 0x14 bytes, a player's save has 3 ticks. `OnAnimStarted` (`cBXAudio`) takes
     an `int`.

## Added from the lesson manager and the last rider functions (2026-12-25)

193. **`cLessonMan`** (`src/main/lessonman.h`, this game's): 0x2FC bytes with 7 state handlers (Tricky 11). The first
     half of `main/lessonman` is a picture-script player (`tLessonAnim`, `cLessonScript`, `cLessonCues`).
194. **`sizeof(cBoarder)` is 0x8590**, by its two allocation sites (point 142 said 0x85A0). The surface record's spray
     fields: Rate 0x30, Size 0x34, MinLife 0x38, MaxLife 0x3C, Texture 0x40, Grey 0x44, Lighten 0x48, Opacity 0x4C,
     Blend 0x50 (`main/game.h` still has Tricky's offsets).
195. **A definition for a plain `func_<addr>` stub needs `extern "C"`**: without it the function compiles under a mangled
     name and stays a stub without any error. Compare a unit's stub list with what you wrote.
196. **`RenderPointStrip`** is `(int count, const tBxVertex*)`; point 183 is corrected. Tricky's `SetViewportPerspective` is
     `SetViewportPerspective`. Tricky's source is the best lead for drawing code even where nothing was paired.

## Added from game data, world loading and the replay's objects (2026-12-25)

197. **No `asm` alias of a C++ function is left** (2026-12-25), and none should come back: the bytes can be right while
     the source isn't. `restoreObject` in `replay/replay.cpp` is written with `new (...) cXNode(bucket, data)` and
     matches.
198. **`cReplaySaveInfo`** (replay): 128 frame ticks, the slot count at 0x208, 16 slots, the last pointer at 0x24C.
     `tIntersectInfo::Inst` (0x38) is a `tInstanceId`; `intersect/intersect.h` still says a pointer. The controller
     node's slot `getBounds` takes a matrix to fill. `MEM_copy` stays `void`: declaring it `void*`
     loses about fifteen matches and three wrappers tail-jump to it; `loadReplayRoster` is the open case.

## Added from the sweep of small functions and the texture code (2026-12-25)

199. **A stub can have right C++ under a wrong name**: missing parameters, an inherited virtual's own name, `_$_15` for a
     16-letter class, an initialiser named after another first global. Compare the symbols of `obj/current` with those
     of `obj/target` for a unit to find them.
200. **Can't be paired by name**: per-file copies of a destructor (19 stubs) compile under the class's real name, which
     another address has; and the eleven files that are only the colour initialiser, whose first global nobody knows.
     Their code is retail's.
201. **`render/bxps2tex`** follows Tricky's source closely (`AddTexture`, the draw state functions). The exception is
     `layOutMemory`, the GS memory layout: no swizzle pass at the end and another switch for the filter settings.

## Added from world code, second pass (2026-12-25)

202. **`main/game.h`'s `tSurfData` and `cCourseConf` are still Tricky's layouts**: this game has 18 surfaces (0x60
     bytes each) and a 0x7C-byte course record. The settings functions `init` and `initCourseConfigs` use local
     structs with this game's; they want to be the shared ones.
203. **A stand-in class for calling a node's virtual needs `char [8]` before its virtuals**: the vtable pointer is at 8.
     One such call read it at 0.

## Added from finishing near-matches (2026-12-25)

204. **Cures for the last percent, by what they fix**: an assertion after the last store, at the end of a loop body or
     right after a call (store order, register swaps, reloads); a float or comparison argument bound to a local when the
     same call takes an address (looks like `this` swapped with a pointer); a test stored in a `bool` first (`xori`/`bnez`
     against `li`/`bne`); `if`/`else` or two returns against a ternary; `value += a; value *= k;` against one
     expression; an array reached as a struct member; the order of declarations and of independent stores; a plain cast
     where `cvt.w.s` doesn't use `$f4`; `obj.Class::~Class()` for a virtual destructor called directly.
205. **`scripts/permute_func.py`** searches those forms outside the build. Don't run `verify_build.sh` beside it (it
     rewrites `build.ninja`). A found assertion is only as good as its reading: keep it if a programmer would have
     written it there (`this`, a pointer used next) and the function matches; never keep an odd one in a near-match.

## Added from the checker change and the graphics manager (2026-12-25)

206. **`// compiled as: <symbol>`** on the line after a stub (rules in `scripts/check_func.py`): for a destructor copy, or
     the static initialiser of a file with nothing else, whose name can't be right (point 200). A file without a global
     gets a random name at each compile: write `_GLOBAL_$I$*`. 24 functions use it; MATCHING.md marks and counts them.
207. **A written function whose stub kept its bare name counts as a stub.** `scripts/name_written_stubs.py` finds and
     renames them. Quote the report's status, not a comparison made against another name.
208. **The graphics manager is `cPS2GraphicsMan`** (`gPS2GraphicsMan`). The flip is Tricky's `FlipDisplayBuffers` without the TV
     format bars; the structure is Tricky's, the offsets and constants are not.

## Added from game start-up, the memory card and the camera (2026-12-25)

209. **`tCourseGrid` and `tSoundBoxGrid`** (`sound/soundbox.cpp`): the course data has its corner at 0xC, the cell
     size at 0x24, width and height at 0x28; the grid keeps width, height, cells, items and end from 0x1C on.
     `courseWidth()`/`courseHeight()` are inlines that give 0 without a course. `initBoxGrid` reads both and compares
     the product with 10000 without using it: an assertion.
210. **Course records**: 11 `cWorldConf` of 0x7C bytes and 18 `cSurfPropCache` of 0x60; the options are at table+0x714.
     The replay files' playlist and the recorder's are one class, `cHighlightPlaylist`.
211. **Cameras**: a scene actor is 0x2C bytes (Tricky 0x30); the cue switch has no rider-by-character cases; cue types
     run to 32; no audio wait and no state 3 reset; `CamScene`'s and `CamAnimation`'s constructors take two file
     pointers (`&gpTrackCameraFile`, `&gpCommonCameraFile`).

## Added from the clipper and the GS memory layout (2026-12-25)

212. **0x1C7210 is Tricky's `ClipLineSegment`** and matches; 0x1C8688 is `RenderLineStrip`, `ClipPolygonByPlane`
     the triangle clipper. The net matrix is built as `t4Matrix net = Unknown12E0.matrix() * ScreenMatrix.matrix();`.
213. **A flag test as `andi; sltu`** comes from a small inline `bool testFlag(flags, flag)`; `(x & 2) != 0` becomes a shift.
214. **`layOutMemory`** has no join or swizzle pass, 64 slots (Tricky 80) and two debug dumps of the buckets.
215. **A grey made from one float** (open): `blankForMovie`, `restoreAfterMovie` and `Init` store three zeros, load the
     first back, copy it to three fields and call `fptoui` once. `main/loadmodules`' constructor does the like.

## Added from the second pass over near-matches (2026-12-25)

216. **"No instance" is an id of 0xFFFFFFFF.** Retail makes the constant with `dsrl32` of all ones, which is a
     zero-extended word; it was once read as 0xFFFF0000, which is the mask of an instance's upper flags and nothing else.
217. **A missed tail jump** (`j` in retail, `jal` in ours): write `return;` after the call. Where only one case of a
     switch reaches the `j`, put the call after the switch and let the other cases return. To find them, compare the
     number of `jal` in `obj/current` with retail's.
218. **`main/game.h`: the member called `Unknown2C` sits at 0x24**; retail's word at 0x2C is `LessonMan` (point 187).
219. **A turn that leaves the rotation alone is its own inline** in the motions' `resolve`; it raised four functions and
     matched one. Two switch cases that do the same are often written out twice; a `?:` in ours is often a nested `if`.
220. **Tools**: retail's `lui 0xFFFF; ori 0xFFFF` (or `0xFFFE`) means the constant or mask is unsigned (`0xFFFFFFFF`);
    a signed `-1` gives `addiu -1`. This cured six functions at 91 to 95%.
221. **Tools**: in `behaviour_diff.py`, a constant or offset that only one side has is worth reading first, also in
    functions above 95%: four of those were real errors (a memory card tested through the wrong index, a pool one node
    short, a wrong virtual slot, a wrong label field cleared).
222. **cGame's members** in `main/game.h` were renamed on 2026-12-25 to their real offsets (the AI manager is `Unknown14`,
    SnowCache `Unknown1C`, WorldConf `Unknown20`, the broad phase `Unknown28`, the overlay manager `Unknown30`, the
    replay `Unknown38`). Points 202, 210 and 218 were written with the old names.
223. The front end's zero-filled allocation is `new ("name", 0x80000010)`; plain `0x10` fills the block with 0xDEADC0DE and
    doesn't match.
224. ee-gcc converts float to unsigned inline; where retail calls `fptoui` (0x258848), call it by name. The calls for a
    constant black clear colour are the exception: ours folds them, with the same value stored.
225. `cFont::text(int, int, const char*, ...)` with a double as the first value picks the overload with a scale. Call it
    by its symbol (`text__5cFontiiPCce`).
226. EA's libraries are older than Tricky's. File system: 0x40-byte names, 0x10-byte big-file entries, an int semaphore as
    the mutex. File streams: 0x64-byte requests, a 0xAC header, buffers aligned to 0x80. Speech: 4 channels, no
    re-entrancy locks. Sound: 8 fixed streams without filters, `SNDSYSOPTS` 0x50 bytes, `CHANPUB` 0x6C with 2 voices, no
    IOP mixer voices, packet players with a 0x38 header and 0x10-byte entries, mix buffers of integers with 7 fraction bits.
227. The sound library uses no small data: its scalars are declared as unsized arrays here to get the same addressing.
228. Every function outside Sony's code has C++ since 2026-12-25. Still assembly: the start-up code (0x100000-0x100130) and
    Sony's SDK with the C runtime (0x243A00-0x26A258).
229. C++ for a function near the top of a file can change the name of the file's `_GLOBAL_$I$` symbol in the `SKIP_ASM`
    compile (it is made from the first global). The initialiser then shows as a stub: rename it to the new name.
230. The camera's data (`tCamDataValues`) has its positions at 0x38, 0x64 and 0x90, and the camera has no stage areas and
    no shake. File streams, memory classes (0x40 bytes) and speech (4 event banks) are older layouts too.
231. **Virtual slots Tricky has and this game lacks** (they shift every later slot, so never carry a slot's name over by its
     number): `cScreenOverlay` has no getters for the point distribution, next event, next venue, next race and help race
     overlays; `cBoarder` has no `setWipeoutScore` and one unnamed slot fewer; `cPadDevice` has no `getState`/`setState`;
     `cAsyncBigFile` has 8 slots to Tricky's 16. `beginHighlight` takes no argument here.
232. **A match can hide a wrong table**: the report forgives another name for unnamed data. `scripts/check_refs.py` found
     two on 2026-12-25 (the sound curves read from an empty area; a results column written into the row positions).
233. **`tCamDataValues` is 4 bytes shorter from 0x34 on**: positions at 0x38, 0x64 and 0x90, the shake time at 0xB4. Member
     names keep Tricky's offsets.
234. **Patterns that matched near-misses**: two equality tests retail keeps apart need an inline test joined by `||` (a plain
     `a == 0xF || a == 0x10` becomes a range check); when retail skips `p = 0` after a delete, the source is
     `if (p) { delete p; p = 0; }`; `stat[i]` can match where `stat++` doesn't; an argument loaded before a call to an empty
     function is a parameter; callees with plain C names must be declared `extern "C"`.
235. **After renaming a header**, change `#pragma implementation "<header>"` too, or its inline functions lose their copies.
236. **Constants in functions that don't match** weren't checked by anything: `scripts/check_constants.py` lists them. It
     found swapped preview angles, wrong pulse colours and rounding errors in the last digit (write such a constant with nine
     digits). Placement weights are 0.83299613, 0.33362994 and 0.16681497; the track list spacing is 18 per mode.
237. **Members named from Tricky (2026-12-25)**: about 930 members and 174 constants. Not carried over because this game uses
     them differently: `cBoarderState` 0x1E0 isn't Tricky's `PunchAngle`; the control state, overlay, text and animation ids
     have other values here. Names in the camera value structs, some `cBxCamera` flags, the `tMake*Data` structs and the
     `cPS2TexMan` mip fields rest only on the structs being alike in both games.
238. **Switch tables and branch targets** aren't compared by objdiff. `scripts/check_jump_tables.py` lists switches whose cases
     go elsewhere; `scripts/compare_run.py <unit> <symbol> -n 200` runs both versions on the same random memory and compares
     calls and stores. Together they found that the replay's step cleans up in state 11, records in 0 and 12, and handles
     input in every state it doesn't name.
239. **Data (2026-12-25)**: `scripts/check_data.py` compares every variable the C++ defines with retail's bytes; run it after
     each change to data. About 116,000 of the defined bytes are buffers that are zero in retail too. The credits text
     (`gCreditsText`) is left out on purpose: it is game text, not code.
240. **Function names from Tricky (2026-12-25)**: a name counts as original only where the two games' functions call the same
     things or have like size. 62 that rest on the class and its method list alone (most of `cMCOverlayManager`, parts of
     `cBXAudio`) are marked `tricky descriptive`: probably right, not confirmed.
241. **Linking the C++**: `scripts/check_link.py` lists names our C++ uses that nothing defines; `scripts/link_cpp.py
     --stub-missing` links an ELF from the C++ into `out/cpp/` (ignored by git, never run so far). Correct declarations matter
     there: `gNewRecords`, `D_0027BBFC`, `D_0027BC04` and `gAnimBankMan` aren't small data, and an identity matrix is written out
     from constants, not copied from a global.
242. **Comparing by running**: `scripts/compare_run.py --unit <unit>` or `--all` runs every function that doesn't match against
     retail's. Of 476 game functions 401 agree and 72 differ only weakly (mostly after an invalid pointer); 37 are less than
     half covered, so there "agrees" says little. It doesn't run callees.
243. **Virtual tables**: `scripts/check_vtables.py` compares every table we emit with retail's, slot by slot. The 23 names
     `check_link.py` still lists belong to tables no code uses (`cMovieNode`, `cCameraNode`, `cRailManNode`,
     `cTubeEndBoostNode`, `cCollideEmitterNode`, `cUnknownClipObject`): the compiler writes them out, retail has none.
244. **More patterns that turned near-misses into matches**: `x = c ? a : b` often gives a conditional move where retail
     branches: write `if`/`else` (or the reverse); `x = v; if (x < 0) x = 0;` to clamp; `int flags = 0; if (!x) flags = 1;`
     instead of `int flags = x == 0;`; one `int i` for the whole function shared by its loops; a pointer to the element first
     (`CHANPUB* first = sndgs.chan + voice;`); the operand order of `global == local`; a `const int&` for an early load. The
     sound library's levels per bus are one-element arrays (`chan->fxlevel[bus]`). There is no ASSERT in the EA libraries.
     `~cBxCamera` is right at 99.9%: retail calls this file's own copy of `~CamPath`.
245. **Five node classes of Tricky's aren't in this game**: `cMovieNode`, `cCameraNode`, `cRailManNode`, `cTubeEndBoostNode` and
     `cCollideEmitterNode` have neither a virtual table nor functions here.
246. **EA's sound library was assembled with `-G0`** (0x224638 to 0x234290; `SOUND_AS` in configure.py): float constants are built
     with `lui`/`ori` instead of loaded from `.lit4`. Tried on all library units on 2026-12-25: 7 functions of the sound library
     rise and none falls, while in REAL 27 fall and none rises.
247. **Return types and `volatile` found by sweeping**: a wrapper that returns nothing ends in a tail call; `memcpy` returns `void*`;
     `spchGetTick` returns `long`. Three `volatile`s in `snd_mix.h` were not in the original. One exit (`goto done`, `break`)
     instead of a `return` inside a loop often matches.
248. **The rider animation has one player per layer**: `cRiderAnim` for the body and `cHairAnim` for the hair (`ai/boarderanim.h`) where
     Tricky's `cBoarderAnim` plays three layers. What a sequence does at its start, on updates and at its end are objects with one
     virtual each here, plain functions in Tricky. `0xFFFFFFFF` built with `lui`/`ori` means the variable is unsigned (`GraftingMask`).

249. **A member read where it is used, not through a local**: retail often reads a member or element at each use where our C++ held
    it in a local pointer or reference. Dropping the local matched four functions at once and raises many others; statement order
    and a `short` return (`getSpeechLanguageId`) gave the rest of that round. No other compiler or assembler setting helps any
    group of files (all were tried on every unit).

250. **What gave 46 matches in EA's libraries** (2026-12-26): an assignment to a dead local after the last call keeps GCC from making
    it a tail call (retail's `jal`); locals left unset; one inline (`bigtype`) written `type = 0; if / else if`; a callback held in a
    local; the loop shapes of SSX 3's and Tricky's versions. `snd/cmn/smath64` is a `.c` unit: the only one that C changes
    (104 of the 119 library units were built as C; the rest gave the same code). The game's compiled-out assertions leave dead loads and
    compares: `scripts/dead_compares.py` lists them.

## Added after the Opus round (2026-12-26)

251. **`t4Matrix::setRotation` has a hidden ASSERT** on the axis's W. It leaves no code, but the matrix's address then escapes, so
     retail loads the axis again after each store. Tricky's `setRotation` lacks it too. The same check in the other matrix
     and vector inlines only loses.
252. **The order of int and float parameters in our own prototypes matters.** They go in different registers, so a wrong order runs
     correctly and still sets up the call in another order. Fixed for `drawPicture`, `blendValues`, `drawText`,
     `drawTextAligned`, `drawWrappedText` (character screen) and `drawHelpColumn`; suspect it wherever only a call's
     argument loads are out of order. Tricky's `blendValues` has the wrong order.
253. **The full matrix copy is inline asm**: all 44 in retail are `lq lq sq lq sq lq sq sq` with two registers. Copies of single
     rows are the compiler's.
254. **The front end's camera** starts from the identity with Y and Z swapped (`renderFrontEnd`).
255. **`floatToInt`'s inline asm blocks scheduling.** Where retail mixes the conversion with other instructions, the source is a
     plain `static_cast<int>` (`getSpinCmd`, `getGridCell`: 58% and 0% to matching).
256. **Matrix products are assigned straight from the temporary** (`m = a * b;`), not through a helper of ours that takes a result
     pointer (`playRange`, `turnLightMats`).
257. **Entry functions pass arguments nobody reads**: `cFE3DScreen::addCommonObjects(int)`, `cPS2MemCard::GetCardType(int device)`.
     Look for a register every caller loads before the call.
258. **The sound library takes a pointer to the array element first** (`VOICE* v = &sndgs.voices[voice];`), then reads through it, and
     reads hardware state through its inline accessor at each use, not through a local (`snddrv`: seven functions).
259. **An assignment to a local nobody reads, after the last call**, gives retail's `jal` and frame where ours would jump to the
     callee (`loadReplayRoster`, `cCountdownOverlay::renderBack`).
260. **Fields shared with an interrupt are `volatile`** (`SNDGLOBALSTATE::Unknown82`, `Unknown11A`), and a flag test may be held in a
     local taken before the other locals are set (`REAL__MEM_alloc`: `int top = flags & 0x10;`).
261. **`tmrint` saves the FPU registers with inline asm**: all 32 go through `$2` on the way in and `$18` on the way out.
262. **A compiled-out ASSERT in each case of a switch keeps real branches** where GCC would otherwise use conditional moves
     (`cGraphicsMan::AddTexture`). An assertion of ours that retail lacks costs a match just as well (`doFinishEvent`,
     `fadeInClipState`).
263. **The C libraries reuse one local for several values** (a parameter clamped in place, one `n` for two loops, a counter that
     becomes a distance): merging two of ours into one gave four matches in the sound library. Check the live ranges first:
     several merges that score higher change the behaviour.
264. **`a[i]` written as `*(a + i)`**, often with an assertion after it, changes how the address is formed (`cReplay::purge`,
     `removeHighlight`). **A `goto` loop** has no alignment `nop` and hoists less than `for (;;)` (`SNDSTRMI_framescallback`,
     `cFE3DWidget::selectItem`).
265. **Truth values and states in classes have an enum type of their own** (`tBool` in `include/common.h`, and one enum per state).
     GCC 2.9 gives each enum an alias set, so retail moves loads and stores of ints past them; with `int` members the order of the
     stores differs. It gave about twenty matches (the popup constructors, `rankRiders`, `allocMesh`, `STREAM_kill`, `setupShowoff`).
266. **`t4vect`'s copy takes an offsettable operand** (`"o"`): retail never has `lq %lo(symbol)`.
267. **GS and VIF packets are written as `*(*vifPtr)++ = x`** through the pointer to the pointer, and each matrix temporary of a
     `RenderModel` lives in a block of its own.
268. **`SNDPLATVOICE` is volatile from `spuaddr` on**: retail reads these fields again. It settled the parameter-copy group (`setclip`,
     `lowpass`, `highpass`, `timemult`), where the reload keeps the copy out of the branch's delay slot. Pointer members need their
     real type too (`short*`, `void*`), as GCC's alias sets follow it (`MIX_create`, `SNDPLATFORM_init`).
269. **An inline list accessor keeps the head in a local of its own and clears it afterwards** (`getfreerequest`: `head = 0;`): the
     dead store stops GCC from reading the copy through the other register (`STREAM_queuefile`, `STREAM_queuemem`). Two pointers to
     different types never alias; two of the same type do (`MIX_playinit` reads `pups` again after a `const void*` store).
270. **"Registers only" or "multiply order only" can be an inline accessor's argument order**: a course entry read through
     `courseOf(rider, board)` multiplies the board first (`fillDetails`, `loadRiderModel`).
271. **A matrix built as the identity with the 16-float constructor and then changed element by element** (`scaleObject`,
     `translateObject`). Copies from VU memory go through `volatile tQuadWord` (`copyFromVu0`).
272. **The vectors are plain structures, not unions** (`t3vect`, `t4vect`; SSX 3 has a union with an array). GCC 2.9 gives any access
     through a union alias set 0, so every store of a component made our code load pointers and integers again. It gave seventeen
     matches at once. Pictures and other small records are initialised structures (`= { ... }`), as GCC clears and then stores only
     what isn't 0.
273. **Float and int arguments loaded in another order than retail's**: our own prototype has its parameters in the wrong order (floats
     and ints go in separate registers, so the call still works). `rotateObject(id, axis, angle)`, `drawRiderName(..., int last)`.
274. **A constant that retail keeps in a saved register** can be a local with a compiled-out assertion on it, which stops GCC from
     propagating the constant (`renderFrontForView`, `drawResultsBackground`).
275. **Two nested ifs instead of one `&&`** when retail loads two neighbouring words separately: GCC merges the `&&` into one `ld`
     (`drawHelp`). Chained assignments (`a = b = c = 0.0f`) and a local reused as a loop counter also decide store order
     (`cFE3DObject`'s constructor, `loadChoice`).
276. **A local that is loaded and never read** (`updateStreamers`), and the reverse: no locals at all, the whole member expression at
     each use (`beginHighlight`). A count taken by reference before the loop (`stopScene`). `State` stored once after the switch, with
     each case ending in the same call (`cReplayOverlay::setState`).
277. **Pad and device flags are `tBool`** (`tPS2PadInput`, `cPS2Device`). Path getters are inlines with a range assertion each
     (`cPaths::getTrackPath`, `getAIPath`).
278. **GS and DMA packets written in index order** ([0], [1], ... and then the pointer advanced), with the colour's channels and the
     programs' addresses in locals first (`drawUntextured`, `drawColouredRider`).
279. **A value taken into a local before a store or an assertion** gives retail's later load or delay slot
     (`cFE3DCharSelScreen::process`, `inputList`). An `lw` of a state member with an `li` beside it in front of a loop is a
     compiled-out assertion. Three assertions in `drawUntextured`'s loop keep GCC from stepping the entry's offset.
280. **Assertions on a local pointer**, `ASSERT(slot); ASSERT(slot->Frame);` (`cHighlightPlaylist`), or two conditions in one
     assertion (`loadPaths`); and the reverse, an `ASSERT(this)` or `ASSERT(data)` of ours that retail doesn't have (`setMessage`,
     `readScrollData`). `textCentredShadowed` takes its format last (point 273 again).
281. **Counters declared at the top of the function, or one counter for all its loops**, decide spill slots, frame size and registers
     (`drawCourseModels`, `UpdateRankingPlacement`). A pointer worked out from the index each time instead of advanced
     (`scaleModel`); a read inside the `while` condition (`addDiscDirectory`); a comparison against a constructed `t3Vector(0, 0, 0)`
     through an inline (`keepCameraClear`).
282. **SSX Tricky's shape first** for the camera, the rider's pose, the shadow projection, the results and the snow strips: a rider local,
     one counter, the list's kind as an enum, the scratch matrix written through its members (`updateViews`, `endRace`,
     `CalculateShadowProjection`). A matrix row or a vector copied number by number through a `float *` instead of a constructor
     (`copyRow`, `t4Matrix::preRotate`, `cBoarderModelPart::transformHotSpot`).
283. **A value chosen into a local with `?:`, then stored**, instead of a store in each arm (`matrixToAngles`, `matrixToAnglesInYZX`). The
     opposite in library code: the same store in both arms, which GCC joins again but counts for the registers (`STREAM_cancelrequest`).
284. **Pointer and enum types decide what may be moved past a store**: enum fields in the draw state (`SetupDrawState`), typed tables
     on one side and untyped ones on the other (`SNDBANKI_playtimbre`), an `unsigned short *` for the output (`UNDXT_decode`).
285. **Unrolled steps with a local of their own each** (`MIXI_combfilter`), or one local holding several values in turn (`REAL_vsprintf`,
     `SNDSTRMI_create`), and a loop entered in its middle (`UNHUFF_decode`).
286. **States of their own type**: the memory card's state is an enum, the running, widescreen, flipped and filter flags are `tBool`, so
     that a store to an `int` beside them doesn't force another read (`cPS2MemCard::Update`, `cUVScrollNode`, `updateTurn`). A value
     that retail reads again although nothing was stored is `volatile` (`cLoadScreen`'s Unknown44).
287. **Assertions whose constant survives**: `ASSERT(State != 1)` leaves its 1 in the early return's delay slot (the animation bank
     loaders); one after each allocation (`loadCourse`), one on the kind inside a texture getter (`cSnowPuffs::render`).
288. **Setters and accessors of other classes in line**: `setSaveSize`, `setLoadFileType`, the light matrices, `setColumnWidth`, the
     graphics manager's colour and brightness. `t4Matrix::translate` checks that its vector is a point (w is 1).
289. **References instead of pointers for vectors** (`setViewFromAngles`, `setLightMats`, `listGroupsNear`), pairs passed by value through the
     stack (`copyObjectTexture`), and speech functions that return `iSPCH_AddEvent`'s result (`SayTrick`).
290. Two of our functions behaved wrongly until they matched: `startLoadBlocks` skipped loading the riders when the start speech was
     absent, and `setupAnimation` had wrong clip offsets. A partial function that passes `compare_run.py` isn't proven.
291. **What Tricky's headers declared and this game doesn't have** was removed on 2026-12-27: 458 declarations that nothing
     used, and the headers `main/gamedata.h`, `ai/animbank.h`, `ai/skelsequence.h`, `ui/overlaydefaults.h`, `ui/uidef.h`,
     `_Unknown/tu_00201B50.h` and `_Unknown/tu_00203E98.h`. A Tricky unit ported later may miss them: check the class against
     this game first, then declare what it needs. `ai/player.h` still has Tricky's `cPlayer`; the real one is in `ai/player.cpp`.
292. **Enumerations differ in their values** more often than in their names: the game modes, the animation banks, the
     lesson's states, the node signals and the sound box kinds were each checked against the code here. Take Tricky's
     names and never its numbers.
293. **Enumerators instead of numbers don't change the code; an enum type instead of `int` can** (point 284). Where it did, the
     member stays an `int` and the enumerators are used with it.
294. **Oddities of retail, kept and commented**: `cReplay::reset` links 16 of the pool's 64 highlights though each of 4
     players may hold 16; `cApplication::setLanguage` passes British for French, and `loadLanguage` ignores its argument;
     the start-up memory card screen cuts the closing quote off in the text table itself, and its "white" is black.
295. **The speech library (`lib/spch`)** is an older version than Tricky's: 4 channels, 12 parameters, all four high bits of a bank's
     flags mean cycle bits, and its callbacks are separate globals. The structures otherwise agree, and their names are now Tricky's.
296. **The memory card's states** have Tricky's names but not its numbers, and the libraries' limits differ too (8 open files by default,
     500 particles). A number that is the same in both games proves nothing.
297. **Rotations, for a port**: both `setRotation`s turn the opposite way from the quaternion for the same axis and angle, `(a * b) * v`
     is `a * (b * v)` for `t3Matrix`, and `transform()` multiplies by the transpose.
