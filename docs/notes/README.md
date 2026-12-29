# Notes

Working notes on what functions, globals and objects in `SLUS_200.95` do, and on the toolchain. They are leads, not
truth: when a note and the assembly disagree, trust the assembly.

- Every address is an EE virtual address, the value splat uses as vram (file offset + `0xFF000`), written as
  eight hex digits: `0x002227D0`.
- Struct offsets are written as `+0x1A4`.

| File | Contents |
|---|---|
| [compiler_versions.md](compiler_versions.md) | What is known about the compiler and flags, and how to settle them |
| [libraries.md](libraries.md) | The EA and Sony libraries in the executable |
| [tricky_differences.md](tricky_differences.md) | What differs from SSX Tricky, and what made functions match |
| [vu_programs.md](vu_programs.md) | The VU microprograms: their source in `src/render/vu`, who starts them, how sure the meanings are |

The SSX 3 decomp keeps one note per subsystem, struct and library here (`docs/notes/` in
SSX-Universe/SSX3Decomp). Follow the same layout as notes are added.
