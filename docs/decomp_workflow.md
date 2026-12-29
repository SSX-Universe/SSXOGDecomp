# Decompiling functions: step-by-step workflow

This is the procedure for turning `INCLUDE_ASM` stubs into matching C++. It is the SSX 3 decomp's workflow
(`docs/decomp_workflow.md` in SSX-Universe/SSX3Decomp), cut down to what applies to this project today. The SSX 3
file is longer: it also covers that project's naming scripts, the task server, and a long list of GCC 2.95
matching techniques (`docs/hard_partials_lessons.md`, `docs/gcc_internals.md`). Use those as the reference, and
port a section here once it has been shown to hold for this game's compiler.

## Goals

- **The PS2 binary is the target.** A function is done when the compiler turns your C++ into the same
  instructions as retail `SLUS_200.95`, checked with objdiff. Nothing else counts as matching.
- **It is C++, written the way the original programmers wrote it.** Real classes with member functions,
  constructors and destructors, `this`, enums, `bool`, and member names. No C-style `func(int* param_1)`, no
  pointer arithmetic on raw offsets, no `extern "C"` in game code.
- **Keep the linked ELF byte-identical.** The `INCLUDE_ASM` line stays in place, and the C++ goes
  under `#ifdef SKIP_ASM` directly below it. The full build links the assembly. The dual build compiles the
  C++ into `obj/current` so objdiff can compare it with `obj/target`.

## Tools

All commands run inside WSL from the repo root, with `. venv/bin/activate`.

| Command | What it does |
|---|---|
| `python3 configure.py -a && ninja` | Runs splat, then builds the objdiff objects and the full link, incrementally. |
| `scripts/verify_build.sh` | The same, then compares `out/SLUS_200.95` with `disc/SLUS_200.95` and prints `IDENTICAL`. |
| `python3 scripts/rename_symbol.py <address> <name> ...` | Renames functions in `symbol_addrs.txt` (or adds them) and updates the matching `INCLUDE_ASM` lines in `src/`. |
| `python3 scripts/sort_symbols.py` | Sorts `config/symbol_addrs.txt` by address (the pre-commit hook checks it). |
| `python3 scripts/check_func.py <unit> <mangled symbol>` | Rebuilds one unit and diffs one function with objdiff. Prints `MATCH`, or a side-by-side listing with the differing rows marked `!!`. `--unit <unit>` prints one line per decompiled function. The rules for `MATCH` are in `scripts/match_rules.py`. |
| `python3 scripts/matching_report.py [--no-build] [--check]` | Writes `MATCHING.md` (a row per function) and `docs/progress.svg`, judged by the same code as `check_func.py --unit`. The pre-commit hook runs it on main; on `agent/*` branches it doesn't run. |
| `python3 scripts/progress.py [--units] [--no-build]` | Prints the same totals without writing anything. |
| `python3 scripts/check_strings.py [unit ...]` | Compares string literals, float constants and member-function pointers of decompiled functions with retail's (objdiff doesn't compare data bytes). |
| `python3 scripts/match_tricky.py` | Pairs this game's functions with Tricky's by masked code; writes `docs/evidence/og_vs_tricky_exact.tsv`. |
| `python3 scripts/unit_bounds.py <tricky unit>` | Shows where a Tricky unit's first and last functions fall in this game, to choose a new unit's bounds. |
| `python3 scripts/align_tricky_unit.py <unit> [--offsets]` | Pairs a split unit's functions with Tricky's by opcode sequence and writes a `--map` file; `--offsets` lists the member offsets that differ. |
| `python3 scripts/port_tricky_unit.py <unit> [--map FILE]` | Starts a unit from Tricky's source. It rewrites the `.cpp`: run it before any hand edit. |
| `python3 scripts/names_from_diffs.py <unit> [--apply]` | Names callees and data from the diffs of near-matches. It never puts a mangled name over a C name, and warns about other units that use a symbol it renames (fix those by hand). |
| `python3 scripts/find_candidates.py [max_insns] [path filter]` | Lists named functions in `src/` that have no C++ yet, smallest first. |
| `python3 scripts/vtable_slots.py <class\|0xVTABLE>` | Prints a retail vtable's slots in order, named from `symbol_addrs.txt`. |
| `asm/nonmatchings/<unit>/<symbol>.s` | The retail assembly of a function. Splat writes it only for functions listed in a source file's `INCLUDE_ASM` lines. |
| `docs/evidence/*.tsv` | Function pairs matched against SSX Tricky and SSX 3: name leads ([name_sources.md](name_sources.md)). |

Each script's docstring has its full usage. `check_strings.py`, `rename_symbol.py`, `find_candidates.py` and
`vtable_slots.py` are SSX 3 copies: if one of their assumptions doesn't hold here, fix the script.

## Procedure

### 0. Split first

A function can only be decompiled once it is in a `cpp` (or `c`) segment of `config/ssx_us.yaml`. Splits follow
the original translation units: a segment is named after the original source file (`ai/rider`), on evidence
([name_sources.md](name_sources.md)). When the original file isn't known, SSX 3's rule applies: don't invent a
file name; keep the code in an address-named unit until evidence places it.

After adding a segment, run `python3 configure.py -a`: splat creates `src/<unit>.cpp` with one
`INCLUDE_ASM("<unit>", func_XXXXXXXX);` line per function, and `scripts/verify_build.sh` must still print
`IDENTICAL`.

### 1. Pick a group of related functions

Pick a **class**, not scattered functions. Methods of one class share a header, and small accessors are quick
wins that pin down the layout. The functions of one class sit together in the executable.

