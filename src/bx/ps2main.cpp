#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00256188.h"
#include "bx/appman.h"
#include "render/unknown295e90.h"
#include "eeasm.h"
#include "memclass.h"
#include "stdarg.h"
#include "string.h"

// The program's start on the PlayStation 2 (SSX Tricky's bx/ps2main): the stack and heap check, the loading of
// the I/O processor's modules, the set-up of the libraries, and main. The execution manager is not in this file.

struct tUnknownClock { // the disc drive library's clock (sceCdCLOCK)
    unsigned char Status;
    unsigned char Second;
    unsigned char Minute;
    unsigned char Hour;
    unsigned char Pad;
    unsigned char Day;
    unsigned char Month;
    unsigned char Year;
};

// The bounds of the space before the heap and of the stack, filled with a marker.
extern unsigned int* gPreHeapEnd;
extern unsigned int* gPreHeapStart;
extern unsigned int* gPostHeapStart;
extern unsigned int* gPostHeapEnd;
extern void (*gAbortHandler)(const char* format, ...); // the library's abort handler
extern int gNoDiscFileSystem;
extern const char* gAbortFile; // where an abort was raised: the file and the line, when known
extern int gAbortLine;

void debug_printf(const char* format, ...); // the file's printing function
void abortHandler(const char* format, ...);
void setBootColour(unsigned int colour); // empty here (descriptive: it marks each step with a colour)
void func_0018A278(int argc, char** argv);
void initLibraries();
void runApplication(char* path);
void bxShutdown();
void bxInit();
void BXsrand(unsigned int seed);
void SSXAUDIO_Init();
void SSXAUDIO_DeInit();

void ASYNCFILE_restore();
void ASYNCFILE_init(int a, int b);
extern "C" {
// Not named yet, in units that are not split.
void func_001BD2F8(cUnknown295E90* graphics);
void func_001BD318(cUnknown295E90* graphics);
void REAL__inittimer(int rate);
void FILE_setcurrentpath(const char* path); // the file system's current path
void FILESYS_init(int a, int b, int c);
void MEM_initadr(void* start, int size); // the heap
void REAL_exit();
void SYNCTASK_run(int value);
void THREAD_init(int value);
void* func_00243F08(int value); // the registers of a DMA channel
void func_002469C8(int value);
void func_00249218(int value);
void func_00249C18(tUnknownClock* clock);
void func_00250FD8();
int func_002645C0(); // the end of the heap's memory
void func_00266A80(int value);
void func_00267A60();
int func_00268630(const char* path, int length, const char* arguments); // loads a module
int func_00268AB0(); // whether the processor has restarted
int func_00268AF8(const char* path); // restarts it with an image
int func_0025E828(const char* format, va_list args);             // the C library's vprintf
int func_0025E858(char* dest, const char* format, va_list args); // and vsprintf
void* func_00259AC0(int size); // the C library's malloc
void func_00259AE8(void* block); // and free
}
#endif

INCLUDE_ASM("bx/ps2main", func_0018A278__FiPPc);
#ifdef SKIP_ASM
void func_0018A278(int argc, char** argv)
{
}
#endif

INCLUDE_ASM("bx/ps2main", markUnusedMemory__FPUiT0T0);
#ifdef SKIP_ASM
// Fills the space before the heap and the stack below this frame with a marker, for reportUsedMemory to measure.
void markUnusedMemory(unsigned int* preHeapEnd, unsigned int* preHeapStart, unsigned int* stackBase)
{
    unsigned int here[4];
    gPreHeapEnd = preHeapEnd;
    gPreHeapStart = preHeapStart;
    gPostHeapStart = stackBase;
    gPostHeapEnd = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned int>(here) | 0xFFFF);
    for (unsigned int* p = preHeapStart; p < preHeapEnd; p++) {
        *p = 0xDEAFC0ED;
    }
    for (unsigned int* q = stackBase; q < here - 0x100; q++) {
        *q = 0xDEAFC0ED;
    }
}
#endif

INCLUDE_ASM("bx/ps2main", reportUsedMemory__Fv);
#ifdef SKIP_ASM
// Reports how much of both was used.
void reportUsedMemory()
{
    if (!gPreHeapEnd) {
        return;
    }
    unsigned int* p = gPreHeapEnd - 1;
    for (; p >= gPreHeapStart; p--) {
        if (*p != 0xDEAFC0ED) {
            break;
        }
    }
    debug_printf("Pre heap space used: %d\n", p - gPreHeapStart);
    p = gPostHeapStart;
    while (*p == 0xDEAFC0ED) {
        p++;
    }
    debug_printf("Post heap space used: %d\n", gPostHeapEnd - p);
}
#endif

