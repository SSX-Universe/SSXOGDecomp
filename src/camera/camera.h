// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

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
    void* func_0016E518(const char* name, int kind);
    void* func_0016E588(const char* name, const char* suffix, int kind);
    // This game (_Unknown/tu_00160688): the two files to search are arguments.
    void* func_00160AA0(const char* name, void** file, void** fallback, int kind);
    void* func_00160B08(const char* name, const char* suffix, void** file, void** fallback, int kind);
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
    /* 0x00 */ t3Vector Unknown00;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ t3Vector Unknown24;
    /* 0x30 */ tCamShotValue Unknown30; // whether 0x24 is set
    /* 0x34 */ tCamShotValue Unknown34;
    /* 0x38 */ tCamShotValue Unknown38; // whether 0x3C is set
    /* 0x3C */ tCamShotKind Unknown3C;
    /* 0x40 */ tCamShotValue Unknown40; // whether 0x44 is set
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ tCamShotValue Unknown54;

    tCamShot()
    {
        Unknown0C = 0.0f;
        Unknown10 = 0.0f;
        Unknown14 = 0.0f;
        Unknown18 = 1.6f;
        Unknown1C = 100.0f;
        Unknown20 = 0.0f;
        Unknown30 = CAMSHOTVALUE_0;
        Unknown54 = CAMSHOTVALUE_0;
        Unknown00 = t3Vector(0.0f, 0.0f, 0.0f);
    }
};
// What a camera can follow (unnamed): a rider and a position.
struct tCamTarget {
    tCamTarget() : Boarder(0), Direction(0.0f, 0.0f, 0.0f) {}

    void func_001731F8();
    void func_00173270(int restart);
    void func_0015AA48(int restart); // this game's func_00173270

    /* 0x00 */ cBoarder* Boarder;
    /* 0x04 */ float Speed; // descriptive names
    /* 0x08 */ t3Vector Direction; // of length 1, or 0
    /* 0x14 */ t3Vector Position;
};
// The second part of a camera's data, at 0x120 of it (unnamed).
// Descriptive name: what a camera's look half holds; func_00175450 copies the whole of it.
struct tCamLookValues {
    /* 0x00 */ int Unknown00; // whether it looks at a target; the three angles below are the camera's own if not
    /* 0x04 */ int Target; // descriptive name: an index into the targets
    /* 0x08 */ t3vect Unknown08; // added to the point it looks at
    /* 0x14 */ float Unknown14; // added to the shot's three angles
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20; // the shot's Unknown18
    /* 0x24 */ float Unknown24; // the shot's Unknown48, at least 1
    /* 0x28 */ float Unknown28; // divides the angle the camera leans by
    /* 0x2C */ int Unknown2C; // whether the camera leans with the rider
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Bone; // descriptive name: the rider's bone it looks at, or -1 for his root, or -2 for his position
    /* 0x38 */ int Unknown38; // whether Unknown20 depends on the distance
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ int Unknown40; // whether it looks the other way
};

// The second part of a camera's data, at 0x120 of it (unnamed).
struct tCamLook {
    void func_00163F68(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5);
    void func_00164B00(float x, float y, float z, float value); // SSX Tricky's func_001730C0
    void func_001730D8();

    /* 0x00 */ tCamLookValues Unknown00;
    /* 0x44 */ tCamLookValues* Unknown44;
};

