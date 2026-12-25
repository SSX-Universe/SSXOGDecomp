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
extern "C" int func_00150F70(cUnknown151980* self, int kind);
static inline bool isClipType(int clip, int type) { return D_002AC2C0[clip].Unknown04 == type; }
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

// A row of a matrix copied component by component (descriptive name).
static inline t4Vector axisOf(const t4Matrix& matrix, int row)
{
    return t4Vector(matrix.Rows[row].Vector.X, matrix.Rows[row].Vector.Y, matrix.Rows[row].Vector.Z,
                    matrix.Rows[row].Vector.W);
}

class cUnknown148998 {
public:
    void func_00148760(float value);
};
#endif

INCLUDE_ASM("ai/boarderground", leaveGround__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::leaveGround()
{
    setMotionState(MS_Air);
    if (ControlState == 0xA) {
        applyJumpPop(0.0f);
        func_00111500();
    } else {
        LaunchAmount = Crouch.X;
        applyJumpPop(0.0f);
        setControlState(0xD);
    }
}
#endif

INCLUDE_ASM("ai/boarderground", applyJumpPop__8cBoarderf);
#ifdef SKIP_ASM
// 96%: retail stores the new speed before it loads the roster entry for the trick's arguments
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
    q.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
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
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x50 || MotionState == 3 || ControlState == 0xB ||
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

INCLUDE_ASM("ai/boarderground", func_00113180__8cBoarder);
#ifdef SKIP_ASM
// 72.6%: a larger frame (0x190 for 0x170), registers, and retail addresses the rotation matrices and row 0 of the
// board matrix through other registers; behaviour_diff lists only those.
// Builds the rider's matrix from his rotation and place, with the spin and flip about the model's middle, keeps the
// board's copy of it, poses the model and finds the board's four corners (descriptive reading).
void cBoarder::func_00113180()
{
    t4Matrix& body = RiderMatrix;
    Rotation.matrix(body);
    t4Vector position = Position + DampGroundNormal * RideHeight +
                        DigDir * (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48 * LeanOffset.X);
    body.Rows[3].Vector.X = position.Vector.X;
    body.Rows[3].Vector.Y = position.Vector.Y;
    body.Rows[3].Vector.Z = position.Vector.Z;
    body.Rows[3].Vector.W = position.Vector.W;
    ASSERT(body.Rows[0].Vector.X > -1e30f && body.Rows[0].Vector.X < 1e30f);
    if (SpinAngle != 0.0f || FlipAngle != 0.0f) {
        const tRiderModelPose* pose = &Model.Unknown3E30[0];
        const t3Vector* offset = reinterpret_cast<const t3Vector*>(reinterpret_cast<const char*>(pose) + 0x230);
        float height = pose->Unknown240.x * offset->Vector.Z;
        multiplyInto(body.Rows[3], body, t4Vector(0.0f, 0.0f, height, 1.0f));
        body.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), SpinAngle);
        body.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), FlipAngle);
        multiplyInto(body.Rows[3], body, t4Vector(0.0f, 0.0f, -height, 1.0f));
    }

    const tRiderModelPose* pose = &Model.Unknown3E30[0];
    const t3Vector* offset = reinterpret_cast<const t3Vector*>(reinterpret_cast<const char*>(pose) + 0x230);
    t3Vector scaledOffset = pose->Unknown240.x * *offset;
    t4Vector place(scaledOffset, 1.0f);
    t4Matrix& board = BoardMatrix;
    *reinterpret_cast<tViewMatrix*>(&BoardMatrix) = *reinterpret_cast<const tViewMatrix*>(&RiderMatrix);
    func_00114270(board, GroundAmount);
    if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown60) {
        t4Vector where = RiderMatrix * place;
        body.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -WalkTurn);
        t4Vector turned = RiderMatrix * place;
        t4Vector moved = getMatrixPosition(body) + where - turned;
        body.Rows[3].Vector.X = moved.Vector.X;
        body.Rows[3].Vector.Y = moved.Vector.Y;
        body.Rows[3].Vector.Z = moved.Vector.Z;
        body.Rows[3].Vector.W = moved.Vector.W;
    }

    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    if (player) {
        if (!(ControlState == 1 && player->Unknown08) && player->Unknown08 != 0xD1 && player->Unknown08 != 0xEB &&
            ControlState != 6) {
            if (MotionState == 2 || MotionState == 4) {
                place += DampGroundNormal * KneeOffset * reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48;
            }
            ASSERT(place.w() == 1.0f);
            multiplyInto(body.Rows[3], body, place);
            Model.func_001EF088(reinterpret_cast<int>(&board));
            if (reinterpret_cast<const tUnitEntry*>(Entry)->Unknown60) {
                if (static_cast<unsigned int>(MotionState - 2) < 2) {
                    float sine;
                    float cosine;
                    fSinCos(ForwardDistance * (-0.007853982f / reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48),
                                  &sine, &cosine);
                    t4Vector base = Position - getMatrixPosition(body);
                    base = getMatrixPosition(body) + Up * (base * Up);
                    float scale = reinterpret_cast<const tUnitEntry*>(Entry)->Unknown48;
                    float up = scale * 25.0f;
                    float ahead = scale * 15.0f;
                    float out = scale * 60.0f;
                    t4Vector first = base + Side * ahead + Forward * (out * bracket(-0.8f, cosine, 0.8f)) +
                                     Up * (up * (sine < 0.1f ? 0.1f : sine));
                    t4Vector second = base - Side * ahead - Forward * (out * bracket(-0.8f, cosine, 0.8f)) -
                                      Up * (up * (0.1f < sine ? 0.1f : sine));
                    Model.func_001EF0A8(&body, &first, &second);
                } else {
                    Model.func_001EF098(reinterpret_cast<int>(&body));
                }
                DefaultBones[4].rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), WalkTurn);
            } else {
                t4Vector first = Model.func_001EF058(1, 1, &board);
                t4Vector second = Model.func_001EF058(1, 0, &board);
                Model.func_001EF0A8(&body, &first, &second);
            }
        } else {
            ASSERT(place.w() == 1.0f);
            multiplyInto(body.Rows[3], body, place);
            Model.func_001EF098(reinterpret_cast<int>(&body));
            Model.func_001EF088(reinterpret_cast<int>(&board));
        }

        t4Vector centre = getMatrixPosition(board);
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
        const tUnitEntry* entry = reinterpret_cast<const tUnitEntry*>(Entry);
        if (entry->Unknown28) {
            float swapped = front;
            front = back;
            back = swapped;
        }
        t4Vector nose = centre + axisOf(board, 0) * (front * entry->Unknown48);
        t4Vector tail = centre - axisOf(board, 0) * (back * entry->Unknown48);
        t4Vector across = axisOf(board, 2) * (side * entry->Unknown48);
        BoardCorners.Rows[0] = nose + across;
        BoardCorners.Rows[1] = nose - across;
        BoardCorners.Rows[2] = tail + across;
        BoardCorners.Rows[3] = tail - across;
    }
}
#endif