// The abort handlers and the printing functions are variadic, which cannot match yet (docs/notes/
// tricky_differences.md, point 50).
INCLUDE_ASM("bx/ps2main", abortMessage__FPCce);
#ifdef SKIP_ASM
// 92.3%: checked against the assembly; the behaviour is the same; variadic, which cannot match yet
// (tricky_differences.md, point 50).
// The abort message handler: prints the message and where it was raised, waits, and stops the program.
void abortMessage(const char* format, ...)
{
    char message[0x400] = "abortmessage: ";
    if (format) {
        va_list args;
        va_start(args, format);
        func_0025E858(message + libc__strlen(message), format, args);
    }
    if (gAbortFile) {
        debug_printf("FILE %s LINE %d\n", gAbortFile, gAbortLine);
    }
    for (int i = 200000000; --i != 0;) {
    }
    EE_BREAK(0, 0);
}
#endif

INCLUDE_ASM("bx/ps2main", printMessage__FPCce);
#ifdef SKIP_ASM
// 74.4%: checked against the assembly; the behaviour is the same; variadic (tricky_differences.md, point 50).
void printMessage(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_0025E828(format, args);
}
#endif

INCLUDE_ASM("bx/ps2main", func_0018A540__Fv);
#ifdef SKIP_ASM
int func_0018A540()
{
    return 0;
}
#endif

INCLUDE_ASM("bx/ps2main", abortHandler__FPCce);
#ifdef SKIP_ASM
// 91.8%: checked against the assembly; the behaviour is the same; variadic (tricky_differences.md, point 50).
// The library's abort handler: prints the message and where it was raised, waits, and stops the program.
void abortHandler(const char* format, ...)
{
    char message[0x400] = "REAL abort: ";
    if (format) {
        va_list args;
        va_start(args, format);
        func_0025E858(message + libc__strlen(message), format, args);
    }
    if (gAbortFile) {
        debug_printf("FILE %s LINE %d\n", gAbortFile, gAbortLine);
    }
    for (int i = 200000000; --i != 0;) {
    }
    EE_BREAK(0, 0);
}
#endif

INCLUDE_ASM("bx/ps2main", initLibraries__Fv);
#ifdef SKIP_ASM
// Sets up the libraries (SSX Tricky's bxInit).
void initLibraries()
{
    setBootColour(0x808000);
    gAbortHandler = abortHandler;
    setBootColour(0x808080);
    THREAD_init(0);
    setBootColour(0x8000);

    // The heap starts 0x800 bytes above where malloc's own begins.
    void* mallocHeap = func_00259AC0(0x400);
    func_00259AE8(mallocHeap);
    int heapStart = ((reinterpret_cast<int>(mallocHeap) + 0x3F) & -0x40) + 0x800;
    int heapSize = func_002645C0() - heapStart;
    debug_printf("Memory start/size: %p/%d\n", heapStart, heapSize);
    int heapEnd = heapStart + heapSize;
    for (unsigned int* p = reinterpret_cast<unsigned int*>(heapStart); p < reinterpret_cast<unsigned int*>(heapEnd);
         p++) {
        *p = 0xDEAFC0DE;
    }
    MEM_initadr(reinterpret_cast<void*>(heapStart), heapSize);
    markUnusedMemory(reinterpret_cast<unsigned int*>(heapStart), static_cast<unsigned int*>(mallocHeap),
                  reinterpret_cast<unsigned int*>(heapStart + heapSize));
    setBootColour(0x20);
    REAL__inittimer(0x3C);
    setBootColour(0x2000);
    gNoDiscFileSystem = 0;
    FILESYS_init(0x30, 0, 0x20);
    FILE_setcurrentpath("cd:");
    setBootColour(0x200000);
    debug_printf("REAL file system initialised\n");
    ASYNCFILE_init(0x10, 0);
    setBootColour(0x200020);
    gPatchTessellator.Channel = func_00243F08(0);
    gPatchTessellator.uploadVu0BootProgram();
    setBootColour(0x2020);
    func_001BD2F8(&D_00295E90);
    debug_printf("Renderer initialised\n");
    SYNCTASK_run(0);
    SSXAUDIO_Init();
    debug_printf("audio initialised\n");
}
#endif

