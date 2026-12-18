# Style and naming guide

How decompiled code in `src/` should look. **This is the SSX 3 decomp's style guide**
(`docs/style_guide.md` in GlitcherOG/SSX3Decomp, as of commit 7f43837c7 (2026-12-18)), which is the standard for
this project. Everything from "Files" down is that guide, unchanged, so the two projects read the same.
**When a real name is known, always use it, even if it breaks these patterns.** The rules are for choosing
names that aren't known yet, so that guesses look like the rest of the code.

## What differs for SSX (2000)

- **Name sources.** Where the guide says "the PSP map and DWARF types, the July 17 prototype", read
  [name_sources.md](name_sources.md): for this game the order is this executable, SSX Tricky, the SSX 3 decomp,
  then the PSP build. There are no prototypes of this game in the project.
- **This is the oldest code in the series.** SSX 3's guide notes that older code uses `t` for enums and plain
  PascalCase members, and newer code `e`, `m_` and `b` prefixes. Expect the older styles here, and expect
  classes that were renamed later: for a name that differs between Tricky and SSX 3, Tricky's is the nearer.
- **Names taken from a later game** get a `from:tricky` or `from:ssx3` tag in `config/symbol_addrs.txt`
  (see name_sources.md), next to SSX 3's `descriptive` tag.
- **The "PSP to PS2" class-name rule** applies only through a chain of matches (this game to Tricky or SSX 3
  to the PSP build); say so in the comment.
- The guide mentions SSX 3 files that don't exist here yet (`include/eamath.h`, `vector.h`, `eeasm.h`,
  `vu0micro.h`, `scripts/vtable_slots.py` output, `notes/ea_symbol_sources.md`, `src/readme.md` sections). The
  rule applies once the file is created here; create it the way SSX 3 has it.
- Rulings dated in the text ("manager ruling, 2026-12-04") were made for SSX 3. They hold here until this
  project's own evidence says otherwise; record any change in this section.
- The compiler isn't confirmed yet ([notes/compiler_versions.md](notes/compiler_versions.md)), so the
  compiler-specific rules (`#pragma interface`, float constant folding, implicit destructors) are expected to
  hold but haven't been seen to.

## Files

- One `.cpp` per original translation unit, with the original lower-case file name and directory:
  `src/util/menu.cpp`, `src/wscript/wscriptman.cpp`. Names come from the prototype asserts and the PSP
  map (see `src/readme.md`); keep their spelling, including odd cases such as `sound/ssxAudio.cpp`.
- A header with the same name holds the classes of that file: `src/util/menu.h`. Include guards are
  `DIR_FILE_H` (`UTIL_MENU_H`).
- Include project headers by path from `src` (`#include "util/menu.h"`). The standard C headers use angle
  brackets (`#include <string.h>`, `<stdio.h>`, `<stdarg.h>`); stand-ins for those are in `include/`.
- EA's own C libraries (`MEM_`, `FILESYS_`, `ASYNCFILE_`, `MUTEX_`, `unpack`...) are declared in quoted
  stand-in headers in `include/` (`#include "realmem.h"`, `"filesys.h"`, `"asyncfile.h"`, `"refpack.h"`),
  each wrapping its prototypes in one `extern "C"` block. Add missing prototypes there (from the PSP debug
  info where it has them), never as a loose `extern "C"` in a game source or header. A unit that is entirely
  C library code can become a `.c` file when it is split.

## Type names

| Kind | Prefix | Examples |
|---|---|---|
| Class (has methods, often virtuals) | `c` | `cMenuSys`, `cWScriptProcess`, `cReplayFrameList` |
| Plain struct / record / value type | `t` | `tRect`, `tARGB`, `t3Vector`, `tTrigger`, `tSSXScriptBankInfo` |
| Enum | `e` (newer code) or `t` (older code) | `eInputStates`, `eBEMedalID`, `tMenuKeys`, `tMIR` |
| Engine / platform library class | `cBX`, `cPS2`, `cBx` | `cBXString`, `cBxReplayFrame` |

- Types nested in a class keep the same prefixes: `cInputMapParser::tParseNode`,
  `cColorMenuItem::tCMIColor`, `cInputPreProcessor::tInputSource`.
- Plural or role nouns for managers: `...Man` (`cWScriptMan`, `cTransitionMan`), `...Interface` for back-end
  facades (`cBEMissionInterface`), `...List`, `...Pool`, `...State`.

