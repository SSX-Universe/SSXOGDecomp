# Matching status

Written on 2026-12-25 by `scripts/matching_report.py`, which judges every function with the rules of
`scripts/check_func.py --unit <unit>` and also writes [docs/progress.svg](docs/progress.svg). The pre-commit
hook runs it on main; by hand: `python3 scripts/matching_report.py`.

| | |
|---|---|
| Target | `SLUS_200.95`, SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92` |
| Full link | byte-identical |
| Compiler | `ee-gcc 2.9-ee-991111`, `-O2 -fno-edge-lcm` ([evidence](docs/notes/compiler_versions.md)) |
| Functions | about 4,800 (the Ghidra server's count; splat labels 6,595 starts, which over-splits) |
| Split into source files | 5769, in 287 units |
| With C++ | 5741 |
| Matching | 4777 |
| Code matching | 658,352 of 1,483,352 bytes of `.text` (44.38%); 1,325,264 bytes (89.34%) are split into source files |
| Data in C++ | 52,692 of 291,824 bytes of `.data`, `.rodata` and `.sdata` (18.06%), without the 16,000 that only Sony's code uses (`scripts/data_report.py` has the rules) |
| Named functions | 2,005 of 5,769 (34.75%): 1,846 original names, 159 created (`scripts/name_progress.py`) |
| Named variables | 109 of 841 (12.96%): 100 original names, 9 created (`scripts/name_progress.py`) |
| Named files | 162 of 287 (56.45%): 147 original names, 15 created (`scripts/name_progress.py`) |

25 of the matching functions are compiled under another name (a `// compiled as:` line in the source): their code is retail's.

A function is **MATCH** when its C++ compiles to retail's instructions, **NN.N%** when it has C++ under
`#ifdef SKIP_ASM` that still differs (objdiff's score), and a **stub** while it is only an `INCLUDE_ASM` line.
"With C++" counts the first two.

| Unit | Functions | With C++ | Matching |
|---|---|---|---|
| `ai/ai` | 78 | 78 | 65 |
| `_Unknown/tu_001037E0` | 6 | 6 | 5 |
| `ai/aiworld` | 17 | 17 | 15 |
| `_Unknown/tu_00104978` | 2 | 2 | 2 |
| `ai/boarder` | 153 | 153 | 138 |
| `_Unknown/tu_0010E1D8` | 8 | 8 | 8 |
| `_Unknown/tu_0010E6D8` | 16 | 16 | 11 |
| `_Unknown/tu_001110F0` | 14 | 14 | 8 |
| `_Unknown/tu_00111F98` | 16 | 16 | 12 |
| `ai/boarderrender` | 95 | 95 | 72 |
| `_Unknown/tu_0011EF20` | 7 | 7 | 2 |
| `ai/computer` | 41 | 41 | 35 |
| `object/counternode` | 42 | 42 | 42 |
| `object/scriptnode` | 13 | 13 | 13 |
| `object/railmannode` | 194 | 194 | 181 |
| `_Unknown/tu_0012F290` | 90 | 90 | 86 |
| `_Unknown/tu_00131BD0` | 29 | 29 | 29 |
| `_Unknown/tu_00132D30` | 11 | 11 | 10 |
| `_Unknown/tu_001335A8` | 27 | 27 | 26 |
| `_Unknown/tu_00135AC0` | 11 | 11 | 8 |
| `_Unknown/tu_001367F8` | 42 | 42 | 35 |
| `_Unknown/tu_001388D0` | 34 | 34 | 33 |
| `_Unknown/tu_0013A380` | 12 | 12 | 11 |
| `_Unknown/tu_0013AA78` | 16 | 16 | 13 |
| `_Unknown/tu_0013CCA8` | 3 | 3 | 3 |
| `_Unknown/tu_0013CFF8` | 17 | 17 | 17 |
| `_Unknown/tu_0013DB40` | 8 | 8 | 7 |
| `_Unknown/tu_0013E580` | 6 | 6 | 6 |
| `_Unknown/tu_0013E840` | 10 | 10 | 10 |
| `_Unknown/tu_0013F678` | 10 | 10 | 8 |
| `_Unknown/tu_00140A70` | 1 | 1 | 1 |
| `_Unknown/tu_00140AC8` | 6 | 6 | 5 |
| `_Unknown/tu_00141778` | 30 | 30 | 27 |
| `_Unknown/tu_00145CC8` | 149 | 149 | 131 |
| `_Unknown/tu_001493F0` | 136 | 136 | 115 |
| `main/gamedata` | 98 | 98 | 79 |
| `_Unknown/tu_00157290` | 14 | 14 | 11 |
| `_Unknown/tu_00159268` | 25 | 25 | 15 |
| `_Unknown/tu_0015AA48` | 54 | 51 | 33 |
| `camera/camcontrol` | 25 | 22 | 22 |
| `_Unknown/tu_00160180` | 2 | 2 | 2 |
| `_Unknown/tu_001601E0` | 9 | 9 | 9 |
| `_Unknown/tu_00160530` | 7 | 7 | 7 |
| `_Unknown/tu_00160688` | 12 | 12 | 12 |
| `_Unknown/tu_00160C10` | 5 | 5 | 5 |
| `_Unknown/tu_00160D40` | 1 | 1 | 1 |
| `_Unknown/tu_00160D98` | 5 | 2 | 2 |
| `_Unknown/tu_001624B8` | 12 | 12 | 10 |
| `_Unknown/tu_00163428` | 9 | 9 | 8 |
| `_Unknown/tu_00163E38` | 5 | 5 | 5 |
| `_Unknown/tu_00163F68` | 5 | 4 | 4 |
| `_Unknown/tu_00164BD0` | 23 | 23 | 22 |
| `_Unknown/tu_001650F8` | 26 | 26 | 23 |
| `_Unknown/tu_001659B8` | 1 | 1 | 1 |
| `_Unknown/tu_00165A10` | 67 | 67 | 53 |
| `_Unknown/tu_00168A48` | 135 | 135 | 125 |
| `_Unknown/tu_0016AD28` | 42 | 42 | 29 |
| `_Unknown/tu_0016C090` | 127 | 127 | 109 |
| `_Unknown/tu_00170B68` | 24 | 24 | 14 |
| `_Unknown/tu_001720C0` | 144 | 144 | 115 |
| `_Unknown/tu_00177900` | 93 | 93 | 61 |
| `_Unknown/tu_0017EA00` | 30 | 30 | 18 |
| `_Unknown/tu_00180DF0` | 5 | 5 | 5 |
| `input/input` | 33 | 33 | 33 |
| `_Unknown/tu_00182220` | 33 | 33 | 33 |
| `_Unknown/tu_00182A48` | 11 | 11 | 9 |
| `bx/appman` | 48 | 48 | 37 |
| `bx/bxobjnode` | 61 | 61 | 61 |
| `_Unknown/tu_00186EC8` | 45 | 45 | 38 |
| `_Unknown/tu_0018A278` | 14 | 14 | 10 |
| `_Unknown/tu_0018AC50` | 10 | 10 | 10 |
| `_Unknown/tu_0018AF30` | 4 | 4 | 4 |
| `_Unknown/tu_0018B010` | 16 | 16 | 10 |
| `_Unknown/tu_0018BFE0` | 28 | 28 | 26 |
| `util/menu` | 189 | 189 | 187 |
| `_Unknown/tu_00193428` | 7 | 7 | 4 |
| `replay/replay` | 179 | 179 | 142 |
| `_Unknown/tu_0019A7C0` | 7 | 7 | 5 |
| `_Unknown/tu_0019AA08` | 21 | 21 | 21 |
| `path/basepath` | 22 | 22 | 22 |
| `path/pathsys` | 11 | 11 | 10 |
| `_Unknown/tu_0019CA90` | 1 | 1 | 1 |
| `_Unknown/tu_0019CAE8` | 1 | 1 | 1 |
| `_Unknown/tu_0019CB40` | 1 | 1 | 1 |
| `_Unknown/tu_0019CB98` | 1 | 1 | 1 |
| `_Unknown/tu_0019CBF0` | 1 | 1 | 1 |
| `_Unknown/tu_0019CC48` | 48 | 45 | 35 |
| `_Unknown/tu_0019F6B0` | 12 | 12 | 5 |
| `_Unknown/tu_001A03B0` | 5 | 5 | 5 |
| `render/font` | 31 | 31 | 17 |
| `ui/overlayman` | 198 | 198 | 145 |
| `ui/hudoverlay` | 31 | 31 | 26 |
| `_Unknown/tu_001BD2D0` | 8 | 7 | 7 |
| `render/lightman` | 3 | 3 | 2 |
| `render/unknown295e90` | 15 | 13 | 9 |
| `_Unknown/tu_001BF300` | 40 | 38 | 33 |
| `_Unknown/tu_001C7E90` | 8 | 8 | 7 |
| `visualfx/snowfall` | 19 | 19 | 19 |
| `render/ps2graphicsman` | 87 | 83 | 54 |
| `_Unknown/tu_001CF490` | 9 | 9 | 9 |
| `render/bxps2tex` | 45 | 45 | 31 |
| `render/ps2bezierman` | 18 | 17 | 15 |
| `_Unknown/tu_001D7CE8` | 1 | 1 | 1 |
| `object/keyframeanim` | 7 | 7 | 5 |
| `main/memcard` | 107 | 107 | 103 |
| `_Unknown/tu_001DC530` | 26 | 26 | 25 |
| `_Unknown/tu_001E0468` | 9 | 9 | 7 |
| `render/particleman` | 19 | 19 | 15 |
| `ui/replayoverlay` | 65 | 65 | 51 |
| `_Unknown/tu_001E65C0` | 12 | 11 | 11 |
| `object/splinepathnode` | 15 | 14 | 10 |
| `_Unknown/tu_001E8018` | 5 | 3 | 2 |
| `_Unknown/tu_001E8970` | 23 | 23 | 19 |
| `_Unknown/tu_001E9D98` | 27 | 26 | 17 |
| `_Unknown/tu_001EAE80` | 7 | 7 | 7 |
| `_Unknown/tu_001EB0E0` | 17 | 17 | 10 |
| `_Unknown/tu_001EC068` | 89 | 89 | 74 |
| `sound/bxspeech` | 95 | 95 | 89 |
| `_Unknown/tu_001F2AB0` | 13 | 13 | 12 |
| `sound/asyncsys` | 12 | 12 | 12 |
| `sound/bankmanager` | 22 | 22 | 22 |
| `sound/bankmonitor` | 44 | 44 | 44 |
| `_Unknown/tu_001F6108` | 1 | 1 | 0 |
| `sound/banksys` | 11 | 11 | 10 |
| `_Unknown/tu_001F7358` | 1 | 1 | 1 |
| `sound/bxaudio` | 151 | 151 | 143 |
| `sound/controller` | 7 | 7 | 7 |
| `sound/fileparser` | 19 | 19 | 19 |
| `sound/monitor` | 23 | 23 | 23 |
| `sound/musicsys` | 59 | 59 | 58 |
| `sound/sndplayopts` | 44 | 44 | 43 |
| `sound/soundsys` | 4 | 4 | 4 |
| `_Unknown/tu_00208778` | 7 | 7 | 7 |
| `sound/speechsys` | 32 | 32 | 29 |
| `sound/streamsys` | 46 | 46 | 44 |
| `intersect/riderspheretree` | 20 | 20 | 20 |
| `_Unknown/tu_0020D720` | 4 | 4 | 4 |
| `intersect/bxtree` | 9 | 9 | 9 |
| `intersect/tree` | 28 | 28 | 28 |
| `intersect/treedef` | 4 | 4 | 4 |
| `bx/blockman` | 8 | 8 | 8 |
| `bx/bxutil` | 10 | 10 | 10 |
| `util/bxps2memcard` | 60 | 60 | 54 |
| `_Unknown/tu_00213400` | 5 | 5 | 5 |
| `util/huffread` | 6 | 6 | 5 |
| `util/huffwrite` | 13 | 13 | 13 |
| `render/dmautil` | 10 | 10 | 10 |
| `main/loadmodules` | 31 | 31 | 29 |
| `_Unknown/tu_00217948` | 11 | 11 | 11 |
| `_Unknown/tu_00218710` | 15 | 15 | 15 |
| `_Unknown/tu_00218FC0` | 2 | 2 | 2 |
| `bx/asyncbigfile` | 41 | 41 | 39 |
| `_Unknown/tu_0021A270` | 1 | 1 | 1 |
| `_Unknown/tu_0021A2C8` | 1 | 1 | 1 |
| `_Unknown/tu_0021A320` | 1 | 1 | 1 |
| `_Unknown/tu_0021A378` | 13 | 13 | 12 |
| `_Unknown/tu_0021AA98` | 2 | 2 | 1 |
| `_Unknown/tu_0021B428` | 6 | 6 | 4 |
| `_Unknown/tu_0021B5A8` | 9 | 9 | 8 |
| `intersect/worldboarder` | 14 | 14 | 14 |
| `_Unknown/tu_0021BE10` | 6 | 6 | 2 |
| `intersect/aifwddiff` | 12 | 12 | 12 |
| `_Unknown/tu_0021E000` | 13 | 13 | 10 |
| `intersect/worldinttypes` | 3 | 3 | 2 |
| `intersect/worldline` | 11 | 11 | 9 |
| `_Unknown/tu_00221A08` | 45 | 45 | 37 |
| `intersect/worldsphere` | 12 | 12 | 11 |
| `intersect/worldsphtree` | 12 | 12 | 12 |
| `snd/cmn/ssysinit` | 4 | 4 | 4 |
| `snd/cmn/ssysreal` | 4 | 4 | 4 |
| `snd/cmn/sserver` | 4 | 4 | 3 |
| `snd/cmn/sclnt100` | 2 | 2 | 2 |
| `snd/cmn/smemman` | 5 | 5 | 4 |
| `snd/cmn/sbadd` | 2 | 2 | 1 |
| `snd/cmn/sbremove` | 1 | 1 | 0 |
| `snd/cmn/sbvalid` | 1 | 1 | 1 |
| `snd/cmn/sbhdrsze` | 1 | 1 | 1 |
| `snd/cmn/sbhdrcpy` | 1 | 1 | 1 |
| `snd/cmn/sbnkuse` | 1 | 1 | 1 |
| `_Unknown/tu_00225B30` | 1 | 1 | 1 |
| `snd/cmn/sbplay` | 1 | 1 | 1 |
| `snd/cmn/sst` | 20 | 20 | 13 |
| `snd/cmn/sstovrhd` | 2 | 2 | 2 |
| `snd/cmn/sststat` | 1 | 1 | 1 |
| `snd/cmn/sstrstat` | 1 | 1 | 1 |
| `snd/cmn/ssthold` | 1 | 1 | 1 |
| `_Unknown/tu_00227600` | 2 | 2 | 2 |
| `snd/cmn/sstvol` | 1 | 1 | 1 |
| `snd/cmn/sstautov` | 1 | 1 | 1 |
| `snd/cmn/sst3dpos` | 1 | 1 | 1 |
| `snd/cmn/sstpmult` | 1 | 1 | 1 |
| `snd/cmn/sstsetgl` | 1 | 1 | 1 |
| `_Unknown/tu_00227878` | 15 | 15 | 10 |
| `snd/cmn/smasterv` | 1 | 1 | 1 |
| `snd/cmn/sautovol` | 1 | 1 | 1 |
| `_Unknown/tu_00228610` | 1 | 1 | 1 |
| `snd/cmn/svol` | 1 | 1 | 1 |
| `snd/cmn/spitch` | 2 | 2 | 2 |
| `snd/cmn/sstop` | 1 | 1 | 1 |
| `snd/cmn/sstopall` | 1 | 1 | 1 |
| `_Unknown/tu_00228A10` | 1 | 1 | 1 |
| `snd/cmn/s3dlow` | 1 | 1 | 0 |
| `snd/cmn/seffect` | 2 | 2 | 1 |
| `snd/cmn/splysdef` | 1 | 1 | 1 |
| `_Unknown/tu_00228D18` | 17 | 17 | 8 |
| `_Unknown/tu_0022AB00` | 6 | 6 | 3 |
| `_Unknown/tu_0022B020` | 21 | 21 | 2 |
| `snd/ps2/snddrv` | 19 | 19 | 8 |
| `_Unknown/tu_0022D7D0` | 2 | 2 | 0 |
| `snd/cmn/ssysserv` | 1 | 1 | 1 |
| `_Unknown/tu_0022DA10` | 3 | 3 | 2 |
| `snd/cmn/smath64` | 2 | 2 | 0 |
| `_Unknown/tu_0022DD50` | 1 | 1 | 0 |
| `snd/cmn/spktplay` | 18 | 18 | 10 |
| `snd/cmn/sfxlevel` | 1 | 1 | 0 |
| `snd/cmn/sattrdef` | 2 | 2 | 1 |
| `_Unknown/tu_0022EC28` | 2 | 2 | 1 |
| `snd/mix/smixer` | 17 | 17 | 7 |
| `snd/mix/smixptch` | 2 | 2 | 1 |
| `snd/mix/smixclip` | 1 | 1 | 1 |
| `snd/mix/smixhip` | 1 | 1 | 1 |
| `_Unknown/tu_0022FF78` | 3 | 3 | 2 |
| `snd/mix/sinit16` | 1 | 1 | 1 |
| `snd/mix/sinitxa` | 2 | 2 | 1 |
| `snd/mix/sinitut` | 1 | 1 | 1 |
| `snd/mix/supmutf` | 3 | 3 | 1 |
| `snd/mix/supmutlf` | 2 | 2 | 1 |
| `snd/mix/supf` | 3 | 3 | 2 |
| `snd/mix/suplf` | 2 | 2 | 2 |
| `snd/mix/suppf` | 2 | 2 | 0 |
| `_Unknown/tu_00230A30` | 10 | 10 | 1 |
| `_Unknown/tu_00231850` | 4 | 4 | 1 |
| `snd/extern/coda/ps2/lpcsynthesis` | 1 | 1 | 0 |
| `_Unknown/tu_00232A10` | 2 | 2 | 2 |
| `_Unknown/tu_00232A94` | 10 | 10 | 3 |
| `snd/mix/sfclip` | 3 | 3 | 1 |
| `_Unknown/tu_00233300` | 4 | 4 | 1 |
| `_Unknown/tu_00233918` | 1 | 1 | 0 |
| `_Unknown/tu_00233BE8` | 12 | 12 | 4 |
| `realcore/std/cmn/ustrcore` | 8 | 8 | 6 |
| `realcore/std/cmn/ustrspf` | 7 | 7 | 3 |
| `realcore/std/cmn/locale` | 5 | 5 | 4 |
| `realcore/system/ps2/inittmr` | 5 | 5 | 3 |
| `realcore/file/cmn/hlafile` | 21 | 21 | 7 |
| `realcore/file/cmn/hlsfile` | 13 | 13 | 12 |
| `realcore/file/cmn/nsync` | 25 | 25 | 17 |
| `realcore/file/ps2/filedev` | 9 | 9 | 5 |
| `realcore/file/ps2/filesys` | 35 | 35 | 20 |
| `realcore/file/cmn/locatbig` | 10 | 10 | 5 |
| `realcore/file/cmn/syncfile` | 12 | 12 | 9 |
| `mem/galloc` | 1 | 1 | 0 |
| `mem/memalloc` | 3 | 3 | 1 |
| `mem/memclass` | 10 | 10 | 5 |
| `mem/meminit` | 3 | 3 | 0 |
| `mem/memstd` | 6 | 6 | 6 |
| `mem/memvalid` | 3 | 3 | 0 |
| `realcore/system/cmn/blkfill` | 4 | 4 | 3 |
| `realcore/system/cmn/crc` | 1 | 1 | 0 |
| `realcore/system/cmn/getm` | 4 | 4 | 0 |
| `realcore/system/cmn/memcopy` | 1 | 1 | 0 |
| `realcore/system/cmn/memfill` | 1 | 1 | 0 |
| `realcore/system/cmn/memmove` | 1 | 1 | 1 |
| `realcore/system/cmn/radix` | 2 | 2 | 1 |
| `realcore/system/cmn/ssort` | 1 | 1 | 1 |
| `realcore/system/cmn/validadr` | 1 | 1 | 1 |
| `shape/cmn/locatshp` | 3 | 3 | 0 |
| `shape/cmn/shpsubs` | 2 | 2 | 0 |
| `realcore/file/cmn/stream` | 30 | 30 | 19 |
| `realcore/std/cmn/vsprintf` | 2 | 2 | 0 |
| `realcore/system/cmn/exit` | 3 | 3 | 3 |
| `realcore/system/cmn/nullfunc` | 1 | 1 | 1 |
| `realcore/system/cmn/systask` | 4 | 4 | 3 |
| `realcore/system/ps2/threads` | 23 | 23 | 18 |
| `realcore/system/ps2/addtimer` | 2 | 2 | 2 |
| `realcore/system/cmn/timer` | 7 | 7 | 7 |
| `realcore/codec/cmn/unbtree` | 2 | 2 | 1 |
| `realcore/codec/cmn/undxt` | 1 | 1 | 0 |
| `realcore/codec/cmn/unhuff` | 2 | 2 | 1 |
| `realcore/system/cmn/callback` | 1 | 1 | 1 |
| `lib/spch/spchevnt` | 26 | 26 | 21 |
| `lib/spch/spchpick` | 29 | 29 | 20 |
| `lib/spch/spchrule` | 5 | 5 | 5 |
| `lib/spch/spchinit` | 10 | 10 | 8 |
| `lib/spch/spchbank` | 9 | 9 | 4 |
| `lib/spch/spchrand` | 6 | 6 | 5 |
| `lib/spch/spchrslv` | 3 | 3 | 3 |
| `lib/spch/spchsamp` | 2 | 2 | 2 |

## Not matching yet

| Unit | Function | Status |
|---|---|---|
| `ai/ai` | `func_00100208__3cAI` | 90.8% |
| `ai/ai` | `func_001006F0__3cAIii` | 94.7% |
| `ai/ai` | `func_00100E90__3cAIi` | 94.7% |
| `ai/ai` | `func_001014F0__3cAIi` | 96.1% |
| `ai/ai` | `func_00101730__15cPreRaceHandlerR3cAI` | 44.7% |
| `ai/ai` | `OnUpdate__15cPreRaceHandlerR3cAI` | 89.0% |
| `ai/ai` | `func_00101D88__15cPreRaceHandlerR3cAI` | 96.6% |
| `ai/ai` | `func_00101EA8__15cPreRaceHandlerR3cAI` | 94.7% |
| `ai/ai` | `OnUpdate__12cRaceHandlerR3cAI` | 93.6% |
| `ai/ai` | `func_00102908__15cEndRaceHandlerR3cAI` | 88.8% |
| `ai/ai` | `OnGainState__15cEndRaceHandlerR3cAI` | 86.8% |
| `ai/ai` | `OnUpdate__15cEndRaceHandlerR3cAI` | 98.4% |
| `ai/ai` | `func_001032D0__7cPostAI` | 85.0% |
| `_Unknown/tu_001037E0` | `func_001037F0` | 91.6% |
| `ai/aiworld` | `update__8cAIWorld` | 75.9% |
| `ai/aiworld` | `func_00104418__8cAIWorldRC6t4vect` | 77.3% |
| `ai/boarder` | `__8cBoarder` | 98.6% |
| `ai/boarder` | `func_00105050__8cBoarderiP15tAIUnknownEntry` | 84.5% |
| `ai/boarder` | `func_001050F0__8cBoarder` | 90.2% |
| `ai/boarder` | `update__8cBoarder` | 99.0% |
| `ai/boarder` | `writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame` | 85.4% |
| `ai/boarder` | `readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame` | 84.7% |
| `ai/boarder` | `func_00107408__8cBoarderffi` | 97.6% |
| `ai/boarder` | `func_00107AF0__8cBoarderi` | 76.9% |
| `ai/boarder` | `func_00109448__8cBoarderRC8t4VectorT1iff` | 98.3% |
| `ai/boarder` | `func_00109D28__8cBoarder` | 81.4% |
| `ai/boarder` | `func_00109DA8__8cBoarder` | 95.7% |
| `ai/boarder` | `func_0010A1B8__8cBoarder` | 82.4% |
| `ai/boarder` | `func_0010A2C0__8cBoarderPfT1` | 90.3% |
| `ai/boarder` | `_GLOBAL_$I$D_002C5F00` | 64.1% |
| `ai/boarder` | `func_0010DAA8__FPvPC16tAIUnknownMotionP16tAIUnknownMotion` | 93.4% |
| `_Unknown/tu_0010E6D8` | `func_0010E6D8__8cBoarder` | 97.0% |
| `_Unknown/tu_0010E6D8` | `func_0010F4D8__8cBoarder` | 84.8% |
| `_Unknown/tu_0010E6D8` | `func_00110148__8cBoarder` | 95.3% |
| `_Unknown/tu_0010E6D8` | `func_00110940__8cBoarder` | 96.9% |
| `_Unknown/tu_0010E6D8` | `func_00110CB0__8cBoarderRC11tRiderFrameRC8t4Vectorf` | 97.8% |
| `_Unknown/tu_001110F0` | `func_001110F0__8cBoarderf` | 93.7% |
| `_Unknown/tu_001110F0` | `func_001111F0__8cBoarderf` | 86.3% |
| `_Unknown/tu_001110F0` | `func_00111360__8cBoarderf` | 97.1% |
| `_Unknown/tu_001110F0` | `func_00111500__8cBoarder` | 95.8% |
| `_Unknown/tu_001110F0` | `func_00111670__8cBoarderii` | 97.1% |
| `_Unknown/tu_001110F0` | `func_00111D30__8cBoarder` | 85.1% |
| `_Unknown/tu_00111F98` | `func_00112008__8cBoarderf` | 96.5% |
| `_Unknown/tu_00111F98` | `func_00113180__8cBoarder` | 72.6% |
| `_Unknown/tu_00111F98` | `func_00114270__8cBoarderR8t4Matrixf` | 66.4% |
| `_Unknown/tu_00111F98` | `func_00115308__8cBoarder` | 88.8% |
| `ai/boarderrender` | `func_00115AE0__21cAIUnknown3E0PartA320P8cBoarderRC8t4VectorT2T2` | 99.3% |
| `ai/boarderrender` | `func_00115FC8__21cAIUnknown3E0PartA320P8cBoarderf` | 97.1% |
| `ai/boarderrender` | `func_00116378__21cAIUnknown3E0PartA320P8cBoarder` | 96.1% |
| `ai/boarderrender` | `func_00116A28__21cAIUnknown3E0PartA320` | 92.9% |
| `ai/boarderrender` | `func_00117950__21cAIUnknown3E0Part99B0` | 94.3% |
| `ai/boarderrender` | `func_00117C40__18cAIUnknown3E0Part0P8cBoarder` | 96.7% |
| `ai/boarderrender` | `func_001180F0__18cAIUnknown3E0Part0` | 93.5% |
| `ai/boarderrender` | `func_001183C0__21cAIUnknown3E0PartB600P8cBoarder` | 95.1% |
| `ai/boarderrender` | `func_001189A8__21cAIUnknown3E0PartB600` | 95.3% |
| `ai/boarderrender` | `func_00118D08__21cAIUnknown3E0Part1C20P8cBoarder` | 89.0% |
| `ai/boarderrender` | `func_001196F0__21cAIUnknown3E0Part1C20RC20tBoarderRenderVectori` | 98.9% |
| `ai/boarderrender` | `func_001198D8__21cAIUnknown3E0Part1C20` | 98.8% |
| `ai/boarderrender` | `func_00119E38__21cAIUnknown3E0Part4B60P8cBoarder` | 90.2% |
| `ai/boarderrender` | `func_0011B050__21cAIUnknown3E0Part8020` | 87.6% |
| `ai/boarderrender` | `func_0011B0F0__21cAIUnknown3E0Part8020P15cBoarderHandlerRC8t4Vector` | 83.9% |
| `ai/boarderrender` | `func_0011B180__21cAIUnknown3E0Part8020P8cBoarder` | 98.6% |
| `ai/boarderrender` | `func_0011C6F0__13cAIUnknown3E4` | 91.0% |
| `ai/boarderrender` | `__14cBoarderRenderi` | 96.8% |
| `ai/boarderrender` | `update__14cBoarderRender` | 79.0% |
| `ai/boarderrender` | `func_0011DC08__14cBoarderRender` | 86.4% |
| `ai/boarderrender` | `func_0011DE20__14cBoarderRender` | 96.9% |
| `ai/boarderrender` | `func_0011DF68__15cBoarderHandler` | 87.6% |
| `ai/boarderrender` | `func_0011E8A8__14cBoarderRenderP20tBoarderRenderMatrix` | 62.8% |
| `_Unknown/tu_0011EF20` | `calcTilt__9cComputerRC6t4vect` | 99.7% |
| `_Unknown/tu_0011EF20` | `calcTurn__9cComputerRC6t4vect` | 95.8% |
| `_Unknown/tu_0011EF20` | `func_0011F270__9cComputerP14tComputerInput` | 93.1% |
| `_Unknown/tu_0011EF20` | `func_0011F620__9cComputerP14tComputerInput` | 98.2% |
| `_Unknown/tu_0011EF20` | `func_0011F940__9cComputerP14tComputerInput` | 96.8% |
| `ai/computer` | `__9cComputerii` | 88.6% |
| `ai/computer` | `func_001207B8__9cComputerP14tComputerInput` | 79.7% |
| `ai/computer` | `func_001209F8__9cComputerP14tComputerInput` | 58.5% |
| `ai/computer` | `func_00120F18__9cComputerPi` | 80.0% |
| `ai/computer` | `func_00121C00__9cComputer` | 95.0% |
| `ai/computer` | `_$_9cComputer` | 83.5% |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 88.9% |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 77.2% |
| `object/railmannode` | `update__13cUVScrollNode` | 98.7% |
| `object/railmannode` | `func_00186DC8__13cUVScrollNode` | 75.7% |
| `object/railmannode` | `func_00128E08__13cUVScrollNodePii` | 97.1% |
| `object/railmannode` | `func_00129170__8cTexFlipP15tInstanceRecordi` | 85.0% |
| `object/railmannode` | `func_00129308__8cTexFlipPiT1` | 90.8% |
| `object/railmannode` | `func_00129548__8cTexFlip` | 64.5% |
| `object/railmannode` | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 99.9% |
| `object/railmannode` | `func_00186DC8__10cFenceNode` | 94.8% |
| `object/railmannode` | `func_00186DC8__9cFlagNode` | 96.0% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` | 98.7% |
| `object/railmannode` | `func_00186DC8__13cMeshAnimNode` | 86.0% |
| `_Unknown/tu_0012F290` | `func_0012F748__13cLessonScript` | 98.7% |
| `_Unknown/tu_0012F290` | `func_00186DC8__10cLessonMan` | 79.3% |
| `_Unknown/tu_0012F290` | `func_00130DB8__10cLessonMan` | 98.1% |
| `_Unknown/tu_0012F290` | `func_00131848` | 95.3% |
| `_Unknown/tu_00132D30` | `func_00132F70__14cBroadPhaseBox` | 98.2% |
| `_Unknown/tu_001335A8` | `func_00133930__7cPlayerP14tComputerInput` | 99.9% |
| `_Unknown/tu_00135AC0` | `setW__10cRigidBodyRC8t4Vector` | 97.6% |
| `_Unknown/tu_00135AC0` | `stepMotion__10cRigidBodyfRC8t4VectorT2` | 95.7% |
| `_Unknown/tu_00135AC0` | `rigidImpact__10cRigidBodyffRC8t4VectorT3` | 66.8% |
| `_Unknown/tu_001367F8` | `func_001367F8` | 61.7% |
| `_Unknown/tu_001367F8` | `func_00136A48__14cAIUnknown5820` | 97.9% |
| `_Unknown/tu_001367F8` | `func_00137DD8__14cAIUnknown5820PC10tTrickName` | 93.2% |
| `_Unknown/tu_001367F8` | `func_00137EA0__14cAIUnknown5820iif` | 74.2% |
| `_Unknown/tu_001367F8` | `func_00137FD0__14cAIUnknown5820P10tTrickNameiii` | 95.4% |
| `_Unknown/tu_001367F8` | `func_00138540` | 75.7% |
| `_Unknown/tu_001367F8` | `func_00138820__14cAIUnknown5820` | 50.5% |
| `_Unknown/tu_001388D0` | `update__12cBumpControlRC11tControlCmd` | 98.7% |
| `_Unknown/tu_0013A380` | `update__18cSitAndWaitControlRC11tControlCmd` | 92.8% |
| `_Unknown/tu_0013AA78` | `update__12cSpinControlRC11tControlCmd` | 99.4% |
| `_Unknown/tu_0013AA78` | `loseFocus__12cSpinControli` | 98.3% |
| `_Unknown/tu_0013AA78` | `update__18cUnknown7E0ControlRC11tControlCmd` | 95.5% |
| `_Unknown/tu_0013DB40` | `gainFocus__17cRailSlideControli` | 85.6% |
| `_Unknown/tu_0013F678` | `getBoostForce__13cGroundMotionPC12tAIUnknown24` | 86.8% |
| `_Unknown/tu_0013F678` | `resolve__13cGroundMotion` | 99.8% |
| `_Unknown/tu_00140AC8` | `resolve__16cRailSlideMotion` | 99.2% |
| `_Unknown/tu_00141778` | `func_00142BE8__14cWipeOutMotion` | 97.5% |
| `_Unknown/tu_00141778` | `func_001435F0__14cWipeOutMotionfP14tIntersectInfo` | 99.5% |
| `_Unknown/tu_00141778` | `resolve__21cWipeOutRecoverMotion` | 98.1% |
| `_Unknown/tu_00145CC8` | `func_00146398__12cUnknownPool` | 99.5% |
| `_Unknown/tu_00145CC8` | `func_00146718__17tUnknownAnimEntryiP14cUnknown147658` | 93.6% |
| `_Unknown/tu_00145CC8` | `__14cUnknown146910` | 94.2% |
| `_Unknown/tu_00145CC8` | `func_001469B8__14cUnknown146910ii` | 94.7% |
| `_Unknown/tu_00145CC8` | `func_00146D10__14cUnknown146910` | 88.4% |
| `_Unknown/tu_00145CC8` | `func_00146DF0__14cUnknown146910` | 87.9% |
| `_Unknown/tu_00145CC8` | `func_00146EC8__14cUnknown146910` | 87.0% |
| `_Unknown/tu_00145CC8` | `func_00146FB0__14cUnknown146910` | 83.6% |
| `_Unknown/tu_00145CC8` | `func_00147138__FPvi` | 71.3% |
| `_Unknown/tu_00145CC8` | `func_00147440` | 89.7% |
| `_Unknown/tu_00145CC8` | `func_00147670` | 57.2% |
| `_Unknown/tu_00145CC8` | `func_001478C8` | 71.6% |
| `_Unknown/tu_00145CC8` | `func_00147A28` | 86.7% |
| `_Unknown/tu_00145CC8` | `func_00147B18` | 61.4% |
| `_Unknown/tu_00145CC8` | `func_00147BF8` | 62.5% |
| `_Unknown/tu_00145CC8` | `func_00147F08` | 63.8% |
| `_Unknown/tu_00145CC8` | `func_00148120` | 96.1% |
| `_Unknown/tu_00145CC8` | `func_00148BE8` | 99.6% |
| `_Unknown/tu_001493F0` | `func_001493F0__Fiiiiiii` | 88.3% |
| `_Unknown/tu_001493F0` | `func_00149630__Fiiiiii` | 99.6% |
| `_Unknown/tu_001493F0` | `func_001499E0` | 90.9% |
| `_Unknown/tu_001493F0` | `func_00149A90` | 98.4% |
| `_Unknown/tu_001493F0` | `func_00149C78` | 90.9% |
| `_Unknown/tu_001493F0` | `func_00149F48` | 94.5% |
| `_Unknown/tu_001493F0` | `func_0014A0F8` | 92.3% |
| `_Unknown/tu_001493F0` | `func_0014A1C8` | 98.9% |
| `_Unknown/tu_001493F0` | `func_0014A5C0` | 97.3% |
| `_Unknown/tu_001493F0` | `func_0014ABC8` | 91.0% |
| `_Unknown/tu_001493F0` | `func_0014B550` | 94.9% |
| `_Unknown/tu_001493F0` | `func_0014B9A0` | 88.4% |
| `_Unknown/tu_001493F0` | `func_0014BB98` | 90.6% |
| `_Unknown/tu_001493F0` | `func_0014C0F0` | 84.3% |
| `_Unknown/tu_001493F0` | `func_0014C1D0` | 79.0% |
| `_Unknown/tu_001493F0` | `func_0014CB38` | 69.7% |
| `_Unknown/tu_001493F0` | `func_001503F8` | 97.2% |
| `_Unknown/tu_001493F0` | `func_001504A8` | 97.5% |
| `_Unknown/tu_001493F0` | `func_00150F70` | 92.7% |
| `_Unknown/tu_001493F0` | `func_00151070` | 92.7% |
| `_Unknown/tu_001493F0` | `func_00151170` | 94.1% |
| `main/gamedata` | `func_00152440__15tAIUnknownTable` | 98.7% |
| `main/gamedata` | `func_00152CA8__15tAIUnknownTable` | 68.8% |
| `main/gamedata` | `func_00152DF8__15tAIUnknownTable` | 98.3% |
| `main/gamedata` | `func_00153020__15tAIUnknownTable` | 99.2% |
| `main/gamedata` | `func_00154078` | 81.1% |
| `main/gamedata` | `func_00154260__15tAIUnknownTable` | 93.4% |
| `main/gamedata` | `func_00154B78` | 89.3% |
| `main/gamedata` | `func_00154CC8__15tAIUnknownTableii` | 75.3% |
| `main/gamedata` | `func_00154E18__15tAIUnknownTableii` | 66.3% |
| `main/gamedata` | `func_00154F60__15tAIUnknownTableiP14tAIUnknownStat` | 99.3% |
| `main/gamedata` | `func_00155010__15tAIUnknownTableiiP14tAIUnknownStat` | 82.1% |
| `main/gamedata` | `func_00155D30__15tAIUnknownTable` | 82.9% |
| `main/gamedata` | `func_00156150__15tAIUnknownTableP10tRiderSlotP9tBoardDefP15tRiderCourseDefP14tAIUnknownStat` | 97.1% |
| `main/gamedata` | `func_00156358__15tAIUnknownTableP9tRiderDefP12tRiderRecord` | 75.0% |
| `main/gamedata` | `func_00156718__15tAIUnknownTable` | 96.5% |
| `main/gamedata` | `func_00156990__15tAIUnknownTable` | 98.0% |
| `main/gamedata` | `func_00156B88__15tAIUnknownTablei` | 78.3% |
| `main/gamedata` | `func_00156E18__15tAIUnknownTable` | 31.8% |
| `main/gamedata` | `func_00156FE0__15tAIUnknownTable` | 64.0% |
| `_Unknown/tu_00157290` | `__14cUnknown1572D0` | 79.8% |
| `_Unknown/tu_00157290` | `func_00158808__15tAIUnknownTableP10tRiderSlotP11tRacePlayer` | 80.7% |
| `_Unknown/tu_00157290` | `func_00158C78__15tAIUnknownTableP9tRiderDefPCcP11tRacePlayer` | 76.1% |
| `_Unknown/tu_00159268` | `func_00159268__Fi` | 72.8% |
| `_Unknown/tu_00159268` | `func_001593E0__14tAIUnknown320CP10tRiderSlot` | 89.8% |
| `_Unknown/tu_00159268` | `func_00159478__14tAIUnknown320C` | 97.6% |
| `_Unknown/tu_00159268` | `func_001595E8__14tAIUnknown320C` | 84.7% |
| `_Unknown/tu_00159268` | `func_001599D8` | 75.0% |
| `_Unknown/tu_00159268` | `func_0015A460__FP14tAIUnknown320C` | 77.9% |
| `_Unknown/tu_00159268` | `func_0015A498__FP14tAIUnknown320C` | 64.2% |
| `_Unknown/tu_00159268` | `func_0015A570__FP14tAIUnknown320CUi` | 71.1% |
| `_Unknown/tu_00159268` | `func_0015A6B0__FP14tAIUnknown320C` | 75.1% |
| `_Unknown/tu_00159268` | `func_0015A890` | 93.2% |
| `_Unknown/tu_0015AA48` | `func_0015AA48__10tCamTargeti` | 84.9% |
| `_Unknown/tu_0015AA48` | `__9cBxCamera` | 96.0% |
| `_Unknown/tu_0015AA48` | `func_0015BBB0__FPc` | 52.4% |
| `_Unknown/tu_0015AA48` | `func_0015BBE0` | 93.9% |
| `_Unknown/tu_0015AA48` | `func_0015BD30__9cBxCamera` | 91.4% |
| `_Unknown/tu_0015AA48` | `func_0015BF40__9cBxCamera` | 94.9% |
| `_Unknown/tu_0015AA48` | `func_0015C650__9cBxCameraPCc` | 81.1% |
| `_Unknown/tu_0015AA48` | `func_0015CA68__9cBxCameraPCcT1f` | 85.1% |
| `_Unknown/tu_0015AA48` | `func_0015D600__9cBxCameraPCcT1fffiii` | 97.3% |
| `_Unknown/tu_0015AA48` | `func_0015D7B8__9cBxCameraPCcfi` | 77.9% |
| `_Unknown/tu_0015AA48` | `func_0015DB48__9cBxCamera` | 94.7% |
| `_Unknown/tu_0015AA48` | `func_0015E1C8` | 85.5% |
| `_Unknown/tu_0015AA48` | `func_0015E500__9cBxCameraP15tCamDirectorCue` | 76.5% |
| `_Unknown/tu_0015AA48` | `func_0015EA60__9cBxCamera` | 92.5% |
| `_Unknown/tu_0015AA48` | `func_0015EB90__9cBxCamera` | 73.3% |
| `_Unknown/tu_0015AA48` | `func_0015EBE8__9cBxCamera` | 89.4% |
| `_Unknown/tu_0015AA48` | `_$_9cBxCamera` | 99.9% |
| `_Unknown/tu_0015AA48` | `func_0015F380` | 14.2% |
| `_Unknown/tu_001624B8` | `func_00162938__7CamPathRC8tCamShotT1T1T1f` | 98.4% |
| `_Unknown/tu_001624B8` | `func_00162CD0__7CamPathP10tCamTargetPi` | 98.0% |
| `_Unknown/tu_00163428` | `func_00163570__9CamRegionP10tCamTarget` | 86.4% |
| `_Unknown/tu_00164BD0` | `func_00164DA8__14cUnknown164BD0P17cUnknown164Target` | 86.2% |
| `_Unknown/tu_001650F8` | `__14tUnknown165520` | 86.0% |
| `_Unknown/tu_001650F8` | `func_00165568` | 93.2% |
| `_Unknown/tu_001650F8` | `func_00165780` | 89.9% |
| `_Unknown/tu_00165A10` | `__14cUnknown165B58` | 28.7% |
| `_Unknown/tu_00165A10` | `_$_14cUnknown165B58` | 99.2% |
| `_Unknown/tu_00165A10` | `func_00165F18__14cUnknown165B58` | 67.3% |
| `_Unknown/tu_00165A10` | `func_00166208__Fff` | 96.0% |
| `_Unknown/tu_00165A10` | `func_00166368__FPf` | 93.9% |
| `_Unknown/tu_00165A10` | `func_00166448__FPC11tDrawMatrix` | 90.0% |
| `_Unknown/tu_00165A10` | `func_00166510__FPC11tDrawMatrix` | 91.6% |
| `_Unknown/tu_00165A10` | `func_001665D0` | 51.1% |
| `_Unknown/tu_00165A10` | `func_00167998` | 94.7% |
| `_Unknown/tu_00165A10` | `func_00167BE0` | 73.8% |
| `_Unknown/tu_00165A10` | `func_00168348__11tFE3DModulePiT1` | 66.8% |
| `_Unknown/tu_00165A10` | `func_00168598__11tFE3DModule` | 67.7% |
| `_Unknown/tu_00165A10` | `func_00168600__11tFE3DModule` | 82.6% |
| `_Unknown/tu_00165A10` | `func_001687F0` | 92.9% |
| `_Unknown/tu_00168A48` | `__11cFE3DObject` | 74.5% |
| `_Unknown/tu_00168A48` | `func_00168E08__Fv` | 71.4% |
| `_Unknown/tu_00168A48` | `func_00168F68__11cFE3DObjectfff` | 58.4% |
| `_Unknown/tu_00168A48` | `func_001690F8__11cFE3DObjectf` | 79.6% |
| `_Unknown/tu_00168A48` | `func_001695F0__11cFE3DObjecti` | 75.2% |
| `_Unknown/tu_00168A48` | `func_00169718__11cFE3DObject` | 88.8% |
| `_Unknown/tu_00168A48` | `func_00169840__9cFE3DListP15tInstanceRecordi` | 76.6% |
| `_Unknown/tu_00168A48` | `func_00169BE8__9cFE3DList` | 97.2% |
| `_Unknown/tu_00168A48` | `func_00169F70__9cFE3DList` | 77.4% |
| `_Unknown/tu_00168A48` | `func_0016A1F0__14cFE3DModelViewi` | 83.3% |
| `_Unknown/tu_0016AD28` | `__14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii` | 76.6% |
| `_Unknown/tu_0016AD28` | `func_0016AF98__14cFE3DMCOverlayi` | 65.7% |
| `_Unknown/tu_0016AD28` | `func_0016AFD8` | 98.3% |
| `_Unknown/tu_0016AD28` | `func_0016B110` | 96.6% |
| `_Unknown/tu_0016AD28` | `func_0016B2D8` | 71.7% |
| `_Unknown/tu_0016AD28` | `func_0016B3D8` | 94.5% |
| `_Unknown/tu_0016AD28` | `func_0016B6D0` | 88.8% |
| `_Unknown/tu_0016AD28` | `func_0016B800` | 90.2% |
| `_Unknown/tu_0016AD28` | `func_0016B9A0` | 97.3% |
| `_Unknown/tu_0016AD28` | `func_0016BCC8__14cFE3DMCOverlay` | 46.9% |
| `_Unknown/tu_0016AD28` | `func_0016BD88__14cFE3DMCOverlayi` | 77.9% |
| `_Unknown/tu_0016AD28` | `func_0016BF18__14cFE3DMCOverlay` | 46.9% |
| `_Unknown/tu_0016AD28` | `func_0016BF68__14cFE3DMCOverlay` | 81.7% |
| `_Unknown/tu_0016C090` | `__11cFE3DScreenP11tFE3DModule` | 60.1% |
| `_Unknown/tu_0016C090` | `func_0016C598__11cFE3DScreeni` | 50.9% |
| `_Unknown/tu_0016C090` | `func_0016C668` | 74.8% |
| `_Unknown/tu_0016C090` | `func_0016C6F0__11cFE3DScreenP5cFontPCUsT2T2i` | 98.0% |
| `_Unknown/tu_0016C090` | `func_0016CF98__11cFE3DScreeni` | 91.5% |
| `_Unknown/tu_0016C090` | `func_0016D5D0__11cFE3DScreenPCiiiiiiff` | 93.9% |
| `_Unknown/tu_0016C090` | `func_0016D9A8__11cFE3DScreen` | 86.5% |
| `_Unknown/tu_0016C090` | `func_0016E1D0__11cFE3DScreenifff` | 80.6% |
| `_Unknown/tu_0016C090` | `func_0016E340__11cFE3DScreenif` | 92.9% |
| `_Unknown/tu_0016C090` | `func_0016E420__11cFE3DScreenifRC6t4vect` | 96.3% |
| `_Unknown/tu_0016C090` | `func_0016E5E0__11cFE3DScreeniRC8t4Vector` | 95.7% |
| `_Unknown/tu_0016C090` | `func_0016E9C0__11cFE3DScreeniiiiiiiiiii` | 90.5% |
| `_Unknown/tu_0016C090` | `func_0016ECA0__11cFE3DScreenPiii` | 88.1% |
| `_Unknown/tu_0016C090` | `func_0016F368__11cFE3DScreenif` | 79.8% |
| `_Unknown/tu_0016C090` | `func_0016F448__11cFE3DScreeniff` | 76.8% |
| `_Unknown/tu_0016C090` | `func_0016F8F8__11cFE3DScreen` | 95.1% |
| `_Unknown/tu_0016C090` | `func_001701F0__11cFE3DScreeni` | 96.6% |
| `_Unknown/tu_0016C090` | `func_00170590__11cFE3DScreeniii` | 22.2% |
| `_Unknown/tu_00170B68` | `func_00170BB8__Fv` | 48.3% |
| `_Unknown/tu_00170B68` | `func_00170C30__Fv` | 26.7% |
| `_Unknown/tu_00170B68` | `func_00170D70__FPCii` | 88.1% |
| `_Unknown/tu_00170B68` | `func_00170E30` | 92.5% |
| `_Unknown/tu_00170B68` | `func_00170F50__FPCc` | 90.6% |
| `_Unknown/tu_00170B68` | `func_00171300` | 73.1% |
| `_Unknown/tu_00170B68` | `__18cFE3DCharSelScreenP11tFE3DModule` | 89.2% |
| `_Unknown/tu_00170B68` | `func_00171688__18cFE3DCharSelScreeniP16cFE3DBoardObject` | 94.8% |
| `_Unknown/tu_00170B68` | `func_00170A90__18cFE3DCharSelScreen` | 93.6% |
| `_Unknown/tu_00170B68` | `func_0016DC60__18cFE3DCharSelScreen` | 92.6% |
| `_Unknown/tu_001720C0` | `func_0016DC60__15cFE3DModeScreen` | 97.3% |
| `_Unknown/tu_001720C0` | `func_00172550__17cFE3DOptionScreen` | 93.1% |
| `_Unknown/tu_001720C0` | `func_0016DC60__17cFE3DOptionScreen` | 98.7% |
| `_Unknown/tu_001720C0` | `func_00172E10__11cFE3DWidgetP5cFontiiRC5tARGBPCcif` | 87.9% |
| `_Unknown/tu_001720C0` | `func_00172F30__11cFE3DWidgetP5cFontiiRC5tARGBPCUsif` | 87.9% |
| `_Unknown/tu_001720C0` | `func_001730E0__11cFE3DWidgeti` | 89.0% |
| `_Unknown/tu_001720C0` | `func_00173148__11cFE3DWidgetiiii` | 87.7% |
| `_Unknown/tu_001720C0` | `func_00173278__11cFE3DWidgetP5cFontiif` | 98.4% |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DToggleWidgetP5cFontiif` | 74.1% |
| `_Unknown/tu_001720C0` | `func_00173278__15cFE3DTextWidgetP5cFontiif` | 87.8% |
| `_Unknown/tu_001720C0` | `__17cFE3DSliderWidgetPCcPfiii` | 98.4% |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DSliderWidgetP5cFontiif` | 74.7% |
| `_Unknown/tu_001720C0` | `func_00174100` | 89.1% |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DNumberWidgetP5cFontiif` | 95.4% |
| `_Unknown/tu_001720C0` | `func_00173278__15cFE3DListWidgetP5cFontiif` | 86.2% |
| `_Unknown/tu_001720C0` | `func_001746E0__10cFE3DPopupi` | 98.6% |
| `_Unknown/tu_001720C0` | `func_001748C8__10cFE3DPopupi` | 91.8% |
| `_Unknown/tu_001720C0` | `func_00174A60` | 89.5% |
| `_Unknown/tu_001720C0` | `func_00174B40` | 89.5% |
| `_Unknown/tu_001720C0` | `__15cFE3DAudioPopupP11cFE3DScreenPCc` | 89.2% |
| `_Unknown/tu_001720C0` | `__14cFE3DSavePopupP11tFE3DModuleP11cFE3DScreenPCUsPi` | 91.6% |
| `_Unknown/tu_001720C0` | `func_001746E0__14cFE3DSavePopupi` | 97.1% |
| `_Unknown/tu_001720C0` | `__20cFE3DControllerPopupP11cFE3DScreenPCUs` | 71.4% |
| `_Unknown/tu_001720C0` | `func_001746E0__20cFE3DControllerPopupi` | 90.3% |
| `_Unknown/tu_001720C0` | `func_001748C8__20cFE3DControllerPopupi` | 95.2% |
| `_Unknown/tu_001720C0` | `__14cFE3DGamePopupP11cFE3DScreenPCUs` | 67.8% |
| `_Unknown/tu_001720C0` | `func_001746E0__14cFE3DGamePopupi` | 66.9% |
| `_Unknown/tu_001720C0` | `__17cFE3DCreditsPopupP11cFE3DScreenPCUsff` | 88.0% |
| `_Unknown/tu_001720C0` | `func_00176E90` | 92.9% |
| `_Unknown/tu_00177900` | `func_00170A90__16cFE3DStartScreen` | 95.5% |
| `_Unknown/tu_00177900` | `func_0016F8F8__16cFE3DStartScreen` | 95.6% |
| `_Unknown/tu_00177900` | `__22cFE3DTrackSelectScreenP11tFE3DModule` | 88.4% |
| `_Unknown/tu_00177900` | `func_00178458__22cFE3DTrackSelectScreen` | 98.2% |
| `_Unknown/tu_00177900` | `func_001786E8__22cFE3DTrackSelectScreen` | 82.0% |
| `_Unknown/tu_00177900` | `func_00170A90__22cFE3DTrackSelectScreen` | 96.1% |
| `_Unknown/tu_00177900` | `func_00178D10__22cFE3DTrackSelectScreeni` | 88.4% |
| `_Unknown/tu_00177900` | `func_0016DC60__22cFE3DTrackSelectScreen` | 87.3% |
| `_Unknown/tu_00177900` | `func_0016CF98__22cFE3DTrackSelectScreeni` | 98.7% |
| `_Unknown/tu_00177900` | `__16cFE3DPopup1799E0P11tFE3DModuleP11cFE3DScreen` | 85.2% |
| `_Unknown/tu_00177900` | `func_00179C30__16cFE3DPopup1799E0` | 67.1% |
| `_Unknown/tu_00177900` | `__16cFE3DPopup17E6A8P11tFE3DModuleP11cFE3DScreen` | 78.2% |
| `_Unknown/tu_00177900` | `func_0017A0A0__16cFE3DPopup17E6A8` | 64.5% |
| `_Unknown/tu_00177900` | `__16cFE3DPopup17A710P11tFE3DModuleP11cFE3DScreeniiiii` | 86.2% |
| `_Unknown/tu_00177900` | `_$_16cFE3DPopup17A710` | 99.5% |
| `_Unknown/tu_00177900` | `func_001748C8__16cFE3DPopup17A710i` | 74.8% |
| `_Unknown/tu_00177900` | `__16cFE3DBoardObjectP11cFE3DScreenc` | 86.7% |
| `_Unknown/tu_00177900` | `func_0017AF68__16cFE3DBoardObject` | 85.0% |
| `_Unknown/tu_00177900` | `func_0017B170` | 59.9% |
| `_Unknown/tu_00177900` | `func_0017BD48__16cFE3DBoardObject` | 99.6% |
| `_Unknown/tu_00177900` | `func_0017BE90__16cFE3DBoardObject` | 76.0% |
| `_Unknown/tu_00177900` | `__16cFE3DRiderScreenP11tFE3DModule` | 58.2% |
| `_Unknown/tu_00177900` | `func_0017C4B8__16cFE3DRiderScreeniii` | 64.1% |
| `_Unknown/tu_00177900` | `__19cFE3DCharCustScreenP11tFE3DModulei` | 66.0% |
| `_Unknown/tu_00177900` | `func_00170A90__19cFE3DCharCustScreen` | 86.2% |
| `_Unknown/tu_00177900` | `func_001709F8__19cFE3DCharCustScreeni` | 80.3% |
| `_Unknown/tu_00177900` | `func_0016DC60__19cFE3DCharCustScreen` | 97.7% |
| `_Unknown/tu_00177900` | `func_0016CF38__19cFE3DCharCustScreen` | 75.9% |
| `_Unknown/tu_00177900` | `func_0017DEE0__19cFE3DCharCustScreenPCciiffff` | 96.9% |
| `_Unknown/tu_00177900` | `func_0016CF98__19cFE3DCharCustScreeni` | 94.1% |
| `_Unknown/tu_00177900` | `func_00170AB8__19cFE3DCharCustScreen` | 92.6% |
| `_Unknown/tu_00177900` | `func_0017E590__Fv` | 28.7% |
| `_Unknown/tu_0017EA00` | `func_00170A90__15cFE3DLoadScreen` | 88.5% |
| `_Unknown/tu_0017EA00` | `__23cFE3DCharFlipbookScreenP11tFE3DModulei` | 70.6% |
| `_Unknown/tu_0017EA00` | `_$_23cFE3DCharFlipbookScreen` | 96.6% |
| `_Unknown/tu_0017EA00` | `func_0017EE28` | 0.0% |
| `_Unknown/tu_0017EA00` | `func_0017EF40__23cFE3DCharFlipbookScreen` | 87.3% |
| `_Unknown/tu_0017EA00` | `func_0017EFC8__23cFE3DCharFlipbookScreen` | 64.6% |
| `_Unknown/tu_0017EA00` | `func_0017F0F0__23cFE3DCharFlipbookScreen` | 60.2% |
| `_Unknown/tu_0017EA00` | `func_00170A90__23cFE3DCharFlipbookScreen` | 93.5% |
| `_Unknown/tu_0017EA00` | `func_001709F8__23cFE3DCharFlipbookScreeni` | 95.6% |
| `_Unknown/tu_0017EA00` | `func_0016CF98__23cFE3DCharFlipbookScreeni` | 68.0% |
| `_Unknown/tu_0017EA00` | `func_001808C8` | 91.5% |
| `_Unknown/tu_0017EA00` | `func_00180C38__14cUnknown295E90` | 30.4% |
| `_Unknown/tu_00182A48` | `__10cPS2Deviceiiii` | 95.7% |
| `_Unknown/tu_00182A48` | `PadReadImpl__10cPS2DevicePv` | 93.5% |
| `bx/appman` | `func_001837F0__14cUnknown1837F0` | 95.1% |
| `bx/appman` | `func_00183960__12cApplication` | 81.7% |
| `bx/appman` | `Run__12cApplication` | 86.0% |
| `bx/appman` | `func_001840E0__12cApplication` | 86.4% |
| `bx/appman` | `func_001841B8__12cApplicationi` | 71.5% |
| `bx/appman` | `__14cUnknown184250` | 93.8% |
| `bx/appman` | `func_001844E8__14cUnknown184250` | 86.1% |
| `bx/appman` | `func_00184848__14cUnknown184250` | 75.4% |
| `bx/appman` | `func_00185320__14cUnknown184250` | 80.1% |
| `bx/appman` | `func_001855B0__14cUnknown184250PCUsT1T1` | 98.9% |
| `bx/appman` | `func_001859F8__FPCUcPci` | 61.6% |
| `_Unknown/tu_00186EC8` | `func_00186EC8__5cGame` | 92.0% |
| `_Unknown/tu_00186EC8` | `_$_5cGame` | 97.1% |
| `_Unknown/tu_00186EC8` | `func_00187E10__5cGamef` | 90.8% |
| `_Unknown/tu_00186EC8` | `func_00188270__5cGame` | 76.3% |
| `_Unknown/tu_00186EC8` | `func_001890D0__5cGame` | 87.9% |
| `_Unknown/tu_00186EC8` | `func_00189438__5cGame` | 83.6% |
| `_Unknown/tu_00186EC8` | `func_00189900__5cGame` | 79.3% |
| `_Unknown/tu_0018A278` | `func_0018A3E8__FPCce` | 92.2% |
| `_Unknown/tu_0018A278` | `func_0018A4F8__FPCce` | 74.4% |
| `_Unknown/tu_0018A278` | `func_0018A548__FPCce` | 91.8% |
| `_Unknown/tu_0018A278` | `func_0018AC08__FPCce` | 74.4% |
| `_Unknown/tu_0018B010` | `func_0018B110__Fiii` | 77.2% |
| `_Unknown/tu_0018B010` | `func_0018B488__Fv` | 91.8% |
| `_Unknown/tu_0018B010` | `func_0018B628__Fv` | 73.9% |
| `_Unknown/tu_0018B010` | `func_0018B8A8__FiiP9tDiscFilePFi_v` | 67.0% |
| `_Unknown/tu_0018B010` | `func_0018BB30__FPCciPi` | 95.1% |
| `_Unknown/tu_0018B010` | `func_0018BC78__FiPcii` | 93.5% |
| `_Unknown/tu_0018BFE0` | `onChange__18cRenderOptionsMenuP9cMenuItem` | 91.0% |
| `_Unknown/tu_0018BFE0` | `func_0018DB98__FPCce` | 71.4% |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 98.5% |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 99.5% |
| `_Unknown/tu_00193428` | `init__7cReplay` | 85.7% |
| `_Unknown/tu_00193428` | `reset__7cReplay` | 90.3% |
| `_Unknown/tu_00193428` | `freeOneReplayFrame__7cReplay` | 93.8% |
| `replay/replay` | `purge__7cReplay` | 90.6% |
| `replay/replay` | `func_00193C38__7cReplayiii` | 95.0% |
| `replay/replay` | `func_00194DE8__7cReplayi` | 94.0% |
| `replay/replay` | `func_001957C8__7cReplay` | 98.3% |
| `replay/replay` | `func_00195FF0__7cReplay` | 85.0% |
| `replay/replay` | `func_001962B0__7cReplayUii` | 91.3% |
| `replay/replay` | `func_001965B8__7cReplay` | 67.6% |
| `replay/replay` | `func_00196768__7cReplay` | 95.1% |
| `replay/replay` | `func_001968C0__7cReplay` | 90.3% |
| `replay/replay` | `addControlCmd__12cReplayCacheRC11tControlCmd` | 82.3% |
| `replay/replay` | `func_00197040` | 97.3% |
| `replay/replay` | `write__14cBxReplayFramePCci` | 97.7% |
| `replay/replay` | `func_00197610__14cBxReplayFramePCci` | 67.7% |
| `replay/replay` | `func_00197738__14cBxReplayFramei` | 2.6% |
| `replay/replay` | `read__14cBxReplayFramePci` | 95.1% |
| `replay/replay` | `func_001979E8__14cBxReplayFramei` | 87.9% |
| `replay/replay` | `func_00197A98__14cBxReplayFrame` | 89.6% |
| `replay/replay` | `func_00197B58__14cBxReplayFramePPcPCc` | 95.4% |
| `replay/replay` | `func_00197C30__FP14cBxReplayFrameT0` | 84.9% |
| `replay/replay` | `func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0` | 86.7% |
| `replay/replay` | `func_00198460__14cUnknown193118` | 91.2% |
| `replay/replay` | `func_001986F8__14cUnknown193118PPc` | 83.1% |
| `replay/replay` | `func_00198900__14cUnknown193A78PPc` | 85.9% |
| `replay/replay` | `startAutoReplay__7cReplay` | 94.7% |
| `replay/replay` | `func_00198A28__7cReplayP8cBoarder` | 95.6% |
| `replay/replay` | `func_00198AF0` | 93.1% |
| `replay/replay` | `getSaveData__7cReplayPPcRi` | 92.8% |
| `replay/replay` | `func_001990F8__7cReplay` | 86.7% |
| `replay/replay` | `writeFrames__7cReplay` | 68.0% |
| `replay/replay` | `func_00199700` | 83.4% |
| `replay/replay` | `load__7cReplayPPc` | 94.8% |
| `replay/replay` | `func_00199CA0__14cUnknown194D18` | 76.9% |
| `replay/replay` | `func_0019A2A8__14cUnknown194D18Ui` | 90.7% |
| `replay/replay` | `func_0019A348__14cUnknown194D18` | 99.3% |
| `replay/replay` | `func_0019A3E0__14cUnknown195440` | 85.0% |
| `replay/replay` | `func_0019A400__14cUnknown195440` | 86.3% |
| `replay/replay` | `func_0019A428__14cUnknown195440` | 68.1% |
| `_Unknown/tu_0019A7C0` | `func_0019A8A8__FPUsPCUse` | 68.9% |
| `_Unknown/tu_0019A7C0` | `func_0019A8F0__FPUsPCce` | 85.7% |
| `path/pathsys` | `loadPaths__8cPathSysPCc` | 94.6% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 92.9% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiP14cBxReplayFrame` | 95.3% |
| `_Unknown/tu_0019CC48` | `func_0019D570__15cAnimObjectNode` | 94.0% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__15cAnimObjectNode` | 60.0% |
| `_Unknown/tu_0019CC48` | `func_00122C30__15cAnimObjectNode` | 54.8% |
| `_Unknown/tu_0019CC48` | `signal__14cAnimComboNodeif` | 91.9% |
| `_Unknown/tu_0019CC48` | `func_0019D570__14cAnimComboNode` | 97.1% |
| `_Unknown/tu_0019CC48` | `__16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai` | 99.9% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__16cAnimTexFlipNode` | 72.4% |
| `_Unknown/tu_0019CC48` | `func_0019F3B8__15cAnimObjectNode` | 92.6% |
| `_Unknown/tu_0019F6B0` | `func_0019F6D8__14cUnknown337FE8ffff` | 96.0% |
| `_Unknown/tu_0019F6B0` | `func_0019F868__14cUnknown337FE8ffffG5tARGBT5T5T5` | 92.4% |
| `_Unknown/tu_0019F6B0` | `func_0019FB08__14cUnknown337FE8ffffffff` | 96.6% |
| `_Unknown/tu_0019F6B0` | `func_0019FC90__14cUnknown337FE8ffffffff` | 96.3% |
| `_Unknown/tu_0019F6B0` | `func_0019FF30__14cUnknown337FE8ffffRC5tARGBT5` | 99.5% |
| `_Unknown/tu_0019F6B0` | `func_001A0070__14cUnknown337FE8ffff` | 74.9% |
| `_Unknown/tu_0019F6B0` | `func_001A0230__14cUnknown337FE8ffffff` | 96.5% |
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
| `render/font` | `text__5cFontffPCcf` | 85.8% |
| `render/font` | `text__5cFontffPCUsf` | 85.8% |
| `ui/overlayman` | `func_001A2738__FPCcffffRC5tARGBi` | 86.9% |
| `ui/overlayman` | `func_001A3950` | 81.0% |
| `ui/overlayman` | `func_001A3B38` | 81.0% |
| `ui/overlayman` | `func_001A3D20` | 68.8% |
| `ui/overlayman` | `func_001A8E10` | 83.3% |
| `ui/overlayman` | `func_001A9220` | 97.1% |
| `ui/overlayman` | `func_001A9CA0__16cBackdropOverlayiffff` | 96.9% |
| `ui/overlayman` | `func_001A9E20__16cBackdropOverlayPCUsT1T1T1T1` | 91.9% |
| `ui/overlayman` | `func_001AA010__16cBackdropOverlay` | 96.5% |
| `ui/overlayman` | `func_001AA568` | 85.8% |
| `ui/overlayman` | `func_001AA9D8` | 84.7% |
| `ui/overlayman` | `func_001AB548__15cResultsOverlay` | 85.7% |
| `ui/overlayman` | `func_001B7190__15cResultsOverlay` | 72.9% |
| `ui/overlayman` | `func_001B7188__17cPauseMenuOverlay` | 97.0% |
| `ui/overlayman` | `func_001AC838__17cPauseMenuOverlayP10tPauseMenu` | 98.4% |
| `ui/overlayman` | `func_001ACB18__17cPauseMenuOverlay` | 92.9% |
| `ui/overlayman` | `func_001ACC50__17cPauseMenuOverlay` | 96.2% |
| `ui/overlayman` | `func_001ACE70__17cPauseMenuOverlay` | 89.4% |
| `ui/overlayman` | `func_001AD040__17cPauseMenuOverlay` | 70.1% |
| `ui/overlayman` | `func_001AD3F0__17cPauseMenuOverlay` | 65.3% |
| `ui/overlayman` | `func_001AD7D0__17cPauseMenuOverlay` | 84.3% |
| `ui/overlayman` | `func_001ADA48__17cPauseMenuOverlay` | 95.7% |
| `ui/overlayman` | `func_001B7198__17cCountdownOverlay` | 89.9% |
| `ui/overlayman` | `func_001AE280__17cPopFinishOverlayPC8tPopLinei` | 91.3% |
| `ui/overlayman` | `func_001B7180__17cPopFinishOverlayi` | 76.6% |
| `ui/overlayman` | `func_001B7188__17cPopFinishOverlay` | 84.9% |
| `ui/overlayman` | `func_001B7198__17cBlackFadeOverlay` | 88.7% |
| `ui/overlayman` | `func_001AEEE8__19cRaceResultsOverlay` | 53.8% |
| `ui/overlayman` | `func_001AF5F0__19cRaceResultsOverlay` | 63.4% |
| `ui/overlayman` | `func_001AF8E8` | 63.9% |
| `ui/overlayman` | `func_001AFC30__19cRaceResultsOverlay` | 61.4% |
| `ui/overlayman` | `func_001B0298` | 59.7% |
| `ui/overlayman` | `func_001B0688__19cRaceResultsOverlay` | 63.8% |
| `ui/overlayman` | `func_001B09B8__19cRaceResultsOverlay` | 82.7% |
| `ui/overlayman` | `func_001B7198__19cRaceResultsOverlay` | 90.8% |
| `ui/overlayman` | `func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff` | 99.2% |
| `ui/overlayman` | `func_001B7190__19cRaceResultsOverlay` | 89.1% |
| `ui/overlayman` | `func_001B7188__19cRaceResultsOverlay` | 98.3% |
| `ui/overlayman` | `func_001B7180__20cViewHiScoresOverlayi` | 77.6% |
| `ui/overlayman` | `func_001B7180__16cNextRaceOverlayi` | 88.1% |
| `ui/overlayman` | `func_001B2100__16cNextRaceOverlay` | 78.2% |
| `ui/overlayman` | `func_001B7180__16cUnlockedOverlayi` | 74.2% |
| `ui/overlayman` | `func_001B7190__16cUnlockedOverlay` | 96.6% |
| `ui/overlayman` | `func_001B7180__21cHiScoreRecordOverlayi` | 77.4% |
| `ui/overlayman` | `func_001B7198__21cHiScoreRecordOverlay` | 96.7% |
| `ui/overlayman` | `func_001B7190__21cHiScoreRecordOverlay` | 91.1% |
| `ui/overlayman` | `func_001B7188__21cHiScoreRecordOverlay` | 82.4% |
| `ui/overlayman` | `func_001B4580__21cHiScoreRecordOverlay` | 78.8% |
| `ui/overlayman` | `func_001B4A78` | 80.6% |
| `ui/overlayman` | `func_001B4E90` | 76.0% |
| `ui/overlayman` | `func_001B5750__12cSaveOverlayPCUsT1T1i` | 86.3% |
| `ui/overlayman` | `func_001B5BD8__12cSaveOverlayPCUs` | 96.2% |
| `ui/overlayman` | `func_001B5F50` | 95.3% |
| `ui/hudoverlay` | `__11cHUDOverlay` | 99.3% |
| `ui/hudoverlay` | `func_001B9A78__11cHUDOverlay` | 99.2% |
| `ui/hudoverlay` | `func_001B7188__11cHUDOverlay` | 99.6% |
| `ui/hudoverlay` | `func_001BAAA8__11cHUDOverlayiffff` | 92.5% |
| `ui/hudoverlay` | `func_001BBE30__11cHUDOverlayiffff` | 80.2% |
| `render/lightman` | `func_001BDA58__FP10tLightMatsPC8t4Matrix` | 54.0% |
| `render/unknown295e90` | `func_001BE110__14cUnknown295E90RC8t4VectorT1` | 86.6% |
| `render/unknown295e90` | `func_001BE3C0__14cUnknown295E90P5SHAPEi` | 69.9% |
| `render/unknown295e90` | `func_001BE618__14cUnknown295E90P5SHAPET1PCci` | 51.2% |
| `render/unknown295e90` | `func_001BED58__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC8t4VectorP10tLightMatsPP8t4MatrixP8t4Vector` | 63.7% |
| `_Unknown/tu_001BF300` | `func_001BF988` | 68.0% |
| `_Unknown/tu_001BF300` | `__14cUnknown2B6DB0i` | 95.0% |
| `_Unknown/tu_001BF300` | `__14cUnknownGame34i` | 94.4% |
| `_Unknown/tu_001BF300` | `func_001BFE80__14cUnknownGame34` | 75.2% |
| `_Unknown/tu_001BF300` | `func_001BFED8__14cUnknownGame34P10tFenceMesh` | 66.9% |
| `_Unknown/tu_001C7E90` | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector` | 70.1% |
| `render/ps2graphicsman` | `func_001C2850__14cUnknown2913B0` | 81.0% |
| `render/ps2graphicsman` | `func_001C2F98__Fiiii` | 65.0% |
| `render/ps2graphicsman` | `func_001C3048__14cUnknown2913B0` | 85.9% |
| `render/ps2graphicsman` | `func_001C3A88__14cUnknown2913B0` | 95.2% |
| `render/ps2graphicsman` | `func_001C3BF0__14cUnknown2913B0ii` | 74.2% |
| `render/ps2graphicsman` | `func_001C45E8__14cUnknown2913B0iiiiiiii` | 47.4% |
| `render/ps2graphicsman` | `func_001C4720__14cUnknown2913B0iiiiiiii` | 94.6% |
| `render/ps2graphicsman` | `func_001C4AB0__14cUnknown2913B0iiiiiiii` | 99.8% |
| `render/ps2graphicsman` | `func_001C4CA0__14cUnknown2913B0` | 96.8% |
| `render/ps2graphicsman` | `func_001C4F28__14cUnknown2913B0` | 71.9% |
| `render/ps2graphicsman` | `func_001C5860__14cUnknown2913B0ffff` | 92.0% |
| `render/ps2graphicsman` | `func_001C59C0__14cUnknown2913B0ffffffffff` | 97.5% |
| `render/ps2graphicsman` | `func_001C5CC8__14cUnknown2913B0iPC8t4VectorPC13tVertexColour` | 95.9% |
| `render/ps2graphicsman` | `func_001C5F30__14cUnknown2913B0iPC8t4VectorPC13tVertexColourPC9tVertexUV` | 96.7% |
| `render/ps2graphicsman` | `func_001C61B8__14cUnknown2913B0iPC8t4Vector` | 96.7% |
| `render/ps2graphicsman` | `func_001C6428__14cUnknown2913B0iPC7tFloat3` | 96.0% |
| `render/ps2graphicsman` | `func_001C66B8__14cUnknown2913B0iPC7tFloat3iPC9tVertexUV` | 96.7% |
| `render/ps2graphicsman` | `func_001C6968__14cUnknown2913B0iPC8t4VectoriPC9tVertexUV` | 96.1% |
| `render/ps2graphicsman` | `func_001C6BF8__14cUnknown2913B0iPC9tBxVertex` | 78.1% |
| `render/ps2graphicsman` | `func_001C6E60__14cUnknown2913B0iPC9tBxVertex` | 90.9% |
| `render/ps2graphicsman` | `func_001C8688__14cUnknown2913B0iPC9tBxVertexi` | 67.5% |
| `render/ps2graphicsman` | `func_001C94B0__14cUnknown2913B0iii` | 92.8% |
| `render/ps2graphicsman` | `func_001CA2F8__14cUnknown2913B0iPCi` | 68.5% |
| `render/ps2graphicsman` | `func_001CA700__14cUnknown2913B0iPCii` | 79.8% |
| `render/ps2graphicsman` | `func_001CA890__14cUnknown2913B0RC8t4VectorRC8t2VectorT2T2RC5tARGB` | 71.9% |
| `render/ps2graphicsman` | `func_001CAD78__14cUnknown2913B0PCiPCf` | 50.7% |
| `render/ps2graphicsman` | `func_001CB3D8__14cUnknown2913B0` | 77.7% |
| `render/ps2graphicsman` | `func_001CB6A0__14cUnknown2913B0if` | 43.0% |
| `render/ps2graphicsman` | `func_001CDA20__14cUnknown2913B0` | 76.8% |
| `render/bxps2tex` | `AddLockedFrameTexture__10cPS2TexManiii` | 91.8% |
| `render/bxps2tex` | `AddFrameTargetPacket__10cPS2TexManiRPUl` | 39.2% |
| `render/bxps2tex` | `AddClearPacket__10cPS2TexManiRC5tARGBRPUl` | 59.5% |
| `render/bxps2tex` | `SetNewTextureData__10cPS2TexManPCcT1i` | 95.7% |
| `render/bxps2tex` | `func_001D0DF8__10cPS2TexManiiii` | 95.3% |
| `render/bxps2tex` | `func_001D25F8__10cPS2TexManiiRPUl` | 98.1% |
| `render/bxps2tex` | `func_001D2990__10cPS2TexManii` | 76.3% |
| `render/bxps2tex` | `func_001D2B88__10cPS2TexManiRPUli` | 64.1% |
| `render/bxps2tex` | `func_001D32B8__16cPS2DrawStateMani` | 99.6% |
| `render/bxps2tex` | `func_001D3AA0__16cPS2DrawStateManRPUl` | 74.4% |
| `render/bxps2tex` | `func_001D3DD8__16cPS2DrawStateManP14tDrawStateNodeiiRPUl` | 93.8% |
| `render/bxps2tex` | `func_001D44D0__16cPS2DrawStateManiiRPUl` | 0.0% |
| `render/bxps2tex` | `func_001D49E8__16cPS2DrawStateManiiiRPUl` | 98.1% |
| `render/bxps2tex` | `func_001D5BE8__16cPS2DrawStateMan` | 91.4% |
| `render/ps2bezierman` | `DrawPatches__13cPS2BezierMan` | 98.0% |
| `render/ps2bezierman` | `func_001D7030__13cPS2BezierMan` | 76.0% |
| `object/keyframeanim` | `func_001D7E00__14cUnknown1D7DF0PC11tAnimRecordf` | 64.6% |
| `object/keyframeanim` | `func_001D84B0__14cUnknown1D7DF0PC12tFrameMatrix` | 89.6% |
| `main/memcard` | `func_001D87E8__17cMCOverlayManageri` | 96.9% |
| `main/memcard` | `func_001D9548__17cMCOverlayManageriPUs` | 95.6% |
| `main/memcard` | `func_001D98F0__17cMCOverlayManager` | 90.7% |
| `main/memcard` | `func_001DBCA8__17cMCOverlayManager` | 97.3% |
| `_Unknown/tu_001DC530` | `calcBoundBox__16tParticleEmitterR9tBoundBox` | 99.9% |
| `_Unknown/tu_001E0468` | `func_001E0468__14cUnknown2913B0RC16tParticleEmitter` | 89.9% |
| `_Unknown/tu_001E0468` | `func_001E0598__14cUnknown2913B0RC12tSnowBoxData` | 89.9% |
| `render/particleman` | `func_001E0AA8__12cParticleMani` | 58.8% |
| `render/particleman` | `func_001E0AE8__12cParticleMani` | 87.2% |
| `render/particleman` | `func_001E0BB8__12cParticleManiRC8t4VectorT2` | 95.2% |
| `render/particleman` | `func_001E10C8__12cParticleMani` | 96.6% |
| `ui/replayoverlay` | `__21cReplayControlOverlay` | 98.1% |
| `ui/replayoverlay` | `func_001B7188__21cReplayControlOverlay` | 99.9% |
| `ui/replayoverlay` | `func_001B7180__21cReplayControlOverlayi` | 95.7% |
| `ui/replayoverlay` | `func_001E2D58__21cReplayControlOverlay` | 92.4% |
| `ui/replayoverlay` | `func_001E3360__21cReplayControlOverlay` | 93.5% |
| `ui/replayoverlay` | `func_001E3C80__21cReplayControlOverlay` | 94.1% |
| `ui/replayoverlay` | `func_001E4340` | 98.7% |
| `ui/replayoverlay` | `func_001E4508__21cReplayControlOverlay` | 96.7% |
| `ui/replayoverlay` | `func_001E4B18__21cReplayControlOverlay` | 95.5% |
| `ui/replayoverlay` | `func_001B7180__14cReplayOverlayi` | 96.2% |
| `ui/replayoverlay` | `func_001E5608__14cReplayOverlayi` | 87.2% |
| `ui/replayoverlay` | `func_001E6090` | 77.4% |
| `ui/replayoverlay` | `func_001E61F8__12tUnknownViewffff` | 45.5% |
| `ui/replayoverlay` | `func_001DC460__14cReplayOverlay` | 83.6% |
| `object/splinepathnode` | `__15cSplinePathNodeiP14cBxReplayFrame` | 95.5% |
| `object/splinepathnode` | `update__15cSplinePathNode` | 94.2% |
| `object/splinepathnode` | `func_001E7370__15cSplinePathNodeiP8t4Vectorf` | 96.3% |
| `object/splinepathnode` | `func_001E7538__15cSplinePathNodeP8t4Vector` | 96.3% |
| `_Unknown/tu_001E8018` | `func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats` | 95.2% |
| `_Unknown/tu_001E8970` | `func_001E8A90__14tUnknown1E8970P18tUnknown1E9538Slot` | 77.1% |
| `_Unknown/tu_001E8970` | `func_001E9070` | 81.0% |
| `_Unknown/tu_001E8970` | `func_001E95F8__14tUnknown1E8970i` | 95.7% |
| `_Unknown/tu_001E8970` | `func_001E9718` | 88.0% |
| `_Unknown/tu_001E9D98` | `func_001E9D98` | 89.8% |
| `_Unknown/tu_001E9D98` | `func_001EA570` | 81.0% |
| `_Unknown/tu_001E9D98` | `func_001EA768__14tUnknown1EA768` | 67.7% |
| `_Unknown/tu_001E9D98` | `func_001EA840` | 95.5% |
| `_Unknown/tu_001E9D98` | `func_001EAAF0__14tUnknown1EAAF0` | 99.9% |
| `_Unknown/tu_001E9D98` | `func_001EAB80__14tUnknown1EAB58P14cBxReplayFrame` | 91.4% |
| `_Unknown/tu_001E9D98` | `func_001EACF8__14tUnknown1EAC20` | 81.9% |
| `_Unknown/tu_001E9D98` | `func_001EADD0__14tUnknown1EAAF0` | 80.0% |
| `_Unknown/tu_001E9D98` | `func_001EAE20__14tUnknown1EAC20` | 83.3% |
| `_Unknown/tu_001EB0E0` | `func_001EB5D8` | 54.5% |
| `_Unknown/tu_001EB0E0` | `func_001EB7C0` | 52.1% |
| `_Unknown/tu_001EB0E0` | `func_001EB900` | 60.8% |
| `_Unknown/tu_001EB0E0` | `func_001EBA48__FPcf` | 58.2% |
| `_Unknown/tu_001EB0E0` | `func_001EBC68__14tUnknown1EBC68PC20tUnknown1EBC68HeaderPCv` | 98.1% |
| `_Unknown/tu_001EB0E0` | `func_001EBD88__14tUnknown1EBC68i` | 56.7% |
| `_Unknown/tu_001EB0E0` | `func_001EBF28__14tUnknown1EBC68PCf` | 92.0% |
| `_Unknown/tu_001EC068` | `func_001EC180` | 55.0% |
| `_Unknown/tu_001EC068` | `func_001EC448__14tUnknown1EC448iPC8t4Matrix` | 72.0% |
| `_Unknown/tu_001EC068` | `func_001EC4D8` | 79.2% |
| `_Unknown/tu_001EC068` | `func_001EC9F8` | 71.9% |
| `_Unknown/tu_001EC068` | `func_001ED7E8` | 70.9% |
| `_Unknown/tu_001EC068` | `func_001EDBA8__14tUnknown1EBC68` | 45.8% |
| `_Unknown/tu_001EC068` | `func_001EDD38` | 83.0% |
| `_Unknown/tu_001EC068` | `func_001EDEF0__19tUnknown1EF560Owneri` | 83.9% |
| `_Unknown/tu_001EC068` | `func_001EE430__14tUnknown1EE3E8` | 51.5% |
| `_Unknown/tu_001EC068` | `func_001EE5C8__14tUnknown1EE3E8i` | 63.9% |
| `_Unknown/tu_001EC068` | `func_001EE7D8__14tUnknown1EE3E8Pc` | 65.0% |
| `_Unknown/tu_001EC068` | `func_001EE960__14tUnknown1EE3E8PCcPv` | 65.1% |
| `_Unknown/tu_001EC068` | `func_001EEB08__FP14tUnknown1EE3E8P13cPlayerShadowPC5tARGBT2` | 83.0% |
| `_Unknown/tu_001EC068` | `func_001EF168__14tUnknown1EF140PCciP14tUnknown1EBC68` | 90.3% |
| `_Unknown/tu_001EC068` | `__14tUnknown1EE3E8` | 98.7% |
| `sound/bxspeech` | `func_001EF8F0__8cBXAudioii` | 80.0% |
| `sound/bxspeech` | `func_001F0B28__8cBXAudioP12tSpeechTricki` | 95.4% |
| `sound/bxspeech` | `func_001F19D0__8cBXAudioP8cBoarderii` | 74.4% |
| `sound/bxspeech` | `func_001F2190__8cBXAudio` | 79.9% |
| `sound/bxspeech` | `func_001F2850__8cBXAudioi` | 93.6% |
| `sound/bxspeech` | `func_001F2A78` | 71.4% |
| `_Unknown/tu_001F2AB0` | `func_001F30F0__8cBXAudioi` | 79.5% |
| `_Unknown/tu_001F6108` | `func_001F6108__FPce` | 71.4% |
| `sound/banksys` | `SFX_End__8cBankSys` | 95.1% |
| `sound/bxaudio` | `Calc3DPos__8cBXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS` | 90.7% |
| `sound/bxaudio` | `GetClosestCamera__8cBXAudioP6t4vect` | 89.1% |
| `sound/bxaudio` | `GetClosestCamera__8cBXAudioPC8cBoarder` | 83.3% |
| `sound/bxaudio` | `func_001FA0C8__8cBXAudio` | 98.6% |
| `sound/bxaudio` | `func_001FC990__8cBXAudioi` | 98.5% |
| `sound/bxaudio` | `WorldSound__8cBXAudioP15tInstanceRecordi` | 95.7% |
| `sound/bxaudio` | `func_00202518__8cBXAudioP13tAudioEmitter` | 99.1% |
| `sound/bxaudio` | `func_00203310__FP15tAudioUnknown50P8cBoarderPiT2` | 99.0% |
| `sound/musicsys` | `MUSIC_LoadLoopBank__9cMusicSys` | 99.2% |
| `sound/sndplayopts` | `__12cSndPlayOptsii` | 98.7% |
| `sound/speechsys` | `func_00208850__FPce` | 71.4% |
| `sound/speechsys` | `func_00208888__FPce` | 76.7% |
| `sound/speechsys` | `LoadConfig__15cSpeechInstanceiPCc` | 98.5% |
| `sound/streamsys` | `func_002097F0__FPce` | 71.4% |
| `sound/streamsys` | `__10cStreamSysii` | 95.8% |
| `util/bxps2memcard` | `StartGetInfo__11cPS2MemCardi` | 92.5% |
| `util/bxps2memcard` | `GetStatus__11cPS2MemCardiPUs` | 95.5% |
| `util/bxps2memcard` | `GetTitleString__11cPS2MemCardiPUs` | 82.7% |
| `util/bxps2memcard` | `Update__11cPS2MemCard` | 99.2% |
| `util/bxps2memcard` | `asciiToShiftJIS__FUc` | 94.8% |
| `util/bxps2memcard` | `shiftJISToAscii__Fi` | 88.1% |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 100.0% |
| `main/loadmodules` | `__14cUnknown216900` | 76.3% |
| `main/loadmodules` | `func_00216B18__14cUnknown216900` | 99.2% |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 83.3% |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 96.8% |
| `_Unknown/tu_0021A378` | `func_0021A398__9cMdrModelPCciT1` | 93.9% |
| `_Unknown/tu_0021AA98` | `func_0021AA98__12cAIUnknown24` | 88.4% |
| `_Unknown/tu_0021B428` | `func_0021B428` | 0.0% |
| `_Unknown/tu_0021B428` | `func_0021B4F0` | 96.3% |
| `_Unknown/tu_0021B5A8` | `func_0021B718__14cUnknown346480P8t4Vector` | 53.5% |
| `_Unknown/tu_0021BE10` | `func_0021BE10` | 47.0% |
| `_Unknown/tu_0021BE10` | `func_0021C650` | 75.5% |
| `_Unknown/tu_0021BE10` | `func_0021C970` | 80.1% |
| `_Unknown/tu_0021BE10` | `func_0021D410__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2` | 73.9% |
| `_Unknown/tu_0021E000` | `func_0021E000__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP8tIntHint` | 85.5% |
| `_Unknown/tu_0021E000` | `func_0021E828__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo` | 79.8% |
| `_Unknown/tu_0021E000` | `func_0021ED18__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord` | 60.5% |
| `intersect/worldinttypes` | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordR8t4VectorT2RfP8tIntHint` | 98.4% |
| `intersect/worldline` | `IsBoxInt__C10cWorldLineRC8t3VectorT1P8t4VectorT3Pf` | 98.2% |
| `intersect/worldline` | `IntersectSubPatch__C10cWorldLinePC12tPatchRecordffR8t4VectorT4Rf` | 98.1% |
| `_Unknown/tu_00221A08` | `func_00221B88` | 92.3% |
| `_Unknown/tu_00221A08` | `func_00222170` | 97.7% |
| `_Unknown/tu_00221A08` | `func_00222288` | 81.4% |
| `_Unknown/tu_00221A08` | `func_00222E98__FP17cObjUnknown346488PC8t4Vectori` | 83.3% |
| `_Unknown/tu_00221A08` | `func_00223058` | 81.0% |
| `_Unknown/tu_00221A08` | `func_00223530__17cObjUnknown346488RC8t4VectorPiT2` | 96.4% |
| `_Unknown/tu_00221A08` | `func_002236E8__17cObjUnknown346488G11tInstanceId` | 91.7% |
| `_Unknown/tu_00221A08` | `func_00223748` | 88.6% |
| `intersect/worldsphere` | `func_00223C10__FPCce` | 71.4% |
| `snd/cmn/sserver` | `SNDSYSI_timerservice` | 91.0% |
| `snd/cmn/smemman` | `SNDMEMI_allocz` | 38.5% |
| `snd/cmn/sbadd` | `SNDbankadd` | 96.8% |
| `snd/cmn/sbremove` | `SNDbankremove` | 95.9% |
| `snd/cmn/sst` | `SNDSTRMI_framescallback` | 93.3% |
| `snd/cmn/sst` | `SNDSTRMI_parseheader` | 95.3% |
| `snd/cmn/sst` | `SNDSTRMI_parsechunk` | 89.9% |
| `snd/cmn/sst` | `SNDSTRMI_service` | 94.0% |
| `snd/cmn/sst` | `SNDSTRMI_create` | 65.7% |
| `snd/cmn/sst` | `SNDSTRMI_parsedata` | 90.5% |
| `snd/cmn/sst` | `SNDSTRMI_isheld` | 81.3% |
| `_Unknown/tu_00227878` | `func_00227B10` | 72.7% |
| `_Unknown/tu_00227878` | `func_00227F00` | 82.0% |
| `_Unknown/tu_00227878` | `func_002281C0` | 95.9% |
| `_Unknown/tu_00227878` | `func_002282F0` | 96.2% |
| `_Unknown/tu_00227878` | `func_00228378` | 53.6% |
| `snd/cmn/s3dlow` | `SND3dpos` | 99.6% |
| `snd/cmn/seffect` | `SNDI_fxbuslevel` | 99.8% |
| `_Unknown/tu_00228D18` | `SNDVOICEI_alloc` | 92.7% |
| `_Unknown/tu_00228D18` | `SNDVOICEI_free` | 93.8% |
| `_Unknown/tu_00228D18` | `iSNDpatchkey` | 97.5% |
| `_Unknown/tu_00228D18` | `SNDI_getb` | 82.5% |
| `_Unknown/tu_00228D18` | `SNDI_parsetimbre` | 96.8% |
| `_Unknown/tu_00228D18` | `SNDBANKI_playtimbre` | 87.2% |
| `_Unknown/tu_00228D18` | `SNDBANKI_playpatch` | 78.6% |
| `_Unknown/tu_00228D18` | `SNDI_patchtohdr` | 95.3% |
| `_Unknown/tu_00228D18` | `func_0022A770` | 40.9% |
| `_Unknown/tu_0022AB00` | `iSNDrandom` | 84.0% |
| `_Unknown/tu_0022AB00` | `SNDPLATFORM_outputcaps` | 85.1% |
| `_Unknown/tu_0022AB00` | `SNDPLATFORM_outputset` | 75.4% |
| `_Unknown/tu_0022B020` | `func_0022B020` | 75.0% |
| `_Unknown/tu_0022B020` | `func_0022B060` | 56.3% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_init` | 60.8% |
| `_Unknown/tu_0022B020` | `iSNDserve` | 79.6% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_stop` | 98.4% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_setpitch` | 87.6% |
| `_Unknown/tu_0022B020` | `func_0022BD38` | 95.6% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_setvol` | 82.8% |
| `_Unknown/tu_0022B020` | `SNDI_mutexfree` | 39.2% |
| `_Unknown/tu_0022B020` | `SNDI_mutexunlock` | 61.2% |
| `_Unknown/tu_0022B020` | `SNDI_mutexalloc` | 80.1% |
| `_Unknown/tu_0022B020` | `SNDI_mutexlock` | 67.6% |
| `_Unknown/tu_0022B020` | `func_0022C2A0` | 93.8% |
| `_Unknown/tu_0022B020` | `func_0022C368` | 95.6% |
| `_Unknown/tu_0022B020` | `func_0022C428` | 96.6% |
| `_Unknown/tu_0022B020` | `func_0022C520` | 95.6% |
| `_Unknown/tu_0022B020` | `func_0022C5E0` | 61.9% |
| `_Unknown/tu_0022B020` | `func_0022C620` | 56.4% |
| `_Unknown/tu_0022B020` | `func_0022C658` | 65.6% |
| `snd/ps2/snddrv` | `func_0022C6C0` | 99.8% |
| `snd/ps2/snddrv` | `func_0022C7A0` | 78.6% |
| `snd/ps2/snddrv` | `func_0022C878` | 95.3% |
| `snd/ps2/snddrv` | `SNDPLATFORM_set3dpos` | 72.2% |
| `snd/ps2/snddrv` | `SNDPLATFORM_playtimbre` | 86.9% |
| `snd/ps2/snddrv` | `func_0022CFF0` | 90.0% |
| `snd/ps2/snddrv` | `func_0022D150` | 84.4% |
| `snd/ps2/snddrv` | `func_0022D248` | 79.7% |
| `snd/ps2/snddrv` | `func_0022D3C8` | 63.5% |
| `snd/ps2/snddrv` | `SNDPLATFORM_memalloc` | 21.2% |
| `snd/ps2/snddrv` | `SNDPLATFORM_memfree` | 76.8% |
| `_Unknown/tu_0022D7D0` | `func_0022D7D0` | 5.4% |
| `_Unknown/tu_0022D7D0` | `func_0022D8C8` | 0.0% |
| `_Unknown/tu_0022DA10` | `SNDI_validrendermode` | 39.9% |
| `snd/cmn/smath64` | `iSNDmulu64` | 47.5% |
| `snd/cmn/smath64` | `iSNDdivu64` | 88.1% |
| `_Unknown/tu_0022DD50` | `SNDBANKI_alloc` | 57.8% |
| `snd/cmn/spktplay` | `SNDBANKI_getppatch` | 45.7% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_start` | 78.0% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_submit` | 71.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_get` | 85.6% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_overhead` | 61.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_create` | 64.6% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_submitspace` | 79.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_freeframes` | 85.0% |
| `snd/cmn/sfxlevel` | `SNDfxlevel` | 98.0% |
| `snd/cmn/sattrdef` | `SNDI_calcfxlevel` | 78.8% |
| `_Unknown/tu_0022EC28` | `SNDI_gettag` | 83.3% |
| `snd/mix/smixer` | `SNDMIXI_volramp` | 84.9% |
| `snd/mix/smixer` | `MIX_create` | 95.2% |
| `snd/mix/smixer` | `func_0022F290` | 91.0% |
| `snd/mix/smixer` | `MIX_reset` | 80.0% |
| `snd/mix/smixer` | `func_0022F4F8` | 99.1% |
| `snd/mix/smixer` | `MIX_playinit` | 88.3% |
| `snd/mix/smixer` | `MIX_stop` | 67.3% |
| `snd/mix/smixer` | `func_0022F8C8` | 78.1% |
| `snd/mix/smixer` | `func_0022F9C8` | 73.3% |
| `snd/mix/smixer` | `func_0022F9E0` | 95.2% |
| `snd/mix/smixptch` | `MIX_setpitch` | 57.4% |
| `_Unknown/tu_0022FF78` | `SFILTER_remove` | 54.0% |
| `snd/mix/sinitxa` | `func_00230130` | 96.1% |
| `snd/mix/supmutf` | `func_00230278` | 86.5% |
| `snd/mix/supmutf` | `func_002302E0` | 89.4% |
| `snd/mix/supmutlf` | `func_00230468` | 0.0% |
| `snd/mix/supf` | `func_00230678` | 98.4% |
| `snd/mix/suppf` | `func_00230890` | 83.3% |
| `snd/mix/suppf` | `func_00230908` | 43.7% |
| `_Unknown/tu_00230A30` | `func_00230A30` | 79.2% |
| `_Unknown/tu_00230A30` | `func_00230C58` | 74.4% |
| `_Unknown/tu_00230A30` | `func_00230CA8` | 85.3% |
| `_Unknown/tu_00230A30` | `func_00230F20` | 80.8% |
| `_Unknown/tu_00230A30` | `func_00231180` | 45.9% |
| `_Unknown/tu_00230A30` | `func_002311D0` | 92.0% |
| `_Unknown/tu_00230A30` | `func_00231478` | 89.4% |
| `_Unknown/tu_00230A30` | `func_00231500` | 56.2% |
| `_Unknown/tu_00230A30` | `func_00231580` | 12.8% |
| `_Unknown/tu_00231850` | `func_00231850` | 90.5% |
| `_Unknown/tu_00231850` | `func_00231CE0` | 95.4% |
| `_Unknown/tu_00231850` | `func_00231EF8` | 55.9% |
| `snd/extern/coda/ps2/lpcsynthesis` | `func_00232660` | 7.3% |
| `_Unknown/tu_00232A94` | `func_00232A94` | 0.0% |
| `_Unknown/tu_00232A94` | `func_00232B64` | 0.0% |
| `_Unknown/tu_00232A94` | `func_00232C08` | 86.7% |
| `_Unknown/tu_00232A94` | `func_00232D18` | 69.8% |
| `_Unknown/tu_00232A94` | `func_00232F68` | 89.5% |
| `_Unknown/tu_00232A94` | `func_00232F90` | 68.8% |
| `_Unknown/tu_00232A94` | `func_00233010` | 52.2% |
| `snd/mix/sfclip` | `func_002330E0` | 42.4% |
| `snd/mix/sfclip` | `func_00233270` | 90.4% |
| `_Unknown/tu_00233300` | `func_00233300` | 68.8% |
| `_Unknown/tu_00233300` | `func_00233800` | 95.8% |
| `_Unknown/tu_00233300` | `func_00233820` | 0.9% |
| `_Unknown/tu_00233918` | `func_00233918` | 50.8% |
| `_Unknown/tu_00233BE8` | `func_00233BE8` | 74.0% |
| `_Unknown/tu_00233BE8` | `func_00233C40` | 54.1% |
| `_Unknown/tu_00233BE8` | `func_00233CC8` | 23.7% |
| `_Unknown/tu_00233BE8` | `func_00233EF8` | 0.0% |
| `_Unknown/tu_00233BE8` | `func_00233F88` | 87.7% |
| `_Unknown/tu_00233BE8` | `func_00234168` | 96.2% |
| `_Unknown/tu_00233BE8` | `func_00234198` | 96.3% |
| `_Unknown/tu_00233BE8` | `func_00234218` | 94.7% |
| `realcore/std/cmn/ustrcore` | `USTR_ncompare` | 66.5% |
| `realcore/std/cmn/ustrcore` | `USTR_copycstr` | 68.3% |
| `realcore/std/cmn/ustrspf` | `USTR_format2` | 91.9% |
| `realcore/std/cmn/ustrspf` | `output_number` | 84.9% |
| `realcore/std/cmn/ustrspf` | `USTR_vsprintf` | 93.7% |
| `realcore/std/cmn/ustrspf` | `USTR_sprintf` | 68.9% |
| `realcore/std/cmn/locale` | `func_00234E80__FP17cUnknownTextTablei` | 92.5% |
| `realcore/system/ps2/inittmr` | `REAL__inittimer` | 80.6% |
| `realcore/system/ps2/inittmr` | `tmrint` | 18.2% |
| `realcore/file/cmn/hlafile` | `func_002356E0` | 86.8% |
| `realcore/file/cmn/hlafile` | `func_002357A8` | 74.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_init__Fii` | 77.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_restore__Fv` | 49.5% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_load__FPCci` | 84.6% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_loadat__FPCcPvi` | 92.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_read__FiiPvi` | 86.5% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_release__FiPPvPi` | 93.8% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_cancel__Fi` | 93.7% |
| `realcore/file/cmn/hlafile` | `func_002360E8` | 81.1% |
| `realcore/file/cmn/hlafile` | `func_002361D8` | 80.0% |
| `realcore/file/cmn/hlafile` | `func_002362A8` | 78.7% |
| `realcore/file/cmn/hlafile` | `REAL__unpacksize_wrapper_` | 42.4% |
| `realcore/file/cmn/hlafile` | `func_002365E8` | 42.4% |
| `realcore/file/cmn/hlsfile` | `loadfileatom` | 77.7% |
| `realcore/file/cmn/nsync` | `FILE_save` | 73.6% |
| `realcore/file/cmn/nsync` | `FILE_savez` | 73.6% |
| `realcore/file/cmn/nsync` | `loadfileatatom` | 98.1% |
| `realcore/file/cmn/nsync` | `scatterloadatom` | 88.7% |
| `realcore/file/cmn/nsync` | `func_00236FA0` | 85.3% |
| `realcore/file/cmn/nsync` | `func_00237148` | 82.4% |
| `realcore/file/cmn/nsync` | `func_00237278` | 82.4% |
| `realcore/file/cmn/nsync` | `func_00237528` | 90.8% |
| `realcore/file/ps2/filedev` | `FILEDEV_resolvename` | 80.3% |
| `realcore/file/ps2/filedev` | `FILEDEV_init` | 65.1% |
| `realcore/file/ps2/filedev` | `FILEDEV_open` | 80.8% |
| `realcore/file/ps2/filedev` | `FILEDEV_getsize` | 94.4% |
| `realcore/file/ps2/filesys` | `FILESYS_priorityop` | 86.5% |
| `realcore/file/ps2/filesys` | `func_00237C50` | 80.4% |
| `realcore/file/ps2/filesys` | `func_00237EB8` | 75.5% |
| `realcore/file/ps2/filesys` | `FILESYS_addbig` | 96.7% |
| `realcore/file/ps2/filesys` | `FILESYS_delbig` | 91.1% |
| `realcore/file/ps2/filesys` | `FILESYS_setcurrentpath` | 75.2% |
| `realcore/file/ps2/filesys` | `iFILESYS_ExecCommand` | 99.3% |
| `realcore/file/ps2/filesys` | `func_00238A38` | 81.3% |
| `realcore/file/ps2/filesys` | `FILESYS_init` | 15.7% |
| `realcore/file/ps2/filesys` | `FILESYS_initadr` | 17.7% |
| `realcore/file/ps2/filesys` | `func_00238DB8` | 54.9% |
| `realcore/file/ps2/filesys` | `FILESYS_completeop` | 3.1% |
| `realcore/file/ps2/filesys` | `FILESYS_read` | 88.8% |
| `realcore/file/ps2/filesys` | `iFILESYS_CommandCompleteCallback` | 89.8% |
| `realcore/file/ps2/filesys` | `func_002397B8` | 15.1% |
| `realcore/file/cmn/locatbig` | `BIG_locateentryz` | 88.5% |
| `realcore/file/cmn/locatbig` | `BIG_count` | 91.4% |
| `realcore/file/cmn/locatbig` | `BIG_locatemany` | 91.2% |
| `realcore/file/cmn/locatbig` | `BIG_typeofheader` | 80.8% |
| `realcore/file/cmn/locatbig` | `BIG_sizeofheader` | 91.4% |
| `realcore/file/cmn/syncfile` | `FILESYS_readsync` | 84.5% |
| `realcore/file/cmn/syncfile` | `FILESYS_writesync` | 84.5% |
| `realcore/file/cmn/syncfile` | `func_0023A3A8` | 90.9% |
| `mem/galloc` | `func_0023A428` | 17.5% |
| `mem/memalloc` | `REAL__MEM_alloc` | 83.1% |
| `mem/memalloc` | `REAL__MEM_free` | 86.9% |
| `mem/memclass` | `func_0023AB60` | 99.8% |
| `mem/memclass` | `MEM_initblock` | 80.8% |
| `mem/memclass` | `func_0023ACC8__FiPCcPviiiiiiiiPFv_i` | 77.8% |
| `mem/memclass` | `func_0023B070__Fv` | 81.1% |
| `mem/memclass` | `func_0023B0F0__Fi` | 81.1% |
| `mem/meminit` | `func_0023B1C8` | 77.1% |
| `mem/meminit` | `func_0023B2A0` | 99.8% |
| `mem/meminit` | `func_0023B328` | 84.1% |
| `mem/memvalid` | `func_0023B4D8` | 85.6% |
| `mem/memvalid` | `func_0023B638` | 80.5% |
| `mem/memvalid` | `func_0023B858` | 42.5% |
| `realcore/system/cmn/blkfill` | `func_0023B8C8` | 85.5% |
| `realcore/system/cmn/crc` | `func_0023B924` | 53.9% |
| `realcore/system/cmn/getm` | `func_0023B9EC` | 30.7% |
| `realcore/system/cmn/getm` | `func_0023BA54` | 68.8% |
| `realcore/system/cmn/getm` | `func_0023BA74` | 57.5% |
| `realcore/system/cmn/getm` | `func_0023BA9C` | 41.7% |
| `realcore/system/cmn/memcopy` | `MEM_copy` | 0.0% |
| `realcore/system/cmn/memfill` | `MEM_fill` | 0.0% |
| `realcore/system/cmn/radix` | `func_0023BD40` | 91.6% |
| `shape/cmn/locatshp` | `func_0023BFF0` | 56.4% |
| `shape/cmn/locatshp` | `func_0023C088` | 57.9% |
| `shape/cmn/locatshp` | `func_0023C11C` | 46.7% |
| `shape/cmn/shpsubs` | `SHAPE_pointer__FPvi` | 70.5% |
| `shape/cmn/shpsubs` | `SHAPE_name` | 3.4% |
| `realcore/file/cmn/stream` | `queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag` | 89.1% |
| `realcore/file/cmn/stream` | `startnextrequest__FP15STREAMHEADERtagi` | 98.7% |
| `realcore/file/cmn/stream` | `restartstream__FP15STREAMHEADERtagi` | 69.5% |
| `realcore/file/cmn/stream` | `STREAM_create` | 99.8% |
| `realcore/file/cmn/stream` | `STREAM_queuefile` | 97.0% |
| `realcore/file/cmn/stream` | `STREAM_cancelrequest` | 67.2% |
| `realcore/file/cmn/stream` | `STREAM_kill` | 96.5% |
| `realcore/file/cmn/stream` | `STREAM_get` | 97.1% |
| `realcore/file/cmn/stream` | `STREAM_setfilter` | 97.4% |
| `realcore/file/cmn/stream` | `STREAM_setpriority` | 99.2% |
| `realcore/file/cmn/stream` | `STREAM_queuemem` | 96.2% |
| `realcore/std/cmn/vsprintf` | `func_0023DD38` | 55.1% |
| `realcore/std/cmn/vsprintf` | `func_0023E498` | 68.9% |
| `realcore/system/cmn/systask` | `SYNCTASK_add` | 86.6% |
| `realcore/system/ps2/threads` | `THREAD_setpriority` | 79.0% |
| `realcore/system/ps2/threads` | `func_0023EA40` | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA48` | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA50` | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA58` | 0.0% |
| `realcore/codec/cmn/unbtree` | `func_0023F100` | 35.7% |
| `realcore/codec/cmn/undxt` | `func_0023F310` | 41.6% |
| `realcore/codec/cmn/unhuff` | `func_0023F678` | 16.8% |
| `lib/spch/spchevnt` | `iSPCH_FindEventSlot` | 90.2% |
| `lib/spch/spchevnt` | `iSPCH_AddEvent` | 89.0% |
| `lib/spch/spchevnt` | `iSPCH_ChooseEventSearch` | 97.9% |
| `lib/spch/spchevnt` | `iSPCH_ChooseEvent` | 81.0% |
| `lib/spch/spchevnt` | `SPCH_Choose` | 98.0% |
| `lib/spch/spchpick` | `iSPCH_MatchSample` | 75.8% |
| `lib/spch/spchpick` | `iSPCH_GetPhraseBank` | 73.9% |
| `lib/spch/spchpick` | `iSPCH_SampleExists` | 94.7% |
| `lib/spch/spchpick` | `iSPCH_SentenceGetChoices` | 90.3% |
| `lib/spch/spchpick` | `iSPCH_SentenceMakeChoice` | 80.2% |
| `lib/spch/spchpick` | `iSPCH_ConstantRuleSet` | 81.3% |
| `lib/spch/spchpick` | `iSPCH_MakeSampleRequests` | 99.5% |
| `lib/spch/spchpick` | `iSPCH_PlayChosen` | 84.2% |
| `lib/spch/spchpick` | `iSPCH_ChooseSentence` | 39.3% |
| `lib/spch/spchinit` | `SPCH_InitRuleCallbacks` | 79.7% |
| `lib/spch/spchinit` | `func_00242E28` | 71.1% |
| `lib/spch/spchbank` | `SPCH_InitBankMem` | 91.4% |
| `lib/spch/spchbank` | `iSPCH_TestSubBankBounds` | 83.7% |
| `lib/spch/spchbank` | `iSPCHBank_GetSampleTimeInQueue` | 96.2% |
| `lib/spch/spchbank` | `iSPCH_SetCycleBits` | 84.5% |
| `lib/spch/spchbank` | `SPCH_AddBank` | 95.3% |
| `lib/spch/spchrand` | `func_00243638` | 95.1% |

## Every function

In address order within each unit. Size is the retail function's, in bytes (with its alignment padding).

| Unit | Function | Size | Status |
|---|---|---|---|
| `ai/ai` | `func_00100130__3cAI` | 216 | MATCH |
| `ai/ai` | `func_00100208__3cAI` | 800 | 90.8% |
| `ai/ai` | `func_00100528__3cAIi` | 72 | MATCH |
| `ai/ai` | `func_00100570__3cAI` | 384 | MATCH |
| `ai/ai` | `func_001006F0__3cAIii` | 1088 | 94.7% |
| `ai/ai` | `func_00100B30__3cAI` | 136 | MATCH |
| `ai/ai` | `func_00100BB8__3cAI` | 456 | MATCH |
| `ai/ai` | `func_00100D80__3cAI` | 48 | MATCH |
| `ai/ai` | `func_00100DB0__3cAIi` | 176 | MATCH |
| `ai/ai` | `func_00100E60__3cAI` | 48 | MATCH |
| `ai/ai` | `func_00100E90__3cAIi` | 680 | 94.7% |
| `ai/ai` | `func_00101138__3cAI` | 96 | MATCH |
| `ai/ai` | `setAIState__3cAI8tAIState` | 64 | MATCH |
| `ai/ai` | `forceAIState__3cAI8tAIState` | 272 | MATCH |
| `ai/ai` | `update__3cAI` | 160 | MATCH |
| `ai/ai` | `writeToReplayFrame__3cAIP14cBxReplayFrame` | 48 | MATCH |
| `ai/ai` | `readFromReplayFrame__3cAIP14cBxReplayFrame` | 96 | MATCH |
| `ai/ai` | `func_00101418__3cAI` | 112 | MATCH |
| `ai/ai` | `func_00101488__3cAI` | 104 | MATCH |
| `ai/ai` | `func_001014F0__3cAIi` | 576 | 96.1% |
| `ai/ai` | `func_00101730__15cPreRaceHandlerR3cAI` | 232 | 44.7% |
| `ai/ai` | `func_00101818__15cPreRaceHandler` | 56 | MATCH |
| `ai/ai` | `OnGainState__15cPreRaceHandlerR3cAI` | 216 | MATCH |
| `ai/ai` | `OnUpdate__15cPreRaceHandlerR3cAI` | 1008 | 89.0% |
| `ai/ai` | `OnLoseState__15cPreRaceHandlerR3cAI` | 16 | MATCH |
| `ai/ai` | `func_00101D28__15cPreRaceHandlerR3cAI` | 96 | MATCH |
| `ai/ai` | `func_00101D88__15cPreRaceHandlerR3cAI` | 168 | 96.6% |
| `ai/ai` | `func_00101E30__15cPreRaceHandlerR3cAI` | 120 | MATCH |
| `ai/ai` | `func_00101EA8__15cPreRaceHandlerR3cAI` | 304 | 94.7% |
| `ai/ai` | `func_00101FD8__15cPreRaceHandlerR3cAI` | 192 | MATCH |
| `ai/ai` | `func_00102098__15cPreRaceHandlerR3cAI` | 56 | MATCH |
| `ai/ai` | `func_001020D0__15cPreRaceHandlerR3cAI` | 192 | MATCH |
| `ai/ai` | `OnGainState__17cStartRaceHandlerR3cAI` | 104 | MATCH |
| `ai/ai` | `OnUpdate__17cStartRaceHandlerR3cAI` | 48 | MATCH |
| `ai/ai` | `OnLoseState__17cStartRaceHandlerR3cAI` | 88 | MATCH |
| `ai/ai` | `OnGainState__17cCountdownHandlerR3cAI` | 216 | MATCH |
| `ai/ai` | `OnUpdate__17cCountdownHandlerR3cAI` | 304 | MATCH |
| `ai/ai` | `OnLoseState__17cCountdownHandlerR3cAI` | 8 | MATCH |
| `ai/ai` | `OnGainState__12cRaceHandlerR3cAI` | 224 | MATCH |
| `ai/ai` | `OnUpdate__12cRaceHandlerR3cAI` | 520 | 93.6% |
| `ai/ai` | `func_00102778__3cAI` | 336 | MATCH |
| `ai/ai` | `func_001028C8__3cAI` | 16 | MATCH |
| `ai/ai` | `func_001028D8__3cAI` | 16 | MATCH |
| `ai/ai` | `func_001028E8__3cAI` | 16 | MATCH |
| `ai/ai` | `func_001028F8__3cAI` | 16 | MATCH |
| `ai/ai` | `func_00102908__15cEndRaceHandlerR3cAI` | 232 | 88.8% |
| `ai/ai` | `func_001029F0__15cEndRaceHandlerR3cAI` | 88 | MATCH |
| `ai/ai` | `func_00102A48__15cEndRaceHandlerR3cAI` | 88 | MATCH |
| `ai/ai` | `func_00102AA0__15cEndRaceHandlerR3cAI` | 88 | MATCH |
| `ai/ai` | `func_00102AF8__15cEndRaceHandlerR3cAI` | 136 | MATCH |
| `ai/ai` | `OnGainState__15cEndRaceHandlerR3cAI` | 896 | 86.8% |
| `ai/ai` | `OnUpdate__15cEndRaceHandlerR3cAI` | 712 | 98.4% |
| `ai/ai` | `OnLoseState__15cEndRaceHandlerR3cAI` | 16 | MATCH |
| `ai/ai` | `update__6cPreAI` | 104 | MATCH |
| `ai/ai` | `update__7cPostAI` | 144 | MATCH |
| `ai/ai` | `func_001032D0__7cPostAI` | 192 | 85.0% |
| `ai/ai` | `func_00103390__3cAI` | 24 | MATCH |
| `ai/ai` | `_GLOBAL_$I$_$_6cPreAI` | 232 | MATCH |
| `ai/ai` | `_$_7cPostAI` | 24 | MATCH |
| `ai/ai` | `__7cPostAIi` | 56 | MATCH |
| `ai/ai` | `_$_6cPreAI` | 24 | MATCH |
| `ai/ai` | `__6cPreAIi` | 56 | MATCH |
| `ai/ai` | `func_00103530__3cAI` | 24 | MATCH |
| `ai/ai` | `func_00103548__3cAI` | 24 | MATCH |
| `ai/ai` | `func_00103560__3cAI` | 16 | MATCH |
| `ai/ai` | `func_00103570__3cAI` | 16 | MATCH |
| `ai/ai` | `func_00103580__3cAI` | 24 | MATCH |
| `ai/ai` | `func_00103598__3cAI` | 8 | MATCH |
| `ai/ai` | `func_001035A0__3cAI` | 8 | MATCH |
| `ai/ai` | `func_001035A8__3cAI` | 8 | MATCH |
| `ai/ai` | `func_001035B0__3cAI` | 8 | MATCH |
| `ai/ai` | `__3cAIi` | 200 | MATCH |
| `ai/ai` | `_$_3cAI` | 104 | MATCH |
| `ai/ai` | `func_001036E8` | 8 | MATCH |
| `ai/ai` | `func_001036F0__5cGame` | 16 | MATCH |
| `ai/ai` | `func_00103700__5cGame` | 16 | MATCH |
| `ai/ai` | `__builtin_vec_delete` | 104 | MATCH |
| `ai/ai` | `__builtin_delete` | 104 | MATCH |
| `_Unknown/tu_001037E0` | `OnUpdate__21cReplayEndRaceHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_001037E0` | `OnGainState__21cReplayEndRaceHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_001037E0` | `func_001037F0` | 1480 | 91.6% |
| `_Unknown/tu_001037E0` | `func_00103DB8__15cEndRaceHandlerR3cAI` | 64 | MATCH |
| `_Unknown/tu_001037E0` | `func_00103DF8` | 456 | MATCH |
| `_Unknown/tu_001037E0` | `_GLOBAL_$I$OnUpdate__21cReplayEndRaceHandlerR3cAI` | 88 | MATCH |
| `ai/aiworld` | `func_00104018__FP8cAIWorld` | 8 | MATCH |
| `ai/aiworld` | `func_00104020__FP8cAIWorld` | 40 | MATCH |
| `ai/aiworld` | `func_00104048__FP8cAIWorld` | 8 | MATCH |
| `ai/aiworld` | `func_00104050__8cAIWorld` | 56 | MATCH |
| `ai/aiworld` | `update__8cAIWorld` | 392 | 75.9% |
| `ai/aiworld` | `func_00104210__FP8cAIWorld` | 520 | MATCH |
| `ai/aiworld` | `func_00104418__8cAIWorldRC6t4vect` | 392 | 77.3% |
| `ai/aiworld` | `func_001045A0__8cAIWorld` | 56 | MATCH |
| `ai/aiworld` | `func_001045D8__8cAIWorld` | 168 | MATCH |
| `ai/aiworld` | `func_00104680__8cAIWorld` | 128 | MATCH |
| `ai/aiworld` | `func_00104700__8cAIWorldi` | 176 | MATCH |
| `ai/aiworld` | `writeToReplayFrame__8cAIWorldP14cBxReplayFrame` | 24 | MATCH |
| `ai/aiworld` | `readFromReplayFrame__8cAIWorldP14cBxReplayFrame` | 256 | MATCH |
| `ai/aiworld` | `_GLOBAL_$I$_$_8cAIWorld` | 88 | MATCH |
| `ai/aiworld` | `func_00104920__FP8cAIWorld` | 8 | MATCH |
| `ai/aiworld` | `_$_8cAIWorld` | 24 | MATCH |
| `ai/aiworld` | `__8cAIWorldi` | 56 | MATCH |
| `_Unknown/tu_00104978` | `func_00104978` | 568 | MATCH |
| `_Unknown/tu_00104978` | `_GLOBAL_$I$func_00104978` | 88 | MATCH |
| `ai/boarder` | `__8cBoarder` | 792 | 98.6% |
| `ai/boarder` | `_$_8cBoarder` | 136 | MATCH |
| `ai/boarder` | `func_00104FA8__8cBoarder` | 168 | MATCH |
| `ai/boarder` | `func_00105050__8cBoarderiP15tAIUnknownEntry` | 160 | 84.5% |
| `ai/boarder` | `func_001050F0__8cBoarder` | 1288 | 90.2% |
| `ai/boarder` | `func_001055F8__8cBoarder` | 160 | MATCH |
| `ai/boarder` | `func_00105698` | 312 | MATCH |
| `ai/boarder` | `func_001057D0__8cBoarder` | 88 | MATCH |
| `ai/boarder` | `func_00105828__8cBoarder` | 72 | MATCH |
| `ai/boarder` | `update__8cBoarder` | 2312 | 99.0% |
| `ai/boarder` | `writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame` | 504 | 85.4% |
| `ai/boarder` | `readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame` | 520 | 84.7% |
| `ai/boarder` | `func_00106578__8cBoarderP10cEventPathP7cAIPath` | 48 | MATCH |
| `ai/boarder` | `func_001065A8__8cBoarder` | 512 | MATCH |
| `ai/boarder` | `func_001067A8__8cBoarder` | 696 | MATCH |
| `ai/boarder` | `func_00106A60__8cBoarderi` | 576 | MATCH |
| `ai/boarder` | `func_00106CA0__8cBoarderi` | 976 | MATCH |
| `ai/boarder` | `func_00107070__8cBoarderf` | 384 | MATCH |
| `ai/boarder` | `func_001071F0__8cBoarderf` | 344 | MATCH |
| `ai/boarder` | `func_00107348__8cBoarderff` | 192 | MATCH |
| `ai/boarder` | `func_00107408__8cBoarderffi` | 912 | 97.6% |
| `ai/boarder` | `func_00107798__8cBoarderP14tPathEventNode` | 680 | MATCH |
| `ai/boarder` | `func_00107A40__8cBoarderRC8t4VectorT1T1` | 16 | MATCH |
| `ai/boarder` | `func_00107A50__8cBoarderf` | 8 | MATCH |
| `ai/boarder` | `func_00107A58__8cBoarder` | 16 | MATCH |
| `ai/boarder` | `func_00107A68__8cBoarder` | 32 | MATCH |
| `ai/boarder` | `func_00107A88__8cBoarderi` | 104 | MATCH |
| `ai/boarder` | `func_00107AF0__8cBoarderi` | 216 | 76.9% |
| `ai/boarder` | `func_00107BC8__8cBoarderi` | 152 | MATCH |
| `ai/boarder` | `func_00107C60__8cBoarder` | 32 | MATCH |
| `ai/boarder` | `func_00107C80__8cBoarder` | 48 | MATCH |
| `ai/boarder` | `func_00107CB0__8cBoarderf` | 264 | MATCH |
| `ai/boarder` | `func_00107DB8__8cBoarder` | 128 | MATCH |
| `ai/boarder` | `__15cBoarderHandleris` | 4464 | MATCH |
| `ai/boarder` | `func_00108FA8__15cBoarderHandleri` | 104 | MATCH |
| `ai/boarder` | `func_00109010__15cBoarderHandleri` | 88 | MATCH |
| `ai/boarder` | `func_00109068__15cBoarderHandleri` | 96 | MATCH |
| `ai/boarder` | `func_001090C8__15cBoarderHandler` | 104 | MATCH |
| `ai/boarder` | `func_00109130__15cBoarderHandleri` | 104 | MATCH |
| `ai/boarder` | `func_00109198__15cBoarderHandleri` | 168 | MATCH |
| `ai/boarder` | `func_00109240__15cBoarderHandleri` | 184 | MATCH |
| `ai/boarder` | `func_001092F8__15cBoarderHandlerRC11tControlCmd` | 240 | MATCH |
| `ai/boarder` | `func_001093E8__8cBoarder` | 56 | MATCH |
| `ai/boarder` | `func_00109420__8cBoarder` | 40 | MATCH |
| `ai/boarder` | `func_00109448__8cBoarderRC8t4VectorT1iff` | 1384 | 98.3% |
| `ai/boarder` | `func_001099B0__8cBoarderf` | 64 | MATCH |
| `ai/boarder` | `func_001099F0__8cBoarderbb` | 608 | MATCH |
| `ai/boarder` | `func_00109C50__8cBoarder` | 112 | MATCH |
| `ai/boarder` | `func_00109CC0__8cBoarder` | 96 | MATCH |
| `ai/boarder` | `func_00109D20__8cBoarderPc` | 8 | MATCH |
| `ai/boarder` | `func_00109D28__8cBoarder` | 128 | 81.4% |
| `ai/boarder` | `func_00109DA8__8cBoarder` | 648 | 95.7% |
| `ai/boarder` | `func_0010A030__8cBoarder` | 88 | MATCH |
| `ai/boarder` | `func_0010A088__8cBoarderPC11tRiderFrame` | 120 | MATCH |
| `ai/boarder` | `func_0010A100__8cBoarder` | 80 | MATCH |
| `ai/boarder` | `func_0010A150__8cBoarder` | 104 | MATCH |
| `ai/boarder` | `func_0010A1B8__8cBoarder` | 264 | 82.4% |
| `ai/boarder` | `func_0010A2C0__8cBoarderPfT1` | 2288 | 90.3% |
| `ai/boarder` | `func_0010ABB0__8cBoarderi` | 96 | MATCH |
| `ai/boarder` | `func_0010AC10__8cBoarderf` | 152 | MATCH |
| `ai/boarder` | `func_0010ACA8__8cBoarderi` | 352 | MATCH |
| `ai/boarder` | `func_0010AE08__8cBoarderf` | 112 | MATCH |
| `ai/boarder` | `func_0010AE78__8cBoarderf` | 32 | MATCH |
| `ai/boarder` | `func_0010AE98__8cBoarderf` | 40 | MATCH |
| `ai/boarder` | `func_0010AEC0__8cBoarderf` | 48 | MATCH |
| `ai/boarder` | `func_0010AEF0__8cBoarder` | 24 | MATCH |
| `ai/boarder` | `func_0010AF08__8cBoarder` | 40 | MATCH |
| `ai/boarder` | `func_0010AF30__8cBoarder` | 40 | MATCH |
| `ai/boarder` | `func_0010AF58__8cBoarder` | 32 | MATCH |
| `ai/boarder` | `func_0010AF78__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010AF80__8cBoarder` | 64 | MATCH |
| `ai/boarder` | `func_0010AFC0__8cBoarder` | 384 | MATCH |
| `ai/boarder` | `func_0010B140__8cBoarder` | 176 | MATCH |
| `ai/boarder` | `func_0010B1F0__8cBoarder` | 88 | MATCH |
| `ai/boarder` | `_GLOBAL_$I$D_002C5F00` | 232 | 64.1% |
| `ai/boarder` | `func_0010B330__8cBoarderi` | 16 | MATCH |
| `ai/boarder` | `func_0010B340__8cBoarderi` | 16 | MATCH |
| `ai/boarder` | `update__15cBoarderHandler` | 8 | MATCH |
| `ai/boarder` | `func_0010B358__15cBoarderHandler` | 8 | MATCH |
| `ai/boarder` | `_$_15cBoarderHandler` | 4024 | MATCH |
| `ai/boarder` | `_$_22cWipeOutRecoverControl` | 208 | MATCH |
| `ai/boarder` | `_$_15cWipeOutControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cUnknown7E0Control` | 208 | MATCH |
| `ai/boarder` | `_$_20cGetupFromSitControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cSitAndWaitControl` | 208 | MATCH |
| `ai/boarder` | `_$_12cSpinControl` | 208 | MATCH |
| `ai/boarder` | `_$_17cRailSlideControl` | 208 | MATCH |
| `ai/boarder` | `_$_15cPrewindControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cNaturalAirControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cLandNormalControl` | 208 | MATCH |
| `ai/boarder` | `_$_16cLandHardControl` | 208 | MATCH |
| `ai/boarder` | `_$_12cJumpControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cGateLaunchControl` | 208 | MATCH |
| `ai/boarder` | `_$_22cGateAnticipateControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cLessonWaitControl` | 208 | MATCH |
| `ai/boarder` | `_$_17cGate2BaseControl` | 208 | MATCH |
| `ai/boarder` | `_$_17cResetWaitControl` | 208 | MATCH |
| `ai/boarder` | `_$_18cFinishLineControl` | 208 | MATCH |
| `ai/boarder` | `_$_19cFakieCruiseControl` | 208 | MATCH |
| `ai/boarder` | `_$_19cChangeFakieControl` | 208 | MATCH |
| `ai/boarder` | `_$_14cCruiseControl` | 208 | MATCH |
| `ai/boarder` | `_$_12cBumpControl` | 208 | MATCH |
| `ai/boarder` | `_$_12cVoidControl` | 208 | MATCH |
| `ai/boarder` | `_$_21cWipeOutRecoverMotion` | 208 | MATCH |
| `ai/boarder` | `_$_14cWipeOutMotion` | 208 | MATCH |
| `ai/boarder` | `_$_13cStaticMotion` | 208 | MATCH |
| `ai/boarder` | `_$_16cRailSlideMotion` | 208 | MATCH |
| `ai/boarder` | `_$_13cGroundMotion` | 208 | MATCH |
| `ai/boarder` | `_$_10cAirMotion` | 208 | MATCH |
| `ai/boarder` | `func_0010DAA8__FPvPC16tAIUnknownMotionP16tAIUnknownMotion` | 136 | 93.4% |
| `ai/boarder` | `func_0010DB30__8cBoarderi` | 40 | MATCH |
| `ai/boarder` | `func_0010DB58__8cBoarderffUc` | 40 | MATCH |
| `ai/boarder` | `func_0010DB80__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DB88__8cBoarderi` | 8 | MATCH |
| `ai/boarder` | `func_0010DB90__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DB98__8cBoarderf` | 8 | MATCH |
| `ai/boarder` | `func_0010DBA0__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DBA8__8cBoarderRC8t4Vector` | 120 | MATCH |
| `ai/boarder` | `func_0010DC20__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DC28__8cBoarderi` | 8 | MATCH |
| `ai/boarder` | `func_0010DC30__8cBoarder` | 16 | MATCH |
| `ai/boarder` | `func_0010DC40__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DC48__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DC50__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DC58__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DC60__8cBoarderP14tComputerInput` | 8 | MATCH |
| `ai/boarder` | `func_0010DC68__8cBoarder` | 16 | MATCH |
| `ai/boarder` | `func_0010DC78__8cBoarder` | 16 | MATCH |
| `ai/boarder` | `func_0010DC88__8cBoarder` | 24 | MATCH |
| `ai/boarder` | `func_0010DCA0__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `func_0010DCA8__8cBoarder` | 16 | MATCH |
| `ai/boarder` | `func_0010DCB8__8cBoarder` | 8 | MATCH |
| `ai/boarder` | `__13cBoarderState` | 184 | MATCH |
| `ai/boarder` | `func_0010DD78__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `func_0010DD80__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `func_0010DD88__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `func_0010DD90__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `func_0010DD98__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `func_0010DDA0__13cBoarderCache` | 8 | MATCH |
| `ai/boarder` | `_$_13cBoarderCache` | 40 | MATCH |
| `ai/boarder` | `func_0010DDD0__14tAIUnknownCell` | 32 | MATCH |
| `ai/boarder` | `func_0010DDF0__14cBroadPhaseBoxP6t4vect` | 8 | MATCH |
| `ai/boarder` | `_$_14cAIUnknown5820` | 32 | MATCH |
| `ai/boarder` | `_$_13cAirPredictor` | 32 | MATCH |
| `ai/boarder` | `func_0010DE38__14cUnknown10DE38` | 8 | MATCH |
| `ai/boarder` | `func_0010DE40__14cUnknown10DE38` | 8 | MATCH |
| `ai/boarder` | `func_0010DE48__14cUnknown10DE38` | 8 | MATCH |
| `ai/boarder` | `func_0010DE50__14cUnknown10DE38` | 8 | MATCH |
| `ai/boarder` | `func_0010DE58` | 672 | MATCH |
| `ai/boarder` | `func_0010E0F8__14tUnknown10E0F8` | 80 | MATCH |
| `ai/boarder` | `func_0010E148__13tBoarderValuef` | 16 | MATCH |
| `ai/boarder` | `func_0010E158__5tquatffff` | 24 | MATCH |
| `ai/boarder` | `func_0010E170__FPv` | 104 | MATCH |
| `_Unknown/tu_0010E1D8` | `__13cAirPredictor` | 48 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E208__13cAirPredictor` | 88 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E260__13cAirPredictor` | 904 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E5E8__13cAirPredictor` | 48 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E618__13cAirPredictor` | 8 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E620__13cAirPredictorP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0010E1D8` | `func_0010E648__13cAirPredictorP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0010E1D8` | `_GLOBAL_$I$__13cAirPredictor` | 88 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_0010E6D8__8cBoarder` | 1904 | 97.0% |
| `_Unknown/tu_0010E6D8` | `func_0010EE48__8cBoarderP8cBoarderP14tAIUnknownSlotRC8t4Vectorf` | 1072 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_0010F278__8cBoarderRC8t4Vectori` | 608 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_0010F4D8__8cBoarder` | 1880 | 84.8% |
| `_Unknown/tu_0010E6D8` | `func_0010FC30__8cBoarderRC14tIntersectInfo` | 536 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_0010FE48__8cBoarderP15tInstanceRecordRC11tRiderFrameRC14tIntersectInfof` | 656 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_001100D8__8cBoarderRC8t4Vector` | 112 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_00110148__8cBoarder` | 2040 | 95.3% |
| `_Unknown/tu_0010E6D8` | `func_00110940__8cBoarder` | 880 | 96.9% |
| `_Unknown/tu_0010E6D8` | `func_00110CB0__8cBoarderRC11tRiderFrameRC8t4Vectorf` | 424 | 97.8% |
| `_Unknown/tu_0010E6D8` | `func_00110E58__8cBoarder` | 80 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_00110EA8__8cBoarderRC8t4Vector` | 264 | MATCH |
| `_Unknown/tu_0010E6D8` | `_GLOBAL_$I$func_0010E6D8__8cBoarder` | 232 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_00111098__15cBroadPhasePairP14cBroadPhaseBox` | 32 | MATCH |
| `_Unknown/tu_0010E6D8` | `func_001110B8__14cUnknown151980f` | 8 | MATCH |
| `_Unknown/tu_0010E6D8` | `__ml__FRC8t4Vectorf` | 48 | MATCH |
| `_Unknown/tu_001110F0` | `func_001110F0__8cBoarderf` | 256 | 93.7% |
| `_Unknown/tu_001110F0` | `func_001111F0__8cBoarderf` | 88 | 86.3% |
| `_Unknown/tu_001110F0` | `func_00111248__8cBoarderff` | 176 | MATCH |
| `_Unknown/tu_001110F0` | `func_001112F8__8cBoarderf` | 104 | MATCH |
| `_Unknown/tu_001110F0` | `func_00111360__8cBoarderf` | 416 | 97.1% |
| `_Unknown/tu_001110F0` | `func_00111500__8cBoarder` | 368 | 95.8% |
| `_Unknown/tu_001110F0` | `func_00111670__8cBoarderii` | 1160 | 97.1% |
| `_Unknown/tu_001110F0` | `func_00111AF8__8cBoarderii` | 288 | MATCH |
| `_Unknown/tu_001110F0` | `func_00111C18__8cBoarder` | 280 | MATCH |
| `_Unknown/tu_001110F0` | `func_00111D30__8cBoarder` | 240 | 85.1% |
| `_Unknown/tu_001110F0` | `func_00111E20__8cBoarder` | 120 | MATCH |
| `_Unknown/tu_001110F0` | `func_00111E98__8cBoarder` | 160 | MATCH |
| `_Unknown/tu_001110F0` | `_GLOBAL_$I$func_001110F0__8cBoarderf` | 88 | MATCH |
| `_Unknown/tu_001110F0` | `func_00111F90__14cUnknown151980i` | 8 | MATCH |
| `_Unknown/tu_00111F98` | `func_00111F98__8cBoarder` | 112 | MATCH |
| `_Unknown/tu_00111F98` | `func_00112008__8cBoarderf` | 1288 | 96.5% |
| `_Unknown/tu_00111F98` | `func_00112510__FRC8t4VectorT0` | 216 | MATCH |
| `_Unknown/tu_00111F98` | `func_001125E8__8cBoarder` | 920 | MATCH |
| `_Unknown/tu_00111F98` | `func_00112980__8cBoarder` | 104 | MATCH |
| `_Unknown/tu_00111F98` | `func_001129E8__8cBoarderRC8t4Vectorf` | 496 | MATCH |
| `_Unknown/tu_00111F98` | `func_00112BD8__8cBoarder` | 1128 | MATCH |
| `_Unknown/tu_00111F98` | `func_00113040__8cBoarder` | 320 | MATCH |
| `_Unknown/tu_00111F98` | `func_00113180__8cBoarder` | 4336 | 72.6% |
| `_Unknown/tu_00111F98` | `func_00114270__8cBoarderR8t4Matrixf` | 1624 | 66.4% |
| `_Unknown/tu_00111F98` | `func_001148C8__8cBoarderfR8t4VectorT2` | 1712 | MATCH |
| `_Unknown/tu_00111F98` | `func_00114F78__8cBoarderRC8t4VectorRfT2` | 912 | MATCH |
| `_Unknown/tu_00111F98` | `func_00115308__8cBoarder` | 192 | 88.8% |
| `_Unknown/tu_00111F98` | `_GLOBAL_$I$func_00111F98__8cBoarder` | 88 | MATCH |
| `_Unknown/tu_00111F98` | `func_00115420__14cUnknown151980f` | 8 | MATCH |
| `_Unknown/tu_00111F98` | `func_00115428__5tquatffff` | 24 | MATCH |
| `ai/boarderrender` | `__21cAIUnknown3E0PartA320` | 152 | MATCH |
| `ai/boarderrender` | `func_001154D8__21cAIUnknown3E0PartA320` | 24 | MATCH |
| `ai/boarderrender` | `func_001154F0__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3fff` | 768 | MATCH |
| `ai/boarderrender` | `func_001157F0__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3T3fff` | 752 | MATCH |
| `ai/boarderrender` | `func_00115AE0__21cAIUnknown3E0PartA320P8cBoarderRC8t4VectorT2T2` | 1256 | 99.3% |
| `ai/boarderrender` | `func_00115FC8__21cAIUnknown3E0PartA320P8cBoarderf` | 944 | 97.1% |
| `ai/boarderrender` | `func_00116378__21cAIUnknown3E0PartA320P8cBoarder` | 1320 | 96.1% |
| `ai/boarderrender` | `func_001168A0__21cAIUnknown3E0PartA320PC16tBoardSprayStripif` | 392 | MATCH |
| `ai/boarderrender` | `func_00116A28__21cAIUnknown3E0PartA320` | 1584 | 92.9% |
| `ai/boarderrender` | `__21cAIUnknown3E0Part99B0` | 120 | MATCH |
| `ai/boarderrender` | `func_001170D0__21cAIUnknown3E0Part99B0` | 56 | MATCH |
| `ai/boarderrender` | `func_00117108__21cAIUnknown3E0Part99B0P8cBoarderRC8t4VectorT2T2` | 208 | MATCH |
| `ai/boarderrender` | `func_001171D8__21cAIUnknown3E0Part99B0P8cBoarderf` | 520 | MATCH |
| `ai/boarderrender` | `func_001173E0__21cAIUnknown3E0Part99B0RC20tBoarderRenderVectorRC8t4VectorT2T2f` | 936 | MATCH |
| `ai/boarderrender` | `func_00117788__21cAIUnknown3E0Part99B0P8cBoarder` | 456 | MATCH |
| `ai/boarderrender` | `func_00117950__21cAIUnknown3E0Part99B0` | 592 | 94.3% |
| `ai/boarderrender` | `__18cAIUnknown3E0Part0` | 112 | MATCH |
| `ai/boarderrender` | `_$_18cAIUnknown3E0Part0` | 32 | MATCH |
| `ai/boarderrender` | `func_00117C30__18cAIUnknown3E0Part0` | 16 | MATCH |
| `ai/boarderrender` | `func_00117C40__18cAIUnknown3E0Part0P8cBoarder` | 1200 | 96.7% |
| `ai/boarderrender` | `func_001180F0__18cAIUnknown3E0Part0` | 560 | 93.5% |
| `ai/boarderrender` | `__21cAIUnknown3E0PartB600` | 112 | MATCH |
| `ai/boarderrender` | `_$_21cAIUnknown3E0PartB600` | 32 | MATCH |
| `ai/boarderrender` | `func_001183B0__21cAIUnknown3E0PartB600` | 16 | MATCH |
| `ai/boarderrender` | `func_001183C0__21cAIUnknown3E0PartB600P8cBoarder` | 1512 | 95.1% |
| `ai/boarderrender` | `func_001189A8__21cAIUnknown3E0PartB600` | 688 | 95.3% |
| `ai/boarderrender` | `__21cAIUnknown3E0Part1C20` | 152 | MATCH |
| `ai/boarderrender` | `func_00118CF0__21cAIUnknown3E0Part1C20` | 24 | MATCH |
| `ai/boarderrender` | `func_00118D08__21cAIUnknown3E0Part1C20P8cBoarder` | 1888 | 89.0% |
| `ai/boarderrender` | `func_00119468__21cAIUnknown3E0Part1C20RC8t4VectorT1T1T1ff` | 648 | MATCH |
| `ai/boarderrender` | `func_001196F0__21cAIUnknown3E0Part1C20RC20tBoarderRenderVectori` | 488 | 98.9% |
| `ai/boarderrender` | `func_001198D8__21cAIUnknown3E0Part1C20` | 1216 | 98.8% |
| `ai/boarderrender` | `__21cAIUnknown3E0Part4B60` | 80 | MATCH |
| `ai/boarderrender` | `func_00119DE8__21cAIUnknown3E0Part4B60` | 80 | MATCH |
| `ai/boarderrender` | `func_00119E38__21cAIUnknown3E0Part4B60P8cBoarder` | 4216 | 90.2% |
| `ai/boarderrender` | `func_0011AEB0__21cAIUnknown3E0Part4B60` | 336 | MATCH |
| `ai/boarderrender` | `__21cAIUnknown3E0Part8020` | 80 | MATCH |
| `ai/boarderrender` | `func_0011B050__21cAIUnknown3E0Part8020` | 160 | 87.6% |
| `ai/boarderrender` | `func_0011B0F0__21cAIUnknown3E0Part8020P15cBoarderHandlerRC8t4Vector` | 144 | 83.9% |
| `ai/boarderrender` | `func_0011B180__21cAIUnknown3E0Part8020P8cBoarder` | 2992 | 98.6% |
| `ai/boarderrender` | `func_0011BD30__21cAIUnknown3E0Part8020` | 344 | MATCH |
| `ai/boarderrender` | `func_0011BE88__21cAIUnknown3E0Part8020i` | 1128 | MATCH |
| `ai/boarderrender` | `__13cAIUnknown3E4` | 136 | MATCH |
| `ai/boarderrender` | `func_0011C378__13cAIUnknown3E4` | 136 | MATCH |
| `ai/boarderrender` | `func_0011C400__13cAIUnknown3E4P8cBoarder` | 752 | MATCH |
| `ai/boarderrender` | `func_0011C6F0__13cAIUnknown3E4` | 1568 | 91.0% |
| `ai/boarderrender` | `func_0011CD10__13cAIUnknown3E0P8cBoarder` | 176 | MATCH |
| `ai/boarderrender` | `func_0011CDC0__13cAIUnknown3E0` | 136 | MATCH |
| `ai/boarderrender` | `func_0011CE48__13cAIUnknown3E0` | 88 | MATCH |
| `ai/boarderrender` | `func_0011CEA0__13cAIUnknown3E0P8cBoarderRC8t4VectorT2T2` | 16 | MATCH |
| `ai/boarderrender` | `func_0011CEB0__13cAIUnknown3E0P8cBoarderf` | 16 | MATCH |
| `ai/boarderrender` | `__14cBoarderRenderi` | 736 | 96.8% |
| `ai/boarderrender` | `_$_14cBoarderRender` | 264 | MATCH |
| `ai/boarderrender` | `update__14cBoarderRender` | 1976 | 79.0% |
| `ai/boarderrender` | `func_0011DA60__14cBoarderRender` | 424 | MATCH |
| `ai/boarderrender` | `func_0011DC08__14cBoarderRender` | 536 | 86.4% |
| `ai/boarderrender` | `func_0011DE20__14cBoarderRender` | 328 | 96.9% |
| `ai/boarderrender` | `func_0011DF68__15cBoarderHandler` | 2368 | 87.6% |
| `ai/boarderrender` | `func_0011E8A8__14cBoarderRenderP20tBoarderRenderMatrix` | 600 | 62.8% |
| `ai/boarderrender` | `func_0011EB00__14cBoarderRenderP20tBoarderRenderMatrix` | 88 | MATCH |
| `ai/boarderrender` | `func_0011EB58__15cBoarderHandlerRC8t4VectorT1T1` | 32 | MATCH |
| `ai/boarderrender` | `func_0011EB78__15cBoarderHandlerf` | 16 | MATCH |
| `ai/boarderrender` | `func_0011EB88__FP15cBoarderHandler` | 64 | MATCH |
| `ai/boarderrender` | `_GLOBAL_$I$__21cAIUnknown3E0PartA320` | 120 | MATCH |
| `ai/boarderrender` | `_$_13cAIUnknown3E0` | 104 | MATCH |
| `ai/boarderrender` | `func_0011ECA8__14cUnknown295E90` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ECB8__14cUnknown295E90iRC5tARGB` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ECC8__14cUnknown295E90i` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ECD8__14cUnknown295E90ii` | 32 | MATCH |
| `ai/boarderrender` | `func_0011ECF8__14cUnknown295E90i` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED08__14cUnknown295E90ii` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED18__14cUnknown295E90i` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED28__14cUnknown295E90iif` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED38__14cUnknown295E90i` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED48__14cUnknown295E90i` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED58__14cUnknown295E90iPC9tBxVertexi` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED68__14cUnknown295E90iPC9tBxVertexi` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED78__14cUnknown295E90RC8t4VectorRC8t2VectorT2T2RC5tARGB` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED88__14cUnknown295E90RC16tParticleEmitter` | 16 | MATCH |
| `ai/boarderrender` | `func_0011ED98__15cBoarderHandleri` | 16 | MATCH |
| `ai/boarderrender` | `func_0011EDA8__15cBoarderHandleri` | 16 | MATCH |
| `ai/boarderrender` | `func_0011EDB8__15cBoarderHandler` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EDC0__15cBoarderHandler` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EDC8__15cBoarderHandler` | 32 | MATCH |
| `ai/boarderrender` | `func_0011EDE8__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EDF0__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EDF8__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EE00__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EE08__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EE10__Fv` | 8 | MATCH |
| `ai/boarderrender` | `func_0011EE18__13tBoarderValuef` | 16 | MATCH |
| `ai/boarderrender` | `func_0011EE28` | 48 | MATCH |
| `ai/boarderrender` | `__dv__C6t3vectf` | 48 | MATCH |
| `ai/boarderrender` | `__ml__C6t3vectRC6t3vect` | 48 | MATCH |
| `ai/boarderrender` | `func_0011EEB8__FPv` | 104 | MATCH |
| `_Unknown/tu_0011EF20` | `calcTilt__9cComputerRC6t4vect` | 232 | 99.7% |
| `_Unknown/tu_0011EF20` | `calcTurn__9cComputerRC6t4vect` | 616 | 95.8% |
| `_Unknown/tu_0011EF20` | `func_0011F270__9cComputerP14tComputerInput` | 568 | 93.1% |
| `_Unknown/tu_0011EF20` | `func_0011F4A8__9cComputerP14tComputerInput` | 376 | MATCH |
| `_Unknown/tu_0011EF20` | `func_0011F620__9cComputerP14tComputerInput` | 800 | 98.2% |
| `_Unknown/tu_0011EF20` | `func_0011F940__9cComputerP14tComputerInput` | 800 | 96.8% |
| `_Unknown/tu_0011EF20` | `_GLOBAL_$I$calcTilt__9cComputerRC6t4vect` | 88 | MATCH |
| `ai/computer` | `__9cComputerii` | 400 | 88.6% |
| `ai/computer` | `func_0011FE48__9cComputer` | 136 | MATCH |
| `ai/computer` | `func_0011FED0__9cComputer` | 40 | MATCH |
| `ai/computer` | `func_0011FEF8__9cComputer` | 80 | MATCH |
| `ai/computer` | `func_0011FF48__9cComputerP14tComputerInput` | 392 | MATCH |
| `ai/computer` | `func_001200D0__9cComputerP14tComputerInput` | 416 | MATCH |
| `ai/computer` | `func_00120270__9cComputerP14tComputerInput` | 408 | MATCH |
| `ai/computer` | `func_00120408__9cComputerP14tComputerInput` | 8 | MATCH |
| `ai/computer` | `func_00120410__9cComputerP14tComputerInput` | 248 | MATCH |
| `ai/computer` | `func_00120508__9cComputerP14tComputerInput` | 176 | MATCH |
| `ai/computer` | `func_001205B8__9cComputerP14tComputerInput` | 88 | MATCH |
| `ai/computer` | `func_00120610__9cComputerP14tComputerInput` | 424 | MATCH |
| `ai/computer` | `func_001207B8__9cComputerP14tComputerInput` | 576 | 79.7% |
| `ai/computer` | `func_001209F8__9cComputerP14tComputerInput` | 608 | 58.5% |
| `ai/computer` | `func_00120C58__9cComputer` | 152 | MATCH |
| `ai/computer` | `func_00120CF0__9cComputerPfPiT2T2` | 304 | MATCH |
| `ai/computer` | `func_00120E20__9cComputerPfPi` | 248 | MATCH |
| `ai/computer` | `func_00120F18__9cComputerPi` | 656 | 80.0% |
| `ai/computer` | `func_001211A8__9cComputerPi` | 584 | MATCH |
| `ai/computer` | `func_001213F0__9cComputeri` | 112 | MATCH |
| `ai/computer` | `func_00121460__9cComputer` | 128 | MATCH |
| `ai/computer` | `func_001214E0__9cComputer` | 128 | MATCH |
| `ai/computer` | `func_00121560__9cComputer` | 632 | MATCH |
| `ai/computer` | `func_001217D8__9cComputerii` | 512 | MATCH |
| `ai/computer` | `func_001219D8__9cComputerP14tComputerInput` | 136 | MATCH |
| `ai/computer` | `func_00121A60__9cComputerP14tComputerInput` | 136 | MATCH |
| `ai/computer` | `func_00121AE8__9cComputer` | 280 | MATCH |
| `ai/computer` | `func_00121C00__9cComputer` | 176 | 95.0% |
| `ai/computer` | `func_00121CB0__9cComputer` | 384 | MATCH |
| `ai/computer` | `writeToReplayFrame__9cComputerP14cBxReplayFrame` | 88 | MATCH |
| `ai/computer` | `readFromReplayFrame__9cComputerP14cBxReplayFrame` | 112 | MATCH |
| `ai/computer` | `_GLOBAL_$I$__9cComputerii` | 88 | MATCH |
| `ai/computer` | `func_00121F50__9cComputeri` | 40 | MATCH |
| `ai/computer` | `_$_9cComputer` | 280 | 83.5% |
| `ai/computer` | `func_00122090__Fv` | 8 | MATCH |
| `ai/computer` | `func_00122098__Fv` | 8 | MATCH |
| `ai/computer` | `func_001220A0__Fv` | 8 | MATCH |
| `ai/computer` | `func_001220A8__Fv` | 8 | MATCH |
| `ai/computer` | `func_001220B0__Fv` | 8 | MATCH |
| `ai/computer` | `func_001220B8__Fv` | 8 | MATCH |
| `ai/computer` | `func_001220C0` | 104 | MATCH |
| `object/counternode` | `__15cControllerNodeiiP15tInstanceRecord` | 88 | MATCH |
| `object/counternode` | `__15cControllerNodeiP14cBxReplayFrame` | 88 | MATCH |
| `object/counternode` | `_$_15cControllerNode` | 72 | MATCH |
| `object/counternode` | `loseFocus__15cControllerNode` | 88 | MATCH |
| `object/counternode` | `expire__15cControllerNodeb` | 120 | MATCH |
| `object/counternode` | `runExpireScript__15cControllerNode` | 80 | MATCH |
| `object/counternode` | `signal__15cControllerNodeif` | 72 | MATCH |
| `object/counternode` | `setActiveNode__15cControllerNodeP15tInstanceRecord` | 32 | MATCH |
| `object/counternode` | `clearActiveNode__15cControllerNodeP15tInstanceRecord` | 32 | MATCH |
| `object/counternode` | `func_001223C8__15cControllerNodePvT1` | 40 | MATCH |
| `object/counternode` | `func_001223F0__15cControllerNode` | 152 | MATCH |
| `object/counternode` | `makeDead__FP15tInstanceRecordPC13tMakeDeadData` | 504 | MATCH |
| `object/counternode` | `writeToReplayFrame__15cControllerNodeP14cBxReplayFrame` | 64 | MATCH |
| `object/counternode` | `__9cDeadNodeP15tInstanceRecordi` | 144 | MATCH |
| `object/counternode` | `_$_9cDeadNode` | 64 | MATCH |
| `object/counternode` | `__12cCounterNodeiP15tInstanceRecordP16tMakeCounterData` | 120 | MATCH |
| `object/counternode` | `__12cCounterNodeiP14cBxReplayFrame` | 88 | MATCH |
| `object/counternode` | `update__12cCounterNode` | 160 | MATCH |
| `object/counternode` | `loseFocus__12cCounterNode` | 96 | MATCH |
| `object/counternode` | `expire__12cCounterNodeb` | 120 | MATCH |
| `object/counternode` | `signal__12cCounterNodeif` | 344 | MATCH |
| `object/counternode` | `writeToReplayFrame__12cCounterNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/counternode` | `_GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord` | 88 | MATCH |
| `object/counternode` | `_$_12cCounterNode` | 24 | MATCH |
| `object/counternode` | `signal__9cDeadNodeif` | 8 | MATCH |
| `object/counternode` | `loseFocus__9cDeadNode` | 8 | MATCH |
| `object/counternode` | `expire__9cDeadNodeb` | 8 | MATCH |
| `object/counternode` | `func_00122C10__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C18__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C20__15cControllerNodeP13tMakeNodeData` | 8 | MATCH |
| `object/counternode` | `func_00122C28__15cControllerNodeRC8t4VectorRC8t3Vector` | 8 | MATCH |
| `object/counternode` | `func_00122C30__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C38__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C40__15cControllerNodePC12tCollideInfoT1` | 40 | MATCH |
| `object/counternode` | `func_00122C68__15cControllerNodePC11tScriptPoseT1P12tScriptRider` | 8 | MATCH |
| `object/counternode` | `func_00122C70__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00186CC0__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C80__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C88__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C90__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122C98__15cControllerNode` | 8 | MATCH |
| `object/counternode` | `func_00122CA0__15cControllerNode` | 8 | MATCH |
| `object/scriptnode` | `__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5` | 272 | MATCH |
| `object/scriptnode` | `_$_11cScriptNode` | 24 | MATCH |
| `object/scriptnode` | `update__11cScriptNode` | 64 | MATCH |
| `object/scriptnode` | `func_00122E10__FP15tInstanceRecordP12tScriptRiderPC11tScriptPoseT2` | 312 | MATCH |
| `object/scriptnode` | `func_00122F48__11cScriptNode` | 336 | MATCH |
| `object/scriptnode` | `func_00123098__11cScriptNode` | 1072 | MATCH |
| `object/scriptnode` | `func_001234C8__11cScriptNodeP17tScriptArgCommand` | 2800 | MATCH |
| `object/scriptnode` | `func_00123FB8__11cScriptNodeP17tScriptArgCommand` | 384 | MATCH |
| `object/scriptnode` | `__11cScriptNodeiP14cBxReplayFrame` | 216 | MATCH |
| `object/scriptnode` | `writeToReplayFrame__11cScriptNodeP14cBxReplayFrame` | 208 | MATCH |
| `object/scriptnode` | `_GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5` | 88 | MATCH |
| `object/scriptnode` | `func_00124338__FiPv` | 144 | MATCH |
| `object/scriptnode` | `func_001243C8__11cScriptNode` | 8 | MATCH |
| `object/railmannode` | `__11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData` | 1344 | MATCH |
| `object/railmannode` | `func_00124910__11cRollerNodeR8t4Vector` | 360 | MATCH |
| `object/railmannode` | `Collision__11cRollerNodePC12tCollideInfoPC11tScriptPose` | 384 | MATCH |
| `object/railmannode` | `__11cRollerNodeiP14cBxReplayFrame` | 520 | MATCH |
| `object/railmannode` | `_$_11cRollerNode` | 136 | MATCH |
| `object/railmannode` | `updateMOI__11cRollerNode` | 1456 | MATCH |
| `object/railmannode` | `func_00125438__11cRollerNode` | 424 | MATCH |
| `object/railmannode` | `expire__11cRollerNodeb` | 80 | MATCH |
| `object/railmannode` | `update__11cRollerNode` | 1168 | MATCH |
| `object/railmannode` | `func_00125AC0__11cRollerNodeRC8t4Vector` | 112 | MATCH |
| `object/railmannode` | `func_00125B30__11cRollerNode` | 1440 | MATCH |
| `object/railmannode` | `func_001260D0__11cRollerNodeP15cControllerNode` | 296 | MATCH |
| `object/railmannode` | `func_001261F8__11cRollerNodeP8cBoarder` | 384 | MATCH |
| `object/railmannode` | `func_00126378__11cRollerNodeP11cRollerNode` | 1176 | MATCH |
| `object/railmannode` | `func_00186DC8__11cRollerNode` | 416 | MATCH |
| `object/railmannode` | `writeToReplayFrame__11cRollerNodeP14cBxReplayFrame` | 96 | MATCH |
| `object/railmannode` | `__13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData` | 104 | MATCH |
| `object/railmannode` | `__13cDebounceNodeiP14cBxReplayFrame` | 80 | MATCH |
| `object/railmannode` | `update__13cDebounceNode` | 72 | MATCH |
| `object/railmannode` | `loseFocus__13cDebounceNode` | 64 | MATCH |
| `object/railmannode` | `expire__13cDebounceNodeb` | 96 | MATCH |
| `object/railmannode` | `writeToReplayFrame__13cDebounceNodeP14cBxReplayFrame` | 64 | MATCH |
| `object/railmannode` | `__10cTimerNodeiP15tInstanceRecordP14tMakeTimerData` | 128 | MATCH |
| `object/railmannode` | `__10cTimerNodeiP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `update__10cTimerNode` | 264 | MATCH |
| `object/railmannode` | `loseFocus__10cTimerNode` | 64 | MATCH |
| `object/railmannode` | `expire__10cTimerNodeb` | 96 | MATCH |
| `object/railmannode` | `signal__10cTimerNodeif` | 56 | MATCH |
| `object/railmannode` | `writeToReplayFrame__10cTimerNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__9cRailNodeiP15tInstanceRecordP13tMakeRailData` | 160 | MATCH |
| `object/railmannode` | `__9cRailNodeiP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `_$_9cRailNode` | 128 | MATCH |
| `object/railmannode` | `update__9cRailNode` | 72 | MATCH |
| `object/railmannode` | `loseFocus__9cRailNode` | 64 | MATCH |
| `object/railmannode` | `expire__9cRailNodeb` | 96 | MATCH |
| `object/railmannode` | `signal__9cRailNodeif` | 40 | MATCH |
| `object/railmannode` | `func_00127188__9cRailNode` | 48 | MATCH |
| `object/railmannode` | `func_001271B8__9cRailNode` | 48 | MATCH |
| `object/railmannode` | `writeToReplayFrame__9cRailNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData` | 256 | MATCH |
| `object/railmannode` | `__10cBoostNodeiP14cBxReplayFrame` | 168 | MATCH |
| `object/railmannode` | `_$_10cBoostNode` | 88 | MATCH |
| `object/railmannode` | `update__10cBoostNode` | 440 | MATCH |
| `object/railmannode` | `applyBoost__10cBoostNodeP8cBoarder` | 136 | MATCH |
| `object/railmannode` | `signal__10cBoostNodeif` | 32 | MATCH |
| `object/railmannode` | `writeToReplayFrame__10cBoostNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData` | 288 | MATCH |
| `object/railmannode` | `__13cLapBoostNodeiP14cBxReplayFrame` | 168 | MATCH |
| `object/railmannode` | `_$_13cLapBoostNode` | 88 | MATCH |
| `object/railmannode` | `update__13cLapBoostNode` | 1168 | MATCH |
| `object/railmannode` | `loseFocus__13cLapBoostNode` | 8 | MATCH |
| `object/railmannode` | `expire__13cLapBoostNodeb` | 24 | MATCH |
| `object/railmannode` | `writeToReplayFrame__13cLapBoostNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData` | 224 | MATCH |
| `object/railmannode` | `__16cRandomBoostNodeiP14cBxReplayFrame` | 128 | MATCH |
| `object/railmannode` | `applyBoost__16cRandomBoostNodeP8cBoarder` | 552 | MATCH |
| `object/railmannode` | `boostStart__16cRandomBoostNode` | 16 | MATCH |
| `object/railmannode` | `boostEnd__16cRandomBoostNode` | 96 | MATCH |
| `object/railmannode` | `writeToReplayFrame__16cRandomBoostNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData` | 224 | MATCH |
| `object/railmannode` | `__11cZBoostNodeiP14cBxReplayFrame` | 168 | MATCH |
| `object/railmannode` | `_$_11cZBoostNode` | 88 | MATCH |
| `object/railmannode` | `update__11cZBoostNode` | 672 | MATCH |
| `object/railmannode` | `writeToReplayFrame__11cZBoostNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 184 | 88.9% |
| `object/railmannode` | `__13cUVScrollNodeiP14cBxReplayFrame` | 112 | MATCH |
| `object/railmannode` | `func_00128870__13cUVScrollNode` | 80 | 77.2% |
| `object/railmannode` | `update__13cUVScrollNode` | 848 | 98.7% |
| `object/railmannode` | `func_00186DC8__13cUVScrollNode` | 504 | 75.7% |
| `object/railmannode` | `func_00128E08__13cUVScrollNodePii` | 456 | 97.1% |
| `object/railmannode` | `signal__13cUVScrollNodeif` | 280 | MATCH |
| `object/railmannode` | `writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame` | 104 | MATCH |
| `object/railmannode` | `__8cTexFlip` | 32 | MATCH |
| `object/railmannode` | `func_00129170__8cTexFlipP15tInstanceRecordi` | 408 | 85.0% |
| `object/railmannode` | `func_00129308__8cTexFlipPiT1` | 192 | 90.8% |
| `object/railmannode` | `func_001293C8__8cTexFlipi` | 208 | MATCH |
| `object/railmannode` | `func_00129498__8cTexFlipPi` | 120 | MATCH |
| `object/railmannode` | `func_00129510__8cTexFlipPi` | 56 | MATCH |
| `object/railmannode` | `func_00129548__8cTexFlip` | 176 | 64.5% |
| `object/railmannode` | `func_001295F8__8cTexFlip` | 152 | MATCH |
| `object/railmannode` | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 376 | 99.9% |
| `object/railmannode` | `__12cTexFlipNodeiP14cBxReplayFrame` | 128 | MATCH |
| `object/railmannode` | `update__12cTexFlipNode` | 576 | MATCH |
| `object/railmannode` | `func_00186DC8__12cTexFlipNode` | 8 | MATCH |
| `object/railmannode` | `signal__12cTexFlipNodeif` | 216 | MATCH |
| `object/railmannode` | `writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo` | 368 | MATCH |
| `object/railmannode` | `__10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf` | 240 | MATCH |
| `object/railmannode` | `_$_10cFenceNode` | 96 | MATCH |
| `object/railmannode` | `__10cFenceNodeiP14cBxReplayFrame` | 256 | MATCH |
| `object/railmannode` | `makeNeighbour__10cFenceNodeP15tInstanceRecordb` | 432 | MATCH |
| `object/railmannode` | `neighbourCollide__10cFenceNodebf` | 96 | MATCH |
| `object/railmannode` | `update__10cFenceNode` | 320 | MATCH |
| `object/railmannode` | `setupFence__10cFenceNode` | 392 | MATCH |
| `object/railmannode` | `updateGrid__10cFenceNode` | 248 | MATCH |
| `object/railmannode` | `func_00122C68__10cFenceNodePC11tScriptPoseT1P12tScriptRider` | 152 | MATCH |
| `object/railmannode` | `setForce__10cFenceNodef` | 144 | MATCH |
| `object/railmannode` | `func_00186DC8__10cFenceNode` | 992 | 94.8% |
| `object/railmannode` | `writeToReplayFrame__10cFenceNodeP14cBxReplayFrame` | 104 | MATCH |
| `object/railmannode` | `__9cFlagNodeiP15tInstanceRecordP13tMakeFlagData` | 552 | MATCH |
| `object/railmannode` | `__9cFlagNodeiP14cBxReplayFrame` | 240 | MATCH |
| `object/railmannode` | `_$_9cFlagNode` | 96 | MATCH |
| `object/railmannode` | `func_0012AE78__9cFlagNode` | 240 | MATCH |
| `object/railmannode` | `update__9cFlagNode` | 120 | MATCH |
| `object/railmannode` | `func_00186DC8__9cFlagNode` | 904 | 96.0% |
| `object/railmannode` | `writeToReplayFrame__9cFlagNodeP14cBxReplayFrame` | 104 | MATCH |
| `object/railmannode` | `__12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC12tCollideInfo` | 208 | MATCH |
| `object/railmannode` | `__12cCrackedNodeiP14cBxReplayFrame` | 128 | MATCH |
| `object/railmannode` | `update__12cCrackedNode` | 288 | MATCH |
| `object/railmannode` | `expire__12cCrackedNodeb` | 128 | MATCH |
| `object/railmannode` | `loseFocus__12cCrackedNode` | 96 | MATCH |
| `object/railmannode` | `func_00186DC8__12cCrackedNode` | 8 | MATCH |
| `object/railmannode` | `signal__12cCrackedNodeif` | 64 | MATCH |
| `object/railmannode` | `func_00122C68__12cCrackedNodePC11tScriptPoseT1P12tScriptRider` | 32 | MATCH |
| `object/railmannode` | `func_0012B788__12cCrackedNodePC12tCollideInfo` | 120 | MATCH |
| `object/railmannode` | `writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData` | 192 | MATCH |
| `object/railmannode` | `__13cCrowdBoxNodeiP14cBxReplayFrame` | 360 | MATCH |
| `object/railmannode` | `func_0012BA80__13cCrowdBoxNode` | 112 | MATCH |
| `object/railmannode` | `update__13cCrowdBoxNode` | 152 | MATCH |
| `object/railmannode` | `func_0012BB88__13cCrowdBoxNode` | 216 | MATCH |
| `object/railmannode` | `func_00122C20__13cCrowdBoxNodeP13tMakeNodeData` | 136 | MATCH |
| `object/railmannode` | `func_0012BCE8__13cCrowdBoxNode` | 800 | MATCH |
| `object/railmannode` | `func_0012C008__13cCrowdBoxNodeP9tCrowdRow` | 168 | MATCH |
| `object/railmannode` | `func_0012C0B0__13cCrowdBoxNodei` | 480 | MATCH |
| `object/railmannode` | `func_0012C290__13cCrowdBoxNodei` | 256 | MATCH |
| `object/railmannode` | `func_0012C390__13cCrowdBoxNodei` | 280 | MATCH |
| `object/railmannode` | `func_0012C4A8__13cCrowdBoxNodei` | 216 | MATCH |
| `object/railmannode` | `signal__13cCrowdBoxNodeif` | 32 | MATCH |
| `object/railmannode` | `func_00186DC8__13cCrowdBoxNode` | 488 | MATCH |
| `object/railmannode` | `func_0012C788__13cCrowdBoxNodeP9tCrowdRow` | 480 | MATCH |
| `object/railmannode` | `func_0012C968__13cCrowdBoxNodeP9tCrowdRow` | 608 | MATCH |
| `object/railmannode` | `func_0012CBC8__13cCrowdBoxNodeP9tCrowdRow` | 880 | MATCH |
| `object/railmannode` | `writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame` | 272 | MATCH |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData` | 344 | 98.7% |
| `object/railmannode` | `__20cUVScrollTexFlipNodeiP14cBxReplayFrame` | 144 | MATCH |
| `object/railmannode` | `update__20cUVScrollTexFlipNode` | 312 | MATCH |
| `object/railmannode` | `func_00186DC8__20cUVScrollTexFlipNode` | 88 | MATCH |
| `object/railmannode` | `signal__20cUVScrollTexFlipNodeif` | 224 | MATCH |
| `object/railmannode` | `writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfo` | 600 | MATCH |
| `object/railmannode` | `__13cMeshAnimNodeiP14cBxReplayFrame` | 288 | MATCH |
| `object/railmannode` | `init__13cMeshAnimNode` | 1016 | MATCH |
| `object/railmannode` | `update__13cMeshAnimNode` | 568 | MATCH |
| `object/railmannode` | `expire__13cMeshAnimNodeb` | 8 | MATCH |
| `object/railmannode` | `loseFocus__13cMeshAnimNode` | 8 | MATCH |
| `object/railmannode` | `func_00186DC8__13cMeshAnimNode` | 1488 | 86.0% |
| `object/railmannode` | `writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder` | 224 | MATCH |
| `object/railmannode` | `__17cTrickTriggerNodeiP14cBxReplayFrame` | 176 | MATCH |
| `object/railmannode` | `_$_17cTrickTriggerNode` | 88 | MATCH |
| `object/railmannode` | `update__17cTrickTriggerNode` | 496 | MATCH |
| `object/railmannode` | `writeToReplayFrame__17cTrickTriggerNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__12cEmitterNodeiP15tInstanceRecordP17tMakeParticleData` | 128 | MATCH |
| `object/railmannode` | `__12cEmitterNodeiP14cBxReplayFrame` | 152 | MATCH |
| `object/railmannode` | `_$_12cEmitterNode` | 80 | MATCH |
| `object/railmannode` | `update__12cEmitterNode` | 200 | MATCH |
| `object/railmannode` | `func_00186DC8__12cEmitterNode` | 8 | MATCH |
| `object/railmannode` | `writeToReplayFrame__12cEmitterNodeP14cBxReplayFrame` | 88 | MATCH |
| `object/railmannode` | `__13cParticleNodeiP15tInstanceRecordP17tMakeParticleData` | 160 | MATCH |
| `object/railmannode` | `__13cParticleNodeiP14cBxReplayFrame` | 136 | MATCH |
| `object/railmannode` | `_$_13cParticleNode` | 80 | MATCH |
| `object/railmannode` | `update__13cParticleNode` | 136 | MATCH |
| `object/railmannode` | `signal__13cParticleNodeif` | 64 | MATCH |
| `object/railmannode` | `func_00186DC8__13cParticleNode` | 8 | MATCH |
| `object/railmannode` | `writeToReplayFrame__13cParticleNodeP14cBxReplayFrame` | 72 | MATCH |
| `object/railmannode` | `_GLOBAL_$I$__11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData` | 88 | MATCH |
| `object/railmannode` | `_$_13cMeshAnimNode` | 24 | MATCH |
| `object/railmannode` | `_$_13cCrowdBoxNode` | 24 | MATCH |
| `object/railmannode` | `_$_13cDebounceNode` | 24 | MATCH |
| `object/railmannode` | `_$_12cCrackedNode` | 80 | MATCH |
| `object/railmannode` | `_$_20cUVScrollTexFlipNode` | 112 | MATCH |
| `object/railmannode` | `_$_12cTexFlipNode` | 80 | MATCH |
| `object/railmannode` | `_$_8cTexFlip` | 40 | MATCH |
| `object/railmannode` | `_$_13cUVScrollNode` | 24 | MATCH |
| `object/railmannode` | `_$_16cRandomBoostNode` | 24 | MATCH |
| `object/railmannode` | `boostEnd__10cBoostNode` | 8 | MATCH |
| `object/railmannode` | `boostStart__10cBoostNode` | 8 | MATCH |
| `object/railmannode` | `_$_10cTimerNode` | 24 | MATCH |
| `object/railmannode` | `func_00122C90__11cRollerNode` | 8 | MATCH |
| `object/railmannode` | `func_00122C98__11cRollerNode` | 16 | MATCH |
| `object/railmannode` | `func_00122CA0__11cRollerNode` | 8 | MATCH |
| `object/railmannode` | `func_0012F078__11cRollerNode` | 8 | MATCH |
| `object/railmannode` | `func_0012F080__11cRollerNode` | 8 | MATCH |
| `object/railmannode` | `func_0012F088__11cRollerNode` | 8 | MATCH |
| `object/railmannode` | `loseFocus__11cRollerNode` | 56 | MATCH |
| `object/railmannode` | `func_0012F0C8__14cBroadPhaseBoxP6t4vect` | 8 | MATCH |
| `object/railmannode` | `func_0012F0D0__10cRigidBodyRC8t4Vector` | 8 | MATCH |
| `object/railmannode` | `func_0012F0D8__15cBroadPhasePairP14cBroadPhaseBox` | 32 | MATCH |
| `object/railmannode` | `func_0012F0F8__FRC5tquatT0` | 208 | MATCH |
| `object/railmannode` | `func_0012F1C8__FRC8t4Vectorf` | 48 | MATCH |
| `object/railmannode` | `func_0012F1F8__FR8t4VectorRC8t4Vector` | 24 | MATCH |
| `object/railmannode` | `func_0012F210__FPv` | 104 | MATCH |
| `object/railmannode` | `func_0012F278__FR8t4VectorRC8t4Vector` | 24 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F290__11tLessonAnim` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F298__11tLessonAnim` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F2A8__11tLessonAnim` | 384 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F428__11tLessonAnim` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F448__11tLessonAnim` | 24 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F460__11tLessonAnimP14cScreenOverlayff` | 88 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F4B8__14tLessonAnimSetP14cScreenOverlay` | 112 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F528__11cLessonCuesi` | 208 | MATCH |
| `_Unknown/tu_0012F290` | `__13cLessonScript` | 40 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F620__13cLessonScript` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F628__13cLessonScript` | 112 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F698__13cLessonScript` | 112 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F708__13cLessonScriptPi` | 64 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012F748__13cLessonScript` | 664 | 98.7% |
| `_Unknown/tu_0012F290` | `func_0012F9E0__13cLessonScripti` | 40 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FA08__13cLessonScripti` | 40 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FA30__13cLessonScripti` | 40 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FA58__13cLessonScriptP14cScreenOverlay` | 392 | MATCH |
| `_Unknown/tu_0012F290` | `__10cLessonManP14tUnknown1E8970i` | 312 | MATCH |
| `_Unknown/tu_0012F290` | `_$_10cLessonMan` | 120 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FD90__10cLessonMan` | 56 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FDC8__10cLessonMan` | 104 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FE30__10cLessonMan` | 56 | MATCH |
| `_Unknown/tu_0012F290` | `update__10cLessonMan` | 224 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FF48__10cLessonMani` | 80 | MATCH |
| `_Unknown/tu_0012F290` | `func_0012FF98__10cLessonMani` | 176 | MATCH |
| `_Unknown/tu_0012F290` | `func_00186DC8__10cLessonMan` | 1184 | 79.3% |
| `_Unknown/tu_0012F290` | `func_001304E8__10cLessonManP14cScreenOverlay` | 416 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130688__FP10cLessonManP14cScreenOverlay` | 152 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130720` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130728__FP10cLessonManP14cScreenOverlay` | 312 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130860__FP10cLessonManP14cScreenOverlay` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130868__FP10cLessonManP14cScreenOverlay` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130870__FP10cLessonManP14cScreenOverlay` | 288 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130990__FP10cLessonManP14cScreenOverlay` | 288 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130AB0__FP10cLessonMan` | 360 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130C18__10cLessonMan` | 312 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130D50__10cLessonMan` | 104 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130DB8__10cLessonMan` | 136 | 98.1% |
| `_Unknown/tu_0012F290` | `func_00130E40__10cLessonMani` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130E50__10cLessonMan` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130E70__10cLessonMan` | 96 | MATCH |
| `_Unknown/tu_0012F290` | `func_00130ED0__10cLessonMan` | 80 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__18cLessonInitHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__19cLessonIntroHandlerR10cLessonMan` | 304 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__19cLessonIntroHandlerR10cLessonMan` | 104 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__19cLessonStartHandlerR10cLessonMan` | 48 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__19cLessonStartHandlerR10cLessonMan` | 72 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__18cLessonWaitHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__18cLessonWaitHandlerR10cLessonMan` | 112 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__22cLessonPracticeHandlerR10cLessonMan` | 112 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__22cLessonPracticeHandlerR10cLessonMan` | 472 | MATCH |
| `_Unknown/tu_0012F290` | `OnLoseState__22cLessonPracticeHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__17cLessonEndHandlerR10cLessonMan` | 160 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__17cLessonEndHandlerR10cLessonMan` | 224 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__18cLessonExitHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__18cLessonExitHandlerR10cLessonMan` | 80 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__21cRestartLessonHandlerR3cAI` | 24 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__18cLoadLessonHandlerR3cAI` | 56 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__18cLoadLessonHandlerR3cAI` | 128 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__17cPreLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__17cPreLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnGainState__17cEndLessonHandlerR3cAI` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__17cEndLessonHandlerR3cAI` | 24 | MATCH |
| `_Unknown/tu_0012F290` | `func_001316F0__10cLessonMani` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `_GLOBAL_$I$func_0012F290__11tLessonAnim` | 232 | MATCH |
| `_Unknown/tu_0012F290` | `func_001317F8` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131818` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131828` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131838` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131848` | 272 | 95.3% |
| `_Unknown/tu_0012F290` | `func_00131958` | 88 | MATCH |
| `_Unknown/tu_0012F290` | `func_001319B0__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131A00__10cLessonMani` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131A08__10cLessonMan` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131A18__10cLessonMan` | 16 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__18cLessonInitHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnLoseState__19cLessonStateHandlerR10cLessonMan` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131A38__11cLessonCuesP14cScreenOverlay` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131A40__11cLessonCues` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `_$_11cLessonCues` | 88 | MATCH |
| `_Unknown/tu_0012F290` | `_$_13cLessonScript` | 32 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131AC0__14tLessonAnimSeti` | 64 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131B00__14tLessonAnimSeti` | 64 | MATCH |
| `_Unknown/tu_0012F290` | `OnUpdate__21cRestartLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnLoseState__21cRestartLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnLoseState__17cPreLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `OnLoseState__18cLoadLessonHandlerR3cAI` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131B60` | 8 | MATCH |
| `_Unknown/tu_0012F290` | `func_00131B68__FPv` | 104 | MATCH |
| `_Unknown/tu_00131BD0` | `__12tOverlapPooli` | 200 | MATCH |
| `_Unknown/tu_00131BD0` | `_$_12tOverlapPool` | 88 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131CF0__12tOverlapPool` | 40 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131D18__12tOverlapPoolP15cBroadPhasePair` | 32 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131D38__12tOverlapPooli` | 32 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131D58__12tOverlapPoolP15cBroadPhasePair` | 48 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131D88__12tOverlapListP15tBroadPhaseEdge` | 40 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131DB0__12tOverlapListP15tBroadPhaseEdge` | 56 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131DE8__12tOverlapListP15tBroadPhaseEdge` | 64 | MATCH |
| `_Unknown/tu_00131BD0` | `__17tOverlapIndexPooli` | 160 | MATCH |
| `_Unknown/tu_00131BD0` | `_$_17tOverlapIndexPool` | 88 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131F20__17tOverlapIndexPool` | 48 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00131F50__17tOverlapIndexPooli` | 48 | MATCH |
| `_Unknown/tu_00131BD0` | `__12cAIUnknown30` | 160 | MATCH |
| `_Unknown/tu_00131BD0` | `_$_12cAIUnknown30` | 112 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132090__12cAIUnknown30P14cBroadPhaseBox` | 208 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132160__12cAIUnknown30P14cBroadPhaseBox` | 664 | MATCH |
| `_Unknown/tu_00131BD0` | `func_001323F8__12cAIUnknown30P15cBroadPhasePair` | 56 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132430__12cAIUnknown30` | 96 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132490__12cAIUnknown30` | 80 | MATCH |
| `_Unknown/tu_00131BD0` | `func_001324E0__12cAIUnknown30P14cBroadPhaseBox` | 96 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132540__12cAIUnknown30i` | 256 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132640__12cAIUnknown30iP14cBroadPhaseBox` | 616 | MATCH |
| `_Unknown/tu_00131BD0` | `func_001328A8__12cAIUnknown30iP15tBroadPhaseEdge` | 360 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132A10__12cAIUnknown30ii` | 56 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132A48__12cAIUnknown30ii` | 80 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132A98__12cAIUnknown30` | 456 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132C60__FPv` | 104 | MATCH |
| `_Unknown/tu_00131BD0` | `func_00132CC8__FPv` | 104 | MATCH |
| `_Unknown/tu_00132D30` | `__14cBroadPhaseBox` | 72 | MATCH |
| `_Unknown/tu_00132D30` | `func_00132D78__14cBroadPhaseBoxP15cBroadPhasePair` | 144 | MATCH |
| `_Unknown/tu_00132D30` | `func_00132E08__14cBroadPhaseBoxP15cBroadPhasePair` | 264 | MATCH |
| `_Unknown/tu_00132D30` | `func_00132F10__14cBroadPhaseBoxPC6t4vectT1` | 48 | MATCH |
| `_Unknown/tu_00132D30` | `func_00132F40__14cBroadPhaseBoxPC6t3vectT1` | 48 | MATCH |
| `_Unknown/tu_00132D30` | `func_00132F70__14cBroadPhaseBox` | 688 | 98.2% |
| `_Unknown/tu_00132D30` | `func_00133220__15cBroadPhasePairP14cBroadPhaseBox` | 32 | MATCH |
| `_Unknown/tu_00132D30` | `__14cUnknown133240P10cPadDevice` | 16 | MATCH |
| `_Unknown/tu_00132D30` | `func_00133250__14cUnknown133240RC8t4VectorT1` | 312 | MATCH |
| `_Unknown/tu_00132D30` | `func_00133388__14cUnknown133240f` | 272 | MATCH |
| `_Unknown/tu_00132D30` | `func_00133498__14cUnknown133240` | 272 | MATCH |
| `_Unknown/tu_001335A8` | `__7cPlayerii` | 520 | MATCH |
| `_Unknown/tu_001335A8` | `_$_7cPlayer` | 384 | MATCH |
| `_Unknown/tu_001335A8` | `func_00133930__7cPlayerP14tComputerInput` | 4880 | 99.9% |
| `_Unknown/tu_001335A8` | `func_00134C40__7cPlayerP6cInput` | 2224 | MATCH |
| `_Unknown/tu_001335A8` | `func_001354F0__7cPlayer` | 224 | MATCH |
| `_Unknown/tu_001335A8` | `func_001355D0__7cPlayerif` | 152 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135668__7cPlayerRC8t4VectorT1T1` | 144 | MATCH |
| `_Unknown/tu_001335A8` | `func_001356F8__7cPlayerf` | 64 | MATCH |
| `_Unknown/tu_001335A8` | `update__7cPlayer` | 104 | MATCH |
| `_Unknown/tu_001335A8` | `writeToReplayFrame__7cPlayerP14cBxReplayFrame` | 88 | MATCH |
| `_Unknown/tu_001335A8` | `readFromReplayFrame__7cPlayerP14cBxReplayFrame` | 72 | MATCH |
| `_Unknown/tu_001335A8` | `_GLOBAL_$I$__7cPlayerii` | 232 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135928__7cPlayeri` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135948__7cPlayeri` | 56 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135980__7cPlayer` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_001359A0__7cPlayer` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_001359C0__7cPlayerf` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_001359E0__7cPlayeri` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A00__7cPlayer` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A08__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A10__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A18__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A20__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A28__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A30__Fv` | 8 | MATCH |
| `_Unknown/tu_001335A8` | `_$_19cInputParserUnknown` | 32 | MATCH |
| `_Unknown/tu_001335A8` | `func_00135A58__FPv` | 104 | MATCH |
| `_Unknown/tu_00135AC0` | `__10cRigidBody` | 56 | MATCH |
| `_Unknown/tu_00135AC0` | `setW__10cRigidBodyRC8t4Vector` | 584 | 97.6% |
| `_Unknown/tu_00135AC0` | `updateImplicit__10cRigidBody` | 344 | MATCH |
| `_Unknown/tu_00135AC0` | `stepMotion__10cRigidBodyfRC8t4VectorT2` | 672 | 95.7% |
| `_Unknown/tu_00135AC0` | `rigidImpact__10cRigidBodyffRC8t4VectorT3` | 1240 | 66.8% |
| `_Unknown/tu_00135AC0` | `applyImpulse__10cRigidBodyRC8t4VectorT1` | 288 | MATCH |
| `_Unknown/tu_00135AC0` | `writeToReplayFrame__10cRigidBodyP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_00135AC0` | `readFromReplayFrame__10cRigidBodyP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_00135AC0` | `_GLOBAL_$I$__10cRigidBody` | 88 | MATCH |
| `_Unknown/tu_00135AC0` | `__5tquat` | 8 | MATCH |
| `_Unknown/tu_00135AC0` | `__8t4Vector` | 8 | MATCH |
| `_Unknown/tu_001367F8` | `func_001367F8` | 488 | 61.7% |
| `_Unknown/tu_001367F8` | `__14cAIUnknown5820` | 104 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136A48__14cAIUnknown5820` | 40 | 97.9% |
| `_Unknown/tu_001367F8` | `func_00136A70__14cAIUnknown5820` | 128 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136AF0__14cAIUnknown5820` | 104 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136B58__14cAIUnknown5820Pi` | 80 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136BA8__14cAIUnknown5820` | 136 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136C30__14cAIUnknown5820` | 88 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136C88__14cAIUnknown5820i` | 152 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136D20__14cAIUnknown5820f` | 168 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136DC8__14cAIUnknown5820if` | 144 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136E58__14cAIUnknown5820i` | 40 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136E80__14cAIUnknown5820` | 72 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136EC8__14cAIUnknown5820f` | 208 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136F98__14cAIUnknown5820` | 40 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136FC0__14cAIUnknown5820f` | 48 | MATCH |
| `_Unknown/tu_001367F8` | `func_00136FF0__14cAIUnknown5820i` | 96 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137050__14cAIUnknown5820i` | 120 | MATCH |
| `_Unknown/tu_001367F8` | `func_001370C8__14cAIUnknown5820i` | 296 | MATCH |
| `_Unknown/tu_001367F8` | `func_001371F0__14cAIUnknown5820i` | 216 | MATCH |
| `_Unknown/tu_001367F8` | `func_001372C8__14cAIUnknown5820i` | 552 | MATCH |
| `_Unknown/tu_001367F8` | `func_001374F0__14cAIUnknown5820i` | 176 | MATCH |
| `_Unknown/tu_001367F8` | `func_001375A0__14cAIUnknown5820iiii` | 536 | MATCH |
| `_Unknown/tu_001367F8` | `func_001377B8__14cAIUnknown5820` | 24 | MATCH |
| `_Unknown/tu_001367F8` | `func_001377D0` | 632 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137A48__14cAIUnknown5820b` | 144 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137AD8__14cAIUnknown5820` | 232 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137BC0__14cAIUnknown5820` | 112 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137C30__14cAIUnknown5820PC10tTrickNameb` | 288 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137D50__14cAIUnknown5820i` | 72 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137D98__14cAIUnknown5820i` | 64 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137DD8__14cAIUnknown5820PC10tTrickName` | 160 | 93.2% |
| `_Unknown/tu_001367F8` | `func_00137E78__14cAIUnknown5820i` | 40 | MATCH |
| `_Unknown/tu_001367F8` | `func_00137EA0__14cAIUnknown5820iif` | 304 | 74.2% |
| `_Unknown/tu_001367F8` | `func_00137FD0__14cAIUnknown5820P10tTrickNameiii` | 1168 | 95.4% |
| `_Unknown/tu_001367F8` | `func_00138460__14cAIUnknown5820P14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001367F8` | `func_00138488__14cAIUnknown5820P14cBxReplayFrame` | 64 | MATCH |
| `_Unknown/tu_001367F8` | `func_001384C8` | 64 | MATCH |
| `_Unknown/tu_001367F8` | `func_00138508` | 56 | MATCH |
| `_Unknown/tu_001367F8` | `func_00138540` | 736 | 75.7% |
| `_Unknown/tu_001367F8` | `func_00138820__14cAIUnknown5820` | 88 | 50.5% |
| `_Unknown/tu_001367F8` | `_GLOBAL_$I$func_001367F8` | 88 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__14cCruiseControli` | 24 | MATCH |
| `_Unknown/tu_001388D0` | `update__14cCruiseControlRC11tControlCmd` | 800 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__14cCruiseControli` | 16 | MATCH |
| `_Unknown/tu_001388D0` | `func_00138C18__14cCruiseControl` | 392 | MATCH |
| `_Unknown/tu_001388D0` | `writeToReplayFrame__14cCruiseControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001388D0` | `readFromReplayFrame__14cCruiseControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__19cChangeFakieControli` | 296 | MATCH |
| `_Unknown/tu_001388D0` | `update__19cChangeFakieControlRC11tControlCmd` | 320 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__19cChangeFakieControli` | 40 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__12cBumpControli` | 8 | MATCH |
| `_Unknown/tu_001388D0` | `update__12cBumpControlRC11tControlCmd` | 368 | 98.7% |
| `_Unknown/tu_001388D0` | `loseFocus__12cBumpControli` | 64 | MATCH |
| `_Unknown/tu_001388D0` | `writeToReplayFrame__12cBumpControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001388D0` | `readFromReplayFrame__12cBumpControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_001388D0` | `update__19cFakieCruiseControlRC11tControlCmd` | 648 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__19cFakieCruiseControli` | 56 | MATCH |
| `_Unknown/tu_001388D0` | `update__12cJumpControlRC11tControlCmd` | 184 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__12cJumpControli` | 8 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__16cLandHardControli` | 8 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__16cLandHardControli` | 112 | MATCH |
| `_Unknown/tu_001388D0` | `update__16cLandHardControlRC11tControlCmd` | 512 | MATCH |
| `_Unknown/tu_001388D0` | `func_001398A0__18cLandNormalControlf` | 80 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__18cLandNormalControli` | 528 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__18cLandNormalControli` | 48 | MATCH |
| `_Unknown/tu_001388D0` | `update__18cLandNormalControlRC11tControlCmd` | 456 | MATCH |
| `_Unknown/tu_001388D0` | `writeToReplayFrame__18cLandNormalControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001388D0` | `readFromReplayFrame__18cLandNormalControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_001388D0` | `gainFocus__15cPrewindControli` | 128 | MATCH |
| `_Unknown/tu_001388D0` | `update__15cPrewindControlRC11tControlCmd` | 1104 | MATCH |
| `_Unknown/tu_001388D0` | `loseFocus__15cPrewindControli` | 72 | MATCH |
| `_Unknown/tu_001388D0` | `func_0013A270__15cPrewindControlfiP13tBoarderValuef` | 88 | MATCH |
| `_Unknown/tu_001388D0` | `writeToReplayFrame__15cPrewindControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001388D0` | `readFromReplayFrame__15cPrewindControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_001388D0` | `_GLOBAL_$I$gainFocus__14cCruiseControli` | 88 | MATCH |
| `_Unknown/tu_0013A380` | `update__18cSitAndWaitControlRC11tControlCmd` | 160 | 92.8% |
| `_Unknown/tu_0013A380` | `update__20cGetupFromSitControlRC11tControlCmd` | 320 | MATCH |
| `_Unknown/tu_0013A380` | `gainFocus__17cGate2BaseControli` | 56 | MATCH |
| `_Unknown/tu_0013A380` | `update__17cGate2BaseControlRC11tControlCmd` | 88 | MATCH |
| `_Unknown/tu_0013A380` | `gainFocus__22cGateAnticipateControli` | 16 | MATCH |
| `_Unknown/tu_0013A380` | `update__22cGateAnticipateControlRC11tControlCmd` | 368 | MATCH |
| `_Unknown/tu_0013A380` | `loseFocus__22cGateAnticipateControli` | 144 | MATCH |
| `_Unknown/tu_0013A380` | `writeToReplayFrame__22cGateAnticipateControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013A380` | `readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013A380` | `update__18cGateLaunchControlRC11tControlCmd` | 408 | MATCH |
| `_Unknown/tu_0013A380` | `_GLOBAL_$I$update__18cSitAndWaitControlRC11tControlCmd` | 88 | MATCH |
| `_Unknown/tu_0013A380` | `gainFocus__18cNaturalAirControli` | 40 | MATCH |
| `_Unknown/tu_0013AA78` | `update__18cNaturalAirControlRC11tControlCmd` | 832 | MATCH |
| `_Unknown/tu_0013AA78` | `writeToReplayFrame__18cNaturalAirControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013AA78` | `readFromReplayFrame__18cNaturalAirControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013AA78` | `gainFocus__12cSpinControli` | 480 | MATCH |
| `_Unknown/tu_0013AA78` | `update__12cSpinControlRC11tControlCmd` | 2520 | 99.4% |
| `_Unknown/tu_0013AA78` | `loseFocus__12cSpinControli` | 944 | 98.3% |
| `_Unknown/tu_0013AA78` | `writeToReplayFrame__12cSpinControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013AA78` | `readFromReplayFrame__12cSpinControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013AA78` | `gainFocus__18cUnknown7E0Controli` | 168 | MATCH |
| `_Unknown/tu_0013AA78` | `update__18cUnknown7E0ControlRC11tControlCmd` | 2480 | 95.5% |
| `_Unknown/tu_0013AA78` | `func_0013C838` | 592 | MATCH |
| `_Unknown/tu_0013AA78` | `func_0013CA88__18cUnknown7E0ControlffRfR13tBoarderValue` | 152 | MATCH |
| `_Unknown/tu_0013AA78` | `writeToReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013AA78` | `readFromReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013AA78` | `_GLOBAL_$I$update__18cNaturalAirControlRC11tControlCmd` | 88 | MATCH |
| `_Unknown/tu_0013AA78` | `func_0013CBD8` | 208 | MATCH |
| `_Unknown/tu_0013CCA8` | `gainFocus__18cLessonWaitControli` | 64 | MATCH |
| `_Unknown/tu_0013CCA8` | `update__18cLessonWaitControlRC11tControlCmd` | 696 | MATCH |
| `_Unknown/tu_0013CCA8` | `_GLOBAL_$I$gainFocus__18cLessonWaitControli` | 88 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013CFF8__18cFinishLineControl` | 40 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013D020__18cFinishLineControl` | 16 | MATCH |
| `_Unknown/tu_0013CFF8` | `gainFocus__18cFinishLineControli` | 56 | MATCH |
| `_Unknown/tu_0013CFF8` | `update__18cFinishLineControlRC11tControlCmd` | 696 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013D320__FR18cFinishLineControli` | 160 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013D3C0__FR18cFinishLineControli` | 168 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013D468__FR18cFinishLineControli` | 152 | MATCH |
| `_Unknown/tu_0013CFF8` | `func_0013D500` | 544 | MATCH |
| `_Unknown/tu_0013CFF8` | `writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013CFF8` | `readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013CFF8` | `update__12cVoidControlRC11tControlCmd` | 8 | MATCH |
| `_Unknown/tu_0013CFF8` | `loseFocus__17cResetWaitControli` | 56 | MATCH |
| `_Unknown/tu_0013CFF8` | `gainFocus__17cResetWaitControli` | 8 | MATCH |
| `_Unknown/tu_0013CFF8` | `update__17cResetWaitControlRC11tControlCmd` | 560 | MATCH |
| `_Unknown/tu_0013CFF8` | `writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013CFF8` | `readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013CFF8` | `_GLOBAL_$I$func_0013CFF8__18cFinishLineControl` | 232 | MATCH |
| `_Unknown/tu_0013DB40` | `gainFocus__17cRailSlideControli` | 928 | 85.6% |
| `_Unknown/tu_0013DB40` | `update__17cRailSlideControlRC11tControlCmd` | 560 | MATCH |
| `_Unknown/tu_0013DB40` | `loseFocus__17cRailSlideControli` | 16 | MATCH |
| `_Unknown/tu_0013DB40` | `func_0013E120__17cRailSlideControl` | 256 | MATCH |
| `_Unknown/tu_0013DB40` | `func_0013E220` | 680 | MATCH |
| `_Unknown/tu_0013DB40` | `writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013DB40` | `readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013DB40` | `_GLOBAL_$I$gainFocus__17cRailSlideControli` | 88 | MATCH |
| `_Unknown/tu_0013E580` | `gainFocus__15cWipeOutControli` | 48 | MATCH |
| `_Unknown/tu_0013E580` | `update__15cWipeOutControlRC11tControlCmd` | 144 | MATCH |
| `_Unknown/tu_0013E580` | `loseFocus__15cWipeOutControli` | 8 | MATCH |
| `_Unknown/tu_0013E580` | `update__22cWipeOutRecoverControlRC11tControlCmd` | 200 | MATCH |
| `_Unknown/tu_0013E580` | `loseFocus__22cWipeOutRecoverControli` | 72 | MATCH |
| `_Unknown/tu_0013E580` | `_GLOBAL_$I$gainFocus__15cWipeOutControli` | 232 | MATCH |
| `_Unknown/tu_0013E840` | `gainFocus__10cAirMotioni` | 72 | MATCH |
| `_Unknown/tu_0013E840` | `loseFocus__10cAirMotioni` | 16 | MATCH |
| `_Unknown/tu_0013E840` | `resolve__10cAirMotion` | 2520 | MATCH |
| `_Unknown/tu_0013E840` | `func_0013F270__10cAirMotionfff` | 768 | MATCH |
| `_Unknown/tu_0013E840` | `writeToReplayFrame__10cAirMotionP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013E840` | `readFromReplayFrame__10cAirMotionP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013E840` | `_GLOBAL_$I$gainFocus__10cAirMotioni` | 88 | MATCH |
| `_Unknown/tu_0013E840` | `func_0013F628` | 8 | MATCH |
| `_Unknown/tu_0013E840` | `func_0013F630` | 48 | MATCH |
| `_Unknown/tu_0013E840` | `gainFocus__13cGroundMotioni` | 24 | MATCH |
| `_Unknown/tu_0013F678` | `getSnowForce__13cGroundMotionPC12tAIUnknown24fff` | 224 | MATCH |
| `_Unknown/tu_0013F678` | `getBoostForce__13cGroundMotionPC12tAIUnknown24` | 624 | 86.8% |
| `_Unknown/tu_0013F678` | `getSlipForce__13cGroundMotionPC12tAIUnknown24ff` | 400 | MATCH |
| `_Unknown/tu_0013F678` | `getDigForce__13cGroundMotionPC12tAIUnknown24fff` | 344 | MATCH |
| `_Unknown/tu_0013F678` | `resolve__13cGroundMotion` | 3312 | 99.8% |
| `_Unknown/tu_0013F678` | `loseFocus__13cGroundMotioni` | 16 | MATCH |
| `_Unknown/tu_0013F678` | `writeToReplayFrame__13cGroundMotionP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_0013F678` | `readFromReplayFrame__13cGroundMotionP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_0013F678` | `_GLOBAL_$I$getSnowForce__13cGroundMotionPC12tAIUnknown24fff` | 88 | MATCH |
| `_Unknown/tu_0013F678` | `resolve__13cStaticMotion` | 8 | MATCH |
| `_Unknown/tu_00140A70` | `func_00140A70` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_00140AC8` | `gainFocus__16cRailSlideMotioni` | 72 | MATCH |
| `_Unknown/tu_00140AC8` | `resolve__16cRailSlideMotion` | 2968 | 99.2% |
| `_Unknown/tu_00140AC8` | `writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_00140AC8` | `readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_00140AC8` | `_GLOBAL_$I$gainFocus__16cRailSlideMotioni` | 88 | MATCH |
| `_Unknown/tu_00140AC8` | `func_00141760__5tquatffff` | 24 | MATCH |
| `_Unknown/tu_00141778` | `gainFocus__14cWipeOutMotioni` | 288 | MATCH |
| `_Unknown/tu_00141778` | `resolve__14cWipeOutMotion` | 4936 | MATCH |
| `_Unknown/tu_00141778` | `loseFocus__14cWipeOutMotioni` | 8 | MATCH |
| `_Unknown/tu_00141778` | `func_00142BE8__14cWipeOutMotion` | 832 | 97.5% |
| `_Unknown/tu_00141778` | `func_00142F28__14cWipeOutMotion` | 464 | MATCH |
| `_Unknown/tu_00141778` | `func_001430F8__14cWipeOutMotionfP14tIntersectInfo` | 1272 | MATCH |
| `_Unknown/tu_00141778` | `func_001435F0__14cWipeOutMotionfP14tIntersectInfo` | 2720 | 99.5% |
| `_Unknown/tu_00141778` | `func_00144090__14cWipeOutMotionP8cBoarder` | 8 | MATCH |
| `_Unknown/tu_00141778` | `func_00144098__14cWipeOutMotionP15cControllerNode` | 424 | MATCH |
| `_Unknown/tu_00141778` | `func_00144240__14cWipeOutMotionP11cRollerNode` | 1144 | MATCH |
| `_Unknown/tu_00141778` | `func_001446B8__14cWipeOutMotion` | 1848 | MATCH |
| `_Unknown/tu_00141778` | `func_00144DF0__14cWipeOutMotion` | 560 | MATCH |
| `_Unknown/tu_00141778` | `func_00145020__14cWipeOutMotionPC12tAIUnknown24ff` | 216 | MATCH |
| `_Unknown/tu_00141778` | `func_001450F8__14cWipeOutMotion` | 1160 | MATCH |
| `_Unknown/tu_00141778` | `writeToReplayFrame__14cWipeOutMotionP14cBxReplayFrame` | 88 | MATCH |
| `_Unknown/tu_00141778` | `readFromReplayFrame__14cWipeOutMotionP14cBxReplayFrame` | 80 | MATCH |
| `_Unknown/tu_00141778` | `gainFocus__21cWipeOutRecoverMotioni` | 48 | MATCH |
| `_Unknown/tu_00141778` | `loseFocus__21cWipeOutRecoverMotioni` | 48 | MATCH |
| `_Unknown/tu_00141778` | `resolve__21cWipeOutRecoverMotion` | 1240 | 98.1% |
| `_Unknown/tu_00141778` | `writeToReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_00141778` | `readFromReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_00141778` | `_GLOBAL_$I$gainFocus__14cWipeOutMotioni` | 88 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C18__10cRigidBodyRC8t4Vector` | 8 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C20` | 32 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C40` | 24 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C58` | 8 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C60` | 48 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C90` | 8 | MATCH |
| `_Unknown/tu_00141778` | `func_00145C98` | 24 | MATCH |
| `_Unknown/tu_00141778` | `func_00145CB0` | 24 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00145CC8` | 1480 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146290__12cUnknownPool` | 184 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146348__12cUnknownPool` | 80 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146398__12cUnknownPool` | 96 | 99.5% |
| `_Unknown/tu_00145CC8` | `func_001463F8__12cUnknownPoolPv` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146418__12cUnknownPool` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146438__12cUnknownPoolPv` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `init__14cUnknown149238` | 152 | MATCH |
| `_Unknown/tu_00145CC8` | `purge__14cUnknown149238` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `getItem__14cUnknown149238i` | 24 | MATCH |
| `_Unknown/tu_00145CC8` | `reset__14cUnknown149238Pv` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146538__12cUnknownPool` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146558__12cUnknownPoolPv` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146560` | 288 | MATCH |
| `_Unknown/tu_00145CC8` | `purge__14cUnknown149218` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `getItem__14cUnknown149218i` | 24 | MATCH |
| `_Unknown/tu_00145CC8` | `reset__14cUnknown149218Pv` | 40 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001466F8__17tUnknownAnimEntryi` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146718__17tUnknownAnimEntryiP14cUnknown147658` | 72 | 93.6% |
| `_Unknown/tu_00145CC8` | `func_00146760__17tUnknownAnimEntryPCci` | 80 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001467B0__17tUnknownAnimEntryP16tUnknownAnimFile` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001467E0__17tUnknownAnimEntry` | 72 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146828__17tUnknownAnimEntryP13cAsyncBigFile` | 168 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001468D0__17tUnknownAnimEntryP13cAsyncBigFilePCci` | 64 | MATCH |
| `_Unknown/tu_00145CC8` | `__14cUnknown146910` | 168 | 94.2% |
| `_Unknown/tu_00145CC8` | `func_001469B8__14cUnknown146910ii` | 272 | 94.7% |
| `_Unknown/tu_00145CC8` | `func_00146AC8__14cUnknown146910i` | 40 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146AF0__14cUnknown146910i` | 112 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146B60__14cUnknown146910i` | 144 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146BF0__14cUnknown146910` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146C20__14cUnknown146910` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146C50__14cUnknown146910` | 184 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146D08__14cUnknown146910` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00146D10__14cUnknown146910` | 224 | 88.4% |
| `_Unknown/tu_00145CC8` | `func_00146DF0__14cUnknown146910` | 216 | 87.9% |
| `_Unknown/tu_00145CC8` | `func_00146EC8__14cUnknown146910` | 232 | 87.0% |
| `_Unknown/tu_00145CC8` | `func_00146FB0__14cUnknown146910` | 216 | 83.6% |
| `_Unknown/tu_00145CC8` | `func_00147088__14cUnknown146910` | 176 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147138__FPvi` | 768 | 71.3% |
| `_Unknown/tu_00145CC8` | `func_00147438__FPv` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147440` | 464 | 89.7% |
| `_Unknown/tu_00145CC8` | `__14cUnknown147658` | 72 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147658__14cUnknown147658ii` | 24 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147670` | 440 | 57.2% |
| `_Unknown/tu_00145CC8` | `func_00147828` | 160 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001478C8` | 216 | 71.6% |
| `_Unknown/tu_00145CC8` | `func_001479A0__14cUnknown149138i` | 136 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147A28` | 240 | 86.7% |
| `_Unknown/tu_00145CC8` | `func_00147B18` | 224 | 61.4% |
| `_Unknown/tu_00145CC8` | `func_00147BF8` | 208 | 62.5% |
| `_Unknown/tu_00145CC8` | `func_00147CC8__14cUnknown149138` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147CE8__FP14cUnknown149138` | 112 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147D58` | 184 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147E10` | 248 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00147F08` | 472 | 63.8% |
| `_Unknown/tu_00145CC8` | `func_001480E0` | 64 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148120` | 1168 | 96.1% |
| `_Unknown/tu_00145CC8` | `func_001485B0` | 184 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148668__14cUnknown148998i` | 96 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001486C8` | 152 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148760__14cUnknown148998f` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148798__14cUnknown148998i` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001487C8` | 128 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148848` | 208 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148918` | 128 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148998__14cUnknown148998i` | 64 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001489D8__14cUnknown148998i` | 64 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148A18` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148A38__14cUnknown148998` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148A70__14cUnknown148998i` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148AA8__14cUnknown148998` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `_$_14cUnknown146910` | 144 | MATCH |
| `_Unknown/tu_00145CC8` | `_GLOBAL_$D$D_002795B8` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `_GLOBAL_$I$D_002795B8` | 96 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148BD8__14cUnknown148BD8ii` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148BE8` | 192 | 99.6% |
| `_Unknown/tu_00145CC8` | `func_00148CA8` | 80 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148CF8` | 56 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148D30__14cUnknown149138P15cUnknownHandler` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148D38__14cUnknown149138P15cUnknownHandler` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148D40__14cUnknown149138` | 72 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148D88__14cUnknown149138` | 40 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DB0__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DB8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DC8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DD8__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DE0__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DE8__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DF0__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148DF8__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E00__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E10__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E18__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E28__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E38__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E48__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E58__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E68__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E78__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E88__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148E98__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148EA8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148EB8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148EC8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148ED8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148EE8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148EF8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F08__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F18__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F28__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F38__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F48__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F58__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F68__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F78__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F88__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148F98__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FA8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FB8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FC8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FD8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FE8__14cUnknown149138` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00148FF8__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149000__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149008__14cUnknown149138if` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149018__14cUnknown149138i` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149028__14cUnknown149138if` | 48 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149058__14cUnknown149138i` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149068__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149070__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149078__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149080__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149088__14cUnknown149138i` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149090__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149098__14cUnknown149138iP12cUnknownClip` | 24 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001490B0__14cUnknown149138i` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001490C0__14cUnknown149138i` | 16 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001490D0` | 88 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149128__14cUnknown149138` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149130__14cUnknown149138P13cUnknownRider` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149138` | 128 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001491B8__14cUnknown146910Pv` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `func_001491C0__14cUnknown146910Pv` | 8 | MATCH |
| `_Unknown/tu_00145CC8` | `_$_17tUnknownAnimEntry` | 80 | MATCH |
| `_Unknown/tu_00145CC8` | `__14cUnknown149218` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `__14cUnknown149238` | 32 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149258` | 200 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149320__FPv` | 104 | MATCH |
| `_Unknown/tu_00145CC8` | `func_00149388__FPv` | 104 | MATCH |
| `_Unknown/tu_001493F0` | `func_001493F0__Fiiiiiii` | 576 | 88.3% |
| `_Unknown/tu_001493F0` | `func_00149630__Fiiiiii` | 456 | 99.6% |
| `_Unknown/tu_001493F0` | `func_001497F8__Fiiiiiii` | 112 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149868__Fiiiiiii` | 112 | MATCH |
| `_Unknown/tu_001493F0` | `func_001498D8` | 264 | MATCH |
| `_Unknown/tu_001493F0` | `func_001499E0` | 176 | 90.9% |
| `_Unknown/tu_001493F0` | `func_00149A90` | 264 | 98.4% |
| `_Unknown/tu_001493F0` | `func_00149B98` | 224 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149C78` | 176 | 90.9% |
| `_Unknown/tu_001493F0` | `func_00149D28` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149DD0__Fiiiiiii` | 112 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149E40__Fiiiiiii` | 112 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149EB0` | 152 | MATCH |
| `_Unknown/tu_001493F0` | `func_00149F48` | 432 | 94.5% |
| `_Unknown/tu_001493F0` | `func_0014A0F8` | 208 | 92.3% |
| `_Unknown/tu_001493F0` | `func_0014A1C8` | 1016 | 98.9% |
| `_Unknown/tu_001493F0` | `func_0014A5C0` | 1256 | 97.3% |
| `_Unknown/tu_001493F0` | `func_0014AAA8__Fv` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014AAB0` | 104 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014AB18__FPvP14cUnknown149138` | 88 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014AB70__FPvP14cUnknown149138` | 88 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014ABC8` | 2440 | 91.0% |
| `_Unknown/tu_001493F0` | `func_0014B550` | 568 | 94.9% |
| `_Unknown/tu_001493F0` | `func_0014B788__Fv` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B790__FPvP14cUnknown149138` | 96 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B7F0__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B830__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B870__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B8B0__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B8F0` | 112 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B960__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014B9A0` | 424 | 88.4% |
| `_Unknown/tu_001493F0` | `func_0014BB48__FPvP14cUnknown149138P14tUnknown1EAC20` | 80 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BB98` | 464 | 90.6% |
| `_Unknown/tu_001493F0` | `func_0014BD68` | 192 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BE28__FPvP14cUnknown149138P14tUnknown1EAC20` | 80 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BE78__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BEB8__FPvP14cUnknown149138P14tUnknown1EAC20` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BEF8__FPvP14cUnknown149138P14tUnknown1EAC20i` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BF30` | 88 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BF88` | 88 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014BFE0` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014C020` | 208 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014C0F0` | 224 | 84.3% |
| `_Unknown/tu_001493F0` | `func_0014C1D0` | 2408 | 79.0% |
| `_Unknown/tu_001493F0` | `func_0014CB38` | 480 | 69.7% |
| `_Unknown/tu_001493F0` | `func_0014CD18__Fiiii` | 12496 | MATCH |
| `_Unknown/tu_001493F0` | `func_0014FDE8` | 1552 | MATCH |
| `_Unknown/tu_001493F0` | `func_001503F8` | 72 | 97.2% |
| `_Unknown/tu_001493F0` | `func_00150440__FP14cUnknown151980i` | 32 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150460__FP14cUnknown151980` | 72 | MATCH |
| `_Unknown/tu_001493F0` | `func_001504A8` | 928 | 97.5% |
| `_Unknown/tu_001493F0` | `func_00150848` | 456 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150A10` | 592 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150C60` | 456 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150E28__14cUnknown151980` | 80 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150E78__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150EA0__14cUnknown151980` | 64 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150EE0__14cUnknown151980` | 48 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150F10__14cUnknown151980` | 96 | MATCH |
| `_Unknown/tu_001493F0` | `func_00150F70` | 256 | 92.7% |
| `_Unknown/tu_001493F0` | `func_00151070` | 256 | 92.7% |
| `_Unknown/tu_001493F0` | `func_00151170` | 360 | 94.1% |
| `_Unknown/tu_001493F0` | `func_001512D8__14cUnknown151928P16tUnknownPointers` | 24 | MATCH |
| `_Unknown/tu_001493F0` | `func_001512F0__FPv` | 160 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151390` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151438` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_001514E0__FPv` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151588` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151630` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_001516D8` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151780` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151828` | 168 | MATCH |
| `_Unknown/tu_001493F0` | `_GLOBAL_$I$func_001493F0__Fiiiiiii` | 88 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151928__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151930__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151938__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151940__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151948__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151950__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151958__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151960__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151968__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151970__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151978__14cUnknown151928` | 8 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151980__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_001519B8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_001519F0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151A28__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151A60__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151A98__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151AD0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151B08__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151B40__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151B78__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151BB0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151BE8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151C20__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151C58__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151C90__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151CC8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151D00__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151D38__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151D70__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151DA8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151DE0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151E18__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151E50__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151E88__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151EC0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151EF8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151F30__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151F68__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151FA0__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00151FD8__14cUnknown151980` | 56 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152010__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152038__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152060__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152088__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001520B0__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001520D8__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152100__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152128__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152150__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152178__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001521A0__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001521C8__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001521F0__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152218__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152240__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152268__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152290__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001522B8__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_001522E0__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152308__14cUnknown151980` | 40 | MATCH |
| `_Unknown/tu_001493F0` | `func_00152330__14cUnknown151980` | 80 | MATCH |
| `main/gamedata` | `func_00152380__FPC14tUnknown27BFE8T0` | 16 | MATCH |
| `main/gamedata` | `__15tAIUnknownTable` | 48 | MATCH |
| `main/gamedata` | `_$_15tAIUnknownTable` | 64 | MATCH |
| `main/gamedata` | `func_00152400__15tAIUnknownTable` | 64 | MATCH |
| `main/gamedata` | `func_00152440__15tAIUnknownTable` | 2152 | 98.7% |
| `main/gamedata` | `func_00152CA8__15tAIUnknownTable` | 336 | 68.8% |
| `main/gamedata` | `func_00152DF8__15tAIUnknownTable` | 176 | 98.3% |
| `main/gamedata` | `func_00152EA8__15tAIUnknownTable` | 32 | MATCH |
| `main/gamedata` | `func_00152EC8__15tAIUnknownTable` | 32 | MATCH |
| `main/gamedata` | `func_00152EE8__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00152F20__15tAIUnknownTable` | 168 | MATCH |
| `main/gamedata` | `func_00152FC8__15tAIUnknownTable` | 88 | MATCH |
| `main/gamedata` | `func_00153020__15tAIUnknownTable` | 3896 | 99.2% |
| `main/gamedata` | `func_00153F58__15tAIUnknownTableii` | 56 | MATCH |
| `main/gamedata` | `func_00153F90__15tAIUnknownTablei` | 232 | MATCH |
| `main/gamedata` | `func_00154078` | 48 | 81.1% |
| `main/gamedata` | `func_001540A8__15tAIUnknownTableii` | 368 | MATCH |
| `main/gamedata` | `func_00154218__15tAIUnknownTablei` | 72 | MATCH |
| `main/gamedata` | `func_00154260__15tAIUnknownTable` | 400 | 93.4% |
| `main/gamedata` | `func_001543F0__15tAIUnknownTable` | 296 | MATCH |
| `main/gamedata` | `func_00154518__15tAIUnknownTable` | 96 | MATCH |
| `main/gamedata` | `func_00154578__15tAIUnknownTablei` | 32 | MATCH |
| `main/gamedata` | `func_00154598__15tAIUnknownTablei` | 120 | MATCH |
| `main/gamedata` | `func_00154610__15tAIUnknownTablei` | 264 | MATCH |
| `main/gamedata` | `func_00154718__15tAIUnknownTablei` | 112 | MATCH |
| `main/gamedata` | `func_00154788__15tAIUnknownTableii` | 128 | MATCH |
| `main/gamedata` | `func_00154808__15tAIUnknownTableii` | 128 | MATCH |
| `main/gamedata` | `func_00154888__15tAIUnknownTableii` | 152 | MATCH |
| `main/gamedata` | `func_00154920__15tAIUnknownTable` | 40 | MATCH |
| `main/gamedata` | `func_00154948__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00154998__15tAIUnknownTablei` | 160 | MATCH |
| `main/gamedata` | `func_00154A38__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00154A70__15tAIUnknownTablei` | 64 | MATCH |
| `main/gamedata` | `func_00154AB0__15tAIUnknownTablei` | 144 | MATCH |
| `main/gamedata` | `func_00154B40__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00154B78` | 232 | 89.3% |
| `main/gamedata` | `func_00154C60__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00154C98__15tAIUnknownTablei` | 48 | MATCH |
| `main/gamedata` | `func_00154CC8__15tAIUnknownTableii` | 336 | 75.3% |
| `main/gamedata` | `func_00154E18__15tAIUnknownTableii` | 328 | 66.3% |
| `main/gamedata` | `func_00154F60__15tAIUnknownTableiP14tAIUnknownStat` | 176 | 99.3% |
| `main/gamedata` | `func_00155010__15tAIUnknownTableiiP14tAIUnknownStat` | 184 | 82.1% |
| `main/gamedata` | `func_001550C8__15tAIUnknownTableiiP14tAIUnknownStat` | 176 | MATCH |
| `main/gamedata` | `func_00155178__15tAIUnknownTablei` | 280 | MATCH |
| `main/gamedata` | `func_00155290__15tAIUnknownTablei` | 224 | MATCH |
| `main/gamedata` | `func_00155370__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_001553A8__15tAIUnknownTableiPCc` | 352 | MATCH |
| `main/gamedata` | `func_00155508__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00155558__15tAIUnknownTableii` | 96 | MATCH |
| `main/gamedata` | `func_001555B8__15tAIUnknownTableii` | 88 | MATCH |
| `main/gamedata` | `func_00155610__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00155660__15tAIUnknownTableii` | 96 | MATCH |
| `main/gamedata` | `func_001556C0__15tAIUnknownTableii` | 88 | MATCH |
| `main/gamedata` | `func_00155718__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00155768__15tAIUnknownTableii` | 96 | MATCH |
| `main/gamedata` | `func_001557C8__15tAIUnknownTableii` | 88 | MATCH |
| `main/gamedata` | `func_00155820__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00155870__15tAIUnknownTableii` | 96 | MATCH |
| `main/gamedata` | `func_001558D0__15tAIUnknownTableii` | 88 | MATCH |
| `main/gamedata` | `func_00155928__15tAIUnknownTablei` | 80 | MATCH |
| `main/gamedata` | `func_00155978__15tAIUnknownTableii` | 96 | MATCH |
| `main/gamedata` | `func_001559D8__15tAIUnknownTableii` | 88 | MATCH |
| `main/gamedata` | `func_00155A30__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155A68__15tAIUnknownTableiUc` | 72 | MATCH |
| `main/gamedata` | `func_00155AB0__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155AE8__15tAIUnknownTableii` | 72 | MATCH |
| `main/gamedata` | `func_00155B30__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155B68__15tAIUnknownTableii` | 72 | MATCH |
| `main/gamedata` | `func_00155BB0__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155BE8__15tAIUnknownTableii` | 72 | MATCH |
| `main/gamedata` | `func_00155C30__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155C68__15tAIUnknownTableii` | 72 | MATCH |
| `main/gamedata` | `func_00155CB0__15tAIUnknownTablei` | 56 | MATCH |
| `main/gamedata` | `func_00155CE8__15tAIUnknownTableii` | 72 | MATCH |
| `main/gamedata` | `func_00155D30__15tAIUnknownTable` | 936 | 82.9% |
| `main/gamedata` | `func_001560D8__15tAIUnknownTablei` | 120 | MATCH |
| `main/gamedata` | `func_00156150__15tAIUnknownTableP10tRiderSlotP9tBoardDefP15tRiderCourseDefP14tAIUnknownStat` | 280 | 97.1% |
| `main/gamedata` | `func_00156268__15tAIUnknownTable` | 240 | MATCH |
| `main/gamedata` | `func_00156358__15tAIUnknownTableP9tRiderDefP12tRiderRecord` | 48 | 75.0% |
| `main/gamedata` | `func_00156388__15tAIUnknownTable` | 128 | MATCH |
| `main/gamedata` | `func_00156408__15tAIUnknownTable` | 288 | MATCH |
| `main/gamedata` | `func_00156528__15tAIUnknownTable` | 240 | MATCH |
| `main/gamedata` | `func_00156618__15tAIUnknownTable` | 256 | MATCH |
| `main/gamedata` | `func_00156718__15tAIUnknownTable` | 632 | 96.5% |
| `main/gamedata` | `func_00156990__15tAIUnknownTable` | 392 | 98.0% |
| `main/gamedata` | `func_00156B18__15tAIUnknownTablei` | 96 | MATCH |
| `main/gamedata` | `func_00156B78__15tAIUnknownTablei` | 16 | MATCH |
| `main/gamedata` | `func_00156B88__15tAIUnknownTablei` | 544 | 78.3% |
| `main/gamedata` | `func_00156DA8__15tAIUnknownTable` | 64 | MATCH |
| `main/gamedata` | `func_00156DE8__15tAIUnknownTable` | 48 | MATCH |
| `main/gamedata` | `func_00156E18__15tAIUnknownTable` | 40 | 31.8% |
| `main/gamedata` | `func_00156E40__15tAIUnknownTable` | 80 | MATCH |
| `main/gamedata` | `func_00156E90__11tCoursePartii` | 112 | MATCH |
| `main/gamedata` | `func_00156F00__FP11tCoursePartiPC12tCourseEntry` | 224 | MATCH |
| `main/gamedata` | `func_00156FE0__15tAIUnknownTable` | 520 | 64.0% |
| `main/gamedata` | `func_001571E8__15tAIUnknownTable` | 56 | MATCH |
| `main/gamedata` | `_GLOBAL_$D$D_0027A598` | 16 | MATCH |
| `main/gamedata` | `_GLOBAL_$I$D_0027A598` | 96 | MATCH |
| `_Unknown/tu_00157290` | `func_00157290__FPP13tUnknownNamedT0` | 40 | MATCH |
| `_Unknown/tu_00157290` | `func_001572B8__FPP13tUnknownNamedT0` | 24 | MATCH |
| `_Unknown/tu_00157290` | `__14cUnknown1572D0` | 5376 | 79.8% |
| `_Unknown/tu_00157290` | `_$_14cUnknown1572D0` | 32 | MATCH |
| `_Unknown/tu_00157290` | `func_001587F0__Fv` | 24 | MATCH |
| `_Unknown/tu_00157290` | `func_00158808__15tAIUnknownTableP10tRiderSlotP11tRacePlayer` | 1136 | 80.7% |
| `_Unknown/tu_00157290` | `func_00158C78__15tAIUnknownTableP9tRiderDefPCcP11tRacePlayer` | 944 | 76.1% |
| `_Unknown/tu_00157290` | `func_00159028__15tAIUnknownTableiii` | 80 | MATCH |
| `_Unknown/tu_00157290` | `func_00159078__15tAIUnknownTableiii` | 64 | MATCH |
| `_Unknown/tu_00157290` | `func_001590B8__15tAIUnknownTableiii` | 64 | MATCH |
| `_Unknown/tu_00157290` | `func_001590F8__15tAIUnknownTableiii` | 64 | MATCH |
| `_Unknown/tu_00157290` | `func_00159138__15tAIUnknownTableiii` | 64 | MATCH |
| `_Unknown/tu_00157290` | `func_00159178__15tAIUnknownTablePUcPCi` | 136 | MATCH |
| `_Unknown/tu_00157290` | `func_00159200__FPv` | 104 | MATCH |
| `_Unknown/tu_00159268` | `func_00159268__Fi` | 48 | 72.8% |
| `_Unknown/tu_00159268` | `func_00159298__FiPi` | 72 | MATCH |
| `_Unknown/tu_00159268` | `func_001592E0__FiPi` | 72 | MATCH |
| `_Unknown/tu_00159268` | `func_00159328__Fii` | 96 | MATCH |
| `_Unknown/tu_00159268` | `func_00159388__Fi` | 24 | MATCH |
| `_Unknown/tu_00159268` | `func_001593A0__FPC11tUnknownKeyT0` | 16 | MATCH |
| `_Unknown/tu_00159268` | `__14tAIUnknown320C` | 40 | MATCH |
| `_Unknown/tu_00159268` | `_$_14tAIUnknown320C` | 8 | MATCH |
| `_Unknown/tu_00159268` | `func_001593E0__14tAIUnknown320CP10tRiderSlot` | 48 | 89.8% |
| `_Unknown/tu_00159268` | `func_00159410__14tAIUnknown320C` | 96 | MATCH |
| `_Unknown/tu_00159268` | `func_00159470__14tAIUnknown320C` | 8 | MATCH |
| `_Unknown/tu_00159268` | `func_00159478__14tAIUnknown320C` | 360 | 97.6% |
| `_Unknown/tu_00159268` | `func_001595E0__14tAIUnknown320C` | 8 | MATCH |
| `_Unknown/tu_00159268` | `func_001595E8__14tAIUnknown320C` | 848 | 84.7% |
| `_Unknown/tu_00159268` | `func_00159938__14tAIUnknown320C` | 160 | MATCH |
| `_Unknown/tu_00159268` | `func_001599D8` | 2488 | 75.0% |
| `_Unknown/tu_00159268` | `func_0015A390__FP14tAIUnknown320Cii` | 208 | MATCH |
| `_Unknown/tu_00159268` | `func_0015A460__FP14tAIUnknown320C` | 56 | 77.9% |
| `_Unknown/tu_00159268` | `func_0015A498__FP14tAIUnknown320C` | 216 | 64.2% |
| `_Unknown/tu_00159268` | `func_0015A570__FP14tAIUnknown320CUi` | 48 | 71.1% |
| `_Unknown/tu_00159268` | `func_0015A5A0__FP14tAIUnknown320C` | 264 | MATCH |
| `_Unknown/tu_00159268` | `func_0015A6A8__FP14tAIUnknown320C` | 8 | MATCH |
| `_Unknown/tu_00159268` | `func_0015A6B0__FP14tAIUnknown320C` | 480 | 75.1% |
| `_Unknown/tu_00159268` | `func_0015A890` | 352 | 93.2% |
| `_Unknown/tu_00159268` | `_GLOBAL_$I$func_00159268__Fi` | 88 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015AA48__10tCamTargeti` | 3248 | 84.9% |
| `_Unknown/tu_0015AA48` | `__9cBxCamera` | 536 | 96.0% |
| `_Unknown/tu_0015AA48` | `func_0015B910__9cBxCamera` | 112 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015B980__9cBxCamera` | 560 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015BBB0__FPc` | 40 | 52.4% |
| `_Unknown/tu_0015AA48` | `func_0015BBD8__9cBxCamera` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015BBE0` | 200 | 93.9% |
| `_Unknown/tu_0015AA48` | `func_0015BCA8__9cBxCamerai` | 128 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015BD28__9cBxCamera` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015BD30__9cBxCamera` | 400 | 91.4% |
| `_Unknown/tu_0015AA48` | `func_0015BEC0__Fff` | 128 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015BF40__9cBxCamera` | 1808 | 94.9% |
| `_Unknown/tu_0015AA48` | `func_0015C650__9cBxCameraPCc` | 624 | 81.1% |
| `_Unknown/tu_0015AA48` | `func_0015C8C0__9cBxCamera` | 176 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015C970__Fv` | 16 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015C980` | 16 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015C990__9cBxCameraR9CamCamera` | 24 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015C9A8__9cBxCameraPCc` | 40 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015C9D0__9cBxCameraPCc` | 152 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015CA68__9cBxCameraPCcT1f` | 1624 | 85.1% |
| `_Unknown/tu_0015AA48` | `func_0015D0C0__9cBxCameraPCcT1if` | 1344 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015D600__9cBxCameraPCcT1fffiii` | 440 | 97.3% |
| `_Unknown/tu_0015AA48` | `func_0015D7B8__9cBxCameraPCcfi` | 216 | 77.9% |
| `_Unknown/tu_0015AA48` | `func_0015D890__9cBxCamera` | 64 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015D8D0__9cBxCamera` | 304 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015DA00__9cBxCameraPCc` | 96 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015DA60` | 56 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015DA98__9cBxCameraPCc` | 48 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015DAC8` | 128 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015DB48__9cBxCamera` | 1664 | 94.7% |
| `_Unknown/tu_0015AA48` | `func_0015E1C8` | 824 | 85.5% |
| `_Unknown/tu_0015AA48` | `func_0015E500__9cBxCameraP15tCamDirectorCue` | 1376 | 76.5% |
| `_Unknown/tu_0015AA48` | `func_0015EA60__9cBxCamera` | 304 | 92.5% |
| `_Unknown/tu_0015AA48` | `func_0015EB90__9cBxCamera` | 88 | 73.3% |
| `_Unknown/tu_0015AA48` | `func_0015EBE8__9cBxCamera` | 1304 | 89.4% |
| `_Unknown/tu_0015AA48` | `func_0015F100__9cBxCamera` | 80 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F150__9cBxCamerai` | 32 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F170__9cBxCamerai` | 96 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F1D0__Fv` | 16 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F1E0` | 96 | stub |
| `_Unknown/tu_0015AA48` | `func_0015F240` | 8 | stub |
| `_Unknown/tu_0015AA48` | `func_0015F248` | 8 | stub |
| `_Unknown/tu_0015AA48` | `func_0015F250__9cBxCamera` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F258` | 24 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F270__9cBxCamera` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `_$_9cBxCamera` | 192 | 99.9% |
| `_Unknown/tu_0015AA48` | `_$_8CamScene` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F340` | 8 | MATCH (compiled as `_$_7CamPath`) |
| `_Unknown/tu_0015AA48` | `_$_12CamAnimation` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `_$_9CamCamera` | 8 | MATCH |
| `_Unknown/tu_0015AA48` | `_$_14cOfflineObject` | 40 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F380` | 48 | 14.2% |
| `_Unknown/tu_0015AA48` | `func_0015F3B0` | 48 | MATCH |
| `_Unknown/tu_0015AA48` | `func_0015F3E0__FPv` | 104 | MATCH |
| `camera/camcontrol` | `__11cCamControli` | 96 | MATCH |
| `camera/camcontrol` | `_$_11cCamControl` | 88 | MATCH |
| `camera/camcontrol` | `func_0015F500__FPvT0` | 40 | MATCH |
| `camera/camcontrol` | `func_0015F528__Fv` | 48 | MATCH |
| `camera/camcontrol` | `func_0015F558__Fv` | 232 | MATCH |
| `camera/camcontrol` | `update__11cCamControl` | 192 | MATCH |
| `camera/camcontrol` | `func_0015F700__Fii` | 240 | MATCH |
| `camera/camcontrol` | `func_0015F7F0__Fi` | 56 | MATCH |
| `camera/camcontrol` | `func_0015F828__Fv` | 8 | MATCH |
| `camera/camcontrol` | `func_0015F830__Fi` | 680 | MATCH |
| `camera/camcontrol` | `func_00186DC8__11cCamControl` | 8 | MATCH |
| `camera/camcontrol` | `func_0015FAE0__FPfT0T0T0Pi` | 192 | MATCH |
| `camera/camcontrol` | `func_0015FBA0__Fffffii` | 440 | MATCH |
| `camera/camcontrol` | `func_0015FD58__Fif` | 448 | MATCH |
| `camera/camcontrol` | `func_0015FF18__Fv` | 8 | MATCH |
| `camera/camcontrol` | `_GLOBAL_$D$__11cCamControli` | 120 | stub |
| `camera/camcontrol` | `_GLOBAL_$I$__11cCamControli` | 288 | stub |
| `camera/camcontrol` | `func_001600B8__Fv` | 8 | MATCH |
| `camera/camcontrol` | `func_001600C0__Fv` | 16 | MATCH |
| `camera/camcontrol` | `func_001600D0__Fv` | 8 | MATCH |
| `camera/camcontrol` | `func_001600D8` | 8 | stub |
| `camera/camcontrol` | `func_001600E0` | 8 | MATCH (compiled as `_$_9CamCamera`) |
| `camera/camcontrol` | `func_001600E8` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `camera/camcontrol` | `func_00160110` | 8 | MATCH |
| `camera/camcontrol` | `func_00160118__FPv` | 104 | MATCH |
| `_Unknown/tu_00160180` | `func_00160180` | 8 | MATCH |
| `_Unknown/tu_00160180` | `_GLOBAL_$I$func_00160180` | 88 | MATCH |
| `_Unknown/tu_001601E0` | `__12CamAnimationPCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_001601E0` | `__12CamAnimationPCcT1PPvT3` | 64 | MATCH |
| `_Unknown/tu_001601E0` | `func_00160260__12CamAnimationibRC8t4Vectorf` | 144 | MATCH |
| `_Unknown/tu_001601E0` | `func_001602F0__12CamAnimation` | 232 | MATCH |
| `_Unknown/tu_001601E0` | `func_001603D8__12CamAnimation` | 104 | MATCH |
| `_Unknown/tu_001601E0` | `_GLOBAL_$I$__12CamAnimationPCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_001601E0` | `func_00160498` | 8 | MATCH (compiled as `_$_12CamAnimation`) |
| `_Unknown/tu_001601E0` | `func_001604A0` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_001601E0` | `func_001604C8__FPv` | 104 | MATCH |
| `_Unknown/tu_00160530` | `__9CamCameraPCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_00160530` | `func_00160570__9CamCamera` | 16 | MATCH |
| `_Unknown/tu_00160530` | `func_00160580__9CamCamera` | 24 | MATCH |
| `_Unknown/tu_00160530` | `_GLOBAL_$I$__9CamCameraPCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_00160530` | `func_001605F0` | 8 | MATCH (compiled as `_$_9CamCamera`) |
| `_Unknown/tu_00160530` | `func_001605F8` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_00160530` | `func_00160620__FPv` | 104 | MATCH |
| `_Unknown/tu_00160688` | `func_00160688__FPCci` | 80 | MATCH |
| `_Unknown/tu_00160688` | `func_001606D8__FPPvi` | 16 | MATCH |
| `_Unknown/tu_00160688` | `func_001606E8__FPPviPCci` | 208 | MATCH |
| `_Unknown/tu_00160688` | `func_001607B8__FPPvPCc` | 112 | MATCH |
| `_Unknown/tu_00160688` | `func_00160828__FPPvPCci` | 200 | MATCH |
| `_Unknown/tu_00160688` | `func_001608F0__FPPvPCcT1i` | 216 | MATCH |
| `_Unknown/tu_00160688` | `func_001609C8__FPPvi` | 88 | MATCH |
| `_Unknown/tu_00160688` | `func_00160A20__FPPvPvi` | 80 | MATCH |
| `_Unknown/tu_00160688` | `func_00160A70` | 48 | MATCH |
| `_Unknown/tu_00160688` | `func_00160AA0__14cOfflineObjectPCcPPvT2i` | 104 | MATCH |
| `_Unknown/tu_00160688` | `func_00160B08__14cOfflineObjectPCcT1PPvT3i` | 176 | MATCH |
| `_Unknown/tu_00160688` | `_GLOBAL_$I$func_00160688__FPCci` | 88 | MATCH |
| `_Unknown/tu_00160C10` | `__11CamDirectorPCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_00160C10` | `_GLOBAL_$I$__11CamDirectorPCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_00160C10` | `_$_11CamDirector` | 8 | MATCH |
| `_Unknown/tu_00160C10` | `func_00160CB0` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_00160C10` | `func_00160CD8__FPv` | 104 | MATCH |
| `_Unknown/tu_00160D40` | `func_00160D40` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_00160D98` | `func_00160D98__8tCamDataP8tCamShotP10tCamTargeti` | 3536 | stub |
| `_Unknown/tu_00160D98` | `func_00161B68` | 880 | stub |
| `_Unknown/tu_00160D98` | `func_00161ED8` | 1392 | stub |
| `_Unknown/tu_00160D98` | `func_00162448__14cUnknown162448fff` | 24 | MATCH |
| `_Unknown/tu_00160D98` | `_GLOBAL_$I$func_00162448__14cUnknown162448fff` | 88 | MATCH |
| `_Unknown/tu_001624B8` | `__7CamPathPCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_001624B8` | `func_001624F8__Ffffff` | 96 | MATCH |
| `_Unknown/tu_001624B8` | `func_00162558__7CamPathP10tCamTarget` | 240 | MATCH |
| `_Unknown/tu_001624B8` | `func_00162648__7CamPathRC8tCamShotT1T1T1fPfT6` | 752 | MATCH |
| `_Unknown/tu_001624B8` | `func_00162938__7CamPathRC8tCamShotT1T1T1f` | 920 | 98.4% |
| `_Unknown/tu_001624B8` | `func_00162CD0__7CamPathP10tCamTargetPi` | 1584 | 98.0% |
| `_Unknown/tu_001624B8` | `_GLOBAL_$I$__7CamPathPCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_001624B8` | `_$_7CamPath` | 8 | MATCH |
| `_Unknown/tu_001624B8` | `func_00163360` | 8 | MATCH (compiled as `_$_9CamCamera`) |
| `_Unknown/tu_001624B8` | `func_00163368` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_001624B8` | `func_00163390` | 48 | MATCH |
| `_Unknown/tu_001624B8` | `func_001633C0__FPv` | 104 | MATCH |
| `_Unknown/tu_00163428` | `__9CamRegionPCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_00163428` | `func_00163468__9CamRegionP10tCamTarget` | 264 | MATCH |
| `_Unknown/tu_00163428` | `func_00163570__9CamRegionP10tCamTarget` | 1784 | 86.4% |
| `_Unknown/tu_00163428` | `func_00163C68__9CamRegionP10tCamTargetT1i` | 176 | MATCH |
| `_Unknown/tu_00163428` | `_GLOBAL_$I$__9CamRegionPCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_00163428` | `_$_9CamRegion` | 8 | MATCH |
| `_Unknown/tu_00163428` | `func_00163D78` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_00163428` | `func_00163DA0` | 48 | MATCH |
| `_Unknown/tu_00163428` | `func_00163DD0__FPv` | 104 | MATCH |
| `_Unknown/tu_00163E38` | `__8CamScenePCcPPvT2` | 64 | MATCH |
| `_Unknown/tu_00163E38` | `_GLOBAL_$I$__8CamScenePCcPPvT2` | 88 | MATCH |
| `_Unknown/tu_00163E38` | `func_00163ED0` | 8 | MATCH (compiled as `_$_8CamScene`) |
| `_Unknown/tu_00163E38` | `func_00163ED8` | 40 | MATCH (compiled as `_$_14cOfflineObject`) |
| `_Unknown/tu_00163E38` | `func_00163F00__FPv` | 104 | MATCH |
| `_Unknown/tu_00163F68` | `func_00163F68__8tCamLookP8tCamShotP10tCamTargetiPfii` | 2968 | stub |
| `_Unknown/tu_00163F68` | `func_00164B00__8tCamLookffff` | 24 | MATCH |
| `_Unknown/tu_00163F68` | `_GLOBAL_$I$func_00164B00__8tCamLookffff` | 88 | MATCH |
| `_Unknown/tu_00163F68` | `func_00164B70__FRC8t3Vectorf` | 48 | MATCH |
| `_Unknown/tu_00163F68` | `func_00164BA0__FRC8t3VectorT0` | 48 | MATCH |
| `_Unknown/tu_00164BD0` | `__14cUnknown164BD0i` | 56 | MATCH |
| `_Unknown/tu_00164BD0` | `_$_14cUnknown164BD0` | 72 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164C50__14cUnknown164BD0P17cUnknown164Target` | 56 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164C88__14cUnknown164BD0` | 104 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164CF0__14cUnknown164BD0` | 136 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164D78__Fv` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164D80__14cUnknown164BD0` | 40 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164DA8__14cUnknown164BD0P17cUnknown164Target` | 184 | 86.2% |
| `_Unknown/tu_00164BD0` | `__14cUnknown164E60i` | 56 | MATCH |
| `_Unknown/tu_00164BD0` | `_$_14cUnknown164E60` | 72 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164EE0__14cUnknown164E60` | 128 | MATCH |
| `_Unknown/tu_00164BD0` | `__14cUnknown164F60i` | 56 | MATCH |
| `_Unknown/tu_00164BD0` | `_$_14cUnknown164F60` | 72 | MATCH |
| `_Unknown/tu_00164BD0` | `func_00164FE0__14cUnknown164F60` | 128 | MATCH |
| `_Unknown/tu_00164BD0` | `_GLOBAL_$I$__14cUnknown164BD0i` | 88 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650B8__FPCi` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650C0__FPii` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650C8__FPCi` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650D0__FPii` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650D8__FPCi` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650E0__FPii` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650E8__FPCi` | 8 | MATCH |
| `_Unknown/tu_00164BD0` | `func_001650F0__FPii` | 8 | MATCH |
| `_Unknown/tu_001650F8` | `__14tUnknown1650F8` | 40 | MATCH |
| `_Unknown/tu_001650F8` | `_$_14cUnknown165120` | 32 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165140__14tUnknown1650F8` | 8 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165148__FPvPCv` | 8 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165150` | 120 | MATCH |
| `_Unknown/tu_001650F8` | `func_001651C8` | 152 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165260` | 144 | MATCH |
| `_Unknown/tu_001650F8` | `func_001652F0` | 64 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165330` | 96 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165390__FPv` | 8 | MATCH |
| `_Unknown/tu_001650F8` | `_$_14cUnknown165398` | 32 | MATCH |
| `_Unknown/tu_001650F8` | `func_001653B8__14tUnknown1653B8` | 16 | MATCH |
| `_Unknown/tu_001650F8` | `__14tUnknown165520` | 88 | 86.0% |
| `_Unknown/tu_001650F8` | `_$_14tUnknown165520` | 136 | MATCH |
| `_Unknown/tu_001650F8` | `func_001654A8__14tUnknown165520ii` | 8 | MATCH |
| `_Unknown/tu_001650F8` | `func_001654B0` | 112 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165520__14tUnknown165520` | 72 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165568` | 400 | 93.2% |
| `_Unknown/tu_001650F8` | `func_001656F8__14tUnknown1656F8PCc` | 88 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165750__14tUnknown1656F8` | 48 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165780` | 104 | 89.9% |
| `_Unknown/tu_001650F8` | `func_001657E8__14tUnknown165520ii` | 120 | MATCH |
| `_Unknown/tu_001650F8` | `_GLOBAL_$I$__14tUnknown1650F8` | 88 | MATCH |
| `_Unknown/tu_001650F8` | `func_001658B8__FPCfT0` | 48 | MATCH |
| `_Unknown/tu_001650F8` | `func_001658E8__FPv` | 104 | MATCH |
| `_Unknown/tu_001650F8` | `func_00165950__FPv` | 104 | MATCH |
| `_Unknown/tu_001659B8` | `func_001659B8` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_00165A10` | `func_00165A10__11cFE3DScreenf` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165A20__Fff` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165A30__Ffff` | 104 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165A98__FPfT0` | 24 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165AB0__Fff` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165AC0__Fff` | 64 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165B00__Fv` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165B08__Fff` | 32 | MATCH |
| `_Unknown/tu_00165A10` | `func_00165B28__Fii` | 48 | MATCH |
| `_Unknown/tu_00165A10` | `__14cUnknown165B58` | 432 | 28.7% |
| `_Unknown/tu_00165A10` | `_$_14cUnknown165B58` | 528 | 99.2% |
| `_Unknown/tu_00165A10` | `func_00165F18__14cUnknown165B58` | 752 | 67.3% |
| `_Unknown/tu_00165A10` | `func_00166208__Fff` | 176 | 96.0% |
| `_Unknown/tu_00165A10` | `func_001662B8__FPf` | 176 | MATCH |
| `_Unknown/tu_00165A10` | `func_00166368__FPf` | 224 | 93.9% |
| `_Unknown/tu_00165A10` | `func_00166448__FPC11tDrawMatrix` | 200 | 90.0% |
| `_Unknown/tu_00165A10` | `func_00166510__FPC11tDrawMatrix` | 192 | 91.6% |
| `_Unknown/tu_00165A10` | `func_001665D0` | 4216 | 51.1% |
| `_Unknown/tu_00165A10` | `func_00167648__11tFE3DModulei` | 664 | MATCH |
| `_Unknown/tu_00165A10` | `func_001678E0__11tFE3DModule` | 176 | MATCH |
| `_Unknown/tu_00165A10` | `func_00167990__Fv` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00167998` | 496 | 94.7% |
| `_Unknown/tu_00165A10` | `func_00167B88__11tFE3DModule` | 88 | MATCH |
| `_Unknown/tu_00165A10` | `func_00167BE0` | 792 | 73.8% |
| `_Unknown/tu_00165A10` | `func_00167EF8__11tFE3DModule` | 144 | MATCH |
| `_Unknown/tu_00165A10` | `func_00167F88__11tFE3DModule` | 80 | MATCH |
| `_Unknown/tu_00165A10` | `func_00167FD8__11tFE3DModule` | 72 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168020__11tFE3DModule` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168028__11tFE3DModule` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168030__11tFE3DModule` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168038__11tFE3DModule` | 56 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168070__11tFE3DModulei` | 176 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168120__Fv` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168128__11tFE3DModule` | 128 | MATCH |
| `_Unknown/tu_00165A10` | `func_001681A8__Fv` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `func_001681B0__11tFE3DModule` | 184 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168268__11tFE3DModulei` | 40 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168290__11tFE3DModule` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001682A0__11tFE3DModule` | 128 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168320__11tFE3DModule` | 40 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168348__11tFE3DModulePiT1` | 232 | 66.8% |
| `_Unknown/tu_00165A10` | `func_00168430__11tFE3DModule` | 64 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168470__11tFE3DModuleii` | 56 | MATCH |
| `_Unknown/tu_00165A10` | `func_001684A8__11tFE3DModule` | 80 | MATCH |
| `_Unknown/tu_00165A10` | `func_001684F8__11tFE3DModulei` | 160 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168598__11tFE3DModule` | 104 | 67.7% |
| `_Unknown/tu_00165A10` | `func_00168600__11tFE3DModule` | 192 | 82.6% |
| `_Unknown/tu_00165A10` | `func_001686C0__11tFE3DModulei` | 8 | MATCH |
| `_Unknown/tu_00165A10` | `_GLOBAL_$I$func_00165A10__11cFE3DScreenf` | 88 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168720__14cUnknown337FE8RC4tRGB` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168730__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168740__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168750__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168760__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168780__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168790__FP14cUnknown295E90ii` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687A0__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687B0__FP14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687C0__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687D0__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687E0__FP14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001687F0` | 272 | 92.9% |
| `_Unknown/tu_00165A10` | `func_00168900__14cUnknown295E90fff` | 88 | MATCH |
| `_Unknown/tu_00165A10` | `func_00168958__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_00165A10` | `func_001689A8__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00165A10` | `func_001689B8` | 40 | MATCH |
| `_Unknown/tu_00165A10` | `func_001689E0__FPv` | 104 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168A48__14cUnknown337FE8fff` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `__11cFE3DObject` | 320 | 74.5% |
| `_Unknown/tu_00168A48` | `func_00168BD8__11cFE3DObject` | 56 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168C10__Fv` | 504 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168E08__Fv` | 112 | 71.4% |
| `_Unknown/tu_00168A48` | `func_00168E78__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168E88__11cFE3DObjectii` | 144 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168F18__11cFE3DObjecti` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168F68__11cFE3DObjectfff` | 400 | 58.4% |
| `_Unknown/tu_00168A48` | `func_001690F8__11cFE3DObjectf` | 592 | 79.6% |
| `_Unknown/tu_00168A48` | `func_00169348__11cFE3DObjectiii` | 392 | MATCH |
| `_Unknown/tu_00168A48` | `func_001694D0__11cFE3DObject` | 56 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169508` | 232 | MATCH |
| `_Unknown/tu_00168A48` | `func_001695F0__11cFE3DObjecti` | 296 | 75.2% |
| `_Unknown/tu_00168A48` | `func_00169718__11cFE3DObject` | 32 | 88.8% |
| `_Unknown/tu_00168A48` | `func_00169738__9cFE3DList` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169740__11cFE3DObjecti` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169790__11cFE3DObject` | 48 | MATCH |
| `_Unknown/tu_00168A48` | `func_001697C0__9cFE3DList` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_001697C8__9cFE3DList` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_001697D0__9cFE3DLink` | 32 | MATCH |
| `_Unknown/tu_00168A48` | `_$_21cFE3DObjectUnknown118` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169840__9cFE3DListP15tInstanceRecordi` | 784 | 76.6% |
| `_Unknown/tu_00168A48` | `func_00169B50__9cFE3DListi` | 152 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169BE8__9cFE3DList` | 176 | 97.2% |
| `_Unknown/tu_00168A48` | `func_00169C98__9cFE3DList` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169CA8__9cFE3DList` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169CB8__9cFE3DList` | 32 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169CD8__9cFE3DList` | 32 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169CF8__9cFE3DList` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169D10__9cFE3DList` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169D28__9cFE3DListi` | 112 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169D98__9cFE3DList` | 104 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169E00__9cFE3DListii` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169E50` | 168 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169EF8__9cFE3DList` | 120 | MATCH |
| `_Unknown/tu_00168A48` | `func_00169F70__9cFE3DList` | 552 | 77.4% |
| `_Unknown/tu_00168A48` | `__14cFE3DModelView` | 64 | MATCH |
| `_Unknown/tu_00168A48` | `_$_14cFE3DModelView` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A1F0__14cFE3DModelViewi` | 72 | 83.3% |
| `_Unknown/tu_00168A48` | `func_0016A238__14cFE3DModelViewi` | 56 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A270__14cFE3DModelView` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A288__14cFE3DModelView` | 96 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A2E8__14cFE3DModelView` | 64 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A328__14cFE3DModelView` | 64 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A368__14cFE3DModelViewi` | 136 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AA60__14cFE3DModelViewi` | 48 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A420__14cFE3DModelView` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A470__14cFE3DModelView` | 96 | MATCH |
| `_Unknown/tu_00168A48` | `func_00168E78__14cFE3DModelView` | 40 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A4F8__11cFE3DObjecti` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A508__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_00168A48` | `_$_14cUnknown1D7DF0` | 32 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A578__14cFE3DModelView` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A580__14cFE3DModelView` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A588__14cFE3DModelViewi` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `_$_9cFE3DLink` | 32 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5C0__11cFE3DObjectf` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5C8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5D0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5D8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5E0__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A5F0__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A600__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A610__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A620__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A630__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A640__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A650__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A660__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A670__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A680__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A690__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6A0__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6B0__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6C0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6C8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6D0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6D8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6E0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6E8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6F0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A6F8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A700__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A710__11cFE3DObject` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A728__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A738__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A740__11cFE3DObjectRC11tFE3DColour` | 104 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7A8__11cFE3DObjectf` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7B0__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7C0__11cFE3DObject` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7D8__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7E8__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A7F8__11cFE3DObject` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A810__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A820__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A830__11cFE3DObject` | 24 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A848__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A858__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A860__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A868__11cFE3DObject` | 128 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A8E8__11cFE3DObjectiif` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A8F8__11cFE3DObjectf` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A908__11cFE3DObjectiiiiiiiiii` | 64 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A948__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A958__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A960__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A968__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A970__11cFE3DObject` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A980__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A988__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A990__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A998__11cFE3DObjectRC6t4vect` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A9A8__11cFE3DObjectRC6t4vect` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A9B8__11cFE3DObjectR6t4vect` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A9C8__11cFE3DObjectR6t4vect` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016A9D8__11cFE3DObjectR6t4vect` | 48 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AA08__11cFE3DObjectR6t4vect` | 88 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AA60__11cFE3DObjecti` | 64 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AAA0__11cFE3DObjecti` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AAA8__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AAB0__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AAB8__11cFE3DObject` | 96 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AB18__11cFE3DObject` | 96 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AB78__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AB80__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AB88__11cFE3DObjectii` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AB98__11cFE3DObject` | 56 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016ABD0__11cFE3DObjectii` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016ABE0__11cFE3DObject` | 56 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AC18__11cFE3DObjectii` | 16 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AC28__11cFE3DObject` | 48 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016AC58__11cFE3DObject` | 8 | MATCH |
| `_Unknown/tu_00168A48` | `_$_11cFE3DObject` | 96 | MATCH |
| `_Unknown/tu_00168A48` | `func_0016ACC0__FPv` | 104 | MATCH |
| `_Unknown/tu_0016AD28` | `__14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii` | 344 | 76.6% |
| `_Unknown/tu_0016AD28` | `_$_14cFE3DMCOverlay` | 80 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AED0__14cFE3DMCOverlay` | 32 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AEF0__FPCi` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AEF8__14cFE3DMCOverlay` | 32 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AF18__14cFE3DMCOverlay` | 120 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AF90__14cFE3DMCOverlay` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016AF98__14cFE3DMCOverlayi` | 64 | 65.7% |
| `_Unknown/tu_0016AD28` | `func_0016AFD8` | 312 | 98.3% |
| `_Unknown/tu_0016AD28` | `func_0016B110` | 456 | 96.6% |
| `_Unknown/tu_0016AD28` | `func_0016B2D8` | 256 | 71.7% |
| `_Unknown/tu_0016AD28` | `func_0016B3D8` | 760 | 94.5% |
| `_Unknown/tu_0016AD28` | `func_0016B6D0` | 304 | 88.8% |
| `_Unknown/tu_0016AD28` | `func_0016B800` | 416 | 90.2% |
| `_Unknown/tu_0016AD28` | `func_0016B9A0` | 272 | 97.3% |
| `_Unknown/tu_0016AD28` | `func_0016BAB0` | 264 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BBB8` | 208 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BC88__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BC90__14cFE3DMCOverlayPCUsT1T1i` | 48 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BCC0__14cFE3DMCOverlay` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BCC8__14cFE3DMCOverlay` | 32 | 46.9% |
| `_Unknown/tu_0016AD28` | `func_0016BCE8__14cFE3DMCOverlay` | 160 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BD88__14cFE3DMCOverlayi` | 232 | 77.9% |
| `_Unknown/tu_0016AD28` | `func_0016BE70__14cFE3DMCOverlay` | 168 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BF18__14cFE3DMCOverlay` | 32 | 46.9% |
| `_Unknown/tu_0016AD28` | `func_0016BF38__14cFE3DMCOverlay` | 40 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BF60__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BF68__14cFE3DMCOverlay` | 24 | 81.7% |
| `_Unknown/tu_0016AD28` | `func_0016BF80__14cFE3DMCOverlay` | 40 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BFA8__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BFB0__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BFB8__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016BFC0__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `_GLOBAL_$I$__14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii` | 88 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C020__Fv` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C028__FP17cMCOverlayManager` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C030__FP17cMCOverlayManager` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C038__FPCi` | 8 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C040__FP11cPS2MemCardPUs` | 16 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C050__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C070__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0016AD28` | `func_0016C080__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016C090__FP5cFontiiPCcif` | 384 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016C210__FP5cFontiiPCUsif` | 384 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016C390__Fii` | 64 | MATCH |
| `_Unknown/tu_0016C090` | `__11cFE3DScreenP11tFE3DModule` | 456 | 60.1% |
| `_Unknown/tu_0016C090` | `func_0016C598__11cFE3DScreeni` | 56 | 50.9% |
| `_Unknown/tu_0016C090` | `_$_11cFE3DScreen` | 152 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016C668` | 136 | 74.8% |
| `_Unknown/tu_0016C090` | `func_0016C6F0__11cFE3DScreenP5cFontPCUsT2T2i` | 1160 | 98.0% |
| `_Unknown/tu_0016C090` | `func_0016CB78__11cFE3DScreen` | 184 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CC30__11cFE3DScreenii` | 80 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CC80__11cFE3DScreen` | 64 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CCC0__11cFE3DScreen` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CD30__11cFE3DScreen` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CDA0__11cFE3DScreeni` | 184 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CE58__11cFE3DScreeni` | 184 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CF10__11cFE3DScreenii` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CF38__11cFE3DScreen` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016CF98__11cFE3DScreeni` | 1592 | 91.5% |
| `_Unknown/tu_0016C090` | `func_0016D5D0__11cFE3DScreenPCiiiiiiff` | 984 | 93.9% |
| `_Unknown/tu_0016C090` | `func_0016D9A8__11cFE3DScreen` | 688 | 86.5% |
| `_Unknown/tu_0016C090` | `func_0016DC58__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DC60__11cFE3DScreen` | 240 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DD50__11cFE3DScreen` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DD60__11cFE3DScreeni` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DD88__11cFE3DScreeni` | 72 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DDD0__11cFE3DScreeni` | 32 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DDF0__11cFE3DScreen` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DE00__11cFE3DScreeni` | 24 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DE18__11cFE3DScreen` | 136 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DEA0__11cFE3DScreeni` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DF00__11cFE3DScreeniPiT2` | 72 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DF48__11cFE3DScreeniPiT2T2` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DFA8__11cFE3DScreeniR6t4vect` | 80 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016DFF8__11cFE3DScreeniii` | 80 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E048__11cFE3DScreeniiii` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E0B8__11cFE3DScreeniRC6t4vect` | 72 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E100__11cFE3DScreeni` | 104 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E168__11cFE3DScreeni` | 104 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E1D0__11cFE3DScreenifff` | 296 | 80.6% |
| `_Unknown/tu_0016C090` | `func_0016E2F8__11cFE3DScreeniRC6t4vect` | 72 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E340__11cFE3DScreenif` | 224 | 92.9% |
| `_Unknown/tu_0016C090` | `func_0016E420__11cFE3DScreenifRC6t4vect` | 400 | 96.3% |
| `_Unknown/tu_0016C090` | `func_0016E5B0__11cFE3DScreenii` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E5E0__11cFE3DScreeniRC8t4Vector` | 512 | 95.7% |
| `_Unknown/tu_0016C090` | `func_0016E7E0__11cFE3DScreenPfT1f` | 120 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E858__11cFE3DScreenii` | 88 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E8B0__11cFE3DScreenii` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E920__11cFE3DScreenii` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E990__11cFE3DScreenii` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016E9C0__11cFE3DScreeniiiiiiiiiii` | 200 | 90.5% |
| `_Unknown/tu_0016C090` | `func_0016EA88__11cFE3DScreeni` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EAB8__11cFE3DScreeni` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EAE0__11cFE3DScreeni` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EB08__11cFE3DScreeni` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EB38__11cFE3DScreeni` | 80 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EB88__11cFE3DScreeni` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EBB8__11cFE3DScreeni` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EBE0__11cFE3DScreenPi` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EC40__11cFE3DScreenPi` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016ECA0__11cFE3DScreenPiii` | 544 | 88.1% |
| `_Unknown/tu_0016C090` | `func_0016EEC0__11cFE3DScreenii` | 200 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016EF88__Fi` | 144 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F018__11cFE3DScreenii` | 224 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F0F8__11cFE3DScreeni` | 104 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F160__11cFE3DScreen` | 104 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F1C8__11cFE3DScreenii` | 104 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F230__11cFE3DScreenii` | 120 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F2A8__11cFE3DScreenii` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F2D8__11cFE3DScreenii` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F348__11cFE3DScreeni` | 32 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F368__11cFE3DScreenif` | 224 | 79.8% |
| `_Unknown/tu_0016C090` | `func_0016F448__11cFE3DScreeniff` | 240 | 76.8% |
| `_Unknown/tu_0016C090` | `func_0016F538__11cFE3DScreeniRC8t4Vector` | 160 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F5D8__11cFE3DScreeniRC8t4Vector` | 144 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F668__11cFE3DScreeniPCfi` | 264 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F770__11cFE3DScreenif` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F7A0__11cFE3DScreeniRC11tFE3DColour` | 144 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F830__11cFE3DScreeni` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F858__11tFE3DColourRC11tFE3DColourT1f` | 160 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016F8F8__11cFE3DScreen` | 1168 | 95.1% |
| `_Unknown/tu_0016C090` | `func_0016FD88__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016FD90__11cFE3DScreenii` | 136 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016FE18__11cFE3DScreenii` | 160 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016FEB8__11cFE3DScreenii` | 96 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016FF18__11cFE3DScreenii` | 64 | MATCH |
| `_Unknown/tu_0016C090` | `func_0016FF58__11cFE3DScreen` | 216 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170030__11cFE3DScreenii` | 264 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170138__11cFE3DScreeni` | 48 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170168__11cFE3DScreenii` | 136 | MATCH |
| `_Unknown/tu_0016C090` | `func_001701F0__11cFE3DScreeni` | 456 | 96.6% |
| `_Unknown/tu_0016C090` | `func_001703B8__11cFE3DScreeni` | 24 | MATCH |
| `_Unknown/tu_0016C090` | `func_001703D0__11cFE3DScreeni` | 176 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170480__11cFE3DScreeni` | 272 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170590__11cFE3DScreeniii` | 536 | 22.2% |
| `_Unknown/tu_0016C090` | `func_001707A8__11cFE3DScreenii` | 32 | MATCH |
| `_Unknown/tu_0016C090` | `func_001707C8__11cFE3DScreeni` | 112 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170838__Fv` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170860__14cUnknown337FE8RC4tRGB` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170870__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170890__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_001708A0__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_001708B0__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170900__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170908__11cFE3DScreeni` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170918__11cFE3DScreenii` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170928__11cFE3DScreen` | 72 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170970__11cFE3DScreen` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170980__11cFE3DScreen` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170990__11cFE3DScreen` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_001709B8__11cFE3DScreeni` | 64 | MATCH |
| `_Unknown/tu_0016C090` | `func_001709F8__11cFE3DScreeni` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A00__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A08__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A10__11cFE3DScreen` | 56 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A48__11cFE3DScreen` | 56 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A80__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A88__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170A90__11cFE3DScreen` | 16 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AA0__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AA8__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AB0__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AB8__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AC0__11cFE3DScreeni` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AC8__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170AD0__11cFE3DScreen` | 8 | MATCH |
| `_Unknown/tu_0016C090` | `_$_13cFE3DListBase` | 40 | MATCH |
| `_Unknown/tu_0016C090` | `func_00170B00` | 104 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170B68__11tFE3DColourfff` | 80 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170BB8__Fv` | 120 | 48.3% |
| `_Unknown/tu_00170B68` | `func_00170C30__Fv` | 112 | 26.7% |
| `_Unknown/tu_00170B68` | `func_00170CA0__Fv` | 136 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170D28__FPv` | 72 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170D70__FPCii` | 192 | 88.1% |
| `_Unknown/tu_00170B68` | `func_00170E30` | 288 | 92.5% |
| `_Unknown/tu_00170B68` | `func_00170F50__FPCc` | 880 | 90.6% |
| `_Unknown/tu_00170B68` | `func_001712C0__FP14cUnknown2913B0i` | 8 | MATCH |
| `_Unknown/tu_00170B68` | `func_001712C8__Fv` | 56 | MATCH |
| `_Unknown/tu_00170B68` | `func_00171300` | 416 | 73.1% |
| `_Unknown/tu_00170B68` | `func_001714A0__Fi` | 160 | MATCH |
| `_Unknown/tu_00170B68` | `__18cFE3DCharSelScreenP11tFE3DModule` | 200 | 89.2% |
| `_Unknown/tu_00170B68` | `_$_18cFE3DCharSelScreen` | 128 | MATCH |
| `_Unknown/tu_00170B68` | `func_00171688__18cFE3DCharSelScreeniP16cFE3DBoardObject` | 232 | 94.8% |
| `_Unknown/tu_00170B68` | `func_00171770__18cFE3DCharSelScreeni` | 120 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170A90__18cFE3DCharSelScreen` | 784 | 93.6% |
| `_Unknown/tu_00170B68` | `func_0016DC60__18cFE3DCharSelScreen` | 712 | 92.6% |
| `_Unknown/tu_00170B68` | `func_00171DC0` | 192 | MATCH |
| `_Unknown/tu_00170B68` | `func_0016CF98__18cFE3DCharSelScreeni` | 88 | MATCH |
| `_Unknown/tu_00170B68` | `func_00170AB0__18cFE3DCharSelScreen` | 48 | MATCH |
| `_Unknown/tu_00170B68` | `func_0016F8F8__18cFE3DCharSelScreen` | 336 | MATCH |
| `_Unknown/tu_00170B68` | `_GLOBAL_$I$func_00170B68__11tFE3DColourfff` | 88 | MATCH |
| `_Unknown/tu_00170B68` | `func_001720B0__FPCi` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `__15cFE3DModeScreenP11tFE3DModule` | 120 | MATCH |
| `_Unknown/tu_001720C0` | `_$_15cFE3DModeScreen` | 24 | MATCH |
| `_Unknown/tu_001720C0` | `func_00170A90__15cFE3DModeScreen` | 136 | MATCH |
| `_Unknown/tu_001720C0` | `func_0016DC60__15cFE3DModeScreen` | 416 | 97.3% |
| `_Unknown/tu_001720C0` | `func_00170AA0__15cFE3DModeScreen` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `__17cFE3DOptionScreenP11tFE3DModule` | 104 | MATCH |
| `_Unknown/tu_001720C0` | `_$_17cFE3DOptionScreen` | 96 | MATCH |
| `_Unknown/tu_001720C0` | `func_00170A90__17cFE3DOptionScreen` | 264 | MATCH |
| `_Unknown/tu_001720C0` | `func_00172550__17cFE3DOptionScreen` | 704 | 93.1% |
| `_Unknown/tu_001720C0` | `func_00172810__17cFE3DOptionScreen` | 80 | MATCH |
| `_Unknown/tu_001720C0` | `func_0016DC60__17cFE3DOptionScreen` | 1104 | 98.7% |
| `_Unknown/tu_001720C0` | `func_0016CF38__17cFE3DOptionScreen` | 72 | MATCH |
| `_Unknown/tu_001720C0` | `func_0016CF98__17cFE3DOptionScreeni` | 80 | MATCH |
| `_Unknown/tu_001720C0` | `func_00172D48__17cFE3DOptionScreen` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00170AB8__17cFE3DOptionScreen` | 72 | MATCH |
| `_Unknown/tu_001720C0` | `func_00172DD0__11cFE3DWidgetP5cFontiiPCcif` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00172E10__11cFE3DWidgetP5cFontiiRC5tARGBPCcif` | 224 | 87.9% |
| `_Unknown/tu_001720C0` | `func_00172EF0__11cFE3DWidgetP5cFontiiPCUsif` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00172F30__11cFE3DWidgetP5cFontiiRC5tARGBPCUsif` | 224 | 87.9% |
| `_Unknown/tu_001720C0` | `func_00173010` | 208 | MATCH |
| `_Unknown/tu_001720C0` | `func_001730E0__11cFE3DWidgeti` | 40 | 89.0% |
| `_Unknown/tu_001720C0` | `func_00173108__FP11cFE3DWidget` | 56 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173140__11cFE3DWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173148__11cFE3DWidgetiiii` | 304 | 87.7% |
| `_Unknown/tu_001720C0` | `func_00173278__11cFE3DWidgetP5cFontiif` | 584 | 98.4% |
| `_Unknown/tu_001720C0` | `func_00173140__17cFE3DToggleWidgeti` | 56 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DToggleWidgetP5cFontiif` | 520 | 74.1% |
| `_Unknown/tu_001720C0` | `func_00173278__15cFE3DTextWidgetP5cFontiif` | 416 | 87.8% |
| `_Unknown/tu_001720C0` | `__17cFE3DSliderWidgetPCcPfiii` | 352 | 98.4% |
| `_Unknown/tu_001720C0` | `func_00173140__17cFE3DSliderWidgeti` | 304 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173B30__17cFE3DSliderWidgetPC11tFE3DColourT1T1T1` | 168 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DSliderWidgetP5cFontiif` | 1320 | 74.7% |
| `_Unknown/tu_001720C0` | `func_00174100` | 216 | 89.1% |
| `_Unknown/tu_001720C0` | `func_00173278__17cFE3DNumberWidgetP5cFontiif` | 520 | 95.4% |
| `_Unknown/tu_001720C0` | `func_001743E0__15cFE3DListWidget` | 88 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173140__15cFE3DListWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00173278__15cFE3DListWidgetP5cFontiif` | 624 | 86.2% |
| `_Unknown/tu_001720C0` | `func_001746B0__10cFE3DPopup` | 48 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__10cFE3DPopupi` | 480 | 98.6% |
| `_Unknown/tu_001720C0` | `func_001748C0__10cFE3DPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__10cFE3DPopupi` | 344 | 91.8% |
| `_Unknown/tu_001720C0` | `func_00174A20` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00174A60` | 224 | 89.5% |
| `_Unknown/tu_001720C0` | `func_00174B40` | 224 | 89.5% |
| `_Unknown/tu_001720C0` | `func_00174C20` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00174C60__Fv` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00174C68__10cFE3DPopupP11cFE3DWidget` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `__15cFE3DAudioPopupP11cFE3DScreenPCc` | 720 | 89.2% |
| `_Unknown/tu_001720C0` | `_$_15cFE3DAudioPopup` | 136 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__15cFE3DAudioPopupi` | 288 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C0__15cFE3DAudioPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__15cFE3DAudioPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `__14cFE3DSavePopupP11tFE3DModuleP11cFE3DScreenPCUsPi` | 528 | 91.6% |
| `_Unknown/tu_001720C0` | `_$_14cFE3DSavePopup` | 136 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__14cFE3DSavePopupi` | 720 | 97.1% |
| `_Unknown/tu_001720C0` | `func_001748C0__14cFE3DSavePopup` | 32 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__14cFE3DSavePopupi` | 32 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746B0__14cFE3DSavePopup` | 32 | MATCH |
| `_Unknown/tu_001720C0` | `__20cFE3DControllerPopupP11cFE3DScreenPCUs` | 672 | 71.4% |
| `_Unknown/tu_001720C0` | `_$_20cFE3DControllerPopup` | 224 | MATCH |
| `_Unknown/tu_001720C0` | `func_00175A78` | 184 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__20cFE3DControllerPopupi` | 328 | 90.3% |
| `_Unknown/tu_001720C0` | `func_001748C0__20cFE3DControllerPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__20cFE3DControllerPopupi` | 1160 | 95.2% |
| `_Unknown/tu_001720C0` | `__14cFE3DGamePopupP11cFE3DScreenPCUs` | 1080 | 67.8% |
| `_Unknown/tu_001720C0` | `_$_14cFE3DGamePopup` | 152 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__14cFE3DGamePopupi` | 616 | 66.9% |
| `_Unknown/tu_001720C0` | `func_001748C0__14cFE3DGamePopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__14cFE3DGamePopupi` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `__17cFE3DCreditsPopupP11cFE3DScreenPCUsff` | 400 | 88.0% |
| `_Unknown/tu_001720C0` | `_$_17cFE3DCreditsPopup` | 208 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176AB8` | 200 | MATCH |
| `_Unknown/tu_001720C0` | `func_001746E0__17cFE3DCreditsPopupi` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C0__17cFE3DCreditsPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001748C8__17cFE3DCreditsPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176BD0` | 552 | MATCH |
| `_Unknown/tu_001720C0` | `func_00170AC8__17cFE3DOptionScreen` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176E38__14cUnknown337FE8RC5tARGB` | 24 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176E50__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176E70__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176E80__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176E90` | 272 | 92.9% |
| `_Unknown/tu_001720C0` | `func_00176FA0__14cUnknown295E90fff` | 88 | MATCH |
| `_Unknown/tu_001720C0` | `func_00176FF8__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177048__10cFE3DPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177050__10cFE3DPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177058__10cFE3DPopup` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177068__10cFE3DPopupiiii` | 24 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177080__10cFE3DPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177088__10cFE3DPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177090__10cFE3DPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177098__10cFE3DPopupi` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001770A0__10cFE3DPopup` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `_$_10cFE3DPopup` | 96 | MATCH |
| `_Unknown/tu_001720C0` | `__10cFE3DPopupP11cFE3DScreeni` | 80 | MATCH |
| `_Unknown/tu_001720C0` | `__15cFE3DListWidgetPCcT1ff` | 208 | MATCH |
| `_Unknown/tu_001720C0` | `_$_15cFE3DListWidget` | 88 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177280__17cFE3DNumberWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177288__17cFE3DNumberWidget` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177298__17cFE3DNumberWidgeti` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177720__17cFE3DNumberWidget` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `__17cFE3DNumberWidgetPCcPiiT2` | 160 | MATCH |
| `_Unknown/tu_001720C0` | `_$_17cFE3DNumberWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177390__17cFE3DSliderWidget` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_001773A0__17cFE3DSliderWidgetf` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001773A8__17cFE3DSliderWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001773B0__17cFE3DSliderWidgetf` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001773B8__17cFE3DSliderWidgetf` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177710__17cFE3DSliderWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177718__17cFE3DSliderWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177720__17cFE3DSliderWidget` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `_$_17cFE3DSliderWidget` | 72 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177458__15cFE3DTextWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177460__15cFE3DTextWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177468__15cFE3DTextWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177470__15cFE3DTextWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `__15cFE3DTextWidgetPCci` | 136 | MATCH |
| `_Unknown/tu_001720C0` | `__15cFE3DTextWidgetPCcPCUs` | 136 | MATCH |
| `_Unknown/tu_001720C0` | `_$_15cFE3DTextWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177590__17cFE3DToggleWidget` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_001775A0__17cFE3DToggleWidgeti` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177720__17cFE3DToggleWidget` | 64 | MATCH |
| `_Unknown/tu_001720C0` | `__17cFE3DToggleWidgetPCcPiii` | 160 | MATCH |
| `_Unknown/tu_001720C0` | `_$_17cFE3DToggleWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177698__11cFE3DWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776A0__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776A8__11cFE3DWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776B0__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776B8__11cFE3DWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776C0__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776C8__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776D0__11cFE3DWidget` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776E0__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776E8__11cFE3DWidgeti` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_001776F8__11cFE3DWidgetPCc` | 16 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177708__11cFE3DWidgeti` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177710__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177718__11cFE3DWidget` | 8 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177720__11cFE3DWidget` | 56 | MATCH |
| `_Unknown/tu_001720C0` | `_$_11cFE3DWidget` | 88 | MATCH |
| `_Unknown/tu_001720C0` | `__11cFE3DWidgeti` | 96 | MATCH |
| `_Unknown/tu_001720C0` | `__11cFE3DWidgetPCc` | 96 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177870` | 40 | MATCH |
| `_Unknown/tu_001720C0` | `func_00177898__FPv` | 104 | MATCH |
| `_Unknown/tu_00177900` | `func_00177900__14cUnknown337FE8ffff` | 64 | MATCH |
| `_Unknown/tu_00177900` | `__16cFE3DStartScreenP11tFE3DModule` | 80 | MATCH |
| `_Unknown/tu_00177900` | `_$_16cFE3DStartScreen` | 96 | MATCH |
| `_Unknown/tu_00177900` | `func_00170A90__16cFE3DStartScreen` | 176 | 95.5% |
| `_Unknown/tu_00177900` | `func_0016F8F8__16cFE3DStartScreen` | 568 | 95.6% |
| `_Unknown/tu_00177900` | `func_0016DC60__16cFE3DStartScreen` | 328 | MATCH |
| `_Unknown/tu_00177900` | `func_00177E20__16cFE3DStartScreen` | 32 | MATCH |
| `_Unknown/tu_00177900` | `func_0016CF98__16cFE3DStartScreeni` | 80 | MATCH |
| `_Unknown/tu_00177900` | `__22cFE3DTrackSelectScreenP11tFE3DModule` | 624 | 88.4% |
| `_Unknown/tu_00177900` | `_$_22cFE3DTrackSelectScreen` | 144 | MATCH |
| `_Unknown/tu_00177900` | `func_00178190__22cFE3DTrackSelectScreen` | 568 | MATCH |
| `_Unknown/tu_00177900` | `func_001783C8__FP11cFE3DScreeni` | 144 | MATCH |
| `_Unknown/tu_00177900` | `func_00178458__22cFE3DTrackSelectScreen` | 656 | 98.2% |
| `_Unknown/tu_00177900` | `func_001786E8__22cFE3DTrackSelectScreen` | 264 | 82.0% |
| `_Unknown/tu_00177900` | `func_001787F0__22cFE3DTrackSelectScreen` | 456 | MATCH |
| `_Unknown/tu_00177900` | `func_00170A90__22cFE3DTrackSelectScreen` | 536 | 96.1% |
| `_Unknown/tu_00177900` | `func_00178BD0__22cFE3DTrackSelectScreeni` | 320 | MATCH |
| `_Unknown/tu_00177900` | `func_00178D10__22cFE3DTrackSelectScreeni` | 352 | 88.4% |
| `_Unknown/tu_00177900` | `func_0016DC60__22cFE3DTrackSelectScreen` | 1960 | 87.3% |
| `_Unknown/tu_00177900` | `func_00179618__22cFE3DTrackSelectScreen` | 40 | MATCH |
| `_Unknown/tu_00177900` | `func_0016CF98__22cFE3DTrackSelectScreeni` | 632 | 98.7% |
| `_Unknown/tu_00177900` | `func_00170AB8__22cFE3DTrackSelectScreen` | 224 | MATCH |
| `_Unknown/tu_00177900` | `func_00179998__22cFE3DTrackSelectScreen` | 64 | MATCH |
| `_Unknown/tu_00177900` | `func_00170AA0__22cFE3DTrackSelectScreen` | 8 | MATCH |
| `_Unknown/tu_00177900` | `__16cFE3DPopup1799E0P11tFE3DModuleP11cFE3DScreen` | 592 | 85.2% |
| `_Unknown/tu_00177900` | `func_00179C30__16cFE3DPopup1799E0` | 256 | 67.1% |
| `_Unknown/tu_00177900` | `__16cFE3DPopup17E6A8P11tFE3DModuleP11cFE3DScreen` | 880 | 78.2% |
| `_Unknown/tu_00177900` | `func_0017A0A0__16cFE3DPopup17E6A8` | 264 | 64.5% |
| `_Unknown/tu_00177900` | `__16cFE3DPopup17A710P11tFE3DModuleP11cFE3DScreeniiiii` | 1384 | 86.2% |
| `_Unknown/tu_00177900` | `_$_16cFE3DPopup17A710` | 176 | 99.5% |
| `_Unknown/tu_00177900` | `func_001748C8__16cFE3DPopup17A710i` | 528 | 74.8% |
| `_Unknown/tu_00177900` | `func_0017A9D0__16cFE3DPopup17A710` | 80 | MATCH |
| `_Unknown/tu_00177900` | `__16cFE3DBoardObjectP11cFE3DScreenc` | 264 | 86.7% |
| `_Unknown/tu_00177900` | `_$_16cFE3DBoardObject` | 72 | MATCH |
| `_Unknown/tu_00177900` | `func_0017AB70__16cFE3DBoardObject` | 56 | MATCH |
| `_Unknown/tu_00177900` | `func_0017ABA8__16cFE3DBoardObject` | 32 | MATCH |
| `_Unknown/tu_00177900` | `func_0017ABC8__16cFE3DBoardObject` | 480 | MATCH |
| `_Unknown/tu_00177900` | `func_0017ADA8__16cFE3DBoardObject` | 448 | MATCH |
| `_Unknown/tu_00177900` | `func_0017AF68__16cFE3DBoardObject` | 408 | 85.0% |
| `_Unknown/tu_00177900` | `func_0017B100__16cFE3DBoardObject` | 112 | MATCH |
| `_Unknown/tu_00177900` | `func_0017B170` | 3032 | 59.9% |
| `_Unknown/tu_00177900` | `func_0017BD48__16cFE3DBoardObject` | 248 | 99.6% |
| `_Unknown/tu_00177900` | `func_0017BE40__16cFE3DBoardObject` | 80 | MATCH |
| `_Unknown/tu_00177900` | `func_0017BE90__16cFE3DBoardObject` | 392 | 76.0% |
| `_Unknown/tu_00177900` | `__16cFE3DRiderScreenP11tFE3DModule` | 200 | 58.2% |
| `_Unknown/tu_00177900` | `func_0017C0E0__16cFE3DRiderScreen` | 96 | MATCH |
| `_Unknown/tu_00177900` | `func_0017C140__16cFE3DRiderScreeni` | 264 | MATCH |
| `_Unknown/tu_00177900` | `func_0017C248__FP16cFE3DRiderScreen` | 96 | MATCH |
| `_Unknown/tu_00177900` | `func_0017C2A8__FP16cFE3DRiderScreen` | 96 | MATCH |
| `_Unknown/tu_00177900` | `func_0017C308__16cFE3DRiderScreen` | 432 | MATCH |
| `_Unknown/tu_00177900` | `func_0017C4B8__16cFE3DRiderScreeniii` | 1064 | 64.1% |
| `_Unknown/tu_00177900` | `__19cFE3DCharCustScreenP11tFE3DModulei` | 248 | 66.0% |
| `_Unknown/tu_00177900` | `_$_19cFE3DCharCustScreen` | 176 | MATCH |
| `_Unknown/tu_00177900` | `func_00170A90__19cFE3DCharCustScreen` | 464 | 86.2% |
| `_Unknown/tu_00177900` | `func_001709F8__19cFE3DCharCustScreeni` | 2088 | 80.3% |
| `_Unknown/tu_00177900` | `func_0017D480__19cFE3DCharCustScreen` | 552 | MATCH |
| `_Unknown/tu_00177900` | `func_0016DC60__19cFE3DCharCustScreen` | 1784 | 97.7% |
| `_Unknown/tu_00177900` | `func_0017E8C0__16cFE3DRiderScreenii` | 48 | MATCH |
| `_Unknown/tu_00177900` | `func_0016CF38__19cFE3DCharCustScreen` | 272 | 75.9% |
| `_Unknown/tu_00177900` | `func_0017DEE0__19cFE3DCharCustScreenPCciiffff` | 424 | 96.9% |
| `_Unknown/tu_00177900` | `func_0016CF98__19cFE3DCharCustScreeni` | 824 | 94.1% |
| `_Unknown/tu_00177900` | `func_00170AB8__19cFE3DCharCustScreen` | 144 | 92.6% |
| `_Unknown/tu_00177900` | `func_00170AB0__19cFE3DCharCustScreen` | 320 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E590__Fv` | 280 | 28.7% |
| `_Unknown/tu_00177900` | `_$_16cFE3DPopup17E6A8` | 128 | MATCH |
| `_Unknown/tu_00177900` | `_$_16cFE3DPopup17E728` | 112 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E798__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E7B8__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E7C8__FP14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E7D8__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E7E8__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E7F8__FP14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E808__14cUnknown295E90fff` | 88 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E860__14cUnknown337FE8RC5tARGB` | 24 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E878__19cFE3DCharCustScreen` | 24 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E890__19cFE3DCharCustScreen` | 24 | MATCH |
| `_Unknown/tu_00177900` | `func_00170AC8__19cFE3DCharCustScreen` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E8B8__16cFE3DRiderScreen` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E8C0` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E8C8__16cFE3DRiderScreen` | 8 | MATCH |
| `_Unknown/tu_00177900` | `_$_16cFE3DRiderScreen` | 80 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E920__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E928__16cFE3DBoardObject` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E938__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E940__16cFE3DBoardObjecti` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E948__16cFE3DBoardObjecti` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E950__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E958__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E960__16cFE3DBoardObject` | 16 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E970__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E978__16cFE3DBoardObject` | 8 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E980__FP14tUnknown17E980` | 64 | MATCH |
| `_Unknown/tu_00177900` | `func_0017E9C0__14cUnknown337FE8ffff` | 64 | MATCH |
| `_Unknown/tu_0017EA00` | `__15cFE3DLoadScreenP11tFE3DModule` | 80 | MATCH |
| `_Unknown/tu_0017EA00` | `_$_15cFE3DLoadScreen` | 64 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00170A90__15cFE3DLoadScreen` | 208 | 88.5% |
| `_Unknown/tu_0017EA00` | `func_0016DC60__15cFE3DLoadScreen` | 64 | MATCH |
| `_Unknown/tu_0017EA00` | `func_0016CF38__15cFE3DLoadScreen` | 8 | MATCH |
| `_Unknown/tu_0017EA00` | `func_0016CF98__15cFE3DLoadScreeni` | 176 | MATCH |
| `_Unknown/tu_0017EA00` | `func_0017EC58__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_0017EA00` | `func_0017EC78__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0017EA00` | `__23cFE3DCharFlipbookScreenP11tFE3DModulei` | 288 | 70.6% |
| `_Unknown/tu_0017EA00` | `_$_23cFE3DCharFlipbookScreen` | 128 | 96.6% |
| `_Unknown/tu_0017EA00` | `func_0017EE28` | 280 | 0.0% |
| `_Unknown/tu_0017EA00` | `func_0017EF40__23cFE3DCharFlipbookScreen` | 136 | 87.3% |
| `_Unknown/tu_0017EA00` | `func_0017EFC8__23cFE3DCharFlipbookScreen` | 296 | 64.6% |
| `_Unknown/tu_0017EA00` | `func_0017F0F0__23cFE3DCharFlipbookScreen` | 184 | 60.2% |
| `_Unknown/tu_0017EA00` | `func_00170A90__23cFE3DCharFlipbookScreen` | 1440 | 93.5% |
| `_Unknown/tu_0017EA00` | `func_0017F748__23cFE3DCharFlipbookScreen` | 256 | MATCH |
| `_Unknown/tu_0017EA00` | `func_001709F8__23cFE3DCharFlipbookScreeni` | 1736 | 95.6% |
| `_Unknown/tu_0017EA00` | `func_0016DC60__23cFE3DCharFlipbookScreen` | 600 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180168__Fv` | 8 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180170__Fv` | 8 | MATCH |
| `_Unknown/tu_0017EA00` | `func_0016CF98__23cFE3DCharFlipbookScreeni` | 1872 | 68.0% |
| `_Unknown/tu_0017EA00` | `func_001808C8` | 728 | 91.5% |
| `_Unknown/tu_0017EA00` | `func_00180BA0__Fv` | 8 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180BA8__Fv` | 8 | MATCH |
| `_Unknown/tu_0017EA00` | `_GLOBAL_$I$__15cFE3DLoadScreenP11tFE3DModule` | 88 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180C08__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180C28__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180C38__14cUnknown295E90` | 272 | 30.4% |
| `_Unknown/tu_0017EA00` | `func_00180D48__14cUnknown295E90fff` | 88 | MATCH |
| `_Unknown/tu_0017EA00` | `func_00180DA0__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_00180DF0` | `__17cFE3DPlayerScreenP11tFE3DModule` | 96 | MATCH |
| `_Unknown/tu_00180DF0` | `_$_17cFE3DPlayerScreen` | 24 | MATCH |
| `_Unknown/tu_00180DF0` | `func_00170A90__17cFE3DPlayerScreen` | 112 | MATCH |
| `_Unknown/tu_00180DF0` | `func_0016DC60__17cFE3DPlayerScreen` | 464 | MATCH |
| `_Unknown/tu_00180DF0` | `func_00170AA0__17cFE3DPlayerScreen` | 8 | MATCH |
| `input/input` | `func_001810B0` | 1416 | MATCH |
| `input/input` | `func_00181638` | 40 | MATCH |
| `input/input` | `func_00181660` | 40 | MATCH |
| `input/input` | `func_00181688` | 40 | MATCH |
| `input/input` | `func_001816B0` | 40 | MATCH |
| `input/input` | `func_001816D8__6cInputi` | 32 | MATCH |
| `input/input` | `func_001816F8__6cInputiUii` | 32 | MATCH |
| `input/input` | `func_00181718__6cInputiii` | 24 | MATCH |
| `input/input` | `func_00181730__6cInputi` | 48 | MATCH |
| `input/input` | `func_00181760__6cInputi` | 56 | MATCH |
| `input/input` | `func_00181798__6cInputi` | 56 | MATCH |
| `input/input` | `func_001817D0__6cInputi` | 64 | MATCH |
| `input/input` | `func_00181810__6cInputi` | 320 | MATCH |
| `input/input` | `func_00181950__19cInputParserUnknowni` | 144 | MATCH |
| `input/input` | `func_001819E0__19cInputParserUnknown` | 640 | MATCH |
| `input/input` | `func_00181C60__19cInputParserUnknownPCc` | 200 | MATCH |
| `input/input` | `func_00181D28__19cInputParserUnknownPCc` | 272 | MATCH |
| `input/input` | `func_00181E38__19cInputParserUnknownPCcT1` | 120 | MATCH |
| `input/input` | `func_00181EB0__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00181EC8__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00181EE0__19cInputParserUnknownPCcT1` | 120 | MATCH |
| `input/input` | `func_00181F58__19cInputParserUnknownPCcT1` | 120 | MATCH |
| `input/input` | `func_00181FD0__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00181FE8__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00182000__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00182018__19cInputParserUnknowni` | 24 | MATCH |
| `input/input` | `func_00182030__19cInputParserUnknown` | 112 | MATCH |
| `input/input` | `func_001820A0__19cInputParserUnknown` | 96 | MATCH |
| `input/input` | `func_00182100__19cInputParserUnknown` | 144 | MATCH |
| `input/input` | `func_00182190__6cInput` | 8 | MATCH |
| `input/input` | `func_00182198__6cInput` | 16 | MATCH |
| `input/input` | `func_001821A8__6cInput` | 16 | MATCH |
| `input/input` | `func_001821B8__FPv` | 104 | MATCH |
| `_Unknown/tu_00182220` | `init__9cPadCache` | 408 | MATCH |
| `_Unknown/tu_00182220` | `purge__9cPadCache` | 144 | MATCH |
| `_Unknown/tu_00182220` | `ReadPads__9cPadCachei` | 312 | MATCH |
| `_Unknown/tu_00182220` | `GetInputs__9cPadCache` | 240 | MATCH |
| `_Unknown/tu_00182220` | `GetPad__9cPadCachei` | 32 | MATCH |
| `_Unknown/tu_00182220` | `func_00182690__9cPadCachePi` | 80 | MATCH |
| `_Unknown/tu_00182220` | `func_001826E0__9cPadCachei` | 24 | MATCH |
| `_Unknown/tu_00182220` | `func_001826F8__9cPadCache` | 160 | MATCH |
| `_Unknown/tu_00182220` | `func_00182798__10cPadDevice` | 168 | MATCH |
| `_Unknown/tu_00182220` | `__10cPadDevice` | 40 | MATCH |
| `_Unknown/tu_00182220` | `func_00182868__10cPadDeviceii` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182870__10cPadDeviceif` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182878__10cPadDevicei` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182880__10cPadDevicei` | 16 | MATCH |
| `_Unknown/tu_00182220` | `func_00182890__10cPadDevicei` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182898__10cPadDevice` | 24 | MATCH |
| `_Unknown/tu_00182220` | `func_001828B0__10cPadDevicei` | 24 | MATCH |
| `_Unknown/tu_00182220` | `func_001828C8__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828D0__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828D8__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828E0__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828E8__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828F0__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_001828F8__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182900__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182908__10cPadDevice` | 24 | MATCH |
| `_Unknown/tu_00182220` | `func_00182920__10cPadDevice` | 24 | MATCH |
| `_Unknown/tu_00182220` | `func_00182938__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182940__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `func_00182948__10cPadDevice` | 8 | MATCH |
| `_Unknown/tu_00182220` | `_$_10cPadDevice` | 40 | MATCH |
| `_Unknown/tu_00182220` | `func_00182978__FPv` | 104 | MATCH |
| `_Unknown/tu_00182220` | `func_001829E0__FPv` | 104 | MATCH |
| `_Unknown/tu_00182A48` | `__10cPS2Deviceiiii` | 208 | 95.7% |
| `_Unknown/tu_00182A48` | `_$_10cPS2Device` | 80 | MATCH |
| `_Unknown/tu_00182A48` | `GetInputBufferSize__10cPS2Device` | 8 | MATCH |
| `_Unknown/tu_00182A48` | `PadReadImpl__10cPS2DevicePv` | 1296 | 93.5% |
| `_Unknown/tu_00182A48` | `Read__10cPS2DevicePv` | 8 | MATCH |
| `_Unknown/tu_00182A48` | `ConvertToBxFormat__10cPS2DevicePv` | 808 | MATCH |
| `_Unknown/tu_00182A48` | `func_00182868__10cPS2Deviceii` | 32 | MATCH |
| `_Unknown/tu_00182A48` | `func_00182870__10cPS2Deviceif` | 104 | MATCH |
| `_Unknown/tu_00182A48` | `func_00182890__10cPS2Devicei` | 40 | MATCH |
| `_Unknown/tu_00182A48` | `func_00182878__10cPS2Devicei` | 48 | MATCH |
| `_Unknown/tu_00182A48` | `func_00182880__10cPS2Devicei` | 96 | MATCH |
| `bx/appman` | `__12cApplication` | 80 | MATCH |
| `bx/appman` | `func_00183540__Fi` | 688 | MATCH |
| `bx/appman` | `func_001837F0__14cUnknown1837F0` | 192 | 95.1% |
| `bx/appman` | `func_001838B0__14cUnknown1837F0` | 56 | MATCH |
| `bx/appman` | `func_001838E8__14cUnknown1837F0i` | 24 | MATCH |
| `bx/appman` | `func_00183900__14cUnknown1837F0Pv` | 32 | MATCH |
| `bx/appman` | `func_00183920__14cUnknown1837F0` | 64 | MATCH |
| `bx/appman` | `func_00183960__12cApplication` | 112 | 81.7% |
| `bx/appman` | `func_001839D0__12cApplicationi` | 56 | MATCH |
| `bx/appman` | `func_00183A08__12cApplicationi` | 96 | MATCH |
| `bx/appman` | `Init__12cApplicationPCc` | 560 | MATCH |
| `bx/appman` | `Purge__12cApplication` | 240 | MATCH |
| `bx/appman` | `Run__12cApplication` | 768 | 86.0% |
| `bx/appman` | `func_00184088__12cApplication` | 88 | MATCH |
| `bx/appman` | `func_001840E0__12cApplication` | 160 | 86.4% |
| `bx/appman` | `func_00184180__12cApplication` | 56 | MATCH |
| `bx/appman` | `func_001841B8__12cApplicationi` | 96 | 71.5% |
| `bx/appman` | `func_00184218__12cApplicationi` | 56 | MATCH |
| `bx/appman` | `__14cUnknown184250` | 512 | 93.8% |
| `bx/appman` | `_$_14cUnknown184250` | 152 | MATCH |
| `bx/appman` | `func_001844E8__14cUnknown184250` | 736 | 86.1% |
| `bx/appman` | `func_001847C8__14cUnknown184250` | 128 | MATCH |
| `bx/appman` | `func_00184848__14cUnknown184250` | 1808 | 75.4% |
| `bx/appman` | `func_00184F58__14cUnknown184250` | 544 | MATCH |
| `bx/appman` | `func_00185178__12cApplication` | 48 | MATCH |
| `bx/appman` | `func_001851A8__14cUnknown184250i` | 376 | MATCH |
| `bx/appman` | `func_00185320__14cUnknown184250` | 656 | 80.1% |
| `bx/appman` | `func_001855B0__14cUnknown184250PCUsT1T1` | 704 | 98.9% |
| `bx/appman` | `func_00185870__14cUnknown184250i` | 112 | MATCH |
| `bx/appman` | `func_001858E0__FPcPCci` | 128 | MATCH |
| `bx/appman` | `func_00185960__FPcPCci` | 40 | MATCH |
| `bx/appman` | `func_00185988__FPcUli` | 112 | MATCH |
| `bx/appman` | `func_001859F8__FPCUcPci` | 720 | 61.6% |
| `bx/appman` | `_$_12cApplication` | 96 | MATCH |
| `bx/appman` | `_GLOBAL_$D$__12cApplication` | 16 | MATCH |
| `bx/appman` | `_GLOBAL_$I$__12cApplication` | 16 | MATCH |
| `bx/appman` | `func_00185D48__14cUnknown337FE8RC4tRGB` | 16 | MATCH |
| `bx/appman` | `func_00185D58__14cUnknown295E90` | 16 | MATCH |
| `bx/appman` | `func_00185D68__14cUnknown295E90` | 16 | MATCH |
| `bx/appman` | `func_00185D78__14cUnknown295E90i` | 16 | MATCH |
| `bx/appman` | `func_00185D88__14cUnknown295E90ii` | 32 | MATCH |
| `bx/appman` | `func_00185DA8__14cUnknown295E90i` | 16 | MATCH |
| `bx/appman` | `func_00185DB8__14cUnknown295E90iif` | 16 | MATCH |
| `bx/appman` | `func_00185DC8__14cUnknown295E90i` | 16 | MATCH |
| `bx/appman` | `func_00185DD8__14cUnknown295E90ffff` | 80 | MATCH |
| `bx/appman` | `func_00185E28__14cUnknown295E90` | 16 | MATCH |
| `bx/appman` | `func_00185E38__FPv` | 104 | MATCH |
| `bx/appman` | `func_00185EA0__12tUnknownARGBfff` | 80 | MATCH |
| `bx/bxobjnode` | `__10cBxObjNodei` | 64 | MATCH |
| `bx/bxobjnode` | `__10cBxObjNodeiP14cBxReplayFrame` | 64 | MATCH |
| `bx/bxobjnode` | `_$_10cBxObjNode` | 96 | MATCH |
| `bx/bxobjnode` | `__14cBxTypeObjNodeii` | 72 | MATCH |
| `bx/bxobjnode` | `__14cBxTypeObjNodeiP14cBxReplayFrame` | 88 | MATCH |
| `bx/bxobjnode` | `__14cBxSortObjNodeii` | 120 | MATCH |
| `bx/bxobjnode` | `__14cBxSortObjNodeiP14cBxReplayFrame` | 88 | MATCH |
| `bx/bxobjnode` | `_$_14cBxSortObjNode` | 24 | MATCH |
| `bx/bxobjnode` | `nextSortIndex__14cBxSortObjNode` | 32 | MATCH |
| `bx/bxobjnode` | `nextNoSortIndex__14cBxSortObjNode` | 32 | MATCH |
| `bx/bxobjnode` | `func_00186198__FR15cControllerNode` | 24 | MATCH |
| `bx/bxobjnode` | `func_001861B0__FR14cBxTypeObjNode` | 16 | MATCH |
| `bx/bxobjnode` | `writeToReplayFrame__14cBxTypeObjNodeP14cBxReplayFrame` | 48 | MATCH |
| `bx/bxobjnode` | `writeToReplayFrame__14cBxSortObjNodeP14cBxReplayFrame` | 88 | MATCH |
| `bx/bxobjnode` | `__10cBucketMan` | 16 | MATCH |
| `bx/bxobjnode` | `init__10cBucketMani` | 328 | MATCH |
| `bx/bxobjnode` | `purge__10cBucketMan` | 168 | MATCH |
| `bx/bxobjnode` | `add__10cBucketManP10cBxObjNodei` | 104 | MATCH |
| `bx/bxobjnode` | `mergeBucket__10cBucketMani` | 408 | MATCH |
| `bx/bxobjnode` | `remove__10cBucketManP10cBxObjNode` | 48 | MATCH |
| `bx/bxobjnode` | `unlink__10cBucketManP10cBxObjNode` | 48 | MATCH |
| `bx/bxobjnode` | `func_001866A8__10cBucketManP10cBxObjNodei` | 80 | MATCH |
| `bx/bxobjnode` | `func_001866F8__10cBucketManii` | 216 | MATCH |
| `bx/bxobjnode` | `first__10cBucketMani` | 48 | MATCH |
| `bx/bxobjnode` | `last__10cBucketMani` | 48 | MATCH |
| `bx/bxobjnode` | `next__10cBucketManP10cBxObjNodei` | 56 | MATCH |
| `bx/bxobjnode` | `prev__10cBucketManP10cBxObjNodei` | 56 | MATCH |
| `bx/bxobjnode` | `addfirst__10cBucketMani` | 48 | MATCH |
| `bx/bxobjnode` | `addnext__10cBucketManP10cBxObjNodei` | 56 | MATCH |
| `bx/bxobjnode` | `updateBucket__10cBucketMani` | 136 | MATCH |
| `bx/bxobjnode` | `func_00186990__10cBucketMani` | 120 | MATCH |
| `bx/bxobjnode` | `purgeBucket__10cBucketMani` | 176 | MATCH |
| `bx/bxobjnode` | `setsortflag__10cBucketMani` | 48 | MATCH |
| `bx/bxobjnode` | `func_00186AE8__10cBucketManii` | 264 | MATCH |
| `bx/bxobjnode` | `_GLOBAL_$I$_$_14cBxTypeObjNode` | 16 | MATCH |
| `bx/bxobjnode` | `getSectionId__14cBxSortObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `getSortIndex__C14cBxSortObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `equal__C14cBxSortObjNodeP10cBxObjNode` | 64 | MATCH |
| `bx/bxobjnode` | `compare__C14cBxSortObjNodeP10cBxObjNode` | 64 | MATCH |
| `bx/bxobjnode` | `func_00186DC8__14cBxSortObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `update__14cBxSortObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `func_00186CA0__14cBxTypeObjNode` | 16 | MATCH |
| `bx/bxobjnode` | `func_00186CB0__14cBxTypeObjNodei` | 16 | MATCH |
| `bx/bxobjnode` | `func_00186CC0__14cBxTypeObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `func_00186CC8__14cBxTypeObjNode` | 16 | MATCH |
| `bx/bxobjnode` | `func_00186DC8__14cBxTypeObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `update__14cBxTypeObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `_$_14cBxTypeObjNode` | 24 | MATCH |
| `bx/bxobjnode` | `__14cBxTypeObjNode` | 32 | MATCH |
| `bx/bxobjnode` | `_$_Q210cBucketMan13tBucketHeader` | 120 | MATCH |
| `bx/bxobjnode` | `readFromReplayFrame__10cBxObjNodeP14cBxReplayFrame` | 8 | MATCH |
| `bx/bxobjnode` | `writeToReplayFrame__10cBxObjNodeP14cBxReplayFrame` | 8 | MATCH |
| `bx/bxobjnode` | `getSectionId__10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `getSortIndex__C10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `equal__C10cBxObjNodeP10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `compare__C10cBxObjNodeP10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `func_00186DC8__10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `update__10cBxObjNode` | 8 | MATCH |
| `bx/bxobjnode` | `__10cBxObjNode` | 32 | MATCH |
| `bx/bxobjnode` | `func_00186DF8__FPv` | 104 | MATCH |
| `bx/bxobjnode` | `func_00186E60__FPv` | 104 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00186EC8__5cGame` | 2928 | 92.0% |
| `_Unknown/tu_00186EC8` | `_$_5cGame` | 688 | 97.1% |
| `_Unknown/tu_00186EC8` | `func_00187CE8__5cGame` | 128 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00187D68__5cGame` | 96 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00187DC8__5cGame` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00187DD8__5cGamei` | 40 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00187E00__5cGame` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00187E10__5cGamef` | 640 | 90.8% |
| `_Unknown/tu_00186EC8` | `func_00188090__5cGame` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `func_001880A0__5cGamei` | 80 | MATCH |
| `_Unknown/tu_00186EC8` | `func_001880F0__5cGamei` | 280 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00188208__5cGame` | 104 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00188270__5cGame` | 2768 | 76.3% |
| `_Unknown/tu_00186EC8` | `func_00188D40__5cGame` | 400 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00188ED0__5cGame` | 152 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00188F68__FP5cGame` | 360 | MATCH |
| `_Unknown/tu_00186EC8` | `func_001890D0__5cGame` | 640 | 87.9% |
| `_Unknown/tu_00186EC8` | `func_00189350__5cGame` | 232 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189438__5cGame` | 520 | 83.6% |
| `_Unknown/tu_00186EC8` | `func_00189640__5cGame` | 240 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189730__5cGame` | 240 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189820__5cGame` | 224 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189900__5cGame` | 584 | 79.3% |
| `_Unknown/tu_00186EC8` | `func_00189B48__Fi` | 48 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189B78__5cGamei` | 48 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189BA8__5cGame` | 200 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189C70__5cGame` | 464 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189E40__Fv` | 176 | MATCH |
| `_Unknown/tu_00186EC8` | `_GLOBAL_$I$func_00186EC8__5cGame` | 232 | MATCH |
| `_Unknown/tu_00186EC8` | `_$_14cUnknown189FD8` | 32 | MATCH |
| `_Unknown/tu_00186EC8` | `func_00189FF8__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A008__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A018__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00186EC8` | `_$_14cUnknown18A028` | 184 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A0E0__14cUnknown18A0E0` | 32 | MATCH |
| `_Unknown/tu_00186EC8` | `_$_14cUnknown18A100` | 32 | MATCH |
| `_Unknown/tu_00186EC8` | `_$_14cUnknown18A120` | 80 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A170__Fv` | 8 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A178__Fv` | 8 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A180__Fv` | 8 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A188__12cApplication` | 8 | MATCH |
| `_Unknown/tu_00186EC8` | `_$_14cUnknown18A190` | 32 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A1B0__FRC8t3Vectorf` | 48 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A1E0__FRC8t3VectorT0` | 48 | MATCH |
| `_Unknown/tu_00186EC8` | `func_0018A210__FPv` | 104 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A278__FiPPc` | 8 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A280__FPUiT0T0` | 136 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A308__Fv` | 224 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A3E8__FPCce` | 272 | 92.2% |
| `_Unknown/tu_0018A278` | `func_0018A4F8__FPCce` | 72 | 74.4% |
| `_Unknown/tu_0018A278` | `func_0018A540__Fv` | 8 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A548__FPCce` | 256 | 91.8% |
| `_Unknown/tu_0018A278` | `func_0018A648__Fv` | 416 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A7E8__FPc` | 64 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A828__Fv` | 48 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A858__FUi` | 8 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018A860__Fv` | 824 | MATCH |
| `_Unknown/tu_0018A278` | `main` | 112 | MATCH |
| `_Unknown/tu_0018A278` | `func_0018AC08__FPCce` | 72 | 74.4% |
| `_Unknown/tu_0018AC50` | `__12cAIUnknown64` | 40 | MATCH |
| `_Unknown/tu_0018AC50` | `_$_12cAIUnknown64` | 80 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018ACC8__12cAIUnknown64` | 200 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018AD90__12cAIUnknown64` | 16 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018ADA0__FP12cAIUnknown64i` | 40 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018ADC8__12cAIUnknown64i` | 40 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018ADF0__12cAIUnknown64PCc` | 128 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018AE70__12cAIUnknown64i` | 56 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018AEA8__12cAIUnknown64i` | 32 | MATCH |
| `_Unknown/tu_0018AC50` | `func_0018AEC8__FPv` | 104 | MATCH |
| `_Unknown/tu_0018AF30` | `_GLOBAL_$D$D_002C4E98` | 16 | MATCH |
| `_Unknown/tu_0018AF30` | `_GLOBAL_$I$D_002C4E98` | 72 | MATCH |
| `_Unknown/tu_0018AF30` | `_$_14cUnknown2C4E98` | 32 | MATCH |
| `_Unknown/tu_0018AF30` | `func_0018AFA8__FPv` | 104 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B010__Fv` | 168 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B0B8__FPCc` | 88 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B110__Fiii` | 496 | 77.2% |
| `_Unknown/tu_0018B010` | `func_0018B300__FPCcT0` | 32 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B320__FPC9tDiscFileT0` | 40 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B348__FPCUiPC9tDiscFile` | 16 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B358__Fi` | 32 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B378__Fv` | 272 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B488__Fv` | 416 | 91.8% |
| `_Unknown/tu_0018B010` | `func_0018B628__Fv` | 552 | 73.9% |
| `_Unknown/tu_0018B010` | `func_0018B850__Fv` | 88 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018B8A8__FiiP9tDiscFilePFi_v` | 648 | 67.0% |
| `_Unknown/tu_0018B010` | `func_0018BB30__FPCciPi` | 328 | 95.1% |
| `_Unknown/tu_0018B010` | `func_0018BC78__FiPcii` | 696 | 93.5% |
| `_Unknown/tu_0018B010` | `func_0018BF30__FiPcPi` | 104 | MATCH |
| `_Unknown/tu_0018B010` | `func_0018BF98__FPCc` | 72 | MATCH |
| `_Unknown/tu_0018BFE0` | `__15cResolutionMenu` | 288 | MATCH |
| `_Unknown/tu_0018BFE0` | `onGainFocus__15cResolutionMenuP8cMenuSys` | 168 | MATCH |
| `_Unknown/tu_0018BFE0` | `onCommand__15cResolutionMenuP9cMenuItemi` | 104 | MATCH |
| `_Unknown/tu_0018BFE0` | `__18cRenderOptionsMenu` | 664 | MATCH |
| `_Unknown/tu_0018BFE0` | `onChange__18cRenderOptionsMenuP9cMenuItem` | 744 | 91.0% |
| `_Unknown/tu_0018BFE0` | `__18cBezierOptionsMenu` | 600 | MATCH |
| `_Unknown/tu_0018BFE0` | `onChange__18cBezierOptionsMenuP9cMenuItem` | 160 | MATCH |
| `_Unknown/tu_0018BFE0` | `__16cGameOptionsMenu` | 440 | MATCH |
| `_Unknown/tu_0018BFE0` | `onCommand__16cGameOptionsMenuP9cMenuItemi` | 80 | MATCH |
| `_Unknown/tu_0018BFE0` | `onChange__16cGameOptionsMenuP9cMenuItem` | 32 | MATCH |
| `_Unknown/tu_0018BFE0` | `__10cDebugMenu` | 632 | MATCH |
| `_Unknown/tu_0018BFE0` | `func_0018CF28__10cDebugMenu` | 8 | MATCH |
| `_Unknown/tu_0018BFE0` | `onCommand__10cDebugMenuP9cMenuItemi` | 208 | MATCH |
| `_Unknown/tu_0018BFE0` | `onGainFocus__10cDebugMenuP8cMenuSys` | 72 | MATCH |
| `_Unknown/tu_0018BFE0` | `onLoseFocus__10cDebugMenu` | 136 | MATCH |
| `_Unknown/tu_0018BFE0` | `__16cSoundVolumeMenu` | 680 | MATCH |
| `_Unknown/tu_0018BFE0` | `func_0018D378__16cSoundVolumeMenu` | 216 | MATCH |
| `_Unknown/tu_0018BFE0` | `input__16cSoundVolumeMenu` | 32 | MATCH |
| `_Unknown/tu_0018BFE0` | `onChange__16cSoundVolumeMenuP9cMenuItem` | 544 | MATCH |
| `_Unknown/tu_0018BFE0` | `_GLOBAL_$I$__15cResolutionMenu` | 232 | MATCH |
| `_Unknown/tu_0018BFE0` | `func_0018D778__10cDebugMenu` | 8 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_10cDebugMenu` | 208 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_16cSoundVolumeMenu` | 200 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_16cGameOptionsMenu` | 128 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_18cRenderOptionsMenu` | 200 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_15cResolutionMenu` | 160 | MATCH |
| `_Unknown/tu_0018BFE0` | `_$_18cBezierOptionsMenu` | 152 | MATCH |
| `_Unknown/tu_0018BFE0` | `func_0018DB98__FPCce` | 56 | 71.4% |
| `util/menu` | `__9cMenuItemi` | 32 | MATCH |
| `util/menu` | `_$_9cMenuItem` | 40 | MATCH |
| `util/menu` | `input__9cMenuItem` | 128 | MATCH |
| `util/menu` | `canHaveFocus__9cMenuItem` | 72 | MATCH |
| `util/menu` | `gainFocus__9cMenuItem12tMIGainFocus` | 8 | MATCH |
| `util/menu` | `loseFocus__9cMenuItem` | 8 | MATCH |
| `util/menu` | `isActive__9cMenuItem` | 16 | MATCH |
| `util/menu` | `activate__9cMenuItemi` | 40 | MATCH |
| `util/menu` | `isLocked__9cMenuItem` | 16 | MATCH |
| `util/menu` | `lock__9cMenuItemi` | 40 | MATCH |
| `util/menu` | `getKey__9cMenuItem` | 32 | MATCH |
| `util/menu` | `func_0018DD80__9cMenuItemi` | 32 | MATCH |
| `util/menu` | `func_0018DDA0__9cMenuItemi` | 32 | MATCH |
| `util/menu` | `__5cMenu` | 40 | MATCH |
| `util/menu` | `_$_5cMenu` | 40 | MATCH |
| `util/menu` | `checkFocus__5cMenu` | 120 | MATCH |
| `util/menu` | `nextFocus__5cMenu` | 264 | MATCH |
| `util/menu` | `prevFocus__5cMenu` | 264 | MATCH |
| `util/menu` | `input__5cMenu` | 144 | MATCH |
| `util/menu` | `onCommand__5cMenuP9cMenuItemi` | 8 | MATCH |
| `util/menu` | `onChange__5cMenuP9cMenuItem` | 8 | MATCH |
| `util/menu` | `render__5cMenu` | 920 | MATCH |
| `util/menu` | `addItem__5cMenuP9cMenuItemi` | 136 | MATCH |
| `util/menu` | `remItem__5cMenui` | 184 | MATCH |
| `util/menu` | `remAllItems__5cMenu` | 16 | MATCH |
| `util/menu` | `setFocus__5cMenui` | 192 | MATCH |
| `util/menu` | `getFocus__5cMenu` | 40 | MATCH |
| `util/menu` | `getFocusItem__5cMenu` | 48 | MATCH |
| `util/menu` | `onGainFocus__5cMenuP8cMenuSys` | 104 | MATCH |
| `util/menu` | `onLoseFocus__5cMenu` | 80 | MATCH |
| `util/menu` | `__8cMenuSys` | 48 | MATCH |
| `util/menu` | `_$_8cMenuSys` | 32 | MATCH |
| `util/menu` | `init__8cMenuSys` | 24 | MATCH |
| `util/menu` | `isActive__8cMenuSys` | 24 | MATCH |
| `util/menu` | `activate__8cMenuSysi` | 8 | MATCH |
| `util/menu` | `input__8cMenuSys` | 288 | MATCH |
| `util/menu` | `getKey__8cMenuSys` | 8 | MATCH |
| `util/menu` | `func_0018E9A0__8cMenuSysi` | 64 | MATCH |
| `util/menu` | `func_0018E9E0__8cMenuSysi` | 56 | MATCH |
| `util/menu` | `setActivePad__8cMenuSysi` | 8 | MATCH |
| `util/menu` | `func_0018EA20__8cMenuSys` | 8 | MATCH |
| `util/menu` | `render__8cMenuSys` | 64 | MATCH |
| `util/menu` | `pushMenu__8cMenuSysP5cMenu` | 152 | MATCH |
| `util/menu` | `popMenu__8cMenuSys` | 176 | MATCH |
| `util/menu` | `__13cBoolMenuItemiPbPCcT3T3` | 120 | MATCH |
| `util/menu` | `input__13cBoolMenuItem` | 208 | MATCH |
| `util/menu` | `preRender__13cBoolMenuItem` | 264 | MATCH |
| `util/menu` | `render__13cBoolMenuItemG5tRect` | 160 | MATCH |
| `util/menu` | `__13cEnumMenuItem` | 72 | MATCH |
| `util/menu` | `__13cEnumMenuItemi` | 64 | MATCH |
| `util/menu` | `__13cEnumMenuItemiPiPCciPC11tCFMEnumTag` | 120 | MATCH |
| `util/menu` | `setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag` | 64 | MATCH |
| `util/menu` | `input__13cEnumMenuItem` | 648 | MATCH |
| `util/menu` | `preRender__13cEnumMenuItem` | 280 | MATCH |
| `util/menu` | `render__13cEnumMenuItemG5tRect` | 208 | MATCH |
| `util/menu` | `__12cSubMenuItemP5cMenuPCc` | 88 | MATCH |
| `util/menu` | `input__12cSubMenuItem` | 112 | MATCH |
| `util/menu` | `preRender__12cSubMenuItem` | 56 | MATCH |
| `util/menu` | `render__12cSubMenuItemG5tRect` | 80 | MATCH |
| `util/menu` | `__12cPopMenuItemPCc` | 72 | MATCH |
| `util/menu` | `input__12cPopMenuItem` | 112 | MATCH |
| `util/menu` | `preRender__12cPopMenuItem` | 56 | MATCH |
| `util/menu` | `render__12cPopMenuItemG5tRect` | 80 | MATCH |
| `util/menu` | `__16cCommandMenuItem` | 56 | MATCH |
| `util/menu` | `__16cCommandMenuItemi` | 72 | MATCH |
| `util/menu` | `__16cCommandMenuItemiPCci` | 88 | MATCH |
| `util/menu` | `init__16cCommandMenuItemPCci` | 16 | MATCH |
| `util/menu` | `input__16cCommandMenuItem` | 136 | MATCH |
| `util/menu` | `preRender__16cCommandMenuItem` | 88 | MATCH |
| `util/menu` | `render__16cCommandMenuItemG5tRect` | 144 | MATCH |
| `util/menu` | `__13cNullMenuItemPCc` | 72 | MATCH |
| `util/menu` | `canHaveFocus__13cNullMenuItem` | 8 | MATCH |
| `util/menu` | `preRender__13cNullMenuItem` | 56 | MATCH |
| `util/menu` | `render__13cNullMenuItemG5tRect` | 80 | MATCH |
| `util/menu` | `__14cSpaceMenuItemi` | 72 | MATCH |
| `util/menu` | `canHaveFocus__14cSpaceMenuItem` | 8 | MATCH |
| `util/menu` | `preRender__14cSpaceMenuItem` | 56 | MATCH |
| `util/menu` | `render__14cSpaceMenuItemG5tRect` | 8 | MATCH |
| `util/menu` | `__12cIntMenuItemi` | 88 | MATCH |
| `util/menu` | `__12cIntMenuItemiPiiiPCc` | 136 | MATCH |
| `util/menu` | `setMinMax__12cIntMenuItemii` | 64 | MATCH |
| `util/menu` | `input__12cIntMenuItem` | 360 | MATCH |
| `util/menu` | `preRender__12cIntMenuItem` | 56 | MATCH |
| `util/menu` | `render__12cIntMenuItemG5tRect` | 128 | MATCH |
| `util/menu` | `__14cFloatMenuItemiPfffPCc` | 144 | MATCH |
| `util/menu` | `input__14cFloatMenuItem` | 432 | MATCH |
| `util/menu` | `preRender__14cFloatMenuItem` | 56 | MATCH |
| `util/menu` | `render__14cFloatMenuItemG5tRect` | 160 | MATCH |
| `util/menu` | `__14cAngleMenuItemiPfffPCc` | 144 | MATCH |
| `util/menu` | `input__14cAngleMenuItem` | 432 | MATCH |
| `util/menu` | `preRender__14cAngleMenuItem` | 56 | MATCH |
| `util/menu` | `render__14cAngleMenuItemG5tRect` | 152 | MATCH |
| `util/menu` | `__15cStringMenuItemi` | 56 | MATCH |
| `util/menu` | `__15cStringMenuItemiPCcPci` | 112 | MATCH |
| `util/menu` | `init__15cStringMenuItemPCcPci` | 24 | MATCH |
| `util/menu` | `input__15cStringMenuItem` | 1040 | MATCH |
| `util/menu` | `__14cColorMenuItemP4tRGBi` | 88 | MATCH |
| `util/menu` | `input__14cColorMenuItem` | 336 | MATCH |
| `util/menu` | `onCommand__19cExpandMenuItemMenuP9cMenuItemi` | 48 | MATCH |
| `util/menu` | `onChange__19cExpandMenuItemMenuP9cMenuItem` | 48 | MATCH |
| `util/menu` | `__15cExpandMenuItem` | 136 | MATCH |
| `util/menu` | `__15cExpandMenuItemiP9cMenuItem` | 160 | MATCH |
| `util/menu` | `addItem__15cExpandMenuItemP9cMenuItemi` | 8 | MATCH |
| `util/menu` | `remItem__15cExpandMenuItemi` | 32 | MATCH |
| `util/menu` | `remAllItems__15cExpandMenuItem` | 72 | MATCH |
| `util/menu` | `setTitle__15cExpandMenuItemP9cMenuItem` | 120 | MATCH |
| `util/menu` | `input__15cExpandMenuItem` | 240 | MATCH |
| `util/menu` | `onCommand__15cExpandMenuItemP9cMenuItemi` | 48 | MATCH |
| `util/menu` | `onChange__15cExpandMenuItemP9cMenuItem` | 48 | MATCH |
| `util/menu` | `preRender__15cExpandMenuItem` | 448 | MATCH |
| `util/menu` | `render__15cExpandMenuItemG5tRect` | 328 | MATCH |
| `util/menu` | `gainFocus__15cExpandMenuItem12tMIGainFocus` | 120 | MATCH |
| `util/menu` | `loseFocus__15cExpandMenuItem` | 40 | MATCH |
| `util/menu` | `__17cRGBTitleMenuItemPCcP4tRGB` | 88 | MATCH |
| `util/menu` | `canHaveFocus__17cRGBTitleMenuItem` | 8 | MATCH |
| `util/menu` | `__12cRGBMenuItemiPCcP4tRGB` | 248 | MATCH |
| `util/menu` | `input__12cRGBMenuItem` | 112 | MATCH |
| `util/menu` | `__10cErrorMenu` | 176 | MATCH |
| `util/menu` | `__10cErrorMenuPCcT1` | 192 | MATCH |
| `util/menu` | `preRender__5cMenu` | 80 | MATCH |
| `util/menu` | `postRender__5cMenu` | 64 | MATCH |
| `util/menu` | `drawBox__FG5tRectG4tRGBi` | 824 | 98.5% |
| `util/menu` | `renderUpArrow__5cMenuRC5tRect` | 656 | MATCH |
| `util/menu` | `renderDownArrow__5cMenuRC5tRect` | 656 | MATCH |
| `util/menu` | `textPreRender__9cMenuItemPCcT1T1` | 584 | MATCH |
| `util/menu` | `textRender__9cMenuItemG5tRectPCcT2T2G4tRGBT5` | 432 | MATCH |
| `util/menu` | `textRender__9cMenuItemG5tRectPCcT2T2` | 440 | MATCH |
| `util/menu` | `preRender__15cStringMenuItem` | 224 | MATCH |
| `util/menu` | `render__15cStringMenuItemG5tRect` | 776 | MATCH |
| `util/menu` | `preRender__14cColorMenuItem` | 568 | MATCH |
| `util/menu` | `render__14cColorMenuItemG5tRect` | 1072 | 99.5% |
| `util/menu` | `preRender__17cRGBTitleMenuItem` | 120 | MATCH |
| `util/menu` | `render__17cRGBTitleMenuItemG5tRect` | 216 | MATCH |
| `util/menu` | `_GLOBAL_$D$_$_9cMenuItem` | 16 | MATCH |
| `util/menu` | `_GLOBAL_$I$_$_9cMenuItem` | 176 | MATCH |
| `util/menu` | `func_00193018__14cUnknown337FE8RC5tRect` | 40 | MATCH |
| `util/menu` | `func_00193040__14cUnknown337FE8G4tRGBf` | 16 | MATCH |
| `util/menu` | `func_00193050__14cUnknown337FE8RC4tRGB` | 16 | MATCH |
| `util/menu` | `func_00193060__14cUnknown295E90ii` | 32 | MATCH |
| `util/menu` | `func_00193080__14cUnknown295E90i` | 16 | MATCH |
| `util/menu` | `func_00193090__14cUnknown295E90iif` | 16 | MATCH |
| `util/menu` | `func_001930A0__14cUnknown295E90i` | 16 | MATCH |
| `util/menu` | `_$_10cErrorMenu` | 88 | MATCH |
| `util/menu` | `setCaption__12cRGBMenuItemPCc` | 8 | MATCH |
| `util/menu` | `_$_12cRGBMenuItem` | 104 | MATCH |
| `util/menu` | `setCaption__17cRGBTitleMenuItemPCc` | 8 | MATCH |
| `util/menu` | `_$_17cRGBTitleMenuItem` | 8 | MATCH |
| `util/menu` | `_$_15cExpandMenuItem` | 64 | MATCH |
| `util/menu` | `_$_19cExpandMenuItemMenu` | 8 | MATCH |
| `util/menu` | `_$_14cColorMenuItem` | 8 | MATCH |
| `util/menu` | `_$_15cStringMenuItem` | 8 | MATCH |
| `util/menu` | `setValueScale__14cAngleMenuItemff` | 16 | MATCH |
| `util/menu` | `setCaption__14cAngleMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setMinMax__14cAngleMenuItemff` | 16 | MATCH |
| `util/menu` | `setValue__14cAngleMenuItemPf` | 8 | MATCH |
| `util/menu` | `_$_14cAngleMenuItem` | 8 | MATCH |
| `util/menu` | `setValueScale__14cFloatMenuItemff` | 16 | MATCH |
| `util/menu` | `setCaption__14cFloatMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setMinMax__14cFloatMenuItemff` | 16 | MATCH |
| `util/menu` | `setValue__14cFloatMenuItemPf` | 8 | MATCH |
| `util/menu` | `_$_14cFloatMenuItem` | 8 | MATCH |
| `util/menu` | `setCaption__12cIntMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setValue__12cIntMenuItemPi` | 8 | MATCH |
| `util/menu` | `_$_12cIntMenuItem` | 8 | MATCH |
| `util/menu` | `_$_14cSpaceMenuItem` | 8 | MATCH |
| `util/menu` | `setStateText__13cNullMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setCaption__13cNullMenuItemPCc` | 8 | MATCH |
| `util/menu` | `_$_13cNullMenuItem` | 8 | MATCH |
| `util/menu` | `setCaption__16cCommandMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setStateText__16cCommandMenuItemPCc` | 8 | MATCH |
| `util/menu` | `_$_16cCommandMenuItem` | 8 | MATCH |
| `util/menu` | `setCaption__12cPopMenuItemPCc` | 8 | MATCH |
| `util/menu` | `_$_12cPopMenuItem` | 8 | MATCH |
| `util/menu` | `setMenu__12cSubMenuItemP5cMenu` | 8 | MATCH |
| `util/menu` | `_$_12cSubMenuItem` | 8 | MATCH |
| `util/menu` | `setCaption__13cEnumMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setEnum__13cEnumMenuItemPi` | 8 | MATCH |
| `util/menu` | `setEnumTags__13cEnumMenuItemiPC11tCFMEnumTag` | 16 | MATCH |
| `util/menu` | `_$_13cEnumMenuItem` | 8 | MATCH |
| `util/menu` | `setCaption__13cBoolMenuItemPCc` | 8 | MATCH |
| `util/menu` | `setValue__13cBoolMenuItemPb` | 8 | MATCH |
| `util/menu` | `_$_13cBoolMenuItem` | 8 | MATCH |
| `util/menu` | `getFont__9cMenuItem` | 16 | MATCH |
| `util/menu` | `getFont__5cMenu` | 16 | MATCH |
| `util/menu` | `getID__9cMenuItem` | 8 | MATCH |
| `util/menu` | `setID__9cMenuItemi` | 8 | MATCH |
| `util/menu` | `func_00193330__FPv` | 104 | MATCH |
| `util/menu` | `func_00193398__14cUnknown337FE8ffff` | 64 | MATCH |
| `util/menu` | `func_001933D8__14cUnknown337FE8fff` | 80 | MATCH |
| `_Unknown/tu_00193428` | `init__7cReplay` | 168 | 85.7% |
| `_Unknown/tu_00193428` | `func_001934D0` | 16 | MATCH |
| `_Unknown/tu_00193428` | `reset__7cReplay` | 672 | 90.3% |
| `_Unknown/tu_00193428` | `allocReplayFrame__7cReplay` | 88 | MATCH |
| `_Unknown/tu_00193428` | `func_001937D8__7cReplayP12cReplayFrame` | 96 | MATCH |
| `_Unknown/tu_00193428` | `freeOneReplayFrame__7cReplay` | 128 | 93.8% |
| `_Unknown/tu_00193428` | `freeReplayFrame__7cReplayP12cReplayFrame` | 136 | MATCH |
| `replay/replay` | `isPauseAI__C7cReplay` | 184 | MATCH |
| `replay/replay` | `func_001939F8__7cReplay` | 144 | MATCH |
| `replay/replay` | `func_00193A88__7cReplay` | 160 | MATCH |
| `replay/replay` | `purge__7cReplay` | 272 | 90.6% |
| `replay/replay` | `func_00193C38__7cReplayiii` | 336 | 95.0% |
| `replay/replay` | `func_00193D88__7cReplayP12cReplayFrameii` | 288 | MATCH |
| `replay/replay` | `restoreFrame__7cReplayP12cReplayFrame` | 16 | MATCH |
| `replay/replay` | `saveBucket__7cReplayP14cBxReplayFramei` | 232 | MATCH |
| `replay/replay` | `restoreFrame__7cReplayP14cBxReplayFrame` | 304 | MATCH |
| `replay/replay` | `restoreBucket__7cReplayP14cBxReplayFramei` | 144 | MATCH |
| `replay/replay` | `restoreObject__7cReplayP14cBxReplayFramei` | 2704 | MATCH |
| `replay/replay` | `saveDeadBucket__7cReplayP14cBxReplayFrame` | 232 | MATCH |
| `replay/replay` | `restoreDeadBucket__7cReplayP14cBxReplayFrame` | 272 | MATCH |
| `replay/replay` | `func_00194DE8__7cReplayi` | 928 | 94.0% |
| `replay/replay` | `func_00195188__7cReplay` | 32 | MATCH |
| `replay/replay` | `func_001951A8__7cReplayUi` | 56 | MATCH |
| `replay/replay` | `func_001951E0__7cReplayUi` | 32 | MATCH |
| `replay/replay` | `func_00195200__7cReplay` | 56 | MATCH |
| `replay/replay` | `func_00195238__7cReplayi` | 144 | MATCH |
| `replay/replay` | `func_001952C8__7cReplay` | 64 | MATCH |
| `replay/replay` | `func_00195308__7cReplayi` | 40 | MATCH |
| `replay/replay` | `func_00195330__7cReplayUi` | 184 | MATCH |
| `replay/replay` | `func_001953E8__7cReplayUi` | 112 | MATCH |
| `replay/replay` | `func_00195458__7cReplayUi` | 112 | MATCH |
| `replay/replay` | `func_001954C8__7cReplayiP12cReplayFrame` | 88 | MATCH |
| `replay/replay` | `func_00195520__7cReplayP12cReplayFrame` | 48 | MATCH |
| `replay/replay` | `func_00195550__7cReplay` | 72 | MATCH |
| `replay/replay` | `func_00195598__7cReplay` | 72 | MATCH |
| `replay/replay` | `func_001955E0__7cReplay` | 72 | MATCH |
| `replay/replay` | `func_00195628__7cReplay` | 144 | MATCH |
| `replay/replay` | `func_001956B8__7cReplay` | 80 | MATCH |
| `replay/replay` | `func_00195708__7cReplay` | 80 | MATCH |
| `replay/replay` | `endReplay__7cReplay` | 80 | MATCH |
| `replay/replay` | `startRace__7cReplay` | 32 | MATCH |
| `replay/replay` | `func_001957C8__7cReplay` | 944 | 98.3% |
| `replay/replay` | `func_00195B78__7cReplay` | 488 | MATCH |
| `replay/replay` | `func_00195D60__7cReplay` | 192 | MATCH |
| `replay/replay` | `func_00195E20__7cReplayi` | 168 | MATCH |
| `replay/replay` | `func_00195EC8__7cReplayP14cUnknown193118` | 88 | MATCH |
| `replay/replay` | `func_00195F20__7cReplayP14cUnknown195440` | 72 | MATCH |
| `replay/replay` | `func_00195F68__7cReplayiP14cUnknown195440` | 136 | MATCH |
| `replay/replay` | `func_00195FF0__7cReplay` | 184 | 85.0% |
| `replay/replay` | `addCache__7cReplay` | 152 | MATCH |
| `replay/replay` | `removeCache__7cReplayP12cReplayCache` | 88 | MATCH |
| `replay/replay` | `func_00196198__7cReplayP14cUnknown1956B0` | 280 | MATCH |
| `replay/replay` | `func_001962B0__7cReplayUii` | 304 | 91.3% |
| `replay/replay` | `func_001963E0__7cReplayiP14cUnknown193A78` | 200 | MATCH |
| `replay/replay` | `func_001964A8__7cReplayiUi` | 88 | MATCH |
| `replay/replay` | `func_00196500__7cReplay` | 184 | MATCH |
| `replay/replay` | `func_001965B8__7cReplay` | 360 | 67.6% |
| `replay/replay` | `func_00196720__7cReplay` | 72 | MATCH |
| `replay/replay` | `func_00196768__7cReplay` | 344 | 95.1% |
| `replay/replay` | `func_001968C0__7cReplay` | 256 | 90.3% |
| `replay/replay` | `__12cReplayCache` | 40 | MATCH |
| `replay/replay` | `_$_12cReplayCache` | 80 | MATCH |
| `replay/replay` | `reset__12cReplayCache` | 32 | MATCH |
| `replay/replay` | `func_00196A58` | 40 | MATCH |
| `replay/replay` | `func_00196A80` | 80 | MATCH |
| `replay/replay` | `moveTo__12cReplayCacheUi` | 184 | MATCH |
| `replay/replay` | `updateControlCmd__12cReplayCacheR11tControlCmd` | 168 | MATCH |
| `replay/replay` | `func_00196C30` | 176 | MATCH |
| `replay/replay` | `func_00196CE0` | 120 | MATCH |
| `replay/replay` | `func_00196D58` | 200 | MATCH |
| `replay/replay` | `addControlCmd__12cReplayCacheRC11tControlCmd` | 240 | 82.3% |
| `replay/replay` | `getControlCmd__12cReplayCacheR11tControlCmd` | 216 | MATCH |
| `replay/replay` | `func_00196FE8` | 32 | MATCH |
| `replay/replay` | `func_00197008` | 56 | MATCH |
| `replay/replay` | `func_00197040` | 208 | 97.3% |
| `replay/replay` | `func_00197110` | 56 | MATCH |
| `replay/replay` | `func_00197148` | 72 | MATCH |
| `replay/replay` | `func_00197190` | 72 | MATCH |
| `replay/replay` | `func_001971D8` | 64 | MATCH |
| `replay/replay` | `func_00197218__14cBxReplayFrame` | 48 | MATCH |
| `replay/replay` | `func_00197248__14cBxReplayFrame` | 216 | MATCH |
| `replay/replay` | `func_00197320__14cBxReplayFrame` | 104 | MATCH |
| `replay/replay` | `func_00197388__14cBxReplayFrame` | 24 | MATCH |
| `replay/replay` | `func_001973A0__14cBxReplayFrame` | 80 | MATCH |
| `replay/replay` | `write__14cBxReplayFramePCci` | 392 | 97.7% |
| `replay/replay` | `func_00197578__14cBxReplayFrameP14cBxReplayFramei` | 152 | MATCH |
| `replay/replay` | `func_00197610__14cBxReplayFramePCci` | 296 | 67.7% |
| `replay/replay` | `func_00197738__14cBxReplayFramei` | 360 | 2.6% |
| `replay/replay` | `read__14cBxReplayFramePci` | 256 | 95.1% |
| `replay/replay` | `func_001979A0__14cBxReplayFramePci` | 72 | MATCH |
| `replay/replay` | `func_001979E8__14cBxReplayFramei` | 176 | 87.9% |
| `replay/replay` | `func_00197A98__14cBxReplayFrame` | 136 | 89.6% |
| `replay/replay` | `func_00197B20__14cBxReplayFrame` | 56 | MATCH |
| `replay/replay` | `func_00197B58__14cBxReplayFramePPcPCc` | 216 | 95.4% |
| `replay/replay` | `func_00197C30__FP14cBxReplayFrameT0` | 112 | 84.9% |
| `replay/replay` | `func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0` | 168 | 86.7% |
| `replay/replay` | `func_00197D48__FP14cBxReplayFrameT0` | 56 | MATCH |
| `replay/replay` | `func_00197D80__FP14cBxReplayFrameT0` | 56 | MATCH |
| `replay/replay` | `func_00197DB8__FP14cBxReplayFrameP17cAIUnknownRefItemT0` | 72 | MATCH |
| `replay/replay` | `func_00197E00__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0` | 104 | MATCH |
| `replay/replay` | `func_00197E68__FP14cBxReplayFramePcT0` | 56 | MATCH |
| `replay/replay` | `func_00197EA0__FP14cBxReplayFramePcT0` | 56 | MATCH |
| `replay/replay` | `func_00197ED8__14cBxReplayFrame` | 80 | MATCH |
| `replay/replay` | `func_00197F28__14cBxReplayFrameP14cBxReplayFrame` | 96 | MATCH |
| `replay/replay` | `func_00197F88__12cReplayFrame` | 40 | MATCH |
| `replay/replay` | `clearFrame__12cReplayFrame` | 40 | MATCH |
| `replay/replay` | `func_00197FD8__12cReplayFrame` | 48 | MATCH |
| `replay/replay` | `func_00198008__12cReplayFrame` | 32 | MATCH |
| `replay/replay` | `loadFrame__12cReplayFramePPc` | 128 | MATCH |
| `replay/replay` | `__14cUnknown193118i` | 56 | MATCH |
| `replay/replay` | `_$_14cUnknown193118` | 80 | MATCH |
| `replay/replay` | `func_00198130__14cUnknown193118` | 56 | MATCH |
| `replay/replay` | `func_00198168__14cUnknown193118` | 144 | MATCH |
| `replay/replay` | `func_001981F8__14cUnknown193118` | 16 | MATCH |
| `replay/replay` | `func_00198208__14cUnknown193118` | 176 | MATCH |
| `replay/replay` | `func_001982B8__14cUnknown193118` | 40 | MATCH |
| `replay/replay` | `func_001982E0__14cUnknown193118` | 88 | MATCH |
| `replay/replay` | `func_00198338__14cUnknown193118` | 96 | MATCH |
| `replay/replay` | `func_00198398__14cUnknown193118` | 80 | MATCH |
| `replay/replay` | `func_001983E8__14cUnknown193118P12cReplayFrame` | 120 | MATCH |
| `replay/replay` | `func_00198460__14cUnknown193118` | 312 | 91.2% |
| `replay/replay` | `func_00198598__14cUnknown193118P14cUnknown193A78` | 40 | MATCH |
| `replay/replay` | `func_001985C0__14cUnknown193118` | 96 | MATCH |
| `replay/replay` | `func_00198620__14cUnknown193118PPc` | 216 | MATCH |
| `replay/replay` | `func_001986F8__14cUnknown193118PPc` | 216 | 83.1% |
| `replay/replay` | `func_001987D0__14cUnknown193A78` | 64 | MATCH |
| `replay/replay` | `func_00198810__14cUnknown193A78` | 48 | MATCH |
| `replay/replay` | `func_00198840__14cUnknown193A78` | 8 | MATCH |
| `replay/replay` | `func_00198848__14cUnknown193A78PPc` | 184 | MATCH |
| `replay/replay` | `func_00198900__14cUnknown193A78PPc` | 144 | 85.9% |
| `replay/replay` | `startAutoReplay__7cReplay` | 80 | 94.7% |
| `replay/replay` | `stopAutoReplay__7cReplay` | 72 | MATCH |
| `replay/replay` | `func_00198A28__7cReplayP8cBoarder` | 96 | 95.6% |
| `replay/replay` | `func_00198A88__7cReplay` | 104 | MATCH |
| `replay/replay` | `func_00198AF0` | 376 | 93.1% |
| `replay/replay` | `initSave__7cReplay` | 240 | MATCH |
| `replay/replay` | `writeBuffered__7cReplay` | 168 | MATCH |
| `replay/replay` | `getSaveData__7cReplayPPcRi` | 464 | 92.8% |
| `replay/replay` | `writeHeaderStart__7cReplay` | 208 | MATCH |
| `replay/replay` | `writeHeader__7cReplay` | 32 | MATCH |
| `replay/replay` | `func_001990C0__7cReplay` | 56 | MATCH |
| `replay/replay` | `func_001990F8__7cReplay` | 80 | 86.7% |
| `replay/replay` | `writeFramesStart__7cReplay` | 64 | MATCH |
| `replay/replay` | `writeFrames__7cReplay` | 248 | 68.0% |
| `replay/replay` | `func_00199280__7cReplay` | 24 | MATCH |
| `replay/replay` | `func_00199298__7cReplay` | 232 | MATCH |
| `replay/replay` | `writeInputStart__7cReplay` | 48 | MATCH |
| `replay/replay` | `writeInput__7cReplay` | 272 | MATCH |
| `replay/replay` | `func_001994C0__7cReplay` | 24 | MATCH |
| `replay/replay` | `func_001994D8__7cReplay` | 136 | MATCH |
| `replay/replay` | `writePadStart__7cReplay` | 160 | MATCH |
| `replay/replay` | `writePad__7cReplay` | 96 | MATCH |
| `replay/replay` | `func_00199660__7cReplay` | 80 | MATCH |
| `replay/replay` | `func_001996B0__7cReplay` | 80 | MATCH |
| `replay/replay` | `func_00199700` | 440 | 83.4% |
| `replay/replay` | `load__7cReplayPPc` | 856 | 94.8% |
| `replay/replay` | `func_00199C10__14cUnknown194D18` | 56 | MATCH |
| `replay/replay` | `func_00199C48__14cUnknown194D18` | 80 | MATCH |
| `replay/replay` | `func_00199C98__14cUnknown194D18` | 8 | MATCH |
| `replay/replay` | `func_00199CA0__14cUnknown194D18` | 72 | 76.9% |
| `replay/replay` | `func_00199CE8__14cUnknown194D18Ui` | 816 | MATCH |
| `replay/replay` | `func_0019A018__14cUnknown194D18Ui` | 296 | MATCH |
| `replay/replay` | `func_0019A140__14cUnknown194D18` | 40 | MATCH |
| `replay/replay` | `func_0019A168__14cUnknown194D18Ui` | 216 | MATCH |
| `replay/replay` | `func_0019A240__14cUnknown194D18Ui` | 104 | MATCH |
| `replay/replay` | `func_0019A2A8__14cUnknown194D18Ui` | 104 | 90.7% |
| `replay/replay` | `func_0019A310__14cUnknown194D18i` | 56 | MATCH |
| `replay/replay` | `func_0019A348__14cUnknown194D18` | 120 | 99.3% |
| `replay/replay` | `func_0019A3C0__14cUnknown195440` | 32 | MATCH |
| `replay/replay` | `func_0019A3E0__14cUnknown195440` | 32 | 85.0% |
| `replay/replay` | `func_0019A400__14cUnknown195440` | 40 | 86.3% |
| `replay/replay` | `func_0019A428__14cUnknown195440` | 64 | 68.1% |
| `replay/replay` | `func_0019A468__14cUnknown195440Ui` | 80 | MATCH |
| `replay/replay` | `func_0019A4B8__14cUnknown195440Ui` | 136 | MATCH |
| `replay/replay` | `func_0019A540__14cUnknown195440` | 24 | MATCH |
| `replay/replay` | `func_0019A558__14cUnknown195440P14cUnknown193A78` | 40 | MATCH |
| `replay/replay` | `func_0019A580__14cUnknown195440i` | 24 | MATCH |
| `replay/replay` | `_GLOBAL_$I$isPauseAI__C7cReplay` | 240 | MATCH |
| `replay/replay` | `func_0019A688__14cUnknown195440` | 32 | MATCH |
| `replay/replay` | `func_0019A6A8__14cUnknown1956B0` | 16 | MATCH |
| `replay/replay` | `func_0019A6B8__14cBxReplayFrame` | 8 | MATCH |
| `replay/replay` | `func_0019A6C0__14cBxReplayFrame` | 8 | MATCH |
| `replay/replay` | `_$_14cUnknown193A78` | 32 | MATCH |
| `replay/replay` | `func_0019A6E8__14cBxReplayFrame` | 8 | MATCH |
| `replay/replay` | `func_0019A6F0__FPv` | 104 | MATCH |
| `replay/replay` | `func_0019A758__FPv` | 104 | MATCH |
| `_Unknown/tu_0019A7C0` | `func_0019A7C0__FPCUs` | 56 | MATCH |
| `_Unknown/tu_0019A7C0` | `func_0019A7F8__FPUsPCUs` | 56 | MATCH |
| `_Unknown/tu_0019A7C0` | `func_0019A830__FPUsPCc` | 64 | MATCH |
| `_Unknown/tu_0019A7C0` | `func_0019A870__FPUsPCUs` | 56 | MATCH |
| `_Unknown/tu_0019A7C0` | `func_0019A8A8__FPUsPCUse` | 72 | 68.9% |
| `_Unknown/tu_0019A7C0` | `func_0019A8F0__FPUsPCce` | 168 | 85.7% |
| `_Unknown/tu_0019A7C0` | `func_0019A998__Fi` | 112 | MATCH |
| `_Unknown/tu_0019AA08` | `__14cUnknown19AA08` | 40 | MATCH |
| `_Unknown/tu_0019AA08` | `_$_14cUnknown19AA08` | 32 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AA50` | 8 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AA58__14cUnknown19AA08` | 464 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AC28__14cUnknown19AA08` | 296 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AD50__14cUnknown19AA08` | 224 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AE30__14cUnknown19AA08` | 176 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AEE0__14cUnknown19AA08` | 56 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AF18__14cUnknown19AA08P5cFont` | 40 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AF40__14cUnknown19AA08ffff` | 24 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019AF58__14cUnknown19AA08PCUs` | 168 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B000__14cUnknown19AA08PCc` | 184 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B0B8__14cUnknown19AA08ff` | 40 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B0E0__14cUnknown19AA08` | 632 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B358__14cUnknown19AA08` | 48 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B388__14cUnknown19AA08` | 72 | MATCH |
| `_Unknown/tu_0019AA08` | `_GLOBAL_$I$__14cUnknown19AA08` | 232 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B4B8__14cUnknown337FE8RC5tARGB` | 24 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B4D0__FPv` | 104 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B538__FPv` | 104 | MATCH |
| `_Unknown/tu_0019AA08` | `func_0019B5A0__14cUnknown337FE8ffff` | 64 | MATCH |
| `path/basepath` | `initPath__5cPathPc` | 168 | MATCH |
| `path/basepath` | `func_0019B688__5cPathRC6t4vectP6t4vectPf` | 448 | MATCH |
| `path/basepath` | `func_0019B848__5cPathRC6t4vectP6t4vectPfP13tAIUnknown390` | 568 | MATCH |
| `path/basepath` | `func_0019BA80__5cPathf` | 104 | MATCH |
| `path/basepath` | `func_0019BAE8__5cPathii` | 80 | MATCH |
| `path/basepath` | `func_0019BB38__5cPathi` | 64 | MATCH |
| `path/basepath` | `getProximity__C5cPathRC6t4vect` | 136 | MATCH |
| `path/basepath` | `getEventsInRange__5cPathffPPP14tPathEventNodePii` | 248 | MATCH |
| `path/basepath` | `getPathPos__C5cPathfPb` | 304 | MATCH |
| `path/basepath` | `getLength__C5cPath` | 64 | MATCH |
| `path/basepath` | `isForkInPath__5cPathff` | 104 | MATCH |
| `path/basepath` | `isPathInBox__C5cPathRC8t3VectorT1` | 112 | MATCH |
| `path/basepath` | `getEventsInRange__10cEventPathffPPP14tPathEventNodePii` | 40 | MATCH |
| `path/basepath` | `isForkInPath__10cEventPathff` | 128 | MATCH |
| `path/basepath` | `initPath__10cEventPathPc` | 96 | MATCH |
| `path/basepath` | `initPath__7cAIPathPc` | 104 | MATCH |
| `path/basepath` | `getResetPos__C7cAIPathRf` | 192 | MATCH |
| `path/basepath` | `func_0019C170__7cAIPathf` | 120 | MATCH |
| `path/basepath` | `getBaseDistanceLeft__C10cEventPath` | 8 | MATCH |
| `path/basepath` | `getNumEvents__C5cPath` | 8 | MATCH |
| `path/basepath` | `getAllEvents__5cPath` | 8 | MATCH |
| `path/basepath` | `getStart__C5cPath` | 48 | MATCH |
| `path/pathsys` | `loadPaths__8cPathSysPCc` | 568 | 94.6% |
| `path/pathsys` | `purgePaths__8cPathSys` | 104 | MATCH |
| `path/pathsys` | `func_0019C4D0__8cPathSys` | 8 | MATCH |
| `path/pathsys` | `func_0019C4D8__8cPathSysi` | 24 | MATCH |
| `path/pathsys` | `func_0019C4F0__8cPathSysRC6t4vectPP7cAIPathi` | 400 | MATCH |
| `path/pathsys` | `func_0019C680__8cPathSysRC6t4vectPP10cEventPathi` | 400 | MATCH |
| `path/pathsys` | `func_0019C810__8cPathSysP6t4vectf` | 264 | MATCH |
| `path/pathsys` | `func_0019C918__8cPathSysii` | 144 | MATCH |
| `path/pathsys` | `func_0019C9A8__8cPathSysP10cEventPath` | 64 | MATCH |
| `path/pathsys` | `func_0019C9E8__8cPathSysP7cAIPath` | 64 | MATCH |
| `path/pathsys` | `func_0019CA28__FPv` | 104 | MATCH |
| `_Unknown/tu_0019CA90` | `func_0019CA90` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0019CAE8` | `func_0019CAE8` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0019CB40` | `func_0019CB40` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0019CB98` | `func_0019CB98` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0019CBF0` | `func_0019CBF0` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 688 | 92.9% |
| `_Unknown/tu_0019CC48` | `__15cAnimObjectNodeiP14cBxReplayFrame` | 512 | 95.3% |
| `_Unknown/tu_0019CC48` | `_$_15cAnimObjectNode` | 240 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C68__15cAnimObjectNodePC11tScriptPoseT1P12tScriptRider` | 232 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019D2D0__15cAnimObjectNode` | 120 | MATCH |
| `_Unknown/tu_0019CC48` | `update__15cAnimObjectNode` | 464 | MATCH |
| `_Unknown/tu_0019CC48` | `loseFocus__15cAnimObjectNode` | 88 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019D570__15cAnimObjectNode` | 200 | 94.0% |
| `_Unknown/tu_0019CC48` | `func_00186DC8__15cAnimObjectNode` | 80 | 60.0% |
| `_Unknown/tu_0019CC48` | `func_0019D688__15cAnimObjectNodePC8t4Matrixi` | 1128 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C10__15cAnimObjectNode` | 1496 | stub |
| `_Unknown/tu_0019CC48` | `signal__15cAnimObjectNodeif` | 120 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019E140__15cAnimObjectNodei` | 48 | MATCH |
| `_Unknown/tu_0019CC48` | `writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame` | 240 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C30__15cAnimObjectNode` | 824 | 54.8% |
| `_Unknown/tu_0019CC48` | `func_0019E598__15cAnimObjectNodeRC8t4VectorRC8t3Vector` | 64 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C18__15cAnimObjectNode` | 8 | MATCH |
| `_Unknown/tu_0019CC48` | `__14cAnimDeltaNodeiP15tInstanceRecordP15tAnimObjectDatai` | 88 | MATCH |
| `_Unknown/tu_0019CC48` | `__14cAnimDeltaNodeiP14cBxReplayFrame` | 80 | MATCH |
| `_Unknown/tu_0019CC48` | `update__14cAnimDeltaNode` | 232 | MATCH |
| `_Unknown/tu_0019CC48` | `signal__14cAnimDeltaNodeif` | 32 | MATCH |
| `_Unknown/tu_0019CC48` | `writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame` | 64 | MATCH |
| `_Unknown/tu_0019CC48` | `__14cAnimComboNodeiP15tInstanceRecordP15tAnimObjectDatai` | 376 | MATCH |
| `_Unknown/tu_0019CC48` | `__14cAnimComboNodeiP14cBxReplayFrame` | 256 | MATCH |
| `_Unknown/tu_0019CC48` | `_$_14cAnimComboNode` | 112 | MATCH |
| `_Unknown/tu_0019CC48` | `update__14cAnimComboNode` | 200 | MATCH |
| `_Unknown/tu_0019CC48` | `signal__14cAnimComboNodeif` | 256 | 91.9% |
| `_Unknown/tu_0019CC48` | `loseFocus__14cAnimComboNode` | 128 | MATCH |
| `_Unknown/tu_0019CC48` | `writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame` | 104 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019D570__14cAnimComboNode` | 272 | 97.1% |
| `_Unknown/tu_0019CC48` | `__16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai` | 328 | 99.9% |
| `_Unknown/tu_0019CC48` | `__16cAnimTexFlipNodeiP14cBxReplayFrame` | 128 | MATCH |
| `_Unknown/tu_0019CC48` | `update__16cAnimTexFlipNode` | 312 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00186DC8__16cAnimTexFlipNode` | 80 | 72.4% |
| `_Unknown/tu_0019CC48` | `func_0019D688__16cAnimTexFlipNodePC8t4Matrixi` | 112 | MATCH |
| `_Unknown/tu_0019CC48` | `writeToReplayFrame__16cAnimTexFlipNodeP14cBxReplayFrame` | 88 | MATCH |
| `_Unknown/tu_0019CC48` | `_GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 88 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019F2E8__15cAnimObjectNode` | 208 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019F3B8__15cAnimObjectNode` | 304 | 92.6% |
| `_Unknown/tu_0019CC48` | `func_0019F4E8` | 32 | stub |
| `_Unknown/tu_0019CC48` | `_$_16cAnimTexFlipNode` | 112 | MATCH |
| `_Unknown/tu_0019CC48` | `_$_14cAnimDeltaNode` | 24 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C28__15cAnimObjectNodeRC8t4VectorRC8t3Vector` | 8 | MATCH |
| `_Unknown/tu_0019CC48` | `func_00122C80__15cAnimObjectNode` | 16 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019F5A8` | 40 | stub |
| `_Unknown/tu_0019CC48` | `func_0019F5D0__14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019F5E0__FPv` | 104 | MATCH |
| `_Unknown/tu_0019CC48` | `func_0019F648__FPv` | 104 | MATCH |
| `_Unknown/tu_0019F6B0` | `__14cUnknown337FE8` | 40 | MATCH |
| `_Unknown/tu_0019F6B0` | `func_0019F6D8__14cUnknown337FE8ffff` | 400 | 96.0% |
| `_Unknown/tu_0019F6B0` | `func_0019F868__14cUnknown337FE8ffffG5tARGBT5T5T5` | 672 | 92.4% |
| `_Unknown/tu_0019F6B0` | `func_0019FB08__14cUnknown337FE8ffffffff` | 392 | 96.6% |
| `_Unknown/tu_0019F6B0` | `func_0019FC90__14cUnknown337FE8ffffffff` | 392 | 96.3% |
| `_Unknown/tu_0019F6B0` | `func_0019FE18__14cUnknown337FE8ffff` | 280 | MATCH |
| `_Unknown/tu_0019F6B0` | `func_0019FF30__14cUnknown337FE8ffffRC5tARGBT5` | 320 | 99.5% |
| `_Unknown/tu_0019F6B0` | `func_001A0070__14cUnknown337FE8ffff` | 448 | 74.9% |
| `_Unknown/tu_0019F6B0` | `func_001A0230__14cUnknown337FE8ffffff` | 336 | 96.5% |
| `_Unknown/tu_0019F6B0` | `_GLOBAL_$I$__14cUnknown337FE8` | 16 | MATCH |
| `_Unknown/tu_0019F6B0` | `func_001A0390__14cUnknown295E90iPC9tBxVertexi` | 16 | MATCH |
| `_Unknown/tu_0019F6B0` | `func_001A03A0__14cUnknown295E90iPC9tBxVertex` | 16 | MATCH |
| `_Unknown/tu_001A03B0` | `__5cFont` | 40 | MATCH |
| `_Unknown/tu_001A03B0` | `__5cFontPCci` | 56 | MATCH |
| `_Unknown/tu_001A03B0` | `_$_5cFont` | 80 | MATCH |
| `_Unknown/tu_001A03B0` | `loadFont__5cFontPCci` | 120 | MATCH |
| `_Unknown/tu_001A03B0` | `purge__5cFont` | 64 | MATCH |
| `render/font` | `linkFont__5cFontPCcii` | 656 | MATCH |
| `render/font` | `findChar__C5cFonti` | 152 | MATCH |
| `render/font` | `textExtent__C5cFontPCcP5tRectf` | 584 | MATCH |
| `render/font` | `textExtent__C5cFontPCUsP5tRectf` | 584 | MATCH |
| `render/font` | `charAdvance__C5cFontc` | 40 | MATCH |
| `render/font` | `charAdvance__C5cFontUs` | 40 | MATCH |
| `render/font` | `downloadTexture__5cFontPC5SHAPE` | 672 | MATCH |
| `render/font` | `text__5cFontiiPCce` | 96 | 26.8% |
| `render/font` | `text__5cFontiiPCUse` | 96 | 26.8% |
| `render/font` | `text__5cFontffPCce` | 88 | 71.6% |
| `render/font` | `text__5cFontffPCUse` | 88 | 71.6% |
| `render/font` | `textf__5cFontfffPCce` | 64 | 77.5% |
| `render/font` | `textf__5cFontfffPCUse` | 64 | 77.5% |
| `render/font` | `textf__5cFontfiiPCce` | 88 | 67.4% |
| `render/font` | `textf__5cFontfiiPCUse` | 88 | 67.4% |
| `render/font` | `func_001A1260__5cFontffPCce` | 264 | 95.5% |
| `render/font` | `func_001A1368__5cFontffPCUse` | 264 | 95.5% |
| `render/font` | `func_001A1470__5cFontfffPCce` | 264 | 93.9% |
| `render/font` | `func_001A1578__5cFontfffPCUse` | 264 | 93.9% |
| `render/font` | `func_001A1680__5cFontffPCcPc` | 24 | MATCH |
| `render/font` | `func_001A1698__5cFontffPCUsPc` | 24 | MATCH |
| `render/font` | `func_001A16B0__5cFontfffPCcPc` | 104 | MATCH |
| `render/font` | `func_001A1718__5cFontfffPCUsPc` | 104 | MATCH |
| `render/font` | `text__5cFontffPCcf` | 1544 | 85.8% |
| `render/font` | `text__5cFontffPCUsf` | 1544 | 85.8% |
| `render/font` | `func_001A2390__5cFontPCcfff` | 224 | MATCH |
| `render/font` | `func_001A2470__5cFontPCUsfff` | 224 | MATCH |
| `render/font` | `func_001A2550__14cUnknown295E90ii` | 32 | MATCH |
| `render/font` | `func_001A2570__14cUnknown295E90i` | 16 | MATCH |
| `render/font` | `func_001A2580__FPv` | 104 | MATCH |
| `render/font` | `func_001A25E8__FPv` | 104 | MATCH |
| `ui/overlayman` | `func_001A2650__FiPUs` | 232 | MATCH |
| `ui/overlayman` | `func_001A2738__FPCcffffRC5tARGBi` | 672 | 86.9% |
| `ui/overlayman` | `__11cOverlayMani` | 1864 | MATCH |
| `ui/overlayman` | `_$_11cOverlayMan` | 160 | MATCH |
| `ui/overlayman` | `func_001A31C0__11cOverlayMan` | 80 | MATCH |
| `ui/overlayman` | `func_001A3210__11cOverlayMan` | 80 | MATCH |
| `ui/overlayman` | `func_001A3260__11cOverlayMan` | 80 | MATCH |
| `ui/overlayman` | `func_001A32B0__11cOverlayManii` | 24 | MATCH |
| `ui/overlayman` | `func_001A32C8__11cOverlayManii` | 24 | MATCH |
| `ui/overlayman` | `func_001A32E0__11cOverlayMani` | 40 | MATCH |
| `ui/overlayman` | `func_001A3308` | 696 | MATCH |
| `ui/overlayman` | `update__11cOverlayMan` | 120 | MATCH |
| `ui/overlayman` | `func_001A3638__11cOverlayMan` | 88 | MATCH |
| `ui/overlayman` | `func_001A3690__11cOverlayMan` | 88 | MATCH |
| `ui/overlayman` | `func_001A36E8__11cOverlayMan` | 48 | MATCH |
| `ui/overlayman` | `func_001A3718__11cOverlayMan` | 48 | MATCH |
| `ui/overlayman` | `func_001A3748__11cOverlayMan` | 8 | MATCH |
| `ui/overlayman` | `func_001A3750__11cOverlayMan` | 8 | MATCH |
| `ui/overlayman` | `func_001A3758__11cOverlayMan` | 8 | MATCH |
| `ui/overlayman` | `func_001A3760__11cOverlayMan` | 48 | MATCH |
| `ui/overlayman` | `func_001A3790__11cOverlayMan` | 48 | MATCH |
| `ui/overlayman` | `func_001A37C0__14cScreenOverlayi` | 192 | MATCH |
| `ui/overlayman` | `func_001A3880__14cScreenOverlayi` | 208 | MATCH |
| `ui/overlayman` | `func_001A3950` | 488 | 81.0% |
| `ui/overlayman` | `func_001A3B38` | 488 | 81.0% |
| `ui/overlayman` | `func_001A3D20` | 20696 | 68.8% |
| `ui/overlayman` | `func_001A8DF8` | 24 | MATCH |
| `ui/overlayman` | `func_001A8E10` | 680 | 83.3% |
| `ui/overlayman` | `func_001A90B8` | 360 | MATCH |
| `ui/overlayman` | `func_001A9220` | 624 | 97.1% |
| `ui/overlayman` | `func_001A9490__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001A9498__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001A94A0__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001A94A8__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001A94B0__14cScreenOverlayi` | 256 | MATCH |
| `ui/overlayman` | `func_001A95B0__14cScreenOverlayi` | 336 | MATCH |
| `ui/overlayman` | `__16cBackdropOverlay` | 272 | MATCH |
| `ui/overlayman` | `func_001A9810__16cBackdropOverlay` | 432 | MATCH |
| `ui/overlayman` | `func_001A99C0__16cBackdropOverlay` | 288 | MATCH |
| `ui/overlayman` | `func_001A9AE0__16cBackdropOverlayffff` | 448 | MATCH |
| `ui/overlayman` | `func_001A9CA0__16cBackdropOverlayiffff` | 384 | 96.9% |
| `ui/overlayman` | `func_001A9E20__16cBackdropOverlayPCUsT1T1T1T1` | 496 | 91.9% |
| `ui/overlayman` | `func_001AA010__16cBackdropOverlay` | 848 | 96.5% |
| `ui/overlayman` | `func_001AA360` | 520 | MATCH |
| `ui/overlayman` | `func_001AA568` | 1136 | 85.8% |
| `ui/overlayman` | `func_001AA9D8` | 928 | 84.7% |
| `ui/overlayman` | `func_001AAD78__16cBackdropOverlayi` | 168 | MATCH |
| `ui/overlayman` | `func_001AAE20__16cBackdropOverlay` | 176 | MATCH |
| `ui/overlayman` | `func_001AAED0` | 608 | MATCH |
| `ui/overlayman` | `func_001AB130__16cBackdropOverlayi` | 448 | MATCH |
| `ui/overlayman` | `__15cResultsOverlayi` | 392 | MATCH |
| `ui/overlayman` | `func_001AB478__15cResultsOverlayf` | 128 | MATCH |
| `ui/overlayman` | `func_001AB4F8__15cResultsOverlay` | 80 | MATCH |
| `ui/overlayman` | `func_001AB548__15cResultsOverlay` | 808 | 85.7% |
| `ui/overlayman` | `func_001AB870` | 152 | MATCH |
| `ui/overlayman` | `func_001B7188__15cResultsOverlay` | 88 | MATCH |
| `ui/overlayman` | `func_001B7190__15cResultsOverlay` | 1640 | 72.9% |
| `ui/overlayman` | `__17cPauseMenuOverlayi` | 424 | MATCH |
| `ui/overlayman` | `func_001B7180__17cPauseMenuOverlayi` | 416 | MATCH |
| `ui/overlayman` | `func_001B7198__17cPauseMenuOverlay` | 536 | MATCH |
| `ui/overlayman` | `func_001B7190__17cPauseMenuOverlay` | 176 | MATCH |
| `ui/overlayman` | `func_001B7188__17cPauseMenuOverlay` | 608 | 97.0% |
| `ui/overlayman` | `func_001AC838__17cPauseMenuOverlayP10tPauseMenu` | 336 | 98.4% |
| `ui/overlayman` | `func_001AC988__17cPauseMenuOverlayi` | 400 | MATCH |
| `ui/overlayman` | `func_001ACB18__17cPauseMenuOverlay` | 312 | 92.9% |
| `ui/overlayman` | `func_001ACC50__17cPauseMenuOverlay` | 440 | 96.2% |
| `ui/overlayman` | `func_001ACE08__17cPauseMenuOverlay` | 104 | MATCH |
| `ui/overlayman` | `func_001ACE70__17cPauseMenuOverlay` | 464 | 89.4% |
| `ui/overlayman` | `func_001AD040__17cPauseMenuOverlay` | 944 | 70.1% |
| `ui/overlayman` | `func_001AD3F0__17cPauseMenuOverlay` | 992 | 65.3% |
| `ui/overlayman` | `func_001AD7D0__17cPauseMenuOverlay` | 632 | 84.3% |
| `ui/overlayman` | `func_001ADA48__17cPauseMenuOverlay` | 1112 | 95.7% |
| `ui/overlayman` | `func_001B7180__17cCountdownOverlayi` | 96 | MATCH |
| `ui/overlayman` | `func_001B7188__17cCountdownOverlay` | 240 | MATCH |
| `ui/overlayman` | `func_001B7198__17cCountdownOverlay` | 312 | 89.9% |
| `ui/overlayman` | `func_001B7188__20cPopAsyncLoadOverlay` | 16 | MATCH |
| `ui/overlayman` | `func_001B7198__20cPopAsyncLoadOverlay` | 256 | MATCH |
| `ui/overlayman` | `func_001B7190__20cPopAsyncLoadOverlay` | 72 | MATCH |
| `ui/overlayman` | `func_001AE280__17cPopFinishOverlayPC8tPopLinei` | 184 | 91.3% |
| `ui/overlayman` | `func_001AE338__17cPopFinishOverlayPC8tPopLinei` | 144 | MATCH |
| `ui/overlayman` | `func_001B7180__17cPopFinishOverlayi` | 96 | 76.6% |
| `ui/overlayman` | `func_001B7188__17cPopFinishOverlay` | 840 | 84.9% |
| `ui/overlayman` | `func_001B7198__17cPopFinishOverlay` | 424 | MATCH |
| `ui/overlayman` | `func_001B7190__17cPopFinishOverlay` | 240 | MATCH |
| `ui/overlayman` | `func_001B7198__17cBlackFadeOverlay` | 288 | 88.7% |
| `ui/overlayman` | `__19cRaceResultsOverlayi` | 472 | MATCH |
| `ui/overlayman` | `func_001B7180__19cRaceResultsOverlayi` | 488 | MATCH |
| `ui/overlayman` | `func_001AEEE8__19cRaceResultsOverlay` | 1800 | 53.8% |
| `ui/overlayman` | `func_001AF5F0__19cRaceResultsOverlay` | 760 | 63.4% |
| `ui/overlayman` | `func_001AF8E8` | 840 | 63.9% |
| `ui/overlayman` | `func_001AFC30__19cRaceResultsOverlay` | 1640 | 61.4% |
| `ui/overlayman` | `func_001B0298` | 1008 | 59.7% |
| `ui/overlayman` | `func_001B0688__19cRaceResultsOverlay` | 816 | 63.8% |
| `ui/overlayman` | `func_001B09B8__19cRaceResultsOverlay` | 240 | 82.7% |
| `ui/overlayman` | `func_001B0AA8__19cRaceResultsOverlay` | 352 | MATCH |
| `ui/overlayman` | `func_001B7198__19cRaceResultsOverlay` | 968 | 90.8% |
| `ui/overlayman` | `func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff` | 520 | 99.2% |
| `ui/overlayman` | `func_001B7190__19cRaceResultsOverlay` | 560 | 89.1% |
| `ui/overlayman` | `func_001B7188__19cRaceResultsOverlay` | 920 | 98.3% |
| `ui/overlayman` | `func_001B7180__20cViewHiScoresOverlayi` | 944 | 77.6% |
| `ui/overlayman` | `func_001B7198__20cViewHiScoresOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B7188__20cViewHiScoresOverlay` | 272 | MATCH |
| `ui/overlayman` | `__16cNextRaceOverlayi` | 432 | MATCH |
| `ui/overlayman` | `func_001B7180__16cNextRaceOverlayi` | 328 | 88.1% |
| `ui/overlayman` | `func_001B1F60__16cNextRaceOverlay` | 416 | MATCH |
| `ui/overlayman` | `func_001B2100__16cNextRaceOverlay` | 800 | 78.2% |
| `ui/overlayman` | `func_001B7198__16cNextRaceOverlay` | 424 | MATCH |
| `ui/overlayman` | `func_001B7190__16cNextRaceOverlay` | 640 | MATCH |
| `ui/overlayman` | `func_001B7188__16cNextRaceOverlay` | 64 | MATCH |
| `ui/overlayman` | `__16cUnlockedOverlayi` | 672 | MATCH |
| `ui/overlayman` | `func_001B7180__16cUnlockedOverlayi` | 1608 | 74.2% |
| `ui/overlayman` | `func_001B7198__16cUnlockedOverlay` | 264 | MATCH |
| `ui/overlayman` | `func_001B7190__16cUnlockedOverlay` | 1176 | 96.6% |
| `ui/overlayman` | `func_001B7188__16cUnlockedOverlay` | 200 | MATCH |
| `ui/overlayman` | `__21cHiScoreRecordOverlayi` | 504 | MATCH |
| `ui/overlayman` | `func_001B7180__21cHiScoreRecordOverlayi` | 552 | 77.4% |
| `ui/overlayman` | `func_001B7198__21cHiScoreRecordOverlay` | 616 | 96.7% |
| `ui/overlayman` | `func_001B7190__21cHiScoreRecordOverlay` | 776 | 91.1% |
| `ui/overlayman` | `func_001B7188__21cHiScoreRecordOverlay` | 1048 | 82.4% |
| `ui/overlayman` | `func_001B4580__21cHiScoreRecordOverlay` | 824 | 78.8% |
| `ui/overlayman` | `func_001B7198__14cLessonOverlay` | 24 | MATCH |
| `ui/overlayman` | `func_001B7198__24cLessonControllerOverlay` | 24 | MATCH |
| `ui/overlayman` | `__12cSaveOverlayi` | 232 | MATCH |
| `ui/overlayman` | `func_001B49D0__12cSaveOverlayRC5tARGBffff` | 168 | MATCH |
| `ui/overlayman` | `func_001B4A78` | 792 | 80.6% |
| `ui/overlayman` | `func_001B4D90__12cSaveOverlay` | 256 | MATCH |
| `ui/overlayman` | `func_001B4E90` | 2240 | 76.0% |
| `ui/overlayman` | `func_001B5750__12cSaveOverlayPCUsT1T1i` | 1160 | 86.3% |
| `ui/overlayman` | `func_001B5BD8__12cSaveOverlayPCUs` | 520 | 96.2% |
| `ui/overlayman` | `_GLOBAL_$I$_$_14cScreenOverlay` | 232 | MATCH |
| `ui/overlayman` | `func_001B5EC8__14cUnknown337FE8RC5tARGB` | 24 | MATCH |
| `ui/overlayman` | `func_001B5EE0` | 32 | MATCH |
| `ui/overlayman` | `func_001B5F00` | 16 | MATCH |
| `ui/overlayman` | `func_001B5F10` | 16 | MATCH |
| `ui/overlayman` | `func_001B5F20` | 16 | MATCH |
| `ui/overlayman` | `func_001B5F30` | 16 | MATCH |
| `ui/overlayman` | `func_001B5F40` | 16 | MATCH |
| `ui/overlayman` | `func_001B5F50` | 272 | 95.3% |
| `ui/overlayman` | `func_001B6060` | 88 | MATCH |
| `ui/overlayman` | `func_001B60B8` | 80 | MATCH |
| `ui/overlayman` | `_$_24cLessonControllerOverlay` | 24 | MATCH |
| `ui/overlayman` | `__24cLessonControllerOverlay` | 56 | MATCH |
| `ui/overlayman` | `_$_14cLessonOverlay` | 24 | MATCH |
| `ui/overlayman` | `__14cLessonOverlay` | 56 | MATCH |
| `ui/overlayman` | `_$_17cBlackFadeOverlay` | 24 | MATCH |
| `ui/overlayman` | `__17cBlackFadeOverlay` | 24 | MATCH |
| `ui/overlayman` | `func_001B7180__20cPopAsyncLoadOverlayi` | 8 | MATCH |
| `ui/overlayman` | `_$_20cPopAsyncLoadOverlay` | 24 | MATCH |
| `ui/overlayman` | `__20cPopAsyncLoadOverlay` | 24 | MATCH |
| `ui/overlayman` | `func_001B7170__17cPopFinishOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71C0__17cPopFinishOverlay` | 8 | MATCH |
| `ui/overlayman` | `_$_17cPopFinishOverlay` | 24 | MATCH |
| `ui/overlayman` | `__17cPopFinishOverlay` | 24 | MATCH |
| `ui/overlayman` | `_$_17cCountdownOverlay` | 24 | MATCH |
| `ui/overlayman` | `__17cCountdownOverlay` | 24 | MATCH |
| `ui/overlayman` | `func_001B6280__17cPauseMenuOverlay` | 8 | MATCH |
| `ui/overlayman` | `callbackWriteEnd__17cPauseMenuOverlay` | 8 | MATCH |
| `ui/overlayman` | `callbackWriteUpdate__17cPauseMenuOverlayi` | 8 | MATCH |
| `ui/overlayman` | `func_001B6298__17cPauseMenuOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71D0__17cPauseMenuOverlay` | 8 | MATCH |
| `ui/overlayman` | `_$_17cPauseMenuOverlay` | 456 | MATCH |
| `ui/overlayman` | `_$_16cUnlockedOverlay` | 424 | MATCH |
| `ui/overlayman` | `_$_16cNextRaceOverlay` | 424 | MATCH |
| `ui/overlayman` | `_$_21cHiScoreRecordOverlay` | 424 | MATCH |
| `ui/overlayman` | `_$_20cViewHiScoresOverlay` | 424 | MATCH |
| `ui/overlayman` | `__20cViewHiScoresOverlayi` | 264 | MATCH |
| `ui/overlayman` | `func_001B6C18__19cRaceResultsOverlay` | 8 | MATCH |
| `ui/overlayman` | `callbackWriteEnd__19cRaceResultsOverlay` | 8 | MATCH |
| `ui/overlayman` | `callbackWriteUpdate__19cRaceResultsOverlayi` | 8 | MATCH |
| `ui/overlayman` | `func_001B6C30__19cRaceResultsOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71C8__19cRaceResultsOverlay` | 8 | MATCH |
| `ui/overlayman` | `_$_19cRaceResultsOverlay` | 608 | MATCH |
| `ui/overlayman` | `func_001B6EA0__15cResultsOverlayii` | 24 | MATCH |
| `ui/overlayman` | `func_001B6EB8__15cResultsOverlayif` | 48 | MATCH |
| `ui/overlayman` | `func_001B6EE8__15cResultsOverlayif` | 24 | MATCH |
| `ui/overlayman` | `func_001B6F00__15cResultsOverlayif` | 48 | MATCH |
| `ui/overlayman` | `_$_15cResultsOverlay` | 248 | MATCH |
| `ui/overlayman` | `func_001B7028__12cSaveOverlay` | 32 | MATCH |
| `ui/overlayman` | `func_001B7048__12cSaveOverlay` | 16 | MATCH |
| `ui/overlayman` | `func_001B7058__12cSaveOverlayi` | 8 | MATCH |
| `ui/overlayman` | `_$_12cSaveOverlay` | 248 | MATCH |
| `ui/overlayman` | `_$_16cBackdropOverlay` | 24 | MATCH |
| `ui/overlayman` | `func_001B7170__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B7178__14cScreenOverlayi` | 8 | MATCH |
| `ui/overlayman` | `func_001B7180__14cScreenOverlayi` | 8 | MATCH |
| `ui/overlayman` | `func_001B7188__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B7190__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B7198__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71A0__14cScreenOverlay` | 16 | MATCH |
| `ui/overlayman` | `func_001B71B0__14cScreenOverlay` | 16 | MATCH |
| `ui/overlayman` | `func_001B71C0__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71C8__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71D0__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `func_001B71D8__14cScreenOverlay` | 8 | MATCH |
| `ui/overlayman` | `_$_14cScreenOverlay` | 40 | MATCH |
| `ui/overlayman` | `func_001B7208` | 16 | MATCH |
| `ui/overlayman` | `func_001B7218__FPv` | 104 | MATCH |
| `ui/overlayman` | `func_001B7280` | 64 | MATCH |
| `ui/hudoverlay` | `__11cHUDOverlay` | 10152 | 99.3% |
| `ui/hudoverlay` | `func_001B7180__11cHUDOverlayi` | 8 | MATCH |
| `ui/hudoverlay` | `func_001B7178__11cHUDOverlayi` | 8 | MATCH |
| `ui/hudoverlay` | `func_001B9A78__11cHUDOverlay` | 1176 | 99.2% |
| `ui/hudoverlay` | `func_001B9F10__11cHUDOverlayfi` | 88 | MATCH |
| `ui/hudoverlay` | `func_001B9F68__11cHUDOverlay` | 104 | MATCH |
| `ui/hudoverlay` | `func_001B7188__11cHUDOverlay` | 2008 | 99.6% |
| `ui/hudoverlay` | `func_001B7198__11cHUDOverlay` | 376 | MATCH |
| `ui/hudoverlay` | `func_001B7190__11cHUDOverlay` | 392 | MATCH |
| `ui/hudoverlay` | `func_001BAAA8__11cHUDOverlayiffff` | 5000 | 92.5% |
| `ui/hudoverlay` | `func_001BBE30__11cHUDOverlayiffff` | 4408 | 80.2% |
| `ui/hudoverlay` | `func_001BCF68__11cHUDOverlayi` | 136 | MATCH |
| `ui/hudoverlay` | `func_001BCFF0__11cHUDOverlayff` | 144 | MATCH |
| `ui/hudoverlay` | `_GLOBAL_$I$__11cHUDOverlay` | 232 | MATCH |
| `ui/hudoverlay` | `func_001BD168` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD178` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD188` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD198` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD1A8` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD1B0` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD1B8` | 40 | MATCH |
| `ui/hudoverlay` | `_$_11cHUDOverlay` | 24 | MATCH |
| `ui/hudoverlay` | `func_001BD1F8` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD200` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD210` | 16 | MATCH |
| `ui/hudoverlay` | `func_001BD220` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD228` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD230` | 8 | MATCH |
| `ui/hudoverlay` | `func_001BD238` | 8 | MATCH |
| `ui/hudoverlay` | `_$_14cUnknown1BD240` | 40 | MATCH |
| `ui/hudoverlay` | `func_001BD268` | 104 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2D0` | 8 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2D8` | 8 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2E0` | 8 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2E8` | 8 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2F0` | 8 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD2F8` | 32 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD318` | 16 | MATCH |
| `_Unknown/tu_001BD2D0` | `func_001BD328` | 1376 | stub |
| `render/lightman` | `func_001BD888__FP10tLightMatsPC8t4VectorT1T1T1T1T1T1` | 312 | MATCH |
| `render/lightman` | `func_001BD9C0__FP10tLightMats` | 152 | MATCH |
| `render/lightman` | `func_001BDA58__FP10tLightMatsPC8t4Matrix` | 272 | 54.0% |
| `render/unknown295e90` | `func_001BDB68__14cUnknown295E90RC8t4VectorfRC5tARGBi` | 1448 | stub |
| `render/unknown295e90` | `func_001BE110__14cUnknown295E90RC8t4VectorT1` | 688 | 86.6% |
| `render/unknown295e90` | `func_001BE3C0__14cUnknown295E90P5SHAPEi` | 376 | 69.9% |
| `render/unknown295e90` | `func_001BE538__14cUnknown295E90P5SHAPEPCci` | 224 | MATCH |
| `render/unknown295e90` | `func_001BE618__14cUnknown295E90P5SHAPET1PCci` | 112 | 51.2% |
| `render/unknown295e90` | `func_001BE688__14cUnknown295E90PviiiiPCcT1ii` | 48 | MATCH |
| `render/unknown295e90` | `func_001BE6B8__14cUnknown295E90iii` | 32 | MATCH |
| `render/unknown295e90` | `func_001BE6D8__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC15tInstanceRecordPC8t4MatrixiPC8t2Vector` | 1664 | stub |
| `render/unknown295e90` | `func_001BED58__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC8t4VectorP10tLightMatsPP8t4MatrixP8t4Vector` | 984 | 63.7% |
| `render/unknown295e90` | `__14cUnknown2913B0` | 280 | MATCH |
| `render/unknown295e90` | `_GLOBAL_$I$func_001BE110__14cUnknown295E90RC8t4VectorT1` | 72 | MATCH |
| `render/unknown295e90` | `func_001BF290__14cUnknown295E90ii` | 32 | MATCH |
| `render/unknown295e90` | `func_001BF2B0__14cUnknown295E90i` | 16 | MATCH |
| `render/unknown295e90` | `func_001BF2C0__14cUnknown295E90iPC9tBxVertexi` | 16 | MATCH |
| `render/unknown295e90` | `func_001BF2D0__FRC8t4Vectorf` | 48 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BF300` | 80 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BF350` | 1592 | stub |
| `_Unknown/tu_001BF300` | `func_001BF988` | 176 | 68.0% |
| `_Unknown/tu_001BF300` | `func_001BFA38` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BFA48` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `__14cUnknown2B6DB0i` | 144 | 95.0% |
| `_Unknown/tu_001BF300` | `_$_14cUnknown2B6DB0` | 80 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BFB38__14cUnknown2B6DB0` | 360 | MATCH |
| `_Unknown/tu_001BF300` | `__14cUnknownGame34i` | 312 | 94.4% |
| `_Unknown/tu_001BF300` | `_$_14cUnknownGame34` | 168 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BFE80__14cUnknownGame34` | 88 | 75.2% |
| `_Unknown/tu_001BF300` | `func_001BFED8__14cUnknownGame34P10tFenceMesh` | 64 | 66.9% |
| `_Unknown/tu_001BF300` | `__10tFenceMesh` | 56 | MATCH |
| `_Unknown/tu_001BF300` | `_$_10tFenceMesh` | 72 | MATCH |
| `_Unknown/tu_001BF300` | `func_001BFF98__10tFenceMeshP15tInstanceRecordP8t4VectorT2` | 1848 | stub |
| `_Unknown/tu_001BF300` | `func_001C06D0__10tFenceMesh` | 32 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C06F0__10tFenceMeshPC15tInstanceRecordPC8t4Matrix` | 88 | MATCH |
| `_Unknown/tu_001BF300` | `_GLOBAL_$I$func_001BF300` | 232 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0830__FP14cUnknown337FE8RC8t3Vector` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0840__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0850__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0860__14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0870__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0880__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0890__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C08A0__14cUnknown295E90fff` | 88 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C08F8__14cUnknown295E90ffff` | 80 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0948__14cUnknown295E90` | 16 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0958__14cUnknown295E90RC5tRect` | 40 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0980__14cUnknown295E90` | 8 | MATCH |
| `_Unknown/tu_001BF300` | `_$_14cUnknown2B6D60` | 24 | MATCH |
| `_Unknown/tu_001BF300` | `__14cUnknown2B6D60i` | 56 | MATCH |
| `_Unknown/tu_001BF300` | `_$_14cUnknown2B6E00` | 24 | MATCH |
| `_Unknown/tu_001BF300` | `__14cUnknown2B6E00i` | 56 | MATCH |
| `_Unknown/tu_001BF300` | `_$_14cUnknown2B6E50` | 24 | MATCH |
| `_Unknown/tu_001BF300` | `__14cUnknown2B6E50i` | 56 | MATCH |
| `_Unknown/tu_001BF300` | `_$_9cMdrModel` | 32 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0A98__FPv` | 104 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0B00__FPv` | 104 | MATCH |
| `_Unknown/tu_001BF300` | `func_001C0B68__FPffff` | 80 | MATCH |
| `_Unknown/tu_001C7E90` | `CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector` | 3568 | 70.1% |
| `_Unknown/tu_001C7E90` | `AddShadow__13cPlayerShadow` | 96 | MATCH |
| `_Unknown/tu_001C7E90` | `__13cPlayerShadow` | 56 | MATCH |
| `_Unknown/tu_001C7E90` | `LockShadowTexture__13cPlayerShadow` | 72 | MATCH |
| `_Unknown/tu_001C7E90` | `func_001C1A88__13cPlayerShadowRPUl` | 160 | MATCH |
| `_Unknown/tu_001C7E90` | `_GLOBAL_$I$CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector` | 88 | MATCH |
| `_Unknown/tu_001C7E90` | `func_001C1B80__FRC8t3Vectorf` | 48 | MATCH |
| `_Unknown/tu_001C7E90` | `func_001C1BB0__FRC8t3VectorT0` | 48 | MATCH |
| `visualfx/snowfall` | `__12cSnowFallMani` | 272 | MATCH |
| `visualfx/snowfall` | `func_001C1CF0__12cSnowFallMan` | 504 | MATCH |
| `visualfx/snowfall` | `func_001C1EE8__12cSnowFallManf` | 8 | MATCH |
| `visualfx/snowfall` | `func_001C1EF0__12cSnowFallManf` | 88 | MATCH |
| `visualfx/snowfall` | `func_001C1F48__12cSnowFallManf` | 144 | MATCH |
| `visualfx/snowfall` | `func_001C1FD8__12cSnowFallManff` | 72 | MATCH |
| `visualfx/snowfall` | `func_001C2020__12cSnowFallManRC8t4Vector` | 16 | MATCH |
| `visualfx/snowfall` | `func_001C2030__12cSnowFallMan` | 160 | MATCH |
| `visualfx/snowfall` | `update__12cSnowFallMan` | 80 | MATCH |
| `visualfx/snowfall` | `func_001C2120__12cSnowFallManRC8t4VectorP12tSnowBoxData` | 104 | MATCH |
| `visualfx/snowfall` | `func_001C2188__12cSnowFallManRC8t4Vectoriiiii` | 904 | MATCH |
| `visualfx/snowfall` | `func_001C2510__12cSnowFallMan` | 640 | MATCH |
| `visualfx/snowfall` | `_GLOBAL_$I$__12cSnowFallMani` | 88 | MATCH |
| `visualfx/snowfall` | `func_001C27E8__14cUnknown295E90ii` | 32 | MATCH |
| `visualfx/snowfall` | `func_001C2808__14cUnknown295E90iif` | 16 | MATCH |
| `visualfx/snowfall` | `func_001C2818__14cUnknown295E90i` | 16 | MATCH |
| `visualfx/snowfall` | `func_001C2828__14cUnknown295E90i` | 16 | MATCH |
| `visualfx/snowfall` | `func_001C2838__14cUnknown295E90RC12tSnowBoxData` | 16 | MATCH |
| `visualfx/snowfall` | `_$_12cSnowFallMan` | 8 | MATCH |
| `render/ps2graphicsman` | `func_001C2850__14cUnknown2913B0` | 1688 | 81.0% |
| `render/ps2graphicsman` | `func_001C2EE8__14cUnknown2913B0` | 176 | MATCH |
| `render/ps2graphicsman` | `func_001C2F98__Fiiii` | 176 | 65.0% |
| `render/ps2graphicsman` | `func_001C3048__14cUnknown2913B0` | 280 | 85.9% |
| `render/ps2graphicsman` | `func_001C3160` | 152 | MATCH |
| `render/ps2graphicsman` | `func_001C31F8__14cUnknown2913B0PCl` | 984 | MATCH |
| `render/ps2graphicsman` | `IsZFormatCompatible__14cUnknown2913B0ii` | 96 | MATCH |
| `render/ps2graphicsman` | `func_001C3630__14cUnknown2913B0iiiiiii` | 736 | MATCH |
| `render/ps2graphicsman` | `GSInterruptHandler__FiPvT1` | 56 | MATCH |
| `render/ps2graphicsman` | `func_001C3948__14cUnknown2913B0` | 72 | MATCH |
| `render/ps2graphicsman` | `DMAInterruptHandler__FiPvT1` | 56 | MATCH |
| `render/ps2graphicsman` | `func_001C39C8__14cUnknown2913B0` | 64 | MATCH |
| `render/ps2graphicsman` | `func_001C3A08__14cUnknown2913B0` | 80 | MATCH |
| `render/ps2graphicsman` | `func_001C3A58__14cUnknown2913B0` | 16 | MATCH |
| `render/ps2graphicsman` | `func_001C3A68__FPv` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001C3A88__14cUnknown2913B0` | 360 | 95.2% |
| `render/ps2graphicsman` | `func_001C3BF0__14cUnknown2913B0ii` | 2344 | 74.2% |
| `render/ps2graphicsman` | `func_001C4518__14cUnknown2913B0iiiiii` | 208 | MATCH |
| `render/ps2graphicsman` | `func_001C45E8__14cUnknown2913B0iiiiiiii` | 312 | 47.4% |
| `render/ps2graphicsman` | `func_001C4720__14cUnknown2913B0iiiiiiii` | 760 | 94.6% |
| `render/ps2graphicsman` | `func_001C4A18__14cUnknown2913B0iiiii` | 152 | MATCH |
| `render/ps2graphicsman` | `func_001C4AB0__14cUnknown2913B0iiiiiiii` | 496 | 99.8% |
| `render/ps2graphicsman` | `func_001C4CA0__14cUnknown2913B0` | 232 | 96.8% |
| `render/ps2graphicsman` | `func_001C4D88__14cUnknown2913B0i` | 80 | MATCH |
| `render/ps2graphicsman` | `func_001C4DD8__14cUnknown2913B0iRC5tARGB` | 128 | MATCH |
| `render/ps2graphicsman` | `func_001C4E58__14cUnknown2913B0PviiiiPCcT1ii` | 48 | MATCH |
| `render/ps2graphicsman` | `func_001C4E88__14cUnknown2913B0iii` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001C4EA8__14cUnknown2913B0i` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001C4EC8__14cUnknown2913B0i` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001C4EE8__14cUnknown2913B0i` | 8 | MATCH |
| `render/ps2graphicsman` | `func_001C4EF0__14cUnknown2913B0` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001C4F10__14cUnknown2913B0` | 24 | MATCH |
| `render/ps2graphicsman` | `func_001C4F28__14cUnknown2913B0` | 288 | 71.9% |
| `render/ps2graphicsman` | `func_001C5048__14cUnknown2913B0ii` | 112 | MATCH |
| `render/ps2graphicsman` | `func_001C50B8__14cUnknown2913B0` | 144 | MATCH |
| `render/ps2graphicsman` | `func_001C5148__14cUnknown2913B0ii` | 80 | MATCH |
| `render/ps2graphicsman` | `func_001C5198__14cUnknown2913B0ii` | 80 | MATCH |
| `render/ps2graphicsman` | `func_001C51E8__14cUnknown2913B0ii` | 80 | MATCH |
| `render/ps2graphicsman` | `func_001C5238__14cUnknown2913B0iifi` | 176 | MATCH |
| `render/ps2graphicsman` | `func_001C52E8__14cUnknown2913B0i` | 40 | MATCH |
| `render/ps2graphicsman` | `func_001C5310__14cUnknown2913B0ii` | 64 | MATCH |
| `render/ps2graphicsman` | `func_001C5350__14cUnknown2913B0` | 8 | MATCH |
| `render/ps2graphicsman` | `func_001C5358__14cUnknown2913B0fffffff` | 1288 | MATCH |
| `render/ps2graphicsman` | `func_001C5860__14cUnknown2913B0ffff` | 184 | 92.0% |
| `render/ps2graphicsman` | `func_001C5918__14cUnknown2913B0` | 168 | MATCH |
| `render/ps2graphicsman` | `func_001C59C0__14cUnknown2913B0ffffffffff` | 328 | 97.5% |
| `render/ps2graphicsman` | `func_001C5B08__14cUnknown2913B0RC8t4VectorT1` | 96 | MATCH |
| `render/ps2graphicsman` | `func_001C5B68__14cUnknown2913B0RC8t4VectorT1RC11tDrawMatrix` | 88 | MATCH |
| `render/ps2graphicsman` | `func_001C5BC0__14cUnknown2913B0RC8t4VectorT1` | 96 | MATCH |
| `render/ps2graphicsman` | `func_001C5C20__14cUnknown2913B0RC8t4Vector` | 96 | MATCH |
| `render/ps2graphicsman` | `func_001C5C80__14cUnknown2913B0RC8t4Vector` | 72 | MATCH |
| `render/ps2graphicsman` | `func_001C5CC8__14cUnknown2913B0iPC8t4VectorPC13tVertexColour` | 616 | 95.9% |
| `render/ps2graphicsman` | `func_001C5F30__14cUnknown2913B0iPC8t4VectorPC13tVertexColourPC9tVertexUV` | 648 | 96.7% |
| `render/ps2graphicsman` | `func_001C61B8__14cUnknown2913B0iPC8t4Vector` | 624 | 96.7% |
| `render/ps2graphicsman` | `func_001C6428__14cUnknown2913B0iPC7tFloat3` | 656 | 96.0% |
| `render/ps2graphicsman` | `func_001C66B8__14cUnknown2913B0iPC7tFloat3iPC9tVertexUV` | 688 | 96.7% |
| `render/ps2graphicsman` | `func_001C6968__14cUnknown2913B0iPC8t4VectoriPC9tVertexUV` | 656 | 96.1% |
| `render/ps2graphicsman` | `func_001C6BF8__14cUnknown2913B0iPC9tBxVertex` | 616 | 78.1% |
| `render/ps2graphicsman` | `func_001C6E60__14cUnknown2913B0iPC9tBxVertex` | 944 | 90.9% |
| `render/ps2graphicsman` | `func_001C7210__14cUnknown2913B0P9tBxVertexP8t4VectorPi` | 5240 | MATCH |
| `render/ps2graphicsman` | `func_001C8688__14cUnknown2913B0iPC9tBxVertexi` | 3624 | 67.5% |
| `render/ps2graphicsman` | `func_001C94B0__14cUnknown2913B0iii` | 3656 | 92.8% |
| `render/ps2graphicsman` | `func_001CA2F8__14cUnknown2913B0iPCi` | 1032 | 68.5% |
| `render/ps2graphicsman` | `func_001CA700__14cUnknown2913B0iPCii` | 400 | 79.8% |
| `render/ps2graphicsman` | `func_001CA890__14cUnknown2913B0RC8t4VectorRC8t2VectorT2T2RC5tARGB` | 1256 | 71.9% |
| `render/ps2graphicsman` | `func_001CAD78__14cUnknown2913B0PCiPCf` | 1216 | 50.7% |
| `render/ps2graphicsman` | `func_001CB238__14cUnknown2913B0ii` | 416 | MATCH |
| `render/ps2graphicsman` | `func_001CB3D8__14cUnknown2913B0` | 272 | 77.7% |
| `render/ps2graphicsman` | `func_001CB4E8__14cUnknown2913B0` | 120 | MATCH |
| `render/ps2graphicsman` | `func_001CB560__14cUnknown2913B0i` | 144 | MATCH |
| `render/ps2graphicsman` | `func_001CB5F0__14cUnknown2913B0` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001CB610__14cUnknown2913B0` | 96 | MATCH |
| `render/ps2graphicsman` | `func_001CB670` | 48 | MATCH |
| `render/ps2graphicsman` | `func_001CB6A0__14cUnknown2913B0if` | 256 | 43.0% |
| `render/ps2graphicsman` | `func_001CB7A0` | 4760 | stub |
| `render/ps2graphicsman` | `func_001CCA38` | 4072 | stub |
| `render/ps2graphicsman` | `func_001CDA20__14cUnknown2913B0` | 904 | 76.8% |
| `render/ps2graphicsman` | `func_001CDDA8` | 2792 | stub |
| `render/ps2graphicsman` | `func_001CE890` | 2320 | stub |
| `render/ps2graphicsman` | `_$_12cLineBuilder` | 360 | MATCH |
| `render/ps2graphicsman` | `func_001CF308__14cUnknown295E90ii` | 32 | MATCH |
| `render/ps2graphicsman` | `func_001CF328__FP14cUnknown2913B0i` | 8 | MATCH |
| `render/ps2graphicsman` | `func_001CF330__FRC8t4Vectorf` | 48 | MATCH |
| `render/ps2graphicsman` | `func_001CF360__FRC8t3Vectorf` | 48 | MATCH |
| `render/ps2graphicsman` | `func_001CF390__FRC8t3VectorT0` | 48 | MATCH |
| `render/ps2graphicsman` | `func_001CF3C0__FPv` | 104 | MATCH |
| `render/ps2graphicsman` | `func_001CF428__FPv` | 104 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF490__8cPS2IntC` | 72 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF4D8__8cPS2IntC` | 48 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF508__8cPS2IntC` | 56 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF540__8cPS2IntC` | 56 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF578__8cPS2IntC` | 48 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF5A8__8cPS2IntC` | 8 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF5B0__FPUl` | 400 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF740__FPCUl` | 272 | MATCH |
| `_Unknown/tu_001CF490` | `func_001CF850__Fi` | 104 | MATCH |
| `render/bxps2tex` | `Init__10cPS2TexMan` | 208 | MATCH |
| `render/bxps2tex` | `func_001CF988__10cPS2TexMan` | 552 | MATCH |
| `render/bxps2tex` | `Purge__10cPS2TexMan` | 128 | MATCH |
| `render/bxps2tex` | `AddTexture__10cPS2TexManPCcUiUiUiiT1T1i14eGMTexLockType` | 2584 | MATCH |
| `render/bxps2tex` | `AddLockedFrameTexture__10cPS2TexManiii` | 792 | 91.8% |
| `render/bxps2tex` | `AddFrameTargetPacket__10cPS2TexManiRPUl` | 288 | 39.2% |
| `render/bxps2tex` | `AddClearPacket__10cPS2TexManiRC5tARGBRPUl` | 416 | 59.5% |
| `render/bxps2tex` | `SetNewTextureData__10cPS2TexManPCcT1i` | 472 | 95.7% |
| `render/bxps2tex` | `func_001D0DF8__10cPS2TexManiiii` | 5080 | 95.3% |
| `render/bxps2tex` | `func_001D21D0__10cPS2TexMan` | 64 | MATCH |
| `render/bxps2tex` | `func_001D2210__10cPS2TexMani` | 304 | MATCH |
| `render/bxps2tex` | `func_001D2340__10cPS2TexMan` | 232 | MATCH |
| `render/bxps2tex` | `func_001D2428__10cPS2TexManii` | 288 | MATCH |
| `render/bxps2tex` | `func_001D2548__10cPS2TexMani` | 176 | MATCH |
| `render/bxps2tex` | `func_001D25F8__10cPS2TexManiiRPUl` | 920 | 98.1% |
| `render/bxps2tex` | `func_001D2990__10cPS2TexManii` | 504 | 76.3% |
| `render/bxps2tex` | `func_001D2B88__10cPS2TexManiRPUli` | 512 | 64.1% |
| `render/bxps2tex` | `func_001D2D88__10cPS2TexManiRPUli` | 288 | MATCH |
| `render/bxps2tex` | `func_001D2EA8__16cPS2DrawStateMan` | 168 | MATCH |
| `render/bxps2tex` | `func_001D2F50__16cPS2DrawStateMan` | 72 | MATCH |
| `render/bxps2tex` | `func_001D2F98__16cPS2DrawStateMan` | 128 | MATCH |
| `render/bxps2tex` | `func_001D3018__16cPS2DrawStateManP12tRenderState` | 88 | MATCH |
| `render/bxps2tex` | `func_001D3070__16cPS2DrawStateMan` | 48 | MATCH |
| `render/bxps2tex` | `func_001D30A0__16cPS2DrawStateMan` | 152 | MATCH |
| `render/bxps2tex` | `func_001D3138__16cPS2DrawStateMan` | 384 | MATCH |
| `render/bxps2tex` | `func_001D32B8__16cPS2DrawStateMani` | 608 | 99.6% |
| `render/bxps2tex` | `func_001D3518__16cPS2DrawStateManii` | 24 | MATCH |
| `render/bxps2tex` | `func_001D3530__16cPS2DrawStateManRC15tDeferViewState` | 536 | MATCH |
| `render/bxps2tex` | `func_001D3748__16cPS2DrawStateManPC11tWindowRect` | 104 | MATCH |
| `render/bxps2tex` | `func_001D37B0__16cPS2DrawStateManii` | 120 | MATCH |
| `render/bxps2tex` | `func_001D3828__16cPS2DrawStateManRC12tRenderState` | 448 | MATCH |
| `render/bxps2tex` | `func_001D39E8__16cPS2DrawStateManPUlT1i` | 184 | MATCH |
| `render/bxps2tex` | `func_001D3AA0__16cPS2DrawStateManRPUl` | 520 | 74.4% |
| `render/bxps2tex` | `func_001D3CA8__16cPS2DrawStateManRPUl` | 304 | MATCH |
| `render/bxps2tex` | `func_001D3DD8__16cPS2DrawStateManP14tDrawStateNodeiiRPUl` | 1512 | 93.8% |
| `render/bxps2tex` | `func_001D43C0__16cPS2DrawStateManiRPUl` | 272 | MATCH |
| `render/bxps2tex` | `func_001D44D0__16cPS2DrawStateManiiRPUl` | 632 | 0.0% |
| `render/bxps2tex` | `func_001D4748__16cPS2DrawStateManiiRPUl` | 184 | MATCH |
| `render/bxps2tex` | `func_001D4800__16cPS2DrawStateManiiRPUl` | 200 | MATCH |
| `render/bxps2tex` | `func_001D48C8__16cPS2DrawStateManiiifRPUl` | 288 | MATCH |
| `render/bxps2tex` | `func_001D49E8__16cPS2DrawStateManiiiRPUl` | 4272 | 98.1% |
| `render/bxps2tex` | `func_001D5A98__FPC12tRenderStateT0` | 304 | MATCH |
| `render/bxps2tex` | `func_001D5BC8__FP13tTexStateNodeii` | 32 | MATCH |
| `render/bxps2tex` | `func_001D5BE8__16cPS2DrawStateMan` | 328 | 91.4% |
| `render/bxps2tex` | `func_001D5D30__FPv` | 104 | MATCH |
| `render/ps2bezierman` | `func_001D5D98` | 1704 | stub |
| `render/ps2bezierman` | `__13cPS2BezierMan` | 112 | MATCH |
| `render/ps2bezierman` | `_$_13cPS2BezierMan` | 88 | MATCH |
| `render/ps2bezierman` | `func_001D6508__13cPS2BezierMan` | 8 | MATCH |
| `render/ps2bezierman` | `func_001D6510__13cPS2BezierMan` | 56 | MATCH |
| `render/ps2bezierman` | `func_001D6548__13cPS2BezierMani` | 728 | MATCH |
| `render/ps2bezierman` | `func_001D6820__13cPS2BezierManRPf` | 248 | MATCH |
| `render/ps2bezierman` | `func_001D6918__13cPS2BezierMan` | 96 | MATCH |
| `render/ps2bezierman` | `func_001D6978__13cPS2BezierMan` | 32 | MATCH |
| `render/ps2bezierman` | `ClearPatches__13cPS2BezierMan` | 48 | MATCH |
| `render/ps2bezierman` | `func_001D69C8__13cPS2BezierManPC8t4VectorPC11tDrawMatrixT2if` | 232 | MATCH |
| `render/ps2bezierman` | `DrawPatches__13cPS2BezierMan` | 1408 | 98.0% |
| `render/ps2bezierman` | `func_001D7030__13cPS2BezierMan` | 2472 | 76.0% |
| `render/ps2bezierman` | `_GLOBAL_$I$__13cPS2BezierMan` | 512 | MATCH |
| `render/ps2bezierman` | `func_001D7BD8__14cUnknown295E90iif` | 16 | MATCH |
| `render/ps2bezierman` | `func_001D7BE8__FRC8t4Vectorf` | 48 | MATCH |
| `render/ps2bezierman` | `func_001D7C18__FPv` | 104 | MATCH |
| `render/ps2bezierman` | `func_001D7C80__FPv` | 104 | MATCH |
| `_Unknown/tu_001D7CE8` | `__14cUnknown1D7CE8` | 184 | MATCH |
| `object/keyframeanim` | `__14cUnknown1D7DF0PC11tAnimRecordf` | 80 | MATCH |
| `object/keyframeanim` | `init__14cUnknown1D7DF0` | 16 | MATCH |
| `object/keyframeanim` | `func_001D7E00__14cUnknown1D7DF0PC11tAnimRecordf` | 1712 | 64.6% |
| `object/keyframeanim` | `func_001D84B0__14cUnknown1D7DF0PC12tFrameMatrix` | 232 | 89.6% |
| `object/keyframeanim` | `func_001D8598__14cUnknown1D7DF0RiPC17tAnimFrameChannelf` | 208 | MATCH |
| `object/keyframeanim` | `func_001D8668__14cUnknown1D7DF0P14cBxReplayFrame` | 40 | MATCH |
| `object/keyframeanim` | `func_001D8690__14cUnknown1D7DF0P14cBxReplayFrame` | 56 | MATCH |
| `main/memcard` | `__17cMCOverlayManager` | 184 | MATCH |
| `main/memcard` | `_$_17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001D87A8__17cMCOverlayManageri` | 64 | MATCH |
| `main/memcard` | `func_001D87E8__17cMCOverlayManageri` | 200 | 96.9% |
| `main/memcard` | `func_001D88B0__17cMCOverlayManager` | 88 | MATCH |
| `main/memcard` | `func_001D8908__17cMCOverlayManager` | 88 | MATCH |
| `main/memcard` | `func_001D8960__17cMCOverlayManager` | 136 | MATCH |
| `main/memcard` | `func_001D89E8__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001D8A50__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001D8AB8__17cMCOverlayManager` | 112 | MATCH |
| `main/memcard` | `func_001D8B28__17cMCOverlayManager` | 224 | MATCH |
| `main/memcard` | `func_001D8C08__17cMCOverlayManager` | 136 | MATCH |
| `main/memcard` | `func_001D8C90__17cMCOverlayManager` | 144 | MATCH |
| `main/memcard` | `func_001D8D20__17cMCOverlayManager` | 144 | MATCH |
| `main/memcard` | `func_001D8DB0__17cMCOverlayManager` | 144 | MATCH |
| `main/memcard` | `func_001D8E40__17cMCOverlayManager` | 88 | MATCH |
| `main/memcard` | `func_001D8E98__17cMCOverlayManager` | 144 | MATCH |
| `main/memcard` | `func_001D8F28__17cMCOverlayManager` | 112 | MATCH |
| `main/memcard` | `func_001D8F98__17cMCOverlayManager` | 224 | MATCH |
| `main/memcard` | `func_001D9078__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001D90E0__17cMCOverlayManager` | 224 | MATCH |
| `main/memcard` | `func_001D91C0__17cMCOverlayManager` | 112 | MATCH |
| `main/memcard` | `func_001D9230__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001D9298__17cMCOverlayManager` | 224 | MATCH |
| `main/memcard` | `func_001D9378__17cMCOverlayManager` | 112 | MATCH |
| `main/memcard` | `func_001D93E8__17cMCOverlayManager` | 160 | MATCH |
| `main/memcard` | `func_001D9488__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001D9538__17cMCOverlayManageri` | 16 | MATCH |
| `main/memcard` | `func_001D9548__17cMCOverlayManageriPUs` | 296 | 95.6% |
| `main/memcard` | `func_001D9670__17cMCOverlayManageri` | 464 | MATCH |
| `main/memcard` | `func_001D9840__17cMCOverlayManager` | 120 | MATCH |
| `main/memcard` | `func_001D98B8__17cMCOverlayManager` | 56 | MATCH |
| `main/memcard` | `func_001D98F0__17cMCOverlayManager` | 1160 | 90.7% |
| `main/memcard` | `func_001D9D78__17cMCOverlayManager` | 80 | MATCH |
| `main/memcard` | `func_001D9DC8__17cMCOverlayManager` | 936 | MATCH |
| `main/memcard` | `func_001DA170__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DA198__17cMCOverlayManager` | 288 | MATCH |
| `main/memcard` | `func_001DA2B8__17cMCOverlayManager` | 200 | MATCH |
| `main/memcard` | `func_001DA380__17cMCOverlayManageri` | 536 | MATCH |
| `main/memcard` | `func_001DA598__17cMCOverlayManager` | 488 | MATCH |
| `main/memcard` | `func_001DA780__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DA7A8__17cMCOverlayManager` | 416 | MATCH |
| `main/memcard` | `func_001DA948__17cMCOverlayManager` | 256 | MATCH |
| `main/memcard` | `func_001DAA48__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001DAAB0__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DAB60__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DAC10__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DACC0__17cMCOverlayManager` | 200 | MATCH |
| `main/memcard` | `func_001DAD88__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DAE38__17cMCOverlayManager` | 168 | MATCH |
| `main/memcard` | `func_001DAEE0__17cMCOverlayManager` | 312 | MATCH |
| `main/memcard` | `func_001DB018__17cMCOverlayManager` | 1208 | MATCH |
| `main/memcard` | `func_001DB4D0__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001DB538__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DB5E8__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DB610__17cMCOverlayManager` | 160 | MATCH |
| `main/memcard` | `func_001DB6B0__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DB760__17cMCOverlayManager` | 352 | MATCH |
| `main/memcard` | `func_001DB8C0__17cMCOverlayManager` | 896 | MATCH |
| `main/memcard` | `func_001DBC40__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001DBCA8__17cMCOverlayManager` | 296 | 97.3% |
| `main/memcard` | `func_001DBDD0__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DBDF8__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `func_001DBE60__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DBF10__17cMCOverlayManager` | 176 | MATCH |
| `main/memcard` | `func_001DBFC0__17cMCOverlayManager` | 232 | MATCH |
| `main/memcard` | `func_001DC0A8__17cMCOverlayManagerPci` | 32 | MATCH |
| `main/memcard` | `func_001DC0C8__17cMCOverlayManager` | 72 | MATCH |
| `main/memcard` | `func_001DC110__17cMCOverlayManagerPci` | 32 | MATCH |
| `main/memcard` | `func_001DC130__17cMCOverlayManager` | 72 | MATCH |
| `main/memcard` | `func_001DC178__17cMCOverlayManager` | 104 | MATCH |
| `main/memcard` | `_GLOBAL_$I$__17cMCOverlayManager` | 232 | MATCH |
| `main/memcard` | `func_001DC2C8__17cMCOverlayManager` | 32 | MATCH |
| `main/memcard` | `func_001DC2E8__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DC310__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC318__17cMCOverlayManageri` | 32 | MATCH |
| `main/memcard` | `func_001DC338__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC340__17cMCOverlayManageri` | 56 | MATCH |
| `main/memcard` | `func_001DC378__17cMCOverlayManageri` | 32 | MATCH |
| `main/memcard` | `func_001DC398__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC3A0__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC3A8__17cMCOverlayManager` | 16 | MATCH |
| `main/memcard` | `func_001DC3B8__17cMCOverlayManager` | 16 | MATCH |
| `main/memcard` | `func_001DC3C8__17cMCOverlayManager` | 16 | MATCH |
| `main/memcard` | `func_001DC3D8__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC3E0__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC3E8__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC3F0__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DC418__17cMCOverlayManager` | 40 | MATCH |
| `main/memcard` | `func_001DC440__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC448__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC450__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC458__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC460__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC468__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC470__17cMCOverlayManagerPCUs` | 8 | MATCH |
| `main/memcard` | `func_001DC478__17cMCOverlayManagerPCUsT1T1i` | 8 | MATCH |
| `main/memcard` | `func_001DC480__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC488__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC490__17cMCOverlayManageri` | 8 | MATCH |
| `main/memcard` | `func_001DC498__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC4A0__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC4A8__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC4B0__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC4B8__17cMCOverlayManageri` | 8 | MATCH |
| `main/memcard` | `func_001DC4C0__17cMCOverlayManager` | 8 | MATCH |
| `main/memcard` | `func_001DC4C8__FPv` | 104 | MATCH |
| `_Unknown/tu_001DC530` | `init__16tParticleEmitteriiffRC8t4Vectorf` | 216 | MATCH |
| `_Unknown/tu_001DC530` | `randomize__16tParticleEmitter` | 360 | MATCH |
| `_Unknown/tu_001DC530` | `setSize__16tParticleEmitterff` | 24 | MATCH |
| `_Unknown/tu_001DC530` | `setLife__16tParticleEmitterff` | 32 | MATCH |
| `_Unknown/tu_001DC530` | `setEternal__16tParticleEmitter` | 16 | MATCH |
| `_Unknown/tu_001DC530` | `setPoint__16tParticleEmitterRC8t4Vector` | 72 | MATCH |
| `_Unknown/tu_001DC530` | `setLine__16tParticleEmitterRC8t4VectorT1` | 144 | MATCH |
| `_Unknown/tu_001DC530` | `setPlane__16tParticleEmitterRC8t4VectorT1T1` | 184 | MATCH |
| `_Unknown/tu_001DC530` | `setMotion__16tParticleEmitterRC8t4Vectorf` | 96 | MATCH |
| `_Unknown/tu_001DC530` | `stopMotion__16tParticleEmitter` | 40 | MATCH |
| `_Unknown/tu_001DC530` | `setVelocity__16tParticleEmitterRC8t4Vectorf` | 560 | MATCH |
| `_Unknown/tu_001DC530` | `setVelocity__16tParticleEmitterRC8t4VectorT1T1T1` | 360 | MATCH |
| `_Unknown/tu_001DC530` | `setColour__16tParticleEmitterRC8t4VectorT1T1T1f` | 200 | MATCH |
| `_Unknown/tu_001DC530` | `setTime__16tParticleEmitterf` | 16 | MATCH |
| `_Unknown/tu_001DC530` | `step__16tParticleEmitterf` | 24 | MATCH |
| `_Unknown/tu_001DC530` | `nextRand__16tParticleEmitterRf` | 40 | MATCH |
| `_Unknown/tu_001DC530` | `stepContinous__16tParticleEmitterf` | 208 | MATCH |
| `_Unknown/tu_001DC530` | `calcBoundBox__16tParticleEmitterR9tBoundBox` | 11232 | 99.9% |
| `_Unknown/tu_001DC530` | `__11tNodeEffect` | 8 | MATCH |
| `_Unknown/tu_001DC530` | `func_001DFB38__11tNodeEffectRC8t4MatrixPC13tParticleData` | 1648 | MATCH |
| `_Unknown/tu_001DC530` | `func_001E01A8__11tNodeEffectf` | 56 | MATCH |
| `_Unknown/tu_001DC530` | `_$_11tNodeEffect` | 32 | MATCH |
| `_Unknown/tu_001DC530` | `func_001E0200__11tNodeEffect` | 152 | MATCH |
| `_Unknown/tu_001DC530` | `func_001E0298__11tNodeEffect` | 344 | MATCH |
| `_Unknown/tu_001DC530` | `writeToReplayFrame__11tNodeEffectP14cBxReplayFrame` | 56 | MATCH |
| `_Unknown/tu_001DC530` | `readFromReplayFrame__11tNodeEffectP14cBxReplayFrame` | 64 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E0468__14cUnknown2913B0RC16tParticleEmitter` | 304 | 89.9% |
| `_Unknown/tu_001E0468` | `func_001E0598__14cUnknown2913B0RC12tSnowBoxData` | 304 | 89.9% |
| `_Unknown/tu_001E0468` | `func_001E06C8__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E06E8__FP14cUnknown295E90ii` | 16 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E06F8__FP14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E0708__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E0718__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E0728__FP14cUnknown295E90RC16tParticleEmitter` | 16 | MATCH |
| `_Unknown/tu_001E0468` | `func_001E0738__FPv` | 104 | MATCH |
| `render/particleman` | `__12cParticleMani` | 304 | MATCH |
| `render/particleman` | `_$_12cParticleMan` | 152 | MATCH |
| `render/particleman` | `func_001E0968__12cParticleMan` | 72 | MATCH |
| `render/particleman` | `func_001E09B0__12cParticleManP16tDynamicParticle` | 80 | MATCH |
| `render/particleman` | `func_001E0A00__12cParticleManPC17tParticleSettings` | 168 | MATCH |
| `render/particleman` | `func_001E0AA8__12cParticleMani` | 64 | 58.8% |
| `render/particleman` | `func_001E0AE8__12cParticleMani` | 208 | 87.2% |
| `render/particleman` | `func_001E0BB8__12cParticleManiRC8t4VectorT2` | 1296 | 95.2% |
| `render/particleman` | `func_001E10C8__12cParticleMani` | 432 | 96.6% |
| `render/particleman` | `update__12cParticleMan` | 8 | MATCH |
| `render/particleman` | `func_00186DC8__12cParticleMan` | 272 | MATCH |
| `render/particleman` | `_GLOBAL_$I$__12cParticleMani` | 88 | MATCH |
| `render/particleman` | `func_001E13E8__FP14cUnknown295E90ii` | 32 | MATCH |
| `render/particleman` | `func_001E1408__FP14cUnknown295E90ii` | 16 | MATCH |
| `render/particleman` | `func_001E1418__FP14cUnknown295E90iif` | 16 | MATCH |
| `render/particleman` | `func_001E1428__FP14cUnknown295E90i` | 16 | MATCH |
| `render/particleman` | `func_001E1438__FP14cUnknown295E90i` | 16 | MATCH |
| `render/particleman` | `func_001E1448__FP14cUnknown295E90RC8t4VectorRC8t2VectorT2T2RC5tARGB` | 16 | MATCH |
| `render/particleman` | `func_001E1458__FPv` | 104 | MATCH |
| `ui/replayoverlay` | `__21cReplayControlOverlay` | 232 | 98.1% |
| `ui/replayoverlay` | `_$_21cReplayControlOverlay` | 24 | MATCH |
| `ui/replayoverlay` | `func_001B7188__21cReplayControlOverlay` | 3680 | 99.9% |
| `ui/replayoverlay` | `func_001B7180__21cReplayControlOverlayi` | 336 | 95.7% |
| `ui/replayoverlay` | `func_001E2570__21cReplayControlOverlay` | 64 | MATCH |
| `ui/replayoverlay` | `func_001E25B0__21cReplayControlOverlay` | 176 | MATCH |
| `ui/replayoverlay` | `func_001B7178__21cReplayControlOverlayi` | 40 | MATCH |
| `ui/replayoverlay` | `func_001B7198__21cReplayControlOverlay` | 1744 | MATCH |
| `ui/replayoverlay` | `func_001E2D58__21cReplayControlOverlay` | 1544 | 92.4% |
| `ui/replayoverlay` | `func_001E3360__21cReplayControlOverlay` | 2304 | 93.5% |
| `ui/replayoverlay` | `func_001E3C60__21cReplayControlOverlayi` | 32 | MATCH |
| `ui/replayoverlay` | `func_001E3C80__21cReplayControlOverlay` | 1728 | 94.1% |
| `ui/replayoverlay` | `func_001E4340` | 440 | 98.7% |
| `ui/replayoverlay` | `func_001E44F8__21cReplayControlOverlay` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E4508__21cReplayControlOverlay` | 1552 | 96.7% |
| `ui/replayoverlay` | `func_001E4B18__21cReplayControlOverlay` | 1936 | 95.5% |
| `ui/replayoverlay` | `__14cReplayOverlayi` | 312 | MATCH |
| `ui/replayoverlay` | `func_001B7188__14cReplayOverlay` | 160 | MATCH |
| `ui/replayoverlay` | `func_001B7180__14cReplayOverlayi` | 264 | 96.2% |
| `ui/replayoverlay` | `func_001B7178__14cReplayOverlayi` | 128 | MATCH |
| `ui/replayoverlay` | `func_001E5608__14cReplayOverlayi` | 912 | 87.2% |
| `ui/replayoverlay` | `func_001E5998__14cReplayOverlayi` | 168 | MATCH |
| `ui/replayoverlay` | `func_001B7198__14cReplayOverlay` | 152 | MATCH |
| `ui/replayoverlay` | `func_001E5AD8__14cReplayOverlay` | 480 | MATCH |
| `ui/replayoverlay` | `func_001E5CB8__14cReplayOverlay` | 224 | MATCH |
| `ui/replayoverlay` | `func_001E5D98__14cReplayOverlay` | 152 | MATCH |
| `ui/replayoverlay` | `func_001DC4C0__14cReplayOverlay` | 104 | MATCH |
| `ui/replayoverlay` | `func_001DC4B8__14cReplayOverlayi` | 120 | MATCH |
| `ui/replayoverlay` | `func_001DC4A8__14cReplayOverlay` | 16 | MATCH |
| `ui/replayoverlay` | `func_001DC4B0__14cReplayOverlay` | 16 | MATCH |
| `ui/replayoverlay` | `_GLOBAL_$I$__21cReplayControlOverlay` | 232 | MATCH |
| `ui/replayoverlay` | `func_001E6018__14cUnknown337FE8RC14tUnknownColour` | 24 | MATCH |
| `ui/replayoverlay` | `func_001E6030__FP14cUnknown295E90ii` | 32 | MATCH |
| `ui/replayoverlay` | `func_001E6050__FP14cUnknown295E90i` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6060__FP14cUnknown295E90i` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6070__FP14cUnknown295E90i` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6080__FP14cUnknown295E90i` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6090` | 272 | 77.4% |
| `ui/replayoverlay` | `func_001E61A0__12tUnknownViewfff` | 88 | MATCH |
| `ui/replayoverlay` | `func_001E61F8__12tUnknownViewffff` | 80 | 45.5% |
| `ui/replayoverlay` | `func_001DC460__14cReplayOverlay` | 32 | 83.6% |
| `ui/replayoverlay` | `func_001DC440__14cReplayOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `func_001DC448__14cReplayOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `func_001DC450__14cReplayOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E6280__14cReplayOverlayi` | 8 | MATCH |
| `ui/replayoverlay` | `func_001B71D8__14cReplayOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `_$_14cReplayOverlay` | 456 | MATCH |
| `ui/replayoverlay` | `func_001E6458__21cReplayControlOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E6460__21cReplayControlOverlay` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E6468__21cReplayControlOverlay` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6478__21cReplayControlOverlay` | 16 | MATCH |
| `ui/replayoverlay` | `_$_14cUnknown1E6488` | 24 | MATCH |
| `ui/replayoverlay` | `func_001E64A0__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E64A8__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E64B0__14tUnknown1E64B0` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E64C0__14tUnknown1E64B0` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E64D0__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E64D8__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E64E0__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `func_001E64E8__14tUnknown1E64B0` | 8 | MATCH |
| `ui/replayoverlay` | `_$_14tUnknown1E64F0` | 40 | MATCH |
| `ui/replayoverlay` | `func_001E6518__14tUnknown1E64B0` | 32 | MATCH |
| `ui/replayoverlay` | `func_001E6538__FP5cGame` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6548__FP5cGame` | 16 | MATCH |
| `ui/replayoverlay` | `func_001E6558__FPv` | 104 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E65C0__14tUnknown1E65C0ffff` | 64 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6600__14tUnknown1E65C0` | 8 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6608__14tUnknown1E65C0` | 8 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6610__14tUnknown1E65C0` | 8 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6618__14tUnknown1E65C0` | 8 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6620` | 1240 | stub |
| `_Unknown/tu_001E65C0` | `func_001E6AF8__FP14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6B18__FP14cUnknown295E90ii` | 16 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6B28__FP14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6B38__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6B48__FP14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_001E65C0` | `func_001E6B58__FP14cUnknown295E90iPC9tBxVertex` | 16 | MATCH |
| `object/splinepathnode` | `__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData` | 856 | MATCH |
| `object/splinepathnode` | `__15cSplinePathNodeiP14cBxReplayFrame` | 528 | 95.5% |
| `object/splinepathnode` | `_$_15cSplinePathNode` | 96 | MATCH |
| `object/splinepathnode` | `update__15cSplinePathNode` | 416 | 94.2% |
| `object/splinepathnode` | `func_001E72D0__15cSplinePathNodeP8t4Vector` | 160 | MATCH |
| `object/splinepathnode` | `func_001E7370__15cSplinePathNodeiP8t4Vectorf` | 456 | 96.3% |
| `object/splinepathnode` | `func_001E7538__15cSplinePathNodeP8t4Vector` | 240 | 96.3% |
| `object/splinepathnode` | `func_00186DC8__15cSplinePathNode` | 1976 | stub |
| `object/splinepathnode` | `writeToReplayFrame__15cSplinePathNodeP14cBxReplayFrame` | 136 | MATCH |
| `object/splinepathnode` | `_GLOBAL_$I$__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData` | 88 | MATCH |
| `object/splinepathnode` | `func_001E7EC0__15cSplinePathNodeRC4tRGB` | 80 | MATCH |
| `object/splinepathnode` | `func_001E7F10__15cSplinePathNodef` | 24 | MATCH |
| `object/splinepathnode` | `_$_14cUnknown2514C0` | 32 | MATCH |
| `object/splinepathnode` | `func_001E7F48__FPv` | 104 | MATCH |
| `object/splinepathnode` | `func_001E7FB0__FPv` | 104 | MATCH |
| `_Unknown/tu_001E8018` | `func_001E8018` | 1032 | stub |
| `_Unknown/tu_001E8018` | `func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats` | 216 | 95.2% |
| `_Unknown/tu_001E8018` | `func_001E84F8` | 1040 | stub |
| `_Unknown/tu_001E8018` | `_GLOBAL_$I$func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats` | 88 | MATCH |
| `_Unknown/tu_001E8018` | `func_001E8960__FP14cUnknown295E90iif` | 16 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E8970__14tUnknown1E8970Pci` | 88 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E89C8__14tUnknown1E8970iP18tUnknown1E8970DataPvP19tUnknown1EE3E8TablePi` | 200 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E8A90__14tUnknown1E8970P18tUnknown1E9538Slot` | 1504 | 77.1% |
| `_Unknown/tu_001E8970` | `func_001E9070` | 840 | 81.0% |
| `_Unknown/tu_001E8970` | `func_001E93B8__10tPartFlags` | 32 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E93D8__10tPartFlags` | 24 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E93F0__10tPartFlags` | 56 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9428__10tPartFlags` | 32 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9448__10tPartFlags` | 48 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9478__14tUnknown1E9478` | 8 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9480__10tPartFlags` | 72 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E94C8__14tUnknown1E9478` | 8 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E94D0__14tUnknown1E8970` | 64 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9510__FP14tUnknown1E8970i` | 24 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9528__14tUnknown1E9478ii` | 16 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9538__14tUnknown1E8970i` | 192 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E95F8__14tUnknown1E8970i` | 288 | 95.7% |
| `_Unknown/tu_001E8970` | `func_001E9718` | 976 | 88.0% |
| `_Unknown/tu_001E8970` | `func_001E9AE8__14tUnknown1E8970i` | 368 | MATCH |
| `_Unknown/tu_001E8970` | `_GLOBAL_$I$func_001E8970__14tUnknown1E8970Pci` | 88 | MATCH |
| `_Unknown/tu_001E8970` | `_$_14tUnknown1E9CB0` | 40 | MATCH |
| `_Unknown/tu_001E8970` | `_$_14tUnknown1E9CD8` | 88 | MATCH |
| `_Unknown/tu_001E8970` | `func_001E9D30__FPv` | 104 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001E9D98` | 912 | 89.8% |
| `_Unknown/tu_001E9D98` | `func_001EA128` | 1096 | stub |
| `_Unknown/tu_001E9D98` | `func_001EA570` | 480 | 81.0% |
| `_Unknown/tu_001E9D98` | `func_001EA750__14tUnknown1EAC20` | 24 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EA768__14tUnknown1EA768` | 216 | 67.7% |
| `_Unknown/tu_001E9D98` | `func_001EA840` | 672 | 95.5% |
| `_Unknown/tu_001E9D98` | `func_001EAAE0__14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAAE8__14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAAF0__14tUnknown1EAAF0` | 104 | 99.9% |
| `_Unknown/tu_001E9D98` | `func_001EAB58__14tUnknown1EAB58P14cBxReplayFrame` | 40 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAB80__14tUnknown1EAB58P14cBxReplayFrame` | 56 | 91.4% |
| `_Unknown/tu_001E9D98` | `func_001EABB8__14tUnknown1EAC20P14tUnknown1EAC20` | 32 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EABD8__14tUnknown1EAC20P14tUnknown1EAC20` | 72 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAC20__14tUnknown1EAC20` | 24 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAC38__14tUnknown1EAC20i` | 64 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAC78__14tUnknown1EAC20` | 56 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EACB0__14tUnknown1EAC20P14tUnknown1EAC20` | 72 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EACF8__14tUnknown1EAC20` | 112 | 81.9% |
| `_Unknown/tu_001E9D98` | `func_001EAD68__14tUnknown1EAC20P14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAD70__14tUnknown1EAC20P14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAD78__14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAD80__14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAD88__14tUnknown1EAC20` | 40 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EADB0__14tUnknown1EAC20P14tUnknown1EAC20` | 32 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EADD0__14tUnknown1EAAF0` | 72 | 80.0% |
| `_Unknown/tu_001E9D98` | `func_001EAE18__14tUnknown1EAC20` | 8 | MATCH |
| `_Unknown/tu_001E9D98` | `func_001EAE20__14tUnknown1EAC20` | 96 | 83.3% |
| `_Unknown/tu_001EAE80` | `func_001EAE80__Fi` | 88 | MATCH |
| `_Unknown/tu_001EAE80` | `func_001EAED8__Fv` | 176 | MATCH |
| `_Unknown/tu_001EAE80` | `func_001EAF88__Fv` | 80 | MATCH |
| `_Unknown/tu_001EAE80` | `func_001EAFD8__FUii` | 112 | MATCH |
| `_Unknown/tu_001EAE80` | `__14tUnknown1EB0C0` | 40 | MATCH |
| `_Unknown/tu_001EAE80` | `_$_14tUnknown1EB0C0` | 80 | MATCH |
| `_Unknown/tu_001EAE80` | `func_001EB0C0__14tUnknown1EB0C0` | 32 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB0E0__14tUnknown1EB0E0` | 376 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB258__14tUnknown1EB258PCc` | 72 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB2A0__14tUnknown1EB258Pv` | 208 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB370__14tUnknown1EB258PCc` | 72 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB3B8__14tUnknown1EB258Pv` | 176 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB468__14tUnknown1EB0E0PCc` | 200 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB530__14tUnknown1EB530i` | 24 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB548__14tUnknown1EB0E0PCc` | 144 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EB5D8` | 488 | 54.5% |
| `_Unknown/tu_001EB0E0` | `func_001EB7C0` | 320 | 52.1% |
| `_Unknown/tu_001EB0E0` | `func_001EB900` | 328 | 60.8% |
| `_Unknown/tu_001EB0E0` | `func_001EBA48__FPcf` | 288 | 58.2% |
| `_Unknown/tu_001EB0E0` | `func_001EBB68__14tUnknown1EBB68if` | 224 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EBC48__14tUnknown1EBC48i` | 32 | MATCH |
| `_Unknown/tu_001EB0E0` | `func_001EBC68__14tUnknown1EBC68PC20tUnknown1EBC68HeaderPCv` | 288 | 98.1% |
| `_Unknown/tu_001EB0E0` | `func_001EBD88__14tUnknown1EBC68i` | 416 | 56.7% |
| `_Unknown/tu_001EB0E0` | `func_001EBF28__14tUnknown1EBC68PCf` | 320 | 92.0% |
| `_Unknown/tu_001EC068` | `func_001EC068__14tUnknown1EC068Pv` | 112 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EC0D8__14tUnknown1EC068Pv` | 168 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EC180` | 712 | 55.0% |
| `_Unknown/tu_001EC068` | `func_001EC448__14tUnknown1EC448iPC8t4Matrix` | 144 | 72.0% |
| `_Unknown/tu_001EC068` | `func_001EC4D8` | 1312 | 79.2% |
| `_Unknown/tu_001EC068` | `func_001EC9F8` | 3568 | 71.9% |
| `_Unknown/tu_001EC068` | `func_001ED7E8` | 928 | 70.9% |
| `_Unknown/tu_001EC068` | `func_001EDB88__19tUnknown1EF560Owneri` | 32 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EDBA8__14tUnknown1EBC68` | 400 | 45.8% |
| `_Unknown/tu_001EC068` | `func_001EDD38` | 272 | 83.0% |
| `_Unknown/tu_001EC068` | `_$_19tUnknown1EF560Owner` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EDE60__19tUnknown1EF560Ownerii` | 80 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EDEB0__19tUnknown1EF560OwnerPc` | 64 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EDEF0__19tUnknown1EF560Owneri` | 208 | 83.9% |
| `_Unknown/tu_001EC068` | `func_001EDFC0__19tUnknown1EF560Owneri` | 72 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE008__19tUnknown1EF560Owneri` | 80 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE058__19tUnknown1EF560Owner` | 128 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE0D8__19tUnknown1EF560Owneri` | 80 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE128__19tUnknown1EF560Owneri` | 144 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE1B8__19tUnknown1EF560OwnerPCf` | 112 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE228__19tUnknown1EF560Owneri` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE2B0__19tUnknown1EF560Owneri` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE338__19tUnknown1EF560Ownerii` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE350__19tUnknown1EF560OwneriiPC8t4Matrix` | 64 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE390__19tUnknown1EF560OwnerPC8t4MatrixPC8t4VectorT2` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE398__19tUnknown1EF560Owneri` | 80 | MATCH |
| `_Unknown/tu_001EC068` | `_$_14tUnknown1EE3E8` | 72 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE430__14tUnknown1EE3E8` | 32 | 51.5% |
| `_Unknown/tu_001EC068` | `func_001EE450__14tUnknown1EE430iPv` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE468__14tUnknown1EE430i` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE480__14tUnknown1EE3E8` | 200 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE548__14tUnknown1EE3E8` | 64 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE588__14tUnknown1EE3E8` | 64 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE5C8__14tUnknown1EE3E8i` | 216 | 63.9% |
| `_Unknown/tu_001EC068` | `func_001EE6A0__14tUnknown1EE3E8i` | 32 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE6C0__14tUnknown1EE3E8Pc` | 120 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE738__14tUnknown1EE3E8Pvii` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE750__14tUnknown1EE3E8ii` | 72 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE798__14tUnknown1EE3E8i` | 64 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EE7D8__14tUnknown1EE3E8Pc` | 392 | 65.0% |
| `_Unknown/tu_001EC068` | `func_001EE960__14tUnknown1EE3E8PCcPv` | 336 | 65.1% |
| `_Unknown/tu_001EC068` | `func_001EEAB0__14tUnknown1EE3E8i` | 88 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EEB08__FP14tUnknown1EE3E8P13cPlayerShadowPC5tARGBT2` | 600 | 83.0% |
| `_Unknown/tu_001EC068` | `func_001EED60__14tUnknown1EE3E8i` | 208 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EEE30__14tUnknown1EE3E8` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EEE40__14tUnknown1EE3E8PCf` | 264 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EEF48__14tUnknown1EE3E8i` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EEFD0__14tUnknown1EE3E8i` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF058__14tUnknown1EE3E8iiPC8t4Matrix` | 48 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF088__14tUnknown1EE3E8i` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF098__14tUnknown1EE3E8i` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF0A8__14tUnknown1EE3E8PC8t4MatrixPC8t4VectorT2` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF0B0__14tUnknown1EE3E8i` | 88 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF108__14tUnknown1EF140PCc` | 56 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF140__14tUnknown1EF140Pc` | 40 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF168__14tUnknown1EF140PCciP14tUnknown1EBC68` | 208 | 90.3% |
| `_Unknown/tu_001EC068` | `func_001EF238__14tUnknown1EE3E8` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF240__14tUnknown1EE3E8` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF248__14tUnknown1EE3E8i` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF250__14tUnknown1EE3E8` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF258__14tUnknown1EE3E8` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF268__14tUnknown1EE3E8i` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF280__14tUnknown1EE3E8i` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF298__14tUnknown1EE3E8ii` | 40 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF2C0__14tUnknown1EE3E8` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF2C8__14tUnknown1EE3E8` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF2D8__14tUnknown1EE3E8` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF2E0__14tUnknown1EE3E8i` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF2F8__14tUnknown1EE3E8i` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `__14tUnknown1EE3E8` | 480 | 98.7% |
| `_Unknown/tu_001EC068` | `func_001EF560__19tUnknown1EF560Owneri` | 48 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF590__19tUnknown1EF560Owner` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF598__19tUnknown1EF560Owneri` | 32 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF5B8__19tUnknown1EF560Owneri` | 136 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF640__19tUnknown1EF560OwnerPi` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `__19tUnknown1EF560Owner` | 32 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF668__14tUnknown1EF668` | 24 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF680__14tUnknown1EF668` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF690__19tUnknown1EF560OwnerPi` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF698__19tUnknown1EF560Owner` | 16 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF6A8__19tUnknown1EF560Owner` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF6B0__19tUnknown1EF560Owneri` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF6B8__19tUnknown1EF560Owner` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `_$_14tUnknown1EF6C0` | 80 | MATCH |
| `_Unknown/tu_001EC068` | `__14tUnknown1EF6C0` | 40 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF738__19tUnknown1EF560Owneri` | 8 | MATCH |
| `_Unknown/tu_001EC068` | `_$_14tUnknown1EF740` | 40 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF768__FPv` | 104 | MATCH |
| `_Unknown/tu_001EC068` | `func_001EF7D0__FPv` | 104 | MATCH |
| `sound/bxspeech` | `func_001EF838` | 96 | MATCH |
| `sound/bxspeech` | `func_001EF898__Fv` | 88 | MATCH |
| `sound/bxspeech` | `func_001EF8F0__8cBXAudioii` | 80 | 80.0% |
| `sound/bxspeech` | `func_001EF940__Fii` | 16 | MATCH |
| `sound/bxspeech` | `func_001EF950__Fii` | 16 | MATCH |
| `sound/bxspeech` | `func_001EF960__Fv` | 8 | MATCH |
| `sound/bxspeech` | `func_001EF968` | 144 | MATCH |
| `sound/bxspeech` | `func_001EF9F8` | 80 | MATCH |
| `sound/bxspeech` | `func_001EFA48` | 104 | MATCH |
| `sound/bxspeech` | `func_001EFAB0` | 112 | MATCH |
| `sound/bxspeech` | `func_001EFB20` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFB68` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFBB0` | 112 | MATCH |
| `sound/bxspeech` | `func_001EFC20` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFC68` | 104 | MATCH |
| `sound/bxspeech` | `func_001EFCD0` | 104 | MATCH |
| `sound/bxspeech` | `func_001EFD38` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFD80` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFDC8` | 80 | MATCH |
| `sound/bxspeech` | `func_001EFE18` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFE60` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFEA8` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFEF0` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFF38` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFF80` | 72 | MATCH |
| `sound/bxspeech` | `func_001EFFC8` | 72 | MATCH |
| `sound/bxspeech` | `func_001F0010` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0060` | 72 | MATCH |
| `sound/bxspeech` | `func_001F00A8` | 72 | MATCH |
| `sound/bxspeech` | `func_001F00F0` | 72 | MATCH |
| `sound/bxspeech` | `func_001F0138` | 72 | MATCH |
| `sound/bxspeech` | `func_001F0180` | 88 | MATCH |
| `sound/bxspeech` | `func_001F01D8` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0230` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0280` | 88 | MATCH |
| `sound/bxspeech` | `func_001F02D8` | 104 | MATCH |
| `sound/bxspeech` | `func_001F0340` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0398` | 88 | MATCH |
| `sound/bxspeech` | `func_001F03F0` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0448` | 72 | MATCH |
| `sound/bxspeech` | `func_001F0490` | 88 | MATCH |
| `sound/bxspeech` | `func_001F04E8` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0540` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0590` | 80 | MATCH |
| `sound/bxspeech` | `func_001F05E0` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0630` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0688` | 80 | MATCH |
| `sound/bxspeech` | `func_001F06D8` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0728` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0778` | 80 | MATCH |
| `sound/bxspeech` | `func_001F07C8` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0818` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0868` | 80 | MATCH |
| `sound/bxspeech` | `func_001F08B8` | 96 | MATCH |
| `sound/bxspeech` | `func_001F0918` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0968` | 88 | MATCH |
| `sound/bxspeech` | `func_001F09C0` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0A18` | 104 | MATCH |
| `sound/bxspeech` | `func_001F0A80` | 80 | MATCH |
| `sound/bxspeech` | `func_001F0AD0` | 88 | MATCH |
| `sound/bxspeech` | `func_001F0B28__8cBXAudioP12tSpeechTricki` | 2360 | 95.4% |
| `sound/bxspeech` | `func_001F1460` | 240 | MATCH |
| `sound/bxspeech` | `func_001F1550` | 184 | MATCH |
| `sound/bxspeech` | `func_001F1608` | 144 | MATCH |
| `sound/bxspeech` | `func_001F1698__8cBXAudio` | 112 | MATCH |
| `sound/bxspeech` | `func_001F1708__8cBXAudio` | 88 | MATCH |
| `sound/bxspeech` | `func_001F1760__8cBXAudio` | 432 | MATCH |
| `sound/bxspeech` | `func_001F1910` | 192 | MATCH |
| `sound/bxspeech` | `func_001F19D0__8cBXAudioP8cBoarderii` | 192 | 74.4% |
| `sound/bxspeech` | `func_001F1A90__8cBXAudioP8cBoarder` | 104 | MATCH |
| `sound/bxspeech` | `func_001F1AF8__Fv` | 16 | MATCH |
| `sound/bxspeech` | `func_001F1B08__8cBXAudioP8cBoarder` | 104 | MATCH |
| `sound/bxspeech` | `func_001F1B70__8cBXAudioP8cBoarder` | 72 | MATCH |
| `sound/bxspeech` | `func_001F1BB8__8cBXAudio` | 72 | MATCH |
| `sound/bxspeech` | `func_001F1C00__8cBXAudioP8cBoarder` | 552 | MATCH |
| `sound/bxspeech` | `func_001F1E28__8cBXAudioP8cBoarder` | 552 | MATCH |
| `sound/bxspeech` | `func_001F2050__8cBXAudio` | 88 | MATCH |
| `sound/bxspeech` | `func_001F20A8__8cBXAudio` | 48 | MATCH |
| `sound/bxspeech` | `func_001F20D8__8cBXAudio` | 48 | MATCH |
| `sound/bxspeech` | `func_001F2108__Fv` | 16 | MATCH |
| `sound/bxspeech` | `func_001F2118__Fv` | 16 | MATCH |
| `sound/bxspeech` | `func_001F2128__Fv` | 16 | MATCH |
| `sound/bxspeech` | `func_001F2138__Fv` | 88 | MATCH |
| `sound/bxspeech` | `func_001F2190__8cBXAudio` | 840 | 79.9% |
| `sound/bxspeech` | `func_001F24D8` | 120 | MATCH |
| `sound/bxspeech` | `func_001F2550__8cBXAudioP8cBoarderf` | 192 | MATCH |
| `sound/bxspeech` | `func_001F2610__8cBXAudioP8cBoarder` | 144 | MATCH |
| `sound/bxspeech` | `func_001F26A0__8cBXAudioP8cBoarder` | 144 | MATCH |
| `sound/bxspeech` | `func_001F2730__8cBXAudioP8cBoarder` | 144 | MATCH |
| `sound/bxspeech` | `func_001F27C0__8cBXAudioP8cBoarder` | 144 | MATCH |
| `sound/bxspeech` | `func_001F2850__8cBXAudioi` | 128 | 93.6% |
| `sound/bxspeech` | `func_001F28D0` | 168 | MATCH |
| `sound/bxspeech` | `func_001F2978` | 168 | MATCH |
| `sound/bxspeech` | `_GLOBAL_$I$func_001EF838` | 88 | MATCH |
| `sound/bxspeech` | `func_001F2A78` | 56 | 71.4% |
| `_Unknown/tu_001F2AB0` | `func_001F2AB0` | 104 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2B18` | 80 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2B68` | 104 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2BD0` | 112 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2C40` | 104 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2CA8` | 88 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2D00` | 120 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2D78__Fi` | 96 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2DD8__8cBXAudio` | 400 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F2F68__8cBXAudio` | 272 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F3078__8cBXAudio` | 120 | MATCH |
| `_Unknown/tu_001F2AB0` | `func_001F30F0__8cBXAudioi` | 360 | 79.5% |
| `_Unknown/tu_001F2AB0` | `_GLOBAL_$I$func_001F2AB0` | 88 | MATCH |
| `sound/asyncsys` | `__9cAsyncSysii` | 400 | MATCH |
| `sound/asyncsys` | `_$_9cAsyncSys` | 152 | MATCH |
| `sound/asyncsys` | `func_001F34D8__Fi` | 48 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_StartLoad__9cAsyncSys` | 312 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_QueueLoad__9cAsyncSysPciPvi` | 1312 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_CancelCurrent__9cAsyncSys` | 312 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_Cancel__9cAsyncSysi` | 1040 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_Update__9cAsyncSys` | 688 | MATCH |
| `sound/asyncsys` | `ASYNCSYS_Busy__9cAsyncSys` | 16 | MATCH |
| `sound/asyncsys` | `_$_11cCircBuffer` | 88 | MATCH |
| `sound/asyncsys` | `func_001F43C0__FPv` | 104 | MATCH |
| `sound/asyncsys` | `func_001F4428__FPv` | 104 | MATCH |
| `sound/bankmanager` | `__13cBankInstance` | 24 | MATCH |
| `sound/bankmanager` | `_$_13cBankInstance` | 32 | MATCH |
| `sound/bankmanager` | `OnBeginAsyncLoad__13cBankInstance` | 48 | MATCH |
| `sound/bankmanager` | `func_001F44F8__13cBankInstance` | 8 | MATCH |
| `sound/bankmanager` | `func_001F4500__13cBankInstancePvii` | 232 | MATCH |
| `sound/bankmanager` | `OnEndAsyncLoad__13cBankInstancePvi` | 16 | MATCH |
| `sound/bankmanager` | `SyncLoad__13cBankInstancePci` | 176 | MATCH |
| `sound/bankmanager` | `Unload__13cBankInstance` | 112 | MATCH |
| `sound/bankmanager` | `__12cBankManagerii` | 216 | MATCH |
| `sound/bankmanager` | `_$_12cBankManager` | 168 | MATCH |
| `sound/bankmanager` | `ASYNCSYS_OnBeginAsyncLoad__12cBankManageri` | 120 | MATCH |
| `sound/bankmanager` | `func_001F4910__12cBankManageriPvii` | 168 | MATCH |
| `sound/bankmanager` | `ASYNCSYS_OnEndAsyncLoad__12cBankManageriPvi` | 152 | MATCH |
| `sound/bankmanager` | `BANK_SyncLoad__12cBankManageriPci` | 152 | MATCH |
| `sound/bankmanager` | `BANK_UnLoad__12cBankManageri` | 120 | MATCH |
| `sound/bankmanager` | `func_001F4B60__12cBankManager` | 304 | MATCH |
| `sound/bankmanager` | `BANK_Handle__12cBankManageri` | 56 | MATCH |
| `sound/bankmanager` | `BANK_InUse__12cBankManageri` | 96 | MATCH |
| `sound/bankmanager` | `BANK_Used__12cBankManageri` | 40 | MATCH |
| `sound/bankmanager` | `BANK_Status__12cBankManageri` | 32 | MATCH |
| `sound/bankmanager` | `func_001F4D70__FPv` | 104 | MATCH |
| `sound/bankmanager` | `func_001F4DD8__FPv` | 104 | MATCH |
| `sound/bankmonitor` | `__20cBankMonitorInstance` | 16 | MATCH |
| `sound/bankmonitor` | `_$_20cBankMonitorInstance` | 32 | MATCH |
| `sound/bankmonitor` | `DonePlaying__20cBankMonitorInstance` | 120 | MATCH |
| `sound/bankmonitor` | `Reset__20cBankMonitorInstance` | 48 | MATCH |
| `sound/bankmonitor` | `IsFree__20cBankMonitorInstance` | 104 | MATCH |
| `sound/bankmonitor` | `DistSq__20cBankMonitorInstanceRC6t4vectT1` | 64 | MATCH |
| `sound/bankmonitor` | `ExpScale__Fiff` | 120 | MATCH |
| `sound/bankmonitor` | `Dist2Vol__20cBankMonitorInstanceiff` | 32 | MATCH |
| `sound/bankmonitor` | `Doppler__20cBankMonitorInstanceff` | 24 | MATCH |
| `sound/bankmonitor` | `SetBank__20cBankMonitorInstanceii` | 16 | MATCH |
| `sound/bankmonitor` | `SetStream__20cBankMonitorInstanceP15cStreamInstancePCci` | 64 | MATCH |
| `sound/bankmonitor` | `SetLastDistance__20cBankMonitorInstanceP12cBankMonitor` | 80 | MATCH |
| `sound/bankmonitor` | `PosUpdate__20cBankMonitorInstanceii` | 48 | MATCH |
| `sound/bankmonitor` | `PitchUpdate__20cBankMonitorInstancei` | 72 | MATCH |
| `sound/bankmonitor` | `VolUpdate__20cBankMonitorInstancei` | 136 | MATCH |
| `sound/bankmonitor` | `StopSound__20cBankMonitorInstance` | 40 | MATCH |
| `sound/bankmonitor` | `RestartSound__20cBankMonitorInstanceP12cBankMonitor` | 672 | MATCH |
| `sound/bankmonitor` | `CheckActive__20cBankMonitorInstanceP12cBankMonitorf` | 120 | MATCH |
| `sound/bankmonitor` | `Update3D__20cBankMonitorInstanceP12cBankMonitorf` | 464 | MATCH |
| `sound/bankmonitor` | `Pause__20cBankMonitorInstance` | 80 | MATCH |
| `sound/bankmonitor` | `Resume__20cBankMonitorInstance` | 64 | MATCH |
| `sound/bankmonitor` | `Fade__20cBankMonitorInstancefi` | 152 | MATCH |
| `sound/bankmonitor` | `__12cBankMonitorii` | 144 | MATCH |
| `sound/bankmonitor` | `_$_12cBankMonitor` | 152 | MATCH |
| `sound/bankmonitor` | `FindFreeInstance__12cBankMonitori` | 176 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Create__12cBankMonitorii12eMonitorType` | 560 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Pause__12cBankMonitor` | 88 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Resume__12cBankMonitor` | 96 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_FadeOut__12cBankMonitorif` | 64 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Destroy__12cBankMonitori` | 32 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_DestroyAll__12cBankMonitor` | 80 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_DestroyAll__12cBankMonitorPM11cControllerFP11cControllerP20cBankMonitorInstancef_v` | 176 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_GetHandle__12cBankMonitori` | 144 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_StopHandle__12cBankMonitori` | 48 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Active__12cBankMonitor` | 104 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Used__12cBankMonitor` | 96 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_CameraChange__12cBankMonitor` | 64 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_PositionalEnabled__12cBankMonitor` | 16 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_DopplerEnabled__12cBankMonitor` | 16 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_SetPositional__12cBankMonitorb` | 16 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_SetDoppler__12cBankMonitorb` | 16 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_Paused__12cBankMonitor` | 16 | MATCH |
| `sound/bankmonitor` | `BANKMONITOR_GetInstance__12cBankMonitori` | 32 | MATCH |
| `sound/bankmonitor` | `func_001F60A0__FPv` | 104 | MATCH |
| `_Unknown/tu_001F6108` | `func_001F6108__FPce` | 56 | 71.4% |
| `sound/banksys` | `__8cBankSysii` | 64 | MATCH |
| `sound/banksys` | `_$_8cBankSys` | 24 | MATCH |
| `sound/banksys` | `Play2DCallback__8cBankSysP16cMonitorInstance` | 648 | MATCH |
| `sound/banksys` | `SFX_End__8cBankSys` | 1520 | 95.1% |
| `sound/banksys` | `SFX_Play2DVol__8cBankSysiii` | 624 | MATCH |
| `sound/banksys` | `SFX_Play2D__8cBankSysii` | 456 | MATCH |
| `sound/banksys` | `SFX_Begin__8cBankSysii` | 440 | MATCH |
| `sound/banksys` | `SFX_Begin__8cBankSysi` | 408 | MATCH |
| `sound/banksys` | `SFX_Begin__8cBankSys` | 384 | MATCH |
| `sound/banksys` | `SFX_Patch__8cBankSysi` | 32 | MATCH |
| `sound/banksys` | `SFX_Bank__8cBankSysi` | 32 | MATCH |
| `_Unknown/tu_001F7358` | `func_001F7358__Fii` | 200 | MATCH |
| `sound/bxaudio` | `SSXAUDIO_Init__Fv` | 112 | MATCH |
| `sound/bxaudio` | `SSXAUDIO_DeInit__Fv` | 64 | MATCH |
| `sound/bxaudio` | `__8cBXAudioii` | 384 | MATCH |
| `sound/bxaudio` | `_$_8cBXAudio` | 304 | MATCH |
| `sound/bxaudio` | `MusicBeatCallback__8cBXAudioP16cMonitorInstance` | 1000 | MATCH |
| `sound/bxaudio` | `PlayPositional__8cBXAudioiPCciPC6t4vect` | 680 | MATCH |
| `sound/bxaudio` | `Calc3DPos__8cBXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS` | 656 | 90.7% |
| `sound/bxaudio` | `SFX_Play2D__8cBXAudioii` | 496 | MATCH |
| `sound/bxaudio` | `GetFocusRider__8cBXAudio` | 232 | MATCH |
| `sound/bxaudio` | `Update__8cBXAudiof` | 848 | MATCH |
| `sound/bxaudio` | `func_001F86C8__8cBXAudio` | 256 | MATCH |
| `sound/bxaudio` | `func_001F87C8__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_001F87D8__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001F87F8__8cBXAudio` | 96 | MATCH |
| `sound/bxaudio` | `BeginWind__8cBXAudio` | 584 | MATCH |
| `sound/bxaudio` | `Surface__8cBXAudioP8cBoarder` | 144 | MATCH |
| `sound/bxaudio` | `func_001F8B30__8cBXAudioi` | 144 | MATCH |
| `sound/bxaudio` | `CameraInRange__8cBXAudioRC8t4Vectorf` | 176 | MATCH |
| `sound/bxaudio` | `InCameraView__8cBXAudioRC8t4Vectorf` | 192 | MATCH |
| `sound/bxaudio` | `GetClosestCamera__8cBXAudioP6t4vect` | 200 | 89.1% |
| `sound/bxaudio` | `GetClosestCamera__8cBXAudioPC8cBoarder` | 72 | 83.3% |
| `sound/bxaudio` | `BeginChatter__8cBXAudioP8cBoarder` | 848 | MATCH |
| `sound/bxaudio` | `BeginGlide__8cBXAudioP8cBoarderi` | 1600 | MATCH |
| `sound/bxaudio` | `BeginCarve__8cBXAudioP8cBoarderi` | 864 | MATCH |
| `sound/bxaudio` | `BeginAllRiderSound__8cBXAudio` | 120 | MATCH |
| `sound/bxaudio` | `BeginRiderSound__8cBXAudioP8cBoarder` | 128 | MATCH |
| `sound/bxaudio` | `StopAllRiderSounds__8cBXAudio` | 144 | MATCH |
| `sound/bxaudio` | `func_001F9CB8__8cBXAudio` | 1040 | MATCH |
| `sound/bxaudio` | `func_001FA0C8__8cBXAudio` | 2016 | 98.6% |
| `sound/bxaudio` | `func_001FA8A8__8cBXAudio` | 328 | MATCH |
| `sound/bxaudio` | `func_001FA9F0__8cBXAudio` | 472 | MATCH |
| `sound/bxaudio` | `func_001FABC8__8cBXAudiof` | 128 | MATCH |
| `sound/bxaudio` | `func_001FAC48__8cBXAudiof` | 88 | MATCH |
| `sound/bxaudio` | `func_001FACA0__8cBXAudiof` | 96 | MATCH |
| `sound/bxaudio` | `func_001FAD00__8cBXAudiof` | 96 | MATCH |
| `sound/bxaudio` | `func_001FAD60__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FAD80__8cBXAudio` | 64 | MATCH |
| `sound/bxaudio` | `func_001FADC0__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FADE0__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FAE00__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FAE20__8cBXAudio` | 64 | MATCH |
| `sound/bxaudio` | `func_001FAE60__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FAE80__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_001FAEA0__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FAED8__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FAF10__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FAF48__8cBXAudio` | 96 | MATCH |
| `sound/bxaudio` | `func_001FAFA8__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FAFE0__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FB018__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_001FB050__8cBXAudioi` | 152 | MATCH |
| `sound/bxaudio` | `func_001FB0E8__8cBXAudioi` | 1032 | MATCH |
| `sound/bxaudio` | `func_001FB4F0__8cBXAudioi` | 1928 | MATCH |
| `sound/bxaudio` | `func_001FBC78__8cBXAudio` | 552 | MATCH |
| `sound/bxaudio` | `func_001FBEA0__8cBXAudio` | 512 | MATCH |
| `sound/bxaudio` | `func_001FC0A0__8cBXAudio` | 544 | MATCH |
| `sound/bxaudio` | `func_001FC2C0__8cBXAudio` | 512 | MATCH |
| `sound/bxaudio` | `func_001FC4C0__8cBXAudio` | 512 | MATCH |
| `sound/bxaudio` | `func_001FC6C0__8cBXAudio` | 600 | MATCH |
| `sound/bxaudio` | `func_001FC918__8cBXAudio` | 48 | MATCH |
| `sound/bxaudio` | `func_001FC948__8cBXAudio` | 8 | MATCH |
| `sound/bxaudio` | `func_001FC950__8cBXAudio` | 64 | MATCH |
| `sound/bxaudio` | `func_001FC990__8cBXAudioi` | 944 | 98.5% |
| `sound/bxaudio` | `func_001FCD40__8cBXAudio` | 96 | MATCH |
| `sound/bxaudio` | `func_001FCDA0__8cBXAudio` | 80 | MATCH |
| `sound/bxaudio` | `func_001FCDF0__8cBXAudio` | 200 | MATCH |
| `sound/bxaudio` | `func_001FCEB8__8cBXAudioi` | 8 | MATCH |
| `sound/bxaudio` | `func_001FCEC0__8cBXAudioP8cBoarderUc` | 1152 | MATCH |
| `sound/bxaudio` | `func_001FD340__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `PauseAudio__8cBXAudio` | 112 | MATCH |
| `sound/bxaudio` | `func_001FD3C8__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `ResumeAudio__8cBXAudio` | 112 | MATCH |
| `sound/bxaudio` | `PlayHistoryExists__8cBXAudioi` | 392 | MATCH |
| `sound/bxaudio` | `PlayHistoryUpdate__8cBXAudio` | 848 | MATCH |
| `sound/bxaudio` | `PlayHistoryAdd__8cBXAudioiiii` | 696 | MATCH |
| `sound/bxaudio` | `PlayHistoryTimeout__8cBXAudioi` | 784 | MATCH |
| `sound/bxaudio` | `func_001FDF10__8cBXAudioi` | 72 | MATCH |
| `sound/bxaudio` | `func_001FDF58__8cBXAudioi` | 72 | MATCH |
| `sound/bxaudio` | `func_001FDFA0__8cBXAudioi` | 520 | MATCH |
| `sound/bxaudio` | `func_001FE1A8__8cBXAudioP8cBoarderT1` | 912 | MATCH |
| `sound/bxaudio` | `func_001FE538__8cBXAudioP8cBoarder` | 720 | MATCH |
| `sound/bxaudio` | `func_001FE808__8cBXAudioP8cBoarder` | 8 | MATCH |
| `sound/bxaudio` | `WorldSound__8cBXAudioP15tInstanceRecordi` | 744 | 95.7% |
| `sound/bxaudio` | `func_001FEAF8__8cBXAudioP15tInstanceRecordi` | 56 | MATCH |
| `sound/bxaudio` | `func_001FEB30__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `Punch__8cBXAudioP8cBoarderT1` | 616 | MATCH |
| `sound/bxaudio` | `func_001FEDD0__8cBXAudioP8cBoarderP15tInstanceRecord` | 1056 | MATCH |
| `sound/bxaudio` | `func_001FF1F0__8cBXAudioP8cBoarder` | 1944 | MATCH |
| `sound/bxaudio` | `func_001FF988__8cBXAudioP8cBoarder` | 1984 | MATCH |
| `sound/bxaudio` | `Land__8cBXAudioP8cBoarder` | 928 | MATCH |
| `sound/bxaudio` | `func_002004E8__8cBXAudioP8cBoarder` | 664 | MATCH |
| `sound/bxaudio` | `func_00200780__8cBXAudioP8cBoarder` | 664 | MATCH |
| `sound/bxaudio` | `func_00200A18__8cBXAudioP8cBoarder` | 8 | MATCH |
| `sound/bxaudio` | `func_00200A20__8cBXAudioP8cBoarder` | 136 | MATCH |
| `sound/bxaudio` | `func_00200AA8__8cBXAudioi` | 8 | MATCH |
| `sound/bxaudio` | `func_00200AB0__8cBXAudio` | 496 | MATCH |
| `sound/bxaudio` | `func_00200CA0__8cBXAudio` | 504 | MATCH |
| `sound/bxaudio` | `func_00200E98__8cBXAudio` | 496 | MATCH |
| `sound/bxaudio` | `func_00201088__8cBXAudio` | 176 | MATCH |
| `sound/bxaudio` | `func_00201138__8cBXAudio` | 480 | MATCH |
| `sound/bxaudio` | `func_00201318__8cBXAudioP8cBoarder` | 216 | MATCH |
| `sound/bxaudio` | `TurboUseCheck__8cBXAudioP16cMonitorInstance` | 88 | MATCH |
| `sound/bxaudio` | `func_00201448__8cBXAudioP8cBoarderi` | 1096 | MATCH |
| `sound/bxaudio` | `func_00201890__8cBXAudioP8cBoarder` | 184 | MATCH |
| `sound/bxaudio` | `func_00201948__8cBXAudioP8cBoarder` | 560 | MATCH |
| `sound/bxaudio` | `func_00201B78__8cBXAudioP8cBoarder` | 584 | MATCH |
| `sound/bxaudio` | `func_00201DC0__8cBXAudiof` | 544 | MATCH |
| `sound/bxaudio` | `func_00201FE0__8cBXAudiof` | 544 | MATCH |
| `sound/bxaudio` | `func_00202200__8cBXAudio` | 496 | MATCH |
| `sound/bxaudio` | `func_002023F0__8cBXAudioP8cBoarder` | 8 | MATCH |
| `sound/bxaudio` | `func_002023F8__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_00202430__8cBXAudioPc` | 232 | MATCH |
| `sound/bxaudio` | `func_00202518__8cBXAudioP13tAudioEmitter` | 1552 | 99.1% |
| `sound/bxaudio` | `func_00202B28__FP8cBoarder` | 72 | MATCH |
| `sound/bxaudio` | `func_00202B70__FP8cBoarder` | 32 | MATCH |
| `sound/bxaudio` | `func_00202B90__FP8cBoarder` | 48 | MATCH |
| `sound/bxaudio` | `func_00202BC0__FP8cBoarder` | 72 | MATCH |
| `sound/bxaudio` | `func_00202C08__FP8cBoarder` | 64 | MATCH |
| `sound/bxaudio` | `func_00202C48__FP15tAudioUnknown50P10FileParserPCcT2` | 1736 | MATCH |
| `sound/bxaudio` | `func_00203310__FP15tAudioUnknown50P8cBoarderPiT2` | 1424 | 99.0% |
| `sound/bxaudio` | `HandleWind__8cBXAudioP20cBankMonitorInstancef` | 144 | MATCH |
| `sound/bxaudio` | `HandleChatter__8cBXAudioP20cBankMonitorInstancef` | 128 | MATCH |
| `sound/bxaudio` | `HandleGlide__8cBXAudioP20cBankMonitorInstancef` | 376 | MATCH |
| `sound/bxaudio` | `HandleAIGlide__8cBXAudioP20cBankMonitorInstancef` | 376 | MATCH |
| `sound/bxaudio` | `HandleCarve__8cBXAudioP20cBankMonitorInstancef` | 216 | MATCH |
| `sound/bxaudio` | `func_00203D78__8cBXAudio` | 784 | MATCH |
| `sound/bxaudio` | `Unknown_2__8cBXAudioiPCcT2i` | 8 | MATCH |
| `sound/bxaudio` | `func_00204090__8cBXAudio` | 64 | MATCH |
| `sound/bxaudio` | `func_002040D0__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `func_00204108__8cBXAudioi` | 432 | MATCH |
| `sound/bxaudio` | `ReplayMode__8cBXAudio` | 56 | MATCH |
| `sound/bxaudio` | `_GLOBAL_$I$SSXAUDIO_Init__Fv` | 88 | MATCH |
| `sound/bxaudio` | `func_00204348__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `func_00204368__8cBXAudioi` | 16 | MATCH |
| `sound/bxaudio` | `func_00204378__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `func_00204390__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_002043A0__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_002043B0__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_002043C0__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_002043D0__8cBXAudio` | 16 | MATCH |
| `sound/bxaudio` | `func_002043E0__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `func_002043F8__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `func_00204410__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `func_00204428__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `func_00204440__8cBXAudio` | 24 | MATCH |
| `sound/bxaudio` | `SndRand__8cBXAudio` | 32 | MATCH |
| `sound/bxaudio` | `_$_15tAudioUnknown50` | 80 | MATCH |
| `sound/bxaudio` | `_$_19tAudioUnknown2044C8` | 88 | MATCH |
| `sound/bxaudio` | `func_00204520__20cBankMonitorInstancei` | 8 | MATCH |
| `sound/bxaudio` | `func_00204528__FPv` | 104 | MATCH |
| `sound/bxaudio` | `func_00204590__FPv` | 104 | MATCH |
| `sound/controller` | `__11cControllerii` | 64 | MATCH |
| `sound/controller` | `_$_11cController` | 24 | MATCH |
| `sound/controller` | `Update__20cBankMonitorInstanceP11cControllerf` | 232 | MATCH |
| `sound/controller` | `BANKMONITOR_Update__11cControllerf` | 136 | MATCH |
| `sound/controller` | `Update__16cMonitorInstanceP11cController` | 200 | MATCH |
| `sound/controller` | `MONITOR_Update__11cController` | 112 | MATCH |
| `sound/controller` | `Update__11cControllerf` | 104 | MATCH |
| `sound/fileparser` | `__10FileParserPCci` | 344 | MATCH |
| `sound/fileparser` | `_$_10FileParser` | 80 | MATCH |
| `sound/fileparser` | `GetChar__10FileParser` | 24 | MATCH |
| `sound/fileparser` | `SkipSpace__10FileParser` | 248 | MATCH |
| `sound/fileparser` | `SkipSectionNames__10FileParser` | 112 | MATCH |
| `sound/fileparser` | `FindEOL__10FileParser` | 120 | MATCH |
| `sound/fileparser` | `FindNextSection__10FileParser` | 232 | MATCH |
| `sound/fileparser` | `FindSection__10FileParserPCc` | 112 | MATCH |
| `sound/fileparser` | `FindPartialSection__10FileParserPCc` | 136 | MATCH |
| `sound/fileparser` | `GetString__10FileParser` | 176 | MATCH |
| `sound/fileparser` | `GetName__10FileParser` | 232 | MATCH |
| `sound/fileparser` | `GetFloat__10FileParser` | 72 | MATCH |
| `sound/fileparser` | `GetInt__10FileParser` | 72 | MATCH |
| `sound/fileparser` | `ExpectToken__10FileParserPCc` | 160 | MATCH |
| `sound/fileparser` | `IsEOF__10FileParser` | 104 | MATCH |
| `sound/fileparser` | `AssignString__10FileParserPCcPc` | 120 | MATCH |
| `sound/fileparser` | `AssignFloat__10FileParserPCcPf` | 104 | MATCH |
| `sound/fileparser` | `AssignInt__10FileParserPCcPi` | 104 | MATCH |
| `sound/fileparser` | `func_00205358__FPv` | 104 | MATCH |
| `sound/monitor` | `__16cMonitorInstance` | 24 | MATCH |
| `sound/monitor` | `_$_16cMonitorInstance` | 32 | MATCH |
| `sound/monitor` | `Create__16cMonitorInstanceiPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii` | 168 | MATCH |
| `sound/monitor` | `IsFree__16cMonitorInstance` | 16 | MATCH |
| `sound/monitor` | `Reset__16cMonitorInstance` | 48 | MATCH |
| `sound/monitor` | `CountReset__16cMonitorInstancei` | 16 | MATCH |
| `sound/monitor` | `Enable__16cMonitorInstance` | 16 | MATCH |
| `sound/monitor` | `Disable__16cMonitorInstance` | 8 | MATCH |
| `sound/monitor` | `MONITOR_Callback__Fv` | 56 | MATCH |
| `sound/monitor` | `__8cMonitorii` | 160 | MATCH |
| `sound/monitor` | `_$_8cMonitor` | 160 | MATCH |
| `sound/monitor` | `MONITOR_Update__8cMonitor` | 40 | MATCH |
| `sound/monitor` | `MONITOR_GetFreeInstance__8cMonitori` | 120 | MATCH |
| `sound/monitor` | `MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii` | 240 | MATCH |
| `sound/monitor` | `MONITOR_Destroy__8cMonitori` | 32 | MATCH |
| `sound/monitor` | `MONITOR_DestroyAll__8cMonitor` | 72 | MATCH |
| `sound/monitor` | `MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerP16cMonitorInstance_i` | 176 | MATCH |
| `sound/monitor` | `MONITOR_Delta__8cMonitor` | 56 | MATCH |
| `sound/monitor` | `MONITOR_Counter__8cMonitor` | 24 | MATCH |
| `sound/monitor` | `MONITOR_Paused__8cMonitor` | 16 | MATCH |
| `sound/monitor` | `MONITOR_Resume__8cMonitor` | 16 | MATCH |
| `sound/monitor` | `MONITOR_Pause__8cMonitor` | 24 | MATCH |
| `sound/monitor` | `func_002059B0__FPv` | 104 | MATCH |
| `sound/musicsys` | `__12cMusicStreamPCcT1P8cMonitorScPfi` | 1960 | MATCH |
| `sound/musicsys` | `_$_12cMusicStream` | 136 | MATCH |
| `sound/musicsys` | `func_00206248__12cMusicStream` | 40 | MATCH |
| `sound/musicsys` | `func_00206270__12cMusicStream` | 40 | MATCH |
| `sound/musicsys` | `func_00206298__12cMusicStreami` | 16 | MATCH |
| `sound/musicsys` | `func_002062A8__12cMusicStreami` | 8 | MATCH |
| `sound/musicsys` | `func_002062B0__12cMusicStreami` | 8 | MATCH |
| `sound/musicsys` | `func_002062B8__12cMusicStreami` | 8 | MATCH |
| `sound/musicsys` | `func_002062C0__12cMusicStream` | 256 | MATCH |
| `sound/musicsys` | `FadeOut__12cMusicStreamf` | 96 | MATCH |
| `sound/musicsys` | `GetRandomBank__12cMusicStream` | 88 | MATCH |
| `sound/musicsys` | `func_00206478__12cMusicStream` | 96 | MATCH |
| `sound/musicsys` | `func_002064D8__12cMusicStream` | 40 | MATCH |
| `sound/musicsys` | `GetStatus__12cMusicStreamP15SNDSTREAMSTATUS` | 56 | MATCH |
| `sound/musicsys` | `GetRequestStatus__12cMusicStreamP16SNDREQUESTSTATUS` | 56 | MATCH |
| `sound/musicsys` | `GetCurrentTime__12cMusicStream` | 72 | MATCH |
| `sound/musicsys` | `GetTimeToEnd__12cMusicStream` | 88 | MATCH |
| `sound/musicsys` | `GetBeatLength__12cMusicStream` | 32 | MATCH |
| `sound/musicsys` | `GetBarLength__12cMusicStream` | 64 | MATCH |
| `sound/musicsys` | `GetTimeRemaining__12cMusicStream` | 32 | MATCH |
| `sound/musicsys` | `GetTimeToNextBeat__12cMusicStream` | 96 | MATCH |
| `sound/musicsys` | `GetCurrentBeat__12cMusicStream` | 72 | MATCH |
| `sound/musicsys` | `IsLoopBankBusy__12cMusicStreamP12cBankManager` | 112 | MATCH |
| `sound/musicsys` | `ApplyDelay__12cMusicStreamP9cMusicSys` | 72 | MATCH |
| `sound/musicsys` | `__9cMusicSysii` | 416 | MATCH |
| `sound/musicsys` | `_$_9cMusicSys` | 112 | MATCH |
| `sound/musicsys` | `func_00206A00__9cMusicSysPCc` | 360 | MATCH |
| `sound/musicsys` | `MUSIC_Play__9cMusicSysPCciPf` | 488 | MATCH |
| `sound/musicsys` | `MUSIC_Start__9cMusicSysPCci` | 616 | MATCH |
| `sound/musicsys` | `func_00206FB8__9cMusicSys` | 40 | MATCH |
| `sound/musicsys` | `func_00206FE0__9cMusicSys` | 40 | MATCH |
| `sound/musicsys` | `MUSIC_Stop__9cMusicSys` | 128 | MATCH |
| `sound/musicsys` | `func_00207088__9cMusicSysi` | 40 | MATCH |
| `sound/musicsys` | `func_002070B0__9cMusicSysi` | 40 | MATCH |
| `sound/musicsys` | `func_002070D8__9cMusicSysi` | 40 | MATCH |
| `sound/musicsys` | `func_00207100__9cMusicSysi` | 40 | MATCH |
| `sound/musicsys` | `func_00207128__9cMusicSysSc` | 40 | MATCH |
| `sound/musicsys` | `func_00207150__9cMusicSysf` | 40 | MATCH |
| `sound/musicsys` | `func_00207178__9cMusicSys` | 64 | MATCH |
| `sound/musicsys` | `func_002071B8__9cMusicSysi` | 96 | MATCH |
| `sound/musicsys` | `func_00207218__9cMusicSys` | 80 | MATCH |
| `sound/musicsys` | `func_00207268__9cMusicSys` | 72 | MATCH |
| `sound/musicsys` | `func_002072B0__9cMusicSys` | 40 | MATCH |
| `sound/musicsys` | `MUSIC_LoadLoopBank__9cMusicSys` | 208 | 99.2% |
| `sound/musicsys` | `MUSIC_StartBeatMonitor__9cMusicSys` | 88 | MATCH |
| `sound/musicsys` | `MUSIC_StopBeatMonitor__9cMusicSys` | 112 | MATCH |
| `sound/musicsys` | `MUSIC_BeatCallback__9cMusicSysP16cMonitorInstance` | 48 | MATCH |
| `sound/musicsys` | `MUSIC_QueueBeat__9cMusicSysP12cMusicStream` | 224 | MATCH |
| `sound/musicsys` | `MUSIC_ClearBeatMonitor__9cMusicSys` | 24 | MATCH |
| `sound/musicsys` | `MUSIC_BeatMonitorCallback__9cMusicSysP16cMonitorInstance` | 128 | MATCH |
| `sound/musicsys` | `MUSIC_LoopBankFreeCallback__9cMusicSysP16cMonitorInstance` | 176 | MATCH |
| `sound/musicsys` | `func_002076C8__9cMusicSys` | 24 | MATCH |
| `sound/musicsys` | `MUSIC_GetCurrentSongNum__9cMusicSys` | 16 | MATCH |
| `sound/musicsys` | `MUSIC_SongName__9cMusicSys` | 40 | MATCH |
| `sound/musicsys` | `MUSIC_GetNumSongs__9cMusicSys` | 16 | MATCH |
| `sound/musicsys` | `MUSIC_GetStreamHandle__9cMusicSys` | 56 | MATCH |
| `sound/musicsys` | `MUSIC_Current__9cMusicSys` | 16 | MATCH |
| `sound/musicsys` | `func_00207770__FPv` | 104 | MATCH |
| `sound/musicsys` | `func_002077D8__FPv` | 104 | MATCH |
| `sound/sndplayopts` | `__12cSndPlayOptsii` | 520 | 98.7% |
| `sound/sndplayopts` | `_$_12cSndPlayOpts` | 24 | MATCH |
| `sound/sndplayopts` | `OPTS_Callback__12cSndPlayOptsPM11cControllerFP11cControllerP20cBankMonitorInstancef_v` | 56 | MATCH |
| `sound/sndplayopts` | `OPTS_VolControl__12cSndPlayOptsPf` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Ptr__12cSndPlayOptsPv` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Viewport__12cSndPlayOptsi` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_StaticPos__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Radius__12cSndPlayOptsf` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Vanish__12cSndPlayOptsf` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Position__12cSndPlayOptsPCv` | 56 | MATCH |
| `sound/sndplayopts` | `OPTS_Elevation__12cSndPlayOptss` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Azimuth__12cSndPlayOptsUs` | 32 | MATCH |
| `sound/sndplayopts` | `func_00207BD0__12cSndPlayOpts` | 40 | MATCH |
| `sound/sndplayopts` | `func_00207BF8__12cSndPlayOptsSc` | 40 | MATCH |
| `sound/sndplayopts` | `func_00207C20__12cSndPlayOpts` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_DelayLevel__12cSndPlayOptsi` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_DelayFeedback__12cSndPlayOptsi` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_DelayTime__12cSndPlayOptsi` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_DelayCount__12cSndPlayOptsi` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Bend__12cSndPlayOptsSc` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_ScaleVol__12cSndPlayOptsi` | 368 | MATCH |
| `sound/sndplayopts` | `OPTS_ScaleVol__12cSndPlayOptsf` | 336 | MATCH |
| `sound/sndplayopts` | `OPTS_Vol__12cSndPlayOptsi` | 152 | MATCH |
| `sound/sndplayopts` | `OPTS_Velocity__12cSndPlayOptsSc` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_Key__12cSndPlayOptsSc` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_Close__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Open__12cSndPlayOpts` | 384 | MATCH |
| `sound/sndplayopts` | `OPTS_Reset__12cSndPlayOpts` | 368 | MATCH |
| `sound/sndplayopts` | `OPTS_SetDefault__12cSndPlayOpts` | 96 | MATCH |
| `sound/sndplayopts` | `OPTS_LibDefault__12cSndPlayOpts` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_GetRadius__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetVanish__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetViewport__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetPtr__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetDelay__12cSndPlayOpts` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_GetElevation__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetAzimuth__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetCallback__12cSndPlayOpts` | 72 | MATCH |
| `sound/sndplayopts` | `OPTS_GetVolControl__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetVol__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetStaticPos__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_GetPos__12cSndPlayOpts` | 32 | MATCH |
| `sound/sndplayopts` | `OPTS_Current__12cSndPlayOpts` | 40 | MATCH |
| `sound/sndplayopts` | `OPTS_Instance__12cSndPlayOpts` | 24 | MATCH |
| `sound/soundsys` | `func_00208620__Fv` | 8 | MATCH |
| `sound/soundsys` | `__9cSoundSysii` | 136 | MATCH |
| `sound/soundsys` | `_$_9cSoundSys` | 96 | MATCH |
| `sound/soundsys` | `func_00208710__FPv` | 104 | MATCH |
| `_Unknown/tu_00208778` | `func_00208778` | 32 | MATCH |
| `_Unknown/tu_00208778` | `func_00208798` | 40 | MATCH |
| `_Unknown/tu_00208778` | `func_002087C0` | 32 | MATCH |
| `_Unknown/tu_00208778` | `func_002087E0` | 32 | MATCH |
| `_Unknown/tu_00208778` | `func_00208800` | 32 | MATCH |
| `_Unknown/tu_00208778` | `func_00208820` | 40 | MATCH |
| `_Unknown/tu_00208778` | `func_00208848` | 8 | MATCH |
| `sound/speechsys` | `func_00208850__FPce` | 56 | 71.4% |
| `sound/speechsys` | `func_00208888__FPce` | 96 | 76.7% |
| `sound/speechsys` | `func_002088E8__FPvPCvl` | 16 | MATCH |
| `sound/speechsys` | `func_002088F8__FP13tSpeechSample` | 40 | MATCH |
| `sound/speechsys` | `func_00208920__FlPCc` | 48 | MATCH |
| `sound/speechsys` | `func_00208950__FPv` | 24 | MATCH |
| `sound/speechsys` | `__11cSpeechBankPCcT1` | 304 | MATCH |
| `sound/speechsys` | `_$_11cSpeechBank` | 88 | MATCH |
| `sound/speechsys` | `IsBank__11cSpeechBanki` | 16 | MATCH |
| `sound/speechsys` | `__15cSpeechInstanceiiPCcPfi` | 136 | MATCH |
| `sound/speechsys` | `LoadConfig__15cSpeechInstanceiPCc` | 672 | 98.5% |
| `sound/speechsys` | `_$_15cSpeechInstance` | 216 | MATCH |
| `sound/speechsys` | `func_00208F00__15cSpeechInstance` | 128 | MATCH |
| `sound/speechsys` | `func_00208F80__15cSpeechInstancei` | 56 | MATCH |
| `sound/speechsys` | `AddBank__15cSpeechInstancePCc` | 216 | MATCH |
| `sound/speechsys` | `func_00209090__15cSpeechInstanceP13tSpeechSample` | 624 | MATCH |
| `sound/speechsys` | `func_00209300__15cSpeechInstancei` | 8 | MATCH |
| `sound/speechsys` | `Purge__15cSpeechInstance` | 16 | MATCH |
| `sound/speechsys` | `__10cSpeechSysii` | 112 | MATCH |
| `sound/speechsys` | `_$_10cSpeechSys` | 24 | MATCH |
| `sound/speechsys` | `SPEECH_Init__10cSpeechSys` | 136 | MATCH |
| `sound/speechsys` | `func_00209428__10cSpeechSys` | 88 | MATCH |
| `sound/speechsys` | `func_00209480__10cSpeechSysi` | 72 | MATCH |
| `sound/speechsys` | `func_002094C8__10cSpeechSys` | 104 | MATCH |
| `sound/speechsys` | `func_00209530__10cSpeechSysiiPCcPfi` | 256 | MATCH |
| `sound/speechsys` | `func_00209630__10cSpeechSysiPCc` | 48 | MATCH |
| `sound/speechsys` | `func_00209660__10cSpeechSysP13tSpeechSample` | 112 | MATCH |
| `sound/speechsys` | `func_002096D0__10cSpeechSysii` | 48 | MATCH |
| `sound/speechsys` | `func_00209700__10cSpeechSysiPC6t4vect` | 40 | MATCH |
| `sound/speechsys` | `func_00209728__10cSpeechSysi` | 8 | MATCH |
| `sound/speechsys` | `func_00209730__10cSpeechSysi` | 88 | MATCH |
| `sound/speechsys` | `func_00209788__FPv` | 104 | MATCH |
| `sound/streamsys` | `func_002097F0__FPce` | 56 | 71.4% |
| `sound/streamsys` | `__15cStreamInstanceP12cSndPlayOptsii` | 744 | MATCH |
| `sound/streamsys` | `__15cStreamInstancei` | 24 | MATCH |
| `sound/streamsys` | `_$_15cStreamInstance` | 128 | MATCH |
| `sound/streamsys` | `SetBigFile__15cStreamInstancePCc` | 144 | MATCH |
| `sound/streamsys` | `func_00209C38__15cStreamInstancef` | 104 | MATCH |
| `sound/streamsys` | `Set3DPosition__15cStreamInstanceii` | 8 | MATCH |
| `sound/streamsys` | `SetBaseVolume__15cStreamInstancei` | 8 | MATCH |
| `sound/streamsys` | `SetPitch__15cStreamInstancei` | 8 | MATCH |
| `sound/streamsys` | `Update__15cStreamInstance` | 184 | MATCH |
| `sound/streamsys` | `GetStatus__15cStreamInstanceP15SNDSTREAMSTATUS` | 32 | MATCH |
| `sound/streamsys` | `GetRequestStatus__15cStreamInstanceP16SNDREQUESTSTATUS` | 56 | MATCH |
| `sound/streamsys` | `GetTime__15cStreamInstance` | 72 | MATCH |
| `sound/streamsys` | `GetTimeRemaining__15cStreamInstance` | 72 | MATCH |
| `sound/streamsys` | `Playing__15cStreamInstance` | 40 | MATCH |
| `sound/streamsys` | `GetRequestLength__15cStreamInstance` | 80 | MATCH |
| `sound/streamsys` | `Pause__15cStreamInstance` | 16 | MATCH |
| `sound/streamsys` | `Resume__15cStreamInstance` | 16 | MATCH |
| `sound/streamsys` | `Queue__15cStreamInstanceiPCci` | 152 | MATCH |
| `sound/streamsys` | `Queue__15cStreamInstanceiii` | 136 | MATCH |
| `sound/streamsys` | `Purge__15cStreamInstance` | 48 | MATCH |
| `sound/streamsys` | `Requests__15cStreamInstance` | 32 | MATCH |
| `sound/streamsys` | `__10cStreamSysii` | 200 | 95.8% |
| `sound/streamsys` | `_$_10cStreamSys` | 184 | MATCH |
| `sound/streamsys` | `STREAM_CreateInstance__10cStreamSysiii` | 312 | MATCH |
| `sound/streamsys` | `STREAM_Create__10cStreamSysiPfii` | 504 | MATCH |
| `sound/streamsys` | `STREAM_SetBigFile__10cStreamSysiPCc` | 48 | MATCH |
| `sound/streamsys` | `STREAM_Destroy__10cStreamSysi` | 88 | MATCH |
| `sound/streamsys` | `func_0020A598__10cStreamSysif` | 48 | MATCH |
| `sound/streamsys` | `STREAM_Update__10cStreamSys` | 120 | MATCH |
| `sound/streamsys` | `STREAM_Pause__10cStreamSys` | 120 | MATCH |
| `sound/streamsys` | `STREAM_Resume__10cStreamSys` | 120 | MATCH |
| `sound/streamsys` | `STREAM_Queue__10cStreamSysiiPCci` | 80 | MATCH |
| `sound/streamsys` | `STREAM_Queue__10cStreamSysiiii` | 80 | MATCH |
| `sound/streamsys` | `STREAM_Requests__10cStreamSysi` | 72 | MATCH |
| `sound/streamsys` | `STREAM_Purge__10cStreamSysi` | 48 | MATCH |
| `sound/streamsys` | `STREAM_TimeRemaining__10cStreamSysi` | 72 | MATCH |
| `sound/streamsys` | `STREAM_RequestLength__10cStreamSysi` | 72 | MATCH |
| `sound/streamsys` | `STREAM_Playing__10cStreamSysi` | 72 | MATCH |
| `sound/streamsys` | `STREAM_ReleaseHoldCallback__10cStreamSysP16cMonitorInstance` | 40 | MATCH |
| `sound/streamsys` | `STREAM_SetVolControl__10cStreamSysiPf` | 40 | MATCH |
| `sound/streamsys` | `STREAM_SetBaseVolume__10cStreamSysii` | 48 | MATCH |
| `sound/streamsys` | `STREAM_GetHandle__10cStreamSysi` | 48 | MATCH |
| `sound/streamsys` | `STREAM_GetInstance__10cStreamSysi` | 32 | MATCH |
| `sound/streamsys` | `func_0020A9F0__FPv` | 104 | MATCH |
| `sound/streamsys` | `func_0020AA58__FPv` | 104 | MATCH |
| `intersect/riderspheretree` | `__18cBoarderSphereTree` | 56 | MATCH |
| `intersect/riderspheretree` | `__18cBoarderSphereTreeRC18cBoarderSphereTree` | 80 | MATCH |
| `intersect/riderspheretree` | `func_0020AB48__18cBoarderSphereTreef` | 216 | MATCH |
| `intersect/riderspheretree` | `func_0020AC20__18cBoarderSphereTreeP8t4Matrix` | 8 | MATCH |
| `intersect/riderspheretree` | `__as__18cBoarderSphereTreeRC18cBoarderSphereTree` | 96 | MATCH |
| `intersect/riderspheretree` | `_$_18cBoarderSphereTree` | 32 | MATCH |
| `intersect/riderspheretree` | `Update__18cBoarderSphereTree` | 1400 | MATCH |
| `intersect/riderspheretree` | `ApplyOffset__18cBoarderSphereTreeRC8t4Vector` | 80 | MATCH |
| `intersect/riderspheretree` | `ApplyTransform__18cBoarderSphereTreeRC8t4Matrix` | 168 | MATCH |
| `intersect/riderspheretree` | `func_0020B318__FPC18cBoarderSphereTreeRfR8t4VectorPf` | 528 | MATCH |
| `intersect/riderspheretree` | `GetBoundBox__C18cBoarderSphereTreeR9tBoundBox` | 248 | MATCH |
| `intersect/riderspheretree` | `GetMaskBoundBox__C18cBoarderSphereTreeR8t4VectorT1` | 464 | MATCH |
| `intersect/riderspheretree` | `IsRiderCollision__18cBoarderSphereTreeRC18cBoarderSphereTreeR8t4VectorT2` | 456 | MATCH |
| `intersect/riderspheretree` | `IsTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5` | 2216 | MATCH |
| `intersect/riderspheretree` | `func_0020C260__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5` | 2232 | MATCH |
| `intersect/riderspheretree` | `Is2SidedTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5` | 2264 | MATCH |
| `intersect/riderspheretree` | `IsBoxCollision__18cBoarderSphereTreeRC8t3VectorT1R8t4VectorT3` | 432 | MATCH |
| `intersect/riderspheretree` | `Draw__C18cBoarderSphereTree` | 232 | MATCH |
| `intersect/riderspheretree` | `func_0020D688__FRC8t4Vectorf` | 48 | MATCH |
| `intersect/riderspheretree` | `func_0020D6B8__FPv` | 104 | MATCH |
| `_Unknown/tu_0020D720` | `initCache__18SphereTreeBufCacheiiii` | 664 | MATCH |
| `_Unknown/tu_0020D720` | `purgeCache__18SphereTreeBufCache` | 264 | MATCH |
| `_Unknown/tu_0020D720` | `AllocBuf__18SphereTreeBufCacheP12tSphTreeInfo` | 464 | MATCH |
| `_Unknown/tu_0020D720` | `func_0020DC90__FPv` | 104 | MATCH |
| `intersect/bxtree` | `func_0020DCF8__Fb` | 8 | MATCH |
| `intersect/bxtree` | `_$_12bxSphereTree` | 24 | MATCH |
| `intersect/bxtree` | `__as__12bxSphereTreeRC12bxSphereTree` | 360 | MATCH |
| `intersect/bxtree` | `Load__12bxSphereTreePUci` | 368 | MATCH |
| `intersect/bxtree` | `IsRiderTreeCollision__12bxSphereTreePC18cBoarderSphereTreeR8t4VectorT2` | 288 | MATCH |
| `intersect/bxtree` | `Is2SidedTriCollision__12bxSphereTreeRC8t4VectorT1T1T1R8t4VectorT5` | 312 | MATCH |
| `intersect/bxtree` | `Draw__12bxSphereTree` | 96 | MATCH |
| `intersect/bxtree` | `drawLeaves__12bxSphereTreeiRC8t4Vectorii` | 376 | MATCH |
| `intersect/bxtree` | `func_0020E420__FRC8t4Vectorf` | 48 | MATCH |
| `intersect/tree` | `func_0020E450__FPUcT0ii` | 440 | MATCH |
| `intersect/tree` | `sphTreeUnRLE__FPUcT0` | 136 | MATCH |
| `intersect/tree` | `__10SphereTree` | 152 | MATCH |
| `intersect/tree` | `_$_10SphereTree` | 24 | MATCH |
| `intersect/tree` | `GetRadius__C10SphereTree` | 72 | MATCH |
| `intersect/tree` | `AddOffset__10SphereTreeRC8t4Vector` | 136 | MATCH |
| `intersect/tree` | `func_0020E810__10SphereTreeRC8t4Vector` | 72 | MATCH |
| `intersect/tree` | `func_0020E858__10SphereTreeRC8t4Matrix` | 488 | MATCH |
| `intersect/tree` | `TransformRel__10SphereTreeRC8t4Matrix` | 416 | MATCH |
| `intersect/tree` | `IsSphereCollision__10SphereTreeRC8t4VectorfR8t4VectorT3` | 176 | MATCH |
| `intersect/tree` | `IsBoxCollision__10SphereTreeRC8t3VectorT1R8t4VectorT3` | 176 | MATCH |
| `intersect/tree` | `IsPlaneCollision__10SphereTreeRC8t4VectorR8t4VectorT2` | 208 | MATCH |
| `intersect/tree` | `IsTriCollision__10SphereTreeRC8t4VectorT1T1T1R8t4VectorT5` | 256 | MATCH |
| `intersect/tree` | `IsTreeCollision__10SphereTreeR10SphereTreeR8t4VectorT2` | 224 | MATCH |
| `intersect/tree` | `isTreeCollision__C10SphereTreeRC10SphereTreeRC8t4VectoriiR8t4VectorT5` | 448 | MATCH |
| `intersect/tree` | `isSphereCollision__C10SphereTreeRC8t4VectorfT1iiR8t4VectorT6` | 648 | MATCH |
| `intersect/tree` | `isBoxCollision__C10SphereTreeRC8t3VectorT1RC8t4VectoriiR8t4VectorT6` | 488 | MATCH |
| `intersect/tree` | `checkPlaneCollision__10SphereTreeRC8t4VectorT1iiR8t4VectorT5` | 552 | MATCH |
| `intersect/tree` | `checkTriCollision__10SphereTreeRC8t4VectorT1T1T1T1iiR8t4VectorT8` | 1528 | MATCH |
| `intersect/tree` | `populateSortAxis__10SphereTreeRC8t4Vector` | 208 | MATCH |
| `intersect/tree` | `isSphereInsideTri__C10SphereTreeRC8t4VectorT1T1T1f` | 48 | MATCH |
| `intersect/tree` | `GetCenter__C10SphereTree` | 8 | MATCH |
| `intersect/tree` | `GetInvMomentOfInertia__C10SphereTree` | 16 | MATCH |
| `intersect/tree` | `GetMomentOfInertia__C10SphereTree` | 16 | MATCH |
| `intersect/tree` | `GetCenterOfMass__C10SphereTree` | 16 | MATCH |
| `intersect/tree` | `_$_18SphereTreeBufCache` | 40 | MATCH |
| `intersect/tree` | `func_0020FFA0__FRC8t4Vectorf` | 48 | MATCH |
| `intersect/tree` | `func_0020FFD0__FPv` | 104 | MATCH |
| `intersect/treedef` | `func_00210038__FRC8t3VectorT0T0T0f` | 184 | MATCH |
| `intersect/treedef` | `gIsPointInsideTri__FRC8t4VectorT0T0T0f` | 56 | MATCH |
| `intersect/treedef` | `gIsBoxSphereInt__FRC8t3VectorT0RC8t4VectorfR8t4VectorT4Rf` | 920 | MATCH |
| `intersect/treedef` | `_GLOBAL_$I$func_00210038__FRC8t3VectorT0T0T0f` | 192 | MATCH |
| `bx/blockman` | `__9cBlockMan` | 24 | MATCH |
| `bx/blockman` | `init__9cBlockManiPC14tBlockPoolDesc` | 488 | MATCH |
| `bx/blockman` | `func_00210780__9cBlockMan` | 72 | MATCH |
| `bx/blockman` | `MemPool_Alloc` | 120 | MATCH |
| `bx/blockman` | `func_00210840` | 128 | MATCH |
| `bx/blockman` | `func_002108C0` | 104 | MATCH |
| `bx/blockman` | `_GLOBAL_$I$__9cBlockMan` | 16 | MATCH |
| `bx/blockman` | `func_00210938__FPv` | 104 | MATCH |
| `bx/bxutil` | `BXsrand__FUi` | 16 | MATCH |
| `bx/bxutil` | `BXrand__Fv` | 32 | MATCH |
| `bx/bxutil` | `func_002109D0__FUi` | 16 | MATCH |
| `bx/bxutil` | `func_002109E0__Fv` | 32 | MATCH |
| `bx/bxutil` | `AIfrand__Fff` | 104 | MATCH |
| `bx/bxutil` | `AIrangernd__Fff` | 80 | MATCH |
| `bx/bxutil` | `func_00210AB8__FP14cBxReplayFrame` | 16 | MATCH |
| `bx/bxutil` | `func_00210AC8__FP14cBxReplayFrame` | 16 | MATCH |
| `bx/bxutil` | `func_00210AD8__Fv` | 472 | MATCH |
| `bx/bxutil` | `_GLOBAL_$I$BXsrand__FUi` | 48 | MATCH |
| `util/bxps2memcard` | `__11cPS2MemCard` | 40 | MATCH |
| `util/bxps2memcard` | `_$_11cPS2MemCard` | 104 | MATCH |
| `util/bxps2memcard` | `Init__11cPS2MemCard` | 360 | MATCH |
| `util/bxps2memcard` | `func_00210ED8__11cPS2MemCardi` | 104 | MATCH |
| `util/bxps2memcard` | `func_00210F40__11cPS2MemCardi` | 16 | MATCH |
| `util/bxps2memcard` | `GetDir__11cPS2MemCard` | 48 | MATCH |
| `util/bxps2memcard` | `StartGetSaveDir__11cPS2MemCard` | 176 | MATCH |
| `util/bxps2memcard` | `GetNumFiles__11cPS2MemCard` | 120 | MATCH |
| `util/bxps2memcard` | `RequestDeleteSlot__11cPS2MemCardi` | 64 | MATCH |
| `util/bxps2memcard` | `StartDeleteLookup__11cPS2MemCard` | 160 | MATCH |
| `util/bxps2memcard` | `Format__11cPS2MemCard` | 48 | MATCH |
| `util/bxps2memcard` | `StartFormat__11cPS2MemCard` | 88 | MATCH |
| `util/bxps2memcard` | `DeleteFileSlot__11cPS2MemCardi` | 64 | MATCH |
| `util/bxps2memcard` | `GetDataSize__11cPS2MemCard` | 8 | MATCH |
| `util/bxps2memcard` | `StartDeleteIcon__11cPS2MemCard` | 104 | MATCH |
| `util/bxps2memcard` | `CheckDevice__11cPS2MemCard` | 8 | MATCH |
| `util/bxps2memcard` | `ClearCardChanged__11cPS2MemCard` | 48 | MATCH |
| `util/bxps2memcard` | `CreateFileSlot__11cPS2MemCardi` | 120 | MATCH |
| `util/bxps2memcard` | `WriteData__11cPS2MemCardPci` | 32 | MATCH |
| `util/bxps2memcard` | `IsWriteWaiting__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `SetWriteFailed__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `SetWriteClose__11cPS2MemCard` | 8 | MATCH |
| `util/bxps2memcard` | `StartFileSlotRead__11cPS2MemCardi` | 112 | MATCH |
| `util/bxps2memcard` | `ReadData__11cPS2MemCardPci` | 32 | MATCH |
| `util/bxps2memcard` | `IsReadWaiting__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `SetReadFailed__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `SetReadClose__11cPS2MemCard` | 8 | MATCH |
| `util/bxps2memcard` | `SetState__11cPS2MemCardi` | 1976 | MATCH |
| `util/bxps2memcard` | `StartGetInfo__11cPS2MemCardi` | 112 | 92.5% |
| `util/bxps2memcard` | `IsBusy__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `GetResult__11cPS2MemCardi` | 104 | MATCH |
| `util/bxps2memcard` | `ClearDeviceInfo__11cPS2MemCard` | 40 | MATCH |
| `util/bxps2memcard` | `ClearFiles__11cPS2MemCard` | 88 | MATCH |
| `util/bxps2memcard` | `ClearDirEntry__11cPS2MemCard` | 16 | MATCH |
| `util/bxps2memcard` | `func_00211DA0__11cPS2MemCard` | 32 | MATCH |
| `util/bxps2memcard` | `IsInvalid__11cPS2MemCardi` | 40 | MATCH |
| `util/bxps2memcard` | `GetFreeSpace__11cPS2MemCardi` | 32 | MATCH |
| `util/bxps2memcard` | `IsAvailable__11cPS2MemCardi` | 120 | MATCH |
| `util/bxps2memcard` | `func_00211E80__11cPS2MemCardi` | 64 | MATCH |
| `util/bxps2memcard` | `IsFormatted__11cPS2MemCardi` | 32 | MATCH |
| `util/bxps2memcard` | `CardChanged__11cPS2MemCardi` | 32 | MATCH |
| `util/bxps2memcard` | `GetStatus__11cPS2MemCardiPUs` | 392 | 95.5% |
| `util/bxps2memcard` | `func_00212088__11cPS2MemCard` | 88 | MATCH |
| `util/bxps2memcard` | `GetFileSlotName__11cPS2MemCardiPc` | 48 | MATCH |
| `util/bxps2memcard` | `GetTitleString__11cPS2MemCardiPUs` | 344 | 82.7% |
| `util/bxps2memcard` | `SetTitleString__11cPS2MemCardPCc` | 64 | MATCH |
| `util/bxps2memcard` | `HasFileName__11cPS2MemCardi` | 64 | MATCH |
| `util/bxps2memcard` | `SetBrokenFile__11cPS2MemCardi` | 120 | MATCH |
| `util/bxps2memcard` | `IsFileSlotBroken__11cPS2MemCardi` | 40 | MATCH |
| `util/bxps2memcard` | `IsFileSlotDisabled__11cPS2MemCardi` | 40 | MATCH |
| `util/bxps2memcard` | `Update__11cPS2MemCard` | 2976 | 99.2% |
| `util/bxps2memcard` | `DisableFullSlots__11cPS2MemCard` | 200 | MATCH |
| `util/bxps2memcard` | `func_00213018__11cPS2MemCardi` | 96 | MATCH |
| `util/bxps2memcard` | `CleanUp__11cPS2MemCard` | 168 | MATCH |
| `util/bxps2memcard` | `IsSystemError__11cPS2MemCardi` | 16 | MATCH |
| `util/bxps2memcard` | `AsciiToShiftJIS__FPvPUsPCUs` | 104 | MATCH |
| `util/bxps2memcard` | `ShiftJISToAscii__FPvPUsPCs` | 104 | MATCH |
| `util/bxps2memcard` | `asciiToShiftJIS__FUc` | 248 | 94.8% |
| `util/bxps2memcard` | `shiftJISToAscii__Fi` | 160 | 88.1% |
| `util/bxps2memcard` | `func_00213398__FPv` | 104 | MATCH |
| `_Unknown/tu_00213400` | `init__7cRandom` | 16 | MATCH |
| `_Unknown/tu_00213400` | `func_00213410__7cRandomP14cBxReplayFrame` | 24 | MATCH |
| `_Unknown/tu_00213400` | `func_00213428__7cRandomP14cBxReplayFrame` | 24 | MATCH |
| `_Unknown/tu_00213400` | `random__7cRandom` | 224 | MATCH |
| `_Unknown/tu_00213400` | `seed__7cRandomUi` | 176 | MATCH |
| `util/huffread` | `HUFF_decompress__FPUcT0` | 3216 | 100.0% |
| `util/huffread` | `HUFF_about` | 312 | MATCH |
| `util/huffread` | `ggetm__FPCvi` | 56 | MATCH |
| `util/huffread` | `HUFF_is` | 176 | MATCH |
| `util/huffread` | `HUFF_size` | 80 | MATCH |
| `util/huffread` | `HUFF_decode` | 32 | MATCH |
| `util/huffwrite` | `HUFF_deltabytes__FPUcT0i` | 64 | MATCH |
| `util/huffwrite` | `HUFF_writebits__FP17HuffEncodeContextP13HUFFMemStructUiUi` | 232 | MATCH |
| `util/huffwrite` | `HUFF_treechase__FP17HuffEncodeContextUiUi` | 112 | MATCH |
| `util/huffwrite` | `HUFF_maketree__FP17HuffEncodeContext` | 496 | MATCH |
| `util/huffwrite` | `HUFF_minrep__FP17HuffEncodeContextUiUi` | 272 | MATCH |
| `util/huffwrite` | `HUFF_writenum__FP17HuffEncodeContextP13HUFFMemStructUi` | 432 | MATCH |
| `util/huffwrite` | `HUFF_writeexp__FP17HuffEncodeContextP13HUFFMemStructUi` | 120 | MATCH |
| `util/huffwrite` | `HUFF_writecode__FP17HuffEncodeContextP13HUFFMemStructUi` | 48 | MATCH |
| `util/huffwrite` | `HUFF_init__FP17HuffEncodeContext` | 368 | MATCH |
| `util/huffwrite` | `HUFF_analysis__FP17HuffEncodeContextUiUi` | 3104 | MATCH |
| `util/huffwrite` | `HUFF_pack__FP17HuffEncodeContextP13HUFFMemStructUi` | 1320 | MATCH |
| `util/huffwrite` | `HUFF_packfile__FP17HuffEncodeContextP13HUFFMemStructT1ii` | 416 | MATCH |
| `util/huffwrite` | `HUFF_encode` | 296 | MATCH |
| `render/dmautil` | `func_00216160__Fv` | 56 | MATCH |
| `render/dmautil` | `sendGifDma__FPvii` | 200 | MATCH |
| `render/dmautil` | `sendVif0Dma__FUiii` | 192 | MATCH |
| `render/dmautil` | `dmaSendVif1Normal__FUiii` | 192 | MATCH |
| `render/dmautil` | `dmaRecvVif1Normal__FUiii` | 192 | MATCH |
| `render/dmautil` | `dmaToScratchpad__FPvT0ii` | 160 | MATCH |
| `render/dmautil` | `dmaFromScratchpad__FPvT0ii` | 160 | MATCH |
| `render/dmautil` | `sendVif1Chain__FPvi` | 208 | MATCH |
| `render/dmautil` | `func_002166B0__FPvi` | 208 | MATCH |
| `render/dmautil` | `setDmaEnable__Fi` | 88 | MATCH |
| `main/loadmodules` | `__11cLoadModule` | 24 | MATCH |
| `main/loadmodules` | `_$_11cLoadModule` | 40 | MATCH |
| `main/loadmodules` | `func_00216818__11cLoadModule` | 88 | MATCH |
| `main/loadmodules` | `func_00216870__11cLoadModule` | 88 | MATCH |
| `main/loadmodules` | `func_002168C8__11cLoadModule` | 48 | MATCH |
| `main/loadmodules` | `func_002168F8__11cLoadModule` | 8 | MATCH |
| `main/loadmodules` | `__14cUnknown216900` | 440 | 76.3% |
| `main/loadmodules` | `_$_14cUnknown216900` | 96 | MATCH |
| `main/loadmodules` | `func_00216B18__14cUnknown216900` | 824 | 99.2% |
| `main/loadmodules` | `func_002168F8__14cUnknown216900` | 56 | MATCH |
| `main/loadmodules` | `func_00216E88__14cUnknown216900f` | 368 | MATCH |
| `main/loadmodules` | `__14cUnknown216FF8` | 256 | MATCH |
| `main/loadmodules` | `_$_14cUnknown216FF8` | 24 | MATCH |
| `main/loadmodules` | `func_00217110__14cUnknown216FF8` | 160 | MATCH |
| `main/loadmodules` | `__14cUnknown2171B0i` | 608 | MATCH |
| `main/loadmodules` | `_$_14cUnknown2171B0` | 88 | MATCH |
| `main/loadmodules` | `func_00216B18__14cUnknown2171B0` | 208 | MATCH |
| `main/loadmodules` | `func_002168F8__14cUnknown2171B0` | 56 | MATCH |
| `main/loadmodules` | `func_00217110__14cUnknown2171B0` | 168 | MATCH |
| `main/loadmodules` | `__14cUnknown217618i` | 320 | MATCH |
| `main/loadmodules` | `_$_14cUnknown217618` | 24 | MATCH |
| `main/loadmodules` | `func_00217110__14cUnknown217618` | 160 | MATCH |
| `main/loadmodules` | `func_00217810__14cUnknown295E90` | 16 | MATCH |
| `main/loadmodules` | `func_00217820__14cUnknown295E90` | 16 | MATCH |
| `main/loadmodules` | `func_00217830__14cUnknown295E90i` | 16 | MATCH |
| `main/loadmodules` | `func_00217840__14cUnknown295E90ii` | 32 | MATCH |
| `main/loadmodules` | `func_00217860__14cUnknown295E90i` | 16 | MATCH |
| `main/loadmodules` | `func_00217870__14cUnknown295E90i` | 16 | MATCH |
| `main/loadmodules` | `func_00217880__14cUnknown295E90ffff` | 80 | MATCH |
| `main/loadmodules` | `func_002178D0__14cUnknown295E90` | 16 | MATCH |
| `main/loadmodules` | `func_002178E0__FPv` | 104 | MATCH |
| `_Unknown/tu_00217948` | `func_00217948__C5tPose` | 200 | MATCH |
| `_Unknown/tu_00217948` | `__5tPoseRC8t4Matrix` | 552 | MATCH |
| `_Unknown/tu_00217948` | `rotateto__5tquatRC8t4VectorT1` | 400 | MATCH |
| `_Unknown/tu_00217948` | `prerotateto__5tquatRC8t4VectorT1` | 400 | MATCH |
| `_Unknown/tu_00217948` | `func_00217F58__FRC5tquatT0f` | 464 | MATCH |
| `_Unknown/tu_00217948` | `func_00218128__FfPfT1` | 280 | MATCH |
| `_Unknown/tu_00217948` | `func_00218240__Ff` | 232 | MATCH |
| `_Unknown/tu_00217948` | `func_00218328__Ff` | 232 | MATCH |
| `_Unknown/tu_00217948` | `fASin__Q22EA4Mathf` | 256 | MATCH |
| `_Unknown/tu_00217948` | `fATan__Q22EA4Mathf` | 304 | MATCH |
| `_Unknown/tu_00217948` | `func_00218640__FRC5tquatT0` | 208 | MATCH |
| `_Unknown/tu_00218710` | `func_00218710__C15tAIUnknownRef80fP6t4vectT2` | 304 | MATCH |
| `_Unknown/tu_00218710` | `func_00218840__14cUnknown2514C0i` | 88 | MATCH |
| `_Unknown/tu_00218710` | `func_00218898__14cUnknown2514C0` | 64 | MATCH |
| `_Unknown/tu_00218710` | `func_002188D8__14cUnknown2514C0f` | 144 | MATCH |
| `_Unknown/tu_00218710` | `func_00218968__14cUnknown2514C0f` | 152 | MATCH |
| `_Unknown/tu_00218710` | `func_00218A00__14cUnknown2514C0P6t4vectT1f` | 208 | MATCH |
| `_Unknown/tu_00218710` | `func_00218AD0__14cUnknown2514C0` | 136 | MATCH |
| `_Unknown/tu_00218710` | `func_00218B58__14cUnknown2514C0PC14tUnknown1FA108` | 528 | MATCH |
| `_Unknown/tu_00218710` | `func_00218D68__14cUnknown2514C0` | 152 | MATCH |
| `_Unknown/tu_00218710` | `func_00218E00__14cUnknown2514C0P14cBxReplayFrame` | 120 | MATCH |
| `_Unknown/tu_00218710` | `func_00218E78__14cUnknown2514C0P14cBxReplayFrame` | 136 | MATCH |
| `_Unknown/tu_00218710` | `func_00218F00__C15tAIUnknownRef80` | 128 | MATCH |
| `_Unknown/tu_00218710` | `func_00218F80__14cUnknown295E90ii` | 32 | MATCH |
| `_Unknown/tu_00218710` | `func_00218FA0__14cUnknown295E90i` | 16 | MATCH |
| `_Unknown/tu_00218710` | `func_00218FB0__14cUnknown295E90iPC9tBxVertexi` | 16 | MATCH |
| `_Unknown/tu_00218FC0` | `RebaseChainRefs__FPUl` | 168 | MATCH |
| `_Unknown/tu_00218FC0` | `func_00219068__FPUlii` | 320 | MATCH |
| `bx/asyncbigfile` | `__14cUnknown23BB70` | 40 | MATCH |
| `bx/asyncbigfile` | `_$_14cUnknown23BB70` | 88 | MATCH |
| `bx/asyncbigfile` | `func_00219228__14cUnknown23BB70` | 56 | MATCH |
| `bx/asyncbigfile` | `func_00219260__14cUnknown23BB70PCci` | 120 | MATCH |
| `bx/asyncbigfile` | `func_002192D8__14cUnknown23BB70` | 80 | MATCH |
| `bx/asyncbigfile` | `__13cAsyncBigFile` | 40 | MATCH |
| `bx/asyncbigfile` | `_$_13cAsyncBigFile` | 40 | MATCH |
| `bx/asyncbigfile` | `func_00219378__Fv` | 24 | MATCH |
| `bx/asyncbigfile` | `func_00219390__FiiP13cAsyncBigFile` | 72 | 83.3% |
| `bx/asyncbigfile` | `func_002193D8__FiiP13cAsyncBigFile` | 16 | MATCH |
| `bx/asyncbigfile` | `func_002193E8__13cAsyncBigFilePCci` | 8 | MATCH |
| `bx/asyncbigfile` | `func_002193F0__13cAsyncBigFilePCci` | 8 | MATCH |
| `bx/asyncbigfile` | `func_002193F8__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_00219400__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_00219408__Fi` | 288 | MATCH |
| `bx/asyncbigfile` | `func_00219528__13cAsyncBigFile` | 248 | MATCH |
| `bx/asyncbigfile` | `func_00219620__13cAsyncBigFilePcPCc` | 64 | MATCH |
| `bx/asyncbigfile` | `func_00219660__13cAsyncBigFile` | 64 | MATCH |
| `bx/asyncbigfile` | `func_002196A0__13cAsyncBigFilePCciii` | 336 | 96.8% |
| `bx/asyncbigfile` | `func_002197F0__13cAsyncBigFilei` | 40 | MATCH |
| `bx/asyncbigfile` | `func_00219818__13cAsyncBigFileii` | 680 | MATCH |
| `bx/asyncbigfile` | `func_00219AC0__13cAsyncBigFileiiPCc` | 656 | MATCH |
| `bx/asyncbigfile` | `func_00219D50__13cAsyncBigFilei` | 224 | MATCH |
| `bx/asyncbigfile` | `__14cMemoryBigFile` | 56 | MATCH |
| `bx/asyncbigfile` | `_$_14cMemoryBigFile` | 72 | MATCH |
| `bx/asyncbigfile` | `func_00219620__14cMemoryBigFilePcPCc` | 32 | MATCH |
| `bx/asyncbigfile` | `func_002193E8__14cMemoryBigFilePCci` | 56 | MATCH |
| `bx/asyncbigfile` | `func_002193F8__14cMemoryBigFile` | 56 | MATCH |
| `bx/asyncbigfile` | `func_00219D50__14cMemoryBigFilei` | 112 | MATCH |
| `bx/asyncbigfile` | `func_00219528__14cMemoryBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_002197F0__14cMemoryBigFilei` | 8 | MATCH |
| `bx/asyncbigfile` | `func_00219818__14cMemoryBigFileii` | 408 | MATCH |
| `bx/asyncbigfile` | `func_0021A158__13cAsyncBigFile` | 16 | MATCH |
| `bx/asyncbigfile` | `func_0021A168__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_0021A170__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_0021A178__13cAsyncBigFile` | 16 | MATCH |
| `bx/asyncbigfile` | `func_0021A188__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_0021A190__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_0021A198__13cAsyncBigFile` | 8 | MATCH |
| `bx/asyncbigfile` | `func_0021A1A0__FPv` | 104 | MATCH |
| `bx/asyncbigfile` | `func_0021A208__FPv` | 104 | MATCH |
| `_Unknown/tu_0021A270` | `func_0021A270` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0021A2C8` | `func_0021A2C8` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0021A320` | `func_0021A320` | 88 | MATCH (compiled as `_GLOBAL_$I$*`) |
| `_Unknown/tu_0021A378` | `__9cMdrModel` | 32 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A398__9cMdrModelPCciT1` | 456 | 93.9% |
| `_Unknown/tu_0021A378` | `func_0021A560__9cMdrModelPCvi` | 248 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A658__9cMdrModel` | 192 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A718__9cMdrModel` | 64 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A758__9cMdrModelPC15tInstanceRecordPC8t4Matrix` | 144 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A7E8__9cMdrModelPC15tInstanceRecordPC8t4Matrix` | 136 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A870__FP13tMdrModelFile` | 144 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A900__FP13tMdrModelFilei` | 80 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A950__FP8tMdrMesh` | 72 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021A998__FP8tMdrMesh` | 112 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021AA08__FP12tMdrMeshData` | 80 | MATCH |
| `_Unknown/tu_0021A378` | `func_0021AA58__FP12tMdrMeshData` | 64 | MATCH |
| `_Unknown/tu_0021AA98` | `func_0021AA98__12cAIUnknown24` | 2440 | 88.4% |
| `_Unknown/tu_0021AA98` | `func_0021B420__12cAIUnknown24` | 8 | MATCH |
| `_Unknown/tu_0021B428` | `func_0021B428` | 136 | 0.0% |
| `_Unknown/tu_0021B428` | `func_0021B4B0` | 16 | MATCH |
| `_Unknown/tu_0021B428` | `func_0021B4C0` | 16 | MATCH |
| `_Unknown/tu_0021B428` | `func_0021B4D0` | 16 | MATCH |
| `_Unknown/tu_0021B428` | `func_0021B4E0` | 16 | MATCH |
| `_Unknown/tu_0021B428` | `func_0021B4F0` | 184 | 96.3% |
| `_Unknown/tu_0021B5A8` | `func_0021B5A8__14cUnknown346480` | 136 | MATCH |
| `_Unknown/tu_0021B5A8` | `func_0021B630__14cUnknown346480` | 136 | MATCH |
| `_Unknown/tu_0021B5A8` | `func_0021B6B8__14cUnknown346480PC8t4Matrix` | 96 | MATCH |
| `_Unknown/tu_0021B5A8` | `func_0021B718__14cUnknown346480P8t4Vector` | 192 | 53.5% |
| `_Unknown/tu_0021B5A8` | `func_0021B7D8__14cUnknown346480` | 16 | MATCH |
| `_Unknown/tu_0021B5A8` | `_GLOBAL_$D$func_0021B5A8__14cUnknown346480` | 16 | MATCH |
| `_Unknown/tu_0021B5A8` | `_GLOBAL_$I$func_0021B5A8__14cUnknown346480` | 8 | MATCH |
| `_Unknown/tu_0021B5A8` | `_$_14cUnknown346480` | 32 | MATCH |
| `_Unknown/tu_0021B5A8` | `func_0021B820__FPv` | 104 | MATCH |
| `intersect/worldboarder` | `__13cWorldBoarderP18cBoarderSphereTreeb` | 192 | MATCH |
| `intersect/worldboarder` | `func_0021B948__13cWorldBoarderRC8t4Vectorf` | 80 | MATCH |
| `intersect/worldboarder` | `Transform__13cWorldBoarderRC8t4Matrix` | 96 | MATCH |
| `intersect/worldboarder` | `UnTransform__13cWorldBoarder` | 16 | MATCH |
| `intersect/worldboarder` | `IsTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf` | 208 | MATCH |
| `intersect/worldboarder` | `Is2SidedTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf` | 176 | MATCH |
| `intersect/worldboarder` | `IsSphTreeInt__C13cWorldBoarderP12bxSphereTreeP8t4VectorT2Pf` | 184 | MATCH |
| `intersect/worldboarder` | `IsBoxInt__C13cWorldBoarderRC8t3VectorT1P8t4VectorT3Pf` | 176 | MATCH |
| `intersect/worldboarder` | `GetIdealParam__C13cWorldBoarder` | 48 | MATCH |
| `intersect/worldboarder` | `func_0021BD20__13cWorldBoarderi` | 8 | MATCH |
| `intersect/worldboarder` | `func_0021BD28__13cWorldBoarderRC8t4Vector` | 24 | MATCH |
| `intersect/worldboarder` | `_$_13cWorldBoarder` | 96 | MATCH |
| `intersect/worldboarder` | `func_0021BDA0__13cWorldBoarder` | 8 | MATCH |
| `intersect/worldboarder` | `func_0021BDA8__FPv` | 104 | MATCH |
| `_Unknown/tu_0021BE10` | `func_0021BE10` | 2104 | 47.0% |
| `_Unknown/tu_0021BE10` | `func_0021C648` | 8 | MATCH |
| `_Unknown/tu_0021BE10` | `func_0021C650` | 800 | 75.5% |
| `_Unknown/tu_0021BE10` | `func_0021C970` | 2400 | 80.1% |
| `_Unknown/tu_0021BE10` | `func_0021D2D0` | 320 | MATCH |
| `_Unknown/tu_0021BE10` | `func_0021D410__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2` | 1832 | 73.9% |
| `intersect/aifwddiff` | `__8cBxCache` | 40 | MATCH |
| `intersect/aifwddiff` | `_$_8cBxCache` | 88 | MATCH |
| `intersect/aifwddiff` | `func_0021DBB8__8cBxCacheii` | 240 | MATCH |
| `intersect/aifwddiff` | `func_0021DCA8__8cBxCache` | 88 | MATCH |
| `intersect/aifwddiff` | `func_0021DD00__8cBxCache` | 64 | MATCH |
| `intersect/aifwddiff` | `func_0021DD40__8cBxCache` | 144 | MATCH |
| `intersect/aifwddiff` | `func_0021DDD0__8cBxCachei` | 72 | MATCH |
| `intersect/aifwddiff` | `__15cAIFwdDiffCache` | 56 | MATCH |
| `intersect/aifwddiff` | `_$_15cAIFwdDiffCache` | 24 | MATCH |
| `intersect/aifwddiff` | `func_0021DE68__15cAIFwdDiffCachei` | 88 | MATCH |
| `intersect/aifwddiff` | `func_0021DEC0__15cAIFwdDiffCachePC12tPatchRecordPP10tAIFwdDiff` | 216 | MATCH |
| `intersect/aifwddiff` | `func_0021DF98__15cAIFwdDiffCacheP10tAIFwdDiff` | 104 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021E000__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP8tIntHint` | 2088 | 85.5% |
| `_Unknown/tu_0021E000` | `func_0021E828__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo` | 1264 | 79.8% |
| `_Unknown/tu_0021E000` | `func_0021ED18__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord` | 2384 | 60.5% |
| `_Unknown/tu_0021E000` | `func_0021F668__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo` | 200 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F730__17cObjUnknown346488i` | 32 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F750__15cAIFwdDiffCache` | 32 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F770__15cAIFwdDiffCache` | 8 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F778__8cBxCache` | 8 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F780__8cBxCache` | 8 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F788__FRC8t4MatrixRC8t4Vector` | 64 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F7C8__FRC8t4Vectorf` | 48 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F7F8__FPv` | 104 | MATCH |
| `_Unknown/tu_0021E000` | `func_0021F860__FPv` | 104 | MATCH |
| `intersect/worldinttypes` | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordR8t4VectorT2RfP8tIntHint` | 2952 | 98.4% |
| `intersect/worldinttypes` | `IsMeshInt__19cWorldIntersectTypePC14tPolyModelMeshbP8t4VectorT3Pf` | 440 | MATCH |
| `intersect/worldinttypes` | `func_00220608__17cObjUnknown346488PC12tPatchRecordPP10tAIFwdDiff` | 8 | MATCH |
| `intersect/worldline` | `__10cWorldLineRC8t4VectorT1f13tIntPrecision` | 360 | MATCH |
| `intersect/worldline` | `Transform__10cWorldLineRC8t4Matrix` | 136 | MATCH |
| `intersect/worldline` | `UnTransform__10cWorldLine` | 24 | MATCH |
| `intersect/worldline` | `IsTriInt__C10cWorldLineRC8t4VectorT1T1T1R8t4VectorT5Rf` | 296 | MATCH |
| `intersect/worldline` | `Is2SidedTriInt__C10cWorldLineRC8t4VectorT1T1T1R8t4VectorT5Rf` | 296 | MATCH |
| `intersect/worldline` | `IsSphTreeInt__C10cWorldLineP12bxSphereTreeP8t4VectorT2Pf` | 8 | MATCH |
| `intersect/worldline` | `IsBoxInt__C10cWorldLineRC8t3VectorT1P8t4VectorT3Pf` | 744 | 98.2% |
| `intersect/worldline` | `IntersectSubPatch__C10cWorldLinePC12tPatchRecordffR8t4VectorT4Rf` | 3184 | 98.1% |
| `intersect/worldline` | `GetIdealParam__C10cWorldLine` | 8 | MATCH |
| `intersect/worldline` | `func_002219D0__10cWorldLineRC8t4Vectorf` | 8 | MATCH |
| `intersect/worldline` | `func_002219D8__FRC8t4Vectorf` | 48 | MATCH |
| `_Unknown/tu_00221A08` | `__14cUnknown25EC60` | 40 | MATCH |
| `_Unknown/tu_00221A08` | `func_00221A30__14cUnknown25EC60` | 48 | MATCH |
| `_Unknown/tu_00221A08` | `func_00221A60__14cUnknown25EC60i` | 24 | MATCH |
| `_Unknown/tu_00221A08` | `func_00221A78__14cUnknown25EC60P10tPS2TGroup` | 32 | MATCH |
| `_Unknown/tu_00221A08` | `__17cObjUnknown346488` | 144 | MATCH |
| `_Unknown/tu_00221A08` | `_$_17cObjUnknown346488` | 96 | MATCH |
| `_Unknown/tu_00221A08` | `func_00221B88` | 1512 | 92.3% |
| `_Unknown/tu_00221A08` | `func_00222170` | 280 | 97.7% |
| `_Unknown/tu_00221A08` | `func_00222288` | 1392 | 81.4% |
| `_Unknown/tu_00221A08` | `func_002227F8__FP17cObjUnknown346488` | 376 | MATCH |
| `_Unknown/tu_00221A08` | `func_00222970__FP17cObjUnknown346488P15tInstanceRecordi` | 72 | MATCH |
| `_Unknown/tu_00221A08` | `func_002229B8__FP17cObjUnknown346488i` | 48 | MATCH |
| `_Unknown/tu_00221A08` | `func_002229E8__FP17cObjUnknown346488i` | 168 | MATCH |
| `_Unknown/tu_00221A08` | `func_00222A90__FP17cObjUnknown346488P10tPS2TGroup` | 432 | MATCH |
| `_Unknown/tu_00221A08` | `func_00222C40__FP17cObjUnknown346488P10tPS2TGroup` | 192 | MATCH |
| `_Unknown/tu_00221A08` | `func_00222D00__FP17cObjUnknown346488P10tPS2TGroup` | 408 | MATCH |
| `_Unknown/tu_00221A08` | `func_00222E98__FP17cObjUnknown346488PC8t4Vectori` | 448 | 83.3% |
| `_Unknown/tu_00221A08` | `func_00223058` | 512 | 81.0% |
| `_Unknown/tu_00221A08` | `func_00223258__FP17cObjUnknown346488PCc` | 200 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223320__FP17cObjUnknown346488PCc` | 40 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223348__Fv` | 8 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223350__FP16cAIUnknownRefMani` | 24 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223368__FP16cAIUnknownRefMani` | 24 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223380__FP17cObjUnknown346488PCc` | 208 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223450__FP17cObjUnknown346488PCc` | 224 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223530__17cObjUnknown346488RC8t4VectorPiT2` | 136 | 96.4% |
| `_Unknown/tu_00221A08` | `func_002235B8__17cObjUnknown346488ii` | 304 | MATCH |
| `_Unknown/tu_00221A08` | `func_002236E8__17cObjUnknown346488G11tInstanceId` | 96 | 91.7% |
| `_Unknown/tu_00221A08` | `func_00223748` | 72 | 88.6% |
| `_Unknown/tu_00221A08` | `func_00223790__FP17cObjUnknown346488iii` | 104 | MATCH |
| `_Unknown/tu_00221A08` | `func_002237F8__FP17cObjUnknown346488G11tInstanceId` | 120 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223870__FP17cObjUnknown346488PC11tInstanceId` | 72 | MATCH |
| `_Unknown/tu_00221A08` | `func_002238B8__FP16cAIUnknownRefManPi` | 72 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223900__17cObjUnknown346488PC10tPS2TGroupff` | 280 | MATCH |
| `_Unknown/tu_00221A08` | `_GLOBAL_$D$__14cUnknown25EC60` | 16 | MATCH |
| `_Unknown/tu_00221A08` | `_GLOBAL_$I$__14cUnknown25EC60` | 96 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223A88__17cObjUnknown346488i` | 32 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223AA8__17cObjUnknown346488P10tPS2TGroup` | 8 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223AB0__17cObjUnknown346488` | 8 | MATCH |
| `_Unknown/tu_00221A08` | `_$_18tPolyModelMeshList` | 32 | MATCH |
| `_Unknown/tu_00221A08` | `_$_15tSphereTreeList` | 32 | MATCH |
| `_Unknown/tu_00221A08` | `_$_14cUnknown25EC60` | 32 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223B18` | 40 | MATCH (compiled as `_$_18SphereTreeBufCache`) |
| `_Unknown/tu_00221A08` | `func_00223B40__FPv` | 104 | MATCH |
| `_Unknown/tu_00221A08` | `func_00223BA8__FPv` | 104 | MATCH |
| `intersect/worldsphere` | `func_00223C10__FPCce` | 56 | 71.4% |
| `intersect/worldsphere` | `__12cWorldSphereRC8t4Vectorf` | 152 | MATCH |
| `intersect/worldsphere` | `Transform__12cWorldSphereRC8t4Matrix` | 80 | MATCH |
| `intersect/worldsphere` | `UnTransform__12cWorldSphere` | 16 | MATCH |
| `intersect/worldsphere` | `IsTriInt__C12cWorldSphereRC8t4VectorT1T1T1R8t4VectorT5Rf` | 288 | MATCH |
| `intersect/worldsphere` | `Is2SidedTriInt__C12cWorldSphereRC8t4VectorT1T1T1R8t4VectorT5Rf` | 384 | MATCH |
| `intersect/worldsphere` | `IsSphTreeInt__C12cWorldSphereP12bxSphereTreeP8t4VectorT2Pf` | 184 | MATCH |
| `intersect/worldsphere` | `IsBoxInt__C12cWorldSphereRC8t3VectorT1P8t4VectorT3Pf` | 48 | MATCH |
| `intersect/worldsphere` | `GetIdealParam__C12cWorldSphere` | 40 | MATCH |
| `intersect/worldsphere` | `func_002240F0__12cWorldSphere` | 8 | MATCH |
| `intersect/worldsphere` | `func_002240F8__12cWorldSphereRC8t4Vectorf` | 8 | MATCH |
| `intersect/worldsphere` | `func_00224100__FRC8t4Vectorf` | 48 | MATCH |
| `intersect/worldsphtree` | `__13cWorldSphTreeP12bxSphereTreeb` | 200 | MATCH |
| `intersect/worldsphtree` | `Transform__13cWorldSphTreeRC8t4Matrix` | 96 | MATCH |
| `intersect/worldsphtree` | `UnTransform__13cWorldSphTree` | 16 | MATCH |
| `intersect/worldsphtree` | `IsTriInt__C13cWorldSphTreeRC8t4VectorT1T1T1R8t4VectorT5Rf` | 176 | MATCH |
| `intersect/worldsphtree` | `Is2SidedTriInt__C13cWorldSphTreeRC8t4VectorT1T1T1R8t4VectorT5Rf` | 176 | MATCH |
| `intersect/worldsphtree` | `IsSphTreeInt__C13cWorldSphTreeP12bxSphereTreeP8t4VectorT2Pf` | 176 | MATCH |
| `intersect/worldsphtree` | `IsBoxInt__C13cWorldSphTreeRC8t3VectorT1P8t4VectorT3Pf` | 176 | MATCH |
| `intersect/worldsphtree` | `GetIdealParam__C13cWorldSphTree` | 56 | MATCH |
| `intersect/worldsphtree` | `_$_13cWorldSphTree` | 96 | MATCH |
| `intersect/worldsphtree` | `func_002245C0__13cWorldSphTree` | 8 | MATCH |
| `intersect/worldsphtree` | `func_002245C8__13cWorldSphTreeRC8t4Vectorf` | 8 | MATCH |
| `intersect/worldsphtree` | `func_002245D0__FPv` | 104 | MATCH |
| `snd/cmn/ssysinit` | `SNDSYSI_init` | 776 | MATCH |
| `snd/cmn/ssysinit` | `SNDSYS_restore` | 224 | MATCH |
| `snd/cmn/ssysinit` | `SNDSYS_getopts` | 408 | MATCH |
| `snd/cmn/ssysinit` | `SNDSYS_setopts` | 256 | MATCH |
| `snd/cmn/ssysreal` | `SNDSYS_inited` | 16 | MATCH |
| `snd/cmn/ssysreal` | `SNDSYS_vectortoreal` | 80 | MATCH |
| `snd/cmn/ssysreal` | `SNDREAL_systemtask` | 32 | MATCH |
| `snd/cmn/ssysreal` | `func_00224D38` | 8 | MATCH |
| `snd/cmn/sserver` | `SNDSYSI_timerservice` | 240 | 91.0% |
| `snd/cmn/sserver` | `SNDSYSI_100hzserver` | 624 | MATCH |
| `snd/cmn/sserver` | `SNDSYS_leavecritical` | 32 | MATCH |
| `snd/cmn/sserver` | `SNDSYS_entercritical` | 48 | MATCH |
| `snd/cmn/sclnt100` | `SNDSYS_remove100hzclient` | 240 | MATCH |
| `snd/cmn/sclnt100` | `SNDSYS_add100hzclient` | 56 | MATCH |
| `snd/cmn/smemman` | `SNDMEMI_allocz` | 440 | 38.5% |
| `snd/cmn/smemman` | `SNDMEMI_free` | 184 | MATCH |
| `snd/cmn/smemman` | `SNDMEMI_init` | 64 | MATCH |
| `snd/cmn/smemman` | `SNDMEMI_percentused` | 56 | MATCH |
| `snd/cmn/smemman` | `SNDMEMI_constrain` | 48 | MATCH |
| `snd/cmn/sbadd` | `SNDbankadd` | 376 | 96.8% |
| `snd/cmn/sbadd` | `SNDBANKI_userdatacallback` | 232 | MATCH |
| `snd/cmn/sbremove` | `SNDbankremove` | 456 | 95.9% |
| `snd/cmn/sbvalid` | `SNDBANKI_valid` | 80 | MATCH |
| `snd/cmn/sbhdrsze` | `SNDbankheadersize` | 56 | MATCH |
| `snd/cmn/sbhdrcpy` | `SNDbankheadercopy` | 144 | MATCH |
| `snd/cmn/sbnkuse` | `SNDbankinuse` | 192 | MATCH |
| `_Unknown/tu_00225B30` | `SNDBANKI_asyncresolvepatch` | 128 | MATCH |
| `snd/cmn/sbplay` | `SNDBANK_play` | 184 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_releasecallback` | 40 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_framescallback` | 416 | 93.3% |
| `snd/cmn/sst` | `SNDSTRMI_parseheader` | 840 | 95.3% |
| `snd/cmn/sst` | `SNDSTRMI_parsechunk` | 504 | 89.9% |
| `snd/cmn/sst` | `SNDSTRMI_service` | 704 | 94.0% |
| `snd/cmn/sst` | `SNDSTRMI_create` | 616 | 65.7% |
| `snd/cmn/sst` | `SNDSTRM_purge` | 360 | MATCH |
| `snd/cmn/sst` | `SNDSTRM_create` | 32 | MATCH |
| `snd/cmn/sst` | `SNDSTRM_destroy` | 264 | MATCH |
| `snd/cmn/sst` | `SNDSTRM_queuefile` | 336 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_queue` | 376 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_getstreamptr` | 40 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_removerequest` | 288 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_calcdatarate` | 136 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_destroyall` | 56 | MATCH |
| `snd/cmn/sst` | `func_00226FF8` | 88 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_parsedata` | 280 | 90.5% |
| `snd/cmn/sst` | `func_00227168` | 56 | MATCH |
| `snd/cmn/sst` | `SNDSTRMI_isheld` | 248 | 81.3% |
| `snd/cmn/sst` | `SNDSTRMI_numcreated` | 56 | MATCH |
| `snd/cmn/sstovrhd` | `SNDSTRM_overhead` | 88 | MATCH |
| `snd/cmn/sstovrhd` | `SNDSTRM_overheadtap` | 56 | MATCH |
| `snd/cmn/sststat` | `SNDSTRM_status` | 200 | MATCH |
| `snd/cmn/sstrstat` | `SNDSTRM_requeststatus` | 352 | MATCH |
| `snd/cmn/ssthold` | `SNDSTRM_modifyhold` | 120 | MATCH |
| `_Unknown/tu_00227600` | `SNDSTRM_queuerequestid` | 40 | MATCH |
| `_Unknown/tu_00227600` | `SNDSTRM_createtap` | 56 | MATCH |
| `snd/cmn/sstvol` | `SNDSTRM_vol` | 96 | MATCH |
| `snd/cmn/sstautov` | `SNDSTRM_autovol` | 128 | MATCH |
| `snd/cmn/sst3dpos` | `SNDSTRM_setazimuth` | 128 | MATCH |
| `snd/cmn/sstpmult` | `SNDSTRM_pitchmult` | 96 | MATCH |
| `snd/cmn/sstsetgl` | `SNDSTRM_setgreedylevel` | 88 | MATCH |
| `_Unknown/tu_00227878` | `func_00227878` | 664 | MATCH |
| `_Unknown/tu_00227878` | `func_00227B10` | 664 | 72.7% |
| `_Unknown/tu_00227878` | `func_00227DA8` | 344 | MATCH |
| `_Unknown/tu_00227878` | `func_00227F00` | 48 | 82.0% |
| `_Unknown/tu_00227878` | `func_00227F30` | 80 | MATCH |
| `_Unknown/tu_00227878` | `func_00227F80` | 280 | MATCH |
| `_Unknown/tu_00227878` | `func_00228098` | 80 | MATCH |
| `_Unknown/tu_00227878` | `func_002280E8` | 80 | MATCH |
| `_Unknown/tu_00227878` | `func_00228138` | 136 | MATCH |
| `_Unknown/tu_00227878` | `func_002281C0` | 208 | 95.9% |
| `_Unknown/tu_00227878` | `func_00228290` | 56 | MATCH |
| `_Unknown/tu_00227878` | `func_002282C8` | 40 | MATCH |
| `_Unknown/tu_00227878` | `func_002282F0` | 80 | 96.2% |
| `_Unknown/tu_00227878` | `func_00228340` | 56 | MATCH |
| `_Unknown/tu_00227878` | `func_00228378` | 232 | 53.6% |
| `snd/cmn/smasterv` | `SNDmastervol` | 200 | MATCH |
| `snd/cmn/sautovol` | `SNDautovol` | 232 | MATCH |
| `_Unknown/tu_00228610` | `SNDvol` | 224 | MATCH |
| `snd/cmn/svol` | `func_002286F0` | 176 | MATCH |
| `snd/cmn/spitch` | `SNDpitchmult` | 208 | MATCH |
| `snd/cmn/spitch` | `func_00228870` | 168 | MATCH |
| `snd/cmn/sstop` | `SNDstop` | 128 | MATCH |
| `snd/cmn/sstopall` | `SNDstopall` | 120 | MATCH |
| `_Unknown/tu_00228A10` | `SNDover` | 80 | MATCH |
| `snd/cmn/s3dlow` | `SND3dpos` | 232 | 99.6% |
| `snd/cmn/seffect` | `SNDI_fxrestore` | 128 | MATCH |
| `snd/cmn/seffect` | `SNDI_fxbuslevel` | 248 | 99.8% |
| `snd/cmn/splysdef` | `SNDplaysetdef` | 88 | MATCH |
| `_Unknown/tu_00228D18` | `SNDVOICEI_alloc` | 1200 | 92.7% |
| `_Unknown/tu_00228D18` | `SNDVOICEI_free` | 360 | 93.8% |
| `_Unknown/tu_00228D18` | `SNDVOICEI_get` | 88 | MATCH |
| `_Unknown/tu_00228D18` | `SNDVOICEI_isreserved` | 72 | MATCH |
| `_Unknown/tu_00228D18` | `iSNDcalcvol` | 176 | MATCH |
| `_Unknown/tu_00228D18` | `iSNDcalcpitch` | 344 | MATCH |
| `_Unknown/tu_00228D18` | `iSNDdetunetolinear` | 184 | MATCH |
| `_Unknown/tu_00228D18` | `iSNDpatchkey` | 176 | 97.5% |
| `_Unknown/tu_00228D18` | `SNDI_getb` | 144 | 82.5% |
| `_Unknown/tu_00228D18` | `SNDI_parsetimbre` | 1232 | 96.8% |
| `_Unknown/tu_00228D18` | `SNDBANKI_playtimbre` | 1096 | 87.2% |
| `_Unknown/tu_00228D18` | `SNDBANKI_playpatch` | 752 | 78.6% |
| `_Unknown/tu_00228D18` | `SNDBANKI_findfreekey` | 112 | MATCH |
| `_Unknown/tu_00228D18` | `SNDI_patchtohdr` | 808 | 95.3% |
| `_Unknown/tu_00228D18` | `func_0022A770` | 784 | 40.9% |
| `_Unknown/tu_00228D18` | `func_0022AA80` | 88 | MATCH |
| `_Unknown/tu_00228D18` | `func_0022AAD8` | 40 | MATCH |
| `_Unknown/tu_0022AB00` | `iSNDrandom` | 240 | 84.0% |
| `_Unknown/tu_0022AB00` | `func_0022ABF0` | 232 | MATCH |
| `_Unknown/tu_0022AB00` | `func_0022ACD8` | 184 | MATCH |
| `_Unknown/tu_0022AB00` | `func_0022AD90` | 16 | MATCH |
| `_Unknown/tu_0022AB00` | `SNDPLATFORM_outputcaps` | 288 | 85.1% |
| `_Unknown/tu_0022AB00` | `SNDPLATFORM_outputset` | 352 | 75.4% |
| `_Unknown/tu_0022B020` | `func_0022B020` | 64 | 75.0% |
| `_Unknown/tu_0022B020` | `func_0022B060` | 328 | 56.3% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_init` | 1848 | 60.8% |
| `_Unknown/tu_0022B020` | `iSNDserve` | 464 | 79.6% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_stop` | 280 | 98.4% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_setpitch` | 368 | 87.6% |
| `_Unknown/tu_0022B020` | `func_0022BD38` | 344 | 95.6% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_setvol` | 464 | 82.8% |
| `_Unknown/tu_0022B020` | `SNDI_mutexfree` | 24 | 39.2% |
| `_Unknown/tu_0022B020` | `SNDI_mutexunlock` | 112 | 61.2% |
| `_Unknown/tu_0022B020` | `SNDI_mutexalloc` | 80 | 80.1% |
| `_Unknown/tu_0022B020` | `SNDI_mutexlock` | 96 | 67.6% |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_restore` | 192 | MATCH |
| `_Unknown/tu_0022B020` | `SNDPLATFORM_getvoicerange` | 72 | MATCH |
| `_Unknown/tu_0022B020` | `func_0022C2A0` | 200 | 93.8% |
| `_Unknown/tu_0022B020` | `func_0022C368` | 192 | 95.6% |
| `_Unknown/tu_0022B020` | `func_0022C428` | 248 | 96.6% |
| `_Unknown/tu_0022B020` | `func_0022C520` | 192 | 95.6% |
| `_Unknown/tu_0022B020` | `func_0022C5E0` | 64 | 61.9% |
| `_Unknown/tu_0022B020` | `func_0022C620` | 56 | 56.4% |
| `_Unknown/tu_0022B020` | `func_0022C658` | 104 | 65.6% |
| `snd/ps2/snddrv` | `func_0022C6C0` | 224 | 99.8% |
| `snd/ps2/snddrv` | `func_0022C7A0` | 216 | 78.6% |
| `snd/ps2/snddrv` | `func_0022C878` | 104 | 95.3% |
| `snd/ps2/snddrv` | `func_0022C8E0` | 16 | MATCH |
| `snd/ps2/snddrv` | `func_0022C8F0` | 344 | MATCH |
| `snd/ps2/snddrv` | `SNDPLATFORM_set3dpos` | 544 | 72.2% |
| `snd/ps2/snddrv` | `SNDPLATFORM_asyncresolvetimbre` | 64 | MATCH |
| `snd/ps2/snddrv` | `SNDPLATFORM_playtimbre` | 776 | 86.9% |
| `snd/ps2/snddrv` | `SNDPLATFORM_download` | 32 | MATCH |
| `snd/ps2/snddrv` | `SNDPLATFORM_downloadcomplete` | 32 | MATCH |
| `snd/ps2/snddrv` | `func_0022CFF0` | 352 | 90.0% |
| `snd/ps2/snddrv` | `func_0022D150` | 248 | 84.4% |
| `snd/ps2/snddrv` | `func_0022D248` | 384 | 79.7% |
| `snd/ps2/snddrv` | `func_0022D3C8` | 80 | 63.5% |
| `snd/ps2/snddrv` | `func_0022D418` | 136 | MATCH |
| `snd/ps2/snddrv` | `func_0022D4A0` | 32 | MATCH |
| `snd/ps2/snddrv` | `SNDPLATFORM_memalloc` | 504 | 21.2% |
| `snd/ps2/snddrv` | `SNDPLATFORM_memfree` | 160 | 76.8% |
| `snd/ps2/snddrv` | `func_0022D758` | 120 | MATCH |
| `_Unknown/tu_0022D7D0` | `func_0022D7D0` | 248 | 5.4% |
| `_Unknown/tu_0022D7D0` | `func_0022D8C8` | 216 | 0.0% |
| `snd/cmn/ssysserv` | `SNDSYS_service` | 112 | MATCH |
| `_Unknown/tu_0022DA10` | `iSNDserveraddclient` | 40 | MATCH |
| `_Unknown/tu_0022DA10` | `iSNDserverremoveclient` | 160 | MATCH |
| `_Unknown/tu_0022DA10` | `SNDI_validrendermode` | 232 | 39.9% |
| `snd/cmn/smath64` | `iSNDmulu64` | 312 | 47.5% |
| `snd/cmn/smath64` | `iSNDdivu64` | 88 | 88.1% |
| `_Unknown/tu_0022DD50` | `SNDBANKI_alloc` | 64 | 57.8% |
| `snd/cmn/spktplay` | `SNDBANKI_getppatch` | 56 | 45.7% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_start` | 976 | 78.0% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_submit` | 352 | 71.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_get` | 552 | 85.6% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_overhead` | 48 | 61.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_create` | 256 | 64.6% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_destroy` | 88 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAY_stop` | 184 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAY_purge` | 8 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAY_submitspace` | 80 | 79.2% |
| `snd/cmn/spktplay` | `SNDPKTPLAY_framesoutstanding` | 104 | MATCH |
| `snd/cmn/spktplay` | `func_0022E820` | 56 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAY_hardwareframesoutstanding` | 40 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_freeframes` | 96 | 85.0% |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_gethighchannel` | 104 | MATCH |
| `snd/cmn/spktplay` | `SNDPKTPLAYI_overhead` | 16 | MATCH |
| `snd/cmn/spktplay` | `SNDSTRMI_getrequestptr` | 136 | MATCH |
| `snd/cmn/spktplay` | `func_0022E9E0` | 96 | MATCH |
| `snd/cmn/sfxlevel` | `SNDfxlevel` | 224 | 98.0% |
| `snd/cmn/sattrdef` | `SND_attrsetdef` | 144 | MATCH |
| `snd/cmn/sattrdef` | `SNDI_calcfxlevel` | 120 | 78.8% |
| `_Unknown/tu_0022EC28` | `randrange` | 88 | MATCH |
| `_Unknown/tu_0022EC28` | `SNDI_gettag` | 240 | 83.3% |
| `snd/mix/smixer` | `SNDMIXI_volramp` | 600 | 84.9% |
| `snd/mix/smixer` | `MIX_create` | 520 | 95.2% |
| `snd/mix/smixer` | `MIX_destroy` | 192 | MATCH |
| `snd/mix/smixer` | `func_0022F290` | 576 | 91.0% |
| `snd/mix/smixer` | `MIX_reset` | 32 | 80.0% |
| `snd/mix/smixer` | `MIX_setresamplequality` | 8 | MATCH |
| `snd/mix/smixer` | `func_0022F4F8` | 216 | 99.1% |
| `snd/mix/smixer` | `MIX_playinit` | 464 | 88.3% |
| `snd/mix/smixer` | `MIX_play` | 136 | MATCH |
| `snd/mix/smixer` | `MIX_stop` | 160 | 67.3% |
| `snd/mix/smixer` | `func_0022F8C8` | 168 | 78.1% |
| `snd/mix/smixer` | `func_0022F970` | 32 | MATCH |
| `snd/mix/smixer` | `MIXI_stop` | 56 | MATCH |
| `snd/mix/smixer` | `func_0022F9C8` | 24 | 73.3% |
| `snd/mix/smixer` | `func_0022F9E0` | 768 | 95.2% |
| `snd/mix/smixer` | `func_0022FCE0` | 88 | MATCH |
| `snd/mix/smixer` | `func_0022FD38` | 32 | MATCH |
| `snd/mix/smixptch` | `MIX_setpitch` | 160 | 57.4% |
| `snd/mix/smixptch` | `MIX_settimemult` | 8 | MATCH |
| `snd/mix/smixclip` | `MIX_setclip` | 184 | MATCH |
| `snd/mix/smixhip` | `MIX_sethighpass` | 192 | MATCH |
| `_Unknown/tu_0022FF78` | `func_0022FF78` | 192 | MATCH |
| `_Unknown/tu_0022FF78` | `SFILTER_add` | 96 | MATCH |
| `_Unknown/tu_0022FF78` | `SFILTER_remove` | 80 | 54.0% |
| `snd/mix/sinit16` | `func_002300E8` | 72 | MATCH |
| `snd/mix/sinitxa` | `func_00230130` | 168 | 96.1% |
| `snd/mix/sinitxa` | `func_002301D8` | 104 | MATCH |
| `snd/mix/sinitut` | `func_00230240` | 56 | MATCH |
| `snd/mix/supmutf` | `func_00230278` | 104 | 86.5% |
| `snd/mix/supmutf` | `func_002302E0` | 384 | 89.4% |
| `snd/mix/supmutf` | `func_00230460` | 8 | MATCH |
| `snd/mix/supmutlf` | `func_00230468` | 408 | 0.0% |
| `snd/mix/supmutlf` | `func_00230600` | 120 | MATCH |
| `snd/mix/supf` | `func_00230678` | 56 | 98.4% |
| `snd/mix/supf` | `func_002306B0` | 216 | MATCH |
| `snd/mix/supf` | `func_00230788` | 8 | MATCH |
| `snd/mix/suplf` | `func_00230790` | 200 | MATCH |
| `snd/mix/suplf` | `func_00230858` | 56 | MATCH |
| `snd/mix/suppf` | `func_00230890` | 120 | 83.3% |
| `snd/mix/suppf` | `func_00230908` | 296 | 43.7% |
| `_Unknown/tu_00230A30` | `func_00230A30` | 552 | 79.2% |
| `_Unknown/tu_00230A30` | `func_00230C58` | 72 | 74.4% |
| `_Unknown/tu_00230A30` | `func_00230CA0` | 8 | MATCH |
| `_Unknown/tu_00230A30` | `func_00230CA8` | 632 | 85.3% |
| `_Unknown/tu_00230A30` | `func_00230F20` | 608 | 80.8% |
| `_Unknown/tu_00230A30` | `func_00231180` | 80 | 45.9% |
| `_Unknown/tu_00230A30` | `func_002311D0` | 680 | 92.0% |
| `_Unknown/tu_00230A30` | `func_00231478` | 136 | 89.4% |
| `_Unknown/tu_00230A30` | `func_00231500` | 128 | 56.2% |
| `_Unknown/tu_00230A30` | `func_00231580` | 720 | 12.8% |
| `_Unknown/tu_00231850` | `func_00231850` | 888 | 90.5% |
| `_Unknown/tu_00231850` | `func_00231BC8` | 280 | MATCH |
| `_Unknown/tu_00231850` | `func_00231CE0` | 536 | 95.4% |
| `_Unknown/tu_00231850` | `func_00231EF8` | 1896 | 55.9% |
| `snd/extern/coda/ps2/lpcsynthesis` | `func_00232660` | 944 | 7.3% |
| `_Unknown/tu_00232A10` | `func_00232A10` | 16 | MATCH |
| `_Unknown/tu_00232A10` | `func_00232A20` | 116 | MATCH |
| `_Unknown/tu_00232A94` | `func_00232A94` | 208 | 0.0% |
| `_Unknown/tu_00232A94` | `func_00232B64` | 132 | 0.0% |
| `_Unknown/tu_00232A94` | `func_00232BE8` | 32 | MATCH |
| `_Unknown/tu_00232A94` | `func_00232C08` | 48 | 86.7% |
| `_Unknown/tu_00232A94` | `func_00232C38` | 144 | MATCH |
| `_Unknown/tu_00232A94` | `func_00232CC8` | 80 | MATCH |
| `_Unknown/tu_00232A94` | `func_00232D18` | 592 | 69.8% |
| `_Unknown/tu_00232A94` | `func_00232F68` | 40 | 89.5% |
| `_Unknown/tu_00232A94` | `func_00232F90` | 128 | 68.8% |
| `_Unknown/tu_00232A94` | `func_00233010` | 208 | 52.2% |
| `snd/mix/sfclip` | `func_002330E0` | 384 | 42.4% |
| `snd/mix/sfclip` | `func_00233260` | 16 | MATCH |
| `snd/mix/sfclip` | `func_00233270` | 144 | 90.4% |
| `_Unknown/tu_00233300` | `func_00233300` | 1168 | 68.8% |
| `_Unknown/tu_00233300` | `func_00233790` | 112 | MATCH |
| `_Unknown/tu_00233300` | `func_00233800` | 32 | 95.8% |
| `_Unknown/tu_00233300` | `func_00233820` | 248 | 0.9% |
| `_Unknown/tu_00233918` | `func_00233918` | 720 | 50.8% |
| `_Unknown/tu_00233BE8` | `func_00233BE8` | 88 | 74.0% |
| `_Unknown/tu_00233BE8` | `func_00233C40` | 136 | 54.1% |
| `_Unknown/tu_00233BE8` | `func_00233CC8` | 560 | 23.7% |
| `_Unknown/tu_00233BE8` | `func_00233EF8` | 128 | 0.0% |
| `_Unknown/tu_00233BE8` | `func_00233F78` | 8 | MATCH |
| `_Unknown/tu_00233BE8` | `func_00233F80` | 8 | MATCH |
| `_Unknown/tu_00233BE8` | `func_00233F88` | 472 | 87.7% |
| `_Unknown/tu_00233BE8` | `func_00234160` | 8 | MATCH |
| `_Unknown/tu_00233BE8` | `func_00234168` | 48 | 96.2% |
| `_Unknown/tu_00233BE8` | `func_00234198` | 120 | 96.3% |
| `_Unknown/tu_00233BE8` | `func_00234210` | 8 | MATCH |
| `_Unknown/tu_00233BE8` | `func_00234218` | 120 | 94.7% |
| `realcore/std/cmn/ustrcore` | `USTR_length` | 56 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_findchar` | 80 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_find` | 160 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_compare` | 32 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_ncompare` | 80 | 66.5% |
| `realcore/std/cmn/ustrcore` | `USTR_copy` | 16 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_ncopy` | 104 | MATCH |
| `realcore/std/cmn/ustrcore` | `USTR_copycstr` | 72 | 68.3% |
| `realcore/std/cmn/ustrspf` | `USTR_format1` | 8 | MATCH |
| `realcore/std/cmn/ustrspf` | `USTR_format2` | 240 | 91.9% |
| `realcore/std/cmn/ustrspf` | `format_uint` | 96 | MATCH |
| `realcore/std/cmn/ustrspf` | `format_int` | 48 | MATCH |
| `realcore/std/cmn/ustrspf` | `output_number` | 616 | 84.9% |
| `realcore/std/cmn/ustrspf` | `USTR_vsprintf` | 1184 | 93.7% |
| `realcore/std/cmn/ustrspf` | `USTR_sprintf` | 72 | 68.9% |
| `realcore/std/cmn/locale` | `LOCALE_getstate` | 96 | MATCH |
| `realcore/std/cmn/locale` | `LOCALE_setstate` | 16 | MATCH |
| `realcore/std/cmn/locale` | `func_00234E30` | 16 | MATCH |
| `realcore/std/cmn/locale` | `func_00234E40` | 64 | MATCH |
| `realcore/std/cmn/locale` | `func_00234E80__FP17cUnknownTextTablei` | 136 | 92.5% |
| `realcore/system/ps2/inittmr` | `REAL__inittimer` | 280 | 80.6% |
| `realcore/system/ps2/inittmr` | `TIMER_restore` | 80 | MATCH |
| `realcore/system/ps2/inittmr` | `tmrint` | 816 | 18.2% |
| `realcore/system/ps2/inittmr` | `func_002353A0` | 392 | MATCH |
| `realcore/system/ps2/inittmr` | `func_00235528` | 264 | MATCH |
| `realcore/file/cmn/hlafile` | `func_00235630` | 88 | MATCH |
| `realcore/file/cmn/hlafile` | `func_00235688` | 88 | MATCH |
| `realcore/file/cmn/hlafile` | `func_002356E0` | 152 | 86.8% |
| `realcore/file/cmn/hlafile` | `func_00235778` | 48 | MATCH |
| `realcore/file/cmn/hlafile` | `func_002357A8` | 264 | 74.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_init__Fii` | 224 | 77.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_restore__Fv` | 224 | 49.5% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_load__FPCci` | 232 | 84.6% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_loadat__FPCcPvi` | 256 | 92.3% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_read__FiiPvi` | 272 | 86.5% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_setcallback__FiPFi_v` | 192 | MATCH |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_getstatus__Fi` | 136 | MATCH |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_release__FiPPvPi` | 320 | 93.8% |
| `realcore/file/cmn/hlafile` | `ASYNCFILE_cancel__Fi` | 248 | 93.7% |
| `realcore/file/cmn/hlafile` | `func_002360E8` | 240 | 81.1% |
| `realcore/file/cmn/hlafile` | `func_002361D8` | 208 | 80.0% |
| `realcore/file/cmn/hlafile` | `func_002362A8` | 200 | 78.7% |
| `realcore/file/cmn/hlafile` | `REAL__unpack_wrapper_` | 208 | MATCH |
| `realcore/file/cmn/hlafile` | `func_00236440` | 208 | MATCH |
| `realcore/file/cmn/hlafile` | `REAL__unpacksize_wrapper_` | 216 | 42.4% |
| `realcore/file/cmn/hlafile` | `func_002365E8` | 216 | 42.4% |
| `realcore/file/cmn/hlsfile` | `loadfileatom` | 232 | 77.7% |
| `realcore/file/cmn/hlsfile` | `loadbigheaderatom` | 320 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_exists` | 32 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_size` | 80 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_sizez` | 72 | MATCH |
| `realcore/file/cmn/hlsfile` | `REAL__loadfileadr_` | 80 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_loadz` | 80 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_loadat` | 88 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_loadatz` | 80 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_scatterload` | 104 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_scatterloadz` | 104 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_loadbigheader` | 80 | MATCH |
| `realcore/file/cmn/hlsfile` | `FILE_loadbigheaderz` | 80 | MATCH |
| `realcore/file/cmn/nsync` | `FILE_save` | 192 | 73.6% |
| `realcore/file/cmn/nsync` | `FILE_savez` | 192 | 73.6% |
| `realcore/file/cmn/nsync` | `filesizeatom` | 112 | MATCH |
| `realcore/file/cmn/nsync` | `loadfileatatom` | 152 | 98.1% |
| `realcore/file/cmn/nsync` | `scatterloadatom` | 192 | 88.7% |
| `realcore/file/cmn/nsync` | `func_00236FA0` | 304 | 85.3% |
| `realcore/file/cmn/nsync` | `FILE_unpacksize` | 40 | MATCH |
| `realcore/file/cmn/nsync` | `FILE_unpacksizez` | 48 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237128` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237148` | 304 | 82.4% |
| `realcore/file/cmn/nsync` | `func_00237278` | 304 | 82.4% |
| `realcore/file/cmn/nsync` | `func_002373A8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_002373C8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_002373E8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237408` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237428` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237448` | 48 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237478` | 48 | MATCH |
| `realcore/file/cmn/nsync` | `func_002374A8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_002374C8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_002374E8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237508` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_00237528` | 160 | 90.8% |
| `realcore/file/cmn/nsync` | `func_002375C8` | 32 | MATCH |
| `realcore/file/cmn/nsync` | `func_002375E8` | 32 | MATCH |
| `realcore/file/ps2/filedev` | `func_00237608` | 8 | MATCH |
| `realcore/file/ps2/filedev` | `func_00237610` | 8 | MATCH |
| `realcore/file/ps2/filedev` | `FILEDEV_resolvename` | 320 | 80.3% |
| `realcore/file/ps2/filedev` | `FILEDEV_init` | 96 | 65.1% |
| `realcore/file/ps2/filedev` | `FILEDEV_open` | 224 | 80.8% |
| `realcore/file/ps2/filedev` | `FILEDEV_close` | 88 | MATCH |
| `realcore/file/ps2/filedev` | `FILEDEV_readreq` | 128 | MATCH |
| `realcore/file/ps2/filedev` | `FILEDEV_write` | 112 | MATCH |
| `realcore/file/ps2/filedev` | `FILEDEV_getsize` | 96 | 94.4% |
| `realcore/file/ps2/filesys` | `func_00237A40` | 168 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_priorityop` | 360 | 86.5% |
| `realcore/file/ps2/filesys` | `func_00237C50` | 616 | 80.4% |
| `realcore/file/ps2/filesys` | `func_00237EB8` | 544 | 75.5% |
| `realcore/file/ps2/filesys` | `FILESYS_addbig` | 448 | 96.7% |
| `realcore/file/ps2/filesys` | `FILESYS_delbig` | 608 | 91.1% |
| `realcore/file/ps2/filesys` | `FILESYS_setminpriority` | 16 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_setcurrentpath` | 200 | 75.2% |
| `realcore/file/ps2/filesys` | `FILESYS_getcurrentpath` | 16 | MATCH |
| `realcore/file/ps2/filesys` | `iFILESYS_ExecCommand` | 1112 | 99.3% |
| `realcore/file/ps2/filesys` | `func_00238A38` | 320 | 81.3% |
| `realcore/file/ps2/filesys` | `func_00238B78` | 80 | MATCH |
| `realcore/file/ps2/filesys` | `func_00238BC8` | 80 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_init` | 136 | 15.7% |
| `realcore/file/ps2/filesys` | `FILESYS_initadr` | 280 | 17.7% |
| `realcore/file/ps2/filesys` | `func_00238DB8` | 64 | 54.9% |
| `realcore/file/ps2/filesys` | `FILESYS_opstatus` | 72 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_operror` | 48 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_opuserdata` | 48 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_callbackop` | 80 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_cancelop` | 104 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_waitop` | 208 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_completeop` | 248 | 3.1% |
| `realcore/file/ps2/filesys` | `FILESYS_exists` | 176 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_open` | 184 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_close` | 168 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_read` | 216 | 88.8% |
| `realcore/file/ps2/filesys` | `FILESYS_write` | 192 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_size` | 144 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_null` | 112 | MATCH |
| `realcore/file/ps2/filesys` | `FILESYS_atomic` | 96 | MATCH |
| `realcore/file/ps2/filesys` | `iFILESYS_CommandCompleteCallback` | 160 | 89.8% |
| `realcore/file/ps2/filesys` | `func_002396C8` | 8 | MATCH |
| `realcore/file/ps2/filesys` | `func_002396D0` | 232 | MATCH |
| `realcore/file/ps2/filesys` | `func_002397B8` | 232 | 15.1% |
| `realcore/file/cmn/locatbig` | `BIG_locateentryz` | 616 | 88.5% |
| `realcore/file/cmn/locatbig` | `BIG_count` | 168 | 91.4% |
| `realcore/file/cmn/locatbig` | `BIG_name` | 88 | MATCH |
| `realcore/file/cmn/locatbig` | `BIG_pointer` | 72 | MATCH |
| `realcore/file/cmn/locatbig` | `BIG_locate` | 72 | MATCH |
| `realcore/file/cmn/locatbig` | `BIG_locateoffset` | 48 | MATCH |
| `realcore/file/cmn/locatbig` | `BIG_locatemany` | 176 | 91.2% |
| `realcore/file/cmn/locatbig` | `BIG_locateentry` | 32 | MATCH |
| `realcore/file/cmn/locatbig` | `BIG_typeofheader` | 96 | 80.8% |
| `realcore/file/cmn/locatbig` | `BIG_sizeofheader` | 168 | 91.4% |
| `realcore/file/cmn/syncfile` | `func_00239EA0` | 272 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_opensync` | 112 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_readsync` | 176 | 84.5% |
| `realcore/file/cmn/syncfile` | `FILESYS_writesync` | 176 | 84.5% |
| `realcore/file/cmn/syncfile` | `FILESYS_closesync` | 88 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_sizesync` | 88 | MATCH |
| `realcore/file/cmn/syncfile` | `func_0023A230` | 88 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_addbigsync` | 112 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_delbigsync` | 88 | MATCH |
| `realcore/file/cmn/syncfile` | `FILESYS_existssync` | 88 | MATCH |
| `realcore/file/cmn/syncfile` | `func_0023A3A8` | 88 | 90.9% |
| `realcore/file/cmn/syncfile` | `func_0023A400` | 40 | MATCH |
| `mem/galloc` | `func_0023A428` | 32 | 17.5% |
| `mem/memalloc` | `REAL__MEM_alloc` | 1360 | 83.1% |
| `mem/memalloc` | `REAL__MEM_free` | 424 | 86.9% |
| `mem/memalloc` | `func_0023AB40` | 32 | MATCH |
| `mem/memclass` | `func_0023AB60` | 96 | 99.8% |
| `mem/memclass` | `MEM_initblock` | 216 | 80.8% |
| `mem/memclass` | `func_0023AC98` | 48 | MATCH |
| `mem/memclass` | `func_0023ACC8__FiPCcPviiiiiiiiPFv_i` | 656 | 77.8% |
| `mem/memclass` | `func_0023AF58__Fi` | 104 | MATCH |
| `mem/memclass` | `MEMCLASS_remove` | 112 | MATCH |
| `mem/memclass` | `func_0023B030__Fv` | 64 | MATCH |
| `mem/memclass` | `func_0023B070__Fv` | 128 | 81.1% |
| `mem/memclass` | `func_0023B0F0__Fi` | 128 | 81.1% |
| `mem/memclass` | `MEM_totalunused` | 88 | MATCH |
| `mem/meminit` | `func_0023B1C8` | 216 | 77.1% |
| `mem/meminit` | `func_0023B2A0` | 136 | 99.8% |
| `mem/meminit` | `func_0023B328` | 192 | 84.1% |
| `mem/memstd` | `func_0023B3E8` | 112 | MATCH |
| `mem/memstd` | `func_0023B458` | 8 | MATCH |
| `mem/memstd` | `func_0023B460` | 8 | MATCH |
| `mem/memstd` | `func_0023B468` | 72 | MATCH |
| `mem/memstd` | `func_0023B4B0` | 8 | MATCH |
| `mem/memstd` | `MEM_tailsize` | 32 | MATCH |
| `mem/memvalid` | `func_0023B4D8` | 352 | 85.6% |
| `mem/memvalid` | `func_0023B638` | 544 | 80.5% |
| `mem/memvalid` | `func_0023B858` | 112 | 42.5% |
| `realcore/system/cmn/blkfill` | `func_0023B8C8` | 40 | 85.5% |
| `realcore/system/cmn/blkfill` | `func_0023B8F0` | 24 | MATCH |
| `realcore/system/cmn/blkfill` | `func_0023B908` | 16 | MATCH |
| `realcore/system/cmn/blkfill` | `func_0023B918` | 12 | MATCH |
| `realcore/system/cmn/crc` | `func_0023B924` | 200 | 53.9% |
| `realcore/system/cmn/getm` | `func_0023B9EC` | 104 | 30.7% |
| `realcore/system/cmn/getm` | `func_0023BA54` | 32 | 68.8% |
| `realcore/system/cmn/getm` | `func_0023BA74` | 40 | 57.5% |
| `realcore/system/cmn/getm` | `func_0023BA9C` | 36 | 41.7% |
| `realcore/system/cmn/memcopy` | `MEM_copy` | 272 | 0.0% |
| `realcore/system/cmn/memfill` | `MEM_fill` | 256 | 0.0% |
| `realcore/system/cmn/memmove` | `MEM_move` | 96 | MATCH |
| `realcore/system/cmn/radix` | `func_0023BD30` | 16 | MATCH |
| `realcore/system/cmn/radix` | `func_0023BD40` | 408 | 91.6% |
| `realcore/system/cmn/ssort` | `SORT_shell` | 272 | MATCH |
| `realcore/system/cmn/validadr` | `func_0023BFE8` | 8 | MATCH |
| `shape/cmn/locatshp` | `func_0023BFF0` | 152 | 56.4% |
| `shape/cmn/locatshp` | `func_0023C088` | 148 | 57.9% |
| `shape/cmn/locatshp` | `func_0023C11C` | 12 | 46.7% |
| `shape/cmn/shpsubs` | `SHAPE_pointer__FPvi` | 40 | 70.5% |
| `shape/cmn/shpsubs` | `SHAPE_name` | 64 | 3.4% |
| `realcore/file/cmn/stream` | `decbufferusage__FP15STREAMHEADERtagi` | 152 | MATCH |
| `realcore/file/cmn/stream` | `queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag` | 112 | 89.1% |
| `realcore/file/cmn/stream` | `parsechunks__FP15STREAMHEADERtag` | 504 | MATCH |
| `realcore/file/cmn/stream` | `opencallback__FiiPv` | 72 | MATCH |
| `realcore/file/cmn/stream` | `closecallback__FiiPv` | 96 | MATCH |
| `realcore/file/cmn/stream` | `readcallback__FiiPv` | 296 | MATCH |
| `realcore/file/cmn/stream` | `startnextrequest__FP15STREAMHEADERtagi` | 400 | 98.7% |
| `realcore/file/cmn/stream` | `restartstream__FP15STREAMHEADERtagi` | 704 | 69.5% |
| `realcore/file/cmn/stream` | `STREAM_create` | 584 | 99.8% |
| `realcore/file/cmn/stream` | `STREAM_queuefile` | 328 | 97.0% |
| `realcore/file/cmn/stream` | `STREAM_cancelrequest` | 912 | 67.2% |
| `realcore/file/cmn/stream` | `STREAM_kill` | 440 | 96.5% |
| `realcore/file/cmn/stream` | `STREAM_get` | 288 | 97.1% |
| `realcore/file/cmn/stream` | `STREAM_release` | 240 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_taprequestid` | 248 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_overhead` | 40 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_setfilter` | 184 | 97.4% |
| `realcore/file/cmn/stream` | `STREAM_destroy` | 184 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_setpriority` | 64 | 99.2% |
| `realcore/file/cmn/stream` | `STREAM_setgreedylevel` | 104 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_setgreedystate` | 104 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_taphandle` | 96 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_tapnum` | 72 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_queuemem` | 360 | 96.2% |
| `realcore/file/cmn/stream` | `STREAM_gettable` | 72 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_state` | 64 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_isendofstream` | 88 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_buffersize` | 72 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_bufferusage` | 64 | MATCH |
| `realcore/file/cmn/stream` | `STREAM_requeststate` | 136 | MATCH |
| `realcore/std/cmn/vsprintf` | `func_0023DD38` | 1888 | 55.1% |
| `realcore/std/cmn/vsprintf` | `func_0023E498` | 72 | 68.9% |
| `realcore/system/cmn/exit` | `REAL_exit` | 96 | MATCH |
| `realcore/system/cmn/exit` | `REAL_addexit` | 112 | MATCH |
| `realcore/system/cmn/exit` | `REAL_removeexit` | 80 | MATCH |
| `realcore/system/cmn/nullfunc` | `func_0023E600` | 8 | MATCH |
| `realcore/system/cmn/systask` | `SYNCTASK_run` | 216 | MATCH |
| `realcore/system/cmn/systask` | `SYNCTASK_add` | 176 | 86.6% |
| `realcore/system/cmn/systask` | `SYNCTASK_del` | 104 | MATCH |
| `realcore/system/cmn/systask` | `SYNCTASK_runticks` | 104 | MATCH |
| `realcore/system/ps2/threads` | `func_0023E860` | 152 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_yieldticks` | 176 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_yield` | 64 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_setpriority` | 88 | 79.0% |
| `realcore/system/ps2/threads` | `func_0023EA40` | 8 | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA48` | 8 | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA50` | 8 | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA58` | 8 | 0.0% |
| `realcore/system/ps2/threads` | `func_0023EA60` | 56 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_init` | 56 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_create` | 56 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_createparam` | 216 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_iscurrent` | 88 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_getpriority` | 80 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_destroy` | 96 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_testexit` | 32 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_waitexit` | 64 | MATCH |
| `realcore/system/ps2/threads` | `THREAD_exit` | 128 | MATCH |
| `realcore/system/ps2/threads` | `func_0023EDC8` | 40 | MATCH |
| `realcore/system/ps2/threads` | `func_0023EDF0` | 32 | MATCH |
| `realcore/system/ps2/threads` | `func_0023EE10` | 72 | MATCH |
| `realcore/system/ps2/threads` | `func_0023EE58` | 128 | MATCH |
| `realcore/system/ps2/threads` | `func_0023EED8` | 56 | MATCH |
| `realcore/system/ps2/addtimer` | `TIMER_addtask` | 96 | MATCH |
| `realcore/system/ps2/addtimer` | `TIMER_removetask` | 56 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_reset` | 24 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_gettick` | 16 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_elapsedticks` | 24 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_waitticks` | 72 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_settimeout` | 16 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_testtimeout` | 24 | MATCH |
| `realcore/system/cmn/timer` | `TIMER_waittimeout` | 56 | MATCH |
| `realcore/codec/cmn/unbtree` | `func_0023F090` | 112 | MATCH |
| `realcore/codec/cmn/unbtree` | `func_0023F100` | 528 | 35.7% |
| `realcore/codec/cmn/undxt` | `func_0023F310` | 840 | 41.6% |
| `realcore/codec/cmn/unhuff` | `func_0023F658` | 32 | MATCH |
| `realcore/codec/cmn/unhuff` | `func_0023F678` | 3312 | 16.8% |
| `realcore/system/cmn/callback` | `func_00240368` | 8 | MATCH |
| `lib/spch/spchevnt` | `func_00240370` | 24 | MATCH |
| `lib/spch/spchevnt` | `func_00240388` | 16 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_SearchEventDat` | 64 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_FindEventDatInfo` | 96 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_FindEvent` | 96 | MATCH |
| `lib/spch/spchevnt` | `func_00240498` | 96 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_InitEventDat` | 48 | MATCH |
| `lib/spch/spchevnt` | `func_00240528` | 80 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_InitEventQueue` | 176 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_FindEventSlot` | 376 | 90.2% |
| `lib/spch/spchevnt` | `iSPCH_CheckLastEventIndex` | 48 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_AddEvent` | 544 | 89.0% |
| `lib/spch/spchevnt` | `func_002409F0` | 16 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_EventInFollowGroup` | 88 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_ChooseEventSearch` | 592 | 97.9% |
| `lib/spch/spchevnt` | `iSPCH_ChooseEvent` | 304 | 81.0% |
| `lib/spch/spchevnt` | `func_00240DD8` | 112 | MATCH |
| `lib/spch/spchevnt` | `func_00240E48` | 24 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_ClearEvent` | 272 | MATCH |
| `lib/spch/spchevnt` | `iSPCH_ClearOldEvents` | 368 | MATCH |
| `lib/spch/spchevnt` | `func_002410E0` | 40 | MATCH |
| `lib/spch/spchevnt` | `SPCH_Play` | 104 | MATCH |
| `lib/spch/spchevnt` | `func_00241170` | 8 | MATCH |
| `lib/spch/spchevnt` | `SPCH_Choose` | 264 | 98.0% |
| `lib/spch/spchevnt` | `func_00241280` | 32 | MATCH |
| `lib/spch/spchevnt` | `func_002412A0` | 8 | MATCH |
| `lib/spch/spchpick` | `func_002412A8` | 8 | MATCH |
| `lib/spch/spchpick` | `iSPCH_MatchSample` | 168 | 75.8% |
| `lib/spch/spchpick` | `iSPCH_GetPhraseBank` | 288 | 73.9% |
| `lib/spch/spchpick` | `iSPCH_ClearCycleBit` | 96 | MATCH |
| `lib/spch/spchpick` | `iSPCH_TestBit` | 56 | MATCH |
| `lib/spch/spchpick` | `iSPCH_CheckTemplateSample` | 152 | MATCH |
| `lib/spch/spchpick` | `iSPCH_SampleExists` | 152 | 94.7% |
| `lib/spch/spchpick` | `iSPCH_ChooseSamples` | 416 | MATCH |
| `lib/spch/spchpick` | `func_002417E0` | 48 | MATCH |
| `lib/spch/spchpick` | `iSPCH_SentenceLength` | 160 | MATCH |
| `lib/spch/spchpick` | `iSPCH_DecodeWeight` | 40 | MATCH |
| `lib/spch/spchpick` | `iSPCH_OrderSentences` | 368 | MATCH |
| `lib/spch/spchpick` | `iSPCH_RepeatEvent` | 72 | MATCH |
| `lib/spch/spchpick` | `func_00241A90` | 72 | MATCH |
| `lib/spch/spchpick` | `iSPCH_SentenceGetChoices` | 320 | 90.3% |
| `lib/spch/spchpick` | `iSPCH_RandomizeSentencePicks` | 208 | MATCH |
| `lib/spch/spchpick` | `iSPCH_IterateChoice` | 136 | MATCH |
| `lib/spch/spchpick` | `iSPCH_ChooseSentenceIteratively` | 192 | MATCH |
| `lib/spch/spchpick` | `iSPCH_SentenceMakeChoice` | 200 | 80.2% |
| `lib/spch/spchpick` | `iSPCH_ConstantRuleSet` | 368 | 81.3% |
| `lib/spch/spchpick` | `iSPCH_MakeSampleRequests` | 360 | 99.5% |
| `lib/spch/spchpick` | `func_002421D0` | 16 | MATCH |
| `lib/spch/spchpick` | `iSPCH_InitSentenceChoice` | 136 | MATCH |
| `lib/spch/spchpick` | `iSPCH_SaveChosenSentence` | 264 | MATCH |
| `lib/spch/spchpick` | `iSPCH_OneChosen` | 40 | MATCH |
| `lib/spch/spchpick` | `iSPCH_PlayChosen` | 312 | 84.2% |
| `lib/spch/spchpick` | `iSPCH_ChooseSentence` | 760 | 39.3% |
| `lib/spch/spchpick` | `iSPCH_ChooseSingleSentence` | 176 | MATCH |
| `lib/spch/spchpick` | `func_00242878` | 8 | MATCH |
| `lib/spch/spchrule` | `iSPCH_SentenceUsesParm` | 176 | MATCH |
| `lib/spch/spchrule` | `iSPCH_GetRuleID` | 96 | MATCH |
| `lib/spch/spchrule` | `iSPCH_RuleSet` | 304 | MATCH |
| `lib/spch/spchrule` | `iSPCH_GetRuleSettings` | 456 | MATCH |
| `lib/spch/spchrule` | `iSPCH_TestRuleBits` | 40 | MATCH |
| `lib/spch/spchinit` | `SPCH_Deinit` | 72 | MATCH |
| `lib/spch/spchinit` | `iSPCH_InitInGame` | 72 | MATCH |
| `lib/spch/spchinit` | `SPCH_GetSampleDataRate` | 128 | MATCH |
| `lib/spch/spchinit` | `SPCH_InitRuleCallbacks` | 40 | 79.7% |
| `lib/spch/spchinit` | `func_00242DE8` | 32 | MATCH |
| `lib/spch/spchinit` | `func_00242E08` | 32 | MATCH |
| `lib/spch/spchinit` | `func_00242E28` | 72 | 71.1% |
| `lib/spch/spchinit` | `SPCH_Init` | 120 | MATCH |
| `lib/spch/spchinit` | `func_00242EE8` | 16 | MATCH |
| `lib/spch/spchinit` | `func_00242EF8` | 48 | MATCH |
| `lib/spch/spchbank` | `SPCH_InitBankMem` | 96 | 91.4% |
| `lib/spch/spchbank` | `func_00242F88` | 96 | MATCH |
| `lib/spch/spchbank` | `iSPCH_FindBank` | 104 | MATCH |
| `lib/spch/spchbank` | `iSPCH_TestSubBankBounds` | 64 | 83.7% |
| `lib/spch/spchbank` | `SPCH_FreeBank` | 32 | MATCH |
| `lib/spch/spchbank` | `iSPCHBank_AddToQueue` | 136 | MATCH |
| `lib/spch/spchbank` | `iSPCHBank_GetSampleTimeInQueue` | 176 | 96.2% |
| `lib/spch/spchbank` | `iSPCH_SetCycleBits` | 192 | 84.5% |
| `lib/spch/spchbank` | `SPCH_AddBank` | 256 | 95.3% |
| `lib/spch/spchrand` | `iSPCH_EACrandom` | 240 | MATCH |
| `lib/spch/spchrand` | `func_00243498` | 112 | MATCH |
| `lib/spch/spchrand` | `func_00243508` | 168 | MATCH |
| `lib/spch/spchrand` | `func_002435B0` | 72 | MATCH |
| `lib/spch/spchrand` | `func_002435F8` | 64 | MATCH |
| `lib/spch/spchrand` | `func_00243638` | 264 | 95.1% |
| `lib/spch/spchrslv` | `func_00243740` | 224 | MATCH |
| `lib/spch/spchrslv` | `func_00243820` | 48 | MATCH |
| `lib/spch/spchrslv` | `func_00243850` | 32 | MATCH |
| `lib/spch/spchsamp` | `iSPCH_InitSampleRequest` | 40 | MATCH |
| `lib/spch/spchsamp` | `iSPCH_GetSampleSizeData` | 360 | MATCH |
