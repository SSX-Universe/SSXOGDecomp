# The VU microprograms (`.vutext`, 0x26A260 to 0x277900, 54,944 bytes)

A survey (2026-12-26). The section is still one raw binary (`textbin` in the splat config), and none of it has source.
It is data to the EE: DMA chains whose VIF codes (`MPG`) load the programs into the vector units' micro memory.
6,391 instructions of 8 bytes, 51,128 bytes; the rest is DMA tags, VIF codes, constants and padding.

How it was read: the DMA tags and VIF codes were walked from the start, and they end exactly at the section's end. Program
ends are the instructions with the E bit, and `XTOP` and `XGKICK` were read from the instruction words. The entry points
come from the C++ that starts the programs. What each program does inside has not been worked out; see "Not known".

## The chains

| ELF address | Runs to | Unit | Instructions | Micro memory | Shader (`eVu1Shader`) | Our name |
|---|---|---|---|---|---|---|
| 0x26A260 | 0x26BD90 | VU1 | 860 | 0x0-0x1AE0 | 1, 8x8 patches | `gVu1Shader1Program` |
| 0x26BD90 | 0x26D790 | VU1 | 821 | 0x0-0x19A8 | 2, 6x6 patches | `gVu1Shader2Program` |
| 0x26D790 | 0x26EF20 | VU1 | 743 | 0x0-0x1738 | 3, 4x4 patches | `gVu1Shader3Program` |
| 0x26EF20 | 0x272980 | VU1 | 1,853 | 0x0-0x39E8 | 4, mixed patches | `gVu1Shader4Program` |
| 0x272980 | 0x273C20 | VU1 | 588 | 0x0-0x1260 | 5, models and strips | `gVu1Shader5Program` |
| 0x273C20 | 0x274670 | (data) | none | none | none: nothing refers to it | none |
| 0x274670 | 0x276830 | VU1 | 1,070 | 0x0-0x2170 | 8 and 9, characters and their shadows | `gVu1Shader8Program` |
| 0x276830 | 0x276D60 | VU1 | 152 | 0x0-0x4C0 | 6, particles | `D_00276830` |
| 0x276D60 | 0x277090 | VU1 | 89 | 0x0-0x2C8 | 7, snow | `gVu1Shader6Program` |
| 0x277090 | 0x277790 | VU0 | 215 | 0x0-0x6B8 | not a shader | `D_00277090` |
| 0x277790 | 0x2777A0 | (none) | none | none | a lone END tag, nothing refers to it | none |
| 0x2777A0 | 0x277870 | VU0 | none | data 0x10-0x19 | ten rows of constants | `D_002777A0` |
| 0x277870 | 0x277900 | | | | zeros | |

`gVu1Shader6Program` is the program of shader 7, and shader 6's has no name: the two should be renamed.

- The VU1 chains are one `RET` tag each, called from the frame's DMA list. Each first sets the double buffer
  (`BASE`/`OFFSET`): 0x39C/0x32 for the patches, 0x18/0x1BD for models, 0xBE/0x16A for characters, 7/0x14 for particles,
  7/9 for snow. Particles and snow also unpack a GIF tag into each of their two output buffers (0x2F and 0x215; 0x19 and
  0x209).