INCLUDE_ASM("bx/ps2main", runApplication__FPc);
#ifdef SKIP_ASM
// Runs the application.
void runApplication(char* path)
{
    D_002852F8.Init(path);
    D_002852F8.Run();
    D_002852F8.Purge();
}
#endif

INCLUDE_ASM("bx/ps2main", bxShutdown__Fv);
#ifdef SKIP_ASM
void bxShutdown()
{
    ASYNCFILE_restore();
    func_001BD318(&D_00295E90);
    SSXAUDIO_DeInit();
    REAL_exit();
}
#endif

INCLUDE_ASM("bx/ps2main", setBootColour__FUi);
#ifdef SKIP_ASM
void setBootColour(unsigned int colour)
{
}
#endif

INCLUDE_ASM("bx/ps2main", bxInit__Fv);
#ifdef SKIP_ASM
// Restarts the I/O processor and loads its modules, seeds the random numbers from the clock (the first half of
// SSX Tricky's bxInit).
void bxInit()
{
    setBootColour(0xFF);
    func_00266A80(0);
    setBootColour(0x80FF80);
    func_00249218(0);
    setBootColour(0x80FFFF);
    debug_printf("Rebooting IOP: IOPRP16.IMG\n");
    while (!func_00268AF8("cdrom0:\\DATA\\MODULES\\IOPRP16.IMG;1")) {
    }
    setBootColour(0x80FF80);
    while (!func_00268AB0()) {
    }
    setBootColour(0xFF80FF);
    debug_printf("Done rebooting IOP.\n");
    func_00266A80(0);
    setBootColour(0xFF00);
    func_00249218(0);
    func_00267A60();
    setBootColour(0xFF00FF);
    debug_printf("Loading SIO2MAN.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\SIO2MAN.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0xFFFF00);
    debug_printf("Loading PADMAN.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\PADMAN.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0xFF0000);
    debug_printf("Loading LIBSD.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\LIBSD.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0x80);
    debug_printf("Loading SDRDRV.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\SDRDRV.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0x8000);
    debug_printf("Loading SNDDRV.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\SNDDRV.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0x8080);
    debug_printf("Loading MCMAN.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\MCMAN.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0x808080);
    debug_printf("Loading MCSERV.IRX\n");
    while (func_00268630("cdrom0:\\DATA\\MODULES\\MCSERV.IRX;1", 0, 0) < 0) {
    }
    setBootColour(0x1060C0);
    func_00250FD8();
    setBootColour(0x800000);
    func_002469C8(0);
    setBootColour(0x8020F0);

    tUnknownClock clock;
    func_00249C18(&clock);
    BXsrand(reinterpret_cast<unsigned int*>(&clock)[0] ^ (reinterpret_cast<unsigned int*>(&clock)[1] << 3));
    debug_printf("Execution time: %02d/%02d/%02d %02d:%02d:%02d\n", (clock.Day & 0xF) + (clock.Day >> 4) * 10,
                  (clock.Month & 0xF) + (clock.Month >> 4) * 10, (clock.Year & 0xF) + (clock.Year >> 4) * 10,
                  (clock.Hour & 0xF) + (clock.Hour >> 4) * 10, (clock.Minute & 0xF) + (clock.Minute >> 4) * 10,
                  (clock.Second & 0xF) + (clock.Second >> 4) * 10);
}
#endif

INCLUDE_ASM("bx/ps2main", main);
#ifdef SKIP_ASM
int main(int argc, char** argv)
{
    setBootColour(0x2080FF);
    bxInit();
    func_0018A278(argc, argv);
    initLibraries();
    runApplication(argv[0]);
    bxShutdown();
    return 0;
}
#endif

INCLUDE_ASM("bx/ps2main", debug_printf__FPCce);
#ifdef SKIP_ASM
// 74.4%: checked against the assembly; the behaviour is the same; variadic (tricky_differences.md, point 50).
// The file's printing function.
void debug_printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_0025E828(format, args);
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
extern "C" int returnZero(void);
const char* gAbortFile = 0;
int gAbortLine = 0;
void (*gAbortHandler)(const char* format, ...) = reinterpret_cast<void (*)(const char*, ...)>(returnZero);
unsigned int* gPreHeapEnd;
unsigned int* gPreHeapStart;
unsigned int* gPostHeapStart;
unsigned int* gPostHeapEnd;
#endif
