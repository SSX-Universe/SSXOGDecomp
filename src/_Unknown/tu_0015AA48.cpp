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

extern cBXAudio* D_002C56E8;
extern "C" float fabsf(float);
extern cPathSys D_0028ACF8;
extern cBxCamera D_0027FEA0; // the replay camera
extern cBxCamera D_0027ECC0; // the file's own camera
extern tAIUnknownTable D_0027A598;
extern void* D_002C4728; // the loaded camera files: the track's and the common one
extern void* D_002C4730;
extern int D_002C473C; // whether the replay camera is the only one
extern int D_002C46B4;
extern int D_002C46B8;
extern float D_002C46BC;
extern float D_002C46C0;

// The C library's string functions under the names retail's symbols have.
extern "C" char* libc__strcpy_newlib_(char* out, const char* text);
extern "C" int libc__strcmp(const char* a, const char* b);

float func_0015BEC0(float angle, float centre);
float func_001624F8(float from, float to, float fromSlope, float toSlope, float amount);
void func_0015F278(void* camera, int value);
// The riders a scene is about: the followed one, the other player and the ones placed before and after.
extern "C" void func_0015E1C8(int* first, int* second, int* before, int* after);
// Keeps the position within the distance of the aim (tu_00160D98).
extern "C" void func_00161B68(t3Vector* position, t3Vector aim, float distance);
static inline t3Vector divided(const t3Vector& v, float by)
{
    return t3Vector(v.Vector.X / by, v.Vector.Y / by, v.Vector.Z / by);
}

// An animation player as func_0015EA60 sees it: its vtable pointer is at 0x3D4.
class tCamAnimPlayerView {
public:
    char Unknown000[0x3D4];
    virtual ~tCamAnimPlayerView();
    virtual void func_0015EE30(); // descriptive: resets it
};
// The number of riders of the race, through the settings object.
static inline int& raceCount(tAIUnknownTable& table)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(&table) + 0x1278);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015AA48__10tCamTargeti);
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
                    float newHeading = heading + func_0015BEC0(wayHeading, heading) / 10.0f;
                    float newPitch = pitch + func_0015BEC0(wayPitch, pitch) / 10.0f;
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

INCLUDE_ASM("_Unknown/tu_0015AA48", __9cBxCamera);
#ifdef SKIP_ASM
// 95.99%: checked against the assembly; the behaviour is the same; the order of some stores of zero differs.
cBxCamera::cBxCamera()
{
    D_002C46B4 = 0;
    D_002C46B8 = 0;
    D_002C46BC = 0.0f;
    D_002C46C0 = 0.0f;
    func_0015B980();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015B910__9cBxCamera);
