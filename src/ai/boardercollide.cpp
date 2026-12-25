#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#endif
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"

// The animation mixer at 0x20 of the player (ai/boarderanim).
#include "math/quat.h"
#include "_Unknown/tu_00257DC0.h"
#include "object/counternode.h"
#include "object/rigidbody.h"
#include "intersect/bxtree.h"
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId ref);
extern cCourseData gCourseData;
#include "ai/riderscore.h"

extern "C" int func_0021C970(cCourseData* table, const t4Vector& position, const t4Vector& direction,
                             tIntersectInfo* info);
extern "C" float evLand(cRiderMetrix* scoring, int which, int fakie, int steep);
// A row of a matrix copied component by component (descriptive name).
static inline t4Vector axisOf(const t4Matrix& matrix, int row)
{
    return t4Vector(matrix.Rows[row].Vector.X, matrix.Rows[row].Vector.Y, matrix.Rows[row].Vector.Z,
                    matrix.Rows[row].Vector.W);
}
// What this file reads of a rider's entry.
struct tUnitEntry {
    char Unknown00[0x12];
    unsigned char Unknown12;
    char Unknown13[0x15];
    int Unknown28;
    char Unknown2C[0x1C];
    float Unknown48;
};
extern "C" int func_00150F70(cUnknown151980* self, int kind);
// The tick of the race, from the AI manager (the game asked with its check).
static inline int getTick() { return reinterpret_cast<const int*>(D_002852F8.getGame()->AI)[0x18 / 4]; }
// The part of the settings object that the mode is in (gGameData + 0x1278).
struct tUnitSettings {
    char Unknown000[0x278];
    int Mode;
};
extern tUnitSettings D_0027B810;
// What the rider keeps about a blow (boarder.cpp's copy goes to the handler).
struct tRiderFrame {
    t4vect Rows[3];
    float Unknown30;
};
// What this file reads of an object of the course, and of the node that moves it.
struct tUnitNode {
    char Unknown00[8];
    virtual int func_1();
    virtual int func_2();
    virtual int func_3();
    virtual int func_4();
    virtual int func_5();
    virtual int func_6();
    virtual int func_7();
    virtual int func_8();
    virtual int func_9();
    virtual int func_10();
};
struct tUnitInstance {
    char Unknown000[0xE8];
    int Unknown0E8; // flags

