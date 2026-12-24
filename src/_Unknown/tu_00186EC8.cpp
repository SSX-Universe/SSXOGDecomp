#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "main/game.h"
#include "math/vector.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "replay/replay.h"
#include "string.h"
#include "util/menu.h"

// The running game (SSX Tricky's _Unknown/tu_0017E0F8), written from this game's code.

extern cMenuSys D_0028ABE0;
void func_00188F68(cGame* game);

// The options in the game's data (SSX Tricky's D_0032B390; main/gamedata there). Only what is used here.
struct tUnknown27A598Options {
    /* 0x000 */ char Unknown000[0x73C];
    /* 0x73C */ int Unknown73C;
    /* 0x740 */ char Unknown740[0x1C];
    /* 0x75C */ int Unknown75C;
    /* 0x760 */ float Unknown760;
};
struct tUnknown27A598 {
    /* 0x000 */ int Unknown000;
    /* 0x004 */ tUnknown27A598Options Options;
    /* 0x768 */ char Unknown768[0xEFC];
    /* 0x1664 */ int Unknown1664; // set when an option changes

    tUnknown27A598Options* getOptions() { return &Options; } // descriptive name
};
extern tUnknown27A598 D_0027A598;

extern "C" {
int func_001A3260(cOverlayMan* overlays); // not named yet, in a unit that is not split
void func_0015F258(cBxCamera* camera);
}

// Three empty classes of the file whose deleting destructors are at its tail (unnamed).
class cUnknown18A190 {
public:
    ~cUnknown18A190();
};
class cUnknown18A100 {
public:
    ~cUnknown18A100();
    /* 0x00 */ char Unknown00[0x14];
};
class cUnknown18A120 {
public:
    ~cUnknown18A120();
    /* 0x00 */ cUnknown18A190 Unknown00;
    /* 0x01 */ char Unknown01[0x3B];
};
// The object those two classes' arrays are in (unnamed).
class cUnknown18A028 {
public:
    ~cUnknown18A028();
    /* 0x0000 */ char Unknown0000[0x3968];
    /* 0x3968 */ cUnknown18A100 Unknown3968[64];
    /* 0x3E68 */ char Unknown3E68[0x100];
    /* 0x3F68 */ cUnknown18A120 Unknown3F68[128];
};
// Two counts and a buffer (unnamed).
class cUnknown18A0E0 {
public:
    void func_0018A0E0();
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ char Unknown08[0x40];
};
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00186EC8);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187A38);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187CE8__5cGame);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187D68__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00187D68()
{
    bool paused = false;
    if (Unknown48 || D_0028ABE0.isActive() || func_001A3260(Unknown38)) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187DC8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00187DC8()
{
    return D_0027A598.getOptions()->Unknown75C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187DD8__5cGamei);
#ifdef SKIP_ASM
void cGame::func_00187DD8(int value)
{
    if (value != D_0027A598.getOptions()->Unknown75C) {
        D_0027A598.getOptions()->Unknown75C = value;
        D_0027A598.Unknown1664 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187E00__5cGame);
#ifdef SKIP_ASM
float cGame::func_00187E00()
{
    return D_0027A598.getOptions()->Unknown760;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187E10__5cGamef);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188090__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00188090()
{
    return D_0027A598.getOptions()->Unknown73C != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001880A0__5cGamei);
#ifdef SKIP_ASM
void cGame::func_001880A0(int value)
{
    Unknown29C = value ^ 1;
    func_00188F68(this);
    if (value != D_0027A598.getOptions()->Unknown73C) {
        D_0027A598.getOptions()->Unknown73C = value;
        D_0027A598.Unknown1664 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001880F0);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188208__5cGame);
#ifdef SKIP_ASM
void cGame::func_00188208()
{
    for (int i = 0; i < Unknown298; i++) {
        func_0015F258(Views[i].Unknown10);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188270);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188D40);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188ED0);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188F68__FP5cGame);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001890D0);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189350);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189438);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189640__5cGame);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189730);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189820);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189900);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189B48__Fi);
#ifdef SKIP_ASM
cBxCamera* func_00189B48(int index)
{
    cGame* game = D_002852F8.getGame();
    if (index < game->Unknown298) {
        return game->func_00181D40(index)->Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189B78__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::func_00189B78(int index)
{
    ASSERT(index >= 0 && index < Unknown1C->Unknown88);
    return Unknown1C->Boarders[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189BA8);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189C70);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189E40);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189EF0);

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown189FD8);
#ifdef SKIP_ASM
// A fourth empty class (unnamed).
class cUnknown189FD8 {
public:
    ~cUnknown189FD8();
};
cUnknown189FD8::~cUnknown189FD8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189FF8__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00189FF8()
{
    D_002913B0.func_001C4F10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A008__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A008()
{
    D_002913B0.func_001C4EF0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A018__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A018(int value)
{
    D_002913B0.func_001C4EE8(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A028);
#ifdef SKIP_ASM
cUnknown18A028::~cUnknown18A028()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A0E0__14cUnknown18A0E0);
#ifdef SKIP_ASM
void cUnknown18A0E0::func_0018A0E0()
{
    Unknown00 = 0;
    Unknown04 = 0;
    MEM_fill(Unknown08, 0, sizeof(Unknown08));
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A100);
#ifdef SKIP_ASM
cUnknown18A100::~cUnknown18A100()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A120);
#ifdef SKIP_ASM
cUnknown18A120::~cUnknown18A120()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A170__Fv);
#ifdef SKIP_ASM
void func_0018A170()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A178__Fv);
#ifdef SKIP_ASM
void func_0018A178()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A180__Fv);
#ifdef SKIP_ASM
void func_0018A180()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A188__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0018A188()
{
    Unknown698.func_002192D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A190);
#ifdef SKIP_ASM
cUnknown18A190::~cUnknown18A190()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A1B0__FRC8t3Vectorf);
#ifdef SKIP_ASM
// Descriptive: a vector divided by a number, component by component.
t3Vector func_0018A1B0(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X / scale, v.Vector.Y / scale, v.Vector.Z / scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A1E0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// Descriptive: the dot product.
float func_0018A1E0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A210__FPv);
#ifdef SKIP_ASM
// The file's copy of the memory header's delete (see bx/bxobjnode.cpp).
void func_0018A210(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