## Members

- **Data members are PascalCase with no prefix:** `MenuDepth`, `FocusItem`, `Items`, `NumItems`,
  `CurrentToken`, `FreeParseNodes`. This is by far the most common style.
- Counts are `NumX` (`NumItems`, `NumTags`, `NumIdentifiers`), maxima `MaxX`, flags `IsX`/`HasX` or a plain
  adjective (`Active`, `Human`, `Local`, `Disabled`).
- Linked lists use `Next`/`Prev`, and a list owner uses `Head`/`Tail` or `List`.
- Some back-end (`be/`) and later code uses `m`/`m_`/`b` prefixes (`m_missionSet`, `mNextLocation`,
  `bIsBamLocation`). Keep those where the debug info gives them; don't invent new ones.
- Singletons are a static member called `instance`, or a global `TheX` (`TheWScriptMan`).

## Functions

- **Methods are camelCase** in most systems: `getFocus`, `onGainFocus`, `addItem`, `removeHead`,
  `setMinMax`. About 80% of the PSP methods use this style.
- **Some subsystems use PascalCase methods**: audio (`cSSXAudio::PauseAudio`, `RiderCreated`), the
  graphics managers, the script engines (`cSSXScriptEngine::IsPauseMenuAllowed`), the memory-card overlay,
  TRC, and `tSSXScriptBankInfo::Clear`. Follow the style of the class you're in.
- Common verbs: `init`/`purge` (set up / free everything), `reset`, `update`, `render`/`preRender`,
  `input`, `load`/`unload`, `add`/`rem` (`addItem`, `remItem`, `remAllItems`), `find`, `lookup`,
  `create`/`destroy`, `read`/`write` (`readFromReplayFrame`, `writeToReplayFrame`).
- Accessors: `getX`/`setX`, `isX`/`hasX`. One-line accessors are inline in the header.
- Event handlers start with `on`: `onGainFocus`, `onLoseFocus`, `onCommand`, `onChange`.
- Free functions are camelCase (`prettyFloat`) or follow their library's style: C libraries keep their own
  (`md5_init`, `memcpy`), the BX engine layer uses `BX`/`bx` prefixes (`BXsrand`, `bxFailAssert`,
  `BXFILE_exists`).

## Constants and enumerators

The original code uses several enumerator styles. Match the enum you're extending; for new guesses,
prefer `k` + PascalCase:

| Style | Examples |
|---|---|
| `k` + PascalCase | `kMenuKeyUp`, `kTokenSemicolon`, `kNodeConstant` |
| `k` + group + `_` + name | `kIS_MenuLeft`, `kButtonModifier_Held`, `kMEDAL_GOLD` |
| Upper-case group prefix | `MIR_PopMenu`, `MIGF_FromOutside`, `CMI_Red` |

Magic numbers that have a known meaning become named enumerators or are explained in a comment.

## Unknown names

