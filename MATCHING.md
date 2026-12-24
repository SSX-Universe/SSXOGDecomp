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
| Split into source files | 639, in 12 units |
| With C++ | 621 |
| Matching | 583 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/railmannode` | 190 | 170 | 139 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |
| `path/basepath` | 22 | 22 | 22 |
| `_Unknown/tu_001DC530` | 26 | 26 | 25 |
| `sound/fileparser` | 19 | 19 | 19 |
| `intersect/riderspheretree` | 20 | 20 | 20 |
| `util/huffread` | 6 | 6 | 5 |
| `util/huffwrite` | 13 | 13 | 13 |
| `bx/asyncbigfile` | 41 | 41 | 39 |
| `intersect/aifwddiff` | 12 | 12 | 12 |

## Not matching yet

| Unit | Function | Status |
|---|---|---|
| `object/counternode` | `_GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord` | 98.3% |
| `object/railmannode` | `updateMOI__11cRollerNode` | 40.6% |
| `object/railmannode` | `func_00125438__11cRollerNode` | 45.8% |
| `object/railmannode` | `update__11cRollerNode` | 89.5% |
| `object/railmannode` | `func_00125B30__11cRollerNode` | 89.6% |
| `object/railmannode` | `func_00126378__11cRollerNodeP11cRollerNode` | 50.5% |
| `object/railmannode` | `func_00186DC8__11cRollerNode` | 93.1% |
| `object/railmannode` | `update__11cZBoostNode` | 96.4% |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 88.9% |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 44.9% |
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
| `_Unknown/tu_001DC530` | `calcBoundBox__16tParticleEmitterR9tBoundBox` | 99.9% |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 100.0% |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 83.3% |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 96.8% |
