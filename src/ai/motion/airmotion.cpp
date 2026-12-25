#include "input/input.h"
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
extern "C" float evLand(cRiderMetrix* scoring, int which, bool fakie, bool steep);

// The surface's record (descriptive name); the assert leaves a lone sltiu.
static inline const tSurfData* getSurface(const cSurfPropCache* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
#endif

INCLUDE_ASM("ai/motion/airmotion", gainFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(int previous)
{
    AirPredictor.startLaunchIntoAir();
    CurGrab = kIS_NoGrab;
    TweakState = 0;
    GrabHoldTicks = 0;
}
#endif

INCLUDE_ASM("ai/motion/airmotion", loseFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(int next)
{
    HasTrickBoost = 0;
}
#endif

INCLUDE_ASM("ai/motion/airmotion", resolve__10cAirMotion);
#ifdef SKIP_ASM
// Moves the rider one frame through the air, and lets him land, knock against something or fall.
void cAirMotion::resolve()
{
    predictFlight(TimeWarp * (1.0f / 60.0f), Position, Velocity);
    Unknown160 = ~Velocity;
    AirPredictor.updateTimes();
    int surface = AirPredictor.getUnknown40();
    if (surface != -1) {
        ASSERT(static_cast<unsigned int>(surface) < 0x12);
        if (SurfaceType != surface) {
            SurfaceType = surface;
            SurfaceChanged = 0x80000001;
        } else if (SurfaceChanged >= 0) {
            SurfaceChanged = 0;
        }
    }
    tIntersectInfo info;
    bool inAir = true;
    float closing = 0.0f;
    t4Vector start = Position + -100.0f * Up;
    t4Vector end = Position + 200.0f * Up;
    cWorldLine line(start, end, 0.5f, kIntPrecision_Med);
    float depth = terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&GroundHint));
    if (depth >= 0.0f) {
        GroundNormal = info.Inorm;
        closing = GroundNormal * Velocity;
        if (closing < 0.0f && updateGround()) {
            closing = GroundNormal * Velocity;
            if (SnowOffset < getSurface(D_002852F8.getGame()->SnowCache, SurfaceType)->AirHeight * 0.5f) {
                inAir = false;
                if (SnowOffset < 0.0f) {
                    Position = SurfacePos;
                    SnowOffset = 0.0f;
                }
            }
        }
    }
    if (inAir) {
        func_00110148();
        checkObjectCollisions();
        SphereTree.setSphMask(0xCF);
        cWorldBoarder test(&SphereTree, false);
        float hit = terrainIntersect(&gCourseData, &test, &info, 0);
        if (hit > 0.0f) {
            t4Vector push = info.Inorm * 1.1f * hit;
            moveFromCollision(push);
            Position += push;
            closing = info.Inorm * Velocity;
            if (closing < 0.0f) {
                float limit = closing * (-1.0f / (80.0f * (100000.0f / 3600.0f)));
                limit = (limit > 1.0f ? 1.0f : limit) * 0.3f + 0.6f;
                if (info.Inorm * Up > limit) {
                    t4Vector cross = Up % info.Inorm;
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
                    Rotation = multiply(turn, Rotation);
                    updateOrientationImplicit();
                    Velocity -= info.Inorm * closing;
                    Unknown160 = ~Velocity;
                } else {
                    tAIUnknownWipeOut wipeOut;
                    wipeOut.Unknown00 = info.Ipos;
                    wipeOut.Unknown10 = !Velocity;
                    wipeOut.Velocity = info.Inorm;
                    wipeOut.Unknown30 = closing;
                    rumbleOnHit(info.Ipos, Velocity, info.Inorm);
                    startWipeout(reinterpret_cast<const tRiderFrame*>(&wipeOut));
                    flagEventBoostPowerUp(getScoring()->evWipeout(false));
                }
            }
        }
        SphereTree.setSphMask(0xFFFFFFFF);
    } else {
        AirPredictor.land();
        Handler->setLandCrouch(closing);
        // The factor is 0xBA3CBE63, one step from -0.00072 (-1 over 50 km/h in cm/s), which gives 0xBA3CBE62.
        rumble(closing * -0.00072000007f);
        float first;
        float second;
        if (checkLanding(GroundNormal, first, second)) {
            LastLandSpeed = -closing;
            bool fakie = IsRidingFakie != reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28;
            if (EA::Math::fAbs(first) > 1.57079637f) {
                fakie = !fakie;
            }
            playLandAnim(first, second, closing);
            second = bracket(0.261799395f, EA::Math::fAbs(second), 0.87266463f);
            if (second > 0.261799395f) {
                Velocity *= second * -0.245418459f + 1.06425035f;
            }
            first = bracket(0.436332315f, EA::Math::fAbs(first), 1.39626336f);
            if (first > 0.436332315f) {
                Velocity *= first * -0.260324538f + 1.11358798f;
            }
            Unknown160 = ~Velocity;
            bool steep = GroundNormal.Vector.Z < 0.7f;
            flagEventBoostPowerUp(evLand(getScoring(), 0, fakie, steep));
            Handler->addLanding(closing);
        } else {
            tAIUnknownWipeOut wipeOut;
            wipeOut.Unknown00 = info.Ipos;
            wipeOut.Unknown10 = !Velocity;
            wipeOut.Velocity = info.Inorm;
            wipeOut.Unknown30 = closing;
            rumbleOnHit(info.Ipos, Velocity, info.Inorm);
            startWipeout(reinterpret_cast<const tRiderFrame*>(&wipeOut));
            flagEventBoostPowerUp(getScoring()->evWipeout(false));
        }
    }
}
#endif

INCLUDE_ASM("ai/motion/airmotion", playLandAnim__10cAirMotionfff);
#ifdef SKIP_ASM
// Descriptive names.
static inline bool isClipType(int clip, int type) { return gRiderSequenceInfo[clip].AnimCategory == type; }

// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::playLandAnim(float turn, float lean, float fall)
{
    bool backwards = 1.5707964f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    setMotionState(2);
    cAnimPlayer* player = reinterpret_cast<cAnimPlayer*>(Unknown6CF4);
    if (isClipType(player->Unknown08, 0xF)) {
        Crouch.set(1.0f);
        Brake.clear();
        Lean.clear();
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
        setControlState(0xC);
    } else if (BoardKind == 2) {
        if (backwards) {
            IsRidingFakie ^= 1;
            player->setHeadingOffset(IsRidingFakie ? 3.1415927f : 0.0f);
            rotateOrientation(Up, 3.1415927f);
            reinterpret_cast<cAnimPlayer*>(Unknown6CF4)->changeHeadingOffset(-3.1415927f);
            SlipDir = -SlipDir;
            DigDir = -DigDir;
            if (IsRidingFakie != reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x6F, 0, 5);
            } else {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
            }
            setControlState(0xB);
        } else if (IsRidingFakie != reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x6F, 0, 5);
            setControlState(0xB);
        } else if (hard) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x6D, 0, 5);
            setControlState(0xB);
        } else if (leaning) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x71, 0, 5);
            setControlState(0xB);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
            setControlState(0xC);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x72, 0, 5);
            } else {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x6E, 0, 5);
            }
        } else if (leaning) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x71, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x6D, 0, 5);
        }
        setControlState(0xB);
    } else {
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
        setControlState(0xC);
    }
}
#endif

INCLUDE_ASM("ai/motion/airmotion", writeToReplayFrame__10cAirMotionP14cBxReplayFrame);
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

INCLUDE_ASM("ai/motion/airmotion", readFromReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
    ASSERT(cAirMotionState::StateSize == sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("ai/motion/airmotion", _GLOBAL_$I$gainFocus__10cAirMotioni);


INCLUDE_ASM("ai/motion/airmotion", func_0013F628);
#ifdef SKIP_ASM
// The player's clip mixer is at 0x20.
class cSkelSequenceList {
public:
    void changeHeadingOffset(float amount);
};
struct tPlayerMixerView {
    char Unknown00[0x20];
    cSkelSequenceList Mixer;
};
extern "C" void func_0013F628(tPlayerMixerView* player, float value)
{
    player->Mixer.changeHeadingOffset(value);
}
#endif

INCLUDE_ASM("ai/motion/airmotion", func_0013F630);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector func_0013F630(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif


INCLUDE_ASM("ai/motion/airmotion", gainFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::gainFocus(int previous)
{
    KneeOffset = 0.0f;
    RailslideMode = kRSM_None;
    cGroundMotionState::ChatterTime = 0.0f;
}
#endif

