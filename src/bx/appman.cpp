#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "main/gametable.h"
#include "bx/asyncbigfile.h"
#include "bx/bxutil.h"
#include "eeasm.h"
#include "eekernel.h"
#include "main/game.h"
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/font.h"
#include "render/ps2bezierman.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "string.h"
#include "ui/textblock.h"
#include "util/bxps2memcard.h"
#include "filesys.h"

extern "C" {
void FILESYS_addbigsync(const char* path, int flags, int priority, int* handle);
void FILESYS_delbigsync(int handle, int priority);

void sprintf(char* dest, const char* format, ...);
int func_0023BA54(const void* source, int size); // reads size bytes at any alignment
void func_0023BA9C(void* dest, int value, int size); // and writes them
int MEM_checksum(const void* data, int size); // a checksum
extern "C" SHAPE* func_0023BFF0(void* file, const char* name); // finds a shape in a shape file
}

void reportUsedMemory();
void debug_printf(const char* format, ...); // this game's printf
int libc__strlen(const char* path);
void func_001EAED8();
void func_001EAF88();
void clearAsyncBigFileRequests();
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
int textLength(const unsigned short* text); // its length
void copyText(unsigned short* dest, const unsigned short* source);
void formatText(unsigned short* dest, const unsigned short* format, ...);

extern cPadCache gPadCache;
extern int mb_default; // the current memory class
extern char D_002C8FF0[]; // the value of $gp

// The front end (fe/fe3dmodule). Size 0x4F8.
struct tUnknownARGB {
    void setRGB(float r, float g, float b);

    float A;
    float R;
    float G;
    float B;
};

int onVBlankInterrupt(int cause);
char* copyWords(char* dest, const char* source, int size);
void copyBytes(char* dest, const char* source, int size);
extern int D_002C4DB0, D_002C4DB4, D_002C4DB8, D_002C4DBC, D_002C4DC0, D_002C4DC4; // the big files' handles

class cUnknown165B58 {
public:
    cUnknown165B58();
    ~cUnknown165B58();
    int run(); // runs it; nonzero to leave the application

    char Unknown000[0x4F8];
};

// The object at 0x002795B8 (unnamed).
class cUnknown146910 {
public:
    char Unknown000[0x10]; // the size isn't known
    void unloadBanks(int value);
    void createPools();
    void destroyPools();
    void func_00146D08();
    void streamFrontEndBanks();
};
extern cUnknown146910 gAnimBankMan;

// A rider of the race as Run reads it (a view of gametable.h's tRacePlayer).
struct tUnknownRiderSetting {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ unsigned int Rider;
    /* 0x28 */ char Unknown28[0x2C];
    /* 0x54 */ signed char Unknown54;
    /* 0x55 */ char Unknown55[0x13];
};
extern cGameData gGameData;

// Descriptive name: an inline of the original, inferred from retail's two-step address.
static inline tRaceRoster& getRace()
{
    return gGameData.Roster;
}

// The thread that reads the pads and steps the loading screen once a frame (SSX Tricky's cPS2ExecutionMan is a
// later, virtual version). Size 0x400C.
class cUnknown1837F0 {
public:
    void func_001837F0();
    void terminate();
    void signalRead(int read);
    static int threadEntry(void* arg);
    int run(); // never returns

    /* 0x0000 */ char Stack[0x4000];
    /* 0x4000 */ int ThreadId;
    /* 0x4004 */ int SemaId;
    /* 0x4008 */ volatile int Read;
};
extern cUnknown1837F0 D_002C80C0;

// The memory card screen shown at start-up, on the stack of runMemoryCardScreen. Size 0x33C0.
class cUnknown184250 {
public:
    cUnknown184250();
    ~cUnknown184250();
    void run(); // runs it
    int getPressedButtons(); // the buttons just pressed, on any pad
    void update(); // one step
    void draw(); // draws a frame
    void setState(int state);
    void drawMessage(); // draws the message of the state
    void drawMessageBox(const unsigned short* title, const unsigned short* message, const unsigned short* footer);
    unsigned short* getText(int id); // a message without its quotes

    /* 0x0000 */ cFont Font;
    /* 0x0034 */ int Done;
    /* 0x0038 */ int Texture;
    /* 0x003C */ int State;
    /* 0x0040 */ int Timer;
    /* 0x0044 */ int BlocksNeeded;
    /* 0x0048 */ int NumFiles;
    /* 0x004C */ int Delay;
    /* 0x0050 */ int CardChanged;
    /* 0x0054 */ int Unknown54;
    /* 0x0058 */ char Unknown58[0x28];
    /* 0x0080 */ cPS2MemCard Card;
    /* 0x0D00 */ cUnknown19AA08 Box;
    /* 0x214C */ char SaveData[0x1274];
};

static inline void setColour(tRGB& colour, float r, float g, float b)
{
    colour.R = r;
    colour.G = g;
    colour.B = b;
}

static inline float clampColour(float value, float max)
{
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > max) {
        return max;
    }
    return value;
}

