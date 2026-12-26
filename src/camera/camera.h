// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

#include "bxassert.h"
#include "math/vector.h"

class cBoarder;
struct tCamDirectorCue;

// The camera's classes. Their names come from the RTTI; the file's name is SSX 3's. The classes that derive from
// cOfflineObject have implicit destructors: retail has a copy of each in several files, all just a jump to the base's.
// The order of the classes is retail's: the type names in the files that include this header stand in the reverse of it.
// CamRegion and CamDirector aren't among them and have headers of their own.
// Only 37 of retail's files have those type names, so ai/ai.h doesn't include this header: the files that use cBxCamera do.

// What the camera code reads from the camera files (RTTI name; type-info function 0x16DCE8, vtable 0x37F350).
class cOfflineObject {
public:
    virtual ~cOfflineObject() {}
    // The record with this name and kind of the first camera file that has it; the second adds a suffix to the name.
    // This game (camera/camfile): the two files to search are arguments.
    void* find(const char* name, void** file, void** fallback, int kind);
    void* findOfNode(const char* name, const char* suffix, void** file, void** fallback, int kind);
};
// Descriptive names. An enum, as retail copies the member out of its order among the ints (it doesn't alias with them)
// and compares it as signed.
enum tCamShotKind {
    CAM_SHOT_KIND_NONE = -1
};
// Descriptive names: whether parts of a shot are set. An enum, as the stores to these move across those to ints in
// retail (func_0016E900). 0x54 has the same type: its store stays in order with that of 0x30 in func_00174D28.
enum tCamShotValue {
    CAMSHOTVALUE_0,
    CAMSHOTVALUE_1
};
// Where and how a camera looks (unnamed, 0x58 bytes).
struct tCamShot {
    /* 0x00 */ t3Vector Position;
    /* 0x0C */ float Yaw;
    /* 0x10 */ float Pitch;
    /* 0x14 */ float Roll;
    /* 0x18 */ float FieldOfView;
    /* 0x1C */ float NearPlane;
    /* 0x20 */ float LastPicture;
    /* 0x24 */ t3Vector TargetDirection;
    /* 0x30 */ tCamShotValue HasTargetDirection; // whether 0x24 is set
    /* 0x34 */ tCamShotValue Unknown34;
    /* 0x38 */ tCamShotValue HasPositionSmoothing; // whether 0x3C is set
    /* 0x3C */ tCamShotKind PositionSmoothing;
    /* 0x40 */ tCamShotValue HasPositionDivisor; // whether 0x44 is set
    /* 0x44 */ float PositionDivisor; // the part of the way it moves each frame, as a divisor (L_PostDamp_Seek)
    /* 0x48 */ float TurnFrames;
    /* 0x4C */ float PlaceYaw;
    /* 0x50 */ float PlacePitch;
    /* 0x54 */ tCamShotValue Restart;

    tCamShot()
    {
        Yaw = 0.0f;
        Pitch = 0.0f;
        Roll = 0.0f;
        FieldOfView = 1.6f;
        NearPlane = 100.0f;
        LastPicture = 0.0f;
        HasTargetDirection = CAMSHOTVALUE_0;
        Restart = CAMSHOTVALUE_0;
        Position = t3Vector(0.0f, 0.0f, 0.0f);
    }
    // Retail makes a copy with the assignment's order of loads and stores (the statics of blendCameras).
    tCamShot(const tCamShot& shot) { *this = shot; }
};
// What a camera can follow (unnamed): a rider and a position.
struct tCamTarget {
    tCamTarget() : Boarder(0), Direction(0.0f, 0.0f, 0.0f) {}

    void followRider(int restart); // this game's func_00173270

    /* 0x00 */ cBoarder* Boarder;
    /* 0x04 */ float Speed; // descriptive names
    /* 0x08 */ t3Vector Direction; // of length 1, or 0
    /* 0x14 */ t3Vector Position;
};
// The second part of a camera's data, at 0x120 of it (unnamed).
// Descriptive name: what a camera's look half holds; func_00175450 copies the whole of it.
struct tCamLookValues {
    /* 0x00 */ int LooksAtTarget; // whether it looks at a target; the three angles below are the camera's own if not
    /* 0x04 */ int Target; // descriptive name: an index into the targets
    /* 0x08 */ t3vect Offset; // added to the point it looks at
    /* 0x14 */ float Yaw; // added to the shot's three angles
    /* 0x18 */ float Pitch;
    /* 0x1C */ float Roll;
    /* 0x20 */ float FieldOfView; // the shot's Pitch
    /* 0x24 */ float TurnFrames; // the shot's Unknown48, at least 1
    /* 0x28 */ float LeanDivisor; // divides the angle the camera leans by
    /* 0x2C */ tCamShotValue LeansWithRider; // whether the camera leans with the rider
    /* 0x30 */ tCamShotValue LooksAtBone;
    /* 0x34 */ int Bone; // descriptive name: the rider's bone it looks at, or -1 for his root, or -2 for his position
    /* 0x38 */ tCamShotValue ZoomsWithDistance; // whether FieldOfView depends on the distance
    /* 0x3C */ float ZoomDistance;
    /* 0x40 */ tCamShotValue LooksBack; // whether it looks the other way
};

