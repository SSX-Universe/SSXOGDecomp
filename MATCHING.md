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
| Split into source files | 919, in 28 units |
| With C++ | 893 |
| Matching | 813 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/scriptnode` | 13 | 10 | 8 |
| `object/railmannode` | 190 | 170 | 139 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |
| `path/basepath` | 22 | 22 | 22 |
| `path/pathsys` | 11 | 11 | 10 |
| `_Unknown/tu_0019CC48` | 48 | 45 | 33 |
| `_Unknown/tu_0019F6B0` | 12 | 12 | 5 |
| `_Unknown/tu_001A03B0` | 5 | 5 | 5 |
| `render/font` | 31 | 31 | 17 |
| `_Unknown/tu_001CF490` | 9 | 9 | 9 |
| `_Unknown/tu_001DC530` | 26 | 26 | 25 |
| `sound/fileparser` | 19 | 19 | 19 |
| `sound/monitor` | 23 | 23 | 22 |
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
| `bx/asyncbigfile` | 41 | 41 | 39 |
| `intersect/aifwddiff` | 12 | 12 | 12 |

## Not matching yet

| Unit | Function | Status |
|---|---|---|
| `object/counternode` | `_GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord` | 98.3% |
| `object/scriptnode` | `func_00122F48__11cScriptNode` | 99.3% |
| `object/scriptnode` | `_GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5` | 98.3% |
| `object/railmannode` | `updateMOI__11cRollerNode` | 40.6% |
| `object/railmannode` | `func_00125438__11cRollerNode` | 45.8% |
| `object/railmannode` | `update__11cRollerNode` | 89.5% |
| `object/railmannode` | `func_00125B30__11cRollerNode` | 89.6% |
| `object/railmannode` | `func_00126378__11cRollerNodeP11cRollerNode` | 50.5% |
| `object/railmannode` | `func_00186DC8__11cRollerNode` | 93.1% |
| `object/railmannode` | `update__11cZBoostNode` | 96.4% |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 88.9% |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 45.4% |
| `object/railmannode` | `update__13cUVScrollNode` | 98.0% |
| `object/railmannode` | `func_00186DC8__13cUVScrollNode` | 75.6% |
| `object/railmannode` | `func_00128E08__13cUVScrollNodePii` | 97.0% |
| `object/railmannode` | `func_00129170__8cTexFlipP15tInstanceRecordi` | 78.2% |
| `object/railmannode` | `func_00129308__8cTexFlipPiT1` | 90.8% |
| `object/railmannode` | `func_00129498__8cTexFlipPi` | 98.7% |
| `object/railmannode` | `func_00129548__8cTexFlip` | 64.4% |
| `object/railmannode` | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 99.9% |
| `object/railmannode` | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo` | 95.0% |
| `object/railmannode` | `__9cFlagNodeiP15tInstanceRecordP13tMakeFlagData` | 35.4% |
| `object/railmannode` | `__13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData` | 46.3% |
| `object/railmannode` | `__13cCrowdBoxNodeiP14cBxReplayFrame` | 24.5% |
| `object/railmannode` | `update__13cCrowdBoxNode` | 0.0% |
| `object/railmannode` | `func_00186DC8__13cCrowdBoxNode` | 29.0% |
| `object/railmannode` | `writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame` | 24.9% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` | 98.7% |
| `object/railmannode` | `__13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP15cControllerNode` | 0.0% |
| `object/railmannode` | `__13cMeshAnimNodeiP14cBxReplayFrame` | 80.4% |
| `object/railmannode` | `init__13cMeshAnimNode` | 65.6% |
| `object/railmannode` | `update__13cMeshAnimNode` | 66.0% |
| `object/railmannode` | `func_00186DC8__13cMeshAnimNode` | 22.7% |
| `object/railmannode` | `func_0012F0D8__15cBroadPhasePairP14cBroadPhaseBox` | 98.1% |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 98.5% |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 99.5% |
| `path/pathsys` | `loadPaths__8cPathSysPCc` | 94.6% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 92.9% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiP14cBxReplayFrame` | 95.3% |
| `_Unknown/tu_0019CC48` | `func_0019D570__15cAnimObjectNode` | 94.0% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__15cAnimObjectNode` | 60.0% |
| `_Unknown/tu_0019CC48` | `func_0019D688__15cAnimObjectNodePC8t4Matrixi` | 29.6% |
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
| `sound/monitor` | `__8cMonitor14eSOUNDDEF_MODE` | 96.1% |
| `util/bxps2memcard` | `StartGetInfo__11cPS2MemCardi` | 92.5% |
| `util/bxps2memcard` | `GetStatus__11cPS2MemCardiPUs` | 95.5% |
| `util/bxps2memcard` | `GetTitleString__11cPS2MemCardiPUs` | 82.0% |
| `util/bxps2memcard` | `asciiToShiftJIS__FUc` | 94.8% |
| `util/bxps2memcard` | `shiftJISToAscii__Fi` | 88.1% |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 100.0% |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 83.3% |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 96.8% |
