// The camera director: cBxCamera, which picks between CamCamera, CamScene, CamAnimation and CamRegion (SSX
// Tricky's _Unknown/tu_001731F8 and tu_00175450). Evidence: strings, calls, the opcode pairing.
#include "common.h"
#include "ai/boarderanim.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aimanager.h"
#include "ai/boarder.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "camera/camera.h"
#include "camera/camdirector.h"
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
// The riders a scene is about: the followed one, the other player and the ones placed before and after.
extern "C" void findRidersBeside(int* first, int* second, int* before, int* after);
// Keeps the position within the distance of the aim (tu_00160D98).
extern "C" void pushOffGround(t3Vector* position, t3Vector aim, float distance);
static inline t3Vector divided(const t3Vector& v, float by)
{
    return t3Vector(v.Vector.X / by, v.Vector.Y / by, v.Vector.Z / by);
}

// The number of riders of the race, through the settings object.
static inline int& raceCount(cGameData& table) { return table.Roster.NumPlayers; }
#endif

INCLUDE_ASM("camera/bxcamera", followRider__10tCamTargeti);
#ifdef SKIP_ASM
// The unit vector, or the vector itself when its length is 0 (SSX Tricky's operator!).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Two tests of one member stay two comparisons when each goes through an inline getter.
static inline eMotionState getMotionState(const cBoarder* rider) { return rider->MotionState; }
static inline const t4Vector& riderVelocity(const cBoarder* boarder)
{
    return boarder->Velocity;
}