// The second part of a camera's data, at 0x120 of it (unnamed).
struct tCamLook {
    void aimShot(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5);
    void setAngles(float x, float y, float z, float value); // SSX Tricky's func_001730C0

    /* 0x00 */ tCamLookValues OwnValues;
    /* 0x44 */ tCamLookValues* Values;
};

// Descriptive name: what a camera's position half holds; func_00175450 copies the whole of it.
struct tCamDataValues {
    /* 0x000 */ tCamShotValue FollowsTarget; // whether the camera follows a target
    /* 0x004 */ int Target; // which one
    /* 0x008 */ char Unknown008[8]; // L_PreDamp_Average and its box; nothing reads them
    /* 0x010 */ tCamShotValue IsSmooth; // whether it turns smoothly
    /* 0x014 */ float SmoothFrames; // the part of the way it turns each frame, as a divisor
    /* 0x018 */ tCamShotValue HasPositionSmoothing;
    /* 0x01C */ tCamShotKind PositionSmoothing; // the shot's 0x3C, when 0x18 is set
    /* 0x020 */ tCamShotValue HasPositionDivisor;
    /* 0x024 */ float PositionDivisor; // the shot's 0x44, when 0x20 is set
    /* 0x028 */ tCamShotValue FollowsBone; // whether it is the place of the bone it follows
    /* 0x02C */ int Bone; // the bone of the rider; -1 and -2 for other places of him
    /* 0x030 */ int StageArea; // the stage area the position is relative to (func_001777D0's which), 0 for none
    /* 0x034 */ char Unknown034[4]; // 8 in SSX Tricky: every member from here on is 4 lower in this game, and
                                    // those below keep names and notes with Tricky's offsets
    /* 0x038 */ float X; // the position: x
    /* 0x03C */ char Unknown040[0x28];
    /* 0x064 */ float Y; // y
    /* 0x068 */ char Unknown06C[0x28];
    /* 0x090 */ float Z; // z
    /* 0x094 */ char Unknown098[0x20];
    /* 0x0B4 */ float ShakeTime; // the seconds left of a shake
    /* 0x0B8 */ char Unknown0BC[8];
    /* 0x0C4 */ float ShakeStrength; // how strong it is
    /* 0x0C8 */ tCamShotValue StaysBehind; // whether the camera stays behind the position
    /* 0x0CC */ float Distance; // how far
    /* 0x0D0 */ float BoostDistance; // how much farther, times the rider's BoostWarp
    /* 0x0D4 */ tCamShotValue TurnsWithTarget; // whether it turns with the target's direction
    /* 0x0D8 */ tCamShotValue TurnsWithBone; // whether it turns with the bone
    /* 0x0DC */ float Yaw; // the turn about z
    /* 0x0E0 */ tCamShotValue MirrorsForGoofy;
    /* 0x0E4 */ char Unknown0E4[0x14];
    /* 0x0F8 */ tCamShotValue TipsWithTarget; // whether it takes the slope of the target's direction
    /* 0x0FC */ tCamShotValue TipsWithBone; // whether it takes the bone's
    /* 0x100 */ float Pitch; // the turn about x
    /* 0x104 */ char Unknown104[4];
    /* 0x108 */ tCamShotValue LimitsPitch; // whether that one has limits
    /* 0x10C */ float MinPitch;
    /* 0x110 */ float MaxPitch;
    /* 0x114 */ float DownhillDivisor; // the divisor of the target's slope when it goes down
    /* 0x118 */ float UphillDivisor; // and up
};

// The first part of a camera's data (unnamed): it reaches its values through the pointer.
struct tCamData {
    void getInput();
    int placeShot(tCamShot* shot, tCamTarget* targets, int arg2); // this game's func_0016E900
    void setPosition(float x, float y, float z); // descriptive name

