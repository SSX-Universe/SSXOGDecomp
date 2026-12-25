# Problematic functions

Functions that don't match yet after a real attempt, as in the SSX 3 decomp's file of the same name. One entry
per function: the unit, the mangled symbol, the best match percentage, what still differs and what was tried.
See "When a function won't match" in [AGENTS.md](../AGENTS.md).

## Near-matches, 97% and up (2026-12-25)

What was tried on these with `scripts/permute_func.py`: an assertion at each place, statement swaps and moves,
a call's argument or a test bound to a local, compound assignments, `if` arms. The search is cut off by time on
the large units, so it is not exhaustive. The notes are the ones in the source.

- `util/huffread`, `HUFF_decompress__FPUcT0` (3216 bytes), 100.0%. The addresses of deltatbl and cmptbl are spilled to 0x4D0 and 0x4CC, retail has them the other way round.
- `_Unknown/tu_001335A8`, `func_00134C40__7cPlayerP6cInput` (2224 bytes), 100.0%. The parser's destructor is this file's copy func_00135A38 in retail; the empty inline one of
- `_Unknown/tu_001DC530`, `calcBoundBox__16tParticleEmitterR9tBoundBox` (11232 bytes), 99.9%. Retail reads NumParticles into v0 for the first of the three products with Xi and copies it to a2 for
- `_Unknown/tu_001335A8`, `func_00133930__7cPlayerP14tComputerInput` (4880 bytes), 99.9%. Only the two loads that start the record are in the other order.
- `object/railmannode`, `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` (376 bytes), 99.9%. Only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
- `object/scriptnode`, `func_00122F48__11cScriptNode` (336 bytes), 99.9%. One difference is left in the loop's last step.
- `_Unknown/tu_0015AA48`, `_$_9cBxCamera` (192 bytes), 99.9%. Retail calls func_0015F340, this file's own copy of ~CamPath.
- `_Unknown/tu_0013F678`, `resolve__13cGroundMotion` (3312 bytes), 99.8%. Retail copies the boarder pointer into $a4 before the turn's rate; ours reloads it (4 bytes).
- `render/ps2graphicsman`, `func_001C4AB0__14cUnknown2913B0iiiiiiii` (496 bytes), 99.8%. The operands of one `or` in the last tag are added in the other order.
- `render/ps2graphicsman`, `func_001CB4E8__14cUnknown2913B0` (120 bytes), 99.7%. The operands of the second array's address are added in the other order
- `ui/hudoverlay`, `func_001B7188__11cHUDOverlay` (2008 bytes), 99.6%. Register order in the first loop's address, the order of the two loads of the 0x144 test, and one score copy
- `render/bxps2tex`, `func_001D32B8__16cPS2DrawStateMani` (608 bytes), 99.6%. Two loads of the current state come out the other way round
- `_Unknown/tu_00141778`, `func_001435F0__14cWipeOutMotionfP14tIntersectInfo` (2720 bytes), 99.5%. 4 bytes shorter; only where the friction argument of the last impact is loaded differs.
- `util/menu`, `render__14cColorMenuItemG5tRect` (1072 bytes), 99.5%. The two registers that walk from the item to its font (Menu, MenuSys) are swapped at the second
- `_Unknown/tu_0019F6B0`, `func_0019FF30__14cUnknown337FE8ffffRC5tARGBT5` (320 bytes), 99.5%. The two alphas are in each other's registers. With setVertex() it is further off (61%).
- `ui/hudoverlay`, `__11cHUDOverlay` (10152 bytes), 99.3%. Retail loads the track before it stores Unknown0FC (and keeps the NumPlayers load out of the delay slot)
- `ui/hudoverlay`, `func_001B9A78__11cHUDOverlay` (1176 bytes), 99.2%. Retail forms D_0028ACF8's address again where ours keeps it.
- `main/loadmodules`, `func_00216B18__14cUnknown216900` (824 bytes), 99.2%. The fade's colour pick has its three registers permuted (retail reads Unknown44 into $v0 first and has
- `ui/overlayman`, `func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff` (520 bytes), 99.2%. 4 bytes shorter
- `sound/musicsys`, `MUSIC_LoadLoopBank__9cMusicSys` (208 bytes), 99.2%. No note.
- `sound/bxaudio`, `func_00202518__8cBXAudioP13tAudioEmitter` (1552 bytes), 99.1%. The pointer to the named bank's flag and its name are built in another order
- `sound/bxaudio`, `func_00203310__FP15tAudioUnknown50P8cBoarderPiT2` (1424 bytes), 99.0%. No note.
- `bx/appman`, `func_001855B0__14cUnknown184250PCUsT1T1` (704 bytes), 98.9%. 4 bytes shorter
- `_Unknown/tu_001720C0`, `func_00173278__11cFE3DWidgetP5cFontiif` (584 bytes), 98.4%. The same code but for the order of a few stores.
- `object/railmannode`, `update__13cUVScrollNode` (848 bytes), 98.7%. Ours reads the flag at 0x48 once more after the turn-round, and two branches are not the likely form.
- `sound/sndplayopts`, `__12cSndPlayOptsii` (520 bytes), 98.7%. The same instructions with $v0 and $v1 exchanged from the first read of mInst on (and the vtable's
- `_Unknown/tu_0015AA48`, `func_0015D600__9cBxCameraPCcT1fffiii` (440 bytes), 97.3%. An instruction of the D0C0 call's set-up is still in another place.
- `ui/replayoverlay`, `func_001E4340` (440 bytes), 98.7%. One instruction longer
- `_Unknown/tu_001388D0`, `update__12cBumpControlRC11tControlCmd` (368 bytes), 98.7%. The two registers of the clip table index are the other way round.
- `object/railmannode`, `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` (344 bytes), 98.7%. Only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
- `_Unknown/tu_001720C0`, `func_001746E0__10cFE3DPopupi` (480 bytes), 98.6%. The same code but for a few branch delay slots.
- `util/menu`, `drawBox__FG5tRectG4tRGBi` (824 bytes), 98.5%. One instruction sits two places early (the address of the light colour, addiu a1,sp,0x10, before the last
- `sound/speechsys`, `LoadConfig__15cSpeechInstanceiPCc` (672 bytes), 98.5%. The count of event files is incremented through $v0 where retail uses $v1 (three instructions).
- `_Unknown/tu_001624B8`, `func_00162938__7CamPathRC8tCamShotT1T1T1f` (920 bytes), 98.4%. In the copy of the returned shot, the last word of Unknown24 is stored one word earlier in retail's
- `ui/overlayman`, `func_001AC838__17cPauseMenuOverlayP10tPauseMenu` (336 bytes), 98.4%. The float registers of the two maxima are swapped.
- `_Unknown/tu_0013AA78`, `loseFocus__12cSpinControli` (944 bytes), 98.3%. The two quaternion temporaries are placed and copied in another order.
- `_Unknown/tu_00132D30`, `func_00132F70__14cBroadPhaseBox` (688 bytes), 98.2%. Retail keeps the branch of the box-in-pair assert at the top of the sort loop; ours loses it (676 of
- `_Unknown/tu_00177900`, `func_00178458__22cFE3DTrackSelectScreen` (656 bytes), 98.2%. The same calls and stores; retail counts its loops down.
- `render/bxps2tex`, `func_001D25F8__10cPS2TexManiiRPUl` (920 bytes), 98.1%. The order of the last mipmap register writes
- `_Unknown/tu_001624B8`, `func_00162CD0__7CamPathP10tCamTargetPi` (1584 bytes), 98.0%. Register and stack differences.
- `render/ps2bezierman`, `DrawPatches__13cPS2BezierMan` (1408 bytes), 98.0%. The texture ids are compared in another register before being passed, and the list countdown uses another
- `ui/replayoverlay`, `__21cReplayControlOverlay` (232 bytes), 97.9%. The zero stores after the text's width are in another order
- `_Unknown/tu_001720C0`, `func_0016DC60__17cFE3DOptionScreen` (1104 bytes), 97.6%. Retail tests the popup's answer with a range check first; some store scheduling.
- `_Unknown/tu_00135AC0`, `setW__10cRigidBodyRC8t4Vector` (584 bytes), 97.6%. The registers of the matrix inverse's cofactors differ, and two of their scalings are in another order.
- `_Unknown/tu_00141778`, `func_00142BE8__14cWipeOutMotion` (832 bytes), 97.5%. Same size; the inversion's loads and multiplications are ordered differently.
- `render/ps2graphicsman`, `func_001C59C0__14cUnknown2913B0ffffffffff` (328 bytes), 97.5%. The order of a few instructions.
- `ui/overlayman`, `func_001B7188__19cRaceResultsOverlay` (920 bytes), 97.2%. The same calls and stores; registers.
- `object/railmannode`, `func_00128E08__13cUVScrollNodePii` (456 bytes), 97.1%. The loop's copy of the mesh count is in another register ($t0 in retail).
- `ui/overlayman`, `func_001B7188__17cPauseMenuOverlay` (608 bytes), 97.0%. 4 bytes shorter