static inline t3Vector scaled(const t3vect& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
// The first three components as they lie: retail reads them through the address of the vector.
static inline int getControlState(const cBoarder* rider) { return rider->ControlState; }
static inline const t3Vector& toThree(const t4Vector& v)
{
    return reinterpret_cast<const t3Vector&>(v);
}
static inline t4Vector riderPosition(const cBoarder* rider)
{
    const float* f = reinterpret_cast<const float*>(&rider->RiderMatrix);
    return t4Vector(f[12], f[13], f[14], f[15]);
}
// Follows the rider: his position and speed, and the direction he goes in, smoothed
// unless restart is set.
void tCamTarget::followRider(int restart)
{
    if (Boarder) {
        if ((Direction.Vector.X == 0.0f && Direction.Vector.Y == 0.0f)
            || ~static_cast<const t3vect&>(Direction) < 0.5f) {
            restart = 1;
        }
        if (getControlState(Boarder) != CS_GetupFromSit && getMotionState(Boarder) == MS_Wipeout) {
            if (!restart) {
                Direction = scaled(!static_cast<const t3vect&>(Direction), 0.99f) * ~riderVelocity(Boarder)
                            + toThree(riderVelocity(Boarder) * 0.01f);
            } else {
                Direction = reinterpret_cast<const t3Vector&>(riderVelocity(Boarder));
            }
        } else if (getControlState(Boarder) != CS_GetupFromSit && getMotionState(Boarder) == MS_WipeoutRecover) {
            if (!restart) {
                Direction = scaled(!static_cast<const t3vect&>(Direction), 0.95f) * ~riderVelocity(Boarder)
                            + toThree(riderVelocity(Boarder) * 0.05f);
            } else {
                Direction = reinterpret_cast<const t3Vector&>(riderVelocity(Boarder));
            }
        } else {
            Heading = Boarder->Heading;
            if (~riderVelocity(Boarder) > 10.0f) {
                if (!restart) {
                    // Turns a tenth of the way to the velocity, in pitch and then in heading.
                    float heading = EA::Math::fATan2(Direction.Vector.X, Direction.Vector.Y);
                    float pitch = EA::Math::fATan2(
                        Direction.Vector.Z, EA::Math::fSqrt(Direction.Vector.X * Direction.Vector.X
                                                            + Direction.Vector.Y * Direction.Vector.Y));
                    t3Vector unit = toThree(!riderVelocity(Boarder));
                    float wayHeading = EA::Math::fATan2(unit.Vector.X, unit.Vector.Y);
                    float wayPitch = EA::Math::fATan2(
                        unit.Vector.Z,
                        EA::Math::fSqrt(unit.Vector.X * unit.Vector.X + unit.Vector.Y * unit.Vector.Y));
                    float newHeading = heading + angleFromCentre(wayHeading, heading) / 10.0f;
                    float newPitch = pitch + angleFromCentre(wayPitch, pitch) / 10.0f;
                    t3Matrix turn;
                    turn.setIdentity();
                    turn.rotate(t3Vector(0.0f, 0.0f, 1.0f) % Direction, newPitch - pitch);
                    Direction = turn * Direction;
                    turn.setIdentity();
                    turn.rotate(t3Vector(0.0f, 0.0f, 1.0f), newHeading - heading);
                    Direction = turn * Direction;
                } else {
                    Direction = reinterpret_cast<const t3Vector&>(riderVelocity(Boarder));
                }
            } else {
                Direction = reinterpret_cast<const t3Vector&>(Boarder->Forward);
            }
        }
        t4Vector position = riderPosition(Boarder);
        Position = position;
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
    setMode(kCamMode_ChaseNear);
    WipeoutAmount = 0.0f;
    Restart = 1;
    RestartTwice = 1;
    PreviousMode = kCamMode_ChaseNear;
    StillFrames = 0;
    HasTargets = 0;
    IgnoresRegions = 0;
    IsScripted = kFalse;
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
        LastWantedShots[i] = Shot;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", getSharedShot__FPc);
#ifdef SKIP_ASM
// Where a camera's shot is: the replay camera's instead of its own while that one is the only camera.
char* getSharedShot(char* camera)
{
    ASSERT(camera);
    for (;;) {
        if (!gReplayCameraOn || camera == reinterpret_cast<char*>(&gReplayCamera)) {
            return reinterpret_cast<char*>(&reinterpret_cast<cBxCamera*>(camera)->Shot);
        }
        camera = reinterpret_cast<char*>(&gReplayCamera);
    }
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
// Makes the rider the camera's first target and the others the targets after it.
extern "C" void setCameraRider(cBxCamera* camera, cBoarder* rider)
{
    if (camera != &gReplayCamera) {
        setCameraRider(&gReplayCamera, rider);
    }
    camera->Targets[0].Boarder = rider;
    int count = 0;
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        if (gApplication.getGame()->getRider(i) != camera->Targets[0].Boarder) {
            camera->Targets[count + 1].Boarder = gApplication.getGame()->getRider(i);
            count++;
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
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        if (entry.Boarder == gApplication.getGame()->getRider(i)) {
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
// 96.8%: the boarder is in another register, and one address is formed before the first load.
// Keeps the targets of the last frame and brings them up to date.
void cBxCamera::updateTargets()
{
    int i;
    for (i = 0; i < kNumCamTargets; i++) {
        LastTargets[i] = Targets[i];
    }
    HasTargets = 1;
    for (i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        Targets[i].followRider(Restart);
    }
    if (Targets[0].Boarder) {
        Targets[8].Boarder = Targets[0].Boarder;
        struct tMotionView { char Unknown00[0x10]; t3Vector Position; t3Vector getPosition() const { return Position; } };
        struct tPositionView { char Unknown00[0x8300]; tMotionView Motion; };
        Targets[8].Position = reinterpret_cast<tPositionView*>(Targets[0].Boarder)->Motion.getPosition();
    }
    if (StillFrames < 2) {
        for (i = 0; i < kNumCamTargets; i++) {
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
// Moves the view (Shot) towards where the camera wants it (WantedShot), or puts it there, and keeps the views
// of the last 16 frames.
void cBxCamera::moveView()
{
    int i;
    t3Vector target = WantedShot.Position;
    Shot.Unknown34 = kCamFalse;
    if (!Restart && !WantedShot.Restart) {
        if (WantedShot.HasPositionSmoothing && WantedShot.PositionSmoothing > 0) {
            for (i = 0; i < WantedShot.PositionSmoothing; i++) {
                target += LastWantedShots[i].Position;
            }
            target *= 1.0f / (WantedShot.PositionSmoothing + 1);
        }
        float divisor = 1.0f;
        float frames = WantedShot.TurnFrames;
        if (frames < 50.0f && WipeoutAmount > 0.0f) {
            frames = WipeoutAmount * 20.0f + 10.0f;
        }
        if (WantedShot.HasPositionDivisor && WantedShot.PositionDivisor != 0.0f) {
            divisor = WantedShot.PositionDivisor;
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
        WantedShot.Restart = kCamFalse;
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
        for (i = 0; i < 16; i++) {
            LastWantedShots[i] = WantedShot;
        }
        SinceLanding = 500.0f;
    }
    if (!RestartTwice) {
        Restart = 0;
    }
    RestartTwice = 0;
    for (i = 14; i >= 0; i--) {
        LastWantedShots[i + 1] = LastWantedShots[i];
    }
    LastWantedShots[0] = WantedShot;
}
#endif

INCLUDE_ASM("camera/bxcamera", updateShot__9cBxCameraPCc);
#ifdef SKIP_ASM
// Works out where a camera wants the view and moves the view.
void cBxCamera::updateShot(const char* name)
{
    CamCamera camera(name, &gpTrackCameraFile, &gpCommonCameraFile);
    if (!Restart) {
        tCamShot before = WantedShot;
        int blocked = camera.getPosition()->placeShot(&WantedShot, ViewTargets, Restart);
        WantedShot.Position = before.Position + (WantedShot.Position - before.Position) * (1.0f - WipeoutAmount);
        IsBlocked = blocked;
    } else {
        camera.getPosition()->placeShot(&WantedShot, ViewTargets, Restart);
    }
    switch (Mode) {
    case kCamMode_ChaseBoard:
    case kCamMode_ChaseEyes:
    case kCamMode_ChaseNear:
    case kCamMode_ChaseFar:
    case kCamMode_ChaseOver:
        camera.getLook()->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 1);
        break;
    default:
        camera.getLook()->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
        break;
    }
    moveView();
}
#endif

INCLUDE_ASM("camera/bxcamera", updateFade__9cBxCamera);
#ifdef SKIP_ASM
// Fades from the last picture into the new one over 0.6 seconds, or holds the last picture for as many frames as
// holdPicture asked for.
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
// Starts a fade from the last picture.
void startFade()
{
    gFadeTime = 0.0f;
    gFadeRunning = 1;
}
#endif

INCLUDE_ASM("camera/bxcamera", holdPicture);
#ifdef SKIP_ASM
// Keeps the last picture on the screen for ten frames.
extern "C" void holdPicture()
{
    gHoldFrames = 10;
}
#endif

INCLUDE_ASM("camera/bxcamera", finishShot__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
// Takes the near plane from the camera's record and brings the fade up to date.
void cBxCamera::finishShot(CamCamera& camera)
{
    Shot.NearPlane = camera.Data->NearPlane;
    updateFade();
}
#endif

INCLUDE_ASM("camera/bxcamera", useCameraIfFree__9cBxCameraPCc);
#ifdef SKIP_ASM
// Uses the camera of the name unless a script or a path is in charge.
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
    updateShot(name);
    finishShot(camera);
}
#endif

INCLUDE_ASM("camera/bxcamera", blendCameras__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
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
    firstCamera.getPosition()->placeShot(&first, ViewTargets, Restart);
    firstCamera.getLook()->aimShot(&first, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
    CamCamera secondCamera(to, &gpTrackCameraFile, &gpCommonCameraFile);
    secondCamera.getPosition()->placeShot(&second, ViewTargets, restart);
    secondCamera.getLook()->aimShot(&second, ViewTargets, restart, &SinceLanding, LeansFully, 0);
    if (0.99999f < amount) {
        WantedShot = second;
    }
    WantedShot.Position = (second.Position - first.Position) * amount + first.Position;
    WantedShot.Yaw = first.Yaw + angleFromCentre(second.Yaw, first.Yaw) * amount;
    WantedShot.Pitch = first.Pitch + angleFromCentre(second.Pitch, first.Pitch) * amount;
    WantedShot.Roll = first.Roll + angleFromCentre(second.Roll, first.Roll) * amount;
    WantedShot.FieldOfView = first.FieldOfView + (second.FieldOfView - first.FieldOfView) * amount;
    WantedShot.HasTargetDirection = kCamFalse;
    moveView();
    finishShot(firstCamera);
}
#endif

INCLUDE_ASM("camera/bxcamera", blendValues__9cBxCameraPCcT1fi);
#ifdef SKIP_ASM
// Moves the pole of one camera to that of another: its two angles, its length and what the camera looks at. far turns
// it the long way round. The record of the "replay cam" holds the mixed values.
void cBxCamera::blendValues(const char* from, const char* to, float amount, int far)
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
    if (far) {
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
    data->placeShot(&WantedShot, ViewTargets, Restart);
    look->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
    shot = WantedShot;
    second.getLook()->aimShot(&shot, ViewTargets, Restart, &SinceLanding, LeansFully, 0);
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
// Plays a blend from one camera to another between two times of the script.
void cBxCamera::blendTimed(const char* from, const char* to, float start, float time, float end, int ease,
                           int onPole, int far)
{
    if (time < start) {
        time = start;
    } else if (end < time) {
        time = end;
    }
    float amount = (time - start) / (end - start);
    switch (ease) {
    case kCamEase_Linear:
        break;
    case kCamEase_Accel:
        amount = hermite(0.0f, 1.0f, 0.0f, 1.0f, amount);
        break;
    case kCamEase_AccelDecel:
        amount = hermite(0.0f, 1.0f, 0.0f, 0.0f, amount);
        break;
    case kCamEase_Decel:
        amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
        break;
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    if (onPole) {
        blendValues(from, to, amount, far);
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
// Follows the camera path of the name.
void cBxCamera::startPath(const char* name, float speed, int ease)
{
    IsOnPath = 1;
    CamPath path(name, &gpTrackCameraFile, &gpCommonCameraFile);
    CamPath* state = &(Path = path);
    state->start(Targets);
    state->Speed = speed;
    state->EaseMode = ease;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopPath__9cBxCamera);
#ifdef SKIP_ASM
// Leaves the camera path.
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
    IsScripted = kTrue;
    setScript(name);
    NumCallers = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", isScriptPlaying);
#ifdef SKIP_ASM
// Whether a camera script is in charge; one that only waits does not count.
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
// Goes to the beginning of the script of the name.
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
        if (libc__strcmp(camera->Name, "chase near") || camera->Mode != kCamMode_ChaseNear) {
            restartView(camera);
        }
    }
    camera->stopScene();
    camera->stopPath();
    camera->IgnoresRegions = 0;
    camera->IsScripted = kFalse;
    camera->KeepsCamera = 0;
    camera->IsWaiting = 0;
    camera->HasUnusedValue = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScript__9cBxCamera);
#ifdef SKIP_ASM

// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one
// that called it.
void cBxCamera::updateScript()
{
    int& index = Script.Index;
    float& now = Script.Time;
    float time = now;
    IsWaiting = 0;
    if (IsScripted != 1 || IsOnPath) {
        return;
    }
    now = time + 1.0f / 60.0f;
    CamDirector director(Script.Name, &gpTrackCameraFile, &gpCommonCameraFile);
    bool moved = false;
    while (director.Data->Cues[index].Start < now) {
        switch (director.Data->Cues[index].Type) {
        case kCamCue_Cut:
            if (moved || (index == 0 && time == 0.0f)) {
                if (libc__strcmp(Name, director.Data->Cues[index].Name)) {
                    restartView(this);
                }
            }
            useCamera(director.Data->Cues[index].Name);
            break;
        case kCamCue_Blend:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, now,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 0, 0);
            break;
        case kCamCue_PoleBlendNear:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, now,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 0);
            break;
        case kCamCue_PoleBlendFar:
            blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, now,
                          director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 1);
            break;
        case kCamCue_Path:
            if (moved || (index == 0 && time == 0.0f)) {
                startPath(director.Data->Cues[index].Name, director.Data->Cues[index].Speed,
                              director.Data->Cues[index].EaseMode);
                return;
            }
            break;
        case kCamCue_ChaseNear:
            setMode(kCamMode_ChaseNear);
            break;
        case kCamCue_ChaseFar:
            setMode(kCamMode_ChaseFar);
            break;
        case kCamCue_Goto:
            if (BXrand() % 100 < fabsf(director.Data->Cues[index].Chance)) {
                setScript(director.Data->Cues[index].Name);
                updateScript();
                return;
            }
            break;
        case kCamCue_Gosub:
            if (NumCallers < 16) {
                Callers[NumCallers++] = Script;
                setScript(director.Data->Cues[index].Name);
                updateScript();
                return;
            }
            stopScript(this);
            return;
        case kCamCue_Wait:
            IsWaiting = 1;
            IsHolding = 1;
            useCamera(Name);
            return;
        case kCamCue_LockCam:
            KeepsCamera = 1;
            break;
        case kCamCue_UnlockCam:
            KeepsCamera = 0;
            break;
        case kCamCue_Snap:
            restartView(this);
            break;
        case kCamCue_PlayScene:
            startScene(&director.Data->Cues[index]);
            break;
        case kCamCue_StopScene:
            stopScene();
            break;
        case kCamCue_Pause:
            if (!KeepsCamera) {
                useCamera(Name);
            }
            break;
        case kCamCue_LoopDLoopOn:
            LeansFully = 1;
            break;
        case kCamCue_LoopDLoopOff:
            LeansFully = 0;
            break;
        case kCamCue_ExitWithoutSnap:
            IsScripted = kFalse;
            stopScript(this);
            return;
        case kCamCue_DisableRegions:
            IgnoresRegions = 1;
            break;
        case kCamCue_WaitForActor1:
            if (!ActorAnims[0].isDone()) {
                IsHolding = 0;
                IsWaiting = 1;
                useCamera(Name);
                return;
            }
            break;
        case kCamCue_ExitOnFinalLap:
            if (Targets[0].Boarder
                && !Targets[0].Boarder->LapsLeft) {
                stopScript(this);
                return;
            }
            break;
        case kCamCue_EndSpeech:
            gpBXAudio->EndPreraceAmbience();
            break;
        case kCamCue_BeginSpeech:
            gpBXAudio->StartPreraceAmbience();
            break;
        case kCamCue_UnusedValue:
            UnusedValue = director.Data->Cues[index].Chance;
            HasUnusedValue = 1;
            break;
        case kCamCue_Crossfade:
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
        if (!(director.Data->Cues[index].End < now)) {
            break;
        }
        moved = true;
        if (index < director.Data->Count - 1) {
            index++;
        } else {
            for (;;) {
                if (NumCallers == 0) {
                    stopScript(this);
                    return;
                }
                Script = Callers[NumCallers - 1];
                NumCallers--;
                CamDirector caller(Script.Name, &gpTrackCameraFile, &gpCommonCameraFile);
                int last = index++;
                if (last < caller.Data->Count - 1) {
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
static inline t3Vector riderForward(const cBoarder* rider)
{
    return reinterpret_cast<const t3Vector&>(rider->Forward);
}
static inline float dotInline(const t3vect& a, const t3vect& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
// Where a rider is: the last row of the matrix at 0x75F0 of it, which retail reads through a pointer to floats.
struct tRiderPlacement {
    const t4Matrix& getMatrix() const { return Matrix; }

    char Unknown0[0x75F0];
    t4Matrix Matrix;
};
static inline t4Vector riderPlace(const cBoarder* rider)
{
    const t4Matrix& matrix = reinterpret_cast<const tRiderPlacement*>(rider)->getMatrix();
    const float* f = reinterpret_cast<const float*>(&matrix);
    return t4Vector(f[12], f[13], f[14], f[15]);
}

// Finds the riders of the two players and, seen from the first one, the nearest rider on either side of him.
extern "C" void findRidersBeside(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < gApplication.getGame()->AI->NumberOfRidersAllocated; i++) {
        if (gApplication.getGame()->getRider(i)->ViewIndex == 0) {
            *first = i;
        }
        if (gApplication.getGame()->getRider(i)->ViewIndex == 1) {
            *second = i;
        }
    }
    if (*first != -1) {
        float nearestLeft = 1000.0f;
        float nearestRight = 1000.0f;
        int left = -1;
        int right = -1;
        t3vect side = !(riderForward(gApplication.getGame()->getRider(*first)) % t3Vector(0.0f, 0.0f, 1.0f));
        for (int j = 0; j < gApplication.getGame()->AI->NumberOfRidersAllocated;
             j++) {
            if (j == *second || j == *first) {
                continue;
            }
            t3Vector delta;
            t4Vector offset = riderPlace(gApplication.getGame()->getRider(j)) - riderPlace(gApplication.getGame()->getRider(*first));
            const float* f = reinterpret_cast<const float*>(&offset);
            delta.Vector.X = f[0];
            delta.Vector.Y = f[1];
            delta.Vector.Z = f[2];
            float across = dotInline(delta, side);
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
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::startScene(tCamDirectorCue* cue)
{
    stopScene();
    HasScene = 1;
    Scene = CamScene(reinterpret_cast<const char*>(cue), &gpTrackCameraFile, &gpCommonCameraFile);

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    findRidersBeside(&first, &second, &before, &after);

    int i;
    int others[8];
    int used[8];
    for (i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    CamScene& scene = Scene;
    int me = first;
    for (i = 0; i < 8; i++) {
        if (scene.isUsed(i)) {
            int who = scene.getWho(i);
            if (who == kCamActor_Primary) {
                used[me] = 1;
            } else if (who == kCamActor_Secondary && second != -1) {
                used[second] = 1;
            } else if (who == kCamActor_LeftOfPrimary && before != -1) {
                used[before] = 1;
            } else if (who == kCamActor_RightOfPrimary && after != -1) {
                used[after] = 1;
            }
        }
    }
    int count = 0;
    for (i = 0; i < gApplication.getGame()->AI->NumberOfRidersAllocated; i++) {
        if (!used[i]) {
            others[count++] = i;
        }
    }

    int next = 0;
    for (i = 0; i < 8; i++) {
        if (scene.isUsed(i)) {
            int rider = -1;
            int found;
            switch (scene.getWho(i)) {
            case kCamActor_Primary:
                found = first;
                if (found != -1) {
                    rider = found;
                }
                break;
            case kCamActor_Secondary:
                found = second;
                if (found != -1) {
                    rider = found;
                }
                break;
            case kCamActor_LeftOfPrimary:
                found = before;
                if (found != -1) {
                    rider = found;
                }
                break;
            case kCamActor_RightOfPrimary:
                found = after;
                if (found != -1) {
                    rider = found;
                }
                break;
            case kCamActor_Extra:
                if (others[next] != -1) {
                    rider = others[next++];
                }
                break;
            }
            if (rider != -1) {
                const char* suffix = 0;
                switch (static_cast<int>(gApplication.getGame()->getRider(rider)->Entry->HeadModelId)) {
                case kHead_Mac:
                case kHead_Mac2:
                    suffix = "mac";
                    break;
                case kHead_Moby:
                case kHead_Moby2:
                    suffix = "moby";
                    break;
                case kHead_Kaori:
                case kHead_Kaori2:
                    suffix = "kaori";
                    break;
                case kHead_Elise:
                case kHead_Elise2:
                    suffix = "elise";
                    break;
                case kHead_Hiro:
                case kHead_Hiro2:
                    suffix = "hiro";
                    break;
                case kHead_JP:
                case kHead_JP2:
                    suffix = "jp";
                    break;
                case kHead_Jurgen:
                case kHead_Jurgen2:
                    suffix = "jurgen";
                    break;
                case kHead_Zoe:
                case kHead_Zoe2:
                    suffix = "zoe";
                    break;
                }
                if (suffix) {
                    ActorAnims[i] = CamAnimation(scene.getName(i), suffix, &gpTrackCameraFile, &gpCommonCameraFile);
                } else {
                    ActorAnims[i] = CamAnimation(scene.getName(i), &gpTrackCameraFile, &gpCommonCameraFile);
                }
                t4Vector position = t4Vector(scene.getPosition(i), 1.0f);
                float angle = scene.getAngle(i);
                if (scene.isPlaced(i)) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    gApplication.getGame()->getRider(rider)->putAt(position, still, angle, 0.0f, 1);
                }
                t4Vector place = position;
                ActorAnims[i].start(rider, scene.isPlaced(i), place, angle);
            } else {
                (ActorAnims + i)->IsPlaying = kFalse;
            }
        } else {
            (ActorAnims + i)->IsPlaying = kFalse;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScene__9cBxCamera);
#ifdef SKIP_ASM
// Ends a camera scene: takes its animations off the riders.
void cBxCamera::stopScene()
{
    if (HasScene) {
        for (int i = 0; i < 8; i++) {
            if ((*(ActorAnims + i)).IsPlaying) {
                int& count = raceCount(gGameData);
                for (int j = 0; j < count; j++) {
                    cBoarder* rider = gApplication.getGame()->getRider(j);
                    if (rider->RiderAnim) {
                        rider->RiderAnim->reset();
                    }
                    if (rider->HairAnim) {
                        rider->HairAnim->reset();
                    }
                }
                (*(ActorAnims + i)).IsPlaying = kFalse;
            }
        }
        HasScene = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScene__9cBxCamera);
#ifdef SKIP_ASM
// A frame of the scene: moves its actors' animations on.
void cBxCamera::updateScene()
{
    if (HasScene) {
        for (int i = 0; i < 8; i++) {
            CamAnimation& resource = ActorAnims[i];
            if (resource.IsPlaying) {
                resource.update();
            }
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__9cBxCamera);
#ifdef SKIP_ASM
// A camera for a mode of the camera.
struct tCamModeName {
    int Mode;
    const char* Name;
};
extern tCamModeName kCameraModeNames[]; // ends with kNumCamModes
extern char* gpBxCamera;
void* getFirstRecord(void** file, int kind);               // the file's first record of the kind
void* getNextRecord(void** file, void* record, int kind); // the one after it

// Descriptive names, all of these.
static inline tCamRegionData* getRecord(const CamRegion& region) { return region.Data; }
static inline bool hasFinished(const cBoarder* boarder) { return boarder->FinishTime >= 0; }
static inline bool isLive(const cReplay* replay) { return replay->State != 3 && !replay->isEndOfPlayback(); }

// 98.6%: IsScripted is loaded two instructions later than in retail; the region's destructor is called by another name
// (func_0015F240 is this unit's own copy of it).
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
            void** file = i == 1 ? &gpTrackCameraFile : &gpCommonCameraFile;
            void* record = getFirstRecord(file, kCamRecord_Region);
            while (record) {
                CamRegion region(reinterpret_cast<tCamRegionData*>(record));
                if ((!single && getRecord(region)->GameplayOnOff == 1) || (single == 1 && Mode == kCamMode_Replay && getRecord(region)->ReplayOnOff == single)) {
                    int skip = 0;
                    cBoarder* boarder = Targets[getRecord(region)->Target].Boarder;
                    if (boarder) {
                        if (getRecord(region)->AfterFinishOnOff == 1 && !hasFinished(boarder)) {
                            skip = 1;
                        }
                        if (getRecord(region)->NotFinalLapOnOff && !boarder->LapsLeft) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (getRecord(region)->EnterOnOff && region.check(Targets, LastTargets, kCamRegion_Enter)) {
                            startScript(getRecord(region)->EnterScript);
                            break;
                        }
                        if (getRecord(region)->ExitOnOff && region.check(Targets, LastTargets, kCamRegion_Exit)) {
                            startScript(getRecord(region)->ExitScript);
                            break;
                        }
                        if (getRecord(region)->InsideOnOff && !isScriptPlaying(this) && region.check(Targets, LastTargets, kCamRegion_Inside)) {
                            if (!IsScripted || libc__strcmp(getRecord(region)->InsideScript, Script.Name)) {
                                startScript(getRecord(region)->InsideScript);
                            }
                            break;
                        }
                    }
                }
                record = getNextRecord(file, record, kCamRecord_Region);
            }
        } while (i < 2);
    }

    SinceLanding += 1.0f / 60.0f;
    int running = IsScripted;
    if (!gApplication.getGame()->Replay || isLive(gApplication.getGame()->Replay) || Restart) {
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
    cBoarder* rider = Targets[0].Boarder;
    if (mode != 1 && !gReplayCameraOn && rider && rider->ControlState != CS_GetupFromSit) {
        if (!IsBlocked && (getMotionState(rider) == MS_Wipeout || getMotionState(rider) == MS_WipeoutRecover)) {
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
    if (getMotionState(rider) != MS_Wipeout && getMotionState(rider) != MS_WipeoutRecover) {
        IsBlocked = 0;
    }

    const char* name = "replay cam";
    if (!gReplayCameraOn) {
        for (int j = 0; kCameraModeNames[j].Mode != kNumCamModes; j++) {
            if (kCameraModeNames[j].Mode == mode) {
                name = kCameraModeNames[j].Name;
            }
        }
    }
    switch (mode) {
    case kCamMode_ChaseReverse:
    case kCamMode_ChaseBoard:
    case kCamMode_ChaseEyes:
    case kCamMode_ChaseNear:
    case kCamMode_ChaseFar:
    case kCamMode_ChaseOver:
        useCameraIfFree(name);
        break;
    case kCamMode_ManualTarget: {
        {
            const float* shot = reinterpret_cast<const float*>(getSharedShot(gpBxCamera));
            CamCamera camera("manual target", &gpTrackCameraFile, &gpCommonCameraFile);
            tCamData* data = camera.getPosition();
            tCamLook* look = camera.getLook();
            data->setPosition(shot[0], shot[1], shot[2]);
            look->setAngles(0.0f, 0.0f, 0.0f, shot[6]);
        }
        useCameraIfFree("manual target");
        break;
    }
    case kCamMode_ReplayStart:
        useCameraIfFree("replay cam");
        break;
    case kCamMode_Replay:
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
    if (!IsScripted && Mode != kCamMode_ChaseReverse) {
        if (++Mode > kCamMode_ChaseOver) {
            Mode = kCamMode_ChaseBoard;
        }
        if (Mode == kCamMode_ChaseEyes) {
            Mode = kCamMode_ChaseNear;
        }
        Restart = 1;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setMode__9cBxCamerai);
#ifdef SKIP_ASM
// Changes the camera mode; the view jumps there.
void cBxCamera::setMode(int mode)
{
    if (mode != Mode) {
        Restart = 1;
        RestartTwice = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("camera/bxcamera", setReverseView__9cBxCamerai);
#ifdef SKIP_ASM
// Looks back from the rider while back is 1, and returns to the mode before that.
void cBxCamera::setReverseView(int back)
{
    if (!IsScripted && !gReplayCameraOn) {
        if (back == 1 && Mode != back) {
            PreviousMode = Mode;
            WipeoutAmount = 0.0f;
            setMode(kCamMode_ChaseReverse);
        } else if (!back && Mode == kCamMode_ChaseReverse) {
            setMode(PreviousMode);
        }
    }
}
#endif

// The file's own camera's destructor call and the file's static initialiser: compiler-made from the objects at the
// end of the file.
INCLUDE_ASM("camera/bxcamera", _GLOBAL_$D$followRider__10tCamTargeti);

INCLUDE_ASM("camera/bxcamera", _GLOBAL_$I$followRider__10tCamTargeti);

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("camera/bxcamera", func_0015F240);
// compiled as: _$_9CamRegion

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("camera/bxcamera", func_0015F248);
// compiled as: _$_11CamDirector

INCLUDE_ASM("camera/bxcamera", isWaiting__9cBxCamera);
#ifdef SKIP_ASM
// Whether the script waits for something (kCamCue_Wait and kCamCue_WaitForActor1).
int cBxCamera::isWaiting()
{
    return IsWaiting;
}
#endif

INCLUDE_ASM("camera/bxcamera", restartView);
#ifdef SKIP_ASM
// Makes the view jump to the camera in the next two frames instead of moving there, and tells the sound code of the
// cut.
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

INCLUDE_ASM("camera/bxcamera", bxCameraDivide);
#ifdef SKIP_ASM
// This file's copy of a vector divided by a number (the t3Vector it returns by value is out).
extern "C" t3Vector* bxCameraDivide(t3Vector* out, const t3Vector* v, float scale)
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

INCLUDE_ASM("camera/bxcamera", bxCameraDot);
#ifdef SKIP_ASM
// This file's copy of the dot product.
extern "C" float bxCameraDot(const t3Vector* a, const t3Vector* b)
{
    return a->Vector.X * b->Vector.X + a->Vector.Y * b->Vector.Y + a->Vector.Z * b->Vector.Z;
}
#endif

INCLUDE_ASM("camera/bxcamera", bxCameraFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void bxCameraFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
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
// The camera modes by name; kNumCamModes ends the list.
tCamModeName kCameraModeNames[8] = {
    { kCamMode_ChaseReverse, "chase reverse" }, { kCamMode_ChaseBoard, "chase board" }, { kCamMode_ChaseEyes, "chase eyes" }, { kCamMode_ChaseNear, "chase near" }, { kCamMode_ChaseFar, "chase far" },
    { kCamMode_ChaseOver, "chase over" }, { kCamMode_ReplayStart, "replay start" }, { kNumCamModes, "" },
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
