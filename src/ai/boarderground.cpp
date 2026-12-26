#include "common.h"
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
#include "math/quat.h"
#include "ui/overlaycolours.h"
#include "ai/riderscore.h"
#include "math/eamath.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"

// What this file reads of a rider's entry.
struct tUnitEntry {
    char Unknown00[0x16];
    unsigned char Unknown16;
    unsigned char Unknown17;
    char Unknown18[0x10];
    int Unknown28;
    char Unknown2C[0x1C];
    float Unknown48;
    char Unknown4C[0x14];
    int Unknown60;
};
t4Vector getDownHill(const t4Vector& v, const t4Vector& fallback);
static inline bool isClipType(int clip, int type) { return gRiderSequenceInfo[clip].AnimCategory == type; }
// Descriptive name: whether a rail or a wall isn't what the rider touched.
static inline bool isLandable(int surface)
{
    return surface != 6 && surface != 9 && surface != 10;
}
float fSin(float angle); // the sine
float fCos(float angle); // the cosine

// Descriptive names: a place and a velocity, or how fast the two change.
struct tFlight {
    tFlight() {}
    tFlight(const t4Vector& place, const t4Vector& velocity) : Place(place), Velocity(velocity) {}
    tFlight operator+(const tFlight& other) const { return tFlight(Place + other.Place, Velocity + other.Velocity); }
    tFlight operator*(float scale) const { return tFlight(Place * scale, Velocity * scale); }
    tFlight operator/(float divisor) const { return tFlight(Place / divisor, Velocity / divisor); }

    /* 0x00 */ t4Vector Place;
    /* 0x10 */ t4Vector Velocity;
};

// Descriptive name: the change of a rider in the air. Drag on the horizontal velocity, and a weaker gravity while
// rising (what SSX 3's cAirPredictor::simOneTick does in one step).
static inline void getChange(const tFlight& flight, tFlight& change)
{
    float gravity = -1900.83594f;
    if (flight.Velocity.Vector.Z > 0.0f) {
        gravity = -850.241394f;
    }
    t4Vector fall(0.0f, 0.0f, gravity, 0.0f);
    t4Vector drag(flight.Velocity.Vector.X * -0.200024784f, flight.Velocity.Vector.Y * -0.200024784f, 0.0f, 0.0f);
    change.Place = flight.Velocity;
    change.Velocity = fall + drag;
}

// Descriptive name: a vector copied component by component.
static inline void copyParts(t4vect& to, const t4Vector& from)
{
    to.Vector.X = from.Vector.X;
    to.Vector.Y = from.Vector.Y;
    to.Vector.Z = from.Vector.Z;
    to.Vector.W = from.Vector.W;
}
// SSX 3's t4Matrix::preRotate as this game has it: turns the matrix about its own place, the place copied component
// by component.
static inline void preRotate(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix old(matrix);
    ASSERT(axis.w() == 0.0f);
    t4Vector offset = getMatrixPosition(old);
    t4Vector origin(0.0f, 0.0f, 0.0f, 1.0f);
    copyParts(old.Rows[3], origin);
    matrix.setRotation(axis, angle);
    copyParts(matrix.Rows[3], offset);
    matrix *= old;
}
// The operator* of math/matrix.h writing straight into its destination: retail has no copy after the product.
static inline void multiplyInto(t4vect& result, const t4Matrix& m, const t4Vector& v)
{
    asm("lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, %2\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
        "sqc2 $vf12, %0"
        : "=m"(result)
        : "r"(&m), "o"(v));
}
// Descriptive name: three angles of a turn each, 0x4000 to a turn, in radians.
static inline t3Vector turnOf(const short* angles)
{
    return t3Vector(angles[0] * 0.00038349521f, angles[1] * 0.00038349521f, angles[2] * 0.00038349521f);
}
// Descriptive name: the matrix that turns by three angles, one axis after the other, and moves to a place.
static inline void setEuler(t4Matrix& matrix, const t3Vector& turn, const t3Vector& place)
{
    float sx;
    float cx;
    float sy;
    float cy;
    float sz;
    float cz;
    fSinCos(turn.Vector.X, &sx, &cx);
    fSinCos(turn.Vector.Y, &sy, &cy);
    fSinCos(turn.Vector.Z, &sz, &cz);
    matrix.Rows[0].Vector.X = cy * cz;
    matrix.Rows[1].Vector.X = sx * sy * cz + cx * sz;
    matrix.Rows[2].Vector.X = sx * sz - cx * sy * cz;
    matrix.Rows[3].Vector.X = place.Vector.X;
    matrix.Rows[0].Vector.Y = -cy * sz;
    matrix.Rows[1].Vector.Y = cx * cz - sx * sy * sz;
    matrix.Rows[2].Vector.Y = cx * sy * sz + sx * cz;
    matrix.Rows[3].Vector.Y = place.Vector.Y;
    matrix.Rows[0].Vector.Z = sy;
    matrix.Rows[1].Vector.Z = -sx * cy;
    matrix.Rows[2].Vector.Z = cx * cy;
    matrix.Rows[3].Vector.Z = place.Vector.Z;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.W = 1.0f;
}