#ifdef SKIP_ASM
// Puts the view at the start of the course's first event path.
void cBxCamera::func_0015B910()
{
    Unknown42C.Unknown00 = t4Vector(D_0028ACF8.func_0019C4D0()->Start, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015B980__9cBxCamera);
#ifdef SKIP_ASM
// Resets the camera.
void cBxCamera::func_0015B980()
{
    func_0015F150(4);
    Unknown020 = 0.0f;
    Unknown004 = 1;
    Unknown008 = 1;
    PreviousMode = 4;
    Unknown00C = 0;
    UnknownEA8 = 0;
    UnknownEB0 = 0;
    Unknown034 = 0;
    Unknown038 = 0;
    Unknown03C = 0;
    Unknown1E4 = 0;
    Unknown210 = 0;
    Unknown420 = 0;
    UnknownEB4 = 0;
    Unknown048 = 0;
    UnknownEAC = 0;
    Unknown42C.Unknown00.Vector.X = 0.0f;
    Unknown42C.Unknown00.Vector.Y = 0.0f;
    Unknown42C.Unknown00.Vector.Z = 0.0f;
    Unknown42C.Unknown0C = 0.0f;
    Unknown42C.Unknown14 = 0.0f;
    Unknown42C.Unknown10 = 0.0f;
    Unknown42C.Unknown18 = 1.5f;
    Unknown42C.Unknown4C = 0.0f;
    Unknown42C.Unknown50 = 0.0f;
    Unknown484 = Unknown42C;
    for (int i = 0; i < 16; i++) {
        Unknown4CC[i] = Unknown42C;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBB0__FPc);
#ifdef SKIP_ASM
// 52.40%: checked against the assembly; the behaviour is the same; retail keeps the flag and the address in other
// registers.
char* func_0015BBB0(char* camera)
{
    while (D_002C473C) {
        if (camera == reinterpret_cast<char*>(&D_0027FEA0)) {
            break;
        }
        camera = reinterpret_cast<char*>(&D_0027FEA0);
    }
    return camera + 0x41C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBD8__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::func_0015BBD8()
{
    return &Unknown42C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBE0);
#ifdef SKIP_ASM
// 93.90%: checked against the assembly; the behaviour is the same; the loop's counter is stepped another way.
// Makes the rider the camera's first target and the others the targets after it.
extern "C" void func_0015BBE0(cBxCamera* camera, cBoarder* rider)
{
    if (camera != &D_0027FEA0) {
        func_0015BBE0(&D_0027FEA0, rider);
    }
    camera->Unknown4E8[0].Boarder = rider;
    int count = 0;
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        if (D_002852F8.getGame()->func_00189B78(i) != camera->Unknown4E8[0].Boarder) {
            count++;
            camera->Unknown4E8[count].Boarder = D_002852F8.getGame()->func_00189B78(i);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BCA8__9cBxCamerai);
#ifdef SKIP_ASM
// The index of a target's rider.
int cBxCamera::func_0015BCA8(int target)
{
    const tCamTarget& entry = Unknown4E8[target]; // looked up once, before the search: the match needs it
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        if (entry.Boarder == D_002852F8.getGame()->func_00189B78(i)) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BD28__9cBxCamera);
#ifdef SKIP_ASM
cBoarder* cBxCamera::func_0015BD28()
{
    return Unknown4E8[0].Boarder;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BD30__9cBxCamera);
#ifdef SKIP_ASM
// 91.39%: checked against the assembly; the behaviour is the same; retail copies a vector through the stack.
// Keeps the targets of the last frame and brings them up to date.
void cBxCamera::func_0015BD30()
{
    int i;
    for (i = 0; i < 14; i++) {
        Unknown828[i] = Unknown4E8[i];
    }
    UnknownEA8 = 1;
    for (i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        Unknown4E8[i].func_0015AA48(Unknown004);
    }
    if (Unknown4E8[0].Boarder) {
        Unknown4E8[8].Boarder = Unknown4E8[0].Boarder;
        Unknown4E8[8].Position = *reinterpret_cast<t3Vector*>(reinterpret_cast<char*>(Unknown4E8[0].Boarder) + 0x8310);
    }
    if (Unknown00C < 2) {
        for (i = 0; i < 14; i++) {
            UnknownB68[i] = Unknown4E8[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BEC0__Fff);
#ifdef SKIP_ASM
// The angle from centre to angle, between -pi and pi.
float func_0015BEC0(float angle, float centre)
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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BF40__9cBxCamera);
#ifdef SKIP_ASM
// 94.86%: checked against the assembly; the behaviour is the same; registers differ, retail keeps a member in a
// register where ours loads it again.
// Moves the view (Unknown42C) towards where the camera wants it (Unknown484), or puts it there, and keeps the views
// of the last 16 frames.
void cBxCamera::func_0015BF40()
{
    t3Vector target = Unknown484.Unknown00;
    Unknown42C.Unknown34 = CAMSHOTVALUE_0;
    if (!Unknown004 && !Unknown484.Unknown54) {
        if (Unknown484.Unknown38 && Unknown484.Unknown3C > 0) {
            int count = Unknown484.Unknown3C;
            for (int i = 0; i < count; i++) {
                target += Unknown4CC[i].Unknown00;
            }
            target *= 1.0f / (count + 1);
        }
        float frames = Unknown484.Unknown48;
        if (frames < 50.0f && Unknown020 > 0.0f) {
            frames = Unknown020 * 20.0f + 10.0f;
        }
        float divisor = 1.0f;
        if (Unknown484.Unknown40 && Unknown484.Unknown44 != 0.0f) {
            divisor = Unknown484.Unknown44;
        }
        Unknown42C.Unknown00 += divided(target - Unknown42C.Unknown00, divisor);
        if (Unknown484.Unknown30) {
            if (Unknown020 > 0.0f) {
                func_00161B68(&Unknown42C.Unknown00, Unknown484.Unknown24, 50.0f);
            }
            if (func_0015BEC0(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = func_0015BEC0(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = func_0015BEC0(3.1415927f, Unknown484.Unknown10);
            }
        }
        Unknown42C.Unknown0C += func_0015BEC0(Unknown484.Unknown0C, Unknown42C.Unknown0C) / frames;
        Unknown42C.Unknown10 += func_0015BEC0(Unknown484.Unknown10, Unknown42C.Unknown10) / frames;
        Unknown42C.Unknown14 += func_0015BEC0(Unknown484.Unknown14, Unknown42C.Unknown14) / 25.0f;
        Unknown42C.Unknown18 += (Unknown484.Unknown18 - Unknown42C.Unknown18) / frames;
    } else {
        Unknown484.Unknown54 = CAMSHOTVALUE_0;
        if (Unknown484.Unknown30) {
            if (func_0015BEC0(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = func_0015BEC0(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = func_0015BEC0(3.1415927f, Unknown484.Unknown10);
            }
        }
        Unknown42C = Unknown484;
        if (Unknown484.Unknown30 && Unknown020 > 0.0f) {
            func_00161B68(&Unknown42C.Unknown00, Unknown484.Unknown24, 50.0f);
        }
        for (int i = 0; i < 16; i++) {
            Unknown4CC[i] = Unknown484;
        }
        Unknown010 = 500.0f;
    }
    if (!Unknown008) {
        Unknown004 = 0;
    }
    Unknown008 = 0;
    for (int i = 14; i >= 0; i--) {
        Unknown4CC[i + 1] = Unknown4CC[i];
    }
    Unknown4CC[0] = Unknown484;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C650__9cBxCameraPCc);
#ifdef SKIP_ASM
// 81.15%: checked against the assembly; the behaviour is the same; the order of a shot's copy and of the blend
// differs.
// Works out where a camera wants the view and moves the view.
void cBxCamera::func_0015C650(const char* name)
{
    CamCamera camera(name, &D_002C4728, &D_002C4730);
    if (!Unknown004) {
        tCamShot before = Unknown484;
        UnknownEB4 = camera.func_00160570()->func_00160D98(&Unknown484, UnknownB68, Unknown004);
        Unknown484.Unknown00 = before.Unknown00 + (Unknown484.Unknown00 - before.Unknown00) * (1.0f - Unknown020);
    } else {
        camera.func_00160570()->func_00160D98(&Unknown484, UnknownB68, Unknown004);
    }
    switch (Mode) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        camera.func_00160580()->func_00163F68(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1);
        break;
    default:
        camera.func_00160580()->func_00163F68(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0);
        break;
    }
    func_0015BF40();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C8C0__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_0015C8C0()
{
    if (D_002C46B8) {
        Unknown42C.Unknown20 = func_001624F8(0.7f, 0.0f, 1.6f, 0.0f, D_002C46BC / 0.6f);
        if (Unknown42C.Unknown20 > 0.99f) {
            Unknown42C.Unknown20 = 0.99f;
        }
        D_002C46BC += 1.0f / 60.0f;
        if (D_002C46BC >= 0.6f) {
            D_002C46B8 = 0;
        }
    } else {
        Unknown42C.Unknown20 = 0.0f;
    }
    if (D_002C46B4 > 0) {
        D_002C46B4--;
        Unknown42C.Unknown20 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C970__Fv);
#ifdef SKIP_ASM
void func_0015C970()
{
    D_002C46BC = 0.0f;
    D_002C46B8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C980);
#ifdef SKIP_ASM
extern "C" void func_0015C980()
{
    D_002C46B4 = 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C990__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::func_0015C990(CamCamera& camera)
{
    Unknown42C.Unknown1C = camera.Data->Unknown168;
    func_0015C8C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9A8__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_0015C9A8(const char* name)
{
    if (!Unknown034 && !Unknown1E4) {
        func_0015C9D0(name);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9D0__9cBxCameraPCc);
#ifdef SKIP_ASM
// Cuts to the camera of the name.
void cBxCamera::func_0015C9D0(const char* name)
{
    libc__strcpy_newlib_(Name, name);
    CamCamera camera(name, &D_002C4728, &D_002C4730);
    if (camera.Data->Unknown170) {
        Unknown00C++;
        if (Unknown00C >= 3) {
            Unknown00C = 2;
        }
    } else {
        Unknown00C = 0;
    }
    func_0015C650(name);
    func_0015C990(camera);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015CA68__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
// 85.10%: checked against the assembly; the behaviour is the same; the order of the shots' copies and registers
// differ.
// Moves the view from one camera to another; amount goes from 0 to 1. 
void cBxCamera::func_0015CA68(const char* from, const char* to, float amount)
{
    static tCamShot first = Unknown484;
    static tCamShot second = Unknown484;
    int restart = 0;
    if (amount < 0.0001f) {
        first = Unknown484;
        second = Unknown484;
        restart = 1;
    }
    CamCamera firstCamera(from, &D_002C4728, &D_002C4730);
    firstCamera.func_00160570()->func_00160D98(&first, UnknownB68, Unknown004);
    firstCamera.func_00160580()->func_00163F68(&first, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0);
    CamCamera secondCamera(to, &D_002C4728, &D_002C4730);
    secondCamera.func_00160570()->func_00160D98(&second, UnknownB68, restart);
    secondCamera.func_00160580()->func_00163F68(&second, UnknownB68, restart, &Unknown010, UnknownEAC, 0);
    if (0.99999f < amount) {
        Unknown484 = second;
    }
    Unknown484.Unknown00 = (second.Unknown00 - first.Unknown00) * amount + first.Unknown00;
    Unknown484.Unknown0C = first.Unknown0C + func_0015BEC0(second.Unknown0C, first.Unknown0C) * amount;
    Unknown484.Unknown10 = first.Unknown10 + func_0015BEC0(second.Unknown10, first.Unknown10) * amount;
    Unknown484.Unknown14 = first.Unknown14 + func_0015BEC0(second.Unknown14, first.Unknown14) * amount;
    Unknown484.Unknown18 = first.Unknown18 + (second.Unknown18 - first.Unknown18) * amount;
    Unknown484.Unknown30 = CAMSHOTVALUE_0;
    func_0015BF40();
    func_0015C990(firstCamera);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D0C0__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
void cBxCamera::func_0015D0C0(const char* from, const char* to, int arg, float amount)
{
    CamCamera first(from, &D_002C4728, &D_002C4730);
    CamCamera second(to, &D_002C4728, &D_002C4730);
    CamCamera blend("replay cam", &D_002C4728, &D_002C4730);
    tCamData* firstData = first.func_00160570();
    tCamData* secondData = second.func_00160570();
    tCamData* data = blend.func_00160570();
    tCamLook* look = blend.func_00160580();

    *data->Unknown11C = *firstData->Unknown11C;
    *look->Unknown44 = *first.func_00160580()->Unknown44;

    float turn = func_0015BEC0(secondData->Unknown11C->Unknown0DC, firstData->Unknown11C->Unknown0DC);
    if (arg) {
        if (turn < 0.0f) {
            turn += 6.2831855f;
        } else {
            turn += -6.2831855f;
        }
    }
    turn = firstData->Unknown11C->Unknown0DC + turn * amount;
    data->Unknown11C->Unknown0DC = turn;
    float angle = firstData->Unknown11C->Unknown100;
    data->Unknown11C->Unknown100 = angle + func_0015BEC0(secondData->Unknown11C->Unknown100, angle) * amount;
    data->Unknown11C->Unknown0CC =
        firstData->Unknown11C->Unknown0CC +
        (secondData->Unknown11C->Unknown0CC - firstData->Unknown11C->Unknown0CC) * amount;

    tCamShot shot;
    data->func_00160D98(&Unknown484, UnknownB68, Unknown004);
    look->func_00163F68(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0);
    shot = Unknown484;
    second.func_00160580()->func_00163F68(&shot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0);
    Unknown484.Unknown0C += func_0015BEC0(shot.Unknown0C, Unknown484.Unknown0C) * amount;
    Unknown484.Unknown10 += func_0015BEC0(shot.Unknown10, Unknown484.Unknown10) * amount;
    Unknown484.Unknown14 += func_0015BEC0(shot.Unknown14, Unknown484.Unknown14) * amount;
    Unknown484.Unknown18 += (shot.Unknown18 - Unknown484.Unknown18) * amount;
    func_0015BF40();
    func_0015C990(first);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D600__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
// 97.27%: checked against the assembly; the behaviour is the same; the place of one register move differs.
// Plays a blend from one camera to another between two times of the script.
void cBxCamera::func_0015D600(const char* from, const char* to, float start, float time, float end, int type,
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
        amount = func_001624F8(0.0f, 1.0f, 0.0f, 1.0f, amount);
        break;
    case 2:
        amount = func_001624F8(0.0f, 1.0f, 0.0f, 0.0f, amount);
        break;
    case 3:
        amount = func_001624F8(0.0f, 1.0f, 1.0f, 0.0f, amount);
        break;
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    if (flag) {
        func_0015D0C0(from, to, arg, amount);
    } else {
        func_0015CA68(from, to, amount);
    }
    if (end <= time) {
        libc__strcpy_newlib_(Name, to);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D7B8__9cBxCameraPCcfi);
#ifdef SKIP_ASM
// 77.93%: checked against the assembly; the behaviour is the same; retail saves one register more; the order of the
// copies differs.
// Follows the camera path of the name.
void cBxCamera::func_0015D7B8(const char* name, float value, int arg)
{
    Unknown1E4 = 1;
    CamPath path(name, &D_002C4728, &D_002C4730);
    Unknown1E8 = path;
    Unknown1E8.func_00162558(Unknown4E8);
    Unknown1E8.Unknown20 = arg;
    Unknown1E8.Unknown1C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D890__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_0015D890()
{
    if (Unknown1E4 == 1) {
        func_0015F258(this);
    }
    Unknown1E4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D8D0__9cBxCamera);
#ifdef SKIP_ASM
// A frame of the camera path.
void cBxCamera::func_0015D8D0()
{
    if (Unknown1E4 == 1) {
        Unknown004 = 1;
        int ended = 0;
        Unknown484 = Unknown1E8.func_00162CD0(Unknown4E8, &ended);
        func_0015BF40();
        func_0015C8C0();
        if (ended) {
            func_0015D890();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA00__9cBxCameraPCc);
#ifdef SKIP_ASM
// Starts the camera script of the name.
void cBxCamera::func_0015DA00(const char* name)
{
    func_0015D890();
    func_0015EA60();
    Unknown00C = 0;
    Unknown020 = 0.0f;
    Unknown038 = 0;
    Unknown420 = 0;
    Unknown034 = 1;
    func_0015DA98(name);
    Unknown048 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA60);
#ifdef SKIP_ASM
extern "C" int func_0015DA60(cBxCamera* camera)
{
    if (camera->Unknown034 == 1 && camera->Unknown03C == 1 && camera->Unknown040 == 1) {
        return 0;
    }
    return camera->Unknown034;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA98__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_0015DA98(const char* name)
{
    Unknown04C.Time = 0.0f;
    libc__strcpy_newlib_(Unknown04C.Name, name);
    Unknown04C.Index = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DAC8);
#ifdef SKIP_ASM
// Ends the camera script.
extern "C" void func_0015DAC8(cBxCamera* camera)
{
    if (camera->Unknown034 == 1) {
        if (libc__strcmp(camera->Name, "chase near") || camera->Mode != 4) {
            func_0015F258(camera);
        }
    }
    camera->func_0015EA60();
    camera->func_0015D890();
    camera->UnknownEB0 = 0;
    camera->Unknown034 = 0;
    camera->Unknown038 = 0;
    camera->Unknown03C = 0;
    camera->Unknown420 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DB48__9cBxCamera);
#ifdef SKIP_ASM
// One step of a camera script (descriptive names).
struct tCamDirectorCue {
    char Name[16]; // of a camera, a script or a scene
    int Type;
    int Unknown14;
    float Unknown18;
    float Unknown1C;
    float Start; // in seconds from the script's start
    float End;
};
struct tCamDirectorData {
    tCamDirectorCue Cues[20];
    int Count;
};
// SSX Tricky's CamDirector (_Unknown/tu_00160C10).
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name, void** file, void** fallback);
    tCamDirectorData* Data;
};

// 94.70%: checked against the assembly; the behaviour is the same; registers and the order of some stores differ (the
// script stack's entry is addressed from the other count).
// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one
// that called it.
void cBxCamera::func_0015DB48()
{
    float time = Unknown04C.Time;
    int& index = Unknown04C.Index;
    Unknown03C = 0;
    if (Unknown034 != 1 || Unknown1E4) {
        return;
    }
    Unknown04C.Time = time + 1.0f / 60.0f;
    CamDirector director(Unknown04C.Name, &D_002C4728, &D_002C4730);
    bool moved = false;
    while (director.Data->Cues[index].Start < Unknown04C.Time) {
        switch (director.Data->Cues[index].Type) {
        case 0:
            if (moved || (index == 0 && time == 0.0f)) {
                if (libc__strcmp(Name, director.Data->Cues[index].Name)) {
                    func_0015F258(this);
                }
            }
            func_0015C9D0(director.Data->Cues[index].Name);
            break;
        case 1:
            func_0015D600(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Unknown04C.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 0, 0);
            break;
        case 2:
            func_0015D600(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Unknown04C.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 0);
            break;
        case 3:
            func_0015D600(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, Unknown04C.Time,
                          director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 1);
            break;
        case 4:
            if (moved || (index == 0 && time == 0.0f)) {
                func_0015D7B8(director.Data->Cues[index].Name, director.Data->Cues[index].Unknown18,
                              director.Data->Cues[index].Unknown14);
                return;
            }
            break;
        case 5:
            func_0015F150(4);
            break;
        case 6:
            func_0015F150(5);
            break;
        case 10:
            if (BXrand() % 100 < fabsf(director.Data->Cues[index].Unknown1C)) {
                func_0015DA98(director.Data->Cues[index].Name);
                func_0015DB48();
                return;
            }
            break;
        case 11:
            if (Unknown048 < 16) {
                Unknown064[Unknown048++] = Unknown04C;
                func_0015DA98(director.Data->Cues[index].Name);
                func_0015DB48();
                return;
            }
            func_0015DAC8(this);
            return;
        case 7:
            Unknown040 = 1;
            Unknown03C = 1;
            func_0015C9D0(Name);
            return;
        case 8:
            Unknown038 = 1;
            break;
        case 9:
            Unknown038 = 0;
            break;
        case 13:
            func_0015F258(this);
            break;
        case 14:
            func_0015E500(&director.Data->Cues[index]);
            break;
        case 15:
            func_0015EA60();
            break;
        case 12:
            if (!Unknown038) {
                func_0015C9D0(Name);
            }
            break;
        case 24:
            UnknownEAC = 1;
            break;
        case 25:
            UnknownEAC = 0;
            break;
        case 32:
            Unknown034 = 0;
            func_0015DAC8(this);
            return;
        case 30:
            UnknownEB0 = 1;
            break;
        case 31:
            if (!Resources[0].func_001603D8()) {
                Unknown040 = 0;
                Unknown03C = 1;
                func_0015C9D0(Name);
                return;
            }
            break;
        case 27:
            if (Unknown4E8[0].Boarder
                && !*reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown4E8[0].Boarder) + 0xA0)) {
                func_0015DAC8(this);
                return;
            }
            break;
        case 17:
            D_002C56E8->func_001FC950();
            break;
        case 18:
            D_002C56E8->func_001FC948();
            break;
        case 22:
            Unknown420 = 1;
            Unknown424 = director.Data->Cues[index].Unknown1C;
            break;
        case 23:
            D_002C46B8 = 1;
            D_002C46C0 = 0.5f;
            D_002C46BC = 0.0f;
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
        if (!(director.Data->Cues[index].End < Unknown04C.Time)) {
            break;
        }
        if (index < director.Data->Count - 1) {
            moved = true;
            index++;
        } else {
            for (;;) {
                if (Unknown048 == 0) {
                    func_0015DAC8(this);
                    return;
                }
                Unknown04C = Unknown064[--Unknown048];
                CamDirector caller(Unknown04C.Name, &D_002C4728, &D_002C4730);
                if (index++ < caller.Data->Count - 1) {
                    func_0015DB48();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E1C8);
#ifdef SKIP_ASM
// Where a rider is: the last row of the matrix at 0x75F0 of it.
static inline t4Vector riderPlace(cBoarder* rider)
{
    const t4Matrix& m = *reinterpret_cast<const t4Matrix*>(reinterpret_cast<const char*>(rider) + 0x75F0);
    return t4Vector(m.Rows[3].x(), m.Rows[3].y(), m.Rows[3].z(), m.Rows[3].w());
}

// 85.48%: checked against the assembly; the behaviour is the same; the stack layout and registers differ.
// Finds the riders of the two players and, seen from the first one, the nearest rider on either side of him.
extern "C" void func_0015E1C8(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown14) + 0x8C); i++) {
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->func_00189B78(i)) + 0x24) == 0) {
            *first = i;
        }
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->func_00189B78(i)) + 0x24) == 1) {
            *second = i;
        }
    }
    if (*first != -1) {
        float nearestLeft = 1000.0f;
        float nearestRight = 1000.0f;
        int left = -1;
        int right = -1;
        char* rider = reinterpret_cast<char*>(D_002852F8.getGame()->func_00189B78(*first));
        t3Vector forward = *reinterpret_cast<t3Vector*>(rider + 0x110);
        t3Vector up(0.0f, 0.0f, 1.0f);
        t3Vector side = forward % up;
        float length = EA::Math::fSqrt(static_cast<const t3vect&>(side) * static_cast<const t3vect&>(side));
        if (length != 0.0f) {
            side = static_cast<const t3vect&>(side) / length;
        }
        for (int j = 0; j < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown14) + 0x8C);
             j++) {
            if (j == *second || j == *first) {
                continue;
            }
            t4Vector position = riderPlace(D_002852F8.getGame()->func_00189B78(j));
            t4Vector centre = riderPlace(D_002852F8.getGame()->func_00189B78(*first));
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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E500__9cBxCameraP15tCamDirectorCue);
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
void cBxCamera::func_0015E500(tCamDirectorCue* cue)
{
    func_0015EA60();
    Unknown210 = 1;
    Unknown214 = CamScene(reinterpret_cast<const char*>(cue), &D_002C4728, &D_002C4730);
    CamScene& scene = Unknown214;

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    func_0015E1C8(&first, &second, &before, &after);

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
    cAI* ai = D_002852F8.getGame()->Unknown14;
    for (int k = 0; k < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown14) + 0x8C); k++) {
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
                cBoarder* boarder = D_002852F8.getGame()->func_00189B78(rider);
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
                    Resources[n] = CamAnimation(actorAt(scene, n).Name, suffix, &D_002C4728, &D_002C4730);
                } else {
                    Resources[n] = CamAnimation(actorAt(scene, n).Name, &D_002C4728, &D_002C4730);
                }
                t4Vector position = t4Vector(
                    t3Vector(actorAt(scene, n).Position.Vector.X, actorAt(scene, n).Position.Vector.Y, actorAt(scene, n).Position.Vector.Z), 1.0f);
                float angle = actorAt(scene, n).Angle;
                if (actorAt(scene, n).Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    D_002852F8.getGame()->func_00189B78(rider)->func_00109448(position, still, 1, angle, 0.0f);
                }
                Resources[n].func_00160260(rider, actorAt(scene, n).Unknown18, t4Vector(position), angle);
            } else {
                Resources[n].Unknown10 = 0;
            }
        } else {
            Resources[n].Unknown10 = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EA60__9cBxCamera);
#ifdef SKIP_ASM
// 92.54%: checked against the assembly; the behaviour is the same; registers differ.
// Ends a camera scene: takes its animations off the riders.
void cBxCamera::func_0015EA60()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if (Resources[i].Unknown10) {
                for (int j = 0; j < raceCount(D_0027A598); j++) {
                    cBoarder* rider = D_002852F8.getGame()->func_00189B78(j);
                    if (rider->Unknown6CF4) {
                        static_cast<tCamAnimPlayerView*>(rider->Unknown6CF4)->func_0015EE30();
                    }
                    if (rider->Unknown6CF8) {
                        static_cast<tCamAnimPlayerView*>(rider->Unknown6CF8)->func_0015EE30();
                    }
                }
                Resources[i].Unknown10 = 0;
            }
        }
        Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EB90__9cBxCamera);
#ifdef SKIP_ASM
// 73.27%: checked against the assembly; the behaviour is the same; the animation's address is formed another way.
void cBxCamera::func_0015EB90()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if (Resources[i].Unknown10) {
                Resources[i].func_001602F0();
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EBE8__9cBxCamera);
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
extern tCamModeName D_0027FC60[]; // ends with mode 13
extern char* D_002C46B0;
void* func_001609C8(void** file, int kind);               // the file's first record of the kind
void* func_00160A20(void** file, void* record, int kind); // the one after it
struct cUnknown162448 {
    void func_00162448(float x, float y, float z);
};

// 89.37%: checked against the assembly; the behaviour is the same; retail tests the states 5 and 6 one by one and
// keeps the three calls that start a script apart.
// A frame of the camera: starts the scripts of the regions the riders are in, moves the view and, when nothing else
// runs, picks the camera of the rider's mode.
void cBxCamera::func_0015EBE8()
{
    int i = 0;
    func_0015BD30();
    if (UnknownEA8 == 1 && !UnknownEB0) {
        int single = D_002C473C;
        do {
            i++;
            void** file = i != 1 ? &D_002C4730 : &D_002C4728;
            void* record = func_001609C8(file, 4);
            while (record) {
                CamRegion region(reinterpret_cast<tCamRegionData*>(record));
                tCamRegionRecord* data = reinterpret_cast<tCamRegionRecord*>(region.Data);
                if ((!single && data->Unknown160 == 1) || (single == 1 && Mode == 7 && data->Unknown164 == single)) {
                    int skip = 0;
                    cBoarder* boarder = Unknown4E8[data->Target].Boarder;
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
                        if (data->First && region.func_00163C68(Unknown4E8, Unknown828, 0)) {
                            func_0015DA00(data->OnFirst);
                            break;
                        }
                        if (data->Second && region.func_00163C68(Unknown4E8, Unknown828, 1)) {
                            func_0015DA00(data->OnSecond);
                            break;
                        }
                        if (data->Third && !func_0015DA60(this) && region.func_00163C68(Unknown4E8, Unknown828, 2)) {
                            if (!Unknown034 || libc__strcmp(data->OnThird, Unknown04C.Name)) {
                                func_0015DA00(data->OnThird);
                            }
                            break;
                        }
                    }
                }
                record = func_00160A20(file, record, 4);
            }
        } while (i < 2);
    }

    Unknown010 += 1.0f / 60.0f;
    cReplay* replay = D_002852F8.getGame()->Unknown38;
    int running = Unknown034;
    if (!replay || (replay->State != 3 && !replay->isEndOfPlayback()) || Unknown004) {
        func_0015DB48();
        func_0015D8D0();
        func_0015EB90();
    } else {
        func_0015C8C0();
    }
    if (running) {
        return;
    }

    int mode = Mode;
    char* rider = reinterpret_cast<char*>(Unknown4E8[0].Boarder);
    if (mode != 1 && !D_002C473C && rider && *reinterpret_cast<int*>(rider + 0x350) != 18) {
        if (!UnknownEB4 && (*reinterpret_cast<int*>(rider + 0x34C) == 5 || *reinterpret_cast<int*>(rider + 0x34C) == 6)) {
            Unknown020 += 0.029166667f;
            if (Unknown020 > 0.98f) {
                Unknown020 = 0.98f;
            }
        } else if (Unknown020 > 0.0f) {
            Unknown020 -= 0.003f;
            if (Unknown020 < 0.0f) {
                Unknown020 = 0.0f;
            }
        }
    }
    if (*reinterpret_cast<int*>(rider + 0x34C) != 5 && *reinterpret_cast<int*>(rider + 0x34C) != 6) {
        UnknownEB4 = 0;
    }

    const char* name = "replay cam";
    if (!D_002C473C) {
        for (int j = 0; D_0027FC60[j].Mode != 13; j++) {
            if (D_0027FC60[j].Mode == mode) {
                name = D_0027FC60[j].Name;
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
        func_0015C9A8(name);
        break;
    case 10: {
        {
            const float* shot = reinterpret_cast<const float*>(func_0015BBB0(D_002C46B0));
            CamCamera camera("manual target", &D_002C4728, &D_002C4730);
            tCamData* data = camera.func_00160570();
            tCamLook* look = camera.func_00160580();
            reinterpret_cast<cUnknown162448*>(data)->func_00162448(shot[0], shot[1], shot[2]);
            look->func_00164B00(0.0f, 0.0f, 0.0f, shot[6]);
        }
        func_0015C9A8("manual target");
        break;
    }
    case 8:
        func_0015C9A8("replay cam");
        break;
    case 7:
    case 9:
    default:
        func_0015C9A8("chase far");
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F100__9cBxCamera);
#ifdef SKIP_ASM
// Changes to the next camera mode.
void cBxCamera::func_0015F100()
{
    if (!Unknown034 && Mode != 1) {
        if (++Mode >= 7) {
            Mode = 2;
        }
        if (Mode == 3) {
            Mode = 4;
        }
        Unknown004 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F150__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_0015F150(int mode)
{
    if (mode != Mode) {
        Unknown004 = 1;
        Unknown008 = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F170__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_0015F170(int back)
{
    if (!Unknown034 && !D_002C473C) {
        if (back == 1 && Mode != back) {
            PreviousMode = Mode;
            Unknown020 = 0.0f;
            func_0015F150(1);
        } else if (!back && Mode == 1) {
            func_0015F150(PreviousMode);
        }
    }
}
#endif

// The file's own camera's destructor call and the file's static initialiser: compiler-made from the objects at the
// end of the file.
INCLUDE_ASM("_Unknown/tu_0015AA48", _GLOBAL_$D$func_0015AA48__10tCamTargeti);

INCLUDE_ASM("_Unknown/tu_0015AA48", _GLOBAL_$I$func_0015AA48__10tCamTargeti);

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F240);
// compiled as: _$_11CamDirector

// This file's copy of an inline destructor of a camera class, whose name another address has.
INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F248);
// compiled as: _$_9CamRegion

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F250__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_0015F250()
{
    return Unknown03C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F258);
#ifdef SKIP_ASM
extern "C" void func_0015F258(cBxCamera* camera)
{
    camera->Unknown004 = 1;
    camera->Unknown008 = 1;
    D_002C56E8->BANKMONITOR_CameraChange();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F270__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_0015F270()
{
    return Mode;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_9cBxCamera);
#ifdef SKIP_ASM
// 99.90%: checked against the assembly; the behaviour is the same; one call goes to a placeholder name in retail
// (CamPath's destructor).
cBxCamera::~cBxCamera()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_8CamScene);

// No C++: this file's copy of ~CamPath, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F340);
// compiled as: _$_7CamPath

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_12CamAnimation);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_9CamCamera);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F380);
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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3B0);
#ifdef SKIP_ASM
// This file's copy of the dot product.
extern "C" float func_0015F3B0(const t3Vector* a, const t3Vector* b)
{
    return a->Vector.X * b->Vector.X + a->Vector.Y * b->Vector.Y + a->Vector.Z * b->Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_0015F3E0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The file's own objects. Their static initialiser is compiler-made; defined last so that it takes its name from the
// first function, as retail's does.
cBxCamera D_0027ECC0; // the file's own camera

#endif