    float Unknown0EC; // the mass, 0 for one that can't move
    char Unknown0F0[8];
    float Unknown0F8; // how much it gives back
    char Unknown0FC[2];
    short Unknown0FE;
    tUnitNode* Unknown100;
};
// A node of the broad phase as far as the rider asks it (its eleventh virtual gives its instance).
struct tUnitSortNode {
    char Unknown00[8];
    virtual void func_1();
    virtual void func_2();
    virtual void func_3();
    virtual void func_4();
    virtual void func_5();
    virtual void func_6();
    virtual void func_7();
    virtual void func_8();
    virtual void func_9();
    virtual void func_10();
    virtual tInstanceRecord* func_11();
};
class cRollerNode {
public:
    void startRolling(cBoarder* rider);
};
void onInstanceCollide(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
// The value of the handler's control at 0x610 that the stumble sets.
struct tStumbleValue {
    char Unknown00[8];
    float Unknown08;
    float Unknown0C;
};
static inline tStumbleValue* stumbleOf(cBoarderHandler* handler)
{
    return reinterpret_cast<tStumbleValue*>(reinterpret_cast<char*>(handler) + 0x610);
}
static inline float clampTurn(float value, float low, float high)
{
    return value < low ? low : (high < value ? high : value);
}
extern float kBumpSpins[5];
unsigned int _AIrand();

class cUnknown148998 {
public:
    void changeHeadingOffset(float value);
};
#endif

INCLUDE_ASM("ai/boardercollide", checkOpponentCollisions__8cBoarder);
#ifdef SKIP_ASM
// 97.0%: checked against the assembly; the behaviour is the same; retail keeps two of the punch's constants in
// saved registers through the second loop (16 bytes short).
// The rider against the others: the bodies are pushed apart and knock each other about, and a punch thrown at a
// rider within reach lands.
void cBoarder::checkOpponentCollisions()
{
    t4Vector direction;
    t4Vector position;
    t4Vector normal;
    cBroadPhaseBox* box = &BroadPhaseBox;
    for (cBroadPhasePair* pair = box->Pairs; pair; pair = pair->Next[pair->isSecond(box)]) {
        cBxSortObjNode* node = pair->getOtherChecked(box)->Owner;
        if (reinterpret_cast<const int*>(node)[0x14 / 4] != 0x1A) {
            continue;
        }
        cBoarder* other = static_cast<cBoarderHandler*>(node);
        tOpponentInfo* theirs = &other->Slots[AIIndex];
        tOpponentInfo* mine = &Slots[other->AIIndex];
        if (!SphereTree.IsRiderCollision(other->SphereTree, direction, position)) {
            continue;
        }
        if (hasFinishedWaiting()) {
            if (!other->hasFinishedWaiting()) {
                other->moveFromCollision(direction);
                other->Position += direction;
            }
        } else if (other->hasFinishedWaiting()) {
            moveFromCollision(-direction);
            Position -= direction;
        } else {
            direction *= 0.55f;
            moveFromCollision(-direction);
            Position -= direction;
            other->moveFromCollision(direction);
            other->Position += direction;
        }
        if (mine->CollideTick <= getTick() - 3) {
            mine->CollideTick = getTick();
            theirs->CollideTick = getTick();
            float mass = getMass();
            float otherMass = other->getMass();
            if (hasFinishedWaiting()) {
                mass = 1e30f;
            }
            if (other->hasFinishedWaiting()) {
                otherMass = 1e30f;
            }
            normal = !direction;
            float impulse = (other->Velocity * normal - Velocity * normal) / (mass + otherMass);
            int fell = doOpponentCollision(other, mine, normal, otherMass * impulse);
            int otherFell = other->doOpponentCollision(this, theirs, normal, -mass * impulse);
            if (otherFell && !fell) {
                mine->Unknown0C++;
                if (static_cast<unsigned int>(MotionState - MS_Wipeout) >= 2) {
                    awardKnockdown();
                    other->recordWipeout();
                }
            } else if (fell && !otherFell) {
                theirs->Unknown0C++;
                if (static_cast<unsigned int>(other->MotionState - MS_Wipeout) >= 2) {
                    other->awardKnockdown();
                    recordWipeout();
                }
            } else if (fell && otherFell) {
                other->flagEventBoostPowerUp(other->getScoring()->evWipeout(false));
                flagEventBoostPowerUp(getScoring()->evWipeout(false));
            }
            gpBXAudio->RiderCollision(this, other);
        }
    }

    int count = reinterpret_cast<const int*>(D_002852F8.getGame()->AI)[0x8C / 4];
    for (int i = 0; i < count; i++) {
        if (i == AIIndex) {
            continue;
        }
        cBoarder* other = D_002852F8.getGame()->getRider(i);
        tOpponentInfo* mine = &Slots[i];
        tOpponentInfo* theirs = &other->Slots[AIIndex];
        if (theirs->CollideTick == getTick()) {
            continue;
        }
        if (static_cast<unsigned int>(Unknown1E0 - 2) >= 2) {
            continue;
        }
        if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * 158.32506f < mine->XYDist) {
            continue;
        }
        if (150.0f < EA::Math::fAbs(Position.Vector.Z - other->Position.Vector.Z)) {
            continue;
        }
        if (getTick() - 3 < mine->CollideTick) {
            continue;
        }
        if (!func_00150F70(reinterpret_cast<cUnknown151980*>(Unknown6CF4), 1) ||
            func_00150F70(reinterpret_cast<cUnknown151980*>(Unknown6CF4), 2)) {
            continue;
        }
        float angle = minradian(mine->Theta - Heading);
        if (Unknown1E0 == 3) {
            angle = -angle;
        }
        if (!(0.26043791f < angle && angle < 2.5065284f)) {
            continue;
        }
        float mass = getMass();
        float otherMass = other->getMass();
        normal = !(other->Position - Position);
        float reach = 108.58082f;
        if (D_0027B810.Mode == 0) {
            reach = 249.59549f;
        }
        t4Vector push = 7.1016445f * normal;
        float impulse = reach + push * (other->Velocity - Velocity) * mass / (mass + otherMass);
        if (impulse > 0.0f) {
            float strength = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown12 * 0.73993200f *
                                 0.003921569f +
                             0.54663557f;
            if (other->doOpponentCollision(this, theirs, normal, impulse * strength)) {
                awardKnockdown();
                other->recordWipeout();
            }
            gpBXAudio->Punch(this, other);
            gpBXAudio->func_001F1A90(other);
            theirs->CollideTick = getTick();
            mine->CollideTick = getTick();
            mine->Unknown0C++;
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", doOpponentCollision__8cBoarderP8cBoarderP13tOpponentInfoRC8t4Vectorf);
#ifdef SKIP_ASM
// One rider against another: pushes this one away, and by how hard knocks him down or makes him stumble.
int cBoarder::doOpponentCollision(cBoarder* other, tOpponentInfo* slot, const t4Vector& direction, float impulse)
{
    float turn = minradian(Heading - slot->Theta);
    float hardness = EA::Math::fAbs(impulse);
    if (impulse < 0.0f) {
        impulse = -500.0f < impulse ? impulse : -500.0f;
    } else {
        impulse = impulse < 500.0f ? impulse : 500.0f;
    }
    float into = (direction * GroundNormal) * impulse;
    if (1000.0f < hardness && MotionState == MS_Ground && EA::Math::fAbs(turn) < 0.7853982f && into > 0.0f) {
        LaunchAmount = 1.0f;
        applyJumpPop(0.0f);
        setMotionState(MS_Air);
        setControlState(0xD);
        return 0;
    }
    t4Vector push;
    if (MotionState == MS_Air) {
        push = direction * impulse;
    } else {
        push = !(direction - GroundNormal * (direction * GroundNormal)) * impulse;
    }
    Velocity += push;
    Unknown160 = ~Velocity;
    rumble(impulse * 0.0012f);
    if (static_cast<unsigned int>(MotionState - MS_Wipeout) < 2) {
        return 0;
    }
    if (MotionState == MS_Air && into > 0.0f) {
        hardness = 0.0f;
    }
    float limit = D_0027B810.Mode == 0 ? 530.50287f : 721.13147f;
    if (limit < hardness || MotionState == MS_Railslide) {
        tRiderFrame hit;
        hit.Rows[0] = Position + direction * slot->XYDist;
        hit.Rows[1] = !Velocity;
        hit.Rows[2] = direction;
        hit.Unknown30 = impulse;
        startWipeout(&hit);
        return 1;
    }
    if (165.02005f < hardness) {
        doBump(direction, 0);
        gpBXAudio->func_001F2550(this, impulse * 0.0012f);
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boardercollide", doBump__8cBoarderRC8t4Vectori);
#ifdef SKIP_ASM
// Plays the stumble that fits the side the blow came from.
void cBoarder::doBump(const t4Vector& normal, int flag)
{
    if (ControlState != 2 && !flag) {
        flagEventBoostPowerUp(-0.0150390398f);
    }
    if (ControlState == 3 || ControlState == 0xE) {
        if (Forward * normal > 0.70710701f) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x74, 0, 5);
        } else if (Forward * normal < -0.70710701f) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x73, 0, 5);
        } else {
            float side = Side * normal;
            int isSlow = 0;
            if (Unknown160 < 2500.0f) {
                isSlow = (_AIrand() & 1) ^ 1;
            }
            if (IsRidingFakie) {
                side = -side;
            }
            if (side < 0.0f) {
                if (isSlow) {
                    if (BoardKind == 2) {
                        float height = kBumpSpins[_AIrand() % 5];
                        tStumbleValue* value = stumbleOf(Handler);
                        value->Unknown08 = height;
                        value->Unknown0C = 0.0f;
                    }
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x78, 0, 5);
                } else {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x76, 0, 5);
                }
            } else if (isSlow) {
                float height = kBumpSpins[_AIrand() % 5];
                tStumbleValue* value = stumbleOf(Handler);
                value->Unknown08 = height;
                value->Unknown0C = 0.0f;
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x77, 0, 5);
            } else {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x75, 0, 5);
            }
        }
        setControlState(2);
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", checkObjectCollisions__8cBoarder);
#ifdef SKIP_ASM
// 84.8%: checked against the assembly; the behaviour is the same; the saved registers are shared out differently (8
// bytes short), and retail tests the node's type as a switch does (as Tricky's func_00125088 has it; our switch
// comes out at 63%).
// What the rider's body runs into: the course's objects without a surface type, and the other boxes of the broad phase
// that his box overlaps (bodies that roll, and nodes that test for themselves).
void cBoarder::checkObjectCollisions()
{
    {
        tIntersectInfo info;
        cWorldBoarder test(&SphereTree, true);
        test.setUnknown2F0(1);
        float depth = staticObjectIntersect(&gCourseData, &test, &info);
        if (depth >= 0.0f) {
            if (MotionState == MS_Ground) {
                info.Inorm = !(info.Inorm - (info.Inorm * GroundNormal) * GroundNormal);
            }
            float speed = -info.Inorm * Velocity;
            tInstanceRecord* inst = findCourseInstance(&gCourseData, reinterpret_cast<tInstanceId&>(info.Inst));
            tRiderFrame hit;
            hit.Rows[0] = info.Ipos;
            hit.Rows[1] = !Velocity;
            hit.Rows[2] = info.Inorm;
            hit.Unknown30 = speed;
            onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(this), reinterpret_cast<tScriptPose*>(&hit),
                          reinterpret_cast<tScriptPose*>(&info));
            if (reinterpret_cast<const tUnitInstance*>(inst)->Unknown0E8 & 0x80) {
                doObjectCollision(inst, hit, info, depth);
            }
            gpBXAudio->CollisionSound(this, inst);
        }
    }
    cBroadPhaseBox* box = &BroadPhaseBox;
    for (cBroadPhasePair* pair = box->Pairs; pair; pair = pair->Next[pair->isSecond(box)]) {
        tUnitSortNode* node = reinterpret_cast<tUnitSortNode*>(pair->getOtherChecked(box)->Owner);
        tInstanceRecord* inst = node->func_11();
        int type = reinterpret_cast<const int*>(node)[0x14 / 4];
        if (type == 0) {
            t4Vector normal;
            t4Vector point;
            cRigidBody* body = reinterpret_cast<cRigidBody*>(reinterpret_cast<char*>(node) + 0x30);
            if (reinterpret_cast<bxSphereTree*>(reinterpret_cast<char*>(node) + 0x150)
                    ->IsRiderTreeCollision(&SphereTree, normal, point)) {
                tRiderFrame hit;
                hit.Rows[0] = point;
                hit.Rows[1] = !Velocity;
                hit.Rows[2] = !normal;
                t4Vector& along = reinterpret_cast<t4Vector&>(hit.Rows[2]);
                hit.Unknown30 = along * (Velocity - (body->Vel + body->AngVel % (point - body->Pose.P)));
                float speed = along * Velocity;
                if (speed > 0.0f) {
                    reactToCollision(hit, along, speed);
                }
                if (hit.Unknown30 < 0.0f) {
                    float closing = hit.Unknown30 * 1.3f;
                    t4Vector arm = point - body->Pose.P;
                    float impulse =
                        closing / (along * t4Vector(body->InvMOI * t3Vector(asVector3(arm % along)) % asVector3(arm),
                                                    0.0f) +
                                   body->getInvM() + 1.0f / getMass());
                    body->applyImpulse(arm, impulse * along);
                    reinterpret_cast<cRollerNode*>(node)->startRolling(this);
                }
            }
        } else if (type >= 0 && type < 0x104 && type >= 0x100) {
            if (reinterpret_cast<const tUnitInstance*>(inst)->Unknown0FE == -1) {
                tIntersectInfo info;
                cWorldBoarder test(&SphereTree, true);
                float depth = reinterpret_cast<cControllerNode*>(node)->intersectInstance(&test, &info);
                if (depth > 0.0f) {
                    tRiderFrame hit;
                    hit.Rows[0] = info.Ipos;
                    hit.Rows[1] = !Velocity;
                    hit.Rows[2] = info.Inorm;
                    hit.Unknown30 = info.Inorm * Velocity;
                    onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(this), reinterpret_cast<tScriptPose*>(&hit),
                                  reinterpret_cast<tScriptPose*>(&info));
                    if (reinterpret_cast<const tUnitInstance*>(inst)->Unknown0E8 & 0x80) {
                        doObjectCollision(inst, hit, info, depth);
                        gpBXAudio->CollisionSound(this, inst);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", turnFromCollision__8cBoarderRC14tIntersectInfo);
#ifdef SKIP_ASM
// Turns the rider a little towards the line of the surface he ran into.
void cBoarder::turnFromCollision(const tIntersectInfo& info)
{
    t4Vector across = !(Up % info.Inorm);
    t4Vector along = Up % across;
    float angle = EA::Math::fATan2(Forward * across, Forward * along);
    if (angle > 0.0f) {
        angle = clampTurn(1.9198622f - angle, 0.0f, 0.34906584f);
    } else {
        angle = clampTurn(-1.9198622f - angle, -0.34906584f, 0.0f);
    }
    if (angle != 0.0f) {
        rotateOrientation(Up, -angle);
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", doObjectCollision__8cBoarderP15tInstanceRecordRC11tRiderFrameRC14tIntersectInfof);
#ifdef SKIP_ASM
// The rider against an object of the course: pushed out of a fixed one, or sharing the speed with one that moves.
void cBoarder::doObjectCollision(tInstanceRecord* inst, const tRiderFrame& hit, const tIntersectInfo& info, float depth)
{
    if (ControlState == 0x17) {
        return;
    }
    const tUnitInstance* object = reinterpret_cast<const tUnitInstance*>(inst);
    float mass = object->Unknown0EC;
    float elastic = object->Unknown0F8;
    if (mass == 0.0f) {
        doBump(info.Inorm, 1);
        return;
    }
    addNormalDivergence(info.Inorm);
    float speed = -info.Inorm * Velocity;
    float impulse;
    if (!object->Unknown100 || object->Unknown100->func_10()) {
        t4Vector offset = depth * 1.1f * info.Inorm;
        Position += offset;
        moveFromCollision(offset);
        impulse = elastic * speed + speed;
        if (impulse < speed + 55.555553f) {
            impulse = speed + 55.555553f;
        }
        if (MotionState == MS_Ground) {
            turnFromCollision(info);
        }
    } else {
        float share = 1.0f / (getMass() / mass + 1.0f);
        float scaled = speed * share;
        float left = scaled * scaled - (1.0f - elastic) * share;
        if (left < 0.0f) {
            left = 0.0f;
        }
        impulse = EA::Math::fSqrt(left) - scaled;
    }
    rumble(speed * 0.0012f);
    Velocity += impulse * info.Inorm;
    Unknown160 = ~Velocity;
    reactToCollision(hit, info.Inorm, impulse);
}
#endif

INCLUDE_ASM("ai/boardercollide", addNormalDivergence__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Counts the changes of a direction: more the further the new one is from the old.
void cBoarder::addNormalDivergence(const t4Vector& direction)
{
    float dot = direction * LastImpactNormal;
    NormalDivergence += dot > 0.0f ? 1.0f - dot : 1.0f;
    LastImpactNormal = direction;
}
#endif

INCLUDE_ASM("ai/boardercollide", func_00110148__8cBoarder);
#ifdef SKIP_ASM
// 95.3%: differing rows checked against the assembly; saved registers numbered differently, the foot vector and the
// offset swap stack slots, and the last flip test is branched where ours uses xor.
// Catches a rail ahead: from the angle of the board to it picks the way on, turns the rider round if need be, or
// drops him onto it as a wipeout.
// behaviour_diff: the matrix row is read at 0x7730+0x30 in retail and at 0x7760 here, the same address.
void cBoarder::func_00110148()
{
    tIntersectInfo info;
    t4Vector direction = !Velocity;
    if (!func_0021C970(&gCourseData, Position, direction, &info)) {
        return;
    }
    if (direction * info.Inorm < 0.0f) {
        info.Inorm *= -1.0f;
    }
    t4Vector side = axisOf(BoardMatrix, 0);
    if (BoardKind == 2) {
        if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown28) {
            side = -side;
        }
    } else if (MotionState == MS_Air && IsRidingFakie) {
        side = -side;
    }
    t4Vector along = !(Up - info.Inorm * (info.Inorm * Up));
    t4Vector across = !(side - along * (along * side));
    t4Vector normal = along % across;
    float angle = EA::Math::fATan2(normal * info.Inorm, across * info.Inorm);
    int type;
    if (EA::Math::fAbs(angle) < 0.61086524f) {
        type = 1;
    } else if (2.5307274f < EA::Math::fAbs(angle)) {
        type = 2;
    } else if (0.0f < angle) {
        type = 4;
    } else {
        type = 3;
    }
    bool isNew = static_cast<unsigned int>(RailslideMode - 3) >= 2;
    float tolerance = 103.0f;
    if (isNew) {
        tolerance = 40.0f;
    }
    t4Vector offset = info.Ipos - Position;
    float aside = offset * Side;
    if (tolerance < EA::Math::fAbs(aside)) {
        return;
    }
    float height = offset * Up;
    if (height < -30.0f) {
        return;
    }
    const t4Matrix& bone = DefaultBones[4];
    t4Vector foot(bone.Rows[3].Vector.X, bone.Rows[3].Vector.Y, bone.Rows[3].Vector.Z, bone.Rows[3].Vector.W);
    float reach = Up * (foot - Position) + 30.0f;
    if (reach < height) {
        return;
    }
    gpBXAudio->RailSurface = info.Stype;
    bool fall = false;
    bool catches = false;
    SurfaceType = info.Stype;
    if (height < 60.0f && (along * Velocity < 0.0f || MotionState == MS_Ground)) {
        if (MotionState == MS_Air) {
            float first;
            float second;
            if (checkLanding(along, first, second)) {
                catches = true;
            } else {
                fall = true;
            }
        } else {
            catches = true;
        }
    }
    if (!fall) {
        if (catches) {
            int flip = 0;
            if (MotionState == MS_Air && type == 2) {
                flip = BoardKind != 2 || IsRidingFakie == reinterpret_cast<const tUnitEntry*>(Entry)->Unknown28;
            } else if (MotionState == MS_Ground && !isNew) {
                if (BoardKind == 2) {
                    flip = IsRidingFakie != reinterpret_cast<const tUnitEntry*>(Entry)->Unknown28;
                } else {
                    flip = IsRidingFakie != 0;
                }
            }
            if (flip) {
                IsRidingFakie ^= 1;
                float heading = 0.0f;
                if (IsRidingFakie) {
                    heading = 3.1415927f;
                }
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown18 = minradian(heading);
                rotateOrientation(Up, 3.1415927f);
                if (BoardKind == 2) {
                    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->changeHeadingOffset(-3.1415927f);
                } else {
                    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = IsRidingFakie != 0;
                }
            }
            RailslideMode = type;
            SurfaceType = info.Stype;
            flagEventBoostPowerUp(evLand(getScoring(), type, IsRidingFakie, 0));
            setMotionState(3);
            setControlState(0xF);
            return;
        }
        if (!(25.0f < height) || !(EA::Math::fAbs(aside) < 25.0f)) {
            return;
        }
    }
    SurfaceType = info.Stype;
    tRiderFrame hit;
    hit.Rows[0] = info.Ipos;
    hit.Rows[1] = !Velocity;
    hit.Rows[2] = hit.Rows[1];
    hit.Unknown30 = Unknown160;
    startWipeout(&hit);
    flagEventBoostPowerUp(getScoring()->evWipeout(false));
}
#endif

INCLUDE_ASM("ai/boardercollide", checkTerrainCollision__8cBoarder);
#ifdef SKIP_ASM
// 96.9%: differing rows checked against the assembly; saved registers numbered differently (retail keeps the rider
// in s0 and the test in s2) and other stack slots.
// Pushes the rider out of the ground his body is in, and bounces him off it.
// An instance id of all ones is none (retail compares the zero-extended word with 0xFFFFFFFF).
int cBoarder::checkTerrainCollision()
{
    cWorldBoarder test(&SphereTree, true);
    tIntersectInfo info;
    test.setUnknown2E0(GroundNormal);
    float depth = terrainIntersect(&gCourseData, &test, &info, 0);
    if (depth > 0.0f) {
        float along = GroundNormal * info.Inorm;
        if (along < 0.0f) {
            info.Inorm = !(info.Inorm - along * GroundNormal);
        }
        addNormalDivergence(info.Inorm);
        t4Vector offset = 1.1f * info.Inorm * depth;
        moveFromCollision(offset);
        Position += offset;
        float speed = -info.Inorm * Velocity;
        if (!(speed < 0.0f)) {
            float bounce = speed * 0.5f;
            if (bounce < 55.555553f) {
                bounce = 55.555553f;
            }
            Velocity += (speed + bounce) * info.Inorm;
            Unknown160 = ~Velocity;
            if (MotionState == MS_Ground) {
                turnFromCollision(info);
            }
            tRiderFrame hit;
            hit.Rows[0] = info.Ipos;
            hit.Rows[1] = !Velocity;
            hit.Rows[2] = info.Inorm;
            hit.Unknown30 = speed;
            reactToCollision(hit, info.Inorm, bounce);
            long instance = reinterpret_cast<const unsigned int&>(info.Inst);
            if (instance != 0xFFFFFFFFL) {
                gpBXAudio->CollisionSound(this, findCourseInstance(&gCourseData, reinterpret_cast<tInstanceId&>(info.Inst)));
            }
            gpBXAudio->WallCollision(this);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boardercollide", reactToCollision__8cBoarderRC11tRiderFrameRC8t4Vectorf);
#ifdef SKIP_ASM
// 97.8%: differing rows checked against the assembly; two float registers the other way round in the extra count of
// a blow in the air.
// A blow against a surface: counts it, and by how hard it is knocks the rider off or turns him along it.
void cBoarder::reactToCollision(const tRiderFrame& hit, const t4Vector& normal, float speed)
{
    float facing = Up * normal;
    float limit = facing * 833.33331f;
    if (MotionState == MS_Air && Unknown160 < 833.33331f) {
        float z = normal.Vector.Z;
        float rest = 2.5f - facing;
        float total = AirBounceyFactor;
        if (z < 0.2f) {
            rest *= 0.2f;
        } else {
            rest *= z;
        }
        AirBounceyFactor = total + rest;
    }
    if (MotionState != MS_Wipeout) {
        if (limit + 1944.4443f < speed) {
            startWipeout(&hit);
            flagEventBoostPowerUp(getScoring()->evWipeout(false));
        } else if (limit < speed) {
            doBump(!(normal - Up * (normal * Up)), 0);
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", updateCollideInfo__8cBoarder);
#ifdef SKIP_ASM
// Moves the spheres to the pose and the broad phase box to the spheres.
void cBoarder::updateCollideInfo()
{
    SphereTree.Update();
    SphereTree.GetBoundBox(*reinterpret_cast<tBoundBox*>(BoxCorners));
    D_002852F8.getGame()->OverlapMan->updateBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boardercollide", moveFromCollision__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Moves the spheres and the box by an offset.
void cBoarder::moveFromCollision(const t4Vector& offset)
{
    ASSERT(offset.w() == 0.0f);
    t4Vector move = offset;
    if (MotionState == 2) {
        float dot = offset * GroundNormal;
        if (dot < 0.0f) {
            move = offset + dot * GroundNormal;
        }
    }
    SphereTree.ApplyOffset(offset);
    reinterpret_cast<t4Vector*>(BoxCorners)[0] += offset;
    reinterpret_cast<t4Vector*>(BoxCorners)[1] += offset;
    D_002852F8.getGame()->OverlapMan->updateBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boardercollide", _GLOBAL_$I$checkOpponentCollisions__8cBoarder);

INCLUDE_ASM("ai/boardercollide", isSecond__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
int cBroadPhasePair::isSecond(cBroadPhaseBox* box)
{
    int index = Boxes[1] == box;
    ASSERT(Boxes[index] == box);
    return index;
}
#endif

INCLUDE_ASM("ai/boardercollide", changeHeadingOffset__14cUnknown151980f);
#ifdef SKIP_ASM
// Descriptive name of the class from the animation code.
void cUnknown151980::changeHeadingOffset(float value)
{
    reinterpret_cast<cUnknown148998*>(Unknown20)->changeHeadingOffset(value);
}
#endif

INCLUDE_ASM("ai/boardercollide", __ml__FRC8t4Vectorf);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
float kBumpSpins[5] = { 0.0f, 3.1415927f, -3.1415927f, 6.2831855f, -6.2831855f };
#endif
