// The camera director: cBxCamera, which picks between CamCamera, CamScene, CamAnimation and CamRegion (SSX
// Tricky's _Unknown/tu_001731F8 and tu_00175450). Evidence: strings, calls, the opcode pairing.
#include "common.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aimanager.h"
#include "ai/boarder.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "camera/camera.h"
#include "camera/camregion.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "replay/replay.h"
#include "main/game.h"
#include "main/gametable.h"
#include "path/pathsys.h"
#include "realmem.h"
#include "sound/bxaudio.h"
#include "string.h"
#include "ui/overlaycolours.h"

extern cBXAudio* gpBXAudio;
extern "C" float fabsf(float);
extern cPathSys gPaths;
extern cBxCamera gReplayCamera; // the replay camera
extern cBxCamera gBxCamera; // the file's own camera
extern cGameData gGameData;
extern void* gpTrackCameraFile; // the loaded camera files: the track's and the common one
extern void* gpCommonCameraFile;
extern int gReplayCameraOn; // whether the replay camera is the only one
extern int gHoldFrames;
extern int gFadeRunning;
extern float gFadeTime;
extern float gUnusedFadeValue;

// The C library's string functions under the names retail's symbols have.
extern "C" char* libc__strcpy_newlib_(char* out, const char* text);
extern "C" int libc__strcmp(const char* a, const char* b);

float angleFromCentre(float angle, float centre);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
void func_0015F278(void* camera, int value);
// The riders a scene is about: the followed one, the other player and the ones placed before and after.
extern "C" void findRidersBeside(int* first, int* second, int* before, int* after);
// Keeps the position within the distance of the aim (tu_00160D98).
extern "C" void pushOffGround(t3Vector* position, t3Vector aim, float distance);
static inline t3Vector divided(const t3Vector& v, float by)
{
    return t3Vector(v.Vector.X / by, v.Vector.Y / by, v.Vector.Z / by);
}

// An animation player as stopScene sees it: its vtable pointer is at 0x3D4.
class tCamAnimPlayerView {
public:
    char Unknown000[0x3D4];
    virtual ~tCamAnimPlayerView();
    virtual void func_0015EE30(); // descriptive: resets it
};
// The number of riders of the race, through the settings object.
static inline int& raceCount(cGameData& table)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(&table) + 0x1278);
}
#endif

INCLUDE_ASM("camera/bxcamera", func_0015AA48__10tCamTargeti);
#ifdef SKIP_ASM
// The unit vector, or the vector itself when its length is 0 (SSX Tricky's operator!).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    t3vect same;
    same.Vector.X = v.Vector.X;
    same.Vector.Y = v.Vector.Y;
    same.Vector.Z = v.Vector.Z;
    return same;
}

static inline const t4Vector& riderVelocity(const cBoarder* boarder)
{
    return *reinterpret_cast<const t4Vector*>(reinterpret_cast<const char*>(boarder) + 0xD0);
}

// 84.89%: checked against the assembly; the behaviour is the same; retail keeps one register less, reads the rider's
// fields from him again and shares the sum of the states 5 and 6.
// Follows the rider (SSX Tricky's func_00173270): his position and speed, and the direction he goes in, smoothed
// unless restart is set.
void tCamTarget::func_0015AA48(int restart)
{
    if (Boarder) {
        if ((Direction.Vector.X == 0.0f && Direction.Vector.Y == 0.0f)
            || ~static_cast<const t3vect&>(Direction) < 0.5f) {
            restart = 1;
        }
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(Boarder) + 0x350) != 18 && *reinterpret_cast<int*>(reinterpret_cast<char*>(Boarder) + 0x34C) == 5) {
            if (!restart) {
                t3vect unit = !static_cast<const t3vect&>(Direction);
                t3Vector kept(unit.Vector.X * 0.99f, unit.Vector.Y * 0.99f, unit.Vector.Z * 0.99f);
                float length = ~riderVelocity(Boarder);
                t3Vector scaled(kept.Vector.X * length, kept.Vector.Y * length, kept.Vector.Z * length);
                t4Vector added = riderVelocity(Boarder) * 0.01f;
                Direction = t3Vector(scaled.Vector.X + added.Vector.X, scaled.Vector.Y + added.Vector.Y,
                                     scaled.Vector.Z + added.Vector.Z);
            } else {
                Direction.Vector.X = riderVelocity(Boarder).Vector.X;
                Direction.Vector.Y = riderVelocity(Boarder).Vector.Y;
                Direction.Vector.Z = riderVelocity(Boarder).Vector.Z;
            }
        } else if (*reinterpret_cast<int*>(reinterpret_cast<char*>(Boarder) + 0x350) != 18 && *reinterpret_cast<int*>(reinterpret_cast<char*>(Boarder) + 0x34C) == 6) {
            if (!restart) {
                t3vect unit = !static_cast<const t3vect&>(Direction);
                t3Vector kept(unit.Vector.X * 0.95f, unit.Vector.Y * 0.95f, unit.Vector.Z * 0.95f);
                float length = ~riderVelocity(Boarder);
                t3Vector scaled(kept.Vector.X * length, kept.Vector.Y * length, kept.Vector.Z * length);
                t4Vector added = riderVelocity(Boarder) * 0.05f;
                Direction = t3Vector(scaled.Vector.X + added.Vector.X, scaled.Vector.Y + added.Vector.Y,
                                     scaled.Vector.Z + added.Vector.Z);
            } else {
                Direction.Vector.X = riderVelocity(Boarder).Vector.X;
                Direction.Vector.Y = riderVelocity(Boarder).Vector.Y;
                Direction.Vector.Z = riderVelocity(Boarder).Vector.Z;
            }
        } else {
            Speed = *reinterpret_cast<float*>(reinterpret_cast<char*>(Boarder) + 0x140);
            if (~riderVelocity(Boarder) > 10.0f) {
                if (restart) {
                    Direction.Vector.X = riderVelocity(Boarder).Vector.X;
                    Direction.Vector.Y = riderVelocity(Boarder).Vector.Y;
                    Direction.Vector.Z = riderVelocity(Boarder).Vector.Z;
                } else {
                    // Turns a tenth of the way to the velocity, in pitch and then in heading.
                    float heading = EA::Math::fATan2(Direction.Vector.X, Direction.Vector.Y);
                    float pitch = EA::Math::fATan2(
                        Direction.Vector.Z, EA::Math::fSqrt(Direction.Vector.X * Direction.Vector.X
                                                            + Direction.Vector.Y * Direction.Vector.Y));
                    t4Vector way = !riderVelocity(Boarder);
                    t3Vector unit(way.Vector.X, way.Vector.Y, way.Vector.Z);
                    float wayHeading = EA::Math::fATan2(unit.Vector.X, unit.Vector.Y);
                    float wayPitch = EA::Math::fATan2(
                        unit.Vector.Z,
                        EA::Math::fSqrt(unit.Vector.X * unit.Vector.X + unit.Vector.Y * unit.Vector.Y));
                    float newHeading = heading + angleFromCentre(wayHeading, heading) / 10.0f;
                    float newPitch = pitch + angleFromCentre(wayPitch, pitch) / 10.0f;
                    t3Matrix turn(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                    turn.rotate(t3Vector(0.0f, 0.0f, 1.0f) % Direction, newPitch - pitch);
                    Direction = turn * Direction;
                    turn = t3Matrix(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                    turn.rotate(t3Vector(0.0f, 0.0f, 1.0f), newHeading - heading);
                    Direction = turn * Direction;
                }
            } else {
                Direction = *reinterpret_cast<const t3Vector*>(reinterpret_cast<char*>(Boarder) + 0x110);
            }
        }
        const t4Matrix& place = *reinterpret_cast<const t4Matrix*>(reinterpret_cast<char*>(Boarder) + 0x75F0);
        t4Vector position(place.Rows[3].x(), place.Rows[3].y(), place.Rows[3].z(), place.Rows[3].w());
        Position = t3Vector(position.Vector.X, position.Vector.Y, position.Vector.Z);
    }
    Direction = !static_cast<const t3vect&>(Direction);
}
#endif

