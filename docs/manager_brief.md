# Manager brief: SSX (2000) decomp

Written 2026-12-19 by the Ghidra server session, when the project was created. It is for whoever picks this
project up (a decomp manager session or a person). The owner's decision on that day: the project should
exist and be ready, but **work doesn't start yet**; SSX 3 comes first, then SSX Tricky.

## The standard

The SSX 3 decomp ([GlitcherOG/SSX3Decomp](https://github.com/GlitcherOG/SSX3Decomp), on the owner's machine
at WSL `~/ssx3`) is the gold standard. This repository copies its layout, build interface, conventions and
docs, as they stood at SSX 3 commit `7f43837c7 (2026-12-18)`. When this project needs something SSX 3 has (a
script, a doc section, a process), port it; don't design a new one. Read SSX 3's `AGENTS.md`,
`docs/decomp_workflow.md`, `docs/style_guide.md` and `docs/task_server.md` before starting.

## What is in place

| | |
|---|---|
| Target | `disc/SLUS_200.95` (NTSC-U), SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92` |
| Splat config | `config/ssx_us.yaml`, same options as SSX 3's. `.text` is one `asm` segment; `.vutext`, `.data`, `.rodata`, `.lit4`, `.sdata` are one segment each; the unloaded tail of the ELF is a `databin`. |
| Build | `configure.py` with SSX 3's interface (`-a`, `-o`, `-c`, `--version`), the dual objdiff build, `objdiff.json`, `permuter_settings.toml`. It is a cut-down rewrite of SSX 3's script, not a copy: no compiled-unit linking (`config/linked_cxx.txt`), no PAL port, no static-initialiser renames, no per-unit flags. |
| Scripts | `scripts/setup.sh`, `verify_build.sh`, `hooks/pre-commit` written for this project. `check_func.py`, `match_rules.py`, `check_strings.py`, `check_pmfs.py`, `rename_symbol.py`, `sort_symbols.py`, `find_candidates.py`, `vtable_slots.py` copied from SSX 3 with the executable's name changed. |
| Docs | `README.md`, `AGENTS.md`, `docs/style_guide.md` (SSX 3's, with a note on what differs), `docs/decomp_workflow.md` (cut down), `docs/name_sources.md`, `docs/notes/compiler_versions.md`, `docs/evidence/` |

## What was checked on 2026-12-19

- `scripts/verify_build.sh --clean` prints `IDENTICAL`: splat splits the executable and the link reproduces
  it byte for byte.
- The C++ path works end to end: with the last function of `.text` put in a temporary `cpp` segment, splat
  wrote the source file, the starting compiler built both objects, objdiff read them, and the link was still
  `IDENTICAL`. The test segment was removed again.

## What was not checked

- **The compiler and its flags** were a starting guess on that date. They were settled on 2026-12-24
  ([notes/compiler_versions.md](notes/compiler_versions.md)); libraries are still unchecked.
- **Not every copied script has been run here.** They may assume things about SSX 3 (the yaml layout, `$gp`
  value, `.lit4` handling, unit names). Fix them the first time each is used.
- `scripts/setup.sh` was written but not run; the compiler in `tools/cc/` on the owner's machine was copied
  from the SSX Tricky checkout.
- The match lists in `docs/evidence/` are from 2026-11-28 and were not re-run.

## The executable

| Section | Address | Size |
|---|---|---|
| `.text` | 0x00100000 | 0x16A258 |
| `.vutext` | 0x0026A260 | 0xD610 |
| `.data` | 0x00277900 | 0x2F1B8 |
| `.rodata` | 0x002A6B00 | 0x1A4E0 |
| `.lit4` | 0x002C1000 | 0x2F78 |
| `.sdata` | 0x002C3F80 | 0x1BD8 |
| `.sbss` | 0x002C5B80 | 0x8C |
| `.bss` | 0x002C5C80 | 0x1228C |

- File offset = address - 0xFF000 for the loaded sections. Entry point 0x00100008. No symbol table, no debug
  sections. `$gp` is 0x002C8FF0 (set in crt0; `.lit4` start + 0x7FF0).
- **Function count.** The Ghidra server's program has 4,780 functions (2026-11-28). A direct count on the
  executable gives 4,359 that are called or pointed to, and at most 6,130 with every unreferenced boundary.
  Splat labels 6,594 function starts in the single `asm` segment, which over-splits. Call it about 4,800 until
  the split is done.
- The Ghidra server holds this executable and the PAL one in its `SSX` repository.
- For scale: SSX Tricky has about 8,700-8,900 functions and SSX 3 about 13,500.

## First jobs, in order

1. **Settle the compiler** ([notes/compiler_versions.md](notes/compiler_versions.md)). *Done 2026-12-24 for
   game code: `ee-gcc 2.9-ee-991111`, `-O2 -fno-edge-lcm`. The first unit, `util/menu`, is split and
   ported from Tricky's source; see "State on 2026-12-24" below.*
2. **Mark the prebuilt libraries.** Find `crt0`, the Sony SDK objects, libc and libgcc in `.text` and give
   them named `asm` segments (`sce/libkernl/...`, `libc/...`, `libgcc/...`), as in SSX 3's yaml. They stay
   assembly, and the progress figures leave them out.
3. **Split game code into translation units** on evidence ([name_sources.md](name_sources.md)), and split
   the data sections to match. SSX 3's `scripts/propose_splits.py`, `carve_unit.py`, `split_data.py` and
   `docs/data_sections.md` are the tools and the method.
4. **Port the reporting**: `scripts/matching_report.py` and `progress.py` (MATCHING.md and
   `docs/progress.svg`, written by the pre-commit hook on main). *Done 2026-12-24.*
5. **Bring names over** from the sources, starting with the high-confidence rows of the match lists.
   For this game the order of sources is Tricky first, then SSX 3 (`docs/name_sources.md`). Re-run the
   matcher first: both lists predate most of SSX 3's and all of Tricky's naming work.
6. **Port the task server** (`tools/decomp_server/`, `docs/task_server.md`, `docs/agent_task_prompt.md`) when
   agents start taking functions.
7. **Sync names to the Ghidra server** the way SSX 3 does (`update-from-decomp.ps1` and the
   `ApplySplatSymbols.java` script on the server).

## Rules from the owner

- Never commit game data. `disc/`, `disc_*/`, `asm/` and `assets/` are git-ignored, and the pre-commit hook
  refuses them.
- The GitHub repository, when it exists, is private unless the owner says otherwise.
- Commit locally; push only when the owner asks.
- A session that uses worktrees removes each one when its work has landed (2026-12-17: finished worktrees
  filled the disk and took WSL down).
- Other decomp checkouts on the machine (`~/ssx3`, `~/ssxtricky`, `~/startrek`) belong to their own manager
  sessions. Read them freely; send their manager findings instead of editing them.

## Open decisions for the owner

- **GitHub.** The repository exists only locally. The name used in the docs is `GlitcherOG/SSXOGDecomp`.
- **Licence.** None was added. SSX 3 has no licence file; the Tricky repository got GPL-3.0.
- **Other versions.** The PAL executable (`SLES_500.30`) is in `disc_pal/`. SSX 3 added its PAL builds after NTSC-U, with `--version`; the same is assumed here. No Japanese or other build has been looked for.

## State on 2026-12-24

- **One unit is split: `util/menu`** (0x18DBD0-0x193428, 189 functions), started from SSX Tricky's
  `src/util/menu.cpp` (Tricky decomp commit 14b0829) with `scripts/port_tricky_unit.py` and then corrected
  against this game's assembly: 187 of 189 match. The two left are `drawBox__FG5tRectG4tRGBi` (98.5%, one
  instruction two places early) and `render__14cColorMenuItemG5tRect` (99.5%, two registers swapped). What
  differed from Tricky is in [notes/tricky_differences.md](notes/tricky_differences.md).
- **The headers that came with it** (`include/*.h`, `src/{_Unknown,bx,input,math,object,render,ui}/*.h`,
  `src/util/menu.h`) are Tricky's, each with a banner saying so. Their layouts, and names with a Tricky
  address in them, are **not** this game's (nearly all have been renamed or removed since, 2026-12-27).
  Check a class against this game's code before relying on it, and rename as units are split.
- **New tools**: `scripts/match_tricky.py` (pairs this game's functions with Tricky's by masked code, writes
  `docs/evidence/og_vs_tricky_exact.tsv`: 538 pairs, 394 with a Tricky name), `scripts/port_tricky_unit.py`
  (ports a Tricky unit onto a split unit here) and `scripts/names_from_diffs.py` (names callees and data from
  the diff of a near-match). Also `scripts/unit_bounds.py`, `scripts/align_tricky_unit.py` (pairs by opcode
  sequence) and `scripts/matching_report.py` / `progress.py`. Usage is at the top of each, and
  [decomp_workflow.md](decomp_workflow.md) lists them.
- **Next units by Tricky overlap** (pairs in the tsv, this game's address range): `object/railmannode` 42
  (0x1269B0-0x12F090), `bx/bxobjnode` 26 (0x185FD0-0x186DD8), `object/counternode` 21 (0x122180-0x122CA0),
  `util/huffwrite` 7 (0x2144F0-0x216038), `util/huffread` 5 (0x214260-0x2144D0). Tricky's unnamed unit
  `bx/text_002FB538` has 81 pairs but no source yet.
- **Traps met**: splat only writes the asm of a function that has an `INCLUDE_ASM` line, so a lost stub shows
  up as an undefined `func_...` at link time; after naming a symbol, rename its stub too and rebuild with
  `configure.py -c`. `symbol_addrs.txt` tags must be bare words (`tricky`), not `from:tricky`.

## Keeping up with the SSX Tricky decomp

The Tricky decomp is still improving its structure and naming, and this project's units, headers and names come
from it. **Last synced with Tricky commit `32a9e58f` (2026-12-25: names of
classes, functions, variables and vtables, and the members Tricky named since `74cfed23`; older members, enums and
constants are still to do).** At the start of a session and before
merging a batch:

1. `git -C ~/ssxtricky log --oneline 74cfed23..HEAD` (use the commit recorded above). If nothing is new, stop.
2. Re-run `python3 scripts/match_tricky.py`, then `python3 scripts/pair_tricky.py` (it also pairs functions whose code
   changed), and commit the new `docs/evidence/og_vs_tricky_*.tsv`.
3. Carry over what changed for the units split here: real names that replaced `func_<addr>`, `tu_<addr>` and
   `cUnknown<addr>` placeholders (`config/symbol_addrs.txt`, sources, headers; `scripts/rename_symbol.py`),
   unit names and splits, and header structure. Names tagged `tricky` in `symbol_addrs.txt` are the ones to
   re-check. A pair is a lead: compare virtual functions slot by slot (Tricky's classes often have more slots), and
   run `python3 scripts/check_refs.py` afterwards.
4. Update the commit recorded above.

## State on 2026-12-25

All of the game's own code is split; [MATCHING.md](../MATCHING.md) has the figures. What is left is filling in:

- **Riders and AI**: `ai/boarder`, `ai/ai`, `ai/computer` and the units around them (0x100130-0x122128), then the
  control and motion units (0x1367F8-0x145CC8). All wait for this game's layout of `cBoarder` and its handler and
  state classes in `src/ai/` (points 112 and 122 of [notes/tricky_differences.md](notes/tricky_differences.md)).
- **Front end**: `camera/bxcamera`, `fe/fe3dobject`, `fe/fe3dscreen`, `tu_001720C0` and `tu_00177900` have no C++ and
  have not been identified in writing.
- **Large drawing functions** in `ui/overlayman`, `ui/hudoverlay`, `ui/replayoverlay`, `render/ps2graphicsman` and
  `main/memcard`; the replay classes in `replay/replay`; the lesson manager (`main/lessonman`).
- **Open compiler questions**: none known. Variadic functions (notes/compiler_versions.md) and the `sq`/`lq` saves (point 125) are explained.

Helpers run on Sonnet, three at most, each in its own worktree; see "Keeping up with the SSX Tricky decomp" above
before starting a batch.

## State on 2026-12-27: names

- **The readability pass** goes through `src/` file by file: names, enumerations, a comment above each function. What
  each name rests on is in the commit messages. Descriptive names are tagged `descriptive` in
  `config/symbol_addrs.txt`; the names in this file and in `notes/` older than this section may be out of date.
- **The disc's text files are a source** beside the executable ([name_sources.md](name_sources.md)): the pad's controls,
  the sound banks' keys, the riders' animations, the cameras and the game's text by number.
- **Placeholders that are left, and what is known of each**, are in [unnamed_symbols.md](unnamed_symbols.md).
- **Still under a file name nobody knows**: the units in `src/_Unknown/`.
- **Next**: one declaration for each global, function and class instead of several that disagree. Different types can
  be what makes a function match, so a view that is needed stays, with a comment that says why.
