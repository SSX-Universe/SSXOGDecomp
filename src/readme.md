# Source files

One `.cpp` per original translation unit goes here, in the original directory layout, named on evidence (see
`docs/name_sources.md`). Split so far:

| Unit | Address | Evidence for the name and bounds |
|---|---|---|
| `util/menu.cpp` | 0x18DBD0-0x193428 | SSX Tricky's `util/menu` (72 functions pair by code); it starts at `cMenuItem`'s constructor and ends before the function Tricky has as `cReplay`'s constructor |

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