#endif

INCLUDE_ASM("ai/boarderground", leaveGround__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::leaveGround()
{
    setMotionState(MS_Air);
    if (ControlState == 0xA) {
        applyJumpPop(0.0f);
        releaseJump();
    } else {
        LaunchAmount = Crouch.X;
        applyJumpPop(0.0f);
        setControlState(0xD);
    }
}
#endif

INCLUDE_ASM("ai/boarderground", applyJumpPop__8cBoarderf);
#ifdef SKIP_ASM
// Makes the rider jump, by how long the crouch lasted (SSX 3's cRider::applyJumpPop).
// behaviour_diff: the two extra loads are the roster entry read again after the speed is stored; same behaviour.
void cBoarder::applyJumpPop(float minimum)
{
    float strength = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown17 * 0.78700274f * 0.003921569f +
                     0.09851468f;
    float held = LaunchAmount - Crouch.X;
    float pop = held < 0.0f ? 0.0f : held;
    pop *= pop * strength;
    if (Unknown160 < 993.4801f) {
        pop *= Unknown160 * 0.88093346f + 24.678448f;
    } else {
        pop *= 899.86835f;
    }
    if (pop < minimum) {
        pop = minimum;
    }
    int isPipe = 0;
    if (MotionState == MS_Railslide) {
        Velocity += Up * pop;
    } else {
        float cosMin = fCos(0.87266463f);
        float cosMax = fCos(1.2217305f);
        float steep = (GroundNormal.Vector.Z - cosMin) * (1.0f / (cosMax - cosMin));
        if (SlipDir.Vector.Z < 0.0f || steep < 0.0f || Velocity.Vector.Z < 0.0f) {
            t4Vector normal = !(GroundNormal + SlipDir * 0.2f);
            Velocity += normal * pop;
        } else {
            t4Vector across = !t4Vector(GroundNormal.Vector.X, GroundNormal.Vector.Y, 0.0f, 0.0f);
            t4Vector slip = !(SlipDir - (SlipDir * across) * across);
            float sinMin = fSin(0.0f);
            float sinMax = fSin(0.34906584f);
            float blend = steep * (slip.Vector.Z - sinMin) * (1.0f / (sinMax - sinMin));
            blend = bracket(0.0f, blend, 0.9f);
            isPipe = 1;
            float rest = 1.0f - blend;
            t4Vector normal = !(rest * GroundNormal + blend * slip);
            Velocity = (rest * Velocity + (blend * Unknown160) * slip) * 0.5f + normal * pop;
        }
    }
    Unknown160 = ~Velocity;
    ASSERT(isPipe >= 0);
    flagEventBoostPowerUp(getScoring()->evTakeoff(IsRidingFakie != reinterpret_cast<const tUnitEntry*>(Entry)->Unknown28,
                                              RailslideMode, isPipe, 0));
}
#endif

INCLUDE_ASM("ai/boarderground", getDownHill__FRC8t4VectorT0);
#ifdef SKIP_ASM
// v turned at right angles to the up axis, or the fallback when v points along it.
t4Vector getDownHill(const t4Vector& v, const t4Vector& fallback)
{
    t4Vector axis = v % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    float length = ~axis;
    if (length > 0.0001f) {
        axis /= length;
        return v % axis;
    }
    return fallback;
}
#endif

INCLUDE_ASM("ai/boarderground", updateGround__8cBoarder);
#ifdef SKIP_ASM
// Finds the surface under the board: its type, normal and height, and the axes along it. False in the air.
bool cBoarder::updateGround()
{
    tIntersectInfo info;
    t4Vector start = Position + (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * LeanOffset.X) * DigDir;
    t4Vector above = start + -100.0f * GroundNormal;
    t4Vector below = start + 200.0f * GroundNormal;
    cWorldLine line(above, below, 0.5f, kIntPrecision_High);
    if (terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&GroundHint)) < 0.0f) {
        GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        SlipDir = !(Forward - (Forward * GroundNormal) * GroundNormal);
        DigDir = GroundNormal % SlipDir;
        DownHill = Forward;
        HitType = static_cast<tUnknown2E0>(3);
        return false;
    }
    ASSERT(static_cast<unsigned int>(info.Stype) < 0x12);
    if (SurfaceType != info.Stype) {
        SurfaceType = info.Stype;
        SurfaceChanged = 0x80000001;
    } else if (SurfaceChanged >= 0) {
        SurfaceChanged = 0;
    }
    GroundNormal = info.Inorm;
    SurfacePos = info.Ipos;
    SlipDir = !(Forward - (Forward * GroundNormal) * GroundNormal);
    DigDir = GroundNormal % SlipDir;
    SnowOffset = (start - info.Ipos) * GroundNormal;
    DownHill = getDownHill(GroundNormal, Forward);
    HitType = static_cast<tUnknown2E0>(info.HitType);
    return true;
}
#endif

