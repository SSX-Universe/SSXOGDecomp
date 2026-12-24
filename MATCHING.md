# Matching status

Written by hand on 2026-12-24 from `scripts/check_func.py --unit util/menu`. SSX 3's `scripts/matching_report.py`
(which writes this file and `docs/progress.svg` on every commit) hasn't been ported yet; see
[docs/manager_brief.md](docs/manager_brief.md).

| | |
|---|---|
| Target | `SLUS_200.95`, SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92` |
| Full link | byte-identical |
| Compiler | `ee-gcc 2.9-ee-991111`, `-O2 -fno-edge-lcm` ([evidence](docs/notes/compiler_versions.md)) |
| Functions | about 4,800 (the Ghidra server's count; splat labels 6,594 starts, which over-splits) |
| Split into source files | 187, in 1 unit (`util/menu`) |
| With C++ | 142 |
| Matching | 95 |

## util/menu

| Function | Status |
|---|---|
| `__9cMenuItemi` | MATCH |
| `_$_9cMenuItem` | MATCH |
| `input__9cMenuItem` | MATCH |
| `canHaveFocus__9cMenuItem` | MATCH |
| `gainFocus__9cMenuItem12tMIGainFocus` | MATCH |
| `loseFocus__9cMenuItem` | MATCH |
| `isActive__9cMenuItem` | MATCH |
| `activate__9cMenuItemi` | MATCH |
| `isLocked__9cMenuItem` | MATCH |
| `lock__9cMenuItemi` | MATCH |
| `getKey__9cMenuItem` | 99.9% |
| `func_0018DD80__9cMenuItemi` | 99.9% |
| `func_0018DDA0__9cMenuItemi` | 99.9% |
| `__5cMenu` | 89.9% |
| `_$_5cMenu` | MATCH |
| `checkFocus__5cMenu` | 73.1% |
| `nextFocus__5cMenu` | 71.3% |
| `prevFocus__5cMenu` | 72.7% |
| `addItem__5cMenuP9cMenuItemi` | 80.3% |
| `remItem__5cMenui` | 80.2% |
| `remAllItems__5cMenu` | 74.5% |
| `setFocus__5cMenui` | 91.5% |
| `getFocusItem__5cMenu` | 99.5% |
| `onGainFocus__5cMenuP8cMenuSys` | 82.3% |
| `onLoseFocus__5cMenu` | 88.6% |
| `__8cMenuSys` | MATCH |
| `_$_8cMenuSys` | MATCH |
| `init__8cMenuSys` | MATCH |
| `isActive__8cMenuSys` | MATCH |
| `activate__8cMenuSysi` | MATCH |
| `input__8cMenuSys` | 90.1% |
| `getKey__8cMenuSys` | MATCH |
| `func_0018E9A0__8cMenuSysi` | 61.1% |
| `func_0018E9E0__8cMenuSysi` | 62.7% |
| `setActivePad__8cMenuSysi` | MATCH |
| `func_0018EA20__8cMenuSys` | MATCH |
| `render__8cMenuSys` | 91.6% |
| `pushMenu__8cMenuSysP5cMenu` | 83.8% |
| `popMenu__8cMenuSys` | 89.9% |
| `__13cBoolMenuItemiPbPCcT3T3` | MATCH |
| `input__13cBoolMenuItem` | MATCH |
| `preRender__13cBoolMenuItem` | MATCH |
| `render__13cBoolMenuItemG5tRect` | MATCH |
| `__13cEnumMenuItem` | MATCH |
| `__13cEnumMenuItemi` | MATCH |
| `__13cEnumMenuItemiPiPCciPC11tCFMEnumTag` | MATCH |
| `setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag` | MATCH |
| `input__13cEnumMenuItem` | MATCH |
| `preRender__13cEnumMenuItem` | MATCH |
| `render__13cEnumMenuItemG5tRect` | MATCH |
| `__12cSubMenuItemP5cMenuPCc` | MATCH |
| `input__12cSubMenuItem` | 100.0% |
| `preRender__12cSubMenuItem` | MATCH |
| `render__12cSubMenuItemG5tRect` | MATCH |
| `__12cPopMenuItemPCc` | MATCH |
| `input__12cPopMenuItem` | 96.4% |
| `preRender__12cPopMenuItem` | MATCH |
| `render__12cPopMenuItemG5tRect` | MATCH |
| `__16cCommandMenuItem` | MATCH |
| `__16cCommandMenuItemi` | MATCH |
| `__16cCommandMenuItemiPCci` | MATCH |
| `init__16cCommandMenuItemPCci` | MATCH |
| `input__16cCommandMenuItem` | MATCH |
| `preRender__16cCommandMenuItem` | MATCH |
| `render__16cCommandMenuItemG5tRect` | MATCH |
| `__13cNullMenuItemPCc` | MATCH |
| `canHaveFocus__13cNullMenuItem` | MATCH |
| `preRender__13cNullMenuItem` | MATCH |
| `render__13cNullMenuItemG5tRect` | MATCH |
| `__14cSpaceMenuItemi` | MATCH |
| `canHaveFocus__14cSpaceMenuItem` | MATCH |
| `preRender__14cSpaceMenuItem` | MATCH |
| `__12cIntMenuItemi` | MATCH |
| `__12cIntMenuItemiPiiiPCc` | MATCH |
| `setMinMax__12cIntMenuItemii` | MATCH |
| `input__12cIntMenuItem` | MATCH |
| `preRender__12cIntMenuItem` | MATCH |
| `render__12cIntMenuItemG5tRect` | 96.4% |
| `__14cFloatMenuItemiPfffPCc` | MATCH |
| `input__14cFloatMenuItem` | MATCH |
| `preRender__14cFloatMenuItem` | MATCH |
| `render__14cFloatMenuItemG5tRect` | 99.6% |
| `__14cAngleMenuItemiPfffPCc` | MATCH |
| `input__14cAngleMenuItem` | MATCH |
| `preRender__14cAngleMenuItem` | MATCH |
| `render__14cAngleMenuItemG5tRect` | 99.6% |
| `__15cStringMenuItemi` | MATCH |
| `__15cStringMenuItemiPCcPci` | MATCH |
| `init__15cStringMenuItemPCcPci` | MATCH |
| `input__15cStringMenuItem` | 98.5% |
| `__14cColorMenuItemP4tRGBi` | MATCH |
| `input__14cColorMenuItem` | 74.4% |
| `onCommand__19cExpandMenuItemMenuP9cMenuItemi` | MATCH |
| `onChange__19cExpandMenuItemMenuP9cMenuItem` | MATCH |
| `__15cExpandMenuItem` | MATCH |
| `__15cExpandMenuItemiP9cMenuItem` | MATCH |
| `addItem__15cExpandMenuItemP9cMenuItemi` | MATCH |
| `remItem__15cExpandMenuItemi` | 24.4% |
| `remAllItems__15cExpandMenuItem` | MATCH |
| `setTitle__15cExpandMenuItemP9cMenuItem` | 99.9% |
| `input__15cExpandMenuItem` | 91.4% |
| `onCommand__15cExpandMenuItemP9cMenuItemi` | MATCH |
| `onChange__15cExpandMenuItemP9cMenuItem` | MATCH |
| `preRender__15cExpandMenuItem` | 96.1% |
| `render__15cExpandMenuItemG5tRect` | 99.9% |
| `gainFocus__15cExpandMenuItem12tMIGainFocus` | 100.0% |
| `loseFocus__15cExpandMenuItem` | MATCH |
| `__17cRGBTitleMenuItemPCcP4tRGB` | MATCH |
| `canHaveFocus__17cRGBTitleMenuItem` | MATCH |
| `__12cRGBMenuItemiPCcP4tRGB` | MATCH |
| `input__12cRGBMenuItem` | MATCH |
| `__10cErrorMenu` | MATCH |
| `__10cErrorMenuPCcT1` | MATCH |
| `preRender__5cMenu` | 0.0% |
| `postRender__5cMenu` | 0.0% |
| `drawBox__FG5tRectG4tRGBi` | 74.3% |
| `renderUpArrow__5cMenuRC5tRect` | 87.5% |
| `renderDownArrow__5cMenuRC5tRect` | 87.5% |
| `textPreRender__9cMenuItemPCcT1T1` | 74.7% |
| `textRender__9cMenuItemG5tRectPCcT2T2G4tRGBT5` | 50.7% |
| `textRender__9cMenuItemG5tRectPCcT2T2` | MATCH |
| `preRender__15cStringMenuItem` | 41.5% |
| `render__15cStringMenuItemG5tRect` | 76.3% |
| `preRender__14cColorMenuItem` | 48.5% |
| `render__14cColorMenuItemG5tRect` | 61.4% |
| `preRender__17cRGBTitleMenuItem` | 96.6% |
| `render__17cRGBTitleMenuItemG5tRect` | 61.6% |
| `_GLOBAL_$D$_$_9cMenuItem` | MATCH |
| `_GLOBAL_$I$_$_9cMenuItem` | 46.6% |
| `func_00193018__14cUnknown337FE8RC5tRect` | MATCH |
| `func_00193040__14cUnknown337FE8G4tRGBf` | MATCH |
| `_$_10cErrorMenu` | MATCH |
| `setCaption__12cRGBMenuItemPCc` | MATCH |
| `_$_12cRGBMenuItem` | MATCH |
| `setCaption__17cRGBTitleMenuItemPCc` | MATCH |
| `_$_17cRGBTitleMenuItem` | MATCH |
| `_$_15cExpandMenuItem` | MATCH |
| `_$_19cExpandMenuItemMenu` | MATCH |
| `_$_14cColorMenuItem` | MATCH |
| `_$_14cSpaceMenuItem` | MATCH |
| `_$_13cNullMenuItem` | MATCH |
| `_$_12cPopMenuItem` | MATCH |
