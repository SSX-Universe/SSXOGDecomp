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
#include "bxassert.h"
#include "math/quat.h"
#include "math/vector.h"
#include "path/pathsys.h"

// tAIUnknown390 (where a search along a path ended) is in path/pathsys.h, checked against this game there.

// Who steers a rider (unnamed): the computer (cComputer sets 0) or a player (cPlayer sets 1). That it's an enum is
// inferred from cComputer::func_001383B0, whose stores come in another order with an int (96.3%).
enum tUnknown41C { tUnknown41C_0, tUnknown41C_1 };

// What a rider keeps about each of the others: how far away he is and in which direction, and the counts between the two.
// Size 0x10 in this game (0x20 in SSX Tricky), checked: the reset (func_001050F0) walks six of them from 0x2C.
class tAIUnknownSlot {
public:
    /* 0x00 */ float Unknown00; // checked. the distance to the other rider in the ground plane
    /* 0x04 */ float Unknown04; // checked. the direction to him
    /* 0x08 */ int Unknown08;   // checked
    /* 0x0C */ int Unknown0C;   // checked
};

// What the rider keeps at 0x354 (unnamed, 0x18 bytes, checked): three halfwords and the object the game finds from them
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

    void func_0010DDD0(); // finds the object again from the three numbers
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
    void update()
    {
        ASSERT(Y >= 0.0f);
        X = rateslide(X, Z, Y * (1.0f / 60.0f));
    }
    tBoarderValue() { func_0010E148(0.0f); }
    void func_0010E148(float value);
    void func_0011EE18(float value); // the same (ai/boarderrender)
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
    // Descriptive name: func_0010E148 in line, as in function 0x116AB8.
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

// THIS GAME's layout: 0x390 bytes, at 0x10 of the rider (the rider's own members start at 0x3A0); 0x380 of them are
// what the replay writes (cBoarderHandler's writeToReplayFrame). The comments give the offset IN THE RIDER, which is
// what retail's code shows; the member names are SSX Tricky's (its offsets). "checked": a retail function of this game
// reads or writes the member there (mostly the reset func_001050F0, the state constructor func_0010DCC0 and pairs of
// identical code with Tricky). "unchecked": the place follows from the neighbours only. SSX Tricky's members that have
// no room here (0x118-0x128, 0x2D0's neighbours, the matrix at 0x3D0) are left out.
class cBoarderState : public cReplayRecordHeader {
public:
    cBoarderState();

