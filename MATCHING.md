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
| Split into source files | 1774, in 60 units |
| With C++ | 1584 |
| Matching | 1454 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/scriptnode` | 13 | 13 | 10 |
| `object/railmannode` | 194 | 192 | 178 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |
| `_Unknown/tu_00193428` | 7 | 4 | 3 |
| `replay/replay` | 179 | 133 | 89 |
| `_Unknown/tu_0019A7C0` | 7 | 7 | 5 |
| `_Unknown/tu_0019AA08` | 21 | 20 | 20 |
| `path/basepath` | 22 | 22 | 22 |
| `path/pathsys` | 11 | 11 | 10 |
| `_Unknown/tu_0019CC48` | 48 | 45 | 33 |
| `_Unknown/tu_0019F6B0` | 12 | 12 | 5 |
| `_Unknown/tu_001A03B0` | 5 | 5 | 5 |
| `render/font` | 31 | 31 | 17 |
| `_Unknown/tu_001CF490` | 9 | 9 | 9 |
| `_Unknown/tu_001DC530` | 26 | 26 | 25 |
| `sound/asyncsys` | 12 | 12 | 12 |
| `sound/bankmanager` | 22 | 22 | 22 |
| `sound/bankmonitor` | 44 | 44 | 44 |
| `_Unknown/tu_001F6108` | 1 | 1 | 0 |
| `sound/banksys` | 11 | 11 | 10 |
| `_Unknown/tu_001F7358` | 1 | 1 | 1 |
| `sound/bxaudio` | 151 | 30 | 29 |
| `sound/controller` | 7 | 7 | 7 |
| `sound/fileparser` | 19 | 19 | 19 |
| `sound/monitor` | 23 | 23 | 23 |
| `sound/musicsys` | 59 | 59 | 58 |
| `sound/sndplayopts` | 44 | 44 | 43 |
| `sound/soundsys` | 4 | 4 | 4 |
| `sound/speechsys` | 32 | 32 | 28 |
| `sound/streamsys` | 46 | 46 | 44 |
| `intersect/riderspheretree` | 20 | 20 | 20 |
| `_Unknown/tu_0020D720` | 4 | 4 | 4 |
| `intersect/bxtree` | 9 | 9 | 9 |
| `intersect/tree` | 28 | 28 | 28 |
| `intersect/treedef` | 4 | 4 | 4 |
| `bx/blockman` | 8 | 8 | 8 |
| `bx/bxutil` | 10 | 10 | 10 |
| `util/bxps2memcard` | 60 | 58 | 53 |
| `_Unknown/tu_00213400` | 5 | 5 | 5 |
| `util/huffread` | 6 | 6 | 5 |
| `util/huffwrite` | 13 | 13 | 13 |
| `render/dmautil` | 10 | 10 | 10 |
| `main/loadmodules` | 31 | 30 | 29 |
| `_Unknown/tu_00217948` | 11 | 11 | 11 |
| `_Unknown/tu_00218710` | 15 | 15 | 15 |
| `_Unknown/tu_00218FC0` | 2 | 2 | 2 |
| `bx/asyncbigfile` | 41 | 41 | 39 |
| `_Unknown/tu_0021A378` | 13 | 13 | 12 |
| `_Unknown/tu_0021AA98` | 2 | 1 | 1 |
| `_Unknown/tu_0021B5A8` | 9 | 9 | 8 |
| `intersect/worldboarder` | 14 | 14 | 14 |
| `intersect/aifwddiff` | 12 | 12 | 12 |
| `_Unknown/tu_0021E000` | 13 | 10 | 10 |
| `intersect/worldinttypes` | 3 | 3 | 2 |
| `intersect/worldline` | 11 | 11 | 9 |
| `_Unknown/tu_00221A08` | 45 | 37 | 34 |
| `intersect/worldsphere` | 12 | 11 | 11 |
| `intersect/worldsphtree` | 12 | 12 | 12 |

## Not matching yet

| Unit | Function | Status |
|---|---|---|
| `object/counternode` | `_GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord` | 98.3% |
| `object/scriptnode` | `func_00122F48__11cScriptNode` | 99.3% |
| `object/scriptnode` | `func_00123098__11cScriptNode` | 97.7% |
| `object/scriptnode` | `_GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5` | 98.3% |
| `object/railmannode` | `update__11cZBoostNode` | 96.4% |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 88.9% |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 77.2% |
| `object/railmannode` | `update__13cUVScrollNode` | 98.0% |
| `object/railmannode` | `func_00186DC8__13cUVScrollNode` | 75.7% |
| `object/railmannode` | `func_00128E08__13cUVScrollNodePii` | 97.1% |
| `object/railmannode` | `func_00129170__8cTexFlipP15tInstanceRecordi` | 85.0% |
| `object/railmannode` | `func_00129308__8cTexFlipPiT1` | 90.8% |
| `object/railmannode` | `func_00129548__8cTexFlip` | 64.5% |
| `object/railmannode` | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 99.9% |
| `object/railmannode` | `func_00186DC8__10cFenceNode` | 94.8% |
| `object/railmannode` | `func_00186DC8__9cFlagNode` | 96.0% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` | 98.7% |
| `object/railmannode` | `func_00186DC8__13cMeshAnimNode` | 83.6% |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 98.5% |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 99.5% |
| `_Unknown/tu_00193428` | `freeOneReplayFrame__7cReplay` | 93.8% |
| `replay/replay` | `func_00195188__7cReplay` | 68.8% |
| `replay/replay` | `func_001951A8__7cReplayUi` | 71.1% |
| `replay/replay` | `func_001951E0__7cReplayUi` | 68.8% |
| `replay/replay` | `func_00195200__7cReplay` | 71.1% |
| `replay/replay` | `func_00195238__7cReplayi` | 83.5% |
| `replay/replay` | `func_001952C8__7cReplay` | 68.9% |
| `replay/replay` | `func_001954C8__7cReplayiP12cReplayFrame` | 86.4% |
| `replay/replay` | `func_001955E0__7cReplay` | 84.4% |
| `replay/replay` | `endReplay__7cReplay` | 87.0% |
| `replay/replay` | `func_00195FF0__7cReplay` | 73.1% |
| `replay/replay` | `addCache__7cReplay` | 83.2% |
| `replay/replay` | `func_00196198__7cReplayP14cUnknown1956B0` | 78.4% |
| `replay/replay` | `func_00196500__7cReplay` | 84.0% |
| `replay/replay` | `func_001968C0__7cReplay` | 77.6% |
| `replay/replay` | `getControlCmd__12cReplayCacheR11tControlCmd` | 61.6% |
| `replay/replay` | `write__14cBxReplayFramePCci` | 97.7% |
| `replay/replay` | `func_00197610__14cBxReplayFramePCci` | 67.7% |
| `replay/replay` | `func_00197738__14cBxReplayFramei` | 2.6% |
| `replay/replay` | `read__14cBxReplayFramePci` | 95.1% |
| `replay/replay` | `func_001979E8__14cBxReplayFramei` | 87.9% |
| `replay/replay` | `func_00197A98__14cBxReplayFrame` | 89.6% |
| `replay/replay` | `func_00197B58__14cBxReplayFramePPcPCc` | 95.4% |
| `replay/replay` | `func_00197C30__FP14cBxReplayFrameT0` | 84.9% |
| `replay/replay` | `func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0` | 86.7% |
| `replay/replay` | `func_00198A28__7cReplayP8cBoarder` | 74.8% |
| `replay/replay` | `initSave__7cReplay` | 60.3% |
| `replay/replay` | `writeBuffered__7cReplay` | 83.5% |
| `replay/replay` | `getSaveData__7cReplayPPcRi` | 86.6% |
| `replay/replay` | `writeHeaderStart__7cReplay` | 90.0% |
| `replay/replay` | `func_001990C0__7cReplay` | 92.8% |
| `replay/replay` | `func_001990F8__7cReplay` | 67.5% |
| `replay/replay` | `func_00199298__7cReplay` | 82.1% |
| `replay/replay` | `writeInputStart__7cReplay` | 66.4% |
| `replay/replay` | `writeInput__7cReplay` | 33.7% |
| `replay/replay` | `func_001994D8__7cReplay` | 69.5% |
| `replay/replay` | `func_00199CA0__14cUnknown194D18i` | 71.1% |
| `replay/replay` | `func_0019A2A8__14cUnknown194D18Ui` | 90.7% |
| `replay/replay` | `func_0019A310__14cUnknown194D18i` | 71.4% |
| `replay/replay` | `func_0019A348__14cUnknown194D18` | 72.1% |
| `replay/replay` | `func_0019A3C0__14cUnknown195440` | 55.0% |
| `replay/replay` | `func_0019A3E0__14cUnknown195440` | 85.0% |
| `replay/replay` | `func_0019A400__14cUnknown195440` | 86.3% |
| `replay/replay` | `func_0019A428__14cUnknown195440` | 68.0% |
| `replay/replay` | `func_0019A6A8__14cUnknown1956B0` | 74.8% |
| `_Unknown/tu_0019A7C0` | `func_0019A8A8__FPUsPCUse` | 68.9% |
| `_Unknown/tu_0019A7C0` | `func_0019A8F0__FPUsPCce` | 85.7% |
| `path/pathsys` | `loadPaths__8cPathSysPCc` | 94.6% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 92.9% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiP14cBxReplayFrame` | 95.3% |
| `_Unknown/tu_0019CC48` | `func_0019D570__15cAnimObjectNode` | 94.0% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__15cAnimObjectNode` | 60.0% |
| `_Unknown/tu_0019CC48` | `func_0019D688__15cAnimObjectNodePC8t4Matrixi` | 29.7% |
| `_Unknown/tu_0019CC48` | `func_00122C30__15cAnimObjectNode` | 54.8% |
| `_Unknown/tu_0019CC48` | `signal__14cAnimComboNodeif` | 91.9% |
| `_Unknown/tu_0019CC48` | `func_0019D570__14cAnimComboNode` | 97.1% |
| `_Unknown/tu_0019CC48` | `__16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai` | 99.9% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__16cAnimTexFlipNode` | 72.4% |
| `_Unknown/tu_0019CC48` | `_GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 98.3% |
| `_Unknown/tu_0019CC48` | `func_0019F3B8__15cAnimObjectNode` | 92.6% |
| `_Unknown/tu_0019F6B0` | `func_0019F6D8__14cUnknown337FE8ffff` | 96.0% |
| `_Unknown/tu_0019F6B0` | `func_0019F868__14cUnknown337FE8ffffG5tARGBT5T5T5` | 92.4% |
| `_Unknown/tu_0019F6B0` | `func_0019FB08__14cUnknown337FE8ffffffff` | 95.7% |
| `_Unknown/tu_0019F6B0` | `func_0019FC90__14cUnknown337FE8ffffffff` | 95.4% |
| `_Unknown/tu_0019F6B0` | `func_0019FF30__14cUnknown337FE8ffffRC5tARGBT5` | 99.5% |
| `_Unknown/tu_0019F6B0` | `func_001A0070__14cUnknown337FE8ffff` | 74.9% |
| `_Unknown/tu_0019F6B0` | `func_001A0230__14cUnknown337FE8ffffff` | 95.2% |
| `render/font` | `text__5cFontiiPCce` | 26.8% |
| `render/font` | `text__5cFontiiPCUse` | 26.8% |
| `render/font` | `text__5cFontffPCce` | 71.6% |
| `render/font` | `text__5cFontffPCUse` | 71.6% |
| `render/font` | `textf__5cFontfffPCce` | 77.5% |
| `render/font` | `textf__5cFontfffPCUse` | 77.5% |
| `render/font` | `textf__5cFontfiiPCce` | 67.4% |
| `render/font` | `textf__5cFontfiiPCUse` | 67.4% |
| `render/font` | `func_001A1260__5cFontffPCce` | 95.5% |
| `render/font` | `func_001A1368__5cFontffPCUse` | 95.5% |
| `render/font` | `func_001A1470__5cFontfffPCce` | 93.9% |
| `render/font` | `func_001A1578__5cFontfffPCUse` | 93.9% |
| `render/font` | `text__5cFontffPCcf` | 84.9% |
| `render/font` | `text__5cFontffPCUsf` | 84.9% |
| `_Unknown/tu_001DC530` | `calcBoundBox__16tParticleEmitterR9tBoundBox` | 99.9% |
| `_Unknown/tu_001F6108` | `func_001F6108__FPce` | 71.4% |
| `sound/banksys` | `SFX_End__8cBankSys` | 95.1% |
| `sound/bxaudio` | `_GLOBAL_$I$SSXAUDIO_Init__Fv` | 98.3% |
| `sound/musicsys` | `MUSIC_LoadLoopBank__9cMusicSys` | 96.0% |
| `sound/sndplayopts` | `__12cSndPlayOptsii` | 98.7% |
| `sound/speechsys` | `func_00208850__FPce` | 71.4% |
| `sound/speechsys` | `func_00208888__FPce` | 76.7% |
| `sound/speechsys` | `LoadConfig__15cSpeechInstanceiPCc` | 98.5% |
| `sound/speechsys` | `func_00209090__15cSpeechInstanceP13tSpeechSample` | 98.8% |
| `sound/streamsys` | `func_002097F0__FPce` | 71.4% |
| `sound/streamsys` | `__10cStreamSysii` | 95.8% |
| `util/bxps2memcard` | `StartGetInfo__11cPS2MemCardi` | 92.5% |
| `util/bxps2memcard` | `GetStatus__11cPS2MemCardiPUs` | 95.5% |
| `util/bxps2memcard` | `GetTitleString__11cPS2MemCardiPUs` | 82.0% |
| `util/bxps2memcard` | `asciiToShiftJIS__FUc` | 94.8% |
| `util/bxps2memcard` | `shiftJISToAscii__Fi` | 88.1% |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 100.0% |
| `main/loadmodules` | `func_00216B18__14cUnknown216900` | 99.2% |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 83.3% |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 96.8% |
| `_Unknown/tu_0021A378` | `func_0021A398__9cMdrModelPCciT1` | 93.9% |
| `_Unknown/tu_0021B5A8` | `func_0021B718__14cUnknown346480P8t4Vector` | 53.5% |
| `intersect/worldinttypes` | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordR8t4VectorT2RfP8tIntHint` | 98.4% |
| `intersect/worldline` | `IsBoxInt__C10cWorldLineRC8t3VectorT1P8t4VectorT3Pf` | 98.2% |
| `intersect/worldline` | `IntersectSubPatch__C10cWorldLinePC12tPatchRecordffR8t4VectorT4Rf` | 98.1% |
| `_Unknown/tu_00221A08` | `func_00222E98__FP17cObjUnknown346488PC8t4Vectori` | 83.3% |
| `_Unknown/tu_00221A08` | `func_00223530__17cObjUnknown346488RC8t4VectorPiT2` | 96.4% |
| `_Unknown/tu_00221A08` | `func_002236E8__17cObjUnknown346488G11tInstanceId` | 91.7% |
