// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/gametable.h"
#include "ui/overlayman.h"
#include "util/menu.h"
#include "ui/overlaytextcolours.h"
#include "sound/asyncsys.h"

// The camera control node (RTTI name in SSX Tricky).
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void render(); // empty
};

// The AI manager's rider count, as the camera uses it.
struct tCamRidersView {
    /* 0x00 */ char Unknown00[0x8C];
    /* 0x8C */ int Count;
};
static inline int riderCount()
{
    return reinterpret_cast<tCamRidersView*>(gApplication.getGame()->AI)->Count;
}

// A name for each camera mode, ended by kNumCamModes.
struct tCameraModeName {
    int Mode;
    const char* Name;
};
extern tCameraModeName kCameraModeNames[];

// The camera files that are loaded: the track's and the common one.
extern void* gpTrackCameraFile;
extern void* gpCommonCameraFile;
extern int gReplayCameraMode; // the replay camera's mode
extern int gReplayCameraRider; // the rider it follows
extern int gReplayCameraOn; // whether it is the only camera
extern int gCameraFilesPending; // whether the camera files are still to be loaded
extern int gNumPlayerCameras; // the players' cameras
extern cBxCamera* gPlayerCameras[];
extern CamAnimation gUnusedCamAnimations[8]; // of the riders a camera scene places
extern cBxCamera gReplayCamera; // the replay camera
extern tRaceRoster gRoster;
extern cMenuSys gMenuSystem;

extern "C" {
void freeCameraFile(void** file); // frees a loaded file
void loadCameraFile(void** file, const char* name);
}

void loadPendingCameraFiles();
void loadCameraFiles();
void setReplayCameraMode(int mode);
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider);
void setReplayCamera(float yaw, float pitch, float distance, float fieldOfView, int rider, int update);
float angleFromCentre(float angle, float centre);
#endif

