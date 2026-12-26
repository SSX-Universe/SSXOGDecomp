# The VU microprograms (`.vutext`, 0x26A260 to 0x277900, 54,944 bytes)

The programs of the two vector units have source: one text file per program in [src/render/vu](../../src/render/vu), which
`scripts/vuasm.py` assembles to retail's bytes. The section is data to the EE: DMA chains whose VIF codes (`MPG`) load the
programs into the units' micro memory. 6,391 instructions of 8 bytes, 51,128 bytes; the rest is DMA tags, VIF codes,
constants and padding.

Every program is annotated. **What a program computes, its input, its memory rows and how sure the meanings are is in the
header of its file**, as formulas that a port can be written from; this note has only what goes across the files.

## How it is built

- `vutext.vu` includes the programs in retail's order. The build turns it into an object like any other source file (rule
  `vu` in `configure.py`; the splat segment type is `tools/splat_ext/vu.py`), and `verify_build.sh` proves the bytes as part
  of the executable. The raw binary isn't used any more.
- `scripts/vuasm.py` has one table of instructions for both directions. It does no scheduling: the text has both halves of
  every instruction, stalls and `nop`s included. An encoding it doesn't know is an error. Its head describes the syntax.
  - `--self-test` checks the table both ways, without game data.
  - `--compare raw.bin` checks a source against raw bytes (the section's, cut out of the ELF at file offset 0x16B260).
  - `--disassemble` writes a first listing from raw bytes, `--listing` every instruction with its address.
- Nothing in the files is a raw word: all 54,944 bytes come from instructions, tags, codes and floats.
- How the code is cut into `MPG` packets is written down in the source (`.endmpg` / `.mpg`), since the cuts follow no rule.
- `.global` is a label the C++ sees by its address in the section (a chain to call), `.entry` one it sees by its address in
  micro memory (what `MSCAL` and `vcallmsr` start, divided by 8). The C++ uses only these names.
- `MATCHING.md` counts the bytes from source and the annotated programs in a row of its own. A file that is only a listing
  has to say so in its first line (`; A listing`).

## The chains

| ELF address | Unit | Instructions | Shader (`eVu1Shader`) | Chain | File |
|---|---|---|---|---|---|
| 0x26A260 | VU1 | 860 | 1, 8x8 patches | `gVu1Shader1Program` | `patch8x8.vu` |
| 0x26BD90 | VU1 | 821 | 2, 6x6 patches | `gVu1Shader2Program` | `patch6x6.vu` |
| 0x26D790 | VU1 | 743 | 3, 4x4 patches | `gVu1Shader3Program` | `patch4x4.vu` |
| 0x26EF20 | VU1 | 1,853 | 4, mixed patches | `gVu1Shader4Program` | `patchmixed.vu` |
| 0x272980 | VU1 | 588 | 5, models and strips | `gVu1Shader5Program` | `model.vu` |
| 0x273C20 | (data) | none | none: nothing refers to it | `D_00273C20` | `modeltest.vu` |
| 0x274670 | VU1 | 1,070 | 8 and 9, characters and their shadows | `gVu1Shader8Program` | `character.vu` |
| 0x276830 | VU1 | 152 | 6, particles | `gVu1Shader6Program` | `particle.vu` |
| 0x276D60 | VU1 | 89 | 7, snow | `gVu1Shader7Program` | `snow.vu` |
| 0x277090 | VU0 | 215 | not a shader | `gVu0Program` | `vu0.vu` |
| 0x277790 | (none) | none | a lone END tag, nothing refers to it | none | `vutext.vu` |
| 0x2777A0 | VU0 | none | ten rows of constants | `gVu0PatchSteps` | `vu0patchsteps.vu` |
| 0x277870 | | | 0x90 zeros to the end | none | `vutext.vu` |

The VU1 chains are one `RET` tag each, called from the frame's DMA list. Each first sets the double buffer
(`BASE`/`OFFSET`), which its file's header has as the two buffers.

The three patch programs with one level of detail are one source, `patchgrid.vu`, assembled with a grid of 4, 6 or 8 points:
the bytes prove it. The mixed program shares its larger half with them: `patchpoints.vu` (the points of a grid),
`patchstrips.vu` (triangle strips, new texture coordinates for a finished packet, projected coordinates) and `patchclip.vu`
(clipping). `patchrows.vu` names the memory rows of all four.

## Who loads and starts them

`cPS2DrawStateMan::WriteVu1ProgramSetup` (`render/bxps2tex`) calls a VU1 chain when the shader changes and sends the
constants after it. The program is then started by an `MSCAL` in the packet of whoever draws.

| Program | Started by | Entries |
|---|---|---|
| Patches | `cPS2BezierMan::DrawPatches` and `drawQueued` (`render/ps2bezierman`), through one table for each list | `Vu1Patch<size>Draw`, `DrawClipped`, `Project`, `ProjectClipped`; `DrawTexture` and `DrawTextureClipped` are in the tables but never started. `<size>` is 4x4, 6x6, 8x8 or Mixed |
| Models | `fixupModelChain` (`render/dmachain`); `RenderPointStrip` (`render/ps2graphicsman`) | `Vu1DrawModelFirst`, `Vu1DrawModelNext`; `Vu1DrawPointStrip` |
| Characters | `buildPackets` (`tu_001EB0E0`); `sendMatrices` (`tu_001EC068`) | `Vu1DrawRigid`, `Vu1DrawSkinned`; `Vu1SetupBones` |
| Their shadows | `drawUntextured`; `sendShadowMatrices` (both `tu_001EC068`) | `Vu1DrawRigidShadow`, `Vu1DrawSkinnedShadow`; `Vu1SetupShadowBones` |
| Particles | `cPS2GraphicsMan::RenderParticleEmitter` (`tu_001E0468`) | `Vu1DrawParticles` |
| Snow | `cPS2GraphicsMan::RenderSnowBoxFlakes` (`tu_001E0468`) | `Vu1DrawSnowBox` |

Every VU1 program puts out GS packets through `XGKICK`: they only draw, and nothing reads their results back.

The VU0 program is loaded once, at the start (`uploadVu0BootProgram`, from `bx/ps2main`), and its constants when the game
is made (`uploadVu0GameProgram`, from `main/game`). Game code depends on what it returns:

| Entry | Caller | What it decides |
|---|---|---|
| `Vu0TessellatePatch` | `cPatchTessellator::LoadBasis` | the 10 by 10 points of a patch for collision |
| `Vu0ClipBox` | `ClipBoxToView`, `ClipBoundBox`, `ClipBoxToGuardBand` | what is in view |
| `Vu0PointInTriangle` | `gIsPointInsideTri` | whether a point lies in a triangle, and on which edges it still does |
| `Vu0MultiplyMatrices` | none in the executable | |

## How sure the meanings are

The names of the inputs come from the C++ that fills them. The formulas in the headers were written as a second program and
compared with the real instructions in a simulator, on random input: every entry that the C++ starts, with the points, the
colours, the texture coordinates, the choice between drawing, dropping and clipping, and the clipped polygons. The simulator
isn't part of the repo. It rounds floats to the nearest, while the hardware cuts them off and has no infinities, so the last
bits of a result aren't covered. Where a header says "inferred" or "looks like", it is a reading and not a result.

Three things in retail's programs look like mistakes, and are kept, of course:

- Snow: from the second flake on, a flake's size and its place along `AxisX` use the same random number (`snow.vu`).
- Patches with 6 or 8 points a side, and mixed ones: the test for an empty polygon after the last clipping plane reads its
  register an instruction too early (`patchclip.vu`). The 4x4 program has a `nop` there.
- The test scene at 0x273C20 has another layout than the model program before it reads (`modeltest.vu`).

## The same programs in Tricky and SSX 3

Compared instruction by instruction with both games' `.vutext`:

| This game | SSX Tricky (offset in `.vutext`) | SSX 3 |
|---|---|---|
| Patches 8x8, 6x6, 4x4 and mixed | **the same**, every instruction (0x3190, 0x1790, 0x0, 0x4CC0) | 278 to 363 instructions in common |
| Models | 584 of 588 are in its program of 818 (0xA4D0) | 460 are in its program at 0x435BD0 |
| Test scene | **the same** bytes | |
| Characters | another program; 219 in common | another program; 178 in common |
| Particles | **the same** (0xC900) | none |
| Snow | **the same** (0xCE30) | none |
| VU0 | **the same** (0xD160) | all 215 are in its program of 488 (0x43BD00) |

"In common" counts runs of four or more equal instructions. The seven equal programs' files, their includes, `vuasm.py`,
`modeltest.vu` and `vu0patchsteps.vu` can go to the Tricky project as they are; the C++ names in the comments are ours.

## For a port

No other machine runs these, so each program needs an equivalent in C++ or as a shader. VU0's three subroutines come first,
because collision and visibility depend on them, down to which side of an edge a point counts for. The clipping in the VU1
programs only stands in for what a GPU does itself; what has to be kept is the lighting, the patches' points and their
stitched edges, the particles' path and the snow's random numbers.

## Not known

- Whether `Vu0MultiplyMatrices` was ever used. The executable's `vcallmsr` sites are the five callers above and one in Sony's
  library.
- What the texture-only entries of the patch programs were for. Their names follow from their places in the C++'s tables.
- What used the test scene.
- Why some instructions are there that nothing reaches (0x2A8 to 0x2D0 of the character program) or whose result nothing uses.
- The original names. All labels, register names and row names are ours.
