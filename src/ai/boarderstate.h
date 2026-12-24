// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_BOARDERSTATE_H
#define AI_BOARDERSTATE_H

#include "_Unknown/tu_00257DC0.h"
#include "replay/recordheader.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "main/gamedata.h"
#include "math/quat.h"
#include "math/vector.h"
#include "path/pathsys.h"

// tAIUnknown390 (where a search along a path ended) is in path/pathsys.h, checked against this game there.

// Who steers a rider (unnamed): the computer (cComputer sets 0) or a player (cPlayer sets 1). That it's an enum is
// inferred from cComputer::func_001383B0, whose stores come in another order with an int (96.3%).
enum tUnknown41C { tUnknown41C_0, tUnknown41C_1 };

// What a rider keeps about each of the others: how far away he is and in which direction, and the counts between the two.
// Size 0x20.
class tAIUnknownSlot {
public:
    /* 0x00 */ float Unknown00; // the distance to the other rider in the ground plane (function 0x115A80)
    /* 0x04 */ float Unknown04; // the direction to him
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ signed char Unknown10;
    /* 0x11 */ signed char Unknown11;
    /* 0x12 */ signed char Unknown12;
    /* 0x13 */ signed char Unknown13;
    /* 0x14 */ signed char Unknown14;
    /* 0x15 */ unsigned char Unknown15;
    /* 0x16 */ unsigned short Unknown16;
    /* 0x18 */ unsigned short Unknown18;
    /* 0x1A */ unsigned short Unknown1A;
    /* 0x1C */ int Unknown1C;
};

// What the rider keeps at 0x430 (unnamed, 0x18 bytes): three halfwords and the object the game finds from them
// (func_00260CB8, in the table D_00299CC8), which the replay reader looks up again when it restores the rider.
class tAIUnknownCell {
public:
    // Descriptive name. In line in function 0x116AB8, which stores through a pointer to this object.
    void clear()
    {
        Unknown00 = 0;
        Unknown04 = 0;
        Unknown06 = 0;
        Unknown08 = 0;
        Unknown0C = 0;
        Unknown14 = Unknown12 = Unknown10 = 0xFFFF;
    }

    /* 0x00 */ void* Unknown00;
    /* 0x04 */ short Unknown04;
    /* 0x06 */ short Unknown06;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ unsigned short Unknown10;
    /* 0x12 */ unsigned short Unknown12;
    /* 0x14 */ unsigned short Unknown14;
    /* 0x16 */ char Unknown16[2];
};

// Each of these rider values starts with equal X and Z and a zero Y.
// descriptive name
// X goes towards Z by Y in a second.
// How hard the rider's last contact with another was (descriptive names). An enum: retail reads ints past its stores.
enum tContactStrength {
    kContactLight = 0,
    kContactMedium = 1,
    kContactHard = 2
};

struct tBoarderValue {
    // Descriptive name. In line eleven times in update__8cBoarder.
    void update() { X = rateslide(X, Z, Y * (1.0f / 60.0f)); }
    tBoarderValue() { func_001230E0(0.0f); }
    void func_001230E0(float value);
    void clear()
    {
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
    }
    // Lets it go to target at rate (SSX 3's name).
    void RateSlide(float target, float rate)
    {
        Z = target;
        Y = rate;
    }
    // Descriptive name: lets it go to target in time.
    void TimeSlide(float target, float time)
    {
        Z = target;
        Y = fabsf(target - X) / time;
    }
    // Descriptive name: func_001230E0 in line, as in function 0x116AB8.
    void set(float value)
    {
        Z = value;
        X = value;
        Y = 0.0f;
    }

    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ float Z;
};

// The rider's second base (RTTI name "13cBoarderState", type-info function 0x123278), the object at 0x10 of the
// rider (the state constructor 0x122F10 and the rider's own code reach its members as this+0x10+offset). Its
// RTTI base is cReplayRecordHeader (size 0x450 and marker 0xDEADBEF8 when written). 0x460 bytes: the rider's own
// members start at 0x470. The members keep the names of their offset in the rider (the offset
// comment is the one in the state), as the units that read them through a cBoarder do.
// The rider's motion state (SSX 3's name for the type and its values; the numbers are those of cBoarderHandler's motion
// classes). Retail moves loads of it above stores to int members, which our compiler only does for an enum.
enum eMotionState {
    MS_None = 0, // descriptive name
    MS_Air = 1,
    MS_Ground = 2,
    MS_Railslide = 3,
    MS_Static = 4,
    MS_Wipeout = 5,
    MS_WipeoutRecover = 6, // descriptive name, from cWipeOutRecoverMotion
};

