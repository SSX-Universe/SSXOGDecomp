# SSX (2000) decompilation

![Decompilation progress](docs/progress.svg)

A **matching decompilation** of SSX (2000) for the PlayStation 2: C++ source that compiles,
with the original toolchain, into a byte-identical copy of the game's executable. The target is the NTSC-U release
(`SLUS_200.95`, SHA-1 `72d85fcefffc2bcaa1eeacbc02a8965ababb6e92`).

**Status: decompiling.** The build splits the retail executable and links it back byte-identical, and the C++ is
compared with it function by function. Current figures are in [MATCHING.md](MATCHING.md). The project is set up
the same way as the [SSX 3 decompilation](https://github.com/SSX-Universe/SSX3Decomp), which is the reference for
layout, tooling, style and process; [docs/manager_brief.md](docs/manager_brief.md) has the state of the work.

The game was written in C++, so the decompiled code is C++ too: classes, member functions, constructors and
destructors with the original names wherever they can be recovered. This repository contains no game assets and
no original code; you need your own copy of the game to build it.

- Per-function status: [MATCHING.md](MATCHING.md)

## How it works

- **Splitting.** [splat](https://github.com/ethteck/splat) splits the executable into code and data segments
  (`config/ssx_us.yaml`), one C++ file per original translation unit.
- **Stubs.** Every function starts as an `INCLUDE_ASM(...)` stub that pulls in its original assembly. Decompiled
  C++ goes directly below the stub under `#ifdef SKIP_ASM`, so the linked build always uses the asm and stays
  byte-identical while the C++ is compared function by function with [objdiff](https://github.com/encounter/objdiff).
  A function counts as done when `scripts/check_func.py` reports `MATCH`.
- **Compiler.** Sony's `ee-gcc 2.9-ee-991111` with `-O2 -fno-edge-lcm` (default `-G8`), settled by matching functions, with two small patches to the compiler proper: variadic functions come out as retail's, and store motion works (EA library units only; `scripts/varargs_compiler.py`). The evidence is in [docs/notes/compiler_versions.md](docs/notes/compiler_versions.md).

## Why some code will stay assembly

Not everything in the executable was compiled from the game's source, so not everything gets decompiled:

- **The Sony PS2 SDK** (libkernl, libgraph, libdma, libcdvd, libmpeg, libipu, libpad, libmc, ...). The retail
  executable carries Sony's library stamps from SDK 1.6.2 and 1.6.3. EA received these libraries already compiled.
- **The toolchain's runtime**: `crt0`, libc and libgcc (soft-float, 64-bit division, the C++ runtime).

They are left as their original assembly, in named `asm` segments, and the progress figures count game code and
EA's own libraries only. EA's libraries (sound, file I/O, ...) are decompiled like the rest of the game.

## Where the names come from

The goal is the original source, not just matching instructions, so original names and file layout are taken from
evidence where it exists. Where none does, a descriptive name may be given once the code shows its purpose, and
such names are tagged as descriptive; otherwise the placeholder stays. The sources for this game, in order of trust, are in [docs/name_sources.md](docs/name_sources.md):

| Source | What it gives |
|---|---|
| **This executable** | Eight source file paths (all sound code) and the Sony library stamps. It has no symbols and no type-info names. |
| **SSX Tricky (2001)** | The direct sequel: type-info and vtable names in its PS2 executable, more builds, and its own decomp project. |
| **The SSX 3 decomp** | Names, class layouts, file splits and matching C++ for the engine code that survived into SSX 3. |
| **SSX On Tour (PSP) debug build** | DWARF types and a link map, for long-lived engine and library classes. |
| **Library knowledge** | The Sony SDK, the toolchain's libc and libgcc, EA's libraries. |
| **[SSX-Library](https://github.com/GlitcherOG/SSX-Library)** | The SSX games' file formats. |

**Placeholders:**

- `func_XXXXXXXX`: a function with no known name.
- `D_XXXXXXXX`: unnamed data.
- `UnknownXX[...]`: struct padding for members that aren't known yet.

Open questions about names go in [docs/unnamed_symbols.md](docs/unnamed_symbols.md), and functions
that don't match yet in [docs/problematic_functions.md](docs/problematic_functions.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | C++ sources and headers, one `.cpp` per original translation unit |
| `include/` | Shared headers (`common.h`, the `INCLUDE_ASM` macros, later the C library and SDK stand-ins) |
| `config/ssx_us.yaml` | The splat config: file splits and data sections |
| `config/symbol_addrs.txt` | Symbol names and addresses, mostly GCC 2.9x mangled names |
| `scripts/` | Build, checking and naming tools ([docs/decomp_workflow.md](docs/decomp_workflow.md) explains them) |
| `docs/` | Workflow, style guide, name sources, notes |
| `tools/` | The compiler and objdiff (downloaded, git-ignored) |

## Building

You need Linux (WSL2 works), wine, binutils for `mips-linux-gnu`, and the files from an NTSC-U disc.

### Setup (Ubuntu or WSL2)

1. Clone the repository somewhere on the Linux filesystem (not under `/mnt/c` on WSL):
   ```bash
   git clone https://github.com/SSX-Universe/SSXOGDecomp
   cd SSXOGDecomp
   ```
2. Install the dependencies:
   ```bash
   sudo dpkg --add-architecture i386
   sudo apt-get update
   sudo apt install -y binutils-mips-linux-gnu ninja-build wine python3-venv cpp
   ```
3. Download the compiler (it goes into `tools/cc/`):
   ```bash
   ./scripts/setup.sh
   ```
4. Copy the files from your NTSC-U disc into the `disc` directory the script made (`disc/SLUS_200.95`).
5. Set up the Python environment:
   ```bash
   python3 -m venv venv
   . venv/bin/activate
   pip install -r requirements.txt
   ```
6. Get [objdiff-cli](https://github.com/encounter/objdiff/releases) and put it at `tools/objdiff/objdiff-cli`
   (needed by `scripts/check_func.py`, not by the build).

Use binutils 2.42 or older: binutils 2.45 maps `$t4`-`$t7` to the n32 registers under `-mabi=eabi`, so the
retail assembly doesn't assemble. If your distribution ships 2.45, unpack 2.42 somewhere and put it first on
`PATH` at the end of `venv/bin/activate`.

### Build

```bash
. venv/bin/activate
python3 configure.py -a && ninja        # incremental: objdiff objects (obj/target, obj/current) and the full link
python3 configure.py -c && ninja        # clean, then the full link only
scripts/verify_build.sh                 # does the full link and prints IDENTICAL when out/SLUS_200.95 matches
```

## Contributing

- [docs/decomp_workflow.md](docs/decomp_workflow.md): picking functions, recovering names and layouts, checking
  matches.
- [docs/style_guide.md](docs/style_guide.md): how the C++ is written and named.
- [AGENTS.md](AGENTS.md): the rules that keep the build matching, for people and AI agents alike.

Enable the pre-commit hook once per clone:

```bash
git config core.hooksPath scripts/hooks
```

## License

The code in this repository is released under the [GNU General Public License v3.0](LICENSE). It doesn't cover
SSX itself: the game's executable, disc data and assets belong to Electronic Arts, and none of them are included
here.