    /* 0x018 */ float Unknown18; // checked. the time the rider was reset
    /* 0x01C */ float Unknown1C; // checked
    /* 0x020 */ int Unknown20; // checked
    /* 0x024 */ int Unknown38; // checked. a player's view (cBXAudio::GetClosestCamera); -1 from the constructor
    /* 0x028 */ int Unknown3C; // checked (0 from the constructor)
    /* 0x02C */ tAIUnknownSlot Slots[6]; // checked
    /* 0x08C */ int Unknown100; // checked
    /* 0x090 */ float Unknown104; // checked. cComputer compares how far another rider is ahead with it
    /* 0x094 */ float Unknown108; // checked. the same, the upper one of the two
    /* 0x098 */ int Unknown10C; // checked. the Unknown110 the audio was last told
    /* 0x09C */ int Unknown110; // checked
    /* 0x0A0 */ int Unknown114; // checked
    /* 0x0A4 */ float Unknown12C; // checked
    /* 0x0A8 */ float Unknown130; // checked
    /* 0x0AC */ float Unknown134; // checked
    /* 0x0B0 */ float Unknown138; // checked
    /* 0x0B4 */ int Unknown13C; // checked
    /* 0x0B8 */ char UnknownPad0B8[8]; // alignment
    /* 0x0C0 */ t4Vector Unknown140; // checked. the position
    /* 0x0D0 */ t4Vector Unknown150; // checked. the velocity
    /* 0x0E0 */ float Unknown160; // checked. the speed
    /* 0x0E4 */ float UnknownE4; // checked (func_00202B70, the audio)
    /* 0x0E8 */ float Unknown164; // checked
    /* 0x0EC */ float Unknown168; // checked
    /* 0x0F0 */ int Unknown16C; // checked
    /* 0x0F4 */ tquat Unknown170; // the rotation (func_00112980)
    /* 0x104 */ char UnknownPad104[0xC];
    /* 0x110 */ t4Vector Unknown180; // checked
    /* 0x120 */ t4Vector Unknown190; // checked
    /* 0x130 */ t4Vector Unknown1A0; // checked
    /* 0x140 */ float Unknown1B0; // checked. the angle of Unknown180 in the ground plane
    /* 0x144 */ int Unknown1B4; // checked
    /* 0x148 */ int Unknown1B8; // unchecked
    /* 0x14C */ float Unknown1BC; // unchecked
    /* 0x150 */ float Unknown1C0; // unchecked
    /* 0x154 */ float Unknown1C4; // checked. the fastest the rider may go now
    /* 0x158 */ float Unknown1C8; // unchecked
    /* 0x15C */ float Unknown1CC; // checked. how far the board chatters
    /* 0x160 */ float Unknown1D0; // unchecked. the spin's angle, in radians
    /* 0x164 */ float Unknown1D4; // unchecked. the flip's
    /* 0x168 */ float Unknown1D8; // checked. how far the rider leans, in radians
    /* 0x16C */ int Unknown1DC; // checked
    /* 0x170 */ int Unknown1E0; // checked. the direction func_00127918 was given
    /* 0x174 */ int Unknown1E4; // checked
    /* 0x178 */ int Unknown1E8; // checked
    /* 0x17C */ int Unknown1EC; // checked
    // The twelve values: their places are checked (the constructor); which is which follows SSX Tricky's order, checked
    // for 1F0-25C only as far as that.
    /* 0x180 */ tBoarderValue Unknown1F0;
    /* 0x18C */ tBoarderValue Unknown1FC;
    /* 0x198 */ tBoarderValue Unknown208;
    /* 0x1A4 */ tBoarderValue Unknown214; // X is scaled by 127 for audio
    /* 0x1B0 */ tBoarderValue Unknown220;
    /* 0x1BC */ tBoarderValue Unknown22C;
    /* 0x1C8 */ tBoarderValue Unknown238;
    /* 0x1D4 */ tBoarderValue Unknown244;
    /* 0x1E0 */ tBoarderValue Unknown250;
    /* 0x1EC */ tBoarderValue Unknown25C;
    /* 0x1F8 */ tBoarderValue Unknown268;
    /* 0x204 */ tBoarderValue Unknown284;
    /* 0x210 */ int Unknown290; // checked. the rider's surface type
    /* 0x214 */ float Unknown294; // checked
    /* 0x218 */ float Unknown298; // checked
    /* 0x21C */ int Unknown29C; // checked
    /* 0x220 */ t4Vector Unknown2A0; // checked. the ground's normal
    /* 0x230 */ t4Vector Unknown2B0; // unchecked
    /* 0x240 */ t4Vector Unknown2C0; // unchecked
    /* 0x250 */ t4Vector Unknown2D0; // checked. a copy of the position at the reset
    /* 0x260 */ tUnknown2E0 Unknown2E0; // checked
    /* 0x264 */ float Unknown2E4; // checked
    /* 0x268 */ char Unknown2E8[8];
    /* 0x270 */ t4Vector Unknown2F0; // checked
    /* 0x280 */ float Unknown300; // checked
    /* 0x284 */ int Unknown304; // checked
    /* 0x288 */ float Unknown308; // checked
    /* 0x28C */ float Unknown30C; // checked
    /* 0x290 */ t4Vector Unknown320; // checked. dotted with Unknown150 by the audio
    /* 0x2A0 */ t4Vector Unknown330; // unchecked
    /* 0x2B0 */ float Unknown340; // checked
    /* 0x2B4 */ float Unknown344; // checked
    /* 0x2B8 */ float Unknown348; // checked. how far Unknown140 is from the AI path
    /* 0x2BC */ char Unknown34C[4];
    /* 0x2C0 */ t4Vector Unknown350; // checked. the nearest point on the AI path
    /* 0x2D0 */ t4Vector Unknown360; // checked
    /* 0x2E0 */ float Unknown370; // checked. the direction from Unknown350 to Unknown360
    /* 0x2E4 */ float Unknown374; // checked
    /* 0x2E8 */ float Unknown378; // checked. the lowest Unknown374 so far
    /* 0x2EC */ float Unknown37C; // checked
    /* 0x2F0 */ float Unknown380; // checked
    /* 0x2F4 */ int Unknown384; // checked. a mask of the event types the rider is in
    /* 0x2F8 */ int Unknown388; // checked. the mask cPath::getEventsInRange fills
    /* 0x2FC */ char Unknown38C[4];
    /* 0x300 */ tAIUnknown390 Unknown390; // checked. on the AI path
    /* 0x320 */ tAIUnknown390 Unknown3B0; // checked. on the event path
    /* 0x340 */ tUnknown41C Unknown41C; // checked. who steers the rider
    /* 0x344 */ int Unknown420; // checked
    /* 0x348 */ int Unknown418; // checked (-1 at the reset)
    /* 0x34C */ eMotionState Unknown424; // checked. the motion
    /* 0x350 */ int Unknown428; // checked. the control
    // Descriptive name. An inline, as retail compares Unknown424 with two numbers one after the other, which GCC
    // makes a range test for the member itself.
    int getUnknown424() const { return Unknown424; }
    /* 0x354 */ tAIUnknownCell Unknown430; // checked
    /* 0x36C */ int Unknown42C; // checked (-1 at the reset)
    /* 0x370 */ float Unknown448; // checked (1 at the reset)
    /* 0x374 */ float Unknown44C; // checked. the alpha cBlackFadeOverlay draws with
    /* 0x378 */ t3Vector Unknown450; // checked. the position at the reset
    /* 0x384 */ char Unknown45C[0xC]; // unchecked
    /* 0x390 */ int Unknown460; // checked. the rider's index
    /* 0x394 */ tAIUnknownEntry* Unknown464; // checked
    /* 0x398 */ char Unknown468[8];
};

#endif /* AI_BOARDERSTATE_H */
