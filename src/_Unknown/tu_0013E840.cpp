#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "object/objunknown346488.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"

#ifdef SKIP_ASM

void func_00233448(cBXAudio* audio, cBoarder* rider);
#endif


#ifdef SKIP_ASM
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", gainFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(int previous)
{
    Unknown57B0.func_0010E260();
    Unknown1E4 = 0x1A;
    Unknown1E8 = 0;
    Unknown1EC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", loseFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(int next)
{
    Unknown13C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", resolve__10cAirMotion);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Moves the rider one frame through the air, and lets him land, knock against something or fall.
void cAirMotion::resolve()
{
    func_0012B340(Unknown140, Unknown150, Unknown12C * (1.0f / 60.0f), 0);
    Unknown57B0.func_00123EC8();
    if (Unknown57B0.Unknown40 != -1) {
        if (Unknown290 != Unknown57B0.Unknown40) {
            Unknown290 = Unknown57B0.Unknown40;
            Unknown29C = 0x80000001;
        } else if (Unknown29C >= 0) {
            Unknown29C = 0;
        }
    }
    tIntersectInfo info;
    int inAir = 1;
    float closing = 0.0f;
    const t4Vector& up = Unknown4AA0.getZAxis();
    t4Vector offset(-Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108(), 1.0f);
    t4Vector base = Unknown4AA0 * offset;
    t4Vector start = base + -100.0f * up;
    t4Vector end = base + 200.0f * up;
    cWorldLine line(start, end, 0.5f, kIntPrecision_Med);
    float depth = func_0025AFF8(&D_00346488, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430));
    if (depth >= 0.0f) {
        Unknown2A0 = info.Inorm;
        closing = Unknown2A0 * Unknown150;
        if (closing < 0.0f) {
            tquat turned = Unknown170;
            t4Vector position = Unknown140;
            float sine;
            float cosine;
            func_00250C10(Unknown1D0 * -0.5f, &sine, &cosine);
            tquat lean(cosine, 0.0f, 0.0f, sine);
            func_00250C10(Unknown1D4 * -0.5f, &sine, &cosine);
            lean *= tquat(cosine, sine, 0.0f, 0.0f);
            turned *= lean;
            t4Vector foot(0.0f, 0.0f, Unknown79C.Unknown24[Unknown79C.Unknown3D3C[0]].getUnknown108().Vector.Z, 0.0f);
            t4Vector offset = turned.xform(lean.invxform(foot) - foot);
            Unknown140 += offset;
            bool free = func_00128AE8();
            Unknown140 = position;
            if (free) {
                closing = Unknown2A0 * Unknown150;
                if (Unknown1BC < D_00337C58->Unknown730->Unknown24->Unknown000[Unknown290].Unknown18 * 0.5f) {
                    inAir = 0;
                    if (Unknown1BC < 0.0f) {
                        Unknown140 = Unknown2D0 - offset;
                        Unknown1BC = 0.0f;
                    }
                }
            }
        }
    }
    if (inAir) {
        func_00125CB8();
        func_00125088();
        Unknown470.setSphMask(0xCF);
        cWorldBoarder test(&Unknown470, false);
        float hit = func_0025AFF8(&D_00346488, &test, &info, 0);
        if (hit > 0.0f) {
            t4Vector push = 1.1f * info.Inorm * hit;
            func_001267A0(push);
            Unknown140 += push;
            closing = info.Inorm * Unknown150;
            if (closing < 0.0f) {
                float limit = closing * (-1.0f / (80.0f * (100000.0f / 3600.0f)));
                limit = (limit > 1.0f ? 1.0f : limit) * 0.3f + 0.6f;
                if (info.Inorm * up > limit) {
                    t4Vector cross = up % info.Inorm;
                    float length = ~cross;
                    if (EA::Math::fAbs(length) > 0.00001f) {
                        cross /= length;
                        float angle = EA::Math::fASin(length);
                        if (angle > 0.104719758f) {
                            angle = 0.104719758f;
                        }
                        float sine;
                        float cosine;
                        func_00250C10(angle * 0.5f, &sine, &cosine);
                        tquat turn(cosine, sine * cross.Vector.X, sine * cross.Vector.Y, sine * cross.Vector.Z);
                        Unknown170 = multiply(turn, Unknown170);
                        func_00129008();
                    }
                    Unknown150 -= closing * info.Inorm;
                } else {
                    tAIUnknownWipeOut wipeOut;
                    wipeOut.Unknown00 = info.Ipos;
                    wipeOut.Unknown10 = !Unknown150;
                    wipeOut.Velocity = info.Inorm;
                    wipeOut.Unknown30 = closing;
                    func_0011A798(info.Ipos, Unknown150, info.Inorm);
                    func_0011D830(wipeOut);
                    func_0011B018(Unknown5820.func_00156DE0(0));
                }
            }
        }
        Unknown470.sphMask = 0xFFFFFFFF;
    } else {
        Unknown57B0.func_00123F00();
        Unknown5AE0->cLandNormalControl::func_001398A0(closing);
        // The factor is 0xBA3CBE63, one step from -0.00072 (-1 over 50 km/h in cm/s), which gives 0xBA3CBE62.
        func_0011A7A0(closing * -0.00072000007f);
        if (Unknown46C0.func_0015EEC0(1) == 0x1A) {
            Unknown46C0.func_0015F050();
        }
        float first;
        float second;
        if (func_0012BA78(Unknown2A0, first, second)) {
            Unknown798 = -closing;
            bool fakie = Unknown1B4 != Unknown464->Unknown40;
            if (EA::Math::fAbs(first) > 1.57079637f) {
                fakie = !fakie;
            }
            func_0013F270(first, second, closing);
            second = bracket(0.261799395f, EA::Math::fAbs(second), 0.87266463f);
            if (second > 0.261799395f) {
                Unknown150 *= second * -0.245418459f + 1.06425035f;
            }
            first = bracket(0.436332315f, EA::Math::fAbs(first), 1.39626336f);
            if (first > 0.436332315f) {
                Unknown150 *= first * -0.260324538f + 1.11358798f;
            }
            int tricks = Unknown5820.Unknown74.Unknown14;
            float points = Unknown5820.func_001569B0(0, fakie, Unknown2A0.Vector.Z < 0.7f);
            func_0011B018(points);
            float levels[10] = { 0.75f, 0.68f, 0.6f, 0.55f, 0.5f, 0.45f, 0.4f, 0.35f, 0.3f, 0.25f };
            if (Unknown5820.Unknown74.Unknown14 > tricks) {
                func_0010DB98(2.0f);
                func_0011F3B8(1, 100.0f);
                if (func_0011F430() && tricks < 6) {
                    func_00233448(D_00343050, this);
                }
                Unknown28 = (Unknown28 + 1) % 4;
            } else if (points > levels[Unknown464->Unknown74]) {
                func_0011F3B8(1, points);
            }
            Unknown5AE0->func_0011EB78(closing);
            D_00343050->Land(this, points);
        } else {
            Unknown798 = -closing;
            tAIUnknownWipeOut wipeOut;
            wipeOut.Unknown00 = info.Ipos;
            wipeOut.Unknown10 = !Unknown150;
            wipeOut.Velocity = info.Inorm;
            wipeOut.Unknown30 = closing;
            func_0011A798(info.Ipos, Unknown150, info.Inorm);
            func_0011D830(wipeOut);
            func_0011B018(Unknown5820.func_00156DE0(0));
        }
        func_0010DB80();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", func_0013F270__10cAirMotionfff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::func_0013F270(float turn, float lean, float fall)
{
    bool backwards = 1.5707964f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    func_0011F610(2);
    if (Unknown46C0.func_0015EEC0(0) == 0xE) {
        cBoarder* rider = this;
        rider->Unknown208.set(1.0f);
        rider->Unknown1FC.clear();
        rider->Unknown214.clear();
        rider->Unknown268.clear();
        rider->Unknown46C0.func_001514E0(0x1FF, 0, 5);
        func_0011F608(0xC);
    } else if (Unknown420 == 2) {
        if (backwards) {
            Unknown1B4 ^= 1;
            float direction = Unknown1B4 ? 3.1415927f : 0.0f;
            cAIUnknown46C0* animation = &Unknown46C0;
            animation->Unknown020 = minradian(direction);
            func_00128E90(Unknown1A0, 3.1415927f);
            Unknown46C0.func_0015EEF8(-3.1415927f);
            Unknown320 = -Unknown320;
            Unknown330 = -Unknown330;
            if (Unknown1B4 != Unknown464->Unknown40) {
                Unknown46C0.func_001514E0(0x240, 0, 5);
            } else {
                Unknown46C0.func_001514E0(0x1FF, 0, 5);
            }
            func_0011F608(0xB);
        } else if (Unknown1B4 != Unknown464->Unknown40) {
            Unknown46C0.func_001514E0(0x240, 0, 5);
            func_0011F608(0xB);
        } else if (hard) {
            Unknown46C0.func_001514E0(0x23E, 0, 5);
            func_0011F608(0xB);
        } else if (leaning) {
            Unknown46C0.func_001514E0(0x242, 0, 5);
            func_0011F608(0xB);
        } else {
            Unknown46C0.func_001514E0(0x1FF, 0, 5);
            func_0011F608(0xC);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                Unknown46C0.func_001514E0(0x243, 0, 5);
            } else {
                Unknown46C0.func_001514E0(0x23F, 0, 5);
            }
        } else if (leaning) {
            Unknown46C0.func_001514E0(0x242, 0, 5);
        } else {
            Unknown46C0.func_001514E0(0x23E, 0, 5);
        }
        func_0011F608(0xB);
    } else {
        Unknown46C0.func_001514E0(0x1FF, 0, 5);
        func_0011F608(0xC);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", writeToReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAirMotionState* state = this;
    state->StateSize = sizeof(cAirMotionState);
    state->StateMarker = 0xDEADBEF0;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAirMotionState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__10cAirMotionP14cBxReplayFrame (_Unknown/tu_00109308): no function of this game is paired with it
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", readFromReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
    ASSERT(cAirMotionState::StateSize == sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", _GLOBAL_$I$gainFocus__10cAirMotioni);


INCLUDE_ASM("_Unknown/tu_0013E840", func_0013F628);

INCLUDE_ASM("_Unknown/tu_0013E840", func_0013F630);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector func_0013F630(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif


INCLUDE_ASM("_Unknown/tu_0013E840", gainFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::gainFocus(int previous)
{
    Unknown1C0 = 0.0f;
    Unknown1DC = 0;
    cGroundMotionState::Unknown08 = 0.0f;
}
#endif

