#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "object/objunknown346488.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"
#include "main/game.h"
#include "bx/appman.h"
#include "math/quat.h"
#include "bxassert.h"

#ifdef SKIP_ASM

#endif


#ifdef SKIP_ASM
#endif
#endif

#ifdef SKIP_ASM
extern "C" float func_001377D0(cRiderMetrix* scoring, int which, bool fakie, bool steep);

// The surface's record (descriptive name); the assert leaves a lone sltiu.
static inline const tSurfData* getSurface(const cSurfPropCache* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", gainFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(int previous)
{
    Unknown57B0.startLaunchIntoAir();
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
#ifdef SKIP_ASM
// Moves the rider one frame through the air, and lets him land, knock against something or fall.
void cAirMotion::resolve()
{
    predictFlight(Unknown12C * (1.0f / 60.0f), Unknown140, Unknown150);
    Unknown160 = ~Unknown150;
    Unknown57B0.updateTimes();
    int surface = Unknown57B0.getUnknown40();
    if (surface != -1) {
        ASSERT(static_cast<unsigned int>(surface) < 0x12);
        if (Unknown290 != surface) {
            Unknown290 = surface;
            Unknown29C = 0x80000001;
        } else if (Unknown29C >= 0) {
            Unknown29C = 0;
        }
    }
    tIntersectInfo info;
    bool inAir = true;
    float closing = 0.0f;
    t4Vector start = Unknown140 + -100.0f * Unknown1A0;
    t4Vector end = Unknown140 + 200.0f * Unknown1A0;
    cWorldLine line(start, end, 0.5f, kIntPrecision_Med);
    float depth = terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430));
    if (depth >= 0.0f) {
        Unknown2A0 = info.Inorm;
        closing = Unknown2A0 * Unknown150;
        if (closing < 0.0f && updateGround()) {
            closing = Unknown2A0 * Unknown150;
            if (Unknown1BC < getSurface(D_002852F8.getGame()->Unknown1C, Unknown290)->Unknown14 * 0.5f) {
                inAir = false;
                if (Unknown1BC < 0.0f) {
                    Unknown140 = Unknown2D0;
                    Unknown1BC = 0.0f;
                }
            }
        }
    }
    if (inAir) {
        func_00110148();
        checkObjectCollisions();
        Unknown470.setSphMask(0xCF);
        cWorldBoarder test(&Unknown470, false);
        float hit = terrainIntersect(&gCourseData, &test, &info, 0);
        if (hit > 0.0f) {
            t4Vector push = info.Inorm * 1.1f * hit;
            func_00110EA8(push);
            Unknown140 += push;
            closing = info.Inorm * Unknown150;
            if (closing < 0.0f) {
                float limit = closing * (-1.0f / (80.0f * (100000.0f / 3600.0f)));
                limit = (limit > 1.0f ? 1.0f : limit) * 0.3f + 0.6f;
                if (info.Inorm * Unknown1A0 > limit) {
                    t4Vector cross = Unknown1A0 % info.Inorm;
                    float length = ~cross;
                    cross /= length;
                    float angle = EA::Math::fASin(length);
                    if (angle > 0.104719758f) {
                        angle = 0.104719758f;
                    }
                    float sine;
                    float cosine;
                    fSinCos(angle * 0.5f, &sine, &cosine);
                    tquat turn(cosine, sine * cross.Vector.X, sine * cross.Vector.Y, sine * cross.Vector.Z);
                    Unknown170 = multiply(turn, Unknown170);
                    updateOrientationImplicit();
                    Unknown150 -= info.Inorm * closing;
                    Unknown160 = ~Unknown150;
                } else {
                    tAIUnknownWipeOut wipeOut;
                    wipeOut.Unknown00 = info.Ipos;
                    wipeOut.Unknown10 = !Unknown150;
                    wipeOut.Velocity = info.Inorm;
                    wipeOut.Unknown30 = closing;
                    rumbleOnHit(info.Ipos, Unknown150, info.Inorm);
                    func_0010A088(reinterpret_cast<const tRiderFrame*>(&wipeOut));
                    flagEventBoostPowerUp(getScoring()->evWipeout(false));
                }
            }
        }
        Unknown470.setSphMask(0xFFFFFFFF);
    } else {
        Unknown57B0.land();
        Unknown5AE0->setLandCrouch(closing);
        // The factor is 0xBA3CBE63, one step from -0.00072 (-1 over 50 km/h in cm/s), which gives 0xBA3CBE62.
        rumble(closing * -0.00072000007f);
        float first;
        float second;
        if (func_00114F78(Unknown2A0, first, second)) {
            Unknown798 = -closing;
            bool fakie = Unknown1B4 != reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28;
            if (EA::Math::fAbs(first) > 1.57079637f) {
                fakie = !fakie;
            }
            playLandAnim(first, second, closing);
            second = bracket(0.261799395f, EA::Math::fAbs(second), 0.87266463f);
            if (second > 0.261799395f) {
                Unknown150 *= second * -0.245418459f + 1.06425035f;
            }
            first = bracket(0.436332315f, EA::Math::fAbs(first), 1.39626336f);
            if (first > 0.436332315f) {
                Unknown150 *= first * -0.260324538f + 1.11358798f;
            }
            Unknown160 = ~Unknown150;
            bool steep = Unknown2A0.Vector.Z < 0.7f;
            flagEventBoostPowerUp(func_001377D0(getScoring(), 0, fakie, steep));
            Unknown5AE0->addLanding(closing);
        } else {
            tAIUnknownWipeOut wipeOut;
            wipeOut.Unknown00 = info.Ipos;
            wipeOut.Unknown10 = !Unknown150;
            wipeOut.Velocity = info.Inorm;
            wipeOut.Unknown30 = closing;
            rumbleOnHit(info.Ipos, Unknown150, info.Inorm);
            func_0010A088(reinterpret_cast<const tRiderFrame*>(&wipeOut));
            flagEventBoostPowerUp(getScoring()->evWipeout(false));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E840", playLandAnim__10cAirMotionfff);
#ifdef SKIP_ASM
// Descriptive names.
static inline bool isClipType(int clip, int type) { return D_002AC2C0[clip].Unknown04 == type; }

// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::playLandAnim(float turn, float lean, float fall)
{
    bool backwards = 1.5707964f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    setMotionState(2);
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    if (isClipType(player->Unknown08, 0xF)) {
        Unknown208.set(1.0f);
        Unknown1FC.clear();
        Unknown214.clear();
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
        setControlState(0xC);
    } else if (Unknown420 == 2) {
        if (backwards) {
            Unknown1B4 ^= 1;
            player->setHeadingOffset(Unknown1B4 ? 3.1415927f : 0.0f);
            rotateOrientation(Unknown1A0, 3.1415927f);
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_001110B8(-3.1415927f);
            Unknown320 = -Unknown320;
            Unknown330 = -Unknown330;
            if (Unknown1B4 != reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x6F, 0, 5);
            } else {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
            }
            setControlState(0xB);
        } else if (Unknown1B4 != reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x6F, 0, 5);
            setControlState(0xB);
        } else if (hard) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x6D, 0, 5);
            setControlState(0xB);
        } else if (leaning) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x71, 0, 5);
            setControlState(0xB);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
            setControlState(0xC);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x72, 0, 5);
            } else {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x6E, 0, 5);
            }
        } else if (leaning) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x71, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x6D, 0, 5);
        }
        setControlState(0xB);
    } else {
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
        setControlState(0xC);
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
#ifdef SKIP_ASM
// The player's clip mixer is at 0x20.
class cUnknown148998 {
public:
    void func_00148760(float amount);
};
struct tPlayerMixerView {
    char Unknown00[0x20];
    cUnknown148998 Mixer;
};
extern "C" void func_0013F628(tPlayerMixerView* player, float value)
{
    player->Mixer.func_00148760(value);
}
#endif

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