// Descriptive names: the draw state's tint (128 is 1.0).
static inline void getTint(tRGB& colour)
{
    colour.R = static_cast<float>(D_002913B0.RGBAScale[0]) * (1.0f / 128.0f);
    colour.G = static_cast<float>(D_002913B0.RGBAScale[1]) * (1.0f / 128.0f);
    colour.B = static_cast<float>(D_002913B0.RGBAScale[2]) * (1.0f / 128.0f);
}

// The tint's alpha, which only some callers set. Retail keeps the conversion's call although it knows the result.
static inline void setTintAlpha(float alpha)
{
    D_002913B0.RGBAScale[3] = static_cast<unsigned int>(clampColour(alpha, 1.0f) * 128.0f);
}

static inline void setTint(const tRGB& colour)
{
    D_002913B0.RGBAScale[0] = static_cast<unsigned int>(clampColour(colour.R, 1.0f) * 128.0f);
    D_002913B0.RGBAScale[1] = static_cast<unsigned int>(clampColour(colour.G, 1.0f) * 128.0f);
    D_002913B0.RGBAScale[2] = static_cast<unsigned int>(clampColour(colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("bx/appman", __12cApplication);
#ifdef SKIP_ASM
cApplication::cApplication()
{
    TextTable = 0;
    TextTableSize = 0;
    Unknown77C = 1;
    Unknown780 = 1;
    Unknown784 = 0;
}
#endif

INCLUDE_ASM("bx/appman", onVBlankInterrupt__Fi);
#ifdef SKIP_ASM
// The vertical blank's interrupt handler: calls OnVBlankEnd keeping the FPU registers (the form is SSX Tricky's
// callWithFpuSaved; the hand-written part is retail's).
#define FPR_SAVE(reg, operand) "mfc1 $2, $f" #reg "\n\tsw $2, %" #operand "\n\t"
#define FPR_LOAD(reg, operand) "lw $2, %" #operand "\n\tmtc1 $2, $f" #reg "\n\t"
#define FPR_SLOTS(c, i)                                                                                             \
    c(save[i]), c(save[i + 1]), c(save[i + 2]), c(save[i + 3]), c(save[i + 4]), c(save[i + 5]), c(save[i + 6]),     \
        c(save[i + 7])

int onVBlankInterrupt(int cause)
{
    int save[32];
    asm volatile(FPR_SAVE(0, 0) FPR_SAVE(1, 1) FPR_SAVE(2, 2) FPR_SAVE(3, 3)
                 FPR_SAVE(4, 4) FPR_SAVE(5, 5) FPR_SAVE(6, 6) FPR_SAVE(7, 7)
                 : FPR_SLOTS("=m", 0) : : "$2");
    asm volatile(FPR_SAVE(8, 0) FPR_SAVE(9, 1) FPR_SAVE(10, 2) FPR_SAVE(11, 3)
                 FPR_SAVE(12, 4) FPR_SAVE(13, 5) FPR_SAVE(14, 6) FPR_SAVE(15, 7)
                 : FPR_SLOTS("=m", 8) : : "$2");
    asm volatile(FPR_SAVE(16, 0) FPR_SAVE(17, 1) FPR_SAVE(18, 2) FPR_SAVE(19, 3)
                 FPR_SAVE(20, 4) FPR_SAVE(21, 5) FPR_SAVE(22, 6) FPR_SAVE(23, 7)
                 : FPR_SLOTS("=m", 16) : : "$2");
    asm volatile(FPR_SAVE(24, 0) FPR_SAVE(25, 1) FPR_SAVE(26, 2) FPR_SAVE(27, 3)
                 FPR_SAVE(28, 4) FPR_SAVE(29, 5) FPR_SAVE(30, 6) FPR_SAVE(31, 7)
                 : FPR_SLOTS("=m", 24) : : "$2");
    D_002852F8.OnVBlankEnd();
    asm volatile(FPR_LOAD(0, 0) FPR_LOAD(1, 1) FPR_LOAD(2, 2) FPR_LOAD(3, 3)
                 FPR_LOAD(4, 4) FPR_LOAD(5, 5) FPR_LOAD(6, 6) FPR_LOAD(7, 7)
                 : : FPR_SLOTS("m", 0) : "$2");
    asm volatile(FPR_LOAD(8, 0) FPR_LOAD(9, 1) FPR_LOAD(10, 2) FPR_LOAD(11, 3)
                 FPR_LOAD(12, 4) FPR_LOAD(13, 5) FPR_LOAD(14, 6) FPR_LOAD(15, 7)
                 : : FPR_SLOTS("m", 8) : "$2");
    asm volatile(FPR_LOAD(16, 0) FPR_LOAD(17, 1) FPR_LOAD(18, 2) FPR_LOAD(19, 3)
                 FPR_LOAD(20, 4) FPR_LOAD(21, 5) FPR_LOAD(22, 6) FPR_LOAD(23, 7)
                 : : FPR_SLOTS("m", 16) : "$2");
    asm volatile(FPR_LOAD(24, 0) FPR_LOAD(25, 1) FPR_LOAD(26, 2) FPR_LOAD(27, 3)
                 FPR_LOAD(28, 4) FPR_LOAD(29, 5) FPR_LOAD(30, 6) FPR_LOAD(31, 7)
                 : : FPR_SLOTS("m", 24) : "$2");
    EE_SYNC();
    EE_EI();
    return 1;
}
#undef FPR_SAVE
#undef FPR_LOAD
#undef FPR_SLOTS
#endif

INCLUDE_ASM("bx/appman", func_001837F0__14cUnknown1837F0);
#ifdef SKIP_ASM
// 95.06%: checked against the assembly; the behaviour is the same; the ThreadParam stores are scheduled in another
// order
void cUnknown1837F0::func_001837F0()
{
    Read = 0;
    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.initCount = 0;
    sema.maxCount = 0x400;
    SemaId = CreateSema(&sema);
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = reinterpret_cast<void (*)(void*)>(threadEntry);
    thread.stack = Stack;
    thread.stackSize = 0x4000;
    thread.initPriority = 0x63;
    thread.currentPriority = 0x63;
    thread.gpReg = D_002C8FF0;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    StartThread(ThreadId, this);
}
#endif

INCLUDE_ASM("bx/appman", terminate__14cUnknown1837F0);
#ifdef SKIP_ASM
void cUnknown1837F0::terminate()
{
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
}
#endif

INCLUDE_ASM("bx/appman", signalRead__14cUnknown1837F0i);
#ifdef SKIP_ASM
void cUnknown1837F0::signalRead(int read)
{
    Read = read;
    iSignalSema(SemaId);
}
#endif

INCLUDE_ASM("bx/appman", threadEntry__14cUnknown1837F0Pv);
#ifdef SKIP_ASM
int cUnknown1837F0::threadEntry(void* arg)
{
    return static_cast<cUnknown1837F0*>(arg)->run();
}
#endif

INCLUDE_ASM("bx/appman", run__14cUnknown1837F0);
#ifdef SKIP_ASM
int cUnknown1837F0::run()
{
    for (;;) {
        WaitSema(SemaId);
        gPadCache.ReadPads(Read);
        cLoadModule::drawCurrentModule();
    }
}
#endif

INCLUDE_ASM("bx/appman", OnVBlankEnd__12cApplication);
#ifdef SKIP_ASM
// 81.71%: checked against the assembly; the behaviour is the same; retail loads the counter before the first
// conversion and converts into another register
void cApplication::OnVBlankEnd()
{
    float current = Unknown6E4;
    float rate = Unknown6E0;
    Unknown6DC++;
    int before = EA::Math::floatToInt(current);
    float next = current + rate;
    int frames = EA::Math::floatToInt(next) - before;
    Unknown6E4 = next;
    if (frames) {
        ASSERT(frames < 2);
        Unknown6E4 -= frames;
        D_002C80C0.signalRead(Unknown6E8 != 0);
    }
}
#endif

INCLUDE_ASM("bx/appman", func_001839D0__12cApplicationi);
#ifdef SKIP_ASM
void cApplication::func_001839D0(int value)
{
    Unknown6E8 = value;
    if (!value) {
        while (gPadCache.GetInputs()) {
        }
    }
}
#endif

INCLUDE_ASM("bx/appman", openCourseArchive__12cApplicationi);
#ifdef SKIP_ASM
void cApplication::openCourseArchive(int index)
{
    const char* path = ModelNames.getPath(index);
    if (libc__strlen(path)) {
        CourseArchive.open(path, 0);
    }
}
#endif

INCLUDE_ASM("bx/appman", Init__12cApplicationPCc);
#ifdef SKIP_ASM
// 98.3%: one delay slot at the Bezier Manager's fill (the rest are names of data)
void cApplication::Init(const char* name)
{
    debug_printf("cApplication::Init(%s)\n", name);
    Unknown00C = name;
    loadTextTable();
    gPadCache.init();
    D_002C80C0.func_001837F0();
    Unknown6F4 = 0;
    Unknown6E8 = 0;
    Unknown6DC = 0;
    Unknown6E4 = 0.0f;
    Unknown6E0 = 1.0f;
    DisableIntc(3);
    Unknown000 = AddIntcHandler(3, onVBlankInterrupt, 0);
    EnableIntc(3);
    Unknown6F8 = 0;
    setLanguage(0);
    gGameData.init();
    runMemoryCardScreen();
    Unknown6F4 = new ("FirstLoadMan", 0x10) cUnknown216FF8;
    func_001EAED8();
    clearAsyncBigFileRequests();
    int memoryClass = mb_default;
    mb_default = 0;
    FILESYS_addbigsync("data/speech/speech.big", 0, 100, &D_002C4DC4);
    FILESYS_addbigsync("data/audio/audio.big", 0, 100, &D_002C4DBC);
    FILESYS_addbigsync("data/char/mdlps2.big", 0, 100, &D_002C4DB4);
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &D_002C4DB0);
    FILESYS_addbigsync("data/char/texps2.big", 0, 100, &D_002C4DB8);
    FILESYS_addbigsync("data/audio/music.big", 0, 100, &D_002C4DC0);
    Unknown6F0 = 0;
    Game = 0;
    mb_default = memoryClass;
    Unknown6D8 = new ("Bezier Manager", 0) cPS2BezierMan;
    ModelNames.fill();
    sprintf(BuildDate, "ALPHA CDROM %s %s", "Aug 30 2000", "11:11:36");
    gAnimBankMan.createPools();
    gAnimBankMan.func_00146D08();
}
#endif

INCLUDE_ASM("bx/appman", Purge__12cApplication);
#ifdef SKIP_ASM
// 98.0%: only names of data and string addresses differ in the listing, or one delay slot
void cApplication::Purge()
{
    debug_printf("cApplication::Purge\n");
    func_001EAF88();
    FILESYS_delbigsync(D_002C4DB0, 100);
    FILESYS_delbigsync(D_002C4DB4, 100);
    FILESYS_delbigsync(D_002C4DB8, 100);
    FILESYS_delbigsync(D_002C4DC4, 100);
    FILESYS_delbigsync(D_002C4DC0, 100);
    FILESYS_delbigsync(D_002C4DBC, 100);
    DisableIntc(3);
    RemoveIntcHandler(3, Unknown000);
    D_002C80C0.terminate();
    freeTextTable();
    gPadCache.purge();
    gAnimBankMan.destroyPools();
    gAnimBankMan.unloadBanks(0);
    delete Unknown6D8;
}
#endif

INCLUDE_ASM("bx/appman", Run__12cApplication);
#ifdef SKIP_ASM
// 85.98%: checked against the assembly; the behaviour is the same; retail keeps the race settings' address for the
// whole loop and loads the track through it
void cApplication::Run()
{
    debug_printf("cApplication::Run\n");
nextRace: // a goto loop: retail does not rotate it
    {
        if (gGameData.Unknown1670 & 0x1B) {
            gAnimBankMan.streamFrontEndBanks();
            Unknown6F0 = new ("Front End", 0x80000000) cUnknown165B58;
            int quit = Unknown6F0->run();
            delete Unknown6F0;
            Unknown6F0 = 0;
            reportUsedMemory();
            gAnimBankMan.unloadBanks(0);
            Unknown6F4 = new ("TrackLoadMan", 0x10) cUnknown2171B0(getRace().Track);
            if (quit) {
                return;
            }
        } else {
            gGameData.setupRoster();
        }
        Game = new ("Game", 0x80000000) cGame;
        Game->Init();
        Game->run();
        delete Game;
        Game = 0;
        reportUsedMemory();

        unsigned int rider = 0x18;
        int found = 0;
        for (int i = 0; i < getRace().Count; i++) {
            tUnknownRiderSetting& setting = reinterpret_cast<tUnknownRiderSetting*>(getRace().Players)[i];
            if (setting.Unknown54 >= 0 && setting.Rider < 8) {
                unsigned int candidate = setting.Rider;
                found++;
                if (frand(0.0f, 1.0f) <= 1.0f / found) {
                    rider = candidate;
                }
            }
        }
        if (rider >= 8) {
            rider = BXrand() & 7;
        }
        Unknown6F4 = new ("FELoadMan", 0x10) cUnknown217618(rider);
    }
    goto nextRace;
}
#endif

INCLUDE_ASM("bx/appman", endLoadModule__12cApplication);
#ifdef SKIP_ASM
void cApplication::endLoadModule()
{
    if (Unknown6F4) {
        Unknown6F4->hide();
        delete Unknown6F4;
    }
    Unknown6F4 = 0;
}
#endif

INCLUDE_ASM("bx/appman", loadTextTable__12cApplication);
#ifdef SKIP_ASM
// 86.38%: checked against the assembly; the behaviour is the same; the store of the size comes before the call, not in
// its delay slot
void cApplication::loadTextTable()
{
    if (TextTable) {
        REAL__MEM_free(TextTable);
    }
    int american = FILE_size("data/lang/american.loc");
    int french = FILE_size("data/lang/french.loc");
    int german = FILE_size("data/lang/german.loc");
    if (french < american) {
        french = american;
    }
    if (german < french) {
        german = french;
    }
    TextTable = REAL__MEM_alloc("locale2", TextTableSize = german, 0);
}
#endif

INCLUDE_ASM("bx/appman", freeTextTable__12cApplication);
#ifdef SKIP_ASM
void cApplication::freeTextTable()
{
    if (TextTable) {
        REAL__MEM_free(TextTable);
        TextTable = 0;
    }
}
#endif

INCLUDE_ASM("bx/appman", loadLanguage__12cApplicationi);
#ifdef SKIP_ASM
// 71.46%: checked against the assembly; the behaviour is the same; the language is in another register (retail keeps
// a3 = this, v1 = the value)
// The argument isn't used: the language is read from the member.
void cApplication::loadLanguage(int language)
{
    switch (Language) {
    default:
    case 0:
    case 1:
        FILE_loadat("data/lang/american.loc", TextTable, TextTableSize);
        break;
    case 2:
        FILE_loadat("data/lang/german.loc", TextTable, TextTableSize);
        break;
    case 3:
        FILE_loadat("data/lang/french.loc", TextTable, TextTableSize);
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", setLanguage__12cApplicationi);
#ifdef SKIP_ASM
void cApplication::setLanguage(int language)
{
    Language = static_cast<tLanguage>(language);
    switch (language) {
    case 0:
    case 1:
    default:
        loadLanguage(0);
        break;
    case 2:
        loadLanguage(2);
        break;
    case 3:
        loadLanguage(1);
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", __14cUnknown184250);
#ifdef SKIP_ASM
// 93.77%: checked against the assembly; the behaviour is the same; this and the draw state's address are in each
// other's saved registers
cUnknown184250::cUnknown184250()
{
    D_00295E90.func_00168750(0);
    Font.loadFont("data/fonts/locale.sfn", 0);
    Font.ScaleY = 1.0f;
    Font.ScaleX = 1.5f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0x10);
    SHAPE* shape = func_0023BFF0(file, "blay");
    Texture = D_00295E90.AddTexture(shape, "blay", 0);
    REAL__MEM_free(file);
    D_00295E90.func_00168740();
    tRGB white;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    tRGB tint;
    tint.R = 1.0f;
    tint.G = 1.0f;
    tint.B = 1.0f;
    setTint(tint);
    setTintAlpha(1.0f);
    State = 0;
    Timer = 0;
    CardChanged = 0;
    Unknown54 = 0;
    BlocksNeeded = 0;
    NumFiles = 0;
    Delay = 0;
    Done = 0;
}
#endif

INCLUDE_ASM("bx/appman", _$_14cUnknown184250);
#ifdef SKIP_ASM
cUnknown184250::~cUnknown184250()
{
    Card.CleanUp();
    Font.purge();
    D_00295E90.func_00168730();
}
#endif

INCLUDE_ASM("bx/appman", run__14cUnknown184250);
#ifdef SKIP_ASM
// 86.11%: checked against the assembly; the behaviour is the same; the loop keeps the addresses of its globals in
// other registers and orders their loads differently
void cUnknown184250::run()
{
    D_002852F8.func_001839D0(1);
    int steps = 0;
    while (!Done) {
        while (!Done && gPadCache.GetInputs()) {
            update();
            steps++;
        }
        if (!Done && steps && D_002913B0.IsFrameReady() && !Done) {
            draw();
            steps = 0;
        }
    }
    while (!D_002913B0.IsFrameReady()) {
    }
    D_00295E90.SetViewportWindow(0.0f, 0.0f, D_002913B0.FrameWidth, D_002913B0.FrameHeight);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = D_00295E90.CurrentView;
    matrix->identity();
    D_002913B0.setView(*matrix);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    D_00295E90.SetDrawLayer(6);
    gShapeRenderer.Depth = 0.01f;
    D_00295E90.SetBlendMode(3);
    D_00295E90.func_0011ECD8(-1, 1);
    tRGB black;
    setColour(black, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.setColour(black);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.func_001689A8();
    while (!D_002913B0.isRenderThreadIdle()) {
    }
    D_002852F8.func_001839D0(0);
}
#endif

INCLUDE_ASM("bx/appman", getPressedButtons__14cUnknown184250);
#ifdef SKIP_ASM
int cUnknown184250::getPressedButtons()
{
    int pressed = 0;
    for (int i = 0; i < gPadCache.NumPads; i++) {
        cPadDevice* pad = gPadCache.GetPad(i);
        pressed |= pad->Buttons & ~pad->LastButtons;
    }
    return pressed;
}
#endif

INCLUDE_ASM("bx/appman", update__14cUnknown184250);
#ifdef SKIP_ASM
// 74.57%: checked against the assembly; the behaviour is the same; the tint's clamps and the state switch are
// allocated differently; retail merges the calls of setState into one, and reaches SaveData's members from the
// object (both jump tables have the same shape)
void cUnknown184250::update()
{
    Card.Update();
    CardChanged = Card.CardChanged(Card.Device);
    int pressed = getPressedButtons();
    if (Timer > 0) {
        Timer--;
    }
    if (Delay > 0) {
        Delay--;
    }
    if (State == 6 && (!Card.IsBusy() || CardChanged)) {
        Card.SetReadFailed();
    }
    cPS2MemCard* card = &Card;
    if (!card->IsBusy()) {
        if (CardChanged) {
            CardChanged = 0;
            setState(1);
            return;
        }
        if (State != 1 && card->GetResult(card->Device)) {
            if (card->GetResult(card->Device) == -10) {
                if (State != 0x11) {
                    setState(0x11);
                    return;
                }
            } else if (card->GetResult(card->Device) == -0x2712) {
                if (State != 0x12) {
                    setState(0x12);
                    return;
                }
            } else if (card->GetResult(card->Device) == -2) {
                if (State != 0xC) {
                    setState(0xC);
                    return;
                }
            } else {
                setState(0x13);
                return;
            }
        }
    }
    switch (State) {
    case 0:
        setState(1);
        break;
    case 1:
        if (!card->IsBusy() && Timer <= 0) {
            setState(2);
        }
        break;
    case 3:
        if (!card->IsBusy()) {
            if (card->GetNumFiles() > 0) {
                if (card->IsFileSlotBroken(0)) {
                    Unknown54 = 0;
                    setState(0xD);
                } else {
                    Unknown54 = 1;
                    setState(5);
                }
            } else {
                Unknown54 = 0;
                if (card->GetFreeSpace(card->Device) < 0x8F) {
                    BlocksNeeded = 0x8F;
                    setState(0xE);
                } else {
                    setState(8);
                }
            }
        }
        break;
    case 5:
        if (card->IsReadWaiting() == 1) {
            MEM_fill(SaveData, 0, sizeof(SaveData));
            card->ReadData(SaveData, sizeof(SaveData));
            setState(6);
        }
        break;
    case 6:
        if (card->IsReadWaiting() == 1) {
            card->SetReadClose();
            if (*reinterpret_cast<int*>(&SaveData[0x758])) {
                char* data = SaveData;
                int checksum = *reinterpret_cast<int*>(&data[0x126C]);
                *reinterpret_cast<int*>(&data[0x126C]) = 0;
                if (MEM_checksum(data, sizeof(SaveData)) != checksum) {
                    setState(0xD);
                    return;
                }
                MEM_copy(&gGameData.Unknown0004, data, sizeof(SaveData));
                gGameData.applyOptions();
                tRGB loaded;
                getTint(loaded);
                float brightness = *reinterpret_cast<float*>(&data[0x760]) + 0.5f;
                tRGB colour = loaded;
                D_002913B0.FilterBrightness = clampColour(brightness, 2.0f);
                setTint(colour);
                if (*reinterpret_cast<int*>(&data[0x738])) {
                    D_002913B0.Widescreen = 1;
                } else {
                    D_002913B0.Widescreen = 0;
                }
            }
            setState(7);
        }
        break;
    case 7:
        if (!card->IsBusy()) {
            setState(8);
        }
        break;
    case 8:
        if (!card->IsBusy() && Timer <= 0) {
            int broken = 0;
            for (int i = 0; i < card->GetNumFiles(); i++) {
                if (card->IsFileSlotBroken(i)) {
                    broken = 1;
                }
            }
            if (broken) {
                Unknown54 = 0;
                setState(0xF);
            } else if (card->GetNumFiles() < 4) {
                NumFiles = card->GetNumFiles();
                if (card->GetFreeSpace(card->Device) < 0x4CA) {
                    BlocksNeeded = 0x4CA;
                    setState(0x10);
                } else {
                    setState(0x14);
                }
            } else {
                setState(0x14);
            }
        }
        break;
    case 10:
        if (!card->IsBusy() && Timer <= 0) {
            setState(0xB);
        }
        break;
    case 11:
        setState(2);
        break;
    case 12:
        if (pressed & 0x880) {
            Timer = 0;
        }
        if (Timer > 0) {
            if (!card->IsAvailable(card->Device)) {
                setState(0x11);
            }
        } else {
            setState(0x14);
        }
        break;
    case 17:
    case 18:
        if (pressed & 0x880) {
            Timer = 0;
        }
        if (Timer > 0) {
            if (card->IsAvailable(card->Device)) {
                setState(0xA);
            }
        } else {
            setState(0x14);
        }
        break;
    case 13:
    case 14:
        if (pressed & 0x880) {
            setState(8);
        }
        if (pressed & 0x120) {
            setState(0xA);
        }
        break;
    case 15:
    case 16:
    case 19:
        if (pressed & 0x880) {
            setState(0x14);
        }
        if (pressed & 0x120) {
            setState(0xA);
        }
        break;
    case 20:
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", draw__14cUnknown184250);
#ifdef SKIP_ASM
void cUnknown184250::draw()
{
    D_00295E90.SetViewportWindow(0.0f, 0.0f, D_002913B0.FrameWidth, D_002913B0.FrameHeight);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = D_00295E90.CurrentView;
    matrix->identity();
    D_002913B0.setView(*matrix);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    D_00295E90.SetDrawLayer(6);
    gShapeRenderer.Depth = 0.01f;
    D_00295E90.SetBlendMode(3);
    D_00295E90.func_0011ECD8(Texture, 1);
    tRGB white;
    setColour(white, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.setColour(white);
    gShapeRenderer.drawTexturedRect(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    drawMessage();
    D_00295E90.func_001689A8();
}
#endif

INCLUDE_ASM("bx/appman", runMemoryCardScreen__12cApplication);
#ifdef SKIP_ASM
void cApplication::runMemoryCardScreen()
{
    cUnknown184250 screen;
    screen.run();
}
#endif

INCLUDE_ASM("bx/appman", setState__14cUnknown184250i);
#ifdef SKIP_ASM
void cUnknown184250::setState(int state)
{
    State = state;
    switch (state) {
    case 0:
        Delay = 0xF;
        break;
    case 1:
        Unknown54 = 0;
        Timer = 0x4B;
        Card.CheckDevice();
        break;
    case 2: {
        cPS2MemCard* card = &Card;
        if (card->IsAvailable(card->Device)) {
            if (card->IsFormatted(card->Device)) {
                setState(3);
            } else {
                setState(0xC);
            }
        } else {
            setState(0x11);
        }
        break;
    }
    case 3: {
        cPS2MemCard* card = &Card;
        card->func_00210ED8(1);
        card->SaveDataSize = 0x1274;
        card->GetDir();
        break;
    }
    case 5:
        Card.StartFileSlotRead(0);
        break;
    case 8: {
        cPS2MemCard* card = &Card;
        Timer = 0x4B;
        card->func_00210ED8(0);
        card->SaveDataSize = 0x110000;
        card->GetDir();
        break;
    }
    case 10:
        Unknown54 = 0;
        Timer = 0x4B;
        Card.CheckDevice();
        break;
    case 12:
    case 17:
    case 18:
        Timer = 0xB4;
        break;
    case 20:
        Done = 1;
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", drawMessage__14cUnknown184250);
#ifdef SKIP_ASM
// 80.10%: checked against the assembly; the behaviour is the same; retail keeps Box's address (this + 0xD00) and
// merges two more calls of drawMessageBox
void cUnknown184250::drawMessage()
{
    Box.init();
    Box.setFont(&Font);
    Box.HasShadow = 0;
    Box.setScale(1.0f, 1.0f);
    unsigned short message[200];
    unsigned short files[104];
    switch (State) {
    case 1:
        if (Delay > 0) {
            break;
        }
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        Box.Centred = 1;
        Box.RightAligned = 0;
        formatText(message, getText(0xA6), 1);
        drawMessageBox(message, 0, 0);
        break;
    case 12:
        Box.Centred = 1;
        Box.RightAligned = 0;
        drawMessageBox(getText(0x9F), 0, 0);
        break;
    case 17:
    case 18:
        Box.Centred = 1;
        Box.RightAligned = 0;
        drawMessageBox(getText(0xA0), 0, 0);
        break;
    case 19: {
        Box.Centred = 1;
        Box.RightAligned = 0;
        unsigned short* title = getText(0xAB);
        drawMessageBox(title, 0, getText(0xA7));
        break;
    }
    case 13: {
        Box.Centred = 1;
        Box.RightAligned = 0;
        unsigned short* title = getText(0xA8);
        drawMessageBox(title, 0, getText(0xA7));
        break;
    }
    case 14:
        Box.Centred = 1;
        Box.RightAligned = 0;
        formatText(message, getText(0xA1), BlocksNeeded);
        drawMessageBox(message, 0, getText(0xA7));
        break;
    case 15: {
        Box.Centred = 1;
        Box.RightAligned = 0;
        const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xA9);
        drawMessageBox(title, 0, getText(0xA7));
        break;
    }
    case 16:
        Box.Centred = 1;
        Box.RightAligned = 0;
        formatText(message, getText(0xA2), BlocksNeeded);
        if (NumFiles == 1) {
            copyText(files, getText(0xA4));
        } else {
            formatText(files, getText(0xA3), NumFiles);
        }
        drawMessageBox(message, files, getText(0xA7));
        break;
    case 20:
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", drawMessageBox__14cUnknown184250PCUsT1T1);
#ifdef SKIP_ASM
// 98.95%: checked against the assembly; the behaviour is the same; 4 bytes shorter
void cUnknown184250::drawMessageBox(const unsigned short* title, const unsigned short* message,
                                   const unsigned short* footer)
{
    float y = 96.0f;
    Box.setRect(112.0f, y, 416.0f, Font.MaxCharHeight * 4.0f);
    ASSERT(this);
    if (title) {
        Box.addText(title);
    }
    if (message) {
        Box.addText(message);
    }
    Box.getNumLines();
    D_00295E90.SetBlendMode(3);
    tRGB white;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    gShapeRenderer.setColour(white);
    Box.draw();
    if (footer) {
        float lineHeight = Font.MaxCharHeight * 1.8f;
        float x = 320.0f;
        x -= Font.textExtent(footer, 0, 1.0f) * 0.5f;
        y += (Box.getNumLines() + 1) * static_cast<float>(Font.MaxCharHeight);
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        Font.text(x, y, footer);
        y += lineHeight;
        Font.text(236.79999f, y, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x77));
        Font.text(403.2f, y, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x78));
        D_00295E90.func_0011ECD8(Texture, 1);
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        gShapeRenderer.drawTexturedRect(213.79999f, y, 20.0f, 20.0f, 0.1640625f, 0.2890625f, 0.375f, 0.25f);
        gShapeRenderer.drawTexturedRect(377.2f, y, 20.0f, 20.0f, 0.1640625f, 0.1953125f, 0.28125f, 0.25f);
    }
}
#endif

INCLUDE_ASM("bx/appman", getText__14cUnknown184250i);
#ifdef SKIP_ASM
unsigned short* cUnknown184250::getText(int id)
{
    unsigned short* text = const_cast<unsigned short*>(
        func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id));
    if (*text == '"') {
        text++;
    }
    int length = textLength(text);
    if (length && text[length - 1] == '"') {
        text[length - 1] = 0;
    }
    return text;
}
#endif

INCLUDE_ASM("bx/appman", copyWords__FPcPCci);
#ifdef SKIP_ASM
// Copies size bytes four at a time and returns the end of the copy.
char* copyWords(char* dest, const char* source, int size)
{
    char* end = dest + size;
    do {
        int value = func_0023BA54(source, 4);
        source += 4;
        func_0023BA9C(dest, value, 4);
        dest += 4;
        size -= 4;
    } while (size > 0);
    return end;
}
#endif

INCLUDE_ASM("bx/appman", copyBytes__FPcPCci);
#ifdef SKIP_ASM
void copyBytes(char* dest, const char* source, int size)
{
    do {
        *dest++ = *source++;
    } while (--size);
}
#endif

INCLUDE_ASM("bx/appman", copyMatch__FPcUli);
#ifdef SKIP_ASM
// Copies length bytes from distance bytes back and returns the end of the copy.
char* copyMatch(char* dest, unsigned long distance, int length)
{
    char* end;
    if (distance < 4) {
        end = dest + length;
        if (distance == 1) {
            memset(dest, static_cast<unsigned char>(dest[-1]), length);
        } else {
            copyBytes(dest, dest - static_cast<int>(distance), length);
        }
    } else {
        end = copyWords(dest, dest - static_cast<int>(distance), length);
    }
    return end;
}
#endif

INCLUDE_ASM("bx/appman", unpackRefPack__FPCUcPci);
#ifdef SKIP_ASM
// 61.60%: checked against the assembly; the behaviour is the same; the unpacker's variables are allocated differently
// Unpacks a RefPack stream (EA's compression) and returns the size of the data.
int unpackRefPack(const unsigned char* source, char* dest, int unpack)
{
    int size = 0;
    if (source) {
        int header = func_0023BA54(source, 4);
        source += 2;
        if (header & 1) {
            source += 3;
        }
        size = (source[0] << 16) + (source[1] << 8) | source[2];
        source += 3;
        if (unpack) {
            int past;
            func_0023BA9C(&past, func_0023BA54(dest + size, 4), 4);
            for (;;) {
                unsigned long first = static_cast<unsigned int>(func_0023BA54(source, 4));
                unsigned long distance;
                int length;
                if (!(first & 0x80)) {
                    source += 2;
                    int literal = first & 3;
                    func_0023BA9C(dest, func_0023BA54(source, 4), 4);
                    source += literal;
                    dest += literal;
                    distance = ((first << 3) & 0x300) + ((first >> 8) & 0xFF) + 1;
                    length = ((first >> 2) & 7) + 3;
                } else if (!(first & 0x40)) {
                    source += 3;
                    int literal = (first >> 14) & 3;
                    func_0023BA9C(dest, func_0023BA54(source, 4), 4);
                    dest += literal;
                    source += literal;
                    distance = (first & 0x3F00) + (((first >> 16) & 0xFF) + 1);
                    length = (first & 0x3F) + 4;
                } else if (!(first & 0x20)) {
                    source += 4;
                    int literal = first & 3;
                    func_0023BA9C(dest, func_0023BA54(source, 4), 4);
                    source += literal;
                    dest += literal;
                    length = (((first << 6) & 0x300) | (first >> 24)) + 5;
                    distance = (((first << 12) & 0x10000) + ((first >> 16) & 0xFF)) + ((first & 0xFF00) + 1);
                } else {
                    source++;
                    unsigned int code = first & 0xFF;
                    if (code >= 0xFC) {
                        int literal = first & 3;
                        while (literal) {
                            *dest++ = *source++;
                            literal--;
                        }
                        func_0023BA9C(dest, func_0023BA54(&past, 4), 4);
                        break;
                    }
                    int count = ((first & 0x1F) + 1) << 2;
                    copyWords(dest, reinterpret_cast<const char*>(source), count);
                    source += count;
                    dest += count;
                    continue;
                }
                dest = copyMatch(dest, distance, length);
            }
        }
    }
    return size;
}
#endif

INCLUDE_ASM("bx/appman", _$_12cApplication);
#ifdef SKIP_ASM
cApplication::~cApplication()
{
}
#endif

INCLUDE_ASM("bx/appman", _GLOBAL_$D$__12cApplication);

INCLUDE_ASM("bx/appman", _GLOBAL_$I$__12cApplication);
#ifdef SKIP_ASM
cApplication D_002852F8;
#endif

INCLUDE_ASM("bx/appman", func_00185D48__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
void c2DRender::func_00185D48(const tRGB& colour)
{
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("bx/appman", PurgeTextures__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::PurgeTextures()
{
    D_002913B0.PurgeTextures();
}
#endif

INCLUDE_ASM("bx/appman", UploadTextures__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::UploadTextures()
{
    D_002913B0.UploadTextures();
}
#endif

INCLUDE_ASM("bx/appman", InitTextures__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::InitTextures(int value)
{
    D_002913B0.InitTextures(value);
}
#endif

INCLUDE_ASM("bx/appman", func_00185D88__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_00185D88(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("bx/appman", func_00185DA8__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00185DA8(int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("bx/appman", func_00185DB8__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::func_00185DB8(int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("bx/appman", func_00185DC8__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00185DC8(int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("bx/appman", func_00185DD8__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00185DD8(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("bx/appman", DrawFrame__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::DrawFrame()
{
    D_002913B0.DrawFrame();
}
#endif

INCLUDE_ASM("bx/appman", func_00185E38__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00185E38(void* block)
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

INCLUDE_ASM("bx/appman", setRGB__12tUnknownARGBfff);
#ifdef SKIP_ASM
// tARGB(r, g, b), with an assertion on the channels.
void tUnknownARGB::setRGB(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    A = 1.0f;
    R = r;
    G = g;
    B = b;
}
#endif

#ifdef SKIP_ASM
// The big files' handles.
int D_002C4DB0 = 0;
int D_002C4DB4 = 0;
int D_002C4DB8 = 0;
int D_002C4DBC = 0;
int D_002C4DC0 = 0;
int D_002C4DC4 = 0;
#endif