INCLUDE_ASM("ai/boarderground", resetOrientation__8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: makes it no rotation; in line, as math/quat.h's identity() is with the other copy.
static inline tquat& identityRotation(tquat& q)
{
    q.set(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}

void cBoarder::resetOrientation()
{
    identityRotation(Rotation);
    rotateOrientation(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -1.5707964f);
}
#endif

INCLUDE_ASM("ai/boarderground", rotateOrientation__8cBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
// Turns the rider's rotation by an angle about a unit axis. The four checks are taken to be a test for a bad number.
void cBoarder::rotateOrientation(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    fSinCos(angle * 0.5f, &sine, &cosine);
    Rotation = multiply(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z), Rotation);
    ASSERT(Rotation.W > -1e30f && Rotation.W < 1e30f);
    ASSERT(Rotation.X > -1e30f && Rotation.X < 1e30f);
    ASSERT(Rotation.Y > -1e30f && Rotation.Y < 1e30f);
    ASSERT(Rotation.Z > -1e30f && Rotation.Z < 1e30f);
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/boarderground", updateOrientationImplicit__8cBoarder);
#ifdef SKIP_ASM
// Makes the axes and the heading from the rotation (SSX 3's cRider::updateOrientationImplicit).
void cBoarder::updateOrientationImplicit()
{
    Rotation.normalize();
    const tquat& rotation = Rotation;
    Side = rotation.xform(t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    Forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    Up = rotation.xform(t4Vector(0.0f, 0.0f, 1.0f, 0.0f));
    Heading = EA::Math::fATan2(Forward.Vector.Y, Forward.Vector.X);
}
#endif

INCLUDE_ASM("ai/boarderground", updateLeanOffset__8cBoarder);
#ifdef SKIP_ASM
// Lets the lean's value follow the turn, and leans the up vector towards the ground's normal (descriptive reading).
void cBoarder::updateLeanOffset()
{
    LeanAngle = Lean.X * 1.0173614f;
    if (Unknown6CF4->CurrentAnimID == 0x50 || MotionState == 3 || ControlState == 0xB ||
        ControlState == 2 || ControlState == 0x14 || ControlState == 0x15 || ControlState == 4 || ControlState == 5) {
        LeanOffset.RateSlide(0.0f, 66.666664f);
    } else {
        float speed = Unknown160 * 0.6944444f;
        float target = Lean.X * -60.0f;
        if (speed < 1.0f) {
            target *= speed;
        }
        LeanOffset.RateSlide(target, 66.666664f);
    }
    DampGroundNormal = !(DampGroundNormal + GroundNormal * 0.5f);
}
#endif

INCLUDE_ASM("ai/boarderground", updateSkeleton__8cBoarder);
#ifdef SKIP_ASM
// 99.9%: checked against the assembly; the two factors of the height are loaded in the other order.
// Descriptive name: moves a matrix along its own axes; the vector must be a point.
static inline void translate(t4Matrix& matrix, const t4Vector& v)
{
    ASSERT(v.w() == 1.0f);
    matrix.translate(v);
}
// Descriptive name: sets a matrix's position, one component at a time.
static inline void setOffset(t4Matrix& matrix, const t4Vector& offset)
{
    matrix.Rows[3].Vector.X = offset.Vector.X;
    matrix.Rows[3].Vector.Y = offset.Vector.Y;
    matrix.Rows[3].Vector.Z = offset.Vector.Z;
    matrix.Rows[3].Vector.W = offset.Vector.W;
}
// BoardMatrix matrix through other registers; behaviour_diff lists only those.
// Builds the rider's matrix from his rotation and place, with the spin and flip about the model's middle, keeps the
// BoardMatrix's copy of it, poses the model and finds the BoardMatrix's four corners (descriptive reading).
void cBoarder::updateSkeleton()
{
    Rotation.matrix(RiderMatrix);
    setOffset(RiderMatrix, Position + DampGroundNormal * RideHeight +
                        DigDir * (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * LeanOffset.X));
    ASSERT(RiderMatrix.Rows[0].Vector.X > -1e30f && RiderMatrix.Rows[0].Vector.X < 1e30f);
    if (SpinAngle != 0.0f || FlipAngle != 0.0f) {
        const tRiderModelPose* pose = &Model.Unknown3E30[0];
        const t3Vector* offset = reinterpret_cast<const t3Vector*>(reinterpret_cast<const char*>(pose) + 0x230);
        float height = offset->Vector.Z * pose->Unknown240.x;
        translate(RiderMatrix, t4Vector(0.0f, 0.0f, height, 1.0f));
        RiderMatrix.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), SpinAngle);
        RiderMatrix.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), FlipAngle);
        translate(RiderMatrix, t4Vector(0.0f, 0.0f, -height, 1.0f));
    }

    const tRiderModelPose* pose = &Model.Unknown3E30[0];
    const t3Vector* offset = reinterpret_cast<const t3Vector*>(reinterpret_cast<const char*>(pose) + 0x230);
    t4Vector place(pose->Unknown240.x * *offset, 1.0f);
    *reinterpret_cast<tViewMatrix*>(&BoardMatrix) = *reinterpret_cast<const tViewMatrix*>(&RiderMatrix);
    poseBoard(BoardMatrix, GroundAmount);
    if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown60) {
        t4Vector where = RiderMatrix * place;
        RiderMatrix.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -WalkTurn);
        t4Vector turned = RiderMatrix * place;
        setOffset(RiderMatrix, getMatrixPosition(RiderMatrix) + where - turned);
    }

    cRiderAnim* player = Unknown6CF4;
    if (player) {
        if (!(ControlState == 1 && player->CurrentAnimID) && player->CurrentAnimID != 0xD1 && player->CurrentAnimID != 0xEB &&
            ControlState != 6) {
            if (MotionState == 2 || MotionState == 4) {
                place += DampGroundNormal * KneeOffset * reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48;
            }
            t4Vector first;
            t4Vector second;
            translate(RiderMatrix, place);
            Model.poseBoard(&BoardMatrix);
            if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown60) {
                if (static_cast<unsigned int>(MotionState - 2) < 2) {
                    float sine;
                    float cosine;
                    fSinCos(ForwardDistance * (-0.007853982f / reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48),
                                  &sine, &cosine);
                    t4Vector base = Position - getMatrixPosition(RiderMatrix);
                    base = getMatrixPosition(RiderMatrix) + Up * (base * Up);
                    float width = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * 15.0f;
                    float reach = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * 60.0f;
                    float lift = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * 25.0f;
                    first = base + width * Side + reach * bracket(-0.8f, cosine, 0.8f) * Forward +
                                     lift * (sine < 0.1f ? 0.1f : sine) * Up;
                    second = base - width * Side - reach * bracket(-0.8f, cosine, 0.8f) * Forward -
                                      lift * (0.1f < sine ? 0.1f : sine) * Up;
                    Model.poseRider(&RiderMatrix, &first, &second);
                } else {
                    Model.poseBody(&RiderMatrix);
                }
                DefaultBones[4].rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), WalkTurn);
            } else {
                first = Model.getNormal(1, 1, &BoardMatrix);
                second = Model.getNormal(1, 0, &BoardMatrix);
                Model.poseRider(&RiderMatrix, &first, &second);
            }
        } else {
            translate(RiderMatrix, place);
            Model.poseBody(&RiderMatrix);
            Model.poseBoard(&BoardMatrix);
        }

        t4Vector centre = getMatrixPosition(BoardMatrix);
        float front;
        float back;
        float side;
        if (BoardKind == 0) {
            front = 96.09368f;
            back = 98.02858f;
            side = 16.22651f;
        } else if (BoardKind == 1) {
            front = 84.922966f;
            back = 84.07263f;
            side = 16.232784f;
        } else {
            front = 114.15547f;
            back = 124.23839f;
            side = 15.998993f;
        }
        if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown28) {
            float swapped = front;
            front = back;
            back = swapped;
        }
        t4Vector nose = centre + front * reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * copyXAxis(BoardMatrix);
        t4Vector tail = centre - back * reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * copyXAxis(BoardMatrix);
        t4Vector across = side * reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * copyZAxis(BoardMatrix);
        BoardCorners.Rows[0] = nose + across;
        BoardCorners.Rows[1] = nose - across;
        BoardCorners.Rows[2] = tail + across;
        BoardCorners.Rows[3] = tail - across;
    }
}
#endif

