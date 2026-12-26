# Compiler and flags: what is known

**Settled on 2026-12-24 by matching functions**, as far as the game's own C++ goes:

| | |
|---|---|
| Compiler | Sony `ee-gcc 2.9-ee-991111` (decomp.me's `ee-gcc2.9-991111`), native Linux, no wine |
| Changed | two places in the compiler proper: a test for variadic functions, and a call that disables store motion (below; `scripts/varargs_compiler.py`) |
| Assembler | the same build's `as` (`tools/cc/ee-991111/ee/bin/as -O2 -mabi=eabi`) |
| C flags | `-O2 -fno-edge-lcm`, default `-G8` |
| C++ flags | the same plus `-fno-exceptions -fno-rtti` |

`configure.py` and `scripts/setup.sh` use this. It is what behaves like the original; whether EA passed
`-fno-edge-lcm` or had a build without that pass can't be told from the output.

## Evidence from the executable (checked 2026-12-19)

- **Sony SDK 1.6.x.** Library stamps: `PsIIlibkernl`, `libgraph`, `libdma`, `libcdvd`, `libipu`, `libmpeg`,
  `libsdr` 1620; `libpad`, `libmc` 1630. That is the mid-2000 toolchain, which shipped Sony's
  `ee-gcc 2.9-ee-991111` family.
- **GCC 2.x vtables.** The data sections hold about 2,700 vtable entries of the 8-byte
  `{short delta, short index, function}` form GCC 2.x uses.
- **Small data is used.** `.lit4` is 0x2F78 bytes (about 3,000 float constants) and `.sdata` 0x1BD8 bytes, so
  game code was compiled with the default `-G8`, reaching floats and small globals through `$gp`
  (`$gp` = 0x002C8FF0). SSX Tricky's decomp builds with `-G0`; that does not carry over.
- **No type-info names** and **no `.gcc_except_table`**: `-fno-rtti -fno-exceptions`.

## Evidence from matching (2026-12-24)

### Instruction statistics of the retail `.text`

| Check | Count | Meaning |
|---|---|---|
| `div.s` after two `nop`s | 10 of 586 (107 sit in a delay slot) | not `991111-01`, whose compiler always writes the two-`nop` form |
| `move` encoding | all 26,890 are `daddu` | EE GCC's assembler, as in SSX 3 |
| `$ra` saved with | `sd` 3,503 times, `sq` once | no 128-bit register saves |
| `mtc1` followed by `nop` | 1,778 of 5,522 | |
| `c.cond.s` followed by `nop` | 2,621 of 2,919 | |

### Fourteen small functions written from SSX 3's source

Compared with the retail bytes under each compiler (compilers from the SSX Tricky decomp's `tools/cc`):

| Compiler and flags | Match |
|---|---|
| `990721 -O2` | 13 of 14 |
| `991111`, `991111-01`, `991111b` `-O2` | 12 of 14 |
| any of them with `-G0` | two more fail (`$gp`-relative globals), so the default `-G8` is right |
| `-O1` | 4 of 14 |
| `-O3`, `-fforce-addr`, `-fomit-frame-pointer` added to `-O2` | no change |

`reset__14cSplashManager` (0x118CF0) fails under every one: the stores come out in another order. Not solved.

### util/menu, 127 functions ported from SSX Tricky's source

Matches before any external symbol was named (so the sets compare fairly):

| Compiler (`cc1plus`) | Flags | Assembler | Match |
|---|---|---|---|
| `990721` | `-O2` | own | 72 |
| `990721` | `-O2` | `991111` | 72 (same set) |
| `990721` | `-O2` | `991111-01` | 70 |
| `991111` | `-O2` | own | 69 |
| `991111-01` | `-O2` | own | 69 |
| **`991111`** | **`-O2 -fno-edge-lcm`** | **`991111`** | **76** |
| `991111-01` | `-O2 -fno-edge-lcm` | `991111` | 74 |
| `991111-01` | `-O2 -fno-edge-lcm` | own | 73 |

The winning set contains every function `990721` matches, plus `__15cExpandMenuItem`,
`__15cExpandMenuItemiP9cMenuItem`, `input__12cIntMenuItem` and
`setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag`. Why each loses:

- **`990721`** has no `-fno-edge-lcm` and writes short loops as `bnel` with the first instruction copied
  into the delay slot; retail has the `991111` form (a plain branch, padded with `nop`s by the assembler).
- **`991111` without `-fno-edge-lcm`** moves loop-invariant loads differently from retail (the extra miss of
  the fourteen-function test, `setMinMax__12cIntMenuItemii`, is this).
- **`991111-01`** writes `div.s` with two `nop`s before it, and its `as` pads differently.

To repeat a row: set `CC_DIR` and the flags in `configure.py`, pick the assembler with
`SSXOG_AS_DIR=<compiler dir>`, run `python3 configure.py -c -a` and `scripts/check_func.py --unit util/menu`.

## Variadic functions: solved with a one-byte change (2026-12-26)

Retail's variadic functions store the four float argument registers next to the saved integer argument registers
(`cFont::text(int, int, const char*, ...)` at 0x1A0FC0: `swc1 $f12/$f14/$f16/$f18` at 0x40-0x4C of the frame, then
`sd $t0-$t3` at 0x50-0x68). `ee-gcc 2.9-ee-990721` does that; `2.9-ee-991111` never does, with any flag or source form.

The two builds' `assign_parms()` are the same code but for one test. Before saving the float registers 990721 tests
`MASK_SOFT_FLOAT` (0x100); 991111 tests `MASK_SOFT_FLOAT | MASK_5900` (0x200100), so it skips the save on the R5900. No
option clears only that bit. So **EA's compiler was a build from between July and November 1999**, with 991111's code
generation but before that change. Nobody has such a build.

`scripts/varargs_compiler.py` (run by `configure.py`) copies our 991111 to `tools/cc/ee-991111-patched` and takes the bit out
of that test, one byte in `cc1plus` and in `cc1`. Measured over all 287 units: 27 functions match that didn't (every variadic
function there is), none is lost and no other function's score changes. Using 990721 itself loses 487 matches.

**This is not a compiler anyone shipped.** On decomp.me and with the unmodified 991111 these 27 differ by the four stores and
what follows from them.

## Store motion in EA's libraries (2026-12-26)

Retail's REAL library sinks stores to global variables: `reserveop` keeps the new `opcount` in a register and stores it in both
arms of the test that follows, and `UNBTREE_decode` stores its source pointer once in the epilogue for two different paths. That
is the edge-based store motion pass (`-fedge-sm`, on by default, run only with `-fedge-lcm`). The pass is in 991111, but it never
does anything there. `gcse_main()` ends like this:

    free_reg_set_mem (); free_basic_block_vars (0); end_alias_analysis ();
    if (!optimize_size && flag_edge_lcm && flag_edge_sm) store_motion ();
    free_bb_mem (); free_basic_block_vars (0);

The first `free_basic_block_vars (0)` sets the number of basic blocks to 0, so `store_motion()` looks at none. `990721` has no
store motion and frees the blocks once, at the same place, so this isn't an older behaviour that was lost: the pass was added
behind a leftover call. `991111-01` has the same order, and the Windows build `991111b` doesn't move stores either. EA's library
compiler had a working pass, so again a build that nobody has.

`scripts/varargs_compiler.py` blanks out that first call (5 bytes, at 0x813F587 in both `cc1plus` and `cc1`). Measured over all
5,752 functions with unchanged source:

| | Before | With store motion |
|---|---|---|
| `reserveop` | 90.2% | MATCH |
| `REAL__inittimer` | 84.9% | MATCH |
| `UNBTREE_decode` | 69.7% | 95.2% |
| `ASYNCFILE_load` | 85.1% | 93.5% |
| `ASYNCFILE_read` | 89.4% | 95.9% |
| `ASYNCFILE_loadat` | 96.7% | 95.7% |
| `MEM_validateclass` | 96.2% | 89.7% |

No match is lost. The two that fall had source shaped to do without the pass. Only five library units compile differently
(`memvalid`, `inittmr`, `filesys`, `hlafile`, `unbtree`); every unit of the game itself gives the same assembly, but for the
random names of static initialisers, because `-fno-edge-lcm` turns the pass off. So one patched compiler serves all units except
speech, which uses 990721.

## Not checked

- **`ee-gcc2.9-991111b`** (SN's Windows build, needs wine) on util/menu. It tied with `991111` on the
  fourteen functions.
- **Libraries.** EA's libraries and Sony's may have other flags or another compiler (in SSX 3 most are `-G0`
  and one uses an older compiler). Expect per-library flags; SSX 3's `configure.py` shows how they are
  attached to units. Nothing here has been tried on library code.
- **`-fforce-addr`**, which SSX 3 uses: no effect on the fourteen functions, not tried on util/menu.