// THIS GAME: the layout below is SSX Tricky's and the state is 0xD0 bytes smaller here (0x390; the rider's own
// members start at 0x3A0). The members marked "checked" are at the offsets object/railmannode's functions read
// them at (the comment gives the offset in the rider): to put them there, placeholders were taken out or added
// just before them. Which members this game really lacks is not known: everything not marked is unchecked.
class cBoarderState : public cReplayRecordHeader {
public:
    cBoarderState();

    /* 0x008 */ float Unknown18; // the time the rider was reset
    /* 0x00C */ float Unknown1C;
    /* 0x010 */ int Unknown20;
    /* 0x028 */ int Unknown38; // checked: 0x24, a player's view (cBXAudio::GetClosestCamera). This game has it before the next five, or lacks them
    /* 0x014 */ float Unknown24;
    /* 0x018 */ int Unknown28;
    /* 0x01C */ int Unknown2C;
    /* 0x020 */ int Unknown30;
    /* 0x024 */ float Unknown34;
    /* 0x02C */ int Unknown3C;
    /* 0x030 */ tAIUnknownSlot Slots[2]; // this game: 0x74 bytes fewer before Unknown114 (6 slots in Tricky)
    char UnknownPad070[0xC];             // placeholder
    /* 0x0F0 */ int Unknown100;
    /* 0x0F4 */ float Unknown104; // cComputer compares how far another rider is ahead with it
    /* 0x0F8 */ float Unknown108; // the same, the upper one of the two
    /* 0x0FC */ int Unknown10C; // the Unknown110 the audio was last told
    /* 0x100 */ int Unknown110;
    /* 0x104 */ int Unknown114; // checked: 0xA0 (cLapBoostNode::update)
    /* 0x108 */ int Unknown118;
    /* 0x10C */ int Unknown11C;
    /* 0x110 */ int Unknown120; // the slot in use
    /* 0x114 */ tContactStrength Unknown124;
    /* 0x118 */ bool Unknown128;
    /* 0x11C */ float Unknown12C;
    /* 0x120 */ float Unknown130;
    // this game: 0xC bytes fewer between Unknown114 and Unknown140; Tricky's last three taken out as a placeholder:
    // float Unknown134; float Unknown138; int Unknown13C;
    /* 0x130 */ t4Vector Unknown140; // checked: 0xC0, the position. 16-byte aligned: the state starts at 0x10 of the rider, not at 4
    /* 0x140 */ t4Vector Unknown150; // checked: 0xD0, the velocity (cBoostNode::applyBoost)
    /* 0x150 */ float Unknown160; // checked: 0xE0, the speed (cLapBoostNode::update sets it). read by the audio (func_0021A6F0)
    /* 0x154 */ float Unknown164;
    /* 0x158 */ float Unknown168;
    /* 0x15C */ int Unknown16C;
    /* 0x160 */ tquat Unknown170; // the rotation
    /* 0x170 */ t4Vector Unknown180;
    /* 0x180 */ t4Vector Unknown190;
    /* 0x190 */ t4Vector Unknown1A0;
    char UnknownPad1A0[0x10]; // this game: 0x10 bytes more between Unknown160 and Unknown1B0 (placeholder)
    /* 0x1A0 */ float Unknown1B0; // checked: 0x140 (cZBoostNode::update). the angle of Unknown180 in the ground plane; passed to cBoarder::func_00109448
    /* 0x1A4 */ int Unknown1B4;
    /* 0x1A8 */ int Unknown1B8;
    /* 0x1AC */ float Unknown1BC;
    /* 0x1B0 */ float Unknown1C0;
    /* 0x1B4 */ float Unknown1C4; // the fastest the rider may go now
    /* 0x1B8 */ float Unknown1C8;
    /* 0x1BC */ float Unknown1CC; // how far the board chatters (SSX 3's ChatterMag)
    /* 0x1C0 */ float Unknown1D0; // the spin's angle, in radians
    /* 0x1C4 */ float Unknown1D4; // the flip's
    /* 0x1C8 */ float Unknown1D8; // how far the rider leans, in radians
    /* 0x1CC */ int Unknown1DC;
    /* 0x1D0 */ float Unknown1E0; // the direction func_00127918 was given
    /* 0x1D4 */ int Unknown1E4;
    /* 0x1D8 */ int Unknown1E8;
    /* 0x1DC */ int Unknown1EC;
    /* 0x1E0 */ tBoarderValue Unknown1F0;
    /* 0x1EC */ tBoarderValue Unknown1FC;
    /* 0x1F8 */ tBoarderValue Unknown208;
    /* 0x204 */ tBoarderValue Unknown214; // X is scaled by 127 for audio (func_0021A710)
    /* 0x210 */ tBoarderValue Unknown220;
    /* 0x21C */ tBoarderValue Unknown22C;
    /* 0x228 */ tBoarderValue Unknown238;
    /* 0x234 */ tBoarderValue Unknown244;
    /* 0x240 */ tBoarderValue Unknown250;
    /* 0x24C */ tBoarderValue Unknown25C;
    /* 0x258 */ tBoarderValue Unknown268;
    // this game: 0x10 bytes fewer between Unknown214 and Unknown290; Tricky's four taken out as a placeholder:
    // float Unknown274; float Unknown278; float Unknown27C; float Unknown280;
    /* 0x274 */ tBoarderValue Unknown284;
    /* 0x280 */ int Unknown290; // checked: 0x210, the rider's surface type (cBXAudio::Surface)
    /* 0x284 */ float Unknown294;
    /* 0x288 */ float Unknown298;
    /* 0x28C */ int Unknown29C;
    /* 0x290 */ t4Vector Unknown2A0;
    /* 0x2A0 */ t4Vector Unknown2B0;
    /* 0x2B0 */ t4Vector Unknown2C0;
    // this game: 0x10 bytes fewer between Unknown290 and Unknown320; Tricky's taken out as a placeholder:
    // t4Vector Unknown2D0;
    /* 0x2D0 */ tUnknown2E0 Unknown2E0;
    /* 0x2D4 */ float Unknown2E4;
    /* 0x2D8 */ char Unknown2E8[8];
    /* 0x2E0 */ t4Vector Unknown2F0;
    /* 0x2F0 */ float Unknown300;
    /* 0x2F4 */ int Unknown304;
    /* 0x2F8 */ float Unknown308;
    /* 0x2FC */ float Unknown30C;
    /* 0x300 */ int Unknown310;
    /* 0x304 */ char Unknown314[0xC];
    /* 0x310 */ t4Vector Unknown320; // checked: 0x290. dotted with Unknown150 by the audio (func_00202B28)
    /* 0x320 */ t4Vector Unknown330;
    /* 0x330 */ float Unknown340;
    /* 0x334 */ float Unknown344;
    /* 0x338 */ float Unknown348; // how far Unknown140 is from the AI path
    /* 0x33C */ char Unknown34C[4];
    /* 0x340 */ t4Vector Unknown350; // the nearest point on the AI path
    /* 0x350 */ t4Vector Unknown360;
    /* 0x360 */ float Unknown370; // the direction from Unknown350 to Unknown360
    /* 0x364 */ float Unknown374;
    /* 0x368 */ float Unknown378; // the lowest Unknown374 so far
    /* 0x36C */ float Unknown37C;
    /* 0x370 */ float Unknown380;
    /* 0x374 */ int Unknown384; // a mask of the event types the rider is in
    /* 0x378 */ int Unknown388; // the mask cPath::getEventsInRange fills
    // this game: 0x68 bytes fewer between Unknown1B0 and Unknown424; taken out as a placeholder:
    // char Unknown38C[4]; tAIUnknown390 Unknown390 (on the AI path); tAIUnknown390 Unknown3B0 (on the event path);
    // t3Matrix Unknown3F4;
    /* 0x3C0 */ t3Matrix Unknown3D0; // two bones of the rider relative to the first one of 0x4498
    char UnknownPad408[0x20]; // this game: the 0x20 bytes taken out above, back before Unknown41C (placeholder)
    /* 0x40C */ tUnknown41C Unknown41C; // checked: 0x340 (cBXAudio::GetClosestCamera). who steers the rider
    /* 0x408 */ int Unknown418; // (Tricky has it before Unknown41C)
    /* 0x410 */ int Unknown420;
    /* 0x414 */ eMotionState Unknown424; // checked: 0x34C (cLapBoostNode::update). the evidence for the enum is cComputer::func_00139AB8 (0x139C20-0x139C30)
    /* 0x418 */ int Unknown428;
    // Descriptive name. An inline, as retail compares Unknown424 with two numbers one after the other
    // (func_00177078), which GCC makes a range test for the member itself.
    int getUnknown424() const { return Unknown424; }
    /* 0x41C */ int Unknown42C;
    /* 0x420 */ tAIUnknownCell Unknown430;
    /* 0x438 */ float Unknown448;
    /* 0x43C */ float Unknown44C; // the alpha cBlackFadeOverlay draws with
    /* 0x440 */ t3Vector Unknown450;
    /* 0x44C */ char Unknown45C[4];
    char UnknownPad450[8]; // this game: 8 bytes more between Unknown424 and Unknown460 (placeholder)
    /* 0x450 */ int Unknown460; // checked: 0x390, the rider's index
    /* 0x454 */ tAIUnknownEntry* Unknown464;
    /* 0x458 */ char Unknown468[8];
};

#endif /* AI_BOARDERSTATE_H */