INCLUDE_ASM("ai/boarderground", poseBoard__8cBoarderR8t4Matrixf);
#ifdef SKIP_ASM
// 73.80% (168 bytes long): retail shares the end of the two turns to the normal, ours keeps both whole, and the angles'
// sines are scheduled differently.
// Turns a matrix by the root joint of the rider's model (its angles and place), and on the ground leans it to the
// ground's normal and lifts it by the board's chatter.
// behaviour_diff: the second copy of the rotation's stores (retail has one), and retail copies the old matrix through
// a register; the same values go to the same places.
void cBoarder::poseBoard(t4Matrix& matrix, float)
{
    const char* model = reinterpret_cast<const char*>(this);
    const short* angles = reinterpret_cast<const short*>(model + 0x4754);
    const float* offset = reinterpret_cast<const float*>(model + 0x497C);
    float scale = *reinterpret_cast<const float*>(model + 0x498C);
    t4Matrix rotation;
    t3Vector place = scale * *reinterpret_cast<const t3Vector*>(offset);
    t3Vector turn = turnOf(angles);
    setEuler(rotation, turn, place);
    matrix *= rotation;
    if (MotionState == MS_Ground) {
        t4Vector row = copyXAxis(matrix);
        t4Vector axis = DampGroundNormal % row;
        float length = ~axis;
        if (length > 1e-8f) {
            axis /= length;
            if (length > 0.99999f) {
                length = 0.99999f;
            }
            if (DampGroundNormal * row > 0.0f) {
                preRotate(matrix, axis, -EA::Math::fACos(length));
            } else {
                preRotate(matrix, axis, EA::Math::fACos(length));
            }
        }
        if (ChatterMag > 0.0f) {
            t4Vector raise = t4Vector(0.0f, 0.0f, 0.0f, 1.0f) + GroundNormal * ChatterMag;
            ASSERT(raise.w() == 1.0f);
            multiplyInto(matrix.Rows[3], matrix, raise);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderground", predictFlight__8cBoarderfR8t4VectorT2);
#ifdef SKIP_ASM
// Flies the rider for a time in one Runge-Kutta step.
void cBoarder::predictFlight(float time, t4Vector& position, t4Vector& velocity)
{
    tFlight change1;
    tFlight change2;
    tFlight change3;
    tFlight change4;
    tFlight flight(position, velocity);
    getChange(flight, change1);
    change1 = change1 * time;
    getChange(flight + change1 / 2.0f, change2);
    change2 = change2 * time;
    getChange(flight + change2 / 2.0f, change3);
    change3 = change3 * time;
    getChange(flight + change3, change4);
    change4 = change4 * time;
    flight = flight + (change1 + change4) / 6.0f + (change2 + change3) / 3.0f;
    position = flight.Place;
    velocity = flight.Velocity;
}
#endif

INCLUDE_ASM("ai/boarderground", checkLanding__8cBoarderRC8t4VectorRfT2);
#ifdef SKIP_ASM
// Whether the rider lands on his feet; gives how far the board is off the snow's direction and off its way up.
bool cBoarder::checkLanding(const t4Vector& normal, float& angle, float& turn)
{
    cRiderAnim* player = Unknown6CF4;
    if (isClipType(player->CurrentAnimID, 0x10) || isClipType(player->CurrentAnimID, 0xF)) {
        if (!player->isCurrentAnimEventSet(1)) {
            return false;
        }
    }
    if (!isLandable(SurfaceType)) {
        return false;
    }
    if (SurfaceType == 0) {
        return false;
    }
    int control = ControlState;
    setControlState(1);
    t4Vector direction = Velocity * (1.0f / Unknown160);
    direction = !(direction - (direction * Up) * Up);
    angle = EA::Math::fACos(bracket(-0.9999999f, Forward * direction, 0.9999999f));
    turn = -EA::Math::fATan2(Forward * normal, Up * normal);
    float landing = turn;
    float off = EA::Math::fAbs(angle);
    if (off > 1.5707964f) {
        landing = -landing;
        off = 3.1415927f - off;
    }
    float leeway = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown16 * -1.0374061f * 0.003921569f + 2.0408039f;
    landing *= leeway;
    if (landing <= 1.9204873f && landing >= -2.2838976f) {
        if (control != 0x10) {
            return true;
        }
        if (EA::Math::fAbs(off) <= leeway * 70.036057f * 0.017453292f) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/boarderground", endRailslide__8cBoarder);
#ifdef SKIP_ASM
// 96.5%: retail takes the address of Up from a0, not s0. The assertion (compiled out) is what keeps the last call a jal.
void cBoarder::endRailslide()
{
    if (RailslideMode) {
        Unknown6CF4->setHeadingOffset(IsRidingFakie ? 3.1415927f : 0.0f);
        if (static_cast<unsigned int>(Unknown6CF4->CurrentAnimID - 0xAA) < 2) {
            Unknown6CF4->changeHeadingOffset(-3.1415927f);
            ASSERT(Unknown6CF4);
            rotateOrientation(Up, 3.1415927f);
            ASSERT(this);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderground", _GLOBAL_$I$leaveGround__8cBoarder);

INCLUDE_ASM("ai/boarderground", changeListHeadingOffset__11cAnimPlayerf);
#ifdef SKIP_ASM
void cAnimPlayer::changeListHeadingOffset(float value)
{
    List.changeHeadingOffset(value);
}
#endif

INCLUDE_ASM("ai/boarderground", setComponents__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::setComponents(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