    /* 0x000 */ tCamDataValues OwnValues;
    /* 0x11C */ tCamDataValues* Values;
};
// The two parts a CamCamera points to (unnamed): func_001786D0 copies them one by one.
struct tCamDataPair : tCamData {
    /* 0x120 */ tCamLook Look;
    /* 0x168 */ float NearPlane;
    /* 0x16C */ float Blur; // between ZNear and Freeze in the .CAM files; nothing reads it
    /* 0x170 */ int StandsStill;
};
// The camera of a name (RTTI name; vtable 0x37F558).
class CamCamera : public cOfflineObject {
public:
    CamCamera(const char* name);
    CamCamera(const char* name, void** file, void** fallback); // this game (camera/camcamera)
    tCamData* getPosition(); // this game's func_0016DDA8
    tCamLook* getLook(); // this game's func_0016DDB8
    void findObjectNode();

    /* 0x4 */ tCamDataPair* Data;
};
// A camera file's record of kind 1 (unnamed): the numbers of the animations, below zero after the last one.
struct tCamAnimationList {
    int Ids[1];
};

// CamAnimation derives from cOfflineObject (RTTI at 0x16DC68). Its vtable is at 0x37EE70.
class CamAnimation : public cOfflineObject {
public:
    CamAnimation() {}
    CamAnimation(const char* name);
    CamAnimation(const char* name, const char* suffix);
    CamAnimation(const char* name, void** file, void** fallback); // this game
    CamAnimation(const char* name, const char* suffix, void** file, void** fallback); // this game
    void start(int rider, bool flag, const t4Vector& position, float value);
    void update();
    bool isDone();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ tBool IsPlaying;
    /* 0x14 */ tBool IsPlaced;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Angle;
};

// A camera path (unnamed): the names of the cameras it goes through.
struct tCamPathData {
    /* 0x000 */ char Names[20][15];
    /* 0x12C */ int Count;
    /* 0x130 */ float Speed; // the speed, unless the path has its own
};
// The camera path of a name (RTTI name; type-info function 0x171388, vtable 0x3814C0).
class CamPath : public cOfflineObject {
public:
    CamPath() {}
    CamPath(const char* name);
    CamPath(const char* name, void** file, void** fallback); // this game
    void start(tCamTarget* targets);
    t3Vector getPosition(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount, float* first, float* last);
    tCamShot getShot(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount);
    tCamShot update(tCamTarget* targets, int* ended);

    /* 0x04 */ int Index;      // the camera it is at
    /* 0x08 */ float Amount;    // how far it is to the next one, 0 to 1
    /* 0x0C */ float LastStep;    // the last step of that
    /* 0x10 */ t3Vector Position; // the position
    /* 0x1C */ float Speed;    // the speed, 0 for the path's own
    /* 0x20 */ int EaseMode;      // whether it speeds up at the start and slows down at the end (0 to 3)
    /* 0x24 */ tCamPathData* Data;
};
// One of a scene's actors (descriptive names). SSX Tricky's is 4 bytes longer.
struct tCamSceneActor {
    /* 0x00 */ char Name[16]; // of its animation
    /* 0x10 */ int IsUsed;    // whether the entry is used
    /* 0x14 */ int Who;       // which rider it is
    /* 0x18 */ bool IsPlaced; // whether the rider is put there first
    /* 0x1C */ t3Vector Position;
    /* 0x28 */ float Angle;
};

// A camera file's record of kind 5 (unnamed).
struct tCamSceneData {
    tCamSceneActor Actors[8];
};

// The camera scene of a name (RTTI name; type-info function 0x1721E8, vtable 0x382180).
class CamScene : public cOfflineObject {
public:
    CamScene() {}
    CamScene(const char* name);
    CamScene(const char* name, void** file, void** fallback); // this game
    // Descriptive names, all of these. Retail works the actor's address out again for each of them, which an accessor
    // with an assertion gives.
    int isUsed(int index)
    {
        ASSERT(Data);
        return Data->Actors[index].IsUsed;
    }
    int getWho(int index)
    {
        ASSERT(Data);
        return Data->Actors[index].Who;
    }
    bool isPlaced(int index)
    {
        ASSERT(Data);
        return Data->Actors[index].IsPlaced;
    }
    const char* getName(int index)
    {
        ASSERT(Data);
        return Data->Actors[index].Name;
    }
    t3Vector getPosition(int index)
    {
        ASSERT(Data);
        return t3Vector(Data->Actors[index].Position.Vector.X, Data->Actors[index].Position.Vector.Y,
                        Data->Actors[index].Position.Vector.Z);
    }
    float getAngle(int index)
    {
        ASSERT(Data);
        return Data->Actors[index].Angle;
    }


