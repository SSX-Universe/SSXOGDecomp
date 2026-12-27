# Problematic functions

Functions that don't match yet after a real attempt, as in the SSX 3 decomp's file of the same name. One entry
per function: the unit, the mangled symbol, the best match percentage, what still differs and what was tried.
See "When a function won't match" in [AGENTS.md](../AGENTS.md).

## Working on the last functions

Two scripts, both outside the build (they don't change the source):

- `scripts/variants.py <unit> <symbol>` prints the instructions that differ, and compiles many forms of the function in
  one go (15 to 180 a second): every combination of a list of replacements (`--slots`), or a random search (`--search`).
- `scripts/sched_trace.py <unit> <symbol> [text ...]` prints the order in which the scheduler took a block's
  instructions, with their priorities. `scripts/rtl_alloc.py` does the same for register allocation.

How to use the trace. In `sched1` a block's instructions go out one by one, those with the highest priority first
(priority: the longest chain of latencies to the end of the block). At equal priority the instruction that depends on
the one just issued goes later, then the one with more instructions waiting for it goes first, then the lower number,
that is the source's order. So:

1. Find the block with a text of the wrong instruction and read which of the two came first and why. Unequal priorities
   need another dependence: another type (alias sets), a value used by a later instruction, a call or a block boundary moved.
2. Equal priorities need another source order, or another number of instructions waiting for the value.
3. Two registers exchanged: `rtl_alloc.py` prints each value's uses and length of life. The higher
   floor(log2(uses)) * uses / length goes first and takes the first free register. Only forms that change one of those
   numbers (a use more, an instruction between definition and last use, a block boundary) can exchange them.

Search only the forms that this leaves; `SNDPLATFORM_outputcaps` matched without a search at all.

## Inline asm in the shared math headers

Not a function that fails to match, but the one place where matching code rests on a guess: that the original was inline
asm here too. No source or symbol confirms it. The evidence is that retail repeats each sequence exactly, with the same
fixed registers, inside otherwise compiled code, and that our compiler never produces it.

- `src/math/eamath.h`: `abs.s`, `sqrt.s` and the round trip through an integer; VU0's random number (`fVURandom`);
  `floatToInt` (`cvt.w.s $f4`, then `mfc1`), which hard-codes `$f4` and so is close to a register pin. Retail has that
  pair at 218 sites in 75 functions, and our compiler never picks `$f4` for a cast (the header's comment records the
  approval of the exception).
  Use it only where retail has the pair; everywhere else the source is a plain cast, which also schedules differently.
- `src/math/vector.h`: the vector operators on VU0 and the copy of a vector (`lq`, `sq`), which the compiler must not see
  through.
- `src/math/matrix.h`: the matrix products, the sum, the transpose, the scaling and the full copy. Copies of single rows
  are the compiler's.
- `src/math/vu0micro.h`: one helper for each microprogram call or projection. Its head says which are volatile and why,
  and which take the matrix as a memory operand.

The same reasoning, outside the headers: `src/bx/math3d.cpp`, `src/render/graphicsman.cpp`, `src/render/vu0patch.cpp`,
`src/ai/boarderground.cpp` and `src/animation/animblend.cpp` have sequences that a single function uses.
## Causes behind the last matches (2026-12-27)

Each of these decided a function that random search had not matched; the function is the example.

Types and expressions
- Two stores through pointers of different types are in different alias sets and may change places; with one type the
  first is tied to the second and gets a higher priority (`cUnlockedOverlay::onShow`: `const char*` for both arrays;
  `initStatPoints`: a `tBool`, not an `int`).
- A value computed into a temporary and one in a named vector get different stack slots (`cMeshAnimNode::render`).
- `*p++ << n` and `*p << n; p++;` schedule differently (`MUT_decodeframe`); the order of a method's parameters is the
  order in which its argument registers are set (`cFE3DScreen::animate`).
- The type of a flag matters: a `tBool` is in another alias set than an `int`, so its store does not wait for the others
  (`cGame::Init`, `cRosterFiller`). The same holds for tables of enums.
- An `asm` temporary of type TImode (`tQuadWord`) needs two spill registers in a row, an `int` one does not (`poseAll`,
  `DrawMenuStrip`).

One variable or two
- If retail loads a value into a register although a lower one is free, look at what held that register before: it is
  often the same variable (`cRailSlideMotion::resolve`, `drawDialogue`, `cSaveOverlay::drawSaving`).
- Setting a pointer twice stops gcse from replacing its copies, so it keeps a register (`cMeshAnimNode::render`).
- A constant or argument in a local, made before a test, is shared with what follows it (`recordRaceRewards`,
  `showNextRecordTable`).

- A pointer set once to a symbol gets no register if it lives across many calls: it is formed again at each use
  (`cGame::Init`).

The size of a function
- cse forgets everything after 1,000 instructions (notes don't count). In a very long function the place where it does so
  shows how many instructions stood before it, also those that are gone in the end: `cRosterFiller` writes the
  same outfit four times over for riders that have only one. The scheduler forgets its pending stores after 32.

The loop pass (`.loop` dump: "Loop from .. to ..: n real insns", "move-insn savings", "not desirable")
- An instruction leaves the loop if threshold * savings * lifetime >= n. The threshold starts near 64 in a loop with
  calls and falls by 3 for each instruction moved. The pass runs twice.
- Lifetime: an address formed inside an inline function lives one instruction, written out it lives two
  (`cReplayControlOverlay::drawHelp`: one text without the inline). A named value lives longer too (`checkAligned`).
- n: gcse puts `p + 1` into up to three blocks when it is written as `p++` in the heading; as a local at the top of the
  loop it is there once (`cTexFlip::init`: 69 and 59 instructions became 67 and 58, and the address is moved in time).

Register priority (floor(log2(uses)) * uses / length) and blocks
- A conditional assignment to a variable that nothing reads again (`if (a < b) { x = 0.0f; }`) splits the block for the
  register allocators and is gone from the final code; one integer assignment alone may become a `movz`, two do not.
  The variable must be used elsewhere, or it is removed too early. `ASSERT` leaves a mark that outlives it, into the
  second scheduling. A float comparison in the function's last block stays in the code, an integer one does not.
- A register that gcse fills at the end of a block ("PRE" copy) can only share a register with a value of that block if
  it has a block of its own (`startDiscFileRead`). The same test's `slti` makes a value live one instruction longer.
- Such a test right after a call ends the block at the call: what follows can no longer be scheduled among the call's
  arguments, so they keep their own order (`SFILTER_unpackmtf`, with two dead integer assignments).
- Two such tests on a member do what a test on a variable without a value yet did before (`cSaveOverlay::drawSaving`):
  one more use puts `half` before `bottom` and `height`. Never read a variable that has no value.
- `length = size` after the text is copied gives `length` a shorter life, and so another register, than the same
  value set before it (`output_number`).

The last pass, which fills the delay slots (reorg, `.dbr` dump)
- `beqzl` where `beqz` would do: the register the moved instruction sets must still be read on the other path when the
  slot is filled. A test whose two arms end in the same store can be that read. It stays until reorg if the second arm
  first loads a pointer again into the same local (written twice, so one register) and gcse can't see that the load is
  the same, because another test stands before it. Reorg finds the load redundant, takes it away and then removes
  the test, so the final code has nothing of it (`cWorldCircuit::endRace`).

Such statements are commented in the source. They are for the match only and say nothing about the original.

Still open, with what is known:
- `cMemCardBootScreen::drawMessageBox`: 0.1640625f and 0.25f swap f23 and f24 (6 rows). Retail needs one instruction
  between their loads after the first scheduling, or one use more of 0.25f. A dead test on both after the last call gives
  the registers but leaves the last delay slot wrong (2 rows): the two constants then no longer die at the call's
  arguments, so the copy for the height goes before them. Copies of the font, the box, the footer, the colour and y, constants
  in locals, an inline function for the icons and about 60,000 random forms with dead tests did not get below that.
  The missing instruction has to be ready just after textExtent returns and have a priority above 8 (sched1 dump). Far
  texture edges as `near + 0.0859375f` (all three pairs differ by that) are folded before it matters; the width's type, the
  box through a pointer, aggregate initialisers and reused locals (about 6,000 forms, 2026-12-27) stay at 6 or more.
- both `cFont::text`: the packet's header (43 rows as committed; only the `char` one was searched, the end of the other is
  the same text). Checked with compiler dumps on 2026-12-27:
  - The last block needs three or four more instructions of priority 5 or higher in the first scheduling, gone after
    reload. They hold back `lui 0x5000` until the colours are converted, so that it gets v0. It also needs a fourth
    reference of the pointer to gPS2GraphicsMan: with three the constants 16, 0x56 and 0x5252 are allocated first and it
    gets t6, not t2.
  - Proof, not a solution: the header in its natural order, `end` declared before the loop and set after the header, and
    empty asm copies of the pointer (two), of `count * 2 + 3` (one) and of `end` (one) leave 3 rows, all of them slots the
    asm takes in the second scheduling. Two copies each of the pointer and of `out` leave 4.
  - Ordinary copies don't do it. cse keeps one only if the variable was used before the block, and combine then merges it
    unless its source was used before it and its result has two uses. The pointer has only two uses in all.
  - A local reused for 0x56, 16 and 0x5252, with the pointer formed before the assertion and the colours scaled into floats
    first (blue, alpha, red, green), leaves 14 rows with no asm. The reuse orders the stores, so the constants are set early
    and fill those slots. But all three then share a register, where retail has t3, t4 and t5. Not kept.
  - The natural order without tricks gives 27 or 28 rows. Tried without gain: assertions in pairs at every place, nested
    inline functions, bit fields, unions and structures for the words, constants set before the loop.

## Near-matches, 97% and up (2026-12-25)

What was tried on these with `scripts/permute_func.py`: an assertion at each place, statement swaps and moves,
a call's argument or a test bound to a local, compound assignments, `if` arms. The search is cut off by time on
the large units, so it is not exhaustive. The notes are the ones in the source.

- `util/huffread`, `HUFF_decompress__FPUcT0` (3216 bytes), 100.0%. The addresses of deltatbl and cmptbl are spilled to 0x4D0 and 0x4CC, retail has them the other way round.
- `ai/player`, `func_00134C40__7cPlayerP6cInput` (2224 bytes), 100.0%. The parser's destructor is this file's copy func_00135A38 in retail; the empty inline one of
- `render/particle`, `calcBoundBox__16tParticleEmitterR9tBoundBox` (11232 bytes), 99.9%. Retail reads NumParticles into v0 for the first of the three products with Xi and copies it to a2 for
- `ai/player`, `func_00133930__7cPlayerP14tComputerInput` (4880 bytes), 99.9%. Only the two loads that start the record are in the other order.
- `object/railmannode`, `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` (376 bytes), 99.9%. Only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
- `object/scriptnode`, `func_00122F48__11cScriptNode` (336 bytes), 99.9%. One difference is left in the loop's last step.
- `camera/bxcamera`, `_$_9cBxCamera` (192 bytes), 99.9%. Retail calls func_0015F340, this file's own copy of ~CamPath.
- `ai/motion/groundmotion`, `resolve__13cGroundMotion` (3312 bytes), 99.8%. Retail copies the boarder pointer into $a4 before the turn's rate; ours reloads it (4 bytes).
- `render/ps2graphicsman`, `UploadImageRows__15cPS2GraphicsManiiiiiiii` (496 bytes), 99.8%. The operands of one `or` in the last tag are added in the other order.
- `render/ps2graphicsman`, `HasQueuedFlares__15cPS2GraphicsMan` (120 bytes), 99.7%. The operands of the second array's address are added in the other order
- `ui/hudoverlay`, `func_001B7188__11cHUDOverlay` (2008 bytes), 99.6%. Register order in the first loop's address, the order of the two loads of the 0x144 test, and one score copy
- `render/bxps2tex`, `func_001D32B8__16cPS2DrawStateMani` (608 bytes), 99.6%. Two loads of the current state come out the other way round
- `ai/motion/wipeoutmotion`, `func_001435F0__14cWipeOutMotionfP14tIntersectInfo` (2720 bytes), 99.5%. 4 bytes shorter; only where the friction argument of the last impact is loaded differs.
- `util/menu`, `render__14cColorMenuItemG5tRect` (1072 bytes), 99.5%. The two registers that walk from the item to its font (Menu, MenuSys) are swapped at the second
- `render/2drender`, `func_0019FF30__14cUnknown337FE8ffffRC5tARGBT5` (320 bytes), 99.5%. The two alphas are in each other's registers. With setVertex() it is further off (61%).
- `ui/hudoverlay`, `__11cHUDOverlay` (10152 bytes), 99.3%. Retail loads the track before it stores Unknown0FC (and keeps the NumPlayers load out of the delay slot)
- `ui/hudoverlay`, `func_001B9A78__11cHUDOverlay` (1176 bytes), 99.2%. Retail forms D_0028ACF8's address again where ours keeps it.
- `main/loadmodules`, `func_00216B18__14cUnknown216900` (824 bytes), 99.2%. The fade's colour pick has its three registers permuted (retail reads Unknown44 into $v0 first and has
- `ui/overlayman`, `func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff` (520 bytes), 99.2%. 4 bytes shorter
- `sound/musicsys`, `MUSIC_LoadLoopBank__9cMusicSys` (208 bytes), 99.2%. No note.
- `sound/bxaudio`, `func_00202518__8cBXAudioP13tAudioEmitter` (1552 bytes), 99.1%. The pointer to the named bank's flag and its name are built in another order
- `sound/bxaudio`, `func_00203310__FP15tAudioUnknown50P8cBoarderPiT2` (1424 bytes), 99.0%. No note.
- `bx/appman`, `func_001855B0__14cUnknown184250PCUsT1T1` (704 bytes), 98.9%. 4 bytes shorter
- `fe/fe3doptionscreen`, `func_00173278__11cFE3DWidgetP5cFontiif` (584 bytes), 98.4%. The same code but for the order of a few stores.
- `object/railmannode`, `update__13cUVScrollNode` (848 bytes), 98.7%. Ours reads the flag at 0x48 once more after the turn-round, and two branches are not the likely form.
- `sound/sndplayopts`, `__12cSndPlayOptsii` (520 bytes), 98.7%. The same instructions with $v0 and $v1 exchanged from the first read of mInst on (and the vtable's
- `camera/bxcamera`, `func_0015D600__9cBxCameraPCcT1fffiii` (440 bytes), 97.3%. An instruction of the D0C0 call's set-up is still in another place.
- `ui/replayoverlay`, `func_001E4340` (440 bytes), 98.7%. One instruction longer
- `ai/control/cruisecontrol`, `update__12cBumpControlRC11tControlCmd` (368 bytes), 98.7%. The two registers of the clip table index are the other way round.
- `object/railmannode`, `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` (344 bytes), 98.7%. Only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
- `fe/fe3doptionscreen`, `func_001746E0__10cFE3DPopupi` (480 bytes), 98.6%. The same code but for a few branch delay slots.
- `util/menu`, `drawBox__FG5tRectG4tRGBi` (824 bytes), 98.5%. One instruction sits two places early (the address of the light colour, addiu a1,sp,0x10, before the last
- `sound/speechsys`, `LoadConfig__15cSpeechInstanceiPCc` (672 bytes), 98.5%. The count of event files is incremented through $v0 where retail uses $v1 (three instructions).
- `camera/campath`, `func_00162938__7CamPathRC8tCamShotT1T1T1f` (920 bytes), 98.4%. In the copy of the returned shot, the last word of Unknown24 is stored one word earlier in retail's
- `ui/overlayman`, `func_001AC838__17cPauseMenuOverlayP10tPauseMenu` (336 bytes), 98.4%. The float registers of the two maxima are swapped.
- `ai/control/spincontrol`, `loseFocus__12cSpinControli` (944 bytes), 98.3%. The two quaternion temporaries are placed and copied in another order.
- `object/broadphasebox`, `func_00132F70__14cBroadPhaseBox` (688 bytes), 98.2%. Retail keeps the branch of the box-in-pair assert at the top of the sort loop; ours loses it (676 of
- `fe/fe3dtrackselectscreen`, `func_00178458__22cFE3DTrackSelectScreen` (656 bytes), 98.2%. The same calls and stores; retail counts its loops down.
- `render/bxps2tex`, `func_001D25F8__10cPS2TexManiiRPUl` (920 bytes), 98.1%. The order of the last mipmap register writes
- `camera/campath`, `func_00162CD0__7CamPathP10tCamTargetPi` (1584 bytes), 98.0%. Register and stack differences.
- `render/ps2bezierman`, `DrawPatches__13cPS2BezierMan` (1408 bytes), 98.0%. The texture ids are compared in another register before being passed, and the list countdown uses another
- `ui/replayoverlay`, `__21cReplayControlOverlay` (232 bytes), 97.9%. The zero stores after the text's width are in another order
- `fe/fe3doptionscreen`, `func_0016DC60__17cFE3DOptionScreen` (1104 bytes), 97.6%. Retail tests the popup's answer with a range check first; some store scheduling.
- `object/rollermodifier`, `setW__10cRigidBodyRC8t4Vector` (584 bytes), 97.6%. The registers of the matrix inverse's cofactors differ, and two of their scalings are in another order.
- `ai/motion/wipeoutmotion`, `func_00142BE8__14cWipeOutMotion` (832 bytes), 97.5%. Same size; the inversion's loads and multiplications are ordered differently.
- `render/ps2graphicsman`, `SetViewportOrthographic__15cPS2GraphicsManffffffffff` (328 bytes), 97.5%. The order of a few instructions.
- `ui/overlayman`, `func_001B7188__19cRaceResultsOverlay` (920 bytes), 97.2%. The same calls and stores; registers.
- `object/railmannode`, `func_00128E08__13cUVScrollNodePii` (456 bytes), 97.1%. The loop's copy of the mesh count is in another register ($t0 in retail).
- `ui/overlayman`, `func_001B7188__17cPauseMenuOverlay` (608 bytes), 97.0%. 4 bytes shorter
