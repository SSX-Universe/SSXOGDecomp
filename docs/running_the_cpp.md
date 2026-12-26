# Running the C++

`scripts/link_cpp.py` links an ELF that could stand in for the game's `SLUS_200.95`. **No such ELF has been run**:
there is no emulator here. What has been checked is in the files themselves (`scripts/check_cpp_elf.py`).

The ELFs hold game data. They go to `out/cpp/` (ignored by git). Don't commit or share them.

## Building

Build the normal target first (`python3 configure.py -a && ninja`, or `scripts/verify_build.sh`): the link takes its
objects from there and changes nothing in it. Then:

| mode | command | result in `out/cpp/` | what is in it |
|---|---|---|---|
| a, unpadded | `python3 scripts/link_cpp.py --asm --no-pad` | `SLUS_200.95.asm.elf` | retail's code, this link's script |
| a, moved | `python3 scripts/link_cpp.py --asm` | `SLUS_200.95.asm.elf` | retail's code, padding between units |
| b | `python3 scripts/link_cpp.py --matching --stub-missing` | `SLUS_200.95.matching.elf` | C++ for units where every function matches |
| c | `python3 scripts/link_cpp.py --stub-missing` | `SLUS_200.95.elf` | C++ for every unit |

The two mode a builds have the same file name; use `--name X` to keep both. `--pad` adds the padding to b or c.
`--units PATTERN` takes only the matching units from C++, `--exclude PATTERN` all but those (both repeatable; unit
names are paths under `src/` without the extension, e.g. `'ai/*'`).

After any link, check the result (give the mode or the `--name`):

    python3 scripts/check_cpp_elf.py asm        # or matching, cpp, X

## What the check covers

It reads retail's ELF, the new one, both sets of symbols and the objects' relocations, and reports:

- words that should hold an address and don't reach the same name and offset as in retail (relocations, `lui`/`%lo`
  pairs followed along the control flow, `$gp` offsets, the words and halves patched after the link);
- words of code and data with neither a relocation nor a patch that changed, or that hold the old address of
  something that moved;
- `jal`/`j` targets that aren't function starts, data pointers into code with no label there, jump tables that leave
  their function, virtual table slots that hold something else than retail's function;
- constructor and destructor lists (order and entries), alignment, overlaps, the range the start-up code clears.

It does not run anything, so it says nothing about what the C++ does. It also can't see an address that the code
computes from a plain number in a way it does not follow, or a distance between two separately placed objects that the
code assumes without naming the second one.

Its notes are not failures:

- words in the C++ objects' own data that have the shape of an address (73 in mode c). They were only sampled: the
  ones seen are trick bytes, flags and string bytes. A pointer written as a constant in the source would show here;
- four VU words that have the shape of a DMA tag's address (inside the VU programs, most likely instructions);
- two `%lo` uses in library code (0x266A88, 0x266AA8) whose `lui` it does not find;
- names the C++ keeps in storage of its own (static variables that have a retail name). Each is a second copy:
  harmless only if no assembly reads retail's.

## Words that look like addresses

`config/link_cpp_pointers.txt` records the decisions. `word` lines are pointers that splat or the assembly holds as
numbers, moved by the link. `number` lines are values that only look like addresses, with the reason; where splat
wrote one as a pointer (the end of a "(BX)" string, trick records), the link puts retail's value back.

## Testing with an emulator

You need your own disc of the NTSC-U game (SLUS-200.95) and your own BIOS. The ELF replaces only the executable; the
game still loads everything else from the disc. PCSX2 can boot a given ELF with a disc in the drive (`-elf` on the
command line in current versions). Keep the console output visible: the game's messages are the first clue. PCSX2
identifies games by the ELF's checksum, so its per-game fixes and patches may not apply to these builds; if something
looks wrong, compare with retail's ELF booted the same way, with the same settings.

Test in this order, and go on only when a step behaves like retail:

0. Retail's own ELF, booted the same way. This tests the method.
1. a, unpadded. A failure here is in the ELF's headers or this link's script and patches.
2. a, moved. A failure here is an address the link did not move (or a fixed one the code relies on). The code is
   retail's, so the C++ is not involved. With padding the heap is about 640 KB smaller than retail's: running out of
   memory while loading a course may be that and nothing else.
3. b, then b with `--pad`. A failure here but not in 2 is in how C++ and splat's data are put together (data
   definitions, constructors, names), or in a function counted as matching that differs once linked.
4. c. Failures here are expected: see below.

For each step try: start-up, the movies, the front end, loading a course, a race or show-off run with computer riders,
replay, pause and options, saving and loading a memory card, returning to the front end.

### Bisecting

When b works and c does not, halve the set of C++ units:

    python3 scripts/link_cpp.py --matching --stub-missing                      # known good
    python3 scripts/link_cpp.py --stub-missing --units 'ai/*' --name t         # only ai from C++
    python3 scripts/link_cpp.py --stub-missing --exclude 'ai/*' --name t       # everything but ai
    python3 scripts/check_cpp_elf.py t

Directories first (`ai camera main object sound ui`, and so on: `ls src`), then the units of the guilty one. Several
patterns may be given. Inside a unit, `python3 scripts/compare_run.py --unit <unit>` runs each function that does not
match against retail's, and `MATCHING.md` lists them.

## Known not to work, or unproven

- Nothing here has been booted.
- Functions whose C++ does not match retail (`MATCHING.md`) may be wrong in mode c. `compare_run.py` finds some
  differences; it does not run callees, and some functions it covers only in part.
- 23 names are undefined and set to 0 by `--stub-missing`. They are in virtual tables that no code uses
  (`docs/notes/tricky_differences.md`, points 241 and 243).
- The heap starts later than retail's (by about 32 KB in b and 280 KB in c, 640 KB in a moved), so there is that much
  less of it. Whether the fullest course still fits is not known.
- Code that depends on its own speed or size (timing loops, interrupt handlers, DMA from code memory) has not been
  examined beyond what the check covers.
- The constructors run in retail's order, but those of a unit taken from C++ are only as good as their C++. Two of
  them don't match (in `ai/boarder` and `fe/fe3dtrackselectscreen`, both constant colours and vectors); their comments in
  the source say the stored values are retail's.
