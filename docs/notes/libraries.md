# EA's libraries: 0x224638 to 0x243A00

Goal (user, 2026-12-25): every function gets C++, EA's libraries included. Sony's SDK and the C runtime
(0x243A00 to the end of `.text`) stay assembly.

| Range | Library | Compiler of the decompiled code |
|---|---|---|
| 0x224638-0x233BE8 | sound (`snd/`) and its mixer | `ee-gcc 2.9-ee-991111 -O2` |
| 0x233BE8-0x240398 | REAL (`librealz.a`): files, memory, system, strings, shapes, unpackers | the same |
| 0x240398-0x243A00 | speech (`spp2z341.a`) | `ee-gcc 2.9-ee-990721 -O2`, its own `as` |

`configure.py` sets this per unit (`LIBRARY_RANGE`, `SPEECH_PREFIX`). `ee-990721` comes from the Tricky project's
`tools/cc` (see its README) and, like every compiler, is not committed.

## Evidence

- **Compiler**: Tricky's library sources built with each compiler and compared with this game's functions
  (exact matches of the functions paired by shape, before any porting):

  | Group | 991111 `-O2` | with `-fno-edge-lcm` | 990721 `-O2` |
  |---|---|---|---|
  | realcore | 30 of 41 | 27 | 27 |
  | mem | 9 of 14 | 9 | 9 |
  | snd | 15 of 36 | 13 | 13 |
  | lib/spch | 21 of 101 | 27 | 31 |

  `-G0`, `-O1` and `-fno-strength-reduce` are all worse. Tricky's own libraries were built with SN's compiler, which saves
  `$ra` with `sq`; this game's are not.
- **File names and order**: the ELF's padding (file offset 0x54 to 0x1000) holds a scrap of the original link map, with
  the `.mdebug` sections of `libs/librealz.a` in link order: nsync, filedev, filesys, locatbig, syncfile, galloc,
  memalloc, memclass, meminit, memstd, memvars, memvalid, blkfill, crc, getm, memcopy, memfill, memmove, radix, ssort,
  validadr, locatshp, shpsubs, stream, vsprintf, exit, nullfunc, systask, threads, vars, addtimer, timer, unbtree,
  undxt, unhuff, callback; then `libs/spp2z341.a`: spchevnt, spchpick, spchdata, spchrule, spchinit, spchbank, spchrand,
  spchrslv, spchsamp; then Sony's libgraph, libdma, libdev, libvu0. What came before nsync is cut off.
- **Functions**: paired with SSX Tricky's by instruction shape and neighbours (2026-12-25). Speech pairs one to one.

- **All file names in the game** (searched on 2026-12-25 in both the NTSC-U and the PAL executable): 53. Eight are
  source paths in the text of assertions: `source/sound/bxspeech.cpp` and, under `source/sound/newsound/`, asyncsys,
  bankmanager, bankmonitor, bxaudio, musicsys, speechsys and streamsys. The other 45 are the objects of the link map
  above. A name without a unit yet has a one-line placeholder file, `//Known file in project`, as in SSX 3. Its folder is
  SSX 3's where SSX 3 has the file (addtimer, crc, spchdata); for blkfill, getm, vars and memvars it is a guess from the
  neighbours. Write the real unit over the placeholder before `configure.py` makes stubs: splat keeps a file that exists.

## Working rules

- Boundaries between units are proposals where the unit is `_Unknown/` or its functions pair badly with Tricky's. Move a
  boundary in `config/ssx_us.yaml` when the code shows another one.
- These libraries were C. A function of C linkage keeps its plain name: write it `extern "C"`, or it won't pair.
  `snd/cmn/smath64` matches only as C in Tricky.
- Tricky marks some of these functions as hand-written assembly (mixer loops, unpackers, `MEM_copy`, some shape
  functions). Such a function still gets C++ that does the same, as a near-match, with a note that the original is
  assembly; it can't match.
- No assertions are expected here: those belong to the game's build.

The sound library (up to 0x234290) was assembled with `as -G0`; REAL was not (measured 2026-12-25, `SOUND_RANGE` in configure.py and
point 246 of tricky_differences.md).

## Hand-written assembly

17 library functions were written in assembly by EA. As in the SSX 3 decomp they stay assembly and don't count as unmatched
(decided 2026-12-26): `config/handwritten_asm.txt` lists them with the evidence and `scripts/matching_report.py` leaves them out of
the totals. Their C++ stays under `SKIP_ASM`. Add one only with evidence that ee-gcc can't have produced it: `$at` or `$t` registers
used by hand, trapping `addi`/`add`, MMI instructions, or a loop of fewer than six instructions without the compiler's padding `nop`.