// Descriptive name: what a camera's position half holds; func_00175450 copies the whole of it.
struct tCamDataValues {
    /* 0x000 */ int Unknown000; // whether the camera follows a target
    /* 0x004 */ int Unknown004; // which one
    /* 0x008 */ char Unknown008[8];
    /* 0x010 */ int Unknown010; // whether it turns smoothly
    /* 0x014 */ float Unknown014; // the part of the way it turns each frame, as a divisor
    /* 0x018 */ int Unknown018;
    /* 0x01C */ tCamShotKind Unknown01C; // the shot's 0x3C, when 0x18 is set
    /* 0x020 */ int Unknown020;
    /* 0x024 */ float Unknown024; // the shot's 0x44, when 0x20 is set
    /* 0x028 */ int Unknown028; // whether it is the place of the bone it follows
    /* 0x02C */ int Unknown02C; // the bone of the rider; -1 and -2 for other places of him
    /* 0x030 */ int Unknown030; // the stage area the position is relative to (func_001777D0's which), 0 for none
    /* 0x034 */ char Unknown034[4]; // 8 in SSX Tricky: every member from here on is 4 lower in this game, and
                                    // those below keep names and notes with Tricky's offsets
    /* 0x038 */ float Unknown03C; // the position: x
    /* 0x03C */ char Unknown040[0x28];
    /* 0x064 */ float Unknown068; // y
    /* 0x068 */ char Unknown06C[0x28];
    /* 0x090 */ float Unknown094; // z
    /* 0x094 */ char Unknown098[0x20];
    /* 0x0B4 */ float Unknown0B8; // the seconds left of a shake
    /* 0x0B8 */ char Unknown0BC[8];
    /* 0x0C4 */ float Unknown0C4; // how strong it is
    /* 0x0C8 */ int Unknown0C8; // whether the camera stays behind the position
    /* 0x0CC */ float Unknown0CC; // how far
    /* 0x0D0 */ float Unknown0D0; // how much farther, times the rider's Unknown130
    /* 0x0D4 */ int Unknown0D4; // whether it turns with the target's direction
    /* 0x0D8 */ int Unknown0D8; // whether it turns with the bone
    /* 0x0DC */ float Unknown0DC; // the turn about z
    /* 0x0E0 */ int Unknown0E0;
    /* 0x0E4 */ char Unknown0E4[0x14];
    /* 0x0F8 */ int Unknown0F8; // whether it takes the slope of the target's direction
    /* 0x0FC */ int Unknown0FC; // whether it takes the bone's
    /* 0x100 */ float Unknown100; // the turn about x
    /* 0x104 */ char Unknown104[4];
    /* 0x108 */ int Unknown108; // whether that one has limits
    /* 0x10C */ float Unknown10C;
    /* 0x110 */ float Unknown110;
    /* 0x114 */ float Unknown114; // the divisor of the target's slope when it goes down
    /* 0x118 */ float Unknown118; // and up
};

// The first part of a camera's data (unnamed): it reaches its values through the pointer.
struct tCamData {
    void func_0016E8F0(float first, float second);
    void func_001703A0(float x, float y, float z);
    void func_001703B8();
    int func_0016E900(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3);
    int func_00160D98(tCamShot* shot, tCamTarget* targets, int arg2); // this game's func_0016E900

    /* 0x000 */ tCamDataValues Unknown000;
    /* 0x11C */ tCamDataValues* Unknown11C;
};
// The two parts a CamCamera points to (unnamed): func_001786D0 copies them one by one.
struct tCamDataPair : tCamData {
    /* 0x120 */ tCamLook Unknown120;
    /* 0x168 */ float Unknown168;
    /* 0x16C */ char Unknown16C[4];
    /* 0x170 */ int Unknown170;
};
// The camera of a name (RTTI name; vtable 0x37F558).
class CamCamera : public cOfflineObject {
public:
    CamCamera(const char* name);
    CamCamera(const char* name, void** file, void** fallback); // this game (_Unknown/tu_00160530)
    tCamData* func_00160570(); // this game's func_0016DDA8
    tCamLook* func_00160580(); // this game's func_0016DDB8
    tCamData* func_0016DDA8();
    tCamLook* func_0016DDB8();
    void func_0016DDD0();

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
    void func_00160260(int rider, bool flag, const t4Vector& position, float value);
    void func_001602F0();
    bool func_001603D8();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
};

// A camera path (unnamed): the names of the cameras it goes through.
struct tCamPathData {
    /* 0x000 */ char Names[20][15];
    /* 0x12C */ int Count;
    /* 0x130 */ float Unknown130; // the speed, unless the path has its own
};
// The camera path of a name (RTTI name; type-info function 0x171388, vtable 0x3814C0).
class CamPath : public cOfflineObject {
public:
    CamPath() {}
    CamPath(const char* name);
    CamPath(const char* name, void** file, void** fallback); // this game
    void func_00162558(tCamTarget* targets);
    t3Vector func_00162648(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount, float* first, float* last);
    tCamShot func_00162938(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount);
    tCamShot func_00162CD0(tCamTarget* targets, int* ended);

    /* 0x04 */ int Unknown04;      // the camera it is at
    /* 0x08 */ float Unknown08;    // how far it is to the next one, 0 to 1
    /* 0x0C */ float Unknown0C;    // the last step of that
    /* 0x10 */ t3Vector Unknown10; // the position
    /* 0x1C */ float Unknown1C;    // the speed, 0 for the path's own
    /* 0x20 */ int Unknown20;      // whether it speeds up at the start and slows down at the end (0 to 3)
    /* 0x24 */ tCamPathData* Data;
};
// One of the riders a camera scene places (descriptive name).
struct tCamSceneActor {
    /* 0x00 */ char Name[16]; // of its animation
    /* 0x10 */ int Unknown10; // whether the entry is used
    /* 0x14 */ int Who; // descriptive name: which rider it is
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C; // the stage area its position is relative to (func_001777D0's which), 0 for none
    /* 0x20 */ t3vect Position;
    /* 0x2C */ float Angle;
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
    int func_00172100(int index, t4Vector* position, float* angle);

