# Source files

One `.cpp` per original translation unit goes here, in the original directory layout, named on evidence (see
`docs/name_sources.md`). `config/ssx_us.yaml` lists them all; a path marked `# descriptive` there is ours. The evidence for
some of the names ("real" where a later game's decomp has the file under that name, else descriptive):

| Unit | Address | Evidence for the name and bounds |
|---|---|---|
| `util/menu.cpp` | 0x18DBD0-0x193428 | SSX Tricky's `util/menu` (72 functions pair by code); it starts at `cMenuItem`'s constructor and ends before the function Tricky has as `cReplay`'s constructor |
| `ai/aistate` | 0x1037E0-0x104018 | real: SSX 3 and Tricky have `cRaceHandler::UpdateRankingPlacement`, `UpdateGroupAI` and `cEndRaceHandler::clearTargets` in it, between `ai/ai` and `ai/aiworld` as here |
| `ai/boardersound` | 0x104978-0x104C08 | descriptive, Tricky's name: one function there too, which starts the sounds near the first rider's view, between `ai/aiworld` and `ai/boarder` |
| `camera/camempty1`, `camera/camempty4` | 0x160180, 0x160D40 | descriptive, Tricky's names: files without code (a static initialiser only), behind `camera/camcontrol` and between `camera/camdirector` and `camera/camdata` in both games |
| `sound/activeaudio`, `sound/soundbox` | 0x164BD0-0x1659B8 | descriptive: after the allocations "ActiveAudio" and "SoundBoxes". They are linked between the camera's and the front end's files, so the folder is a guess |
| `fe/fe3dcharselscreen`, `fe/fe3doptionscreen`, `fe/fe3dtrackselectscreen`, `fe/fe3dflipbookscreen` | 0x170B68-0x180DF0 | descriptive: after the main one of the screens in each, as `fe/fe3dplayerscreen` |
| `animation/mdfmembank`, `animation/boardertextures`, `animation/boardermodel` | 0x1EAE80-0x1EF838 | descriptive, the first and last as in Tricky, where the textures' class is in `animation/boardermodel` too: the cuts rest on the change of class alone, so the three may be one file |
| `render/graphicsinit` | 0x1BD2D0-0x1BD888 | descriptive: it starts and closes `gGraphicsMan` and makes a view from three angles |
| `sound/speechintros` | 0x1F2AB0-0x1F32B0 | descriptive: the announcer's introductions of an event, a round and a track. A file of its own: it has a static initialiser |
| `world/coursetables` | 0x21B428-0x21B5A8 | descriptive: it finds the tables that follow a course file's header |
| `intersect/worldconf` | 0x21BE10-0x21C650 | descriptive, Tricky's name: the settings of the courses |
| `intersect/pointqueries` | 0x21C650-0x21DB38 | descriptive: the ground, a rail and the lights at a point. In Tricky these are in `intersect/intersect`, here `intersect/aifwddiff` stands between the two |
| `render/ps2particle` | 0x1E0468-0x1E07A0 | descriptive: the two functions of `cPS2GraphicsMan` that send particles to VU1 |
| `render/boardtrail` | 0x1E65C0-0x1E6B68 | descriptive: it draws the trail of a rider's board; SSX 3 has a `render/boardtrail.h` |
| `main/gamerender` | 0x1E8018-0x1E8970 | real: SSX 3 and Tricky have the drawing of the course's models, of one instance and of the lights' halos in it, in this order and in front of the riders' loader |
| `snd/cmn/` and `snd/mix/`: `sresopat`, `sstqreqi`, `sstcrtap`, `sover`, `salloc`, `slib`, `sclcptch`, `spatkey`, `sgetdata`, `stpparse`, `stagpat`, `spat2hdr`, `satospkr`, `srender`, `srrange`, `sgettag`, `spktctoh`, `sfft16`, `sfxrevc`; `snd/ps2/snddrv_tail` | 0x225B30-0x234290 | real: EA's object names, from SSX 3's decomp, which has the same functions in these files (`~/ssx3/docs/notes/ea_library_layout.md`), in the same link order. `SNDvol` is in `snd/cmn/svol`, and the driver's first half in `snd/ps2/snddrv`, for the same reason |
| `snd/extern/coda/cmn/mtdecf` | 0x231850-0x232660 | real: the MicroTalk decoder. SSX 3's file (its PSP build and EA's references name `mtdecf.cpp`) and Tricky's have the same functions, `MUT_decodeexcitation` to `MUT_decodeframe` |
| `util/surfprop` | 0x21AA98-0x21B428 | real: SSX 3 and Tricky have `cSurfPropCache::init` and `purge` in it |
| `snd/mix/sflpf`, `snd/mix/sfrsf` | 0x232BE8-0x2330E0, 0x233300-0x233918 | descriptive: real names of files with a part of these functions; the high-pass filter and `MIXI_mixscaled` may have been in others |
| `snd/cmn/sgraph` | 0x227878-0x228460 | descriptive: the `SNDGRAPH_` functions, which the later games don't have |
| `sound/speechcallbacks` | 0x208778-0x208850 | descriptive: the file and memory functions that the speech library is given |

The headers beside it came from the SSX Tricky decomp and say so at the top; their layouts are Tricky's until checked.

These source file names appear in strings of the retail executable (`SLUS_200.95`):

```txt
source/sound/bxspeech.cpp
source/sound/newsound/asyncsys.cpp
source/sound/newsound/bankmanager.cpp
source/sound/newsound/bankmonitor.cpp
source/sound/newsound/bxaudio.cpp
source/sound/newsound/musicsys.cpp
source/sound/newsound/speechsys.cpp
source/sound/newsound/streamsys.cpp
```
