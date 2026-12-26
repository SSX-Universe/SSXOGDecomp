#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "main/gametable.h"
#include "bx/asyncbigfile.h"
#include "fe/fe3dmodule.h"
#include "bx/bxutil.h"
#include "eeasm.h"
#include "eekernel.h"
#include "main/game.h"
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/font.h"
#include "render/ps2bezierman.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "string.h"
#include "ui/textblock.h"
#include "util/bxps2memcard.h"
#include "main/memcard.h"
#include "main/textids.h"
#include "filesys.h"
#include "animation/animbank.h"

extern "C" {
void FILESYS_addbigsync(const char* path, int flags, int priority, int* handle);
void FILESYS_delbigsync(int handle, int priority);

void sprintf(char* dest, const char* format, ...);
int geti(const void* source, int size); // reads size bytes at any alignment
void puti(void* dest, int value, int size); // and writes them
int MEM_checksum(const void* data, int size); // a checksum
SHAPE* SHAPE_findentry(void* file, const char* name); // finds a shape in a shape file
}

void reportUsedMemory();
void debug_printf(const char* format, ...); // this game's printf
int libc__strlen(const char* path);
void createMdfPools();
void freeMdfPools();
void clearAsyncBigFileRequests();
const unsigned short* LOCALE_getstr(cTextTable* table, int id);
int textLength(const unsigned short* text); // its length
void copyText(unsigned short* dest, const unsigned short* source);
void formatText(unsigned short* dest, const unsigned short* format, ...);

extern cPadCache gPadCache;
extern int mb_default; // the current memory class
extern int _gp; // the value of $gp

// The front end (fe/fe3dmodule). Size 0x4F8.
struct tAppColour {
    void setRGB(float r, float g, float b);

    float A;
    float R;
    float G;
    float B;
};

int onVBlankInterrupt(int cause);
char* copyWords(char* dest, const char* source, int size);
void copyBytes(char* dest, const char* source, int size);
// The big files' handles
extern int gAnimBigFile, gModelBigFile, gTextureBigFile, gAudioBigFile, gMusicBigFile, gSpeechBigFile;


extern cGameData gGameData;

// Descriptive name: an inline of the original, inferred from retail's two-step address.
static inline tRaceRoster& getRace()
{
    return gGameData.Roster;
}

// The thread that reads the pads and steps the loading screen once a frame (SSX Tricky's cPS2ExecutionMan is a
// later, virtual version). Size 0x400C.
class cPadReadThread {
public:
    void startReadThread();
    void terminate();
    void signalRead(int read);
    static int threadEntry(void* arg);
    int run(); // never returns

    /* 0x0000 */ char Stack[0x4000];
    /* 0x4000 */ int ThreadId;
    /* 0x4004 */ int SemaId;
    /* 0x4008 */ volatile int Read;
};
static cPadReadThread gPadReadThread;

// Descriptive names: what the start-up memory card screen is doing.
enum tBootCardState {
    kBootCard_Start = 0,
    kBootCard_CheckCard = 1, // waits for the card's state
    kBootCard_TestCard = 2,
    kBootCard_FindSettings = 3,
    kBootCard_4 = 4, // never set
    kBootCard_OpenSettings = 5,
    kBootCard_ReadSettings = 6,
    kBootCard_CloseSettings = 7,
    kBootCard_FindReplays = 8,
    kBootCard_9 = 9,          // never set
    kBootCard_CheckAgain = 10, // the player doesn't want to start without the card
    kBootCard_TestAgain = 11,
    // Messages; the first and the two about the card go away by themselves.
    kBootCard_NotFormatted = 12,
    kBootCard_SettingsCorrupt = 13,
    kBootCard_NoGameSpace = 14,
    kBootCard_ReplayCorrupt = 15,
    kBootCard_NoReplaySpace = 16,
    kBootCard_NoCard = 17,
    kBootCard_WrongCard = 18, // not a PS2's; the same message
    kBootCard_CardError = 19,
    kBootCard_Finished = 20
};

// Descriptive names: how much of the card each kind of file takes, in KB.
enum { kSettingsBlocks = 0x8F, kReplayBlocks = 0x4CA };