### 2. Gather facts before writing code

1. Read the PS2 assembly of every function you will write. `asm/nonmatchings/<unit>/<name>.s` is the source
   of truth.
2. Look the class up in the name sources: its members, offsets, bases and method signatures.
3. For any virtual call (`lw vptr; lh delta,N(vt); lw fn,N+4(vt); jalr`), work out the slot. GCC 2.9x vtables
   have 8-byte entries and slot 0 is reserved, so offset `N` is the `N/8`-th virtual function in declaration
   order, counting from 1.

### 3. Name the functions

Give every function you write, and every function it calls, its real mangled name in
`config/symbol_addrs.txt`, with `python3 scripts/rename_symbol.py <address> <name>`. A call to a function that
is still named `func_XXXXXXXX` will not match, because objdiff compares relocation symbol names.

GCC 2.9x mangling, in short:

| Kind | Mangled form | Example |
|---|---|---|
| Method | `name__<len><Class><params>` | `getFocus__5cMenu`, `activate__8cMenuSysi` |
| Const method | `name__C<len><Class><params>` | `getMissionID__C19cBEMissionInterfacei` |
| Constructor | `__<len><Class><params>` | `__8cMenuSys`, `__16cReplayFrameList` |
| Destructor | `_$_<len><Class>` | `_$_8cMenuSys` |
| Plain function | `name__F<params>` | `GetHashValue32__FPc` |

- Basic types: `v` void, `b` bool, `c` char, `i` int, `Ui` unsigned int, `f` float, `P` pointer,
  `R` reference, `C` const.
- Class types are written as `<len><Name>`, for example `P8cMenuSys`.
- A repeated type is written `T<n>` (once) or `N<count><n>` (several times in a row), where `n` is the
  1-based index of the earlier parameter.
- Global `operator new` and `operator delete` are `__builtin_new` and `__builtin_delete`.

Then run `python3 configure.py -a` so splat regenerates `asm/nonmatchings` under the new names.

### 4. Write the header

Each `src/<dir>/<file>.cpp` gets a `src/<dir>/<file>.h` with the real class definitions: members in offset
order with offset comments (`/* 0x48 */ tMenuKeys Key;`), a comment marking where the vtable pointer sits,
enums with their real enumerator names, forward declarations for classes you don't need the inside of, and
one-line inline accessors where the evidence shows them.

### 5. Write the function

```cpp
#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    MenuSys = menuSys;

    // Items may have been removed since this menu was last open.
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }

    Items[FocusItem]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif
```

The full style rules are in [style_guide.md](style_guide.md).

### 6. Check, then iterate

```sh
python3 configure.py -a         # after symbol or INCLUDE_ASM changes (incremental)
python3 scripts/check_func.py util/menu onGainFocus__5cMenuP8cMenuSys
```

`MATCH` means done. Otherwise read the `!!` rows:

- **Same instructions in a different order (stores, loads):** reorder the source statements.
- **Missing or extra register moves, or a different `s` register:** change how values are held. Use a
  temporary, or the reverse, or reorder the conditions.
- **Call target is a `func_` name, or a different name:** fix `symbol_addrs.txt` and the declaration.
- **Different vtable offset:** the virtual declaration order is wrong.
- **`daddu` vs `addu`, `bnel`/`beql` branch likelies, `$gp` loads:** these come from the compiler. Don't
  hand-tune them; change the C++ until the compiler produces them.
- **An if/else arm sits after the other arm in retail:** it is the `else`. Invert the condition.

Don't give up on readability to force a match. If 10 attempts in a row make no progress, stop and follow
"When a function won't match" in [AGENTS.md](../AGENTS.md).

### 7. Verify the whole build

Before finishing a batch: `scripts/verify_build.sh` must print `IDENTICAL`.

## Things that bite

- **Never set `gp_value` in `config/ssx_us.yaml`.** SSX 3's rule; the build there breaks with it.
- **`$` in symbol names.** Destructors (`_$_8cMenuSys`) have `$` in their names. Quote them in shell
  commands. If a command passes through another shell layer, such as `wsl.exe` from Windows, write a `.sh`
  file and run that instead.
- **Two assemblers.** `INCLUDE_ASM` objects are assembled with binutils `as`; the compiled C++ in
  `obj/current` uses the compiler's own assembler, as retail did. This is set up in `configure.py`.
- **binutils 2.45** doesn't assemble the retail asm under `-mabi=eabi` (`$t4`-`$t7`). Use 2.42 (README).
- **`-fno-exceptions`** is required in SSX 3: without it every C++ object grows a frame table.
- **Float constants and string literals** aren't compared by objdiff. `check_func.py` and `check_strings.py`
  compare them; write the natural expression (`180.0f / kPi`) and check its bits.
- **Compiler flags are settled for game code** ([notes/compiler_versions.md](notes/compiler_versions.md)),
  not for libraries: in library code a near-match may still be a flag problem and not a source problem.
- **This game differs from Tricky in known ways** (surviving assertions, no application pointer, per-file
  inline copies, shifted layouts): read [notes/tricky_differences.md](notes/tricky_differences.md) first.
- **A near-match must still do what retail does.** Run `python3 scripts/behaviour_diff.py <unit>` before leaving one:
  a call or an offset only one side has is a mistake until shown otherwise.
- **Code ported from SSX Tricky** is marked `// NN%: SSX Tricky's source, not yet checked against this game's
  assembly.` Treat it as a draft: read this game's assembly, fix the C++, and remove the comment at `MATCH`.
