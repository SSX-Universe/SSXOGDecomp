# Unnamed symbols

The to-do list of functions and variables that still have placeholder names (`func_`, `D_`, `jtbl_`, raw `$gp`
offsets) in code that has already been examined, as in the SSX 3 decomp's file of the same name. Add an entry with
what you learned about the symbol; remove it when the symbol gets a name.

Read on 2026-12-27. Members are written `Class.UnknownXX`. The camera, AI, sound, world and intersection folders are
being named by another pass: only their functions are listed, as they stood.

## Won't get a name from the code

- **Empty functions**. Nothing tells what they did; most are never called.
  - Called: `func_0018CF28` (`cDebugMenu`), `func_00146D08` (`cAnimBankMan`, by `bx/appman` after it makes the
    pools), `func_0018A278` (`bx/ps2main`), `func_001DC3E8` (`cMCOverlayManager`; also declared as
    `cFE3DMCOverlay`'s), `func_001686C0` (`tFE3DModule`, takes the font), `func_00200AA8` (`cBXAudio`),
    `func_001D6508` (`cPS2BezierMan`), `func_00223348` (`cCourseData`), `func_001681A8` (`tFE3DModule`, for each
    input step).
  - Virtual slots: `func_00122C38` and `func_00122C70` of `cControllerNode`, `func_0010DB80` of `cBoarder`.
  - Not called: `func_0018A170`, `func_0018A178`, `func_0018A180` (`main/game`); `func_00131B60` (`main/lessonman`);
    `func_001BD2D0` to `func_001BD2F0` (five, before `initGraphics`); `func_001E6600` to `func_001E6618` (four, of
    `tTrailColour` or another class); `func_001EAAE0`, `func_001EAAE8`; `func_001E9478`, `func_001E94C8`;
    `func_0016A578`, `func_0016A968`, `func_0016DC58`, `func_0016FD88`; `func_00165140`; `func_00174C60`;
    `func_00167990`, `func_00168120`; `func_001C5350`; `func_00219400`; `func_0019AA50`; `func_00234210`;
    `func_00240368`; `func_00224D38`.
- **Copies of inline functions that have a name elsewhere.** The name belongs to another address, so the copy keeps
  its own; a comment `compiled as:` above each says what it is: the destructors in `camera/`, `func_001E9CB0`
  (`~cBdrLoad`), `func_00223B18` (`~SphereTreeBufCache`), `func_0018AFA8` (`operator delete`), `func_00145C40` to
  `func_00145CB0` (vector and quaternion inlines), `func_0013CBD8`, `func_0013F630`.
- **Static initialisers of files with nothing else in them** (`_GLOBAL_$I$` and the file's first global, which is
  unknown): `func_00160D40`, `func_001659B8`, `func_0019CA90`, `func_0019CAE8`, `func_0019CB40`, `func_0019CB98`,
  `func_0019CBF0`, `func_0021A270`, `func_0021A2C8`, `func_0021A320`; `func_00160180` is the empty function before
  such a one.
- **Return zero, nothing calls them or the caller only tests it**: `func_00169738` (`cFE3DList`), `func_0018A540`,
  `func_00233F78`, `func_00233F80`, `func_00234160`, `func_0023B458`, `func_001F44F8` (`cBankInstance`),
  `func_00208620` (a callback given to the sound library).

## Front end

| Symbol | Known |
|---|---|
| `func_0017E960`, `func_0017E970`, `func_0017E978`; `cFE3DBoardObject.Unknown2C8` | set, clear and read a flag; nothing calls them |
| `func_0016A970`, `func_0016A980`, `func_0016A988`; `cFE3DObject.Unknown40` | set, clear and read a flag; nothing calls them |
| `func_0016A8E8`; `cFE3DObject.Unknown108`, `Unknown10C`, `Unknown110` | stores two numbers and a time |
| `func_0016AB88`, `func_0016AB98`; `cFE3DObject.UnknownCallback10` | set and run a second callback; nothing sets one |
| `cFE3DObject.UnknownC0`, `UnknownD4` to `UnknownE8`, `UnknownEC` | no meaning found |
| `func_0016E0B8` | writes the position of an object found by its id; nothing calls it |
| `func_00168030` | stops a sound through `func_001FD340` |
| `Popup.Unknown4` | no meaning found |

## Riders' models and animation

| Symbol | Known |
|---|---|
| `func_001EF690` | the same code as `setPartIndices`; nothing calls it |
| `func_001EF698`, `func_001EF6A8` | set to 1 and read the word at 0xC, where a part has its flag for blending; class not certain |
| `tMdfModelHeader.Unknown24`, `Unknown2D`; `tModelBone.Unknown00`; `cBoarderModelPart.Unknown30` | no meaning found |
| `D_002C5420` | no meaning found |
| `D_002BBD40`, `D_002BBDC0` | orders of the joints; an unused copy |
| `func_00148DD8`, `func_00148DE0`; `cBoarderSequence.Unknown204` | accessors nothing calls |
| `tSequenceFrames.Unknown0C0`, `Unknown0C6`, `UnknownC29`, `UnknownC1F` | no meaning found |
| Animation bank set 1 | no meaning found |

## Game, replay and records

| Symbol | Known |
|---|---|
| `func_00155A30`, `func_00155A68`; `tRiderRecord.Unknown04` | read and write a number of a player's record |
| `func_00159268` | 4 for a level below 2, 5 for 2 and 3, 6 above |
| `tRiderDef.Unknown1C`, `tRosterEntry.Unknown1E`, `Unknown55`, `Unknown56`, `Unknown64`; `tRiderResult.Unknown1C`, `Unknown64` | set or copied; no meaning found |
| `cGameData.Unknown0720`, `Unknown0728`, `Unknown0754` | no meaning found |
| `cGameData.Unknown0758` | saved settings that have 0 here are not taken |
| `func_00104210` (`cAIWorld`) | forgets each rider's last grid cell and track; the replay calls it at the start of a race |
| `cReplay.Unknown3C` | only ever cleared |
| `tReplayManSaveHeader.Unknown38` | no meaning found |
| `tHelpPicture.Unknown18` | 0 in every picture |
| `cReplayControlOverlay.Unknown108` | not used |
| `cPS2BezierMan.Unknown20`, `Unknown24` | 0x24: whether the course has the patch set for the light map |
| Memory card at start-up, states 4 and 9 | never set |
| `cPS2MemCard.Unknown0C8`, `Unknown12A` | no meaning found |
| `D_0028AD48` | grades, not used |
| `D_00280FE0`, `D_002C4680` | no meaning found |
| `D_002B3CF8`, `D_002C4E98` (`tUnknown2B3CF8`, `cUnknown2C4E98`) | a table of 0x2C-byte records that ends at -1, and the object that counts them; nothing reads the count |

## Lessons

| Symbol | Known |
|---|---|
| `func_0012FD90` | whether the lesson is in state 2, 3, 5, 6 or 7; nothing calls it |
| `cLessonIntroHandler.Unknown04` | no meaning found |
| Animation numbers 401 to 420 | what each shows isn't known |

## Course objects and sound boxes

| Symbol | Known |
|---|---|
| `tInstanceRecord.Unknown80` | a second light matrix |
| `tInstanceRecord.UnknownF8` | no meaning found |
| Script command 11, `func_001FEAF8` (`cBXAudio`) | asks the instance's node for its bounds, by virtual call |
| `tInstanceRecord.m_iFlags`, bit 1 | `drawCourseModels` wants it set beside `INST_DRAWN_BY_COURSE`; no meaning found |
| `cActiveAudio.Unknown24` to `Unknown60` (0x24, 0x2C, 0x3C, 0x44, 0x54, 0x56, 0x60) | no meaning found |
| `func_00165390` | returns its argument: a constructor without members, perhaps |
| `func_001653B8`; `tUnknown1653B8` | clears three numbers: a `tSoundBoxCell`, perhaps |
| Sound box kinds 1 and 2 | which box is which isn't known |

## Course file

| Symbol | Known |
|---|---|
| `getCourseWord` to `getCourseWord4` | named for what they do, four copies; the array behind the cells has one word each, its use isn't known |
| `tCourseHeader.Unknown28`, `Unknown2A` | counts of two tables; the second's entries have 0x80 bytes |

## Sound and speech

| Symbol | Known |
|---|---|
| `func_001FD340` | stops the sound whose handle is at `cBXAudio` + 0x8BB40 |
| `func_001FDF10`, `func_001FDF58`, `func_001FDFA0` | nothing calls them; the last plays patch 0x50 or 0x51 of bank 2 |
| `func_001EFB68` to `func_001F0AD0`, `func_001F2BD0`, `func_001F2C40`, `func_001F2CA8` | send speech events that nothing sends; the event's number is in each, its sentence isn't known |
| `func_001F1698` | sends a trick-name event with every part 0 |
| `func_001F28D0`, `func_001F2978` | a value to the speech library's bit |
| `func_001EF960`, `func_001F2A78` | empty |
| `func_001F1AF8`, `func_001F2108`, `func_001F2118`, `func_001F2128` | the game's replay (copies of one inline) |

## Riders, worlds and libraries (as they stood)

| Symbol | Known |
|---|---|
| `func_00109420` (`cBoarder`) | whether the rider's entry has -1 at 0x55 |
| `func_0010DD80` to `func_0010DDA0` (`cBoarderCache`) | five defaults: one returns 0, four are empty |
| `func_0010DDD0` | the patch a grid cell's reference names |
| `func_0011EDE8` to `func_0011EE10`, `func_00122090` to `func_001220B8`, `func_00135A08` to `func_00135A30` | the same six functions in three files: two return 0, four are empty |
| `func_0011EE18` | sets x and z to a number and y to 0 |
| `func_00136E80`, `func_001377B8` (`cRiderMetrix`) | sends the empty trick name if the rider is commented on; sets `Unknown3C` once |
| `func_001384C8`, `func_00138508`, `func_00138540` | two lists of animation clips; ticks a trick off in the track's list |
| `func_0013D320`, `func_0013D3C0`, `func_0013D468` | the rider says one of its lines, picked at random |
| `func_00141760` | sets a quaternion's four parts |
| `func_00162448` | writes three floats of its data, 0x2C bytes apart |
| `func_0015F380`; `func_0015F3B0`, `func_00163390`, `func_00163DA0` | copies of a vector's division and of the dot product |
| `func_00182948` (`cPadDevice`) | reads the first word |
| `func_002240F0`, `func_002240F8`, `func_002245C0`, `func_002245C8` | defaults of the world's shapes: empty, or false |
| `func_00223748` | looks something up in a group, by an instance id |
| `func_00207BD0`, `func_00207BF8`, `func_00207C20` (`cSndPlayOpts`) | small members, not looked at |
| `func_00237278` | the same code as `FILE_loadinto` |
| `func_0023A230`, `func_0023A3A8` | file operations this build leaves out |

## Gaps in enumerations

Values that the code never tells apart, left as numbers or as a commented gap: animation numbers 68 and 237 to 276,
surfaces 6, 7, 8, 11, 15 and 16, picture 36 and the HUD's event 14, the HUD's bit 0x40, the front end's music
events, the speech lists 0x20 and 0x80, blend mode 1.

## Files without a name

`src/_Unknown/` holds the units whose file name isn't known. What is known of each stands at the top of the file.