    /* 0x4 */ tCamSceneData* Data; // 0x8 in SSX Tricky
};

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
};
// The camera in each player view (_Unknown/tu_0015AA48), 0xFA0 bytes here; the vtable pointer is at 0xF9C. The camera
// director of that unit and this class are one. Members named after an offset keep SSX Tricky's offsets; the
// comments give this game's. This game has no choice of player (Tricky's Unknown000), no Unknown018, Unknown01C
// pair and one member fewer before the list; its targets are 14 to a list (Tricky: 26) and it keeps 16 shots.
class cBxCamera {
public:
    cBxCamera();
    virtual ~cBxCamera();
    virtual void func_0015EBE8(); // a frame
    void func_0015B910();
    void func_0015B980();
    int func_0015BCA8(int target);
    cBoarder* func_0015BD28();
    void func_0015BD30();
    void func_0015BF40();
    void func_0015C650(const char* name);
    void func_0015C8C0();
    void func_0015C990(CamCamera& camera);
    void func_0015C9A8(const char* name);
    void func_0015C9D0(const char* name);
    void func_0015CA68(const char* from, const char* to, float amount);
    void func_0015D0C0(const char* from, const char* to, int arg, float amount);
    void func_0015D600(const char* from, const char* to, float start, float time, float end, int type, int flag, int arg);
    void func_0015D7B8(const char* name, float value, int arg);
    void func_0015D890();
    void func_0015D8D0();
    void func_0015DA00(const char* name); // starts the camera script of the name
    void func_0015DA98(const char* name);
    void func_0015DB48();
    void func_0015E500(tCamDirectorCue* cue);
    void func_0015EA60();
    void func_0015EB90();
    void func_0015F100();
    void func_0015F150(int mode);
    void func_0015F170(int back);
    const tCamShot* func_0015BBD8();
    int func_0015F250();
    int func_0015F270();

    /* 0x000 */ int Unknown004;
    /* 0x004 */ int Unknown008;
    /* 0x008 */ int Unknown00C;
    /* 0x00C */ float Unknown010;
    /* 0x010 */ int PreviousMode;
    /* 0x014 */ float Unknown020;
    /* 0x018 */ char Name[16];
    /* 0x028 */ int Unknown034;
    /* 0x02C */ int Unknown038;
    /* 0x030 */ int Unknown03C;
    /* 0x034 */ int Unknown040;
    /* 0x038 */ int Unknown048;
    /* 0x03C */ tCamProgress Unknown04C;
    /* 0x054 */ tCamProgress Unknown064[16]; // the ones to return to; Unknown048 is their count
    /* 0x1D4 */ int Unknown1E4;
    /* 0x1D8 */ CamPath Unknown1E8;
    /* 0x200 */ int Unknown210;
    /* 0x204 */ CamScene Unknown214;
    /* 0x20C */ int Unknown21C;
    /* 0x210 */ CamAnimation Resources[8];
    /* 0x410 */ int Unknown420;
    /* 0x414 */ float Unknown424;
    /* 0x418 */ int Mode;
    /* 0x41C */ tCamShot Unknown42C;
    /* 0x474 */ tCamShot Unknown484;
    /* 0x4CC */ tCamShot Unknown4CC[16]; // this game
    /* 0xA4C */ tCamTarget Unknown4E8[14];
    /* 0xC0C */ tCamTarget Unknown828[14];
    /* 0xDCC */ tCamTarget UnknownB68[14];
    /* 0xF8C */ int UnknownEA8;
    /* 0xF90 */ int UnknownEAC;
    /* 0xF94 */ int UnknownEB0;
    /* 0xF98 */ int UnknownEB4;
    /* 0xF9C */ // vtable pointer
};

// The camera's functions that the rider and AI code calls by name.
extern "C" {
void func_0015F258(cBxCamera* camera);
int func_0015DA60(cBxCamera* camera);
void func_0015DAC8(cBxCamera* camera);
void func_0015BBE0(cBxCamera* camera, cBoarder* rider);
void func_0015C980();
}

#endif /* CAMERA_CAMERA_H */
