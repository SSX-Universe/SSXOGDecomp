// Three cBxObjNode subclasses (12-slot vtables 0x2AFEA8, 0x2AFF10, 0x2AFF78) and int accessors (not a menu).
// Evidence: vtables.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
extern cBXAudio* D_002C56E8;
// The rider as func_00164DA8 reads it.
struct tSoundRiderView {
    /* 0x00 */ char Unknown00[0xE0];
    /* 0xE0 */ float Speed;
};
// What the nodes are given.
struct cUnknown164Target {
    /* 0x00 */ char Unknown0[0x34];
    /* 0x34 */ short Unknown34;
    /* 0x36 */ short Unknown36; // its kind
    /* 0x38 */ short Unknown38;
    /* 0x3A */ short Unknown3A;
    /* 0x3C */ char Unknown3C[4];
    /* 0x40 */ int Unknown40;
    /* 0x44 */ char Unknown44[0x8];
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ char Unknown50[0xC];
    /* 0x5C */ float Unknown5C;
};
// Three node classes (vtables 0x2AFF78, 0x2AFEA8 and 0x2AFF10, 12 slots).
class cUnknown164BD0 : public cBxObjNode {
public:
    /* 0x0C */ cUnknown164Target* UnknownC;
    /* 0x10 */ int Unknown10; // a countdown
    /* 0x14 */ int Unknown14; // the sound's handle

    cUnknown164BD0(int bucket);
    virtual ~cUnknown164BD0();
    virtual int func_00164C50(cUnknown164Target* target);
    virtual void func_00164C88();
    virtual int func_00164DA8(cUnknown164Target* target);
    int func_00164D80();
    void func_00164CF0();
};
class cUnknown164E60 : public cUnknown164BD0 {
public:
    cUnknown164E60(int bucket);
    virtual ~cUnknown164E60();
    void func_00164EE0();
};
class cUnknown164F60 : public cUnknown164BD0 {
public:
    cUnknown164F60(int bucket);
    virtual ~cUnknown164F60();
    void func_00164FE0();
};
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __14cUnknown164BD0i);
#ifdef SKIP_ASM
cUnknown164BD0::cUnknown164BD0(int bucket)
    : cBxObjNode(bucket)
{
    UnknownC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_14cUnknown164BD0);
#ifdef SKIP_ASM
cUnknown164BD0::~cUnknown164BD0()
{
    func_00164C88();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164C50__14cUnknown164BD0P17cUnknown164Target);
#ifdef SKIP_ASM
int cUnknown164BD0::func_00164C50(cUnknown164Target* target)
{
    if (!target) {
        return 0;
    }
    int count = target->Unknown4C;
    UnknownC = target;
    target->Unknown40 |= 2;
    Unknown10 = count;
    if (count <= 0) {
        Unknown10 = 100;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164C88__14cUnknown164BD0);
#ifdef SKIP_ASM
// 95.2%: retail keeps the branch on the kind apart from the branch on the flag with another register.
// Lets the target go, fading its sound out.
void cUnknown164BD0::func_00164C88()
{
    cUnknown164Target* target = UnknownC;
    UnknownC = 0;
    if (target) {
        if (target->Unknown36 == 0) {
            if (target->Unknown34 == 1) {
                D_002C56E8->BANKMONITOR_FadeOut(Unknown14, 0.5f);
            }
        }
        target->Unknown40 &= ~2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164CF0__14cUnknown164BD0);
#ifdef SKIP_ASM
// A frame: the node goes away when it has no target, or its countdown ends.
void cUnknown164BD0::func_00164CF0()
{
    if (!UnknownC) {
        delete this;
    } else if ((UnknownC->Unknown40 & 1) == 0 && !func_00164D80()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164D78__Fv);
#ifdef SKIP_ASM
void func_00164D78()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164D80__14cUnknown164BD0);
#ifdef SKIP_ASM
int cUnknown164BD0::func_00164D80()
{
    if (--Unknown10 < 0) {
        Unknown10 = 0;
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164DA8__14cUnknown164BD0P17cUnknown164Target);
#ifdef SKIP_ASM
// 86.2%: the switch with its two empty cases and the result's test compile differently.
// Starts the target's sound if the first rider is fast enough.
int cUnknown164BD0::func_00164DA8(cUnknown164Target* target)
{
    const tSoundRiderView* rider = reinterpret_cast<const tSoundRiderView*>(D_002852F8.getGame()->func_00189B78(0));
    if (target->Unknown5C * 0.27777779f <= rider->Speed * 0.036f) {
        switch (target->Unknown36) {
        case 0:
            if (target->Unknown38 >= 0 && target->Unknown3A >= 0) {
                Unknown14 = D_002C56E8->func_00202518(reinterpret_cast<tAudioEmitter*>(target));
                return Unknown14 != -1;
            }
            break;
        case 1:
            break;
        case 2:
            break;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __14cUnknown164E60i);
#ifdef SKIP_ASM
cUnknown164E60::cUnknown164E60(int bucket)
    : cUnknown164BD0(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_14cUnknown164E60);
#ifdef SKIP_ASM
cUnknown164E60::~cUnknown164E60()
{
    func_00164C88();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164EE0__14cUnknown164E60);
#ifdef SKIP_ASM
void cUnknown164E60::func_00164EE0()
{
    if (!UnknownC) {
        delete this;
    } else if (!func_00164D80()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __14cUnknown164F60i);
#ifdef SKIP_ASM
cUnknown164F60::cUnknown164F60(int bucket)
    : cUnknown164BD0(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_14cUnknown164F60);
#ifdef SKIP_ASM
cUnknown164F60::~cUnknown164F60()
{
    func_00164C88();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164FE0__14cUnknown164F60);
#ifdef SKIP_ASM
void cUnknown164F60::func_00164FE0()
{
    if (!UnknownC) {
        delete this;
    } else if (!func_00164D80()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _GLOBAL_$I$func_00164D78__Fv);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650B8__FPCi);
#ifdef SKIP_ASM
int func_001650B8(const int* object)
{
    return object[0x18 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650C0__FPii);
#ifdef SKIP_ASM
void func_001650C0(int* object, int value)
{
    object[0x18 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650C8__FPCi);
#ifdef SKIP_ASM
int func_001650C8(const int* object)
{
    return object[0x14 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650D0__FPii);
#ifdef SKIP_ASM
void func_001650D0(int* object, int value)
{
    object[0x14 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650D8__FPCi);
#ifdef SKIP_ASM
int func_001650D8(const int* object)
{
    return object[0x10 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650E0__FPii);
#ifdef SKIP_ASM
void func_001650E0(int* object, int value)
{
    object[0x10 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650E8__FPCi);
#ifdef SKIP_ASM
int func_001650E8(const int* object)
{
    return object[0xC / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650F0__FPii);
#ifdef SKIP_ASM
void func_001650F0(int* object, int value)
{
    object[0xC / 4] = value;
}
#endif
