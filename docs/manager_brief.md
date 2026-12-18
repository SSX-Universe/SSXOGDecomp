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

- **The compiler and its flags** are a starting guess. No function has been decompiled, so nothing proves
  them. See [notes/compiler_versions.md](notes/compiler_versions.md).
- **The copied scripts have not been run here.** They assume things about SSX 3 (the yaml layout, `$gp`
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

1. **Settle the compiler** ([notes/compiler_versions.md](notes/compiler_versions.md)).
2. **Mark the prebuilt libraries.** Find `crt0`, the Sony SDK objects, libc and libgcc in `.text` and give
   them named `asm` segments (`sce/libkernl/...`, `libc/...`, `libgcc/...`), as in SSX 3's yaml. They stay
   assembly, and the progress figures leave them out.
3. **Split game code into translation units** on evidence ([name_sources.md](name_sources.md)), and split
   the data sections to match. SSX 3's `scripts/propose_splits.py`, `carve_unit.py`, `split_data.py` and
   `docs/data_sections.md` are the tools and the method.
4. **Port the reporting**: `scripts/matching_report.py` and `progress.py` (MATCHING.md and
   `docs/progress.svg`; the pre-commit hook already calls the report once the script exists).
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
