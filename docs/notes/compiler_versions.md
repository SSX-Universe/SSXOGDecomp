# Compiler and flags: what is known

**Nothing here is confirmed by a matching function yet.** `configure.py` holds a starting guess so the C++
build path works; settle it before decompiling in earnest.

## Evidence from the executable (checked 2026-12-19)

- **Sony SDK 1.6.x.** Library stamps: `PsIIlibkernl`, `libgraph`, `libdma`, `libcdvd`, `libipu`, `libmpeg`,
  `libsdr` 1620; `libpad`, `libmc` 1630. That is the mid-2000 toolchain, which shipped Sony's
  `ee-gcc 2.9-ee-991111` family.
- **GCC 2.x vtables.** The data sections hold about 2,700 vtable entries of the 8-byte
  `{short delta, short index, function}` form GCC 2.x uses.
- **Small data is used.** `.lit4` is 0x2F78 bytes (about 3,000 float constants) and `.sdata` 0x1BD8 bytes, so
  game code was compiled with the default `-G8`, reaching floats and small globals through `$gp`.
  SSX Tricky's decomp builds with `-G0`; that does not carry over.
- **No type-info names.** No GCC type-name strings were found, so the starting flags use `-fno-rtti`.
  (Tricky has type-info functions; this game appears not to.)
- **No `.gcc_except_table`**, so `-fno-exceptions`, as in SSX 3.

## Starting configuration

| | |
|---|---|
| Compiler | `ee-gcc2.9-991111-01` from decomp.me (the one the SSX Tricky decomp uses), native Linux, no wine |
| C flags | `-O2` |
| C++ flags | `-O2 -fno-exceptions -fno-rtti` |

The Tricky decomp's flags are `-O2 -G0 -fno-edge-lcm -fomit-frame-pointer`; try `-fno-edge-lcm` and
`-fomit-frame-pointer` here too.

## How to settle it

1. Split a file of small, self-contained functions (accessors, a maths helper).
2. Write the obvious C++ and compare under each candidate on decomp.me: `ee-gcc2.9-991111`,
   `ee-gcc2.9-991111a`, `ee-gcc2.9-991111-01`, and `ee-gcc2.96` in case a later compiler was used.
3. Check the things SSX 3 found to be compiler-specific: how `move` is encoded (`daddu` vs `addu`/`or`),
   short-loop padding, `$ra` saved with `sd` or `sq`, branch-likely use.
4. Record the result here, with the functions that prove it, and update `configure.py` and
   `scripts/setup.sh`.

EA's libraries may have been built with other flags or another compiler build than the game (in SSX 3 most
are `-G0` and one uses an older compiler). Expect per-library flags; SSX 3's `configure.py` shows how they
are attached to units.
