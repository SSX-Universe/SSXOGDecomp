# Where names come from: SSX (2000)

SSX (2000) is the first game of the series and has the least evidence of its own: the retail executable has
no symbol table, no debug info and no type-info names. Almost every name has to come from the later games,
which kept building on the same code base. The rule from the SSX 3 decomp applies unchanged: **a name is used
only on evidence, and when a source disagrees with this game's PS2 assembly, the assembly wins.** A later
game's name for a function is a lead until the function is shown to be the same one (same place among its
neighbours, same arguments, same behaviour).

Sources, most trusted first:

| # | Source | What it gives | Where |
|---|---|---|---|
| 1 | **This executable** | Eight source file paths left in strings, all in the sound code (`source/sound/bxspeech.cpp`, `source/sound/newsound/{asyncsys,bankmanager,bankmonitor,bxaudio,musicsys,speechsys,streamsys}.cpp`): they give the `source/<dir>/<file>.cpp` layout and name those units. The names given to allocations ("TrackLoadMan" and others, the first argument of `new (name, flags)`) name classes and tables, and format strings name members. Sony library stamps (below). | `disc/SLUS_200.95`, list in `src/readme.md` |
| 1 | **The retail disc's text files** | EA's own words, from the same disc as the executable, so they rank with it. `CONFIG/BTNMAP0-7.DAT`: the names of the pad's controls (`eInputStates`, `eInputAxes`), of the buttons (`J_*`), of the axes' inputs (`ANALOG_*`) and of the valid maps (`VM_*`). `CONFIG/*.INF`: the keys of the sound banks, music, speech and snow sounds. `CAMERA/ANINAMES.CAM`: names of 172 of the riders' animation sequences. `CAMERA/*.CAM`: camera object types, properties and reference names (the source of the `.CM2` files). `LANG/AMERICAN.LOC`: the game's text by number, which tells what a screen, an option or a text id is. | `disc/DATA/` (git-ignored: never commit the files or paste long parts of them) |
| 2 | **SSX Tricky (2001)** | The direct sequel, one year later, and the closest relative. Its PS2 executable has GCC type-info functions and vtable names (313 classes, 232 vtables), and there are GameCube, Xbox, PAL, Korean and demo builds. Its decomp project carries the names found so far. | [SSX-Universe/SSXTrickyDecomp](https://github.com/SSX-Universe/SSXTrickyDecomp) (`config/us/symbol_addrs.txt`, `doc/name_sources.md`); pairs in `docs/evidence/tricky_vs_og_matches.tsv` |
| 3 | **SSX 3 (2003) decomp** | Real names, class layouts, file splits and matching C++ for the engine code that survived three games. Use a matched function's SSX 3 source as the structural reference. | [SSX-Universe/SSX3Decomp](https://github.com/SSX-Universe/SSX3Decomp); pairs in `docs/evidence/og_vs_ssx3_matches.tsv` |
| 4 | **SSX On Tour (PSP) debug build** | Link map and DWARF types. It is SSX 3's main name source; for this game it is three generations away, so it helps only for long-lived engine and library classes, and only through a Tricky or SSX 3 match. | `USRDIR/old/ssxd_dvd.*` of the PSP disc; SSX 3's `scripts/psp_class.py`, `psp_disasm.py` |
| 5 | **The PAL build** | `SLES_500.30`. No extra names (also stripped), but a second copy of the same code at different addresses: useful to tell data from code and to confirm function boundaries. | `disc_pal/` (git-ignored) |
| 6 | **Library knowledge** | Real names for the Sony SDK (stamps: libkernl, libgraph, libdma, libcdvd, libipu, libmpeg, libsdr 1.6.2; libpad, libmc 1.6.3), the toolchain's libc and libgcc, and EA's libraries as named in SSX 3's notes (`docs/notes/ea_symbol_sources.md`, `sony_sdk_names.md` there). | SSX 3 decomp notes |
| 7 | **[SSX-Library](https://github.com/GlitcherOG/SSX-Library)** | The SSX games' file formats, for naming loaders, parsers and file record structs. | external |

## The match lists in `docs/evidence/`

Both were made on 2026-11-28 on the Ghidra server's programs by comparing every function of one game with
every function of the other (exact code with addresses masked, instruction sequence, shared strings, callees,
then Ghidra's BSim). One row per matched pair: `target_addr`, `target_insns`, `ref_addr`, `ref_name`,
`ref_unit`, `tier`, `score`.

- `og_vs_ssx3_matches.tsv`: target = this game, ref = SSX 3. 782 of this game's 4,412 functions with six or
  more instructions matched an SSX 3 function (17.7%); 296 are high-confidence, and 266 of the SSX 3 sides had
  a real name on that date (120 high-confidence). SSX 3 has gained many names since: **re-run the matcher
  before using the list** (steps are in the Ghidra server's `analysis\crossgame\README.md`).
- `og_vs_tricky_exact.tsv`: made on 2026-12-24 by `scripts/match_tricky.py` from the two executables and the
  Tricky decomp's symbol files and yaml (no Ghidra). Columns `og_addr`, `insns`, `tricky_addr`, `tricky_name`,
  `tricky_unit`, `tier`. Tier `exact` is identical code with addresses masked, six or more instructions,
  unique on both sides (397 pairs); `neighbour` is a function between two exact pairs in the same order on
  both sides (141). 394 pairs carry a Tricky name. Re-run it as Tricky gains names.
- `tricky_vs_og_matches.tsv`: target = SSX Tricky, ref = this game (the file is named target-first). 1,052
  pairs, made without BSim. Tricky matches this game at 15.9%, against 9.8% for SSX 3.

Tiers `exact`, `mnem`, `string` and `callee` are high-confidence (about 98% right when spot-checked). Tier
`bsim` is a likely match: check it before taking its name. These are lower bounds; the method finds about a
third of the functions that changed between two builds of the same game.

## Naming rules

The same as SSX 3's ([style_guide.md](style_guide.md)): `func_XXXXXXXX` and `D_XXXXXXXX` until there is
evidence; a descriptive name only once the code shows the purpose, marked `// descriptive name` and tagged
`descriptive` in `config/symbol_addrs.txt`. Add one more tag for this project: a name taken from a later game
on a match (not from this executable) gets the game in its comment, so it can be re-checked:

```
update__6cRider = 0x00123456; // type:func tricky
```

Remember that names changed between games. A class Tricky calls one thing may have been renamed by SSX 3;
for this game the Tricky name is the nearer one.
