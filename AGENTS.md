# SSX (2000) decompilation: guide for agents

This repository is a matching decompilation of **SSX (2000) for the PlayStation 2**. The target is
the NTSC-U executable `SLUS_200.95` (SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92`). The goal is C++
source that compiles with the original toolchain into a byte-identical executable.
The game was written in C++, so the decompiled code is C++ too: classes, member functions, constructors and
destructors, enums, and the original names. Don't use C-style `param_1` code or `extern "C"`.

**The SSX 3 decompilation ([SSX-Universe/SSX3Decomp](https://github.com/SSX-Universe/SSX3Decomp)) is the gold
standard for this project.** Layout, build interface, scripts, style, naming rules and review process are the
same here. When something isn't written down in this repository yet, do it the way SSX 3 does it, and port the
script or the doc section over rather than inventing a different way.

**Status: decompiling.** Current figures are in [MATCHING.md](MATCHING.md). Read [docs/manager_brief.md](docs/manager_brief.md)
first: it lists what is set up, what was verified, the open decisions and the first jobs.

**To decompile functions, follow [docs/decomp_workflow.md](docs/decomp_workflow.md).** Write code and
choose names following [docs/style_guide.md](docs/style_guide.md). Where names come from, and which source
wins, is in [docs/name_sources.md](docs/name_sources.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | C++ sources and headers, one `.cpp` per original translation unit. Each function is an `INCLUDE_ASM(...)` stub; decompiled functions add their C++ under `#ifdef SKIP_ASM` directly below the stub. |
| `config/ssx_us.yaml` | The splat config: the file splits (`cpp` segments) and data sections. |
| `config/symbol_addrs.txt` | Symbol names and addresses, mostly GCC 2.9x mangled names. Kept sorted by address (`scripts/sort_symbols.py`). |
| `config/lib_symbol_addrs.txt` | The same for prebuilt library code (Sony SDK, libc, libgcc). |
| `configure.py` | Runs splat and writes `build.ninja`. `-a` builds everything incrementally, `-o` objects only (`obj/target` = retail asm, `obj/current` = your C++) for objdiff, `-c` cleans first. |
| `asm/` | Splat output (generated, git-ignored). `asm/nonmatchings/<unit>/<func>.s` holds the retail asm of each stub. |
| `scripts/` | Build, checking, reporting and naming tools ([docs/decomp_workflow.md](docs/decomp_workflow.md), "Tools"). Some SSX 3 copies are still unused here. |
| `docs/notes/` | Notes on what functions, globals and objects do. These are leads, not truth. |
| `docs/evidence/` | Match lists against the other SSX games, used as name leads. |
| [SSX-Library](https://github.com/GlitcherOG/SSX-Library) | External C# library that reads and writes the SSX games' file formats. Use it to name file-related code: loaders, parsers, chunk and record structs and their fields. Check field order and sizes against the PS2 asm. |
| `disc/` | The retail NTSC-U disc files (`disc/SLUS_200.95` is the build target). Git-ignored. |
| `disc_pal/` | The PAL executable `SLES_500.30` (SHA-1 `6131119f766097491e2ebc4a5a9b918dfa3a4d4d`) and its `SYSTEM.CNF`, for cross-checks and a later PAL build. Git-ignored. |

## Building

Build inside WSL or Linux, from the repo root (setup steps are in [README.md](README.md)):

```sh
. venv/bin/activate
python3 configure.py -a && ninja        # everything, incrementally: objdiff objects + the full link
scripts/verify_build.sh                 # the same, then compares out/SLUS_200.95 with disc/SLUS_200.95
```

## Rules that keep the build matching

- Keep each `INCLUDE_ASM` line when adding C++. The linked build uses the asm, objdiff compares the C++.
- A function counts as done only when `scripts/check_func.py` reports `MATCH`.
- Before finishing a batch, run `scripts/verify_build.sh`; it must print `IDENTICAL`.
- Don't set `gp_value` in the yaml, and don't change the assembler rules in `configure.py`.
- When another build or another game disagrees with this game's retail PS2 assembly, the PS2 assembly wins.
- Never commit game data: nothing from `disc/` or `disc_*/`, no extracted assembly (`asm/`), no SDK files.
- Splat writes the source file of a new `cpp` segment itself; `configure.py` then shortens the folder in its
  `INCLUDE_ASM` lines to the unit path (`INCLUDE_ASM("ai/rider", func_00123456);`). Write new lines that way.
- `config/symbol_addrs.txt` stays sorted by address; the pre-commit hook checks it. Enable the hook once per
  clone with `git config core.hooksPath scripts/hooks`.
- Commit locally. Push only when the owner asks.

## Unnamed symbols

[docs/unnamed_symbols.md](docs/unnamed_symbols.md) is the to-do list of the functions and
variables that still have placeholder names (`func_`, `D_`, `jtbl_`, raw `$gp` offsets) in code already
examined. When you work on a function, add any unnamed function or variable it uses to that list, with
what you learned about it. When you name one, remove it from the list.

## When a function won't match

If a function isn't at `MATCH` and your last 10 attempts made no progress (the match percentage and the
`!!` rows stay the same), stop working on it:

1. **Record it** in [docs/problematic_functions.md](docs/problematic_functions.md). Give the unit, the
   mangled symbol, the best match percentage, what still differs, and what you tried.
2. **Decide whether your best version does the same thing as the original.** Compare the logic against the
   retail asm: same reads and writes, same calls with the same arguments, same branches and return values.
   - **Same behaviour, different instructions**: leave the readable version in place under `#ifdef SKIP_ASM`,
     and put a comment above it with the percentage and pointing to the entry in `problematic_functions.md`.
   - **Different behaviour**: comment out the incorrect version, keep it in the file with notes on what you
     tried and where it goes wrong, and replace it with code that does exactly what the asm does, even if
     it's a less readable, literal transcription. Mark it in `problematic_functions.md` too.

Either way the `INCLUDE_ASM` line stays, so the linked build keeps matching.

## Roadmap

1. Settle the compiler and flags ([docs/notes/compiler_versions.md](docs/notes/compiler_versions.md)). Done for game code, 2026-12-24.
2. Split `.text` into translation units and mark the prebuilt libraries (Sony SDK, libc, libgcc) as `asm`.
3. Port the SSX 3 tooling this needs: the task server and the remaining naming scripts (`matching_report.py`
   and `progress.py` are ported).
4. Bring names over from the sources in [docs/name_sources.md](docs/name_sources.md).
5. Decompile, the SSX 3 way.
6. Other versions of the game, from the same source tree with `--version`, after NTSC-U.

## Created names

Mark every name you make up, or the progress graph counts it as an original one: `descriptive` in the comment of its
`config/symbol_addrs.txt` line, or `# descriptive` after the file's entry in `config/ssx_us.yaml`. A name SSX Tricky's
decomp marks that way is created here too. Names with `Unknown` in them need no mark. `scripts/name_progress.py` has the
details.