- Look for a real name first, every time: the PSP map and DWARF types, the July 17 prototype (and the other
  prototypes' asserts), and the EA symbol maps for library code ([notes/ea_symbol_sources.md](notes/ea_symbol_sources.md)).
  A name found there always wins over a descriptive one, and replaces it when it turns up later.
- Keep `func_XXXXXXXX` / `D_XXXXXXXX` while you don't yet know what the function or global does. Give a
  descriptive name (below) only once the code shows its purpose; don't invent names to make code look finished.
- When you must name something yourself (a local variable, a parameter, a member the PSP build doesn't have),
  pick a plain descriptive name in the style above. For a member whose purpose is unknown, use its offset:
  `int Unknown94;` or `char Unknown04[0xA8];`, with a comment saying what is known.
- PSP platform classes carry `PSP` in their name (`cPSPGraphicsMan`, `cPSPLensFxMan`, `PspAvPlayer` ...); the PS2
  build's counterpart most likely has `PS2` in the same place (`cPS2GraphicsMan`, which the PS2's own type
  names confirm). Name the PS2 function after the PSP one with `PSP` turned into `PS2`, never with `PSP` kept,
  and say in a comment (or the commit) that the class name comes from this rule. A PS2 class name with direct
  evidence (type-info strings, asserts) always wins.
- A wrapper doesn't take the PSP name of the function it calls.

### Descriptive names

A PS2-only function (or one whose PSP and July 17 copies have no name) may get a descriptive name once its
purpose is clear. It must look like a name the original programmers would have written, so derive it from the
real names around it:

- **Follow the class's own style**, as its PSP or July 17 methods show it: camelCase (`getFocus`) in most
  classes, PascalCase (`GetSFXPaused`, `SetPreset`) in audio, graphics, the script engines and the other
  subsystems listed under Functions. When the class has no real methods, use its base class's or its
  siblings' style.
- **Reuse the verbs and nouns of real sibling names.** A getter for a setter the PSP names takes the same noun
  (`SetPreset` gives `GetPreset`, `SetAudioUpdateState` gives `GetAudioUpdateState`); a method that does for one
  class what a named method does for its sibling takes that name (`cEnumMenuItem::setEnum` gives
  `cIntMenuItem::setInt`, `cBoolMenuItem::setBool`).
- **Accessors are named after the member they read or write**, without its prefix: `mpState` gives
  `getState`/`getParentState`, `Caption` gives `setCaption`/`getCaption`, `m_currPatchDist` gives `GetPatchDist`.
  Use `isX`/`hasX` (or `IsX`) for flags.
- **Use the common verbs listed under Functions** (`init`, `purge`, `reset`, `update`, `render`, `add`/`rem`,
  `create`/`destroy`) rather than synonyms.
- **Classes and structs** without a real name get a plain descriptive name in the same style as real ones
  (`tRadarRider`, `cTerrainPatchPass`), with no `Unknown` in it, and "(The real name isn't known.)" in the comment
  above them. EA library structs follow the library's own uppercase style (`SNDVOICERECORD`).
- **Mark every descriptive name** with a `// descriptive name` comment on its declaration (a comment heading a
  group of them, such as `// Descriptive names (no PSP or prototype names)`, covers the group). This is how a
  later pass finds them to check against new sources, so don't leave it out.
- **Tag a descriptive function or variable name in `config/symbol_addrs.txt`** too: add the bare word
  `descriptive` to its comment (`getUserName__7cSSXApp = 0x...; // type:func descriptive`). The progress
  graphic shows these names in blue and original names (PSP, July 17, EA sources) in green. Names containing
  `Unknown` count as created without the tag. When a real name replaces a descriptive one, drop the tag.
  A rough check on 2026-12-08 also tagged every game-code name that none of the local sources confirm (PSP DWARF
  members and map, the four prototype builds' strings, the NASCAR, GoldenEye, MOH, FIFA and Burnout 3 symbol
  lists, overrides of a base class's virtual). Library units (EA and Sony libraries, the GCC runtime) were left
  out. So the tag also means "check this name if a new source turns up"; drop it once one confirms the name.
- Data members whose purpose is still unknown keep the offset name (`Unknown94`) as above.
- Record unnamed functions and globals in [unnamed_symbols.md](unnamed_symbols.md).

## Code layout

```cpp
// What the function does, when that isn't obvious from its name.
tMIR cBoolMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    if (getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return result;
}
```

- 4-space indents, no tabs. Function braces go on their own line; control-statement braces go on the same
  line, and they are always used, even for one statement.
- Use `0` for null pointers (pre-C++11; there's no `nullptr`) and `true`/`false` for `bool`.
- Float literals have an `f` suffix (`0.0f`, `1.0f`).
- Float constants usually come from folded math in the original source, so write the natural expression
  and check its bits against retail's `.lit4` word: `180.0f / EA::Math::kPi` (0x42652EE0, degrees per radian),
  `EA::Math::kPi * (1.0f / 180.0f)` (0x3C8EFA36), `EA::Math::kPi / 2.0f`. A hand-typed decimal can be one bit
  off (`57.29578f` gives 0x42652EE1) and check_func won't notice, since objdiff doesn't compare float constants.
  Parenthesise the constant part: `x * 180.0f / kPi` doesn't fold. Use the exact long literal
  (`57.2957763671875f`) only when no natural expression gives the retail bits.
- String literals are byte-for-byte the retail string: `scripts/check_strings.py` and `check_func.py` compare
  them, since objdiff doesn't. Write control characters as escapes (`"\n"`), never as a raw line break inside
  the literal.
- Inline asm is allowed **only in the shared math headers** (`include/eamath.h`, `include/vector.h`), for
  EE FPU instructions (`sqrt.s`, `min.s`, ...) and VU0 macro instructions (`lqc2`, `vmulx`, ...) that GCC 2.95
  can't generate, when retail shows that exact sequence inlined in compiled code (and, where possible, the PSP
  has the operator's name). Each change needs the full dependent rebuild with no lost matches, and goes in
  the "Inline asm in the shared math headers" entry of docs/problematic_functions.md: that it is how the
  original was written is a reasoned guess, not confirmed. Nowhere else: no inline asm to force code
  generation in game code.
- The one other exception: EE instructions that GCC can never generate (`sync`, and `ei`/`di` if they come up)
  go through the macros in `include/eeasm.h` (`EE_SYNC()`), never loose inline asm in a .cpp. Add a macro
  there only for an instruction like that; anything GCC could produce itself must be written as C++.
- **VU0 microprogram calls** (manager ruling, 2026-12-04) go through inline helpers in `include/vu0micro.h`,
  the third header allowed inline asm. A helper wraps one micro subroutine: the `lqc2` loads into the
  retail vf registers, `ctc2` of the entry address >> 3 into vi27, `vnop`, `vnop`, `vcallmsr $vi27`, and the
  `cfc2` result reads, as one `asm volatile` block. Everything around it (result tests, branches, stores)
  stays C++ in the game file. Entry symbols are VU0 micro addresses (`D_570`, `D_6E0`), declared in that
  header as `extern unsigned char D_xxx[];` and kept as placeholders until a build names them. Name the
  helper `vu0Micro<addr>` until then. Each new helper needs the full dependent rebuild and a note in the
  "Inline asm in the shared math headers" entry of docs/problematic_functions.md.
  Exception (manager ruling, 2026-12-05): a helper may put the final `cfc2` result read in a second
  `asm volatile` when no single block gives retail's register allocation for all its callers (vu0MicroEF0).
  The two statements stay in order and `cfc2.i` waits for the micro, so the behaviour is the same; note it in
  the same problematic_functions entry.
- Use C++ casts in new code: `static_cast` between related classes (`static_cast<cUIThread*>(node->next())`),
  `reinterpret_cast` for pointer/integer reinterpretation. Avoid C-style casts.
- Keep the statement order needed for a match, but otherwise write the most natural form. Split long
  conditions over lines at `&&`/`||`.
- Headers list members in offset order with offset comments (`/* 0x48 */ tMenuKeys Key;`) and mark where
  the vtable pointer sits (`/* 0x10 */ // vtable pointer`). Put the size of the class in its comment. Where
  the PS2 offset differs from the PSP one (PS2 `bool`s are 4 bytes), note the PSP offset: `// PSP 0x40`.
- Declare virtual functions in the order of the retail vtable (`scripts/vtable_slots.py` lists it), and
  declare the bases the PSP build gives a class, even when only one member is used.
- Inline functions that retail also has as out-of-line copies (a run of tiny accessors of one class in
  one unit, e.g. cGame's getters in main/gamerender) keep their inline body in the header. The header gets
  `#pragma interface` after its include guard, and the one unit that holds the copies starts with
  `#pragma implementation "game.h"` (the header's base name) inside `#ifdef SKIP_ASM`. GCC 2.95 then emits
  every inline of that header there as a normal function, while other units still inline them. Under each
  such function's `INCLUDE_ASM` line put an `#ifdef SKIP_ASM` block holding just a comment saying it's
  emitted by the pragma (the task server and readers look for that block). Don't
  re-declare such a function without its body and define it in the .cpp: other units would stop
  inlining it.
- A class derived from one with a virtual destructor declares its own destructor, even an empty one;
  otherwise GCC emits an implicit destructor that shows up as a new partial.
- A function that doesn't fully match keeps a one-line comment above it with its match percentage and a
  pointer to its entry in [problematic_functions.md](problematic_functions.md).
- Comments explain intent or something non-obvious (what Head and Tail mean, a constant's meaning, why
  the code does something odd). Don't narrate the code line by line, and don't leave decompiler leftovers
  (`param_1`, `uVar3`, `// WARNING`).
- Use C++ the way this compiler era did: classes with access specifiers, `virtual`, references, inline
  accessors, `new`/`delete`. No templates beyond what the original uses, no STL, no exceptions, no RTTI.