INCLUDE_ASM("ai/boarderground", func_00114270__8cBoarderR8t4Matrixf);
#ifdef SKIP_ASM
// 66.4% (168 bytes long): retail shares the end of the two turns to the normal, ours keeps both whole, and the angles'
// sines are scheduled differently.
// Turns a matrix by the root joint of the rider's model (its angles and place), and on the ground leans it to the
// ground's normal and lifts it by the board's chatter.
// behaviour_diff: the second copy of the rotation's stores (retail has one), and retail copies the old matrix through
// a register; the same values go to the same places.
void cBoarder::func_00114270(t4Matrix& matrix, float)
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
        t4Vector row = axisOf(matrix, 0);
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

INCLUDE_ASM("ai/boarderground", func_00114F78__8cBoarderRC8t4VectorRfT2);
#ifdef SKIP_ASM
// Whether the rider lands on his feet; gives how far the board is off the snow's direction and off its way up.
bool cBoarder::func_00114F78(const t4Vector& normal, float& angle, float& turn)
{
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    if (isClipType(player->Unknown08, 0x10) || isClipType(player->Unknown08, 0xF)) {
        if (!func_00150F70(player, 1)) {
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

INCLUDE_ASM("ai/boarderground", func_00115308__8cBoarder);
#ifdef SKIP_ASM
// 88.8%: retail keeps the last call as a jal (no sibling call) and loads the player later.
void cBoarder::func_00115308()
{
    if (RailslideMode) {
        cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        player->setHeadingOffset(IsRidingFakie ? 3.1415927f : 0.0f);
        if (static_cast<unsigned int>(player->Unknown08 - 0xAA) < 2) {
            player->func_001110B8(-3.1415927f);
            rotateOrientation(Up, 3.1415927f);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderground", _GLOBAL_$I$leaveGround__8cBoarder);

INCLUDE_ASM("ai/boarderground", func_00115420__14cUnknown151980f);
#ifdef SKIP_ASM
void cUnknown151980::func_00115420(float value)
{
    reinterpret_cast<cUnknown148998*>(Unknown20)->func_00148760(value);
}
#endif

INCLUDE_ASM("ai/boarderground", func_00115428__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_00115428(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