// The memory card screen shown at start-up, on the stack of runMemoryCardScreen. Size 0x33C0.
class cMemCardBootScreen {
public:
    cMemCardBootScreen();
    ~cMemCardBootScreen();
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
    /* 0x003C */ int State; // a tBootCardState
    /* 0x0040 */ int Timer; // frames until the state ends
    /* 0x0044 */ int BlocksNeeded; // for the message
    /* 0x0048 */ int NumFiles; // how many replays there are, for the message
    /* 0x004C */ int Delay; // frames until the first message shows
    /* 0x0050 */ int CardChanged;
    /* 0x0054 */ int HasSettings; // the card has settings that can be read; nothing looks at it
    /* 0x0058 */ char Unknown58[0x28];
    /* 0x0080 */ cPS2MemCard Card;
    /* 0x0D00 */ cTextBlock Box;
    /* 0x214C */ tTableOptions SavedOptions; // as read from the card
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

// Descriptive names, all inferred: the draw state's tint (128 is 1.0) and the brightness.
static inline tRGB getTint(cPS2GraphicsMan* graphics)
{
    tRGB colour;
    colour.R = static_cast<float>(graphics->RGBAScale[0]) * (1.0f / 128.0f);
    colour.G = static_cast<float>(graphics->RGBAScale[1]) * (1.0f / 128.0f);
    colour.B = static_cast<float>(graphics->RGBAScale[2]) * (1.0f / 128.0f);
    return colour;
}

static inline void setBrightness(cPS2GraphicsMan* graphics, float brightness)
{
    graphics->FilterBrightness = clampColour(brightness, 2.0f);
}

// The tint's alpha, which only some callers set. Retail keeps the conversion's call although it knows the result.
static inline void setTintAlpha(cPS2GraphicsMan* graphics, float alpha)
{
    graphics->RGBAScale[3] = static_cast<unsigned int>(clampColour(alpha, 1.0f) * 128.0f);
}

static inline void setTint(cPS2GraphicsMan* graphics, tRGB colour)
{
    graphics->RGBAScale[0] = static_cast<unsigned int>(clampColour(colour.R, 1.0f) * 128.0f);
    graphics->RGBAScale[1] = static_cast<unsigned int>(clampColour(colour.G, 1.0f) * 128.0f);
    graphics->RGBAScale[2] = static_cast<unsigned int>(clampColour(colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("bx/appman", __12cApplication);
#ifdef SKIP_ASM
// Without a text table.
cApplication::cApplication()
{
    TextTable = 0;
    TextTableSize = 0;
    Unknown77C = 1;
    Unknown780 = 1;
    ShowsFrameRate = 0;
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
    gApplication.OnVBlankEnd();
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

INCLUDE_ASM("bx/appman", startReadThread__14cPadReadThread);
#ifdef SKIP_ASM
// 95.06%: checked against the assembly; the behaviour is the same; the ThreadParam stores are scheduled in another
// order
void cPadReadThread::startReadThread()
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
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    StartThread(ThreadId, this);
}
#endif

INCLUDE_ASM("bx/appman", terminate__14cPadReadThread);
#ifdef SKIP_ASM
// Ends the thread and frees what it had.
void cPadReadThread::terminate()
{
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
}
#endif

INCLUDE_ASM("bx/appman", signalRead__14cPadReadThreadi);
#ifdef SKIP_ASM
// Wakes the thread, from the interrupt; read: whether the pads may be read.
void cPadReadThread::signalRead(int read)
{
    Read = read;
    iSignalSema(SemaId);
}
#endif

INCLUDE_ASM("bx/appman", threadEntry__14cPadReadThreadPv);
#ifdef SKIP_ASM
// What the thread starts with.
int cPadReadThread::threadEntry(void* arg)
{
    return static_cast<cPadReadThread*>(arg)->run();
}
#endif

INCLUDE_ASM("bx/appman", run__14cPadReadThread);
#ifdef SKIP_ASM
// For each vertical blank that counts: reads the pads and draws the loading screen, if there is one.
int cPadReadThread::run()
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
// A vertical blank: moves the clock on, and wakes the pads' thread when an update is due.
void cApplication::OnVBlankEnd()
{
    float current = FracTick;
    float rate = GameRate;
    int before = static_cast<int>(current);
    TimerTick++;
    float next = current + rate;
    int frames = static_cast<int>(next) - before;
    FracTick = next;
    if (frames) {
        ASSERT(frames < 2);
        FracTick -= frames;
        gPadReadThread.signalRead(ReadsPads != 0);
    }
}
#endif

INCLUDE_ASM("bx/appman", setReadsPads__12cApplicationi);
#ifdef SKIP_ASM
// Lets the pads be read, or not; then what was read already is dropped.
void cApplication::setReadsPads(int value)
{
    ReadsPads = value;
    if (!value) {
        while (gPadCache.GetInputs()) {
        }
    }
}
#endif

INCLUDE_ASM("bx/appman", openCourseArchive__12cApplicationi);
#ifdef SKIP_ASM
// Opens the big file of a course.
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
    Name = name;
    loadTextTable();
    gPadCache.init();
    gPadReadThread.startReadThread();
    LoadModule = 0;
    ReadsPads = 0;
    TimerTick = 0;
    FracTick = 0.0f;
    GameRate = 1.0f;
    DisableIntc(3);
    VBlankHandler = AddIntcHandler(3, onVBlankInterrupt, 0);
    EnableIntc(3);
    Unknown6F8 = 0;
    setLanguage(kLanguageAmerican);
    gGameData.init();
    runMemoryCardScreen();
    LoadModule = new ("FirstLoadMan", 0x10) cFirstLoad;
    createMdfPools();
    clearAsyncBigFileRequests();
    int memoryClass = mb_default;
    mb_default = 0;
    FILESYS_addbigsync("data/speech/speech.big", 0, 100, &gSpeechBigFile);
    FILESYS_addbigsync("data/audio/audio.big", 0, 100, &gAudioBigFile);
    FILESYS_addbigsync("data/char/mdlps2.big", 0, 100, &gModelBigFile);
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &gAnimBigFile);
    FILESYS_addbigsync("data/char/texps2.big", 0, 100, &gTextureBigFile);
    FILESYS_addbigsync("data/audio/music.big", 0, 100, &gMusicBigFile);
    FrontEnd = 0;
    Game = 0;
    mb_default = memoryClass;
    BezierMan = new ("Bezier Manager", 0) cPS2BezierMan;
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
    freeMdfPools();
    FILESYS_delbigsync(gAnimBigFile, 100);
    FILESYS_delbigsync(gModelBigFile, 100);
    FILESYS_delbigsync(gTextureBigFile, 100);
    FILESYS_delbigsync(gSpeechBigFile, 100);
    FILESYS_delbigsync(gMusicBigFile, 100);
    FILESYS_delbigsync(gAudioBigFile, 100);
    DisableIntc(3);
    RemoveIntcHandler(3, VBlankHandler);
    gPadReadThread.terminate();
    freeTextTable();
    gPadCache.purge();
    gAnimBankMan.destroyPools();
    gAnimBankMan.unloadBanks(0);
    delete BezierMan;
}
#endif

INCLUDE_ASM("bx/appman", Run__12cApplication);
#ifdef SKIP_ASM
// The front end and the races in turn, without end. A race's end shows the picture of one of the players' riders.
void cApplication::Run()
{
    debug_printf("cApplication::Run\n");
    while (1) {
        if (gGameData.NextModule & (kNext_Start | kNext_FrontEnd | kNext_CharCustom | kNext_TrackSelect)) {
            gAnimBankMan.streamFrontEndBanks();
            FrontEnd = new ("Front End", 0x80000000) tFE3DModule;
            int quit = FrontEnd->run();
            delete FrontEnd;
            FrontEnd = 0;
            reportUsedMemory();
            gAnimBankMan.unloadBanks(0);
            LoadModule = new ("TrackLoadMan", 0x10) cTrackLoad(getRace().Track);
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
        tRaceRoster* race = gGameData.getRoster();
        for (int i = 0; i < race->NumPlayers; i++) {
            tRosterEntry& entry = race->Players[i];
            if (entry.Rider >= 0 && static_cast<unsigned int>(entry.RiderRecord) < 8) {
                unsigned int candidate = entry.RiderRecord;
                found++;
                if (frand(0.0f, 1.0f) <= 1.0f / found) {
                    rider = candidate;
                }
            }
        }
        if (rider >= 8) {
            rider = BXrand() & 7;
        }
        LoadModule = new ("FELoadMan", 0x10) cFrontEndLoad(rider);
    }
}

#endif

INCLUDE_ASM("bx/appman", endLoadModule__12cApplication);
#ifdef SKIP_ASM
// Takes the loading screen away.
void cApplication::endLoadModule()
{
    if (LoadModule) {
        LoadModule->hide();
        delete LoadModule;
    }
    LoadModule = 0;
}
#endif

INCLUDE_ASM("bx/appman", loadTextTable__12cApplication);
#ifdef SKIP_ASM
// Takes memory for the texts of the largest language.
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
    ASSERT(this);
}
#endif

INCLUDE_ASM("bx/appman", freeTextTable__12cApplication);
#ifdef SKIP_ASM
// Frees it.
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
// The argument isn't used: the language is read from the member, and one it doesn't know is American.
void cApplication::loadLanguage(int language)
{
    ASSERT(TextTable);
    language = Language;
    switch (language) {
    default:
        language = kLanguageAmerican;
    case kLanguageAmerican:
    case kLanguageBritish:
        FILE_loadat("data/lang/american.loc", TextTable, TextTableSize);
        break;
    case kLanguageGerman:
        FILE_loadat("data/lang/german.loc", TextTable, TextTableSize);
        break;
    case kLanguageFrench:
        FILE_loadat("data/lang/french.loc", TextTable, TextTableSize);
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", setLanguage__12cApplicationi);
#ifdef SKIP_ASM
// Changes the language and loads its texts.
void cApplication::setLanguage(int language)
{
    Language = static_cast<tLanguage>(language);
    switch (language) {
    case kLanguageAmerican:
    case kLanguageBritish:
    default:
        loadLanguage(kLanguageAmerican);
        break;
    case kLanguageGerman:
        loadLanguage(kLanguageGerman);
        break;
    case kLanguageFrench:
        loadLanguage(kLanguageBritish); // retail's; loadLanguage doesn't look at it
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", __18cMemCardBootScreen);
#ifdef SKIP_ASM
// Loads the font and a texture.
cMemCardBootScreen::cMemCardBootScreen()
{
    gGraphicsMan.ModuleInitTextures(0);
    Font.loadFont("data/fonts/locale.sfn", 0);
    Font.ScaleY = 1.0f;
    Font.ScaleX = 1.5f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0x10);
    SHAPE* shape = SHAPE_findentry(file, "blay");
    Texture = gGraphicsMan.AddTexture(shape, "blay", 0);
    REAL__MEM_free(file);
    gGraphicsMan.ModuleUploadTextures();
    tRGB tint;
    tint.R = 1.0f;
    tint.G = 1.0f;
    tint.B = 1.0f;
    setTint(&gPS2GraphicsMan, tint);
    setTintAlpha(&gPS2GraphicsMan, 1.0f);
    State = kBootCard_Start;
    Timer = 0;
    CardChanged = 0;
    HasSettings = 0;
    BlocksNeeded = 0;
    NumFiles = 0;
    Delay = 0;
    Done = 0;
}
#endif

INCLUDE_ASM("bx/appman", _$_18cMemCardBootScreen);
#ifdef SKIP_ASM
// Closes the card and frees both.
cMemCardBootScreen::~cMemCardBootScreen()
{
    Card.CleanUp();
    Font.purge();
    gGraphicsMan.ModulePurgeTextures();
}
#endif

INCLUDE_ASM("bx/appman", run__18cMemCardBootScreen);
#ifdef SKIP_ASM
// Runs the screen until it is done, and leaves the screen black.
void cMemCardBootScreen::run()
{
    gApplication.setReadsPads(1);
    while (!Done) {
        int steps = 0;
        do {
            while (!Done && gPadCache.GetInputs()) {
                update();
                steps++;
            }
        } while (!Done && (!steps || !gPS2GraphicsMan.IsFrameReady()));
        if (!Done) {
            draw();
        }
    }
    int ready = 0; // a local: retail makes the draw state's address anew after the loop
    while (!ready) {
        ready = gPS2GraphicsMan.IsFrameReady();
    }
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, gPS2GraphicsMan.FrameWidth, gPS2GraphicsMan.FrameHeight);
    gGraphicsMan.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = gGraphicsMan.CurrentView;
    matrix->identity();
    gPS2GraphicsMan.setView(*matrix);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    gGraphicsMan.SetDrawLayer(6);
    gShapeRenderer.Depth = 0.01f;
    gGraphicsMan.SetBlendMode(3);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    tRGB black;
    setColour(black, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.setColour(black);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    gGraphicsMan.ModuleDrawFrame();
    while (!gPS2GraphicsMan.isRenderThreadIdle()) {
    }
    gApplication.setReadsPads(0);
}

#endif

INCLUDE_ASM("bx/appman", getPressedButtons__18cMemCardBootScreen);
#ifdef SKIP_ASM
// The buttons just pressed, on any pad.
int cMemCardBootScreen::getPressedButtons()
{
    int pressed = 0;
    for (int i = 0; i < gPadCache.NumPads; i++) {
        cPadDevice* pad = gPadCache.GetPad(i);
        pressed |= pad->Buttons & ~pad->LastButtons;
    }
    return pressed;
}
#endif

INCLUDE_ASM("bx/appman", update__18cMemCardBootScreen);
#ifdef SKIP_ASM
// One step: looks for a changed card and for errors, then does the state's work. The options that are read are taken
// over.
void cMemCardBootScreen::update()
{
    Card.Update();
    CardChanged = Card.CardChanged(Card.getDevice());
    int pressed = getPressedButtons();
    if (Timer > 0) {
        Timer--;
    }
    if (Delay > 0) {
        Delay--;
    }
    if (State == kBootCard_ReadSettings && (!Card.IsBusy() || CardChanged)) {
        Card.SetReadFailed();
    }
    if (!Card.IsBusy()) {
        if (CardChanged) {
            CardChanged = 0;
            setState(kBootCard_CheckCard);
            return;
        }
        if (State != kBootCard_CheckCard && Card.GetResult(Card.getDevice())) {
            if (Card.GetResult(Card.getDevice()) == kMCResult_SystemError) {
                if (State != kBootCard_NoCard) {
                    setState(kBootCard_NoCard);
                    return;
                }
            } else if (Card.GetResult(Card.getDevice()) == kMCResult_WrongCardType) {
                if (State != kBootCard_WrongCard) {
                    setState(kBootCard_WrongCard);
                    return;
                }
            } else if (Card.GetResult(Card.getDevice()) == kMCResult_NoFormat) {
                if (State != kBootCard_NotFormatted) {
                    setState(kBootCard_NotFormatted);
                    return;
                }
            } else {
                setState(kBootCard_CardError);
                return;
            }
        }
    }
    switch (State) {
    case kBootCard_Start:
        setState(kBootCard_CheckCard);
        break;
    case kBootCard_CheckCard:
        if (!Card.IsBusy() && Timer <= 0) {
            setState(kBootCard_TestCard);
        }
        break;
    case kBootCard_FindSettings:
        if (!Card.IsBusy()) {
            if (Card.GetNumFiles() <= 0) {
                HasSettings = 0;
                if (Card.GetFreeSpace(Card.getDevice()) < kSettingsBlocks) {
                    BlocksNeeded = kSettingsBlocks;
                    setState(kBootCard_NoGameSpace);
                } else {
                    setState(kBootCard_FindReplays);
                }
            } else {
                if (Card.IsFileSlotBroken(0)) {
                    HasSettings = 0;
                    setState(kBootCard_SettingsCorrupt);
                } else {
                    HasSettings = 1;
                    setState(kBootCard_OpenSettings);
                }
            }
        }
        break;
    case kBootCard_OpenSettings:
        if (Card.IsReadWaiting() == 1) {
            MEM_fill(&SavedOptions, 0, sizeof(SavedOptions));
            Card.ReadData(reinterpret_cast<char*>(&SavedOptions), sizeof(SavedOptions));
            setState(kBootCard_ReadSettings);
        }
        break;
    case kBootCard_ReadSettings:
        if (Card.IsReadWaiting() == 1) {
            Card.SetReadClose();
            if (SavedOptions.AutoLoad) {
                int checksum = SavedOptions.Checksum;
                SavedOptions.Checksum = 0;
                if (MEM_checksum(&SavedOptions, sizeof(SavedOptions)) != checksum) {
                    setState(kBootCard_SettingsCorrupt);
                    return;
                }
                MEM_copy(gGameData.getOptions(), &SavedOptions, sizeof(SavedOptions));
                gGameData.applyOptions();
                tRGB tint = getTint(&gPS2GraphicsMan);
                setBrightness(&gPS2GraphicsMan, SavedOptions.Brightness + 0.5f);
                setTint(&gPS2GraphicsMan, tint);
                if (SavedOptions.Widescreen) {
                    gPS2GraphicsMan.Widescreen = kTrue;
                } else {
                    gPS2GraphicsMan.Widescreen = kFalse;
                }
            }
            setState(kBootCard_CloseSettings);
        }
        break;
    case kBootCard_CloseSettings:
        if (!Card.IsBusy()) {
            setState(kBootCard_FindReplays);
        }
        break;
    case kBootCard_FindReplays:
        if (!Card.IsBusy() && Timer <= 0) {
            int broken = 0;
            for (int i = 0; i < Card.GetNumFiles(); i++) {
                if (Card.IsFileSlotBroken(i)) {
                    broken = 1;
                }
            }
            if (broken) {
                HasSettings = 0;
                setState(kBootCard_ReplayCorrupt);
            } else if (Card.GetNumFiles() < 4) {
                NumFiles = Card.GetNumFiles();
                if (Card.GetFreeSpace(Card.getDevice()) < kReplayBlocks) {
                    BlocksNeeded = kReplayBlocks;
                    setState(kBootCard_NoReplaySpace);
                } else {
                    setState(kBootCard_Finished);
                }
            } else {
                setState(kBootCard_Finished);
            }
        }
        break;
    case kBootCard_CheckAgain:
        if (!Card.IsBusy() && Timer <= 0) {
            setState(kBootCard_TestAgain);
        }
        break;
    case kBootCard_TestAgain:
        setState(kBootCard_TestCard);
        break;
    case kBootCard_NotFormatted:
        if (pressed & (PAD_X | PAD_START)) {
            Timer = 0;
        }
        if (Timer > 0) {
            if (!Card.IsAvailable(Card.getDevice())) {
                setState(kBootCard_NoCard);
            }
        } else {
            setState(kBootCard_Finished);
        }
        break;
    case kBootCard_NoCard:
    case kBootCard_WrongCard:
        if (pressed & (PAD_X | PAD_START)) {
            Timer = 0;
        }
        if (Timer <= 0) {
            setState(kBootCard_Finished);
        } else if (Card.IsAvailable(Card.getDevice())) {
            setState(kBootCard_CheckAgain);
        }
        break;
    case kBootCard_SettingsCorrupt:
    case kBootCard_NoGameSpace:
        if (pressed & (PAD_X | PAD_START)) {
            setState(kBootCard_FindReplays);
        }
        if (pressed & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(kBootCard_CheckAgain);
        }
        break;
    case kBootCard_ReplayCorrupt:
    case kBootCard_NoReplaySpace:
    case kBootCard_CardError:
        if (pressed & (PAD_X | PAD_START)) {
            setState(kBootCard_Finished);
        }
        if (pressed & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(kBootCard_CheckAgain);
        }
        break;
    case kBootCard_Finished:
        break;
    default:
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("bx/appman", draw__18cMemCardBootScreen);
#ifdef SKIP_ASM
// Draws a frame. The colour is black, though its name says white.
void cMemCardBootScreen::draw()
{
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, gPS2GraphicsMan.FrameWidth, gPS2GraphicsMan.FrameHeight);
    gGraphicsMan.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = gGraphicsMan.CurrentView;
    matrix->identity();
    gPS2GraphicsMan.setView(*matrix);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    gGraphicsMan.SetDrawLayer(6);
    gShapeRenderer.Depth = 0.01f;
    gGraphicsMan.SetBlendMode(3);
    gGraphicsMan.BoarderRenderSetTexture(Texture, 1);
    tRGB white;
    setColour(white, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.setColour(white);
    gShapeRenderer.drawTexturedRect(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    drawMessage();
    gGraphicsMan.ModuleDrawFrame();
}
#endif

INCLUDE_ASM("bx/appman", runMemoryCardScreen__12cApplication);
#ifdef SKIP_ASM
// Looks for the options on the memory card as the game starts.
void cApplication::runMemoryCardScreen()
{
    cMemCardBootScreen screen;
    screen.run();
}
#endif

INCLUDE_ASM("bx/appman", setState__18cMemCardBootScreeni);
#ifdef SKIP_ASM
// Starts a state.
void cMemCardBootScreen::setState(int state)
{
    State = state;
    switch (state) {
    case kBootCard_Start:
        Delay = 15;
        break;
    case kBootCard_CheckCard:
        HasSettings = 0;
        Timer = 75;
        Card.CheckDevice();
        break;
    case kBootCard_TestCard: {
        cPS2MemCard* card = &Card;
        if (card->IsAvailable(card->Device)) {
            if (card->IsFormatted(card->Device)) {
                setState(kBootCard_FindSettings);
            } else {
                setState(kBootCard_NotFormatted);
            }
        } else {
            setState(kBootCard_NoCard);
        }
        break;
    }
    case kBootCard_FindSettings: {
        cPS2MemCard* card = &Card;
        card->setFileType(kMCFileType_Settings);
        card->SaveDataSize = kSettingsSaveSize;
        card->GetDir();
        break;
    }
    case kBootCard_OpenSettings:
        Card.StartFileSlotRead(0);
        break;
    case kBootCard_FindReplays: {
        cPS2MemCard* card = &Card;
        Timer = 75;
        card->setFileType(kMCFileType_Replay);
        card->SaveDataSize = kReplaySaveSize;
        card->GetDir();
        break;
    }
    case kBootCard_CheckAgain:
        HasSettings = 0;
        Timer = 75;
        Card.CheckDevice();
        break;
    case kBootCard_NotFormatted:
    case kBootCard_NoCard:
    case kBootCard_WrongCard:
        Timer = 180;
        break;
    case kBootCard_Finished:
        Done = 1;
        break;
    }
}
#endif

INCLUDE_ASM("bx/appman", drawMessage__18cMemCardBootScreen);
#ifdef SKIP_ASM
// Draws the state's message.
void cMemCardBootScreen::drawMessage()
{
    Box.init();
    Box.setFont(&Font);
    Box.setShadow(0);
    Box.setScale(1.0f, 1.0f);
    unsigned short message[200];
    unsigned short files[104];
    switch (State) {
    case kBootCard_CheckCard:
        if (Delay > 0) {
            break;
        }
    case kBootCard_Start:
    case kBootCard_FindSettings:
    case kBootCard_4:
    case kBootCard_OpenSettings:
    case kBootCard_ReadSettings:
    case kBootCard_CloseSettings:
    case kBootCard_FindReplays:
    case kBootCard_9:
    case kBootCard_CheckAgain:
    case kBootCard_TestAgain:
        Box.setLineFlags(1, 0);
        formatText(message, getText(kOVMCCheckingAtStart), 1);
        drawMessageBox(message, 0, 0);
        break;
    case kBootCard_NotFormatted:
        Box.setLineFlags(1, 0);
        drawMessageBox(getText(kOVMCNotFormatted), 0, 0);
        break;
    case kBootCard_NoCard:
    case kBootCard_WrongCard:
        Box.setLineFlags(1, 0);
        drawMessageBox(getText(kOVMCNotDetected), 0, 0);
        break;
    case kBootCard_CardError: {
        Box.setLineFlags(1, 0);
        unsigned short* title = getText(kOVMCError);
        drawMessageBox(title, 0, getText(kOVMCWantToStart));
        break;
    }
    case kBootCard_SettingsCorrupt: {
        Box.setLineFlags(1, 0);
        unsigned short* title = getText(kOVMCGameCorrupt);
        drawMessageBox(title, 0, getText(kOVMCWantToStart));
        break;
    }
    case kBootCard_NoGameSpace:
        Box.setLineFlags(1, 0);
        formatText(message, getText(kOVMCNoGameSpace), BlocksNeeded);
        drawMessageBox(message, 0, getText(kOVMCWantToStart));
        break;
    case kBootCard_ReplayCorrupt: {
        Box.setLineFlags(1, 0);
        const unsigned short* title = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable),
                                                    kOVMCReplayCorrupt);
        drawMessageBox(title, 0, getText(kOVMCWantToStart));
        break;
    }
    case kBootCard_NoReplaySpace: {
        Box.setLineFlags(1, 0);
        formatText(message, getText(kOVMCNoReplaySpace), BlocksNeeded);
        if (NumFiles == 1) {
            copyText(files, getText(kOVMCThereIsAReplay));
        } else {
            formatText(files, getText(kOVMCThereAreReplays), NumFiles);
        }
        drawMessageBox(message, files, getText(kOVMCWantToStart));
        break;
    }
    case kBootCard_Finished:
        ASSERT(0);
    }
}

#endif

INCLUDE_ASM("bx/appman", drawMessageBox__18cMemCardBootScreenPCUsT1T1);
#ifdef SKIP_ASM
void cMemCardBootScreen::drawMessageBox(const unsigned short* title, const unsigned short* message,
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
    ASSERT(y < 0.0f);
    gGraphicsMan.SetBlendMode(3);
    tRGB white;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    gShapeRenderer.setColour(white);
    Box.draw();
    if (footer) {
        float lineHeight = Font.MaxCharHeight * 1.8f;
        float x = 320.0f;
        float height = Font.textExtent(footer, 0, 1.0f) * 0.5f; // one local for both products
        x -= height;
        int lines = Box.getNumLines() + 1;
        height = Font.MaxCharHeight;
        y += lines * height;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        Font.text(x, y, footer);
        y += lineHeight;
        Font.text(236.79999f, y, LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVYes));
        Font.text(403.2f, y, LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVNo));
        gGraphicsMan.BoarderRenderSetTexture(Texture, 1);
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        gShapeRenderer.drawTexturedRect(213.79999f, y, 20.0f, 20.0f, 0.1640625f, 0.2890625f, 0.375f, 0.25f);
        gShapeRenderer.drawTexturedRect(377.2f, y, 20.0f, 20.0f, 0.1640625f, 0.1953125f, 0.28125f, 0.25f);
    }
}
#endif

INCLUDE_ASM("bx/appman", getText__18cMemCardBootScreeni);
#ifdef SKIP_ASM
// A text without its quotes. The end is cut off in the text table itself.
unsigned short* cMemCardBootScreen::getText(int id)
{
    unsigned short* text = const_cast<unsigned short*>(
        LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), id));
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
        int value = geti(source, 4);
        source += 4;
        puti(dest, value, 4);
        dest += 4;
        size -= 4;
    } while (size > 0);
    return end;
}
#endif

INCLUDE_ASM("bx/appman", copyBytes__FPcPCci);
#ifdef SKIP_ASM
// Copies bytes one by one, so a copy may overlap the end of its source.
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
// Unpacks a RefPack stream (EA's compression) and returns the size of the data.
int unpackRefPack(const unsigned char* source, char* dest, int unpack)
{
    long size = 0;
    if (source) {
        int header = geti(source, 4);
        source += 2;
        if (header & 1) {
            source += 3;
        }
        size = (source[0] << 16) + (source[1] << 8) | source[2];
        source += 3;
        if (unpack) {
            int past;
            puti(&past, geti(dest + size, 4), 4);
            int literal;
            unsigned long first;
            for (;;) {
                first = static_cast<unsigned int>(geti(source, 4));
                if (!(first & 0x80)) {
                    unsigned long distance;
                    unsigned long length;
                    unsigned long low;
                    source += 2;
                    literal = first & 3;
                    int value = geti(source, 4);
                    source += literal;
                    char* out = dest;
                    dest += literal;
                    puti(out, value, 4);
                    low = ((first >> 8) & 0xFF) + 1;
                    distance = (first << 3) & 0x300;
                    distance += low;
                    length = ((first >> 2) & 7) + 3;
                    dest = copyMatch(dest, distance, length);
                } else if (!(first & 0x40)) {
                    unsigned long distance;
                    unsigned long length;
                    unsigned long low;
                    source += 3;
                    unsigned long second = first >> 8;
                    literal = (first >> 14) & 3;
                    int value = geti(source, 4);
                    char* out = dest;
                    dest += literal;
                    puti(out, value, 4);
                    source += literal;
                    distance = (second << 8) & 0x3F00;
                    low = ((first >> 16) & 0xFF) + 1;
                    length = (first & 0x3F) + 4;
                    distance += low;
                    dest = copyMatch(dest, distance, length);
                } else if (!(first & 0x20)) {
                    unsigned long distance;
                    unsigned long length;
                    unsigned long low;
                    source += 4;
                    literal = first & 3;
                    int value = geti(source, 4);
                    source += literal;
                    char* out = dest;
                    dest += literal;
                    puti(out, value, 4);
                    distance = (first << 12) & 0x10000;
                    distance += (first >> 16) & 0xFF;
                    low = (((first >> 8) & 0xFF) << 8) + 1;
                    distance += low;
                    length = ((first << 6) & 0x300 | (first >> 24)) + 5;
                    dest = copyMatch(dest, distance, length);
                } else {
                    source++;
                    if ((first & 0xFF) < 0xFC) {
                        literal = ((first & 0x1F) + 1) * 4;
                        copyWords(dest, reinterpret_cast<const char*>(source), literal);
                        dest += literal;
                        source += literal;
                    } else {
                        break;
                    }
                }
            }
            literal = first & 3;
            while (literal) {
                *dest++ = *source++;
                literal--;
            }
            puti(dest, geti(&past, 4), 4);
        }
    }
    return size;
}
#endif

INCLUDE_ASM("bx/appman", _$_12cApplication);
#ifdef SKIP_ASM
// Empty.
cApplication::~cApplication()
{
}
#endif

INCLUDE_ASM("bx/appman", _GLOBAL_$D$__12cApplication);

INCLUDE_ASM("bx/appman", _GLOBAL_$I$__12cApplication);
#ifdef SKIP_ASM
cApplication gApplication;
#endif

INCLUDE_ASM("bx/appman", appSetColour__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
// This file's copy of the inline function that sets the colour.
void c2DRender::appSetColour(const tRGB& colour)
{
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("bx/appman", PurgeTextures__12cGraphicsMan);
#ifdef SKIP_ASM
// The graphics manager's inline functions, in the copies that every file calls or only this one.
void cGraphicsMan::PurgeTextures()
{
    gPS2GraphicsMan.PurgeTextures();
}
#endif

INCLUDE_ASM("bx/appman", UploadTextures__12cGraphicsMan);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::UploadTextures()
{
    gPS2GraphicsMan.UploadTextures();
}
#endif

INCLUDE_ASM("bx/appman", InitTextures__12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::InitTextures(int value)
{
    gPS2GraphicsMan.InitTextures(value);
}
#endif

INCLUDE_ASM("bx/appman", appManSetTexture__12cGraphicsManii);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::appManSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("bx/appman", appManSetDrawLayer__12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::appManSetDrawLayer(int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("bx/appman", appManSetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::appManSetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("bx/appman", appManSetBlendMode__12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::appManSetBlendMode(int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("bx/appman", appManSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::appManSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("bx/appman", DrawFrame__12cGraphicsMan);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::DrawFrame()
{
    gPS2GraphicsMan.DrawFrame();
}
#endif

INCLUDE_ASM("bx/appman", appManFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void appManFreeBlock(void* block)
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

INCLUDE_ASM("bx/appman", setRGB__10tAppColourfff);
#ifdef SKIP_ASM
// tARGB(r, g, b), with an assertion on the channels.
void tAppColour::setRGB(float r, float g, float b)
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
int gAnimBigFile = 0;
int gModelBigFile = 0;
int gTextureBigFile = 0;
int gAudioBigFile = 0;
int gMusicBigFile = 0;
int gSpeechBigFile = 0;
#endif