INCLUDE_ASM("camera/camcontrol", __11cCamControli);
#ifdef SKIP_ASM
// Sets the cameras up for a race and loads the camera files.
cCamControl::cCamControl(int bucket) : cBxObjNode(bucket)
{
    gReplayCamera.reset();
    gNumPlayerCameras = 0;
    gCameraFilesPending = 1;
    loadPendingCameraFiles();
    gReplayCameraMode = kCamMode_Replay;
    gReplayCameraOn = 0;
    gReplayCameraRider = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", _$_11cCamControl);
#ifdef SKIP_ASM
// Frees the camera files.
cCamControl::~cCamControl()
{
    freeCameraFile(&gpTrackCameraFile);
    freeCameraFile(&gpCommonCameraFile);
}
#endif

INCLUDE_ASM("camera/camcontrol", addPlayerCamera__FPvT0);
#ifdef SKIP_ASM
// Adds a player's camera to the list that is updated.
void addPlayerCamera(void*, void* object)
{
    int n = gNumPlayerCameras;
    gNumPlayerCameras = n + 1;
    gPlayerCameras[n] = static_cast<cBxCamera*>(object);
}
#endif

INCLUDE_ASM("camera/camcontrol", loadPendingCameraFiles__Fv);
#ifdef SKIP_ASM
// Loads the camera files if that has not been done yet.
void loadPendingCameraFiles()
{
    if (gCameraFilesPending == 1) {
        loadCameraFiles();
    }
    gCameraFilesPending = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", loadCameraFiles__Fv);
#ifdef SKIP_ASM
// Loads the track's camera file and the common one.
void loadCameraFiles()
{
    const char* name = 0;
    switch (gRoster.Track) {
    case kVenueSnowdream:
        name = "data/camera/snowdrea.cm2";
        break;
    case kVenueMesablanca:
        name = "data/camera/mesablan.cm2";
        break;
    case kVenueElysiumAlps:
        name = "data/camera/elysium.cm2";
        break;
    case kVenueTokyoMegaplex:
        name = "data/camera/tokyo.cm2";
        break;
    case kVenueAlohaIceJam:
        name = "data/camera/aloha.cm2";
        break;
    case kVenueUntracked:
        name = "data/camera/untracke.cm2";
        break;
    case kVenueMerquryCity:
        name = "data/camera/merqury.cm2";
        break;
    case kVenuePipedream:
    case kVenueBigAirDome:
        name = "data/camera/pipedrea.cm2";
        break;
    case kVenueWarmUp:
        name = "data/camera/circuitl.cm2";
        break;
    }
    if (name) {
        loadCameraFile(&gpTrackCameraFile, name);
    } else {
        loadCameraFile(&gpTrackCameraFile, "data/camera/commonob.cm2");
    }
    loadCameraFile(&gpCommonCameraFile, "data/camera/commonob.cm2");
}
#endif

INCLUDE_ASM("camera/camcontrol", update__11cCamControl);
#ifdef SKIP_ASM
// A frame of the replay camera or of the players', unless a menu is open or the game is paused.
void cCamControl::update()
{
    loadPendingCameraFiles();
    if (gMenuSystem.isActive() || gApplication.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    if (gReplayCameraOn) {
        gReplayCamera.cBxCamera::update();
    } else {
        for (int i = 0; i < gNumPlayerCameras; i++) {
            gPlayerCameras[i]->update();
        }
    }
    gCameraFilesPending = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", startReplayCamera__Fi);
#ifdef SKIP_ASM
// Turns the replay camera on or off. It starts with the rider that the first player's camera follows.
void startReplayCamera(int on)
{
    gReplayCameraOn = on;
    gReplayCamera.reset();
    gReplayCameraRider = 0;
    if (on) {
        int followed = 0;
        for (int i = 0; i < riderCount(); i++) {
            cBoarder* rider = gApplication.getGame()->getRider(i);
            if (rider == gPlayerCameras[0]->getRider()) {
                followed = i;
            }
        }
        setReplayCamera(0.0f, 0.0f, 10.0f, 1.0f, followed, 0);
        setReplayCameraMode(kCamMode_Replay);
    }
}
#endif

INCLUDE_ASM("camera/camcontrol", nextReplayCamera__Fi);
#ifdef SKIP_ASM
// The next of the modes 1 to 8, without the one from the eyes.
void nextReplayCamera(int)
{
    gReplayCameraMode++;
    if (gReplayCameraMode > kCamMode_ReplayStart) {
        gReplayCameraMode = kCamMode_ChaseReverse;
    }
    if (gReplayCameraMode == kCamMode_ChaseEyes) {
        gReplayCameraMode = kCamMode_ChaseNear;
    }
    setReplayCameraMode(gReplayCameraMode);
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCameraMode__Fv);
#ifdef SKIP_ASM
int getReplayCameraMode()
{
    return gReplayCameraMode;
}
#endif

INCLUDE_ASM("camera/camcontrol", setReplayCameraMode__Fi);
#ifdef SKIP_ASM
// Sets the replay camera's mode, and copies the camera of that mode to the "replay cam", which moveReplayCamera can
// turn.
void setReplayCameraMode(int mode)
{
    if (mode < kCamMode_ChaseReverse || mode > kCamMode_ReplayStart) {
        mode = kCamMode_Replay;
    }
    gReplayCameraMode = mode;
    gReplayCamera.setMode(mode);
    stopScript(&gReplayCamera);
    const char* name = "replay start";
    for (int i = 0; kCameraModeNames[i].Mode != kNumCamModes; i++) {
        if (kCameraModeNames[i].Mode == mode) {
            name = kCameraModeNames[i].Name;
        }
    }
    CamCamera from(name, &gpTrackCameraFile, &gpCommonCameraFile);
    CamCamera to("replay cam", &gpTrackCameraFile, &gpCommonCameraFile);
    *to.getPosition() = *from.getPosition();
    *to.getLook() = *from.getLook();
    restartView(&gReplayCamera);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_0015FAD8__Fv);
#ifdef SKIP_ASM
// Empty, and nothing calls it.
void func_0015FAD8()
{
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCamera__FPfT0T0T0Pi);
#ifdef SKIP_ASM
// The replay camera's values and the rider it follows.
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider)
{
    CamCamera camera("replay cam", &gpTrackCameraFile, &gpCommonCameraFile);
    tCamData* data = camera.getPosition();
    tCamLook* look = camera.getLook();
    *yaw = data->Values->Yaw;
    *rider = gReplayCameraRider;
    *pitch = data->Values->Pitch;
    *distance = data->Values->Distance;
    *fieldOfView = look->Values->FieldOfView;
}
#endif

INCLUDE_ASM("camera/camcontrol", setReplayCamera__Fffffii);
#ifdef SKIP_ASM
// Sets the replay camera, within limits: the pitch 1 radian either way, 2 to 12 metres from the rider and a field of
// view of 0.5 to 1.9, wider the closer it is.
void setReplayCamera(float yaw, float pitch, float distance, float fieldOfView, int rider, int update)
{
    CamCamera camera("replay cam", &gpTrackCameraFile, &gpCommonCameraFile);
    tCamData* data = camera.getPosition();
    tCamLook* look = camera.getLook();
    if (pitch > 1.0f) {
        pitch = 1.0f;
    } else if (pitch < -1.0f) {
        pitch = -1.0f;
    }
    if (distance < 200.0f) {
        distance = 200.0f;
    } else if (distance > 1200.0f) {
        distance = 1200.0f;
    }
    if (fieldOfView * distance < 300.0f) {
        fieldOfView = 300.0f / distance;
    }
    if (fieldOfView < 0.5f) {
        fieldOfView = 0.5f;
    } else if (fieldOfView > 1.9f) {
        fieldOfView = 1.9f;
    }
    data->Values->Yaw = yaw;
    data->Values->Pitch = pitch;
    data->Values->Distance = distance;
    look->Values->FieldOfView = fieldOfView;
    setCameraRider(&gReplayCamera, gApplication.getGame()->getRider(rider));
    gReplayCameraRider = rider;
    if (update) {
        restartView(&gReplayCamera);
    }
}
#endif

INCLUDE_ASM("camera/camcontrol", moveReplayCamera__Fif);
#ifdef SKIP_ASM
// Steps one of the replay camera's values, or the rider it follows.
void moveReplayCamera(int command, float scale)
{
    float angle = scale * 0.034906585f;
    float step = scale * 5.0f;
    float zoom = scale * 0.0055555557f;
    float yaw;
    float pitch;
    float distance;
    float fieldOfView;
    int rider;
    getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &rider);
    switch (command) {
    case kReplayMove_YawLess:
        yaw -= angle;
        break;
    case kReplayMove_YawMore:
        yaw += angle;
        break;
    case kReplayMove_PitchLess:
        pitch -= angle;
        break;
    case kReplayMove_PitchMore:
        pitch += angle;
        break;
    case kReplayMove_Closer:
        distance -= step;
        break;
    case kReplayMove_Farther:
        distance += step;
        break;
    case kReplayMove_ZoomIn:
        fieldOfView -= zoom;
        break;
    case kReplayMove_ZoomOut:
        fieldOfView += zoom;
        break;
    case kReplayMove_NextRider:
        rider++;
        if (rider >= riderCount()) {
            rider = 0;
        }
        restartView(&gReplayCamera);
        restartView(gPlayerCameras[0]);
        break;
    case kReplayMove_PreviousRider:
        rider--;
        if (rider < 0) {
            rider = riderCount() - 1;
        }
        restartView(&gReplayCamera);
        restartView(gPlayerCameras[0]);
        break;
    }
    angleFromCentre(yaw, 0.0f);
    setReplayCamera(yaw, pitch, distance, fieldOfView, rider, 0);
}
#endif

INCLUDE_ASM("camera/camcontrol", render__11cCamControl);
#ifdef SKIP_ASM
void cCamControl::render()
{
}
#endif

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$D$__11cCamControli);

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$I$__11cCamControli);