INCLUDE_ASM("camera/bxcamera", __9cBxCamera);
#ifdef SKIP_ASM
// 95.99%: checked against the assembly; the behaviour is the same; the order of some stores of zero differs.
cBxCamera::cBxCamera()
{
    gHoldFrames = 0;
    gFadeRunning = 0;
    gFadeTime = 0.0f;
    gUnusedFadeValue = 0.0f;
    reset();
}
#endif

INCLUDE_ASM("camera/bxcamera", setAtStart__9cBxCamera);
#ifdef SKIP_ASM
// Puts the view at the start of the course's first event path.
void cBxCamera::setAtStart()
{
    Shot.Position = t4Vector(gPaths.getMainPath()->Start, 1.0f);
}
#endif

INCLUDE_ASM("camera/bxcamera", reset__9cBxCamera);
#ifdef SKIP_ASM
// Resets the camera.
void cBxCamera::reset()
{
    setMode(4);
    WipeoutAmount = 0.0f;
    Restart = 1;
    RestartTwice = 1;
    PreviousMode = 4;
    StillFrames = 0;
    HasTargets = 0;
    IgnoresRegions = 0;
    IsScripted = 0;
    KeepsCamera = 0;
    IsWaiting = 0;
    IsOnPath = 0;
    HasScene = 0;
    HasUnusedValue = 0;
    IsBlocked = 0;
    NumCallers = 0;
    LeansFully = 0;
    Shot.Position.Vector.X = 0.0f;
    Shot.Position.Vector.Y = 0.0f;
    Shot.Position.Vector.Z = 0.0f;
    Shot.Yaw = 0.0f;
    Shot.Roll = 0.0f;
    Shot.Pitch = 0.0f;
    Shot.FieldOfView = 1.5f;
    Shot.PlaceYaw = 0.0f;
    Shot.PlacePitch = 0.0f;
    WantedShot = Shot;
    for (int i = 0; i < 16; i++) {
        Unknown4CC[i] = Shot;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", getSharedShot__FPc);
#ifdef SKIP_ASM
// 52.40%: checked against the assembly; the behaviour is the same; retail keeps the flag and the address in other
// registers.
char* getSharedShot(char* camera)
{
    while (gReplayCameraOn) {
        if (camera == reinterpret_cast<char*>(&gReplayCamera)) {
            break;
        }
        camera = reinterpret_cast<char*>(&gReplayCamera);
    }
    return camera + 0x41C;
}
#endif

INCLUDE_ASM("camera/bxcamera", getShot__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::getShot()
{
    return &Shot;
}
#endif

INCLUDE_ASM("camera/bxcamera", setCameraRider);
#ifdef SKIP_ASM
// 93.90%: checked against the assembly; the behaviour is the same; the loop's counter is stepped another way.
// Makes the rider the camera's first target and the others the targets after it.
extern "C" void setCameraRider(cBxCamera* camera, cBoarder* rider)
{
    if (camera != &gReplayCamera) {
        setCameraRider(&gReplayCamera, rider);
    }
    camera->Targets[0].Boarder = rider;
    int count = 0;
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        if (D_002852F8.getGame()->getRider(i) != camera->Targets[0].Boarder) {
            count++;
            camera->Targets[count].Boarder = D_002852F8.getGame()->getRider(i);
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", getTargetRider__9cBxCamerai);
#ifdef SKIP_ASM
// The index of a target's rider.
int cBxCamera::getTargetRider(int target)
{
    const tCamTarget& entry = Targets[target]; // looked up once, before the search: the match needs it
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        if (entry.Boarder == D_002852F8.getGame()->getRider(i)) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", getRider__9cBxCamera);
#ifdef SKIP_ASM
cBoarder* cBxCamera::getRider()
{
    return Targets[0].Boarder;
}
#endif

INCLUDE_ASM("camera/bxcamera", updateTargets__9cBxCamera);
#ifdef SKIP_ASM
// 91.39%: checked against the assembly; the behaviour is the same; retail copies a vector through the stack.
// Keeps the targets of the last frame and brings them up to date.
void cBxCamera::updateTargets()
{
    int i;
    for (i = 0; i < 14; i++) {
        LastTargets[i] = Targets[i];
    }
    HasTargets = 1;
    for (i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        Targets[i].func_0015AA48(Restart);
    }
    if (Targets[0].Boarder) {
        Targets[8].Boarder = Targets[0].Boarder;
        Targets[8].Position = *reinterpret_cast<t3Vector*>(reinterpret_cast<char*>(Targets[0].Boarder) + 0x8310);
    }
    if (StillFrames < 2) {
        for (i = 0; i < 14; i++) {
            ViewTargets[i] = Targets[i];
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", angleFromCentre__Fff);
#ifdef SKIP_ASM
// The angle from centre to angle, between -pi and pi.
float angleFromCentre(float angle, float centre)
{
    float turn = angle - centre;
    while (turn > 3.1415927f) {
        turn -= 6.2831855f;
    }
    while (turn < -3.1415927f) {
        turn += 6.2831855f;
    }
    return turn;
}
#endif

INCLUDE_ASM("camera/bxcamera", moveView__9cBxCamera);
#ifdef SKIP_ASM
// 94.86%: checked against the assembly; the behaviour is the same; registers differ, retail keeps a member in a
// register where ours loads it again.
// Moves the view (Unknown42C) towards where the camera wants it (Unknown484), or puts it there, and keeps the views
// of the last 16 frames.
void cBxCamera::moveView()
{
    t3Vector target = WantedShot.Position;
    Shot.Unknown34 = CAMSHOTVALUE_0;
    if (!Restart && !WantedShot.Restart) {
        if (WantedShot.HasPositionSmoothing && WantedShot.PositionSmoothing > 0) {
            int count = WantedShot.PositionSmoothing;
            for (int i = 0; i < count; i++) {
                target += Unknown4CC[i].Position;
            }
            target *= 1.0f / (count + 1);
        }
        float frames = WantedShot.TurnFrames;
        if (frames < 50.0f && WipeoutAmount > 0.0f) {
            frames = WipeoutAmount * 20.0f + 10.0f;
        }
        float divisor = 1.0f;
        if (WantedShot.Unknown40 && WantedShot.Unknown44 != 0.0f) {
            divisor = WantedShot.Unknown44;
        }
        Shot.Position += divided(target - Shot.Position, divisor);
        if (WantedShot.HasTargetDirection) {
            if (WipeoutAmount > 0.0f) {
                pushOffGround(&Shot.Position, WantedShot.TargetDirection, 50.0f);
            }
            if (angleFromCentre(WantedShot.Yaw, WantedShot.PlaceYaw) < 0.0f) {
                WantedShot.Yaw = angleFromCentre(WantedShot.Yaw + 3.1415927f, 0.0f);
                WantedShot.Pitch = angleFromCentre(3.1415927f, WantedShot.Pitch);
            }
        }
        Shot.Yaw += angleFromCentre(WantedShot.Yaw, Shot.Yaw) / frames;
        Shot.Pitch += angleFromCentre(WantedShot.Pitch, Shot.Pitch) / frames;
        Shot.Roll += angleFromCentre(WantedShot.Roll, Shot.Roll) / 25.0f;
        Shot.FieldOfView += (WantedShot.FieldOfView - Shot.FieldOfView) / frames;
    } else {
        WantedShot.Restart = CAMSHOTVALUE_0;
        if (WantedShot.HasTargetDirection) {
            if (angleFromCentre(WantedShot.Yaw, WantedShot.PlaceYaw) < 0.0f) {
                WantedShot.Yaw = angleFromCentre(WantedShot.Yaw + 3.1415927f, 0.0f);
                WantedShot.Pitch = angleFromCentre(3.1415927f, WantedShot.Pitch);
            }
        }
        Shot = WantedShot;
        if (WantedShot.HasTargetDirection && WipeoutAmount > 0.0f) {
            pushOffGround(&Shot.Position, WantedShot.TargetDirection, 50.0f);
        }
        for (int i = 0; i < 16; i++) {
            Unknown4CC[i] = WantedShot;
        }
        SinceLanding = 500.0f;
    }
    if (!RestartTwice) {
        Restart = 0;
    }
    RestartTwice = 0;
    for (int i = 14; i >= 0; i--) {
        Unknown4CC[i + 1] = Unknown4CC[i];
    }
    Unknown4CC[0] = WantedShot;
}
#endif

INCLUDE_ASM("camera/bxcamera", func_0015C650__9cBxCameraPCc);
#ifdef SKIP_ASM
// 81.15%: checked against the assembly; the behaviour is the same; the order of a shot's copy and of the blend
// differs.
// Works out where a camera wants the view and moves the view.
void cBxCamera::func_0015C650(const char* name)
{
    CamCamera camera(name, &gpTrackCameraFile, &gpCommonCameraFile);
    if (!Restart) {
        tCamShot before = WantedShot;
        IsBlocked = camera.getPosition()->func_00160D98(&WantedShot, ViewTargets, Restart);
        WantedShot.Position = before.Position + (WantedShot.Position - before.Position) * (1.0f - WipeoutAmount);
    } else {
        camera.getPosition()->func_00160D98(&WantedShot, ViewTargets, Restart);
    }
    switch (Mode) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        camera.getLook()->func_00163F68(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 1);
        break;
    default:
        camera.getLook()->func_00163F68(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
        break;
    }
    moveView();
}
#endif

INCLUDE_ASM("camera/bxcamera", updateFade__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateFade()
{
    if (gFadeRunning) {
        Shot.LastPicture = hermite(0.7f, 0.0f, 1.6f, 0.0f, gFadeTime / 0.6f);
        if (Shot.LastPicture > 0.99f) {
            Shot.LastPicture = 0.99f;
        }
        gFadeTime += 1.0f / 60.0f;
        if (gFadeTime >= 0.6f) {
            gFadeRunning = 0;
        }
    } else {
        Shot.LastPicture = 0.0f;
    }
    if (gHoldFrames > 0) {
        gHoldFrames--;
        Shot.LastPicture = 1.0f;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startFade__Fv);
#ifdef SKIP_ASM
void startFade()
{
    gFadeTime = 0.0f;
    gFadeRunning = 1;
}
#endif

INCLUDE_ASM("camera/bxcamera", holdPicture);
#ifdef SKIP_ASM
extern "C" void holdPicture()
{
    gHoldFrames = 10;
}
#endif

INCLUDE_ASM("camera/bxcamera", finishShot__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::finishShot(CamCamera& camera)
{
    Shot.NearPlane = camera.Data->NearPlane;
    updateFade();
}
#endif

INCLUDE_ASM("camera/bxcamera", useCameraIfFree__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::useCameraIfFree(const char* name)
{
    if (!IsScripted && !IsOnPath) {
        useCamera(name);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", useCamera__9cBxCameraPCc);
#ifdef SKIP_ASM
// Cuts to the camera of the name.
void cBxCamera::useCamera(const char* name)
{
    libc__strcpy_newlib_(Name, name);
    CamCamera camera(name, &gpTrackCameraFile, &gpCommonCameraFile);
    if (camera.Data->StandsStill) {
        StillFrames++;
        if (StillFrames >= 3) {
            StillFrames = 2;
        }
    } else {
        StillFrames = 0;
    }
    func_0015C650(name);
    finishShot(camera);
}
#endif

INCLUDE_ASM("camera/bxcamera", blendCameras__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
// 85.10%: checked against the assembly; the behaviour is the same; the order of the shots' copies and registers
// differ.
// Moves the view from one camera to another; amount goes from 0 to 1. 
void cBxCamera::blendCameras(const char* from, const char* to, float amount)
{
    static tCamShot first = WantedShot;
    static tCamShot second = WantedShot;
    int restart = 0;
    if (amount < 0.0001f) {
        first = WantedShot;
        second = WantedShot;
        restart = 1;
    }
    CamCamera firstCamera(from, &gpTrackCameraFile, &gpCommonCameraFile);
    firstCamera.getPosition()->func_00160D98(&first, ViewTargets, Restart);
    firstCamera.getLook()->func_00163F68(&first, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
    CamCamera secondCamera(to, &gpTrackCameraFile, &gpCommonCameraFile);
    secondCamera.getPosition()->func_00160D98(&second, ViewTargets, restart);
    secondCamera.getLook()->func_00163F68(&second, ViewTargets, restart, &SinceLanding, LeansFully, 0);
    if (0.99999f < amount) {
        WantedShot = second;
    }
    WantedShot.Position = (second.Position - first.Position) * amount + first.Position;
    WantedShot.Yaw = first.Yaw + angleFromCentre(second.Yaw, first.Yaw) * amount;
    WantedShot.Pitch = first.Pitch + angleFromCentre(second.Pitch, first.Pitch) * amount;
    WantedShot.Roll = first.Roll + angleFromCentre(second.Roll, first.Roll) * amount;
    WantedShot.FieldOfView = first.FieldOfView + (second.FieldOfView - first.FieldOfView) * amount;
    WantedShot.HasTargetDirection = CAMSHOTVALUE_0;
    moveView();
    finishShot(firstCamera);
}
#endif

INCLUDE_ASM("camera/bxcamera", blendValues__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
void cBxCamera::blendValues(const char* from, const char* to, int arg, float amount)
{
    CamCamera first(from, &gpTrackCameraFile, &gpCommonCameraFile);
    CamCamera second(to, &gpTrackCameraFile, &gpCommonCameraFile);
    CamCamera blend("replay cam", &gpTrackCameraFile, &gpCommonCameraFile);
    tCamData* firstData = first.getPosition();
    tCamData* secondData = second.getPosition();
    tCamData* data = blend.getPosition();
    tCamLook* look = blend.getLook();

    *data->Values = *firstData->Values;
    *look->Values = *first.getLook()->Values;

    float turn = angleFromCentre(secondData->Values->Yaw, firstData->Values->Yaw);
    if (arg) {
        if (turn < 0.0f) {
            turn += 6.2831855f;
        } else {
            turn += -6.2831855f;
        }
    }
    turn = firstData->Values->Yaw + turn * amount;
    data->Values->Yaw = turn;
    float angle = firstData->Values->Pitch;
    data->Values->Pitch = angle + angleFromCentre(secondData->Values->Pitch, angle) * amount;
    data->Values->Distance =
        firstData->Values->Distance +
        (secondData->Values->Distance - firstData->Values->Distance) * amount;

    tCamShot shot;
    data->func_00160D98(&WantedShot, ViewTargets, Restart);
    look->func_00163F68(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
    shot = WantedShot;
    second.getLook()->func_00163F68(&shot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
    WantedShot.Yaw += angleFromCentre(shot.Yaw, WantedShot.Yaw) * amount;
    WantedShot.Pitch += angleFromCentre(shot.Pitch, WantedShot.Pitch) * amount;
    WantedShot.Roll += angleFromCentre(shot.Roll, WantedShot.Roll) * amount;
    WantedShot.FieldOfView += (shot.FieldOfView - WantedShot.FieldOfView) * amount;
    moveView();
    finishShot(first);
}
#endif

INCLUDE_ASM("camera/bxcamera", blendTimed__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
// 97.27%: checked against the assembly; the behaviour is the same; the place of one register move differs.
// Plays a blend from one camera to another between two times of the script.
void cBxCamera::blendTimed(const char* from, const char* to, float start, float time, float end, int type,
                              int flag, int arg)
{
    if (time < start) {
        time = start;
    } else if (end < time) {
        time = end;
    }
    float amount = (time - start) / (end - start);
    switch (type) {
    case 0:
        break;
    case 1:
        amount = hermite(0.0f, 1.0f, 0.0f, 1.0f, amount);
        break;
    case 2:
        amount = hermite(0.0f, 1.0f, 0.0f, 0.0f, amount);
        break;
    case 3:
        amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
        break;
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    if (flag) {
        blendValues(from, to, arg, amount);
    } else {
        blendCameras(from, to, amount);
    }
    if (end <= time) {
        libc__strcpy_newlib_(Name, to);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startPath__9cBxCameraPCcfi);
#ifdef SKIP_ASM
// 77.93%: checked against the assembly; the behaviour is the same; retail saves one register more; the order of the
// copies differs.
// Follows the camera path of the name.
void cBxCamera::startPath(const char* name, float value, int arg)
{
    IsOnPath = 1;
    CamPath path(name, &gpTrackCameraFile, &gpCommonCameraFile);
    Path = path;
    Path.start(Targets);
    Path.EaseMode = arg;
    Path.Speed = value;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopPath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopPath()
{
    if (IsOnPath == 1) {
        restartView(this);
    }
    IsOnPath = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updatePath__9cBxCamera);
#ifdef SKIP_ASM
// A frame of the camera path.
void cBxCamera::updatePath()
{
    if (IsOnPath == 1) {
        Restart = 1;
        int ended = 0;
        WantedShot = Path.update(Targets, &ended);
        moveView();
        updateFade();
        if (ended) {
            stopPath();
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startScript__9cBxCameraPCc);
#ifdef SKIP_ASM
// Starts the camera script of the name.
void cBxCamera::startScript(const char* name)
{
    stopPath();
    stopScene();
    StillFrames = 0;
    WipeoutAmount = 0.0f;
    KeepsCamera = 0;
    HasUnusedValue = 0;
    IsScripted = 1;
    setScript(name);
    NumCallers = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", isScriptPlaying);
#ifdef SKIP_ASM
extern "C" int isScriptPlaying(cBxCamera* camera)
{
    if (camera->IsScripted == 1 && camera->IsWaiting == 1 && camera->IsHolding == 1) {
        return 0;
    }
    return camera->IsScripted;
}
#endif

INCLUDE_ASM("camera/bxcamera", setScript__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::setScript(const char* name)
{
    Script.Time = 0.0f;
    libc__strcpy_newlib_(Script.Name, name);
    Script.Index = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScript);
#ifdef SKIP_ASM
// Ends the camera script.
extern "C" void stopScript(cBxCamera* camera)
{
    if (camera->IsScripted == 1) {
        if (libc__strcmp(camera->Name, "chase near") || camera->Mode != 4) {
            restartView(camera);
        }
    }
    camera->stopScene();
    camera->stopPath();
    camera->IgnoresRegions = 0;
    camera->IsScripted = 0;
    camera->KeepsCamera = 0;
    camera->IsWaiting = 0;
    camera->HasUnusedValue = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScript__9cBxCamera);
#ifdef SKIP_ASM
// One step of a camera script (descriptive names).
struct tCamDirectorCue {
    char Name[16]; // of a camera, a script or a scene
    int Type;
    int EaseMode;
    float Speed;
    float Chance;
    float Start; // in seconds from the script's start
    float End;
};
struct tCamDirectorData {
    tCamDirectorCue Cues[20];
    int Count;
};
// SSX Tricky's CamDirector (camera/camdirector).
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name, void** file, void** fallback);
    tCamDirectorData* Data;
};

// 94.70%: checked against the assembly; the behaviour is the same; registers and the order of some stores differ (the
// script stack's entry is addressed from the other count).
// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one
// that called it.
void cBxCamera::updateScript()
{
    float time = Script.Time;
    int& index = Script.Index;
    IsWaiting = 0;
    if (IsScripted != 1 || IsOnPath) {
        return;
    }
    Script.Time = time + 1.0f / 60.0f;
    CamDirector director(Script.Name, &gpTrackCameraFile, &gpCommonCameraFile);
    bool moved = false;
    while (director.Data->Cues[index].Start < Script.Time) {
        switch (director.Data->Cues[index].Type) {
        case 0:
            if (moved || (index == 0 && time == 0.0f)) {
                if (libc__strcmp(Name, director.Data->Cues[index].Name)) {
                    restartView(this);
                }
            }
            useCamera(director.Data->Cues[index].Name);
            break;
        case 1:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Script.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 0, 0);
            break;
        case 2:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Script.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 0);
            break;
        case 3:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Script.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 1);
            break;
        case 4:
            if (moved || (index == 0 && time == 0.0f)) {
                startPath(director.Data->Cues[index].Name, director.Data->Cues[index].Speed,
                              director.Data->Cues[index].EaseMode);
                return;
            }
            break;
        case 5:
            setMode(4);
            break;
        case 6:
            setMode(5);
            break;
        case 10:
            if (BXrand() % 100 < fabsf(director.Data->Cues[index].Chance)) {
                setScript(director.Data->Cues[index].Name);
                updateScript();
                return;
            }
            break;
        case 11:
            if (NumCallers < 16) {
                Callers[NumCallers++] = Script;
                setScript(director.Data->Cues[index].Name);
                updateScript();
                return;
            }
            stopScript(this);
            return;
        case 7:
            IsHolding = 1;
            IsWaiting = 1;
            useCamera(Name);
            return;
        case 8:
            KeepsCamera = 1;
            break;
        case 9:
            KeepsCamera = 0;
            break;
        case 13:
            restartView(this);
            break;
        case 14:
            startScene(&director.Data->Cues[index]);
            break;
        case 15:
            stopScene();
            break;
        case 12:
            if (!KeepsCamera) {
                useCamera(Name);
            }
            break;
        case 24:
            LeansFully = 1;
            break;
        case 25:
            LeansFully = 0;
            break;
        case 32:
            IsScripted = 0;
            stopScript(this);
            return;
        case 30:
            IgnoresRegions = 1;
            break;
        case 31:
            if (!Resources[0].func_001603D8()) {
                IsHolding = 0;
                IsWaiting = 1;
                useCamera(Name);
                return;
            }
            break;
        case 27:
            if (Targets[0].Boarder
                && !*reinterpret_cast<int*>(reinterpret_cast<char*>(Targets[0].Boarder) + 0xA0)) {
                stopScript(this);
                return;
            }
            break;
        case 17:
            gpBXAudio->EndPreraceAmbience();
            break;
        case 18:
            gpBXAudio->StartPreraceAmbience();
            break;
        case 22:
            HasUnusedValue = 1;
            UnusedValue = director.Data->Cues[index].Chance;
            break;
        case 23:
            gFadeRunning = 1;
            gUnusedFadeValue = 0.5f;
            gFadeTime = 0.0f;
            break;
        case 16:
        case 19:
        case 20:
        case 21:
        case 26:
        case 28:
        case 29:
            break;
        }
        if (!(director.Data->Cues[index].End < Script.Time)) {
            break;
        }
        if (index < director.Data->Count - 1) {
            moved = true;
            index++;
        } else {
            for (;;) {
                if (NumCallers == 0) {
                    stopScript(this);
                    return;
                }
                Script = Callers[--NumCallers];
                CamDirector caller(Script.Name, &gpTrackCameraFile, &gpCommonCameraFile);
                if (index++ < caller.Data->Count - 1) {
                    updateScript();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", findRidersBeside);
#ifdef SKIP_ASM
// Where a rider is: the last row of the matrix at 0x75F0 of it.
static inline t4Vector riderPlace(cBoarder* rider)
{
    const t4Matrix& m = *reinterpret_cast<const t4Matrix*>(reinterpret_cast<const char*>(rider) + 0x75F0);
    return t4Vector(m.Rows[3].x(), m.Rows[3].y(), m.Rows[3].z(), m.Rows[3].w());
}

// 85.48%: checked against the assembly; the behaviour is the same; the stack layout and registers differ.
// Finds the riders of the two players and, seen from the first one, the nearest rider on either side of him.
extern "C" void findRidersBeside(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x8C); i++) {
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->getRider(i)) + 0x24) == 0) {
            *first = i;
        }
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->getRider(i)) + 0x24) == 1) {
            *second = i;
        }
    }
    if (*first != -1) {
        float nearestLeft = 1000.0f;
        float nearestRight = 1000.0f;
        int left = -1;
        int right = -1;
        char* rider = reinterpret_cast<char*>(D_002852F8.getGame()->getRider(*first));
        t3Vector forward = *reinterpret_cast<t3Vector*>(rider + 0x110);
        t3Vector up(0.0f, 0.0f, 1.0f);
        t3Vector side = forward % up;
        float length = EA::Math::fSqrt(static_cast<const t3vect&>(side) * static_cast<const t3vect&>(side));
        if (length != 0.0f) {
            side = static_cast<const t3vect&>(side) / length;
        }
        for (int j = 0; j < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x8C);
             j++) {
            if (j == *second || j == *first) {
                continue;
            }
            t4Vector position = riderPlace(D_002852F8.getGame()->getRider(j));
            t4Vector centre = riderPlace(D_002852F8.getGame()->getRider(*first));
            t4Vector offset = position - centre;
            t3Vector delta(offset.Vector.X, offset.Vector.Y, offset.Vector.Z);
            float across = delta.Vector.X * side.Vector.X + delta.Vector.Y * side.Vector.Y
                           + delta.Vector.Z * side.Vector.Z;
            if (across > 0.0f && across < nearestRight) {
                nearestRight = across;
                right = j;
            } else if (across < 0.0f && fabsf(across) < nearestLeft) {
                nearestLeft = fabsf(across);
                left = j;
            }
        }
        if (left != -1) {
            *before = left;
        }
        if (right != -1) {
            *after = right;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startScene__9cBxCameraP15tCamDirectorCue);
#ifdef SKIP_ASM
// One of a scene's actors (descriptive names). camera.h's tCamSceneActor is SSX Tricky's, 4 bytes longer.
struct tCamActor {
    char Name[16]; // of its animation
    int Unknown10; // whether the entry is used
    int Who;       // which rider it is
    bool Unknown18; // whether the rider is put there first
    t3vect Position;
    float Angle;
};

static inline tCamActor& actorAt(CamScene& scene, int index)
{
    return reinterpret_cast<tCamActor*>(scene.Data)[index];
}

// 76.46%: checked against the assembly; the behaviour is the same; registers, the frame's layout and the loops'
// addressing differ.
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::startScene(tCamDirectorCue* cue)
{
    stopScene();
    HasScene = 1;
    Scene = CamScene(reinterpret_cast<const char*>(cue), &gpTrackCameraFile, &gpCommonCameraFile);
    CamScene& scene = Scene;

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    findRidersBeside(&first, &second, &before, &after);

    int others[8];
    int used[8];
    for (int i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (int j = 0; j < 8; j++) {
        if (actorAt(scene, j).Unknown10) {
            int who = actorAt(scene, j).Who;
            if (who == 0) {
                used[first] = 1;
            } else if (who == 10 && second != -1) {
                used[second] = 1;
            } else if (who == 11 && before != -1) {
                used[before] = 1;
            } else if (who == 12 && after != -1) {
                used[after] = 1;
            }
        }
    }
    int count = 0;
    cAI* ai = D_002852F8.getGame()->AI;
    for (int k = 0; k < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x8C); k++) {
        if (!used[k]) {
            others[count++] = k;
        }
    }

    int next = 0;
    for (int n = 0; n < 8; n++) {
        if (actorAt(scene, n).Unknown10) {
            int rider = -1;
            int found;
            switch (actorAt(scene, n).Who) {
            case 0:
                found = first;
                if (found != -1) {
                    rider = found;
                }
                break;
            case 10:
                found = second;
                if (found != -1) {
                    rider = found;
                }
                break;
            case 11:
                found = before;
                if (found != -1) {
                    rider = found;
                }
                break;
            case 12:
                found = after;
                if (found != -1) {
                    rider = found;
                }
                break;
            case 13:
                if (others[next] != -1) {
                    rider = others[next++];
                }
                break;
            }
            if (rider != -1) {
                cBoarder* boarder = D_002852F8.getGame()->getRider(rider);
                const char* suffix = 0;
                switch (*reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(boarder) + 0x394)
                                                + 0x40)) {
                case 3:
                case 11:
                    suffix = "mac";
                    break;
                case 4:
                case 12:
                    suffix = "moby";
                    break;
                case 1:
                case 9:
                    suffix = "kaori";
                    break;
                case 7:
                case 15:
                    suffix = "elise";
                    break;
                case 0:
                case 8:
                    suffix = "hiro";
                    break;
                case 6:
                case 14:
                    suffix = "jp";
                    break;
                case 2:
                case 10:
                    suffix = "jurgen";
                    break;
                case 5:
                case 13:
                    suffix = "zoe";
                    break;
                }
                if (suffix) {
                    Resources[n] = CamAnimation(actorAt(scene, n).Name, suffix, &gpTrackCameraFile, &gpCommonCameraFile);
                } else {
                    Resources[n] = CamAnimation(actorAt(scene, n).Name, &gpTrackCameraFile, &gpCommonCameraFile);
                }
                t4Vector position = t4Vector(
                    t3Vector(actorAt(scene, n).Position.Vector.X, actorAt(scene, n).Position.Vector.Y, actorAt(scene, n).Position.Vector.Z), 1.0f);
                float angle = actorAt(scene, n).Angle;
                if (actorAt(scene, n).Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    D_002852F8.getGame()->getRider(rider)->putAt(position, still, 1, angle, 0.0f);
                }
                Resources[n].func_00160260(rider, actorAt(scene, n).Unknown18, t4Vector(position), angle);
            } else {
                Resources[n].IsPlaying = 0;
            }
        } else {
            Resources[n].IsPlaying = 0;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScene__9cBxCamera);
#ifdef SKIP_ASM
// 92.54%: checked against the assembly; the behaviour is the same; registers differ.
// Ends a camera scene: takes its animations off the riders.
void cBxCamera::stopScene()
{
    if (HasScene) {
        for (int i = 0; i < 8; i++) {
            if (Resources[i].IsPlaying) {
                for (int j = 0; j < raceCount(gGameData); j++) {
                    cBoarder* rider = D_002852F8.getGame()->getRider(j);
                    if (rider->Unknown6CF4) {
                        static_cast<tCamAnimPlayerView*>(rider->Unknown6CF4)->func_0015EE30();
                    }
                    if (rider->Unknown6CF8) {
                        static_cast<tCamAnimPlayerView*>(rider->Unknown6CF8)->func_0015EE30();
                    }
                }
                Resources[i].IsPlaying = 0;
            }
        }
        HasScene = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScene__9cBxCamera);
#ifdef SKIP_ASM
// 73.27%: checked against the assembly; the behaviour is the same; the animation's address is formed another way.
void cBxCamera::updateScene()
{
    if (HasScene) {
        for (int i = 0; i < 8; i++) {
            if (Resources[i].IsPlaying) {
                Resources[i].update();
            }
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__9cBxCamera);
#ifdef SKIP_ASM
// What a region record of a camera file holds (descriptive names; this unit's view of it).
struct tCamRegionRecord {
    char Unknown000[0x11C];
    char OnFirst[0xF];  // 0x11C: the camera script started by each of the three kinds of region
    char OnSecond[0xF]; // 0x12B
    char OnThird[0xF];  // 0x13A
    char Unknown149[0x7];
    int Target; // 0x150
    int Second; // 0x154
    int First;  // 0x158
    int Third;  // 0x15C
    int Unknown160;
    int Unknown164;
    int Unknown168;
    int Unknown16C;
};
// A camera for a mode of the camera.
struct tCamModeName {
    int Mode;
    const char* Name;
};
extern tCamModeName kCameraModeNames[]; // ends with mode 13
extern char* gpBxCamera;
void* getFirstRecord(void** file, int kind);               // the file's first record of the kind
void* getNextRecord(void** file, void* record, int kind); // the one after it
struct cUnknown162448 {
    void func_00162448(float x, float y, float z);
};

// 89.37%: checked against the assembly; the behaviour is the same; retail tests the states 5 and 6 one by one and
// keeps the three calls that start a script apart.
// A frame of the camera: starts the scripts of the regions the riders are in, moves the view and, when nothing else
// runs, picks the camera of the rider's mode.
void cBxCamera::update()
{
    int i = 0;
    updateTargets();
    if (HasTargets == 1 && !IgnoresRegions) {
        int single = gReplayCameraOn;
        do {
            i++;
            void** file = i != 1 ? &gpCommonCameraFile : &gpTrackCameraFile;
            void* record = getFirstRecord(file, 4);
            while (record) {
                CamRegion region(reinterpret_cast<tCamRegionData*>(record));
                tCamRegionRecord* data = reinterpret_cast<tCamRegionRecord*>(region.Data);
                if ((!single && data->Unknown160 == 1) || (single == 1 && Mode == 7 && data->Unknown164 == single)) {
                    int skip = 0;
                    cBoarder* boarder = Targets[data->Target].Boarder;
                    if (boarder) {
                        char* rider = reinterpret_cast<char*>(boarder);
                        if (data->Unknown168 == 1 && *reinterpret_cast<int*>(rider + 0x348) < 0) {
                            skip = 1;
                        }
                        if (data->Unknown16C && !*reinterpret_cast<int*>(rider + 0xA0)) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (data->First && region.check(Targets, LastTargets, 0)) {
                            startScript(data->OnFirst);
                            break;
                        }
                        if (data->Second && region.check(Targets, LastTargets, 1)) {
                            startScript(data->OnSecond);
                            break;
                        }
                        if (data->Third && !isScriptPlaying(this) && region.check(Targets, LastTargets, 2)) {
                            if (!IsScripted || libc__strcmp(data->OnThird, Script.Name)) {
                                startScript(data->OnThird);
                            }
                            break;
                        }
                    }
                }
                record = getNextRecord(file, record, 4);
            }
        } while (i < 2);
    }

    SinceLanding += 1.0f / 60.0f;
    cReplay* replay = D_002852F8.getGame()->Replay;
    int running = IsScripted;
    if (!replay || (replay->State != 3 && !replay->isEndOfPlayback()) || Restart) {
        updateScript();
        updatePath();
        updateScene();
    } else {
        updateFade();
    }
    if (running) {
        return;
    }

    int mode = Mode;
    char* rider = reinterpret_cast<char*>(Targets[0].Boarder);
    if (mode != 1 && !gReplayCameraOn && rider && *reinterpret_cast<int*>(rider + 0x350) != 18) {
        if (!IsBlocked && (*reinterpret_cast<int*>(rider + 0x34C) == MS_Wipeout || *reinterpret_cast<int*>(rider + 0x34C) == MS_WipeoutRecover)) {
            WipeoutAmount += 0.029166667f;
            if (WipeoutAmount > 0.98f) {
                WipeoutAmount = 0.98f;
            }
        } else if (WipeoutAmount > 0.0f) {
            WipeoutAmount -= 0.003f;
            if (WipeoutAmount < 0.0f) {
                WipeoutAmount = 0.0f;
            }
        }
    }
    if (*reinterpret_cast<int*>(rider + 0x34C) != MS_Wipeout && *reinterpret_cast<int*>(rider + 0x34C) != MS_WipeoutRecover) {
        IsBlocked = 0;
    }

    const char* name = "replay cam";
    if (!gReplayCameraOn) {
        for (int j = 0; kCameraModeNames[j].Mode != 13; j++) {
            if (kCameraModeNames[j].Mode == mode) {
                name = kCameraModeNames[j].Name;
            }
        }
    }
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        useCameraIfFree(name);
        break;
    case 10: {
        {
            const float* shot = reinterpret_cast<const float*>(getSharedShot(gpBxCamera));
            CamCamera camera("manual target", &gpTrackCameraFile, &gpCommonCameraFile);
            tCamData* data = camera.getPosition();
            tCamLook* look = camera.getLook();
            reinterpret_cast<cUnknown162448*>(data)->func_00162448(shot[0], shot[1], shot[2]);
            look->setAngles(0.0f, 0.0f, 0.0f, shot[6]);
        }
        useCameraIfFree("manual target");
        break;
    }
    case 8:
        useCameraIfFree("replay cam");
        break;
    case 7:
    case 9:
    default:
        useCameraIfFree("chase far");
        break;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", changeMode__9cBxCamera);
#ifdef SKIP_ASM
// Changes to the next camera mode.
void cBxCamera::changeMode()
{
    if (!IsScripted && Mode != 1) {
        if (++Mode >= 7) {
            Mode = 2;
        }
        if (Mode == 3) {
            Mode = 4;
        }
        Restart = 1;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setMode(int mode)
{
    if (mode != Mode) {
        Restart = 1;
        RestartTwice = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("camera/bxcamera", setEyesView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setEyesView(int back)
{
    if (!IsScripted && !gReplayCameraOn) {
        if (back == 1 && Mode != back) {
            PreviousMode = Mode;
            WipeoutAmount = 0.0f;
            setMode(1);
        } else if (!back && Mode == 1) {
            setMode(PreviousMode);
        }
    }
}
#endif

// The file's own camera's destructor call and the file's static initialiser: compiler-made from the objects at the
// end of the file.
INCLUDE_ASM("camera/bxcamera", _GLOBAL_$D$func_0015AA48__10tCamTargeti);

INCLUDE_ASM("camera/bxcamera", _GLOBAL_$I$func_0015AA48__10tCamTargeti);

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("camera/bxcamera", func_0015F240);
// compiled as: _$_9CamRegion

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("camera/bxcamera", func_0015F248);
// compiled as: _$_11CamDirector

INCLUDE_ASM("camera/bxcamera", isWaiting__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::isWaiting()
{
    return IsWaiting;
}
#endif

INCLUDE_ASM("camera/bxcamera", restartView);
#ifdef SKIP_ASM
extern "C" void restartView(cBxCamera* camera)
{
    camera->Restart = 1;
    camera->RestartTwice = 1;
    gpBXAudio->BANKMONITOR_CameraChange();
}
#endif

INCLUDE_ASM("camera/bxcamera", getMode__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::getMode()
{
    return Mode;
}
#endif

INCLUDE_ASM("camera/bxcamera", _$_9cBxCamera);
#ifdef SKIP_ASM
// 99.90%: checked against the assembly; the behaviour is the same; one call goes to a placeholder name in retail
// (CamPath's destructor).
cBxCamera::~cBxCamera()
{
}
#endif

INCLUDE_ASM("camera/bxcamera", _$_8CamScene);

// No C++: this file's copy of ~CamPath, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/bxcamera", func_0015F340);
// compiled as: _$_7CamPath

INCLUDE_ASM("camera/bxcamera", _$_12CamAnimation);

INCLUDE_ASM("camera/bxcamera", _$_9CamCamera);

INCLUDE_ASM("camera/bxcamera", _$_14cOfflineObject);

INCLUDE_ASM("camera/bxcamera", func_0015F380);
#ifdef SKIP_ASM
// This file's copy of a vector divided by a number (the t3Vector it returns by value is out).
extern "C" t3Vector* func_0015F380(t3Vector* out, const t3Vector* v, float scale)
{
    float x = v->Vector.X / scale;
    float y = v->Vector.Y / scale;
    float z = v->Vector.Z / scale;
    out->Vector.X = x;
    out->Vector.Y = y;
    out->Vector.Z = z;
    return out;
}
#endif

INCLUDE_ASM("camera/bxcamera", func_0015F3B0);
#ifdef SKIP_ASM
// This file's copy of the dot product.
extern "C" float func_0015F3B0(const t3Vector* a, const t3Vector* b)
{
    return a->Vector.X * b->Vector.X + a->Vector.Y * b->Vector.Y + a->Vector.Z * b->Vector.Z;
}
#endif

INCLUDE_ASM("camera/bxcamera", func_0015F3E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_0015F3E0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The file's own objects. Their static initialiser is compiler-made; defined last so that it takes its name from the
// first function, as retail's does.
cBxCamera gBxCamera; // the file's own camera

#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The camera modes by name; mode 13 ends the list.
tCamModeName kCameraModeNames[8] = {
    { 1, "chase reverse" }, { 2, "chase board" }, { 3, "chase eyes" }, { 4, "chase near" }, { 5, "chase far" },
    { 6, "chase over" }, { 8, "replay start" }, { 13, "" },
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
char* gpBxCamera = reinterpret_cast<char*>(&gBxCamera);
int gHoldFrames = 0;
int gFadeRunning = 0;
float gFadeTime = 0;
float gUnusedFadeValue = 0;
#endif
