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
| With C++ | 609 |
| Matching | 524 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/railmannode` | 190 | 158 | 68 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |
| `util/huffread` | 6 | 6 | 5 |
| `util/huffwrite` | 13 | 13 | 13 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/railmannode` | 190 | 158 | 70 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `util/menu` | 187 | 189 | 187 |
| `path/basepath` | 22 | 22 | 22 |
| `sound/fileparser` | 19 | 19 | 19 |
| `util/huffread` | 6 | 6 | 5 |
| `util/huffwrite` | 13 | 13 | 13 |
| `intersect/aifwddiff` | 12 | 12 | 12 |

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `object/counternode` | 42 | 42 | 41 |
| `object/railmannode` | 190 | 158 | 80 |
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
| `object/railmannode` | `func_00125438__11cRollerNode` | 46.4% |
| `object/railmannode` | `update__11cRollerNode` | 89.5% |
| `object/railmannode` | `func_00125B30__11cRollerNode` | 89.6% |
| `object/railmannode` | `func_00126378__11cRollerNodeP11cRollerNode` | 50.5% |
| `object/railmannode` | `func_00186DC8__11cRollerNode` | 93.1% |
| `object/railmannode` | `__9cRailNodeiP15tInstanceRecordP13tMakeRailData` | 40.4% |
| `object/railmannode` | `__9cRailNodeiP14cBxReplayFrame` | 60.9% |
| `object/railmannode` | `_$_9cRailNode` | 33.7% |
| `object/railmannode` | `func_00127188__9cRailNode` | 43.3% |
| `object/railmannode` | `func_001271B8__9cRailNode` | 31.7% |
| `object/railmannode` | `__10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData` | 75.5% |
| `object/railmannode` | `update__10cBoostNode` | 83.5% |
| `object/railmannode` | `applyBoost__10cBoostNodeP8cBoarder` | 99.9% |
| `object/railmannode` | `__13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData` | 98.6% |
| `object/railmannode` | `update__13cLapBoostNode` | 45.8% |
| `object/railmannode` | `expire__13cLapBoostNodeb` | 90.0% |
| `object/railmannode` | `__16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData` | 96.9% |
| `object/railmannode` | `applyBoost__16cRandomBoostNodeP8cBoarder` | 99.9% |
| `object/railmannode` | `boostEnd__16cRandomBoostNode` | 95.3% |
| `object/railmannode` | `__11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData` | 96.3% |
| `object/railmannode` | `update__11cZBoostNode` | 89.8% |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 76.4% |
| `object/railmannode` | `__13cUVScrollNodeiP14cBxReplayFrame` | 92.8% |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 0.0% |
| `object/railmannode` | `update__13cUVScrollNode` | 73.4% |
| `object/railmannode` | `func_00186DC8__13cUVScrollNode` | 23.5% |
| `object/railmannode` | `signal__13cUVScrollNodeif` | 99.9% |
| `object/railmannode` | `writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame` | 96.0% |
| `object/railmannode` | `__8cTexFlip` | 87.2% |
| `object/railmannode` | `func_00129170__8cTexFlipP15tInstanceRecordi` | 8.0% |
| `object/railmannode` | `func_00129308__8cTexFlipi` | 0.0% |
| `object/railmannode` | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 81.6% |
| `object/railmannode` | `__12cTexFlipNodeiP14cBxReplayFrame` | 96.8% |
| `object/railmannode` | `update__12cTexFlipNode` | 44.0% |
| `object/railmannode` | `func_00186DC8__12cTexFlipNode` | 0.0% |
| `object/railmannode` | `signal__12cTexFlipNodeif` | 39.2% |
| `object/railmannode` | `writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame` | 95.4% |
| `object/railmannode` | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo` | 45.5% |
| `object/railmannode` | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf` | 81.6% |
| `object/railmannode` | `_$_10cFenceNode` | 77.2% |
| `object/railmannode` | `__10cFenceNodeiP14cBxReplayFrame` | 74.9% |
| `object/railmannode` | `update__10cFenceNode` | 6.2% |
| `object/railmannode` | `updateGrid__10cFenceNode` | 0.0% |
| `object/railmannode` | `setupFence__10cFenceNode` | 0.0% |
| `object/railmannode` | `func_00122C68__10cFenceNodeP12tScriptRiderPC11tScriptPoseT2` | 99.6% |
| `object/railmannode` | `func_00186DC8__10cFenceNode` | 4.7% |
| `object/railmannode` | `__9cFlagNodeiP15tInstanceRecordP13tMakeFlagData` | 28.2% |
| `object/railmannode` | `__9cFlagNodeiP14cBxReplayFrame` | 83.3% |
| `object/railmannode` | `_$_9cFlagNode` | 77.2% |
| `object/railmannode` | `update__9cFlagNode` | 37.8% |
| `object/railmannode` | `writeToReplayFrame__9cFlagNodeP14cBxReplayFrame` | 96.1% |
| `object/railmannode` | `__12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC12tCollideInfo` | 94.6% |
| `object/railmannode` | `update__12cCrackedNode` | 88.7% |
| `object/railmannode` | `func_00122C68__12cCrackedNodeP12tScriptRiderPC11tScriptPoseT2` | 80.0% |
| `object/railmannode` | `__13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData` | 46.3% |
| `object/railmannode` | `__13cCrowdBoxNodeiP14cBxReplayFrame` | 24.5% |
| `object/railmannode` | `update__13cCrowdBoxNode` | 0.0% |
| `object/railmannode` | `func_00186DC8__13cCrowdBoxNode` | 29.0% |
| `object/railmannode` | `writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame` | 24.9% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` | 76.3% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP14cBxReplayFrame` | 76.3% |
| `object/railmannode` | `update__20cUVScrollTexFlipNode` | 0.0% |
| `object/railmannode` | `func_00186DC8__20cUVScrollTexFlipNode` | 52.5% |
| `object/railmannode` | `signal__20cUVScrollTexFlipNodeif` | 91.1% |
| `object/railmannode` | `writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame` | 95.3% |
| `object/railmannode` | `__13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP15cControllerNode` | 0.0% |
| `object/railmannode` | `__13cMeshAnimNodeiP14cBxReplayFrame` | 80.4% |
| `object/railmannode` | `init__13cMeshAnimNode` | 65.6% |
| `object/railmannode` | `update__13cMeshAnimNode` | 66.0% |
| `object/railmannode` | `loseFocus__13cMeshAnimNode` | 0.0% |
| `object/railmannode` | `func_00186DC8__13cMeshAnimNode` | 22.7% |
| `object/railmannode` | `__17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder` | 89.2% |
| `object/railmannode` | `update__17cTrickTriggerNode` | 90.5% |
| `object/railmannode` | `_GLOBAL_$I$_$_11cRollerNode` | 99.7% |
| `object/railmannode` | `_$_13cMeshAnimNode` | 0.0% |
| `object/railmannode` | `_$_20cUVScrollTexFlipNode` | 96.3% |
| `object/railmannode` | `_$_12cTexFlipNode` | 95.0% |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 98.5% |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 99.5% |
| `_Unknown/tu_001DC530` | `calcBoundBox__16tParticleEmitterR9tBoundBox` | 99.9% |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 100.0% |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 83.3% |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 96.8% |