- 0x273C20 unpacks 18 vectors to address 0 and 144 to 0x18. The first 14 look like a frame's matrices, screen scale and
  offset, and lights so it is most likely a test scene for the program before it (0x18 is that
  program's `BASE`). Tricky has the same bytes.
- 0x2777A0 is `(t^3, t^2, t, 1)` for t = 0, 1/9 ... 1: the steps at which the VU0 program evaluates a bicubic patch.

## Who loads and starts them

`cPS2DrawStateMan::WriteVu1ProgramSetup` (`render/bxps2tex`) calls a VU1 chain when the shader changes and sends the
constants after it. The program is then started by an `MSCAL` in the packet of whoever draws. Addresses are bytes in
micro memory.

| Program | Started by | Entries | Input | Constants from the setup |
|---|---|---|---|---|
| Patches (1-3) | `cPS2BezierMan` (`render/ps2bezierman`), `Programs` tables | 0x0, 0x28, 0x50, 0x68, 0x80, 0xE0 | the patch's data by reference, lights | clip matrix, screen scale and offset, 128s, four GIF tags, the list's table from `cPS2BezierMan::Tables` |
| Mixed patches (4) | the same | 0x0, 0x28, 0x50, 0x68, 0x80, 0x180 | the same | the same |
| Models (5) | `fixupModelChain` (`render/dmachain`); `RenderPointStrip` | 0x130, 0x1E0; 0x5D8 | the model's own chain; a strip of `tBxVertex` behind a GIF tag and a count | matrices at 6, GIF tags at 0x3C8 and 0x3E4 |
| Characters (8) | `tUnknown1EBC68::buildPackets` (`tu_001EB0E0`); `tUnknown1EE3E8::sendMatrices` (`tu_001EC068`) | 0x0, 0x580; 0x1878 | the model's chains; at 7, 7 rows of the view and 25 bone matrices of 4 rows | as models |
| Character shadows (9) | `tUnknown1EF6C0::drawUntextured`; `sendShadowMatrices` (both `tu_001EC068`) | 0x1A70, 0x1C70; 0x18B8 | the same chains; the shadow's projection, then 25 bone matrices at 0xE | GIF tags only |
| Particles (6) | `cPS2GraphicsMan::RenderParticleEmitter` (`tu_001E0468`) | 0x0 | one emitter, 20 quadwords | view matrix, scale and offset with z / 16, the projection's x and y, at 0-6 |
| Snow (7) | `cPS2GraphicsMan::RenderSnowBoxFlakes` (`tu_001E0468`) | 0x0 | one box, 0x90 bytes | the same |

Every VU1 program puts out GS packets through `XGKICK`.

The VU0 program is loaded once, at the start (`uploadVu0BootProgram`, from `bx/ps2main`), and its constants when the game
is made (`uploadVu0GameProgram`, from `main/game`). It has these subroutines, started with `vcallmsr`:

| Entry | Caller | In | Out |
|---|---|---|---|
| 0x0 | `cPatchTessellator::LoadBasis` | vf1-vf16, a patch's basis | 100 points (10 by 10) in VU0 memory from row 0x20, read by `copyFromVu0`; vi1 |
| 0x278 | none found in the executable | | |
| 0x320 | `ClipBoxToView`, `ClipBoundBox`, `ClipBoxToGuardBand` | vf15 and vf16 the box, vf10-vf13 a matrix | vi1, vi2 |
| 0x570 | `gIsPointInsideTri` | vf10-vf12 the corners, vf13 the point | vi2 |

## The same programs in Tricky and SSX 3

Compared instruction by instruction with both games' `.vutext`:

| This game | SSX Tricky (offset in `.vutext`) | SSX 3 |
|---|---|---|
| Patches 1, 2, 3 and 4 | **the same**, every instruction (0x3190, 0x1790, 0x0, 0x4CC0) | 278 to 363 instructions in common |
| Models | 584 of 588 are in its program of 818 (0xA4D0) | 460 are in its program at 0x435BD0 |
| Characters | another program; 219 in common | another program; 178 in common |
| Particles | **the same** (0xC900) | none |
| Snow | **the same** (0xCE30) | none |
| VU0 | **the same** (0xD160) | all 215 are in its program of 488 (0x43BD00) |

"In common" counts runs of four or more equal instructions. So 4,733 of the 6,391 instructions here are Tricky's as they
are. The three plain patch programs also share most of their code with each other (637 to 734 instructions a pair), which
suggests one source assembled with different settings.

## Proposal: how to have source for them

Not started; this needs a decision first.

1. **One text file per program** in `src/render/vu/`, in the syntax of Sony's `dvp-as` (upper and lower instruction on a
   line, labels, `[E]`, `[I]`), with names for registers and memory rows as they are worked out. The DMA tags, VIF codes
   and constants are written as named directives in the same file, so that no bytes are left outside. The patch programs
   use one common file with includes, if they turn out to be one source.
2. **A small assembler and disassembler in Python** (`scripts/vuasm.py`), one table for both ways. The project has no
   `dvp-as`, and it wouldn't be ours to commit. The assembler has to do no scheduling: the text has both halves of every
   instruction, stalls and `nop`s included. How the code is cut into `MPG` packets has to be written down too: the
   cuts are irregular (45 to 256 instructions).
3. **The disassembler writes the first version** and the round trip proves it: assembled, it has to give the retail bytes.
   The build then links that object instead of the raw binary, and `verify_build.sh` checks it as it does everything else.
   A listing straight from the disassembler isn't source yet: a program should count as done only when its labels, inputs and
   registers have names. `data_report.py` should keep such listings apart.
4. **Entry points become labels.** The C++ then uses the program's labels instead of `D_1E0`, `D_5D8`, `D_00001A70`, and
   the nine names that the C++ link still takes from splat's `.vutext` have an owner.
5. **Order**: VU0 (215 instructions, three known subroutines, C++ callers on both sides), snow (89), particles (152), then
   models, characters and the patches. The first three show whether the format is right. Seven programs, the constants and the
   test scene can go to the Tricky project unchanged.

For a port the text isn't enough, as no other machine runs it: each program needs an equivalent in C++ or as a shader.
The table of inputs above is where that starts, and VU0's subroutines are the ones that game code depends on for its
results (visibility, collision and the tessellated patches); the VU1 programs only draw.

## Not known

- What the six entries of a patch program are each for; the C++ only shows the order they are used in.
- Which rows of VU1 memory the programs keep for themselves, and what the integer flags at rows 0x139, 0x170, 0x231 and 0x384
  of the patch programs mean.
- Whether 0x278 of the VU0 program is ever used. The executable's `vcallmsr` sites are the five in the table above and one in
  Sony's library.