INCLUDE_ASM("camera/camcontrol", getReplayCameraRider__Fv);
#ifdef SKIP_ASM
int getReplayCameraRider()
{
    return gReplayCameraRider;
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCameraData__Fv);
#ifdef SKIP_ASM
// The replay camera itself.
void* getReplayCameraData()
{
    return &gReplayCamera;
}
#endif

INCLUDE_ASM("camera/camcontrol", isReplayCameraOn__Fv);
#ifdef SKIP_ASM
int isReplayCameraOn()
{
    return gReplayCameraOn;
}
#endif

// No C++ of its own: this file's copy of ~CamAnimation (of the array above), whose name another address has.
INCLUDE_ASM("camera/camcontrol", func_001600D8);
// compiled as: _$_12CamAnimation

// No C++: this file's copy of ~CamCamera, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camcontrol", func_001600E0);
// compiled as: _$_9CamCamera

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camcontrol", func_001600E8);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camcontrol", freeCameraFile);
#ifdef SKIP_ASM
// Frees a camera file.
void freeCameraFile(void** file)
{
    delete static_cast<char*>(*file);
}
#endif

INCLUDE_ASM("camera/camcontrol", camControlFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camControlFreeBlock(void* block)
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
CamAnimation gUnusedCamAnimations[8]; // of the riders a camera scene places

cBxCamera gReplayCamera; // the replay camera

#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
cBxCamera* gPlayerCameras[4] = { 0 };

void* gpTrackCameraFile = 0;
// Nothing in the program refers to this one.
int D_002C472C = 0;

void* gpCommonCameraFile = 0;

int gReplayCameraMode = kCamMode_Replay;

int gReplayCameraRider = 0;

int gReplayCameraOn = 0;

int gCameraFilesPending = 0;

int gNumPlayerCameras = 0;
#endif