    /* 0x4 */ tCamSceneData* Data; // 0x8 in SSX Tricky
};

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
};
// The camera's modes. Descriptive names, after the cameras of kCameraModeNames.
enum {
    kCamMode_ChaseReverse = 1, // looks back while the button is held
    kCamMode_ChaseBoard = 2,
    kCamMode_ChaseEyes = 3, // changeMode leaves it out
    kCamMode_ChaseNear = 4,
    kCamMode_ChaseFar = 5,
    kCamMode_ChaseOver = 6,
    kCamMode_Replay = 7, // the regions with ReplayOnOff work
    kCamMode_ReplayStart = 8,
    kCamMode_ManualTarget = 10,
    kNumCamModes = 13 // ends kCameraModeNames
};

// The camera in each player view (camera/bxcamera), 0xFA0 bytes here; the vtable pointer is at 0xF9C. The camera
// director of that unit and this class are one. Members named after an offset keep SSX Tricky's offsets; the
// comments give this game's. This game has no choice of player (Tricky's Unknown000), no Unknown018, Unknown01C
// pair and one member fewer before the list; its targets are 14 to a list (Tricky: 26) and it keeps 16 shots.
class cBxCamera {
public:
    cBxCamera();
    virtual ~cBxCamera();
    virtual void update(); // a frame
    void setAtStart();
    void reset();
    int getTargetRider(int target);
    cBoarder* getRider();
    void updateTargets();
    void moveView();
    void updateShot(const char* name);
    void updateFade();
    void finishShot(CamCamera& camera);
    void useCameraIfFree(const char* name);
    void useCamera(const char* name);
    void blendCameras(const char* from, const char* to, float amount);
    void blendValues(const char* from, const char* to, float amount, int arg);
    void blendTimed(const char* from, const char* to, float start, float time, float end, int type, int flag, int arg);
    void startPath(const char* name, float value, int arg);
    void stopPath();
    void updatePath();
    void startScript(const char* name); // starts the camera script of the name
    void setScript(const char* name);
    void updateScript();
    void startScene(tCamDirectorCue* cue);
    void stopScene();
    void updateScene();
    void changeMode();
    void setMode(int mode);
    void setReverseView(int back);
    const tCamShot* getShot();
    int isWaiting();
    int getMode();

    /* 0x000 */ int Restart;
    /* 0x004 */ int RestartTwice;
    /* 0x008 */ int StillFrames;
    /* 0x00C */ float SinceLanding;
    /* 0x010 */ int PreviousMode;
    /* 0x014 */ float WipeoutAmount;
    /* 0x018 */ char Name[16];
    /* 0x028 */ tBool IsScripted;
    /* 0x02C */ int KeepsCamera;
    /* 0x030 */ int IsWaiting;
    /* 0x034 */ int IsHolding;
    /* 0x038 */ int NumCallers;
    /* 0x03C */ tCamProgress Script;
    /* 0x054 */ tCamProgress Callers[16]; // the ones to return to; NumCallers is their count
    /* 0x1D4 */ int IsOnPath;
    /* 0x1D8 */ CamPath Path;
    /* 0x200 */ int HasScene;
    /* 0x204 */ CamScene Scene;
    /* 0x20C */ int Unknown21C;
    /* 0x210 */ CamAnimation Resources[8];
    /* 0x410 */ int HasUnusedValue;
    /* 0x414 */ float UnusedValue;
    /* 0x418 */ int Mode;
    /* 0x41C */ tCamShot Shot;
    /* 0x474 */ tCamShot WantedShot;
    /* 0x4CC */ tCamShot LastWantedShots[16]; // this game
    /* 0xA4C */ tCamTarget Targets[14];
    /* 0xC0C */ tCamTarget LastTargets[14];
    /* 0xDCC */ tCamTarget ViewTargets[14];
    /* 0xF8C */ int HasTargets;
    /* 0xF90 */ int LeansFully;
    /* 0xF94 */ int IgnoresRegions;
    /* 0xF98 */ int IsBlocked;
    /* 0xF9C */ // vtable pointer
};

// The camera's functions that the rider and AI code calls by name.
extern "C" {
void restartView(cBxCamera* camera);
int isScriptPlaying(cBxCamera* camera);
extern "C" void stopScript(cBxCamera* camera);
void setCameraRider(cBxCamera* camera, cBoarder* rider);
void holdPicture();
}

#endif /* CAMERA_CAMERA_H */
