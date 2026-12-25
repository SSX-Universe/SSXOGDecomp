#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "eeasm.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "math/vu0micro.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/ps2intc.h"
#include "render/unknown295e90.h"

extern "C" {
void iSignalSema(int semaphore); // iSignalSema
int DisableIntc(int cause);
int RemoveIntcHandler(int cause, int id);
void FlushCache(int operation);
void func_00265110(int cause);
void func_00264310(int channel, int id);
void TerminateThread(int thread);
void DeleteThread(int thread);
void DeleteSema(int semaphore);
void func_00264600(int semaphore);
void BuildFlarePacket(class cUnknown2913B0* graphics);
void WaitSema(int semaphore);
void func_002456B8(tDrawMatrix* out, const tDrawMatrix* a, const tDrawMatrix* b);
int sprintf(char* out, const char* format, ...);
void func_00243A00(short resetMode, short interlace, short outputMode, short fieldMode); // sceGsResetGraph
}
void func_001712C0(cUnknown2913B0* graphics, int flag); // flips the pages
extern "C" void func_00243BB8(int mode, int flag);
void sendGifDma(void* packet, int count, int channel);
extern unsigned long gFinishGifPacket[];
extern unsigned long gFlipGifPacket[]; // the flip's GS packet
extern "C" short* func_00243B40(); // the readback's two GS packets

// The kernel's semaphore and thread parameters, as far as they are used here.
struct tSemaParam {
    int Count;
    int MaxCount;
    int InitCount;
    char Unknown0C[0xC];
};
struct tThreadParam {
    int Status;
    int (*Entry)(void*);
    void* Stack;
    int StackSize;
    void* GpReg;
    int InitPriority;
    int CurrentPriority;
    int Attr;
    int Option;
    char Unknown24[0xC];
};
extern "C" {
void func_00245358();
void func_00244A08();
void func_00244EB8();
void func_00243B50();
void func_00243F30(int flag);
int CreateSema(tSemaParam* param);
int CreateThread(tThreadParam* param);
void StartThread(int thread, void* arg);
void EnableIntc(int cause);
int func_002642D0(int cause, int (*handler)(int, void*, void*), int next, void* arg); // AddIntcHandler2
int func_00264300(int channel, int (*handler)(int, void*, void*), int next, void* arg); // AddDmacHandler2
void func_00265178(int channel); // EnableDmac
void SetDisplayMode(class cUnknown2913B0* graphics, int index);
}
extern char D_002C8FF0; // $gp
int RenderThreadEntry(void* arg);
int GSInterruptHandler(int cause, void* arg, void* addr);
int DMAInterruptHandler(int channel, void* arg, void* addr);
void sendGifChain(void* packet, int channel);         // sends a packet by DMA

extern int gScreenWidth; // the screen's width and height
extern int gScreenHeight;

int GetBufferBlocks(int width, int height, int frameFormat, int zFormat);

extern tUnknown2913B0Mode modes[];
extern char D_5D8[] asm("D_5D8"); // the VU1 program that draws a strip
// The object the game has at 0x7C, as far as the untextured draws use it (descriptive).
struct tDefaultTexture {
    char Unknown00[0x74];
    int Texture;
};
extern const char D_002B70C0[];
extern const char D_002B73B0[];
extern tDrawMatrix* D_00296264[];

// A display mode's numbers, after its name (descriptive names).
struct tModeNumbers {
    char Name[0x80];
    int Width;
    int Height;
    int FrameFormat;
    int ZFormat;
    int Interlaced;
};

// A transformed vertex in the array at 0x1450 (descriptive names). Size 0x30.
struct tClipVertex {
    t4Vector Position; // on the screen; w is 1 / w
    tVertexColour Colour;
    float U, V; // divided by w
    char Unknown28[4];
    int Code; // the clip outcode
};

// Descriptive names: a colour channel held to 0..1, and the colour the GS registers take (128 is 1.0).
static inline float clampUnit(float value)
{
    return value < 0.0f ? 0.0f : (1.0f < value ? 1.0f : value);
}

// ee-gcc converts inline; retail calls libgcc's routine for these (constant) ones.
extern "C" unsigned int fptoui(float value);

static inline void setColourScale(cUnknown2913B0& graphics, const tRGB& colour)
{
    graphics.Unknown22C[0] = static_cast<unsigned int>(clampUnit(colour.R) * 128.0f);
    graphics.Unknown22C[1] = static_cast<unsigned int>(clampUnit(colour.G) * 128.0f);
    graphics.Unknown22C[2] = static_cast<unsigned int>(clampUnit(colour.B) * 128.0f);
    graphics.Unknown22C[3] = fptoui(1.0f * 128.0f);
}

static inline void setClearColour(cUnknown2913B0& graphics, tRGB colour)
{
    graphics.Unknown12D4 = fptoui(colour.B * 255.0f) << 16;
}

// Descriptive name: the sides of the screen's box a projected point is outside (all flipped for one behind).
static inline int screenOutCode(const cUnknown2913B0& graphics, const t4Vector& p)
{
    int outside = 0;
    if (p.x() < graphics.Unknown1360[0]) {
        outside = 2;
    }
    if (graphics.Unknown1360[4] < p.x()) {
        outside |= 1;
    }
    if (p.y() < graphics.Unknown1360[1]) {
        outside |= 8;
    }
    if (graphics.Unknown1360[5] < p.y()) {
        outside |= 4;
    }
    if (p.w() < 0.0f) {
        outside ^= 0x2F;
    } else {
        if (p.z() > graphics.Unknown1360[2]) {
            outside |= 0x20;
        }
        if (p.z() < graphics.Unknown1360[6]) {
            outside |= 0x10;
        }
    }
    return outside;
}


// Descriptive names: a transformed vertex as the GS takes it. The colour's four words are alpha, red, green and
// blue in that order (tVertexColour names them one out).
static inline unsigned long packColour(const tVertexColour& colour)
{
    return static_cast<unsigned long>(EA::Math::floatToInt(colour.G * 128.0f))
           | (static_cast<unsigned long>(EA::Math::floatToInt(colour.B * 128.0f)) << 8)
           | (static_cast<unsigned long>(EA::Math::floatToInt(colour.A * 128.0f)) << 16)
           | (static_cast<unsigned long>(EA::Math::floatToInt(colour.R * 128.0f)) << 24);
}

static inline unsigned long packPosition(const tClipVertex& vertex)
{
    return static_cast<unsigned long>(EA::Math::floatToInt(vertex.Position.x()))
           | (static_cast<unsigned long>(EA::Math::floatToInt(vertex.Position.y())) << 16)
           | (static_cast<unsigned long>(EA::Math::floatToInt(vertex.Position.z() * vertex.Position.w())) << 32);
}

// A vertex as the strip program takes it (descriptive names). Size 0x30.
struct tStripVertex {
    float Position[4];
    int Colour[4];
    float UV[4];
};

// An entry of a view's queue (descriptive names). Size 0x100.
struct tDepthEntry {
    int Value;
    char Unknown04[8];
    float Depth;
    char Unknown10[0xF0];
};

// Descriptive name: clips the box through the matrix on VU0: 1 when it is outside, else 2 or 0 by the micro code's
// other result.
static inline int clipBox(const t4Vector& min, const t4Vector& max, const t4Matrix& matrix)
{
    int vi1;
    int vi2;
    vu0Micro320(min, max, matrix, vi1, vi2);
    int result = 1;
    if (vi2 == 0) {
        result = vi1 != 0 ? 2 : 0;
    }
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Init__14cUnknown2913B0);
#ifdef SKIP_ASM
// 84.77%: checked against the assembly; the behaviour is the same (retail calls fptoui for the alpha and then stores
// 0x80 anyway); the saved registers and the scheduling of the register writes differ.
// SSX Tricky's Init: the buffers, the DMA and interface registers, the kick thread, the interrupt handlers, the
// managers and the first display settings.
void cUnknown2913B0::Init()
{
    func_00245358();
    func_00244A08();
    func_00244EB8();
    func_00243B50();
    func_00243F30(1);
    Unknown1450 = reinterpret_cast<char*>(new ("PS2Verts", 0) tClipVertex[500]);
    Unknown1454 = 0;
    Unknown13C0 = 0;
    Unknown04 = 0;

    char* vif = new ("VifBuff", 0) char[0x198F80 * 2 + 0x40];
    Unknown1460 = vif;
    Unknown1468 = 0;
    char* base = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F);
    Unknown1464 = base;
    Unknown145C = reinterpret_cast<unsigned long*>(base);
    VifPtr = reinterpret_cast<unsigned long*>(base);
    Unknown146C = reinterpret_cast<int>(new ("Lens VifBuff", 0) char[0x8000]);
    InitFlareQueues();

    *reinterpret_cast<volatile int*>(0x1000E010) = 0xA006;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x81;
    *reinterpret_cast<volatile int*>(0x1000A000) = 0x81;
    *reinterpret_cast<volatile int*>(0x10003000) = 1;
    *reinterpret_cast<volatile int*>(0x10003C10) = 9;
    *reinterpret_cast<volatile int*>(0x10003C20) = 0;
    for (int i = 0; i < 10000; i++) {
    }
    unsigned long* scratchpad = reinterpret_cast<unsigned long*>(0x70000000);
    scratchpad[0] = 0;
    scratchpad[1] = 0;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    *reinterpret_cast<volatile int*>(0x10009010) = 0x80000000; // the empty tag above, sent from the scratchpad
    *reinterpret_cast<volatile int*>(0x10009020) = 1;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x101;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
    }

    Unknown280 = 0;
    Unknown284[0] = 0;
    Unknown284[1] = 0;
    Unknown28C = -1;
    Unknown290 = 1;
    Unknown298 = 1;
    Unknown29C = 0;
    tSemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.MaxCount = 0x10;
    sema.InitCount = 0;
    Unknown2A8 = CreateSema(&sema);
    sema.MaxCount = 1;
    sema.InitCount = 1;
    Unknown2AC = CreateSema(&sema);
    tThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.Status = 0x10;
    thread.Entry = RenderThreadEntry;
    thread.Stack = ThreadStack;
    thread.StackSize = 0x1000;
    thread.InitPriority = 5;
    thread.CurrentPriority = 5;
    thread.GpReg = &D_002C8FF0;
    thread.Attr = 0;
    thread.Option = 0;
    Unknown2B0 = CreateThread(&thread);
    DisableIntc(2);
    Unknown2A0 = func_002642D0(2, GSInterruptHandler, 0, this);
    EnableIntc(2);
    func_00265110(1);
    Unknown2A4 = func_00264300(1, DMAInterruptHandler, 0, this);
    func_00265178(1);
    StartThread(Unknown2B0, this);

    EnumerateDisplayModes();
    TexMan = new ("TEX MAN", 0) cPS2TexMan;
    TexMan->Init();
    Unknown08 = new ("REND MAN", 0) cPS2DrawStateMan;
    Unknown08->Init();
    gPS2IntC.init();
    SetDefaultDrawState();
    DitherEnable = 1;
    long dither[16] = {0, 4, 1, 5, 6, 2, 7, 3, 1, 5, 0, 4, 7, 3, 6, 2};
    SetDitherMatrix(dither);
    setClearColour(*this, tRGB(0.0f, 0.0f, 0.0f));
    Unknown228 = 1;
    Brightness = 1.0f;
    setColourScale(*this, tRGB(1.0f, 1.0f, 1.0f));
    Unknown1470 = 1.0f;
    Unknown13C4 = 0;
    SetDisplayMode(this, 3);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::Purge()
{
    DisableIntc(2);
    RemoveIntcHandler(2, Unknown2A0);
    func_00265110(1);
    func_00264310(0, Unknown2A4);
    TerminateThread(Unknown2B0);
    DeleteThread(Unknown2B0);
    DeleteSema(Unknown2A8);
    DeleteSema(Unknown2AC);
    TexMan->Purge();
    delete TexMan;
    Unknown08->Purge();
    delete Unknown08;
    gPS2IntC.purge();
    if (Unknown1450) {
        delete[] Unknown1450;
    }
    func_001CB5F0();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetBufferBlocks__Fiiii);
#ifdef SKIP_ASM
// 65.00%: checked against the assembly; the behaviour is the same; the switch table and the z-format tests are laid
// out differently.
// The number of 2 Kbyte pages a frame and its z buffer take, in 32-byte units (descriptive account).
int GetBufferBlocks(int width, int height, int frameFormat, int zFormat)
{
    int columns = (width + 0x3F) >> 6;
    int frame = 0;
    switch (frameFormat) {
    case 0x00:
    case 0x01:
    case 0x30:
    case 0x31:
        frame = columns * ((height + 0x1F) >> 5);
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        frame = columns * ((height + 0x3F) >> 6);
        break;
    }
    int depth = 0;
    if (zFormat >= 0x30) {
        if (zFormat < 0x32) {
            depth = columns * ((height + 0x1F) >> 5);
        } else if (zFormat == 0x32 || zFormat == 0x3A) {
            depth = columns * ((height + 0x3F) >> 6);
        }
    }
    return (frame * 2 + depth) << 5;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnumerateDisplayModes__14cUnknown2913B0);
#ifdef SKIP_ASM
// 85.90%: checked against the assembly; the behaviour is the same; the registers of the list loop differ.
void cUnknown2913B0::EnumerateDisplayModes()
{
    NumDisplayModes = 6;
    DisplayModes = modes;
    for (int i = 0; i < NumDisplayModes; i++) {
        tModeNumbers* mode = reinterpret_cast<tModeNumbers*>(&modes[i]);
        int bits = mode->FrameFormat == 2 ? 0x10 : mode->FrameFormat == 1 ? 0x18 : 0x20;
        float megabytes = static_cast<float>(GetBufferBlocks(mode->Width, mode->Height, mode->FrameFormat, mode->ZFormat)
                                             << 8)
                          * (1.0f / 1024.0f);
        sprintf(modes[i].Name, D_002B70C0, mode->Width, mode->Height, bits, megabytes);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode);
#ifdef SKIP_ASM

// A free function: util/debugmenu calls it by its plain name.
extern "C" void SetDisplayMode(cUnknown2913B0* graphics, int index)
{
    ASSERT(index >= 0 && index < graphics->NumDisplayModes);
    if (graphics->DisplayMode != index) {
        tModeNumbers* modes = reinterpret_cast<tModeNumbers*>(graphics->DisplayModes);
        graphics->ApplyDisplayMode(modes[index].Width, modes[index].Height, modes[index].FrameFormat,
                                modes[index].ZFormat, 0, modes[index].Interlaced != 0, 0);
        graphics->DisplayMode = index;
        graphics->UploadTextures();
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDitherMatrix__14cUnknown2913B0PCl);
#ifdef SKIP_ASM
// SSX Tricky's SetDitherMatrix.
void cUnknown2913B0::SetDitherMatrix(const long* fields)
{
    DitherMatrix.DM00 = fields[0];
    DitherMatrix.DM01 = fields[1];
    DitherMatrix.DM02 = fields[2];
    DitherMatrix.DM03 = fields[3];
    DitherMatrix.DM10 = fields[4];
    DitherMatrix.DM11 = fields[5];
    DitherMatrix.DM12 = fields[6];
    DitherMatrix.DM13 = fields[7];
    DitherMatrix.DM20 = fields[8];
    DitherMatrix.DM21 = fields[9];
    DitherMatrix.DM22 = fields[10];
    DitherMatrix.DM23 = fields[11];
    DitherMatrix.DM30 = fields[12];
    DitherMatrix.DM31 = fields[13];
    DitherMatrix.DM32 = fields[14];
    DitherMatrix.DM33 = fields[15];
    DitherMatrix.DM00Reserved = 0;
    DitherMatrix.DM01Reserved = 0;
    DitherMatrix.DM02Reserved = 0;
    DitherMatrix.DM03Reserved = 0;
    DitherMatrix.DM10Reserved = 0;
    DitherMatrix.DM11Reserved = 0;
    DitherMatrix.DM12Reserved = 0;
    DitherMatrix.DM13Reserved = 0;
    DitherMatrix.DM20Reserved = 0;
    DitherMatrix.DM21Reserved = 0;
    DitherMatrix.DM22Reserved = 0;
    DitherMatrix.DM23Reserved = 0;
    DitherMatrix.DM30Reserved = 0;
    DitherMatrix.DM31Reserved = 0;
    DitherMatrix.DM32Reserved = 0;
    DitherMatrix.DM33Reserved = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsZFormatCompatible__14cUnknown2913B0ii);
#ifdef SKIP_ASM
// GS formats: 32-, 24- and 16S-bit colour go with a 32-, 24- or 16S-bit z buffer, 16-bit colour with a 16-bit one.
int cUnknown2913B0::IsZFormatCompatible(int frameFormat, int zFormat)
{
    switch (frameFormat) {
    case 0x00:
    case 0x01:
    case 0x0A:
    case 0x30:
    case 0x31:
    case 0x3A:
        if (zFormat == 0x30 || zFormat == 0x31 || zFormat == 0x3A) {
            return 1;
        }
        break;
    case 0x02:
    case 0x32:
        if (zFormat == 0x32) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyDisplayMode__14cUnknown2913B0iiiiiii);
#ifdef SKIP_ASM
// SSX Tricky's ApplyDisplayMode: sets the display up from a mode's numbers. 0 when the formats don't go together.
int cUnknown2913B0::ApplyDisplayMode(int width, int height, int frameFormat, int zFormat, int one, int interlaced,
                                  int zero)
{
    short resetMode = one;
    short interlace = interlaced;
    short fieldMode = zero;
    if (!IsZFormatCompatible(frameFormat, zFormat)) {
        return 0;
    }
    Unknown248 = frameFormat;
    Unknown24C = zFormat;
    Unknown26C = 0;
    Unknown240 = width;
    Unknown244 = height;
    gScreenHeight = height;
    gScreenWidth = width;
    Interlace = interlace;
    FieldMode = fieldMode;
    OutputMode = 2;
    DisplayMagV = 0;
    switch (static_cast<unsigned int>(width)) {
    case 256:
        DisplayMagH = 9;
        break;
    case 320:
        DisplayMagH = 7;
        break;
    case 384:
        DisplayMagH = 6;
        break;
    case 512:
        DisplayMagH = 4;
        break;
    case 640:
        DisplayMagH = 3;
        break;
    }
    Unknown258 = static_cast<unsigned int>(Unknown240 + 0x3F) >> 6;
    switch (Unknown248) {
    case 0x00: // PSMCT32
    case 0x01: // PSMCT24
    case 0x30: // PSMZ32
    case 0x31: // PSMZ24
        DitherEnable = 0;
        FrameBufferPages = Unknown258 * (static_cast<unsigned int>(Unknown244 + 0x1F) >> 5);
        break;
    case 0x02: // PSMCT16
    case 0x0A: // PSMCT16S
    case 0x32: // PSMZ16
    case 0x3A: // PSMZ16S
        DitherEnable = 1;
        FrameBufferPages = Unknown258 * (static_cast<unsigned int>(Unknown244 + 0x3F) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(Unknown24C)) {
    case 0x30:
    case 0x31:
        ZBufferPages = Unknown258 * (static_cast<unsigned int>(Unknown244 + 0x1F) >> 5);
        break;
    case 0x32:
    case 0x3A:
        ZBufferPages = Unknown258 * (static_cast<unsigned int>(Unknown244 + 0x3F) >> 6);
        break;
    }
    FrameBufferBase = 0;
    DisplayBufferBase = FrameBufferPages;
    ZBufferPage = FrameBufferPages * 2;
    // What is left of the GS memory goes to the textures
    Unknown12C4[0] = (FrameBufferPages * 2 + ZBufferPages) << 5;
    Unknown12C4[1] = 0x4000 - Unknown12C4[0];
    Unknown12C4[2] = 0;
    if (Unknown248 == 1) {
        if (Unknown24C == 0x31) {
            Unknown12C4[3] = FrameBufferPages * 0x60;
        } else {
            Unknown12C4[3] = FrameBufferPages * 0x40;
        }
    } else {
        Unknown12C4[3] = 0;
    }
    FlushCache(0);
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // GS_CSR: clear the VSync interrupt flag
    while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
    }
    *reinterpret_cast<volatile unsigned long*>(0x12001000);
    func_00243A00(resetMode, Interlace, OutputMode, FieldMode);
    func_001712C0(this, 0);
    Unknown08->SetZBuffer(Unknown24C, ZBufferPage);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GSInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
// The start of a vertical blank (interrupt 2); arg is the manager.
int GSInterruptHandler(int cause, void* arg, void* addr)
{
    if (cause != 2) {
        EE_BREAK(0, 0);
    }
    static_cast<cUnknown2913B0*>(arg)->OnGSInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnGSInterrupt__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::OnGSInterrupt()
{
    Unknown29C++;
    if (Unknown280 == 4 && Unknown29C >= Unknown298) {
        Unknown280 = 5;
        Unknown29C = 0;
        iSignalSema(Unknown2A8);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DMAInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
// The end of a transfer on DMA channel 1 (VIF1); arg is the manager.
int DMAInterruptHandler(int channel, void* arg, void* addr)
{
    if (channel != 1) {
        EE_BREAK(0, 0);
    }
    static_cast<cUnknown2913B0*>(arg)->OnDMAInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnDMAInterrupt__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::OnDMAInterrupt()
{
    if (Unknown280 == 1) {
        Unknown280 = 2;
        iSignalSema(Unknown2A8);
        return;
    }
    if (Unknown280 == 3) {
        Unknown280 = 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__14cUnknown2913B0);
#ifdef SKIP_ASM
int cUnknown2913B0::IsFrameReady()
{
    if (Unknown284[Unknown1468] == 0 || Unknown284[Unknown1468] == 1) {
        if (Unknown284[Unknown1468] == 0) {
            Unknown284[Unknown1468] = 1;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", isRenderThreadIdle__14cUnknown2913B0);
#ifdef SKIP_ASM
int cUnknown2913B0::isRenderThreadIdle() { return Unknown280 == 0; }
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderThreadEntry__FPv);
#ifdef SKIP_ASM
// The kick thread's entry.
int RenderThreadEntry(void* graphics)
{
    return static_cast<cUnknown2913B0*>(graphics)->RunDmaKickThread();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RunDmaKickThread__14cUnknown2913B0);
#ifdef SKIP_ASM
// 95.21%: checked against the assembly; the behaviour is the same; the constants 2, 3 and 0x185 are in other
// registers.
// SSX Tricky's RunDmaKickThread.
int cUnknown2913B0::RunDmaKickThread()
{
    for (;;) {
        WaitSema(Unknown2A8);
        WaitSema(Unknown2AC);
        if (Unknown280 == 5) {
            ASSERT(Unknown284[Unknown28C] == 3);
            Unknown284[Unknown28C] = 0;
            Unknown280 = 0;
            FlipDisplayBuffers(1, 0);
        }
        if (Unknown280 == 0 && Unknown284[Unknown290] == 2) {
            ASSERT(Unknown28C != Unknown290);
            ASSERT(Unknown28C < 0 || Unknown284[Unknown28C] == 0);
            Unknown28C = Unknown290;
            Unknown284[Unknown28C] = 3;
            Unknown280 = 1;
            FlushCache(0);
            *reinterpret_cast<volatile int*>(0x10009030) = reinterpret_cast<int>(Unknown294); // D1_TADR
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        } else if (Unknown280 == 2) {
            ReadFlareDepth();
            BuildFlarePacket(this);
            Unknown280 = 3;
            FlushCache(0);
            *reinterpret_cast<volatile int*>(0x10009030) = Unknown146C;
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        }
        func_00264600(Unknown2AC);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__14cUnknown2913B0ii);
#ifdef SKIP_ASM
// 84.98%: checked against the assembly; the registers and the packet fields are the same; the order in which the
// fields are combined differs.
// SSX Tricky's FlipDisplayBuffers, without its TV format bars.
void cUnknown2913B0::FlipDisplayBuffers(int enable1, int waitVsync)
{
    Unknown26C++;
    if (!Unknown228 && (Unknown26C & 1)) {
        Unknown278 = FrameBufferBase;
        Unknown27C = DisplayBufferBase;
    } else {
        Unknown278 = DisplayBufferBase;
        Unknown27C = FrameBufferBase;
    }

    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) { // D1_CHCR busy
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) { // D2_CHCR busy
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) { // VIF1_STAT
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) { // GS_CSR FIFO not empty
    }
    if (waitVsync) {
        *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // GS_CSR: clear VSINT
        while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
        }
        *reinterpret_cast<volatile unsigned long*>(0x12001000);
    }

    // PMODE: EN1, MMOD, ALP 0xFF
    *reinterpret_cast<volatile unsigned long*>(0x12000000) =
        static_cast<unsigned long>(static_cast<unsigned int>(enable1)) | (1UL << 5) | (0xFFUL << 8);
    // SMODE2: INT, FFMD
    *reinterpret_cast<volatile unsigned long*>(0x12000020) =
        static_cast<unsigned long>(Interlace) | (static_cast<unsigned long>(FieldMode) << 1);
    // DISPFB1: FBP, FBW, PSM
    *reinterpret_cast<volatile unsigned long*>(0x12000070) =
        static_cast<unsigned long>(static_cast<unsigned int>(Unknown27C)) |
        (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 9) | (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 15);
    // DISPLAY1: DX, DY, MAGH, MAGV, DW, DH
    int fieldScale;
    if (Interlace != 0) {
        fieldScale = FieldMode == 1 ? 2 : 1;
    } else {
        fieldScale = 1;
    }
    *reinterpret_cast<volatile unsigned long*>(0x12000080) =
        static_cast<unsigned long>(*func_00243B40() ? 0x32291 : 0x19291) | (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagH)) << 23) |
        (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagV)) << 27) | (2560UL << 32) |
        (static_cast<unsigned long>((static_cast<unsigned int>(Unknown244) - 1) * fieldScale) << 44);
    *reinterpret_cast<volatile unsigned long*>(0x120000E0) = 0; // BGCOLOR

    unsigned long* start = gFlipGifPacket;
    unsigned long* p = start;
    if (Unknown228) {
        // Copy the drawn frame into the display buffer: GIF tag, 9 A+D
        p[0] = 0x1000000000000009;
        p[1] = 0xE;
        p[2] = static_cast<unsigned long>(static_cast<unsigned int>(Unknown27C)) |
               (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 16) | (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 24);
        p[3] = 0x4C;
        p[4] = 0x61;
        p[5] = 0x14;
        p[6] = static_cast<unsigned long>(static_cast<unsigned int>(Unknown278 << 5)) | (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 14) |
               (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 20) | (10UL << 26) | (9UL << 30);
        p[7] = 6;
        p[8] = 0x30002;
        p[9] = 0x47;
        p[10] = (0x80UL << 32) | 0x44;
        p[11] = 0x42;
        p[12] = 5;
        p[13] = 8;
        p[14] = (static_cast<unsigned long>(static_cast<unsigned int>(Unknown240) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(Unknown244) - 1) << 48);
        p[15] = 0x40;
        p[16] = (static_cast<unsigned long>(static_cast<unsigned int>(Unknown240) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(Unknown244) - 1) << 48);
        p[17] = 0x41;
        p[18] = 0;
        p[19] = 0x3F;
        p[20] = 0xA400000000000001;
        p[21] = 0x5353535310;
        int blend = Unknown22C[3] != 0x80;
        p[22] = (static_cast<unsigned long>(blend) << 6) | 0x11E;
        p += 23;
        *p++ = static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(Unknown22C[0]) * Brightness)) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(Unknown22C[1]) * Brightness))
                << 8) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(Unknown22C[2]) * Brightness))
                << 16) |
               (static_cast<unsigned long>(Unknown22C[3]) << 24) | (static_cast<unsigned long>(0x3F800000) << 32);
        *p++ = 8UL << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(Unknown240) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>((-(static_cast<unsigned int>(Unknown244) >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(Unknown240) << 4) | (static_cast<unsigned long>((static_cast<unsigned int>(Unknown244) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(Unknown240) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(Unknown244) >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>((static_cast<unsigned int>(Unknown244) << 4) - 8) << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(Unknown240) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(Unknown244) >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(Unknown240) << 4) | (static_cast<unsigned long>((static_cast<unsigned int>(Unknown244) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(Unknown240) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(Unknown244) >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
    }

    // The draw context: GIF tag, 16 A+D, end of packet
    *p++ = 0x1000000000008010;
    *p++ = 0xE;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(Unknown278)) | (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 24);
    *p++ = 0x4C;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(Unknown278)) | (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 24);
    *p++ = 0x4D;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(Unknown24C) - 0x30) << 24);
    *p++ = 0x4E;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(Unknown24C) - 0x30) << 24);
    *p++ = 0x4F;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(Unknown240) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(Unknown244) >> 1)) << 4) << 32);
    *p++ = 0x18;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(Unknown240) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(Unknown244) >> 1)) << 4) << 32);
    *p++ = 0x19;
    *p++ = 0;
    *p++ = 0x4A;
    *p++ = 0;
    *p++ = 0x4B;
    *p++ = 0x80UL << 32;
    *p++ = 0x3B;
    *p++ = 1;
    *p++ = 0x1A;
    *p++ = 1;
    *p++ = 0x46;
    *p++ = static_cast<unsigned int>(DitherEnable);
    *p++ = 0x45;
    *p++ = *reinterpret_cast<unsigned long*>(&DitherMatrix);
    *p++ = 0x44;
    *p++ = 0;
    *p++ = 0x49;
    *p++ = 0;
    *p++ = 0x22;
    *p++ = 0;
    *p++ = 0x3F;
    int x0 = (0x800 - (static_cast<unsigned int>(static_cast<unsigned int>(Unknown240)) >> 1)) << 4;
    int y0 = (0x800 - (static_cast<unsigned int>(static_cast<unsigned int>(Unknown244)) >> 1)) << 4;
    int x1 = (0x800 + (static_cast<unsigned int>(static_cast<unsigned int>(Unknown240)) >> 1)) << 4;
    int y1 = (0x800 + (static_cast<unsigned int>(static_cast<unsigned int>(Unknown244)) >> 1)) << 4;
    *p++ = 0x1000000000008006;
    *p++ = 0xE;
    *p++ = 0x30000;
    *p++ = 0x47;
    *p++ = 6;
    *p++ = 0;
    *p++ = static_cast<unsigned long>(Unknown12D4 | 0x80000000) | (0x3F800000UL << 32);
    *p++ = 1;
    *p++ = static_cast<unsigned long>(x0) | (static_cast<unsigned long>(y0) << 16);
    *p++ = 5;
    *p++ = static_cast<unsigned long>(x1) | (static_cast<unsigned long>(y1) << 16);
    *p++ = 5;
    *p++ = 0x500AD;
    *p++ = 0x47;
    ASSERT((p - start) < 500);
    FlushCache(0);
    sendGifDma(gFlipGifPacket, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CopyFrameBuffer__14cUnknown2913B0iiiiii);
#ifdef SKIP_ASM
int cUnknown2913B0::CopyFrameBuffer(int a, int b, int c, int d, int e, int f)
{
    int first = 0;
    int second = 0;
    switch (e) {
    case 0:
        first = Unknown278 << 5;
        break;
    case 1:
        first = Unknown27C << 5;
        break;
    case 2:
        first = Unknown12C4[0];
        break;
    }
    switch (f) {
    case 0:
        second = Unknown278 << 5;
        break;
    case 1:
        second = Unknown27C << 5;
        break;
    case 2:
        second = Unknown12C4[0];
        break;
    }
    CopyImage(first, second, c, d, Unknown240, Unknown248, a, b);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CopyImage__14cUnknown2913B0iiiiiiii);
#ifdef SKIP_ASM
// 47.42%: checked against the assembly; the same stores and size; the constants are built in another order and sit in
// other registers.
// Copies a rectangle from one place in GS memory to another: both buffers have the width and format given.
void cUnknown2913B0::CopyImage(int src, int dst, int w, int h, int width, int psm, int x, int y)
{
    unsigned long* packet = VifPtr;
    VifPtr = packet + 20;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x5000000600000000UL;
    packet[0] = 0x10000008;
    packet[5] = 0xE;
    packet[6] = static_cast<unsigned long>(src) | (static_cast<unsigned long>(width >> 6) << 16) |
                (static_cast<unsigned long>(psm) << 24) | (static_cast<unsigned long>(dst) << 32) |
                (static_cast<unsigned long>(width >> 6) << 48) | (static_cast<unsigned long>(psm) << 56);
    packet[4] = 0x1000000000008005UL;
    packet[7] = 0x50; // BITBLTBUF
    packet[8] = static_cast<unsigned long>(x) | (static_cast<unsigned long>(y) << 16) |
                (static_cast<unsigned long>(x) << 32) | (static_cast<unsigned long>(y) << 48);
    packet[9] = 0x51; // TRXPOS
    packet[10] = static_cast<unsigned long>(w) | (static_cast<unsigned long>(h) << 32);
    packet[11] = 0x52; // TRXREG
    packet[12] = 2;
    packet[13] = 0x53; // TRXDIR: within GS memory
    packet[14] = 0;
    packet[15] = 0x3F; // TEXFLUSH
    packet[16] = 0;
    packet[17] = 0x1300000000000000UL;
    Unknown08->AddDMA(packet, packet + 18, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", QueueImageUpload__14cUnknown2913B0iiiiiiii);
#ifdef SKIP_ASM
// 94.61%: checked against the assembly; the behaviour is the same; registers differ, and ours keeps one more of the
// packet's addresses on the stack.
// The same upload as UploadImageRows, built in the frame's packet buffer and queued with the draw state instead of
// being sent at once: every DMA tag carries a VIF DIRECT code and refers to its strip of the image.
void cUnknown2913B0::QueueImageUpload(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
{
    int bpr = 0;

    switch (psm) {
    case 0:
        bpr = w << 2;
        break;
    case 1:
        bpr = w * 3;
        break;
    case 2:
    case 10:
        bpr = w << 1;
        break;
    case 0x13:
        bpr = w;
        break;
    case 0x14:
        bpr = w >> 1;
        break;
    }

    unsigned long* start = VifPtr;
    do {
        int rows = 0x7FFF0 / bpr;
        if (height < rows) {
            rows = height;
        }
        int size = bpr * rows;
        int qwc = size >> 4;
        unsigned long code = static_cast<unsigned long>((qwc + 7) | 0x50000000) << 32;
        *VifPtr++ = 0x10000008;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = code;
        *VifPtr++ = 0x1000000000000005UL;
        *VifPtr++ = 0xE;
        *VifPtr++ = (static_cast<unsigned long>(dbp) << 32) | (static_cast<unsigned long>(dbw >> 6) << 48) |
                    (static_cast<unsigned long>(psm) << 56);
        *VifPtr++ = 0x50; // BITBLTBUF
        *VifPtr++ = (static_cast<unsigned long>(dsax) << 32) | (static_cast<unsigned long>(dsay) << 48);
        *VifPtr++ = 0x51; // TRXPOS
        *VifPtr++ = w | (static_cast<unsigned long>(rows) << 32);
        *VifPtr++ = 0x52; // TRXREG
        *VifPtr++ = 0;
        *VifPtr++ = 0x3F; // TEXFLUSH
        *VifPtr++ = 0;
        *VifPtr++ = 0x53; // TRXDIR
        *VifPtr++ = static_cast<unsigned long>(qwc) | (1UL << 15) | (2UL << 58);
        *VifPtr++ = 0;
        *VifPtr++ = (static_cast<unsigned long>(src) << 32) | (qwc | 0x30000000);
        *VifPtr++ = 0;
        height -= rows;
        dsay += rows;
        src += size;
    } while (height != 0);

    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    Unknown08->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImage__14cUnknown2913B0iiiii);
#ifdef SKIP_ASM
int cUnknown2913B0::UploadImage(int a, int b, int c, int d, int e)
{
    FlushCache(0);
    UploadImageRows(e, Unknown278 << 5, c, d, Unknown240, Unknown248, a, b);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImageRows__14cUnknown2913B0iiiiiiii);
#ifdef SKIP_ASM
// 99.76%: checked against the assembly; the behaviour is the same; the order of two ORs differs.
// SSX Tricky's UploadImageRows: sends an image to GS memory in strips of as many rows as one transfer takes.
void cUnknown2913B0::UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
{
    int bpr = 0;
    unsigned long* packet = reinterpret_cast<unsigned long*>(0x70000000);

    switch (psm) {
    case 0:
        bpr = w << 2;
        break;
    case 1:
        bpr = w * 3;
        break;
    case 2:
    case 10:
        bpr = w << 1;
        break;
    case 0x13:
        bpr = w;
        break;
    case 0x14:
        bpr = w >> 1;
        break;
    }

    // Wait for the GIF channel.
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }

    do {
        int qwc;
        int rows = 0x7FFF0 / bpr;
        if (height < rows) {
            rows = height;
        }
        packet[0] = 0x10000007;
        packet[1] = 0;
        packet[2] = 0x1000000000000005UL;
        packet[3] = 0xE;
        packet[4] = (static_cast<unsigned long>(dbp) << 32) | (static_cast<unsigned long>(dbw >> 6) << 48) |
                    (static_cast<unsigned long>(psm) << 56);
        packet[5] = 0x50; // BITBLTBUF
        packet[6] = (static_cast<unsigned long>(dsax) << 32) | (static_cast<unsigned long>(dsay) << 48);
        packet[7] = 0x51; // TRXPOS
        packet[9] = 0x52; // TRXREG
        packet[10] = 0;
        packet[11] = 0x3F; // TEXFLUSH
        packet[12] = 0;
        packet[13] = 0x53; // TRXDIR
        packet[8] = w | (static_cast<unsigned long>(rows) << 32);
        height -= rows;
        qwc = (bpr * rows) >> 4;
        packet[14] = static_cast<unsigned long>(qwc) | (1UL << 15) | (2UL << 58);
        packet[15] = 0;
        packet[16] = qwc | ((static_cast<unsigned long>(src) << 32) | (height != 0 ? 3UL << 28 : 0));
        dsay += rows;
        packet[17] = 0;
        packet += 18;
        src += bpr * rows;
    } while (height != 0);

    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawFrame__14cUnknown2913B0);
#ifdef SKIP_ASM
// 96.79%: checked against the assembly; the behaviour is the same; loads are in another order, and ours loads this+8
// once more (the assertion).
// Ends the frame: closes the packet, waits for the other buffer and swaps them.
void cUnknown2913B0::DrawFrame()
{
    unsigned long* start = VifPtr;
    Unknown08->BuildChain(VifPtr);
    ASSERT((VifPtr - Unknown145C) <= 0x331F0);
    FlushCache(0);
    WaitSema(Unknown2AC);
    Unknown290 = Unknown1468;
    Unknown294 = start;
    Unknown284[Unknown290] = 2;
    ASSERT(Unknown08);
    func_00264600(Unknown2AC);
    func_00264600(Unknown2A8);
    Unknown1468 = Unknown1468 == 0;
    VifPtr = Unknown145C = reinterpret_cast<unsigned long*>(Unknown1464 + Unknown1468 * 0x198F80);
    SetDefaultDrawState();
    Unknown08->Clear();
    TexMan->UpdateTextures();
    gPS2IntC.onFrameDrawn();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__14cUnknown2913B0i);
#ifdef SKIP_ASM
void cUnknown2913B0::LockFrameToTexture(int index)
{
    unsigned long* start = VifPtr;
    TexMan->AddFrameTargetPacket(index, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    Unknown08->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ShadowClearLockTexture__14cUnknown2913B0iRC5tARGB);
#ifdef SKIP_ASM
void cUnknown2913B0::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    unsigned long* start = VifPtr;
    D_00295E90.func_0011ECD8(textureId, 1);
    TexMan->AddClearPacket(textureId, colour, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    Unknown08->AddDMA(start, end, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__14cUnknown2913B0PviiiiPCcT1ii);
#ifdef SKIP_ASM
int cUnknown2913B0::AddTexture(void* pixels, int width, int height, int mipmaps, int bits, const char* name,
                                  void* palette, int one, int type)
{
    return TexMan->AddTexture(static_cast<char*>(pixels), width, height, mipmaps, bits, name,
                              static_cast<char*>(palette), one, static_cast<eGMTexLockType>(type));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddLockedFrameTexture__14cUnknown2913B0iii);
#ifdef SKIP_ASM
int cUnknown2913B0::AddLockedFrameTexture(int width, int height, int one)
{
    return TexMan->AddLockedFrameTexture(width, height, one);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureWidth__14cUnknown2913B0i);
#ifdef SKIP_ASM
int cUnknown2913B0::GetTextureWidth(int textureId)
{
    char* manager = reinterpret_cast<char*>(TexMan);
    ASSERT(*reinterpret_cast<int*>(manager + 0x3C));
    return *reinterpret_cast<int*>(*reinterpret_cast<char**>(manager + 0x28) + textureId * 0x58 + 0x10);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureHeight__14cUnknown2913B0i);
#ifdef SKIP_ASM
int cUnknown2913B0::GetTextureHeight(int textureId)
{
    char* manager = reinterpret_cast<char*>(TexMan);
    ASSERT(*reinterpret_cast<int*>(manager + 0x3C));
    return *reinterpret_cast<int*>(*reinterpret_cast<char**>(manager + 0x28) + textureId * 0x58 + 0x18);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitTextures__14cUnknown2913B0i);
#ifdef SKIP_ASM
void cUnknown2913B0::InitTextures(int flags) { TexMan->beginLoad(flags); }
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadTextures__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::UploadTextures()
{
    TexMan->layOutMemory(Unknown12C4[0], Unknown12C4[1], Unknown12C4[2], Unknown12C4[3]);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PurgeTextures__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::PurgeTextures()
{
    Unknown50 = -1;
    Unknown54 = -1;
    TexMan->freeTextures();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RestoreFrameLock__14cUnknown2913B0);
#ifdef SKIP_ASM
// 71.93%: checked against the assembly; the same stores; constants and window fields are loaded in another order.
// Queues a packet that draws into the whole frame: the frame buffer, the window as the scissor and the screen's
// centre as the offset.
void cUnknown2913B0::RestoreFrameLock()
{
    unsigned long* packet = VifPtr;
    packet[2] = 0x1300000000000000UL;
    packet[0] = 0x10000005;
    packet[3] = 0x5000000400000000UL;
    packet[4] = 0x1000000000008003UL;
    packet[6] = static_cast<unsigned long>(static_cast<unsigned int>(Unknown278)) |
                (static_cast<unsigned long>(static_cast<unsigned int>(Unknown258)) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(Unknown248)) << 24);
    packet[1] = 0;
    packet[7] = 0x4C; // FRAME_1
    packet[5] = 0xE;
    packet[8] = static_cast<unsigned long>(Window.X) |
                (static_cast<unsigned long>(Window.X + Window.W - 1) << 16) |
                (static_cast<unsigned long>(Window.Y) << 32) |
                (static_cast<unsigned long>(Window.Y + Window.H - 1) << 48);
    packet[9] = 0x40; // SCISSOR_1
    packet[10] = static_cast<unsigned long>(static_cast<unsigned int>(
                     (0x800 - (static_cast<unsigned int>(Unknown240) >> 1)) << 4)) |
                 (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(Unknown244) >> 1)) << 4) << 32);
    packet[11] = 0x18; // XYOFFSET_1
    VifPtr = packet + 14;
    Unknown08->AddDMA(packet, packet + 12, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__14cUnknown2913B0ii);
#ifdef SKIP_ASM
void cUnknown2913B0::SetTexture(int textureId, int context)
{
    if (textureId >= 0) {
        Unknown04 = 1;
    } else {
        Unknown04 = 0;
    }
    switch (context) {
    case 1:
        if (Unknown50 != textureId) {
            Unknown50 = textureId;
            Unknown08->SetTextures(textureId, Unknown54);
        }
        break;
    case 2:
        if (Unknown54 != textureId) {
            Unknown54 = textureId;
            Unknown08->SetTextures(Unknown50, textureId);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDefaultDrawState__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::SetDefaultDrawState()
{
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 3;
    Unknown18 = 0;
    Unknown1C = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown38 = 0;
    Unknown3C = 0;
    Unknown40 = 0;
    Unknown2C = 1;
    Unknown30 = 2;
    Unknown34 = 0.1f;
    Unknown44 = 1;
    Unknown48 = 2;
    Unknown4C = 0.1f;
    Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
    Unknown50 = -1;
    Unknown54 = -1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C5148__14cUnknown2913B0ii);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001C5148(int value, int context)
{
    switch (context) {
    case 1:
        if (Unknown24 != value) {
            Unknown24 = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 2:
        if (Unknown3C != value) {
            Unknown3C = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C5198__14cUnknown2913B0ii);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001C5198(int value, int context)
{
    switch (context) {
    case 1:
        if (Unknown20 != value) {
            Unknown20 = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 2:
        if (Unknown38 != value) {
            Unknown38 = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C51E8__14cUnknown2913B0ii);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001C51E8(int value, int context)
{
    switch (context) {
    case 1:
        if (Unknown28 != value) {
            Unknown28 = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 2:
        if (Unknown40 != value) {
            Unknown40 = value;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetPixelTest__14cUnknown2913B0iifi);
#ifdef SKIP_ASM
void cUnknown2913B0::SetPixelTest(int value, int value2, float f, int context)
{
    switch (context) {
    case 1:
        if (Unknown2C != value || Unknown30 != value2 || Unknown34 != f) {
            Unknown2C = value;
            Unknown30 = value2;
            Unknown34 = f;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 2:
        if (Unknown44 != value || Unknown48 != value2 || Unknown4C != f) {
            Unknown44 = value;
            Unknown48 = value2;
            Unknown4C = f;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDrawLayer__14cUnknown2913B0i);
#ifdef SKIP_ASM
void cUnknown2913B0::SetDrawLayer(int layer)
{
    if (Unknown14 != layer) {
        Unknown14 = layer;
        Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C5310__14cUnknown2913B0ii);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001C5310(int a, int b)
{
    if (Unknown0C != a || Unknown10 != b) {
        Unknown0C = a;
        Unknown10 = b;
        Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C5350__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001C5350() {}
#endif

#ifdef SKIP_ASM
void fSinCos(float angle, float* sine, float* cosine);
extern "C" float func_00252148(float angle); // tanf

// Descriptive name: keeps a scissor's side within the screen.
static inline int clampWindow(int value, int high)
{
    return value < 0 ? 0 : (high < value ? high : value);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportPerspective__14cUnknown2913B0fffffff);
#ifdef SKIP_ASM
// Sets a perspective projection for a view's rectangle: the matrices to clip space, the guard band and GS
// coordinates, the scissor and the sort key's range (SSX Tricky's SetViewportPerspective).
void cUnknown2913B0::SetViewportPerspective(float x, float y, float w, float h, float zNear, float zFar, float fov)
{
    float zScale;
    float zCentre;
    float zMax;
    if (Unknown24C == 0x31) {
        zMax = 16777215.0f;
        zScale = -8388486.0f;
        zCentre = 8388486.0f;
    } else {
        zMax = 65535.0f;
        zScale = -32767.5f;
        zCentre = 32767.5f;
    }
    FarZ = zFar;
    FOV = fov;
    float aspect = static_cast<float>(Unknown244) * 1.3333334f / static_cast<float>(Unknown240);
    float sine;
    float cosine;
    fSinCos(fov, &sine, &cosine);
    float sx = w * 0.5f / (sine / cosine);
    float sy = sx * aspect;
    if (Unknown13C4 == 1) {
        sx *= 0.75f;
    }
    float offX = 32768.0f - static_cast<float>(Unknown240 * 8);
    float offY = 32768.0f - static_cast<float>(Unknown244 * 8);
    float zz = -zMax * zNear / (zFar - zNear);
    ScreenMatrix.M[0][0] = sx * 16.0f;
    ScreenMatrix.M[1][0] = 0.0f;
    ScreenMatrix.M[2][0] = (w * 0.5f + x) * 16.0f + offX;
    ScreenMatrix.M[3][0] = 0.0f;
    ScreenMatrix.M[0][1] = 0.0f;
    ScreenMatrix.M[1][1] = -sy * 16.0f;
    ScreenMatrix.M[2][1] = (h * 0.5f + y) * 16.0f + offY;
    ScreenMatrix.M[3][1] = 0.0f;
    ScreenMatrix.M[0][2] = 0.0f;
    ScreenMatrix.M[1][2] = 0.0f;
    ScreenMatrix.M[2][2] = zz;
    float zOffset = -zFar * zz;
    ScreenMatrix.M[3][2] = zOffset;
    ScreenMatrix.M[0][3] = 0.0f;
    ScreenMatrix.M[1][3] = 0.0f;
    ScreenMatrix.M[2][3] = 1.0f;
    ScreenMatrix.M[3][3] = 0.0f;
    Unknown1360[0] = x * 16.0f + offX;
    Unknown1360[1] = y * 16.0f + offY;
    Unknown1360[2] = zz * zNear + zOffset;
    Unknown1360[4] = (x + w) * 16.0f + offX;
    Unknown1360[5] = (y + h) * 16.0f + offY;
    Unknown1360[6] = zz * zFar + zOffset;
    Unknown1360[3] = 1.0f / zNear;
    Unknown1360[7] = 1.0f / zFar;
    Unknown13C0 = 0;
    float aspect2 = aspect * (w / h);
    float px = 1.0f / func_00252148(fov);
    float py = 1.0f / func_00252148(fov) * aspect2;
    if (Unknown13C4 == 1) {
        px *= 0.75f;
    }
    float width = static_cast<float>(Unknown240);
    float cx = -(width * 0.5f) + w * 0.5f + x;
    float height = static_cast<float>(Unknown244);
    float cy = -(height * 0.5f) + h * 0.5f + y;
    float zA = (zFar + zNear) / (zFar - zNear);
    float zB = -(2.0f * zFar * zNear) / (zFar - zNear);
    Unknown140.M[0][0] = px;
    Unknown140.M[0][1] = 0.0f;
    Unknown140.M[0][2] = 0.0f;
    Unknown140.M[0][3] = 0.0f;
    Unknown140.M[1][0] = 0.0f;
    Unknown140.M[1][1] = py;
    Unknown140.M[1][2] = 0.0f;
    Unknown140.M[1][3] = 0.0f;
    Unknown140.M[2][0] = 0.0f;
    Unknown140.M[2][1] = 0.0f;
    Unknown140.M[2][2] = zA;
    Unknown140.M[2][3] = 1.0f;
    Unknown140.M[3][0] = 0.0f;
    Unknown140.M[3][1] = 0.0f;
    Unknown140.M[3][2] = zB;
    Unknown140.M[3][3] = 0.0f;
    ScreenScale.Vector.X = w * 0.5f;
    ScreenScale.Vector.Y = -(h * 0.5f);
    ScreenScale.Vector.Z = zScale;
    ScreenScale.Vector.W = 0.0f;
    ScreenOffset.Vector.X = cx + 2047.5f;
    ScreenOffset.Vector.Y = cy + 2047.5f;
    ScreenOffset.Vector.Z = zCentre;
    ScreenOffset.Vector.W = 0.0f;
    float gw = 896.0356f - 2.0f * EA::Math::fAbs(cx);
    float gh = 1024.0325f - 2.0f * EA::Math::fAbs(cy);
    UnknownA0.M[0][0] = w / gw * px;
    UnknownA0.M[0][1] = 0.0f;
    UnknownA0.M[0][2] = 0.0f;
    UnknownA0.M[0][3] = 0.0f;
    UnknownA0.M[1][0] = 0.0f;
    UnknownA0.M[1][1] = h / gh * py;
    UnknownA0.M[1][2] = 0.0f;
    UnknownA0.M[1][3] = 0.0f;
    UnknownA0.M[2][0] = 0.0f;
    UnknownA0.M[2][1] = 0.0f;
    UnknownA0.M[2][2] = zA;
    UnknownA0.M[2][3] = 1.0f;
    UnknownA0.M[3][0] = 0.0f;
    UnknownA0.M[3][1] = 0.0f;
    UnknownA0.M[3][2] = zB;
    UnknownA0.M[3][3] = 0.0f;
    GuardBandScale.Vector.X = gw * 0.5f;
    GuardBandScale.Vector.Y = -(gh * 0.5f);
    GuardBandScale.Vector.Z = zScale;
    GuardBandScale.Vector.W = 0.0f;
    GuardBandOffset.Vector.X = cx + 2047.5f;
    GuardBandOffset.Vector.Y = cy + 2047.5f;
    GuardBandOffset.Vector.Z = zCentre;
    GuardBandOffset.Vector.W = 0.0f;
    Window.X = clampWindow(EA::Math::floatToInt(x), Unknown240 - 1);
    Window.Y = clampWindow(EA::Math::floatToInt(y), Unknown244 - 1);
    Window.W = clampWindow(EA::Math::floatToInt(w), Unknown240 - Window.X);
    Window.H = clampWindow(EA::Math::floatToInt(h), Unknown244 - Window.Y);
    SortZRange = 40000.0f;
    SortZScale.Vector.X = 1023.0f;
    SortZScale.Vector.Y = 0.0f;
    SortZScale.Vector.Z = 0.0f;
    SortZScale.Vector.W = 1023.0f / 40000.0f;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportWindow__14cUnknown2913B0ffff);
#ifdef SKIP_ASM
// 91.96%: checked against the assembly; the behaviour is the same; the order of two loads and registers differ.
// The window, kept inside the screen.
void cUnknown2913B0::SetViewportWindow(float x, float y, float w, float h)
{
    Window.X = bracket(0, EA::Math::floatToInt(x), Unknown240 - 1);
    Window.Y = bracket(0, EA::Math::floatToInt(y), Unknown244 - 1);
    Window.W = bracket(0, EA::Math::floatToInt(w), Unknown240 - Window.X);
    Window.H = bracket(0, EA::Math::floatToInt(h), Unknown244 - Window.Y);
    Unknown08->SetScissor(&Window);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyView__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::ApplyView()
{
    Unknown60 = *D_00296264[0];
    func_002456B8(&UnknownE0, &UnknownA0, &Unknown60);
    func_002456B8(&Unknown180, &Unknown140, &Unknown60);
    Unknown08->SelectViewState(*reinterpret_cast<tDeferViewState*>(&Unknown60));
    Unknown08->SetScissor(&Window);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportOrthographic__14cUnknown2913B0ffffffffff);
#ifdef SKIP_ASM
// 97.46%: checked against the assembly; the behaviour is the same; registers and the order of the two divisions and
// their products differ.
// SSX Tricky's SetViewportOrthographic, the part that makes the screen matrix and the screen's bounds.
void cUnknown2913B0::SetViewportOrthographic(float x, float y, float w, float h, float zNear, float zFar, float left, float top,
                                   float right, float bottom)
{
    float zMax;
    if (Unknown24C == 0x31) {
        zMax = 16777215.0f;
    } else {
        zMax = 65535.0f;
    }
    float sx = w / right * 16.0f;
    float sy = h / bottom * 16.0f;
    float zz = -zMax / (zFar - zNear);
    int height = Unknown244;
    int width = Unknown240;
    float offX = 32768.0f - static_cast<float>(width * 8);
    float offY = 32768.0f - static_cast<float>(height * 8);
    float zOffset = -zFar * zz;
    ScreenMatrix.M[0][0] = sx;
    ScreenMatrix.M[1][0] = 0.0f;
    ScreenMatrix.M[2][0] = 0.0f;
    ScreenMatrix.M[3][0] = x * 16.0f - sx * left + offX;
    ScreenMatrix.M[0][1] = 0.0f;
    ScreenMatrix.M[1][1] = sy;
    ScreenMatrix.M[2][1] = 0.0f;
    ScreenMatrix.M[3][1] = y * 16.0f - sy * top + offY;
    ScreenMatrix.M[0][2] = 0.0f;
    ScreenMatrix.M[1][2] = 0.0f;
    ScreenMatrix.M[2][2] = zz;
    ScreenMatrix.M[3][2] = zOffset;
    ScreenMatrix.M[0][3] = 0.0f;
    ScreenMatrix.M[1][3] = 0.0f;
    ScreenMatrix.M[2][3] = 0.0f;
    ScreenMatrix.M[3][3] = 1.0f;
    Unknown1360[0] = x * 16.0f + offX;
    Unknown1360[1] = y * 16.0f + offY;
    Unknown1360[2] = zz * zNear + zOffset;
    Unknown1360[3] = 1.0f;
    Unknown1360[4] = (x + w) * 16.0f + offX;
    Unknown1360[5] = (y + h) * 16.0f + offY;
    Unknown1360[6] = zz * zFar + zOffset;
    Unknown1360[7] = 1.0f;
    Unknown13C0 = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToView__14cUnknown2913B0RC8t4VectorT1);
#ifdef SKIP_ASM
int cUnknown2913B0::ClipBoxToView(const t4Vector& min, const t4Vector& max)
{
    return clipBox(min, max, Unknown180.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoundBox__14cUnknown2913B0RC8t4VectorT1RC11tDrawMatrix);
#ifdef SKIP_ASM
// SSX Tricky's ClipBoundBox (exact pair); render/ps2bezierman calls it by this name.
int cUnknown2913B0::ClipBoundBox(const t4Vector& min, const t4Vector& max, const tDrawMatrix& matrix)
{
    return clipBox(min, max, matrix.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToGuardBand__14cUnknown2913B0RC8t4VectorT1);
#ifdef SKIP_ASM
int cUnknown2913B0::ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max)
{
    return clipBox(min, max, UnknownE0.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToScreen__14cUnknown2913B0RC8t4Vector);
#ifdef SKIP_ASM
t4Vector cUnknown2913B0::ProjectToScreen(const t4Vector& v)
{
    return vu0ProjectToScreen(v, Unknown180.matrix(), ScreenScale, ScreenOffset);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToClip__14cUnknown2913B0RC8t4Vector);
#ifdef SKIP_ASM
t4Vector cUnknown2913B0::ProjectToClip(const t4Vector& v)
{
    return vu0ProjectToClip(v, Unknown180.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC8t4VectorPC13tVertexColour);
#ifdef SKIP_ASM
// 95.90%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * *positions;
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        vertex->Colour = *colours;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        colours++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC8t4VectorPC13tVertexColourPC9tVertexUV);
#ifdef SKIP_ASM
// 96.65%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours,
                                  const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * *positions;
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        vertex->Colour = *colours;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->U = uvs->U * vertex->Position.w();
        vertex->V = uvs->V * vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        colours++;
        uvs++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC8t4Vector);
#ifdef SKIP_ASM
// 96.69%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const t4Vector* positions)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * *positions;
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC7tFloat3);
#ifdef SKIP_ASM
// 96.01%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const tFloat3* positions)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * t4Vector(positions->X, positions->Y, positions->Z, 1.0f);
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC7tFloat3iPC9tVertexUV);
#ifdef SKIP_ASM
// 96.65%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const tFloat3* positions, int unused, const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * t4Vector(positions->X, positions->Y, positions->Z, 1.0f);
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->U = uvs->U * vertex->Position.w();
        vertex->V = uvs->V * vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        uvs++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__14cUnknown2913B0iPC8t4VectoriPC9tVertexUV);
#ifdef SKIP_ASM
// 96.10%: checked against the assembly; the behaviour is the same; registers and the stack layout differ.
void cUnknown2913B0::TransformVertices(int count, const t4Vector* positions, int unused, const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    Unknown1454 = count;
    computeNetMatrix();
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * *positions;
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->U = uvs->U * vertex->Position.w();
        vertex->V = uvs->V * vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        positions++;
        uvs++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C6BF8__14cUnknown2913B0iPC9tBxVertex);
#ifdef SKIP_ASM
// 78.15%: checked against the assembly; the same size and the same stores; the packet words' parts are worked out in
// another order and in other registers.
void cUnknown2913B0::func_001C6BF8(int count, const tBxVertex* vertices)
{
    unsigned int program = reinterpret_cast<unsigned int>(D_5D8) >> 3;
    D_002913B0.func_001CB238(5, 0);
    if (!Unknown04) {
        D_00295E90.func_0011ECD8(
            reinterpret_cast<tDefaultTexture*>(D_002852F8.getGame()->Unknown7C)->Texture, 1);
    }
    int continued = 0;
    int offset = 0;
    while (count) {
        int n;
        if (continued) {
            n = count < 0x48 ? count : 0x47;
            offset -= 2;
            count -= n;
            n += 2;
        } else {
            n = count < 0x4A ? count : 0x49;
            count -= n;
        }
        unsigned long* start = VifPtr;
        *VifPtr++ = (n * 3 + 4) | 0x10000000;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(((n * 3 + 2) << 16) | 0x6C008000) << 32;
        *VifPtr++ = static_cast<unsigned long>(n | 0x8000) | (0xC0B9UL << 46);
        *VifPtr++ = 0x412;
        *VifPtr++ = static_cast<long>(n) * 3;
        *VifPtr++ = 0;
        tStripVertex* out = reinterpret_cast<tStripVertex*>(VifPtr);
        for (int i = 0; i < n; i++) {
            const float* texture = reinterpret_cast<const float*>(&vertices[offset++]);
            const int* colour = reinterpret_cast<const int*>(texture + 4);
            out->Position[0] = texture[0];
            out->Colour[0] = colour[0];
            out->Position[1] = texture[1];
            out->Colour[1] = colour[1];
            out->Position[2] = texture[2];
            out->Colour[2] = colour[2];
            out->Position[3] = texture[3];
            out->Colour[3] = colour[3];
            reinterpret_cast<t4vect*>(out->UV)->copyQuad(*reinterpret_cast<const t4vect*>(texture + 8));
            out++;
        }
        unsigned long* end = VifPtr + n * 6;
        end[0] = 0;
        end[1] = static_cast<unsigned long>(program | 0x14000000) << 32;
        VifPtr = end + 4;
        ASSERT((VifPtr - Unknown145C) <= 0x331F0);
        Unknown08->AddDMA(start, end + 2, 0);
        continued = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawMenuStrip__14cUnknown2913B0iPC9tBxVertex);
#ifdef SKIP_ASM
// 90.89%: checked against the assembly; the behaviour is the same; registers, the stack layout and where the colour
// products are computed differ.
// Draws a textured strip given as vertices of the menus: projects them, then clips and sends them as
// DrawClippedStrip does for a list of indices.
void cUnknown2913B0::DrawMenuStrip(int count, const tBxVertex* vertices)
{
    tClipVertex* vertex = reinterpret_cast<tClipVertex*>(Unknown1450);
    int indices[500];
    ASSERT(count < 500);
    Unknown1454 = count;
    computeNetMatrix();
    int i = 0;
    while (count-- != 0) {
        t4Vector projected = ScreenNetMatrix.matrix() * vertices->Position;
        vertex->Position = projected;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour colour;
        // the word at 0x1C goes first (tBxVertex's names of the four may be one out)
        colour.R = static_cast<float>(vertices->A) * (1.0f / 128.0f);
        colour.G = static_cast<float>(vertices->R) * (1.0f / 128.0f);
        colour.B = static_cast<float>(vertices->G) * (1.0f / 128.0f);
        colour.A = static_cast<float>(vertices->B) * (1.0f / 128.0f);
        vertex->Colour = colour;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->U = vertices->U * vertex->Position.w();
        vertex->V = vertices->V * vertex->Position.w();
        vertex->Code = screenOutCode(*this, vertex->Position);
        indices[i] = i;
        vertices++;
        vertex++;
        i++;
    }
    DrawClippedStrip(Unknown1454, indices, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipLineSegment__14cUnknown2913B0P9tBxVertexP8t4VectorPi);
#ifdef SKIP_ASM
// Cuts a line's ends to the screen, one plane at a time (codes are the ends' outcodes); returns false if none of it is left.
bool cUnknown2913B0::ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes)
{
    int outside = codes[0] | codes[1];
    if (outside & 0x20) {
        float w0 = points[0].w();
        float plane = Unknown1360[3];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & 0x20) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = Unknown1360[2];
        points[k].w() = Unknown1360[3];
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < Unknown1360[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > Unknown1360[4]) {
            codes[k] |= 1;
        }
        if (points[k].y() < Unknown1360[1]) {
            codes[k] |= 8;
        }
        if (points[k].y() > Unknown1360[5]) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 0x10) {
        float w0 = points[0].w();
        float plane = Unknown1360[7];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & 0x10) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = Unknown1360[6];
        points[k].w() = Unknown1360[7];
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < Unknown1360[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > Unknown1360[4]) {
            codes[k] |= 1;
        }
        if (points[k].y() < Unknown1360[1]) {
            codes[k] |= 8;
        }
        if (points[k].y() > Unknown1360[5]) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 8) {
        float t = (points[0].y() - Unknown1360[1]) / (points[0].y() - points[1].y());
        int k = (codes[0] & 8) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = Unknown1360[1];
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < Unknown1360[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > Unknown1360[4]) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 4) {
        float t = (points[0].y() - Unknown1360[5]) / (points[0].y() - points[1].y());
        int k = (codes[0] & 4) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = Unknown1360[5];
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < Unknown1360[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > Unknown1360[4]) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 2) {
        float plane = Unknown1360[0];
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & 2) == 0;
        float dy = t * (points[0].y() - points[1].y());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = plane;
        points[k].y() = points[0].y() - dy;
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
    }
    if (outside & 1) {
        float plane = Unknown1360[4];
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & 1) == 0;
        float dy = t * (points[0].y() - points[1].y());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = plane;
        points[k].y() = points[0].y() - dy;
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
    }
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderLineStrip__14cUnknown2913B0iPC9tBxVertexi);
#ifdef SKIP_ASM
// SSX Tricky's inline members of cLineBuilder.
inline cLineBuilder::cLineBuilder(unsigned long*& packet)
{
    mppPacket = &packet;
    DMATag = 0;
    CurrentPrim = 0;
}

// RGBAQ, ST and XYZ for one vertex (pos.W is Q).
inline void cLineBuilder::AddVertex(const tBxVertex& vertex, const t4Vector& pos)
{
    union {
        float f;
        int i;
    } q, us, ut;
    q.f = pos.Vector.W;
    unsigned long* packet = *mppPacket;
    *mppPacket = packet + 3;
    packet[0] = vertex.R | static_cast<unsigned long>(vertex.G) << 8 |
                      static_cast<unsigned long>(vertex.B) << 16 | static_cast<unsigned long>(vertex.A) << 24 |
                      static_cast<unsigned long>(q.i) << 32;
    us.f = vertex.U * pos.Vector.W;
    ut.f = vertex.V * pos.Vector.W;
    packet[1] = static_cast<unsigned long>(us.i) | (static_cast<unsigned long>(ut.i) << 32);
    packet[2] = static_cast<int>(pos.Vector.X) |
                      static_cast<unsigned long>(static_cast<int>(pos.Vector.Y)) << 16 |
                      static_cast<unsigned long>(static_cast<int>(pos.Vector.Z * pos.Vector.W)) << 32;
    StripLen++;
}

inline void cLineBuilder::BeginStrip(const tBxVertex& vertex, const t4Vector& pos)
{
    if (DMATag == 0) {
        DMATag = *mppPacket;
        *mppPacket += 4;
    } else if (CurrentPrim != 0) {
        // Pad the packet to a quadword and write the open strip's tags (its vertex count in the GIF tag).
        ASSERT(StripLen >= 2);
        if (StripLen & 1) {
            *(*mppPacket)++ = 0;
        }
        ASSERT(((*mppPacket - DMATag) & 1) == 0);
        *CurrentPrim++ = 0x1400000000000001;
        *CurrentPrim++ = 0;
        *CurrentPrim++ = 0x4A;
        *CurrentPrim++ = 0;
        *CurrentPrim++ = static_cast<unsigned long>(StripLen | 0x8000) | 0x3400000000000000;
        *CurrentPrim++ = 0x521;
    }
    ASSERT(((*mppPacket - DMATag) & 1) == 0);
    CurrentPrim = *mppPacket;
    StripLen = 0;
    *mppPacket += 6;
    AddVertex(vertex, pos);
}
// 67.49%: checked against the assembly; the same words go to the same places; retail keeps all seven copies of the
// vertex writer (ours merges the tails of three), copies the net matrix through a second one and the positions with
// lq/sq.
// behaviour_diff: retail keeps all seven copies of the vertex writer (21 conversions to int), ours merges the tails of
// three of them, which accounts for the store offsets, cursor steps and shifts listed; retail also copies the net
// matrix through a second one. The same words go to the same places.
// Draws a line strip through the vertices' positions, clipped to the bounds ScreenMin to ScreenMax: a segment inside
// continues the open strip, one entering or leaving is clipped, and one crossing the bounds with both ends outside is
// drawn as a strip of its own. The last argument is unused.
void cUnknown2913B0::RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    computeNetMatrix();
    t4Vector previous;
    int previousCode = -1;
    cLineBuilder builder(VifPtr);
    for (int i = 0; i < numVertices; i++, vertices++) {
        t4Vector point = ScreenNetMatrix.matrix() * vertices->Position;
        point.w() = 1.0f / point.w();
        point.x() *= point.w();
        point.y() *= point.w();
        int code = screenOutCode(*this, point);
        if (code == 0) {
            if (previousCode == 0) {
                builder.AddVertex(*vertices, point);
            } else if (i != 0) {
                tBxVertex ends[2];
                t4Vector points[2];
                int codes[2];
                points[0] = previous;
                ends[0] = vertices[-1];
                codes[0] = previousCode;
                points[1] = point;
                ends[1] = *vertices;
                codes[1] = code;
                ClipLineSegment(ends, points, codes);
                builder.BeginStrip(ends[0], points[0]);
                builder.AddVertex(*vertices, point);
            } else {
                builder.BeginStrip(*vertices, point);
            }
        } else if (previousCode == 0) {
            tBxVertex ends[2];
            t4Vector points[2];
            int codes[2];
            points[0] = previous;
            ends[0] = vertices[-1];
            codes[0] = previousCode;
            points[1] = point;
            ends[1] = *vertices;
            codes[1] = code;
            ClipLineSegment(ends, points, codes);
            builder.AddVertex(ends[1], points[1]);
        } else if ((previousCode & code) == 0) {
            tBxVertex ends[2];
            t4Vector points[2];
            int codes[2];
            points[0] = previous;
            ends[0] = vertices[-1];
            codes[0] = previousCode;
            points[1] = point;
            ends[1] = *vertices;
            codes[1] = code;
            if (ClipLineSegment(ends, points, codes)) {
                builder.BeginStrip(ends[0], points[0]);
                builder.AddVertex(ends[1], points[1]);
            }
        }
        previous = point;
        previousCode = code;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipPolygonByPlane__14cUnknown2913B0iii);
#ifdef SKIP_ASM
// Descriptive name: one pass of the triangle clipper. Cuts the polygon named by in (count corners) by one plane of the
// view's box into out, making the new vertices at the end of the array; returns out's corner count.
static inline int clipPolygon(cUnknown2913B0& graphics, int plane, int count, const int* in, int* out)
{
    int made = 0;
    int last = in[count - 1];
    for (int i = 0; i < count; i++) {
        int next = in[i];
        tClipVertex* vertices = reinterpret_cast<tClipVertex*>(graphics.Unknown1450);
        if (!(vertices[last].Code & plane)) {
            ASSERT(made < 9);
            out[made++] = last;
        }
        if ((vertices[last].Code ^ vertices[next].Code) & plane) {
            const tClipVertex& from = vertices[last];
            const tClipVertex& to = vertices[next];
            ASSERT(graphics.Unknown1454 < 500);
            ASSERT(made < 9);
            out[made] = graphics.Unknown1454;
            tClipVertex& point = vertices[graphics.Unknown1454++];
            if (plane & 0x30) {
                int side = plane == 0x20 ? 0 : 4;
                float t = (from.Position.w() - graphics.Unknown1360[side + 3]) / (from.Position.w() - to.Position.w());
                float x = t * (from.Position.x() - to.Position.x());
                float y = t * (from.Position.y() - to.Position.y());
                float colour = t * to.Position.w() / graphics.Unknown1360[side + 3];
                point.Position.x() = from.Position.x() - x;
                point.Position.y() = from.Position.y() - y;
                point.Position.z() = graphics.Unknown1360[side + 2];
                point.Position.w() = graphics.Unknown1360[side + 3];
                point.U = from.U + t * (to.U - from.U);
                point.V = from.V + t * (to.V - from.V);
                point.Colour.G = from.Colour.G + colour * (to.Colour.G - from.Colour.G);
                point.Colour.B = from.Colour.B + colour * (to.Colour.B - from.Colour.B);
                point.Colour.A = from.Colour.A + colour * (to.Colour.A - from.Colour.A);
                point.Colour.R = from.Colour.R + colour * (to.Colour.R - from.Colour.R);
                vertices[out[made]].Code = 0;
                if (point.Position.x() < graphics.Unknown1360[0]) {
                    vertices[out[made]].Code |= 2;
                }
                if (graphics.Unknown1360[4] < point.Position.x()) {
                    vertices[out[made]].Code |= 1;
                }
                if (point.Position.y() < graphics.Unknown1360[1]) {
                    vertices[out[made]].Code |= 8;
                }
                if (graphics.Unknown1360[5] < point.Position.y()) {
                    vertices[out[made]].Code |= 4;
                }
            } else if (plane & 0xC) {
                int side = plane == 8 ? 1 : 5;
                float t = (from.Position.y() - graphics.Unknown1360[side]) / (from.Position.y() - to.Position.y());
                float x = t * (from.Position.x() - to.Position.x());
                float z = t * (from.Position.z() - to.Position.z());
                float w = t * (from.Position.w() - to.Position.w());
                point.Position.x() = from.Position.x() - x;
                point.Position.y() = graphics.Unknown1360[side];
                point.Position.z() = from.Position.z() - z;
                point.Position.w() = from.Position.w() - w;
                point.U = from.U + t * (to.U - from.U);
                point.V = from.V + t * (to.V - from.V);
                point.Colour.G = from.Colour.G + t * (to.Colour.G - from.Colour.G);
                point.Colour.B = from.Colour.B + t * (to.Colour.B - from.Colour.B);
                point.Colour.A = from.Colour.A + t * (to.Colour.A - from.Colour.A);
                point.Colour.R = from.Colour.R + t * (to.Colour.R - from.Colour.R);
                vertices[out[made]].Code = 0;
                if (point.Position.x() < graphics.Unknown1360[0]) {
                    vertices[out[made]].Code |= 2;
                }
                if (graphics.Unknown1360[4] < point.Position.x()) {
                    vertices[out[made]].Code |= 1;
                }
            } else {
                int side = plane == 2 ? 0 : 4;
                float t = (from.Position.x() - graphics.Unknown1360[side]) / (from.Position.x() - to.Position.x());
                point.Position.x() = graphics.Unknown1360[side];
                float y = t * (from.Position.y() - to.Position.y());
                float z = t * (from.Position.z() - to.Position.z());
                float w = t * (from.Position.w() - to.Position.w());
                point.Position.y() = from.Position.y() - y;
                point.Position.z() = from.Position.z() - z;
                point.Position.w() = from.Position.w() - w;
                point.U = from.U + t * (to.U - from.U);
                point.V = from.V + t * (to.V - from.V);
                point.Colour.G = from.Colour.G + t * (to.Colour.G - from.Colour.G);
                point.Colour.B = from.Colour.B + t * (to.Colour.B - from.Colour.B);
                point.Colour.A = from.Colour.A + t * (to.Colour.A - from.Colour.A);
                point.Colour.R = from.Colour.R + t * (to.Colour.R - from.Colour.R);
                vertices[out[made]].Code = 0;
            }
            made++;
        }
        last = next;
    }
    return made;
}

// 92.77%: checked against the assembly; the behaviour is the same; retail's frame is 16 bytes larger (one more
// register saved), the loops keep other registers, and the last loop forms the index another way.
// behaviour_diff: retail loads a new point's y once more for the second test of it, writes !(code & 1) as xori/andi
// (ours branches the other way) and takes count - (k + 1) where ours takes (count - 1) - k.
// Draws one triangle of the transformed vertices, cut to the view's box, as a strip.
void cUnknown2913B0::ClipPolygonByPlane(int a, int b, int c)
{
    int corners[2][9];
    int* in = corners[0];
    int* out = corners[1];
    in[0] = a;
    in[1] = b;
    in[2] = c;
    int count = 3;
    tClipVertex* vertices = reinterpret_cast<tClipVertex*>(Unknown1450);
    int codes = vertices[a].Code | vertices[b].Code | vertices[c].Code;
#define CLIP_PLANE(plane)                                          \
    if (codes & plane) {                                           \
        int made = clipPolygon(*this, plane, count, in, out);      \
        if (made == 0) {                                           \
            return;                                                \
        }                                                          \
        ASSERT(made >= 3);                                         \
        int* swap = out;                                           \
        count = made;                                              \
        out = in;                                                  \
        in = swap;                                                 \
    }
    CLIP_PLANE(0x20)
    CLIP_PLANE(0x10)
    CLIP_PLANE(8)
    CLIP_PLANE(4)
    CLIP_PLANE(2)
    CLIP_PLANE(1)
#undef CLIP_PLANE
    ASSERT(count >= 3);
    for (int i = 0; i < count; i++) {
        int k = i >> 1;
        if (i & 1) {
            k = count - (k + 1);
        }
        out[i] = in[count - 1 - k];
    }
    DrawTransformedStrip(count, out);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawTransformedStrip__14cUnknown2913B0iPCi);
#ifdef SKIP_ASM
// 68.47%: checked against the assembly; the same stores; the registers and the order of the packet pointer's steps
// differ.
// Sends the named transformed vertices to the GS as a strip through VU1's XGKICK path, textured or not.
void cUnknown2913B0::DrawTransformedStrip(int count, const int* indices)
{
    unsigned long* start = VifPtr;
    if (Unknown04) {
        int qwords = (count * 3 + 1) / 2;
        *VifPtr++ = (qwords + 4) | 0x10000000;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>((qwords + 3) | 0x50000000) << 32;
        *VifPtr++ = (0x14000000UL << 32) | 1;
        *VifPtr++ = 0;
        *VifPtr++ = 0x5C;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(count | 0x8000) | (0xD000UL << 46);
        *VifPtr++ = 0x521;
        const tClipVertex* vertices = reinterpret_cast<const tClipVertex*>(Unknown1450);
        for (int i = 0; i < count; i++) {
            const tClipVertex& vertex = vertices[indices[i]];
            *VifPtr++ = packColour(vertex.Colour)
                        | (static_cast<unsigned long>(*reinterpret_cast<const int*>(&vertex.Position.w())) << 32);
            *VifPtr++ = *reinterpret_cast<const int*>(&vertex.U)
                        | (static_cast<unsigned long>(*reinterpret_cast<const int*>(&vertex.V)) << 32);
            *VifPtr++ = packPosition(vertex);
        }
        if (count & 1) {
            *VifPtr++ = 0;
        }
    } else {
        *VifPtr++ = (count + 4) | 0x10000000;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>((count + 3) | 0x50000000) << 32;
        *VifPtr++ = (0x14000000UL << 32) | 1;
        *VifPtr++ = 0;
        *VifPtr++ = 0x4C;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(count | 0x8000) | (0x9000UL << 46);
        *VifPtr++ = 0x51;
        const tClipVertex* vertices = reinterpret_cast<const tClipVertex*>(Unknown1450);
        for (int i = 0; i < count; i++) {
            const tClipVertex& vertex = vertices[indices[i]];
            *VifPtr++ = packColour(vertex.Colour)
                        | (static_cast<unsigned long>(*reinterpret_cast<const int*>(&vertex.Position.w())) << 32);
            *VifPtr++ = packPosition(vertex);
        }
    }
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    ASSERT((VifPtr - Unknown145C) <= 0x331F0);
    Unknown08->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawClippedStrip__14cUnknown2913B0iPCii);
#ifdef SKIP_ASM
// 79.83%: checked against the assembly; the behaviour is the same; the triangle's indices and codes are read in
// another order.
// Draws a strip of the transformed vertices, clipping the triangles that leave the view.
void cUnknown2913B0::DrawClippedStrip(int count, const int* indices, int clip)
{
    if (!clip) {
        DrawTransformedStrip(count, indices);
        return;
    }
    int all = -1;
    int any = 0;
    for (int i = 0; i < count; i++) {
        int code = reinterpret_cast<tClipVertex*>(Unknown1450)[indices[i]].Code;
        all &= code;
        any |= code;
    }
    if (all) {
        return;
    }
    if (!any) {
        DrawTransformedStrip(count, indices);
        return;
    }
    for (int j = 0; j < count - 2; j++) {
        int triangle[3];
        int odd = j & 1;
        triangle[0] = indices[j];
        triangle[1] = indices[j + odd + 1];
        triangle[2] = indices[j - odd + 2];
        int first = reinterpret_cast<tClipVertex*>(Unknown1450)[triangle[0]].Code;
        int second = reinterpret_cast<tClipVertex*>(Unknown1450)[triangle[1]].Code;
        int third = reinterpret_cast<tClipVertex*>(Unknown1450)[triangle[2]].Code;
        if (!(first & second & third)) {
            if (first | second | third) {
                ClipPolygonByPlane(triangle[0], triangle[1], triangle[2]);
            } else {
                DrawTransformedStrip(3, triangle);
            }
        }
    }
}
#endif

#ifdef SKIP_ASM
// The bits of a float (SSX Tricky's floatBits).
static inline int floatBits(float value)
{
    union {
        float Float;
        int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}

// Which sides of the clip bounds (their least, then their most) a projected point is outside of (SSX Tricky's
// projOutCode).
static inline int projOutCode(const t4Vector& point, const cUnknown2913B0* draw)
{
    int code = 0;
    if (point.Vector.X < draw->Unknown1360[0]) {
        code = 2;
    }
    if (draw->Unknown1360[4] < point.Vector.X) {
        code |= 1;
    }
    if (point.Vector.Y < draw->Unknown1360[1]) {
        code |= 8;
    }
    if (draw->Unknown1360[5] < point.Vector.Y) {
        code |= 4;
    }
    if (point.Vector.W < 0.0f) {
        code ^= 0x2F;
    } else {
        if (point.Vector.Z > draw->Unknown1360[2]) {
            code |= 0x20;
        }
        if (point.Vector.Z < draw->Unknown1360[6]) {
            code |= 0x10;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__14cUnknown2913B0RC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
// 71.93%: checked against the assembly; the behaviour is the same; the packet words are built and stored in another
// order, and the matrix product is not copied through a second temporary as retail does.
void cUnknown2913B0::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                   const t2Vector& uv1, const tARGB& colour)
{
    if (!Unknown13C0) {
        Unknown13C0 = 1;
        t4Matrix product = ScreenMatrix.matrix() * Unknown12E0.matrix();
        ScreenNetMatrix = *reinterpret_cast<const tDrawMatrix*>(&product);
    }
    t4Vector centre = ScreenNetMatrix.matrix() * position;
    float width = size.Vector.X;
    float height = size.Vector.Y;
    float inverseW = 1.0f / centre.Vector.W;
    centre.Vector.X *= inverseW;
    centre.Vector.Y *= inverseW;
    centre.Vector.W = inverseW;
    t4Vector half(ScreenMatrix.M[0][0] * width * inverseW, ScreenMatrix.M[1][1] * height * inverseW, 0.0f, 0.0f);
    t4Vector low = centre - half;
    t4Vector high = centre + half;
    if (projOutCode(low, this) & projOutCode(high, this)) {
        return;
    }
    unsigned long* start = VifPtr;
    start[0] = 0x10000005;
    start[1] = 0;
    start[2] = 0;
    start[3] = 0x5000000400000000;
    start[4] = 0x6400000000008001;
    start[5] = 0x525120;
    start[6] = 0x56;
    start[7] = reinterpret_cast<const int*>(&uv0)[0] |
                static_cast<long>(reinterpret_cast<const int*>(&uv0)[1]) << 32;
    start[8] = static_cast<long>(static_cast<int>(colour.R * 128.0f)) |
                static_cast<long>(static_cast<int>(colour.G * 128.0f)) << 8 |
                static_cast<long>(static_cast<int>(colour.B * 128.0f)) << 16 |
                static_cast<long>(static_cast<int>(colour.A * 128.0f)) << 24 | static_cast<long>(floatBits(1.0f)) << 32;
    start[9] = static_cast<int>(low.Vector.X) | static_cast<long>(static_cast<int>(low.Vector.Y)) << 16 |
                static_cast<long>(static_cast<int>(low.Vector.Z * low.Vector.W)) << 32;
    start[10] = reinterpret_cast<const int*>(&uv1)[0] |
                static_cast<long>(reinterpret_cast<const int*>(&uv1)[1]) << 32;
    start[11] = static_cast<int>(high.Vector.X) | static_cast<long>(static_cast<int>(high.Vector.Y)) << 16 |
                static_cast<long>(static_cast<int>(high.Vector.Z * high.Vector.W)) << 32;
    unsigned long* end = start + 12;
    VifPtr = end + 2;
    Unknown08->AddDMA(start, end, 0);
    ASSERT((VifPtr - Unknown145C) <= 0x331F0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FillRect__14cUnknown2913B0PCiPCf);
#ifdef SKIP_ASM
// 50.69%: checked against the assembly; the same packets; how the scratchpad is addressed and how the three screen
// words are widened differ.
// Fills a rectangle (x, y, width, height) of the frame buffer being drawn with a colour, through packets built in
// the scratchpad and sent at once.
void cUnknown2913B0::FillRect(const int* rect, const float* colour)
{
    FlushCache(0);
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
    }
    *reinterpret_cast<unsigned long*>(0x70000000) = 0x1000000000008003UL;
    *reinterpret_cast<unsigned long*>(0x70000008) = 0xE;
    *reinterpret_cast<unsigned long*>(0x70000018) = 0x4C; // FRAME_1
    *reinterpret_cast<unsigned long*>(0x70000020) = 0x30000;
    *reinterpret_cast<unsigned long*>(0x70000028) = 0x47; // TEST_1
    *reinterpret_cast<unsigned long*>(0x70000010) = *reinterpret_cast<unsigned int*>(&Unknown27C)
                | (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&Unknown258)) << 16)
                | (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&Unknown248)) << 24);
    *reinterpret_cast<unsigned long*>(0x70000030) = (0x80UL << 32) | 0x44;
    *reinterpret_cast<unsigned long*>(0x70000038) = 0x42; // ALPHA_1
    sendGifDma(reinterpret_cast<void*>(0x70000000), 4, 6);

    *reinterpret_cast<unsigned long*>(0x70000000) = 0x4400000000008001UL;
    *reinterpret_cast<unsigned long*>(0x70000008) = 0x5510; // RGBAQ, XYZ2, XYZ2
    *reinterpret_cast<unsigned long*>(0x70000010) = 0x46;   // a blended sprite
    float one = 1.0f;
    *reinterpret_cast<unsigned long*>(0x70000018) = static_cast<unsigned long>(EA::Math::floatToInt(colour[0] * 128.0f))
                | (static_cast<unsigned long>(EA::Math::floatToInt(colour[1] * 128.0f)) << 8)
                | (static_cast<unsigned long>(EA::Math::floatToInt(colour[2] * 128.0f)) << 16) | 0x80000000UL
                | (static_cast<unsigned long>(*reinterpret_cast<int*>(&one)) << 32);
    *reinterpret_cast<unsigned long*>(0x70000020) = static_cast<unsigned long>(EA::Math::floatToInt(
                    rect[0] * 16.0f + 32768.0f - static_cast<unsigned int>(Unknown240) * 8.0f))
                | (static_cast<unsigned long>(EA::Math::floatToInt(
                       rect[1] * 16.0f + 32768.0f - static_cast<unsigned int>(Unknown244) * 8.0f))
                   << 16)
                | (1UL << 32);
    *reinterpret_cast<unsigned long*>(0x70000028) = static_cast<unsigned long>(EA::Math::floatToInt(
                    (rect[0] + rect[2]) * 16.0f + 32768.0f - static_cast<unsigned int>(Unknown240) * 8.0f))
                | (static_cast<unsigned long>(EA::Math::floatToInt(
                       (rect[1] + rect[3]) * 16.0f + 32768.0f - static_cast<unsigned int>(Unknown244) * 8.0f))
                   << 16)
                | (1UL << 32);
    sendGifDma(reinterpret_cast<void*>(0x70000000), 3, 6);

    *reinterpret_cast<unsigned long*>(0x70000000) = 0x1000000000008001UL;
    *reinterpret_cast<unsigned long*>(0x70000008) = 0xE;
    *reinterpret_cast<unsigned long*>(0x70000018) = 0x4C;
    *reinterpret_cast<unsigned long*>(0x70000010) = *reinterpret_cast<unsigned int*>(&Unknown278)
                | (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&Unknown258)) << 16)
                | (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&Unknown248)) << 24);
    sendGifDma(reinterpret_cast<void*>(0x70000000), 2, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CB238__14cUnknown2913B0ii);
#ifdef SKIP_ASM
// Sets how what follows is drawn; 8 and 9 take a second value (descriptive account).
void cUnknown2913B0::func_001CB238(int value, int value2)
{
    switch (value) {
    case 3:
        if (Unknown18 != 3) {
            Unknown18 = 3;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 2:
        if (Unknown18 != 2) {
            Unknown18 = 2;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 1:
        if (Unknown18 != 1) {
            Unknown18 = 1;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 4:
        if (Unknown18 != 4) {
            Unknown18 = 4;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 5:
        if (Unknown18 != 5) {
            Unknown18 = 5;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 6:
        if (Unknown18 != 6) {
            Unknown18 = 6;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 7:
        if (Unknown18 != 7) {
            Unknown18 = 7;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 8:
        if (Unknown18 != 8) {
            Unknown18 = 8;
            Unknown1C = value2;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        } else if (Unknown1C != value2) {
            Unknown1C = value2;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 9:
        if (Unknown18 != 9) {
            Unknown18 = 9;
            Unknown1C = value2;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        } else if (Unknown1C != value2) {
            Unknown1C = value2;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 0:
        if (Unknown18 != 0) {
            Unknown18 = 0;
            Unknown1C = 0;
            Unknown08->setState(*reinterpret_cast<tRenderState*>(&Unknown0C));
        }
        break;
    case 10:
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitFlareQueues__14cUnknown2913B0);
#ifdef SKIP_ASM
// 77.74%: checked against the assembly; the behaviour is the same; the pointer tables are written through casts and
// retail keeps other base addresses in the loops.
void cUnknown2913B0::InitFlareQueues()
{
    char* p = new (D_002B73B0, 0) char[0x4800];
    Unknown4AD0 = p;
    for (int i = 0; i < 2; i++) {
        Unknown14B8[0][i] = 0;
        Unknown14B8[1][i] = 0;
        int j;
        for (j = 0; j < 10; j++) {
            *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x1508 + i * 0xA00 + j * 0x100) = p;
            p += 0x180;
        }
        for (j = 0; j < 10; j++) {
            *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x2908 + i * 0xA00 + j * 0x100) = p;
            p += 0x180;
        }
        *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x3CF0 + i * 0x380) = p;
        p += 0x300;
        *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x43F0 + i * 0x380) = p;
        p += 0x300;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", HasQueuedFlares__14cUnknown2913B0);
#ifdef SKIP_ASM
// 100%: the operands of the second array's address are added in the other order
bool cUnknown2913B0::HasQueuedFlares()
{
    bool result = false;
    if (D_002852F8.Game) {
        for (int i = 0; i < 2; i++) {
            if (Unknown14B8[Unknown1468][i] > 0 || Unknown3CD0[Unknown1468][i].Count) {
                result = true;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetFlareView__14cUnknown2913B0i);
#ifdef SKIP_ASM
void cUnknown2913B0::SetFlareView(int view)
{
    ASSERT(view < 2);
    Unknown1474 = view;
    Unknown1478[Unknown1468][Unknown1474].X = Window.X;
    Unknown1478[Unknown1468][Unknown1474].Y = Window.Y;
    Unknown1478[Unknown1468][Unknown1474].W = Window.W;
    Unknown1478[Unknown1468][Unknown1474].H = Window.H;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CB5F0__14cUnknown2913B0);
#ifdef SKIP_ASM
void cUnknown2913B0::func_001CB5F0() { delete[] Unknown4AD0; }
#endif

INCLUDE_ASM("render/ps2graphicsman", ClearFlareQueues__14cUnknown2913B0);
#ifdef SKIP_ASM
// 100%: as HasQueuedFlares.
void cUnknown2913B0::ClearFlareQueues()
{
    for (int i = 0; i < 2; i++) {
        Unknown14B8[Unknown1468][i] = 0;
        Unknown3CD0[Unknown1468][i].Count = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CB670);
#ifdef SKIP_ASM
// 100%: retail steps the two pointers in another way.
// A free function: main/game calls it by its plain name.
extern "C" void func_001CB670(cUnknown2913B0* graphics)
{
    for (int i = 0; i < 2; i++) {
        graphics->Unknown14B8[0][i] = 0;
        graphics->Unknown14B8[1][i] = 0;
        graphics->Unknown3CD0[0][i].Count = 0;
        graphics->Unknown3CD0[1][i].Count = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", QueueFlare__14cUnknown2913B0if);
#ifdef SKIP_ASM
// 43.02%: checked against the assembly; the behaviour is the same; registers and the entry addressing differ widely.
// Queues an entry at a depth for the current view: when its ten are full, over the deepest.
void cUnknown2913B0::QueueFlare(int value, float depth)
{
    ASSERT(depth > 0.0f && depth < D_002852F8.Game->CourseConf->Unknown5C);
    int view = Unknown1474;
    ASSERT(static_cast<unsigned int>(view) < 2);
    int& count = Unknown14B8[Unknown1468][view];
    tDepthEntry* entries = reinterpret_cast<tDepthEntry*>(reinterpret_cast<char*>(Unknown14D0) + Unknown1468 * 0x1400 + view * 0xA00);
    tDepthEntry* entry;
    if (count < 10) {
        entry = &entries[count++];
    } else {
        float deepest = 0.0f;
        int found = -1;
        for (int i = 0; i < count; i++) {
            if (deepest < entries[i].Depth) {
                deepest = entries[i].Depth;
                found = i;
            }
        }
        if (deepest < 0.0f) {
            return;
        }
        entry = &entries[found];
    }
    entry->Depth = depth;
    entry->Value = value;
}
#endif

#ifdef SKIP_ASM
// What the flares are drawn from (descriptive names).
// A light of the depth queue as BuildFlarePacket reads it (0x100 bytes).
struct tFlareLight {
    char* Item; // what was queued: its type at 0, velocity 0xC, place 0x24, size 0x54, height 0x56
    int X; // on the screen
    int Y;
    float Depth;
    unsigned int Limit; // the z that is in front of it
    float Intensity;
    char Unknown18[4];
    float Colour[3];
    int BlockX; // the block of the z buffer to read
    int BlockY;
    int ReadX; // the light in the block read
    int ReadY;
    const unsigned char* Data; // 24 bits a pixel
    char Unknown3C[4];
    float Centre[4][4]; // a place for each of the three squares, and one unused
    float Sizes[4][4];
    float Skews[4][4];
};
// The sun's record, one of the view's point queues (0x380 bytes).
struct tFlareSun {
    int Visible;
    int X; // on the screen
    int Y;
    unsigned int Limit;
    int BlockX; // the block of the z buffer to read
    int BlockY;
    int ReadX;
    int ReadY;
    const unsigned char* Data;
    int NumPoints;
    float Points[50][2];
    struct {
        float Intensity;
        float Length;
    } Rays[51];
    float GlareCentre[4];
    float GlareSize[4];
    float GlareSkew[4];
};

// The pixels of the rectangle of a 16 wide block whose z is not beyond the limit.
static inline int countSeen(const unsigned char* data, int x0, int y0, int width, int height, unsigned int limit)
{
    int seen = 0;
    for (int j = 0; j < height; j++) {
        const unsigned char* p = data + (x0 + (y0 + j) * 16) * 3;
        for (int i = 0; i < width; i++) {
            unsigned int z = p[0] | p[1] << 8 | p[2] << 16;
            p += 3;
            if (z <= limit) {
                seen++;
            }
        }
    }
    return seen;
}

static inline unsigned long flareVertex(float x, float y)
{
    return static_cast<long>(static_cast<int>(x)) | static_cast<long>(static_cast<int>(y)) << 16 | 0x100000000UL;
}

// The texture coordinates and places of a square's four corners (a strip).
static inline void writeCorners(unsigned long* q, const float* centre, const float* size, const float* skew,
                                unsigned long uv0, unsigned long uv1, unsigned long uv2, unsigned long uv3)
{
    q[0] = uv0;
    q[1] = flareVertex(centre[0] - size[0] + skew[0], centre[1] - size[1] + skew[1]);
    q[2] = uv1;
    q[3] = flareVertex(centre[0] + size[0] + skew[0], centre[1] + size[1] + skew[1]);
    q[4] = uv2;
    q[5] = flareVertex(centre[0] - size[0] - skew[0], centre[1] - size[1] - skew[1]);
    q[6] = uv3;
    q[7] = flareVertex(centre[0] + size[0] - skew[0], centre[1] + size[1] - skew[1]);
}
extern "C" void BuildSunFlarePacket(cUnknown2913B0* graphics, unsigned long** packet, int view);
extern "C" void SetUpSunFlare(cUnknown2913B0* graphics);
float fCos(float angle); // cosine
float fSin(float angle); // sine
#endif

INCLUDE_ASM("render/ps2graphicsman", SetUpFlares__14cUnknown2913B0);
#ifdef SKIP_ASM
// 43.85%: checked against the assembly; the behaviour is the same; registers, spills and the order of the vector
// arithmetic differ.
// Sets up the view's flares for this frame: the sun's record, and for each queued light its place and depth on the
// screen, the block of the z buffer to read, three squares (the middle and two that grow toward the screen's centre),
// its colour and its fade.
void cUnknown2913B0::SetUpFlares()
{
    char* game = *reinterpret_cast<char**>(reinterpret_cast<char*>(&D_002852F8) + 0x6EC);
    const char* settings = *reinterpret_cast<const char* const*>(game + 0x24);
    if (*reinterpret_cast<const int*>(settings)) {
        SetUpSunFlare(this);
    }
    if (!Unknown14B8[Unknown1468][Unknown1474]) {
        return;
    }

    float view[4][4];
    memcpy(view, D_00296264[0], sizeof(view));
    // The view's three axes: its columns.
    t4Vector right(view[0][0], view[1][0], view[2][0], 0.0f);
    t4Vector up(view[0][1], view[1][1], view[2][1], 0.0f);
    t4Vector facing(view[0][2], view[1][2], view[2][2], 0.0f);

    for (int i = 0; i < Unknown14B8[Unknown1468][Unknown1474]; i++) {
        tFlareLight* light = reinterpret_cast<tFlareLight*>(reinterpret_cast<char*>(Unknown14D0) +
                                                            Unknown1468 * 0x1400 + Unknown1474 * 0xA00 + i * 0x100);
        const float* place = reinterpret_cast<const float*>(light->Item + 0x24);
        t4Vector position(place[0], place[1], place[2], 1.0f);
        t4Vector onScreen = ProjectToScreen(position);
        int x = static_cast<int>(onScreen.x() -
                                 (2048.0f - static_cast<float>(static_cast<unsigned int>(Unknown240) >> 1)));
        int y = static_cast<int>(onScreen.y() -
                                 (2048.0f - static_cast<float>(static_cast<unsigned int>(Unknown244) >> 1)));

        // The depth it is tested at: a little toward the camera, more the higher it is.
        float toward = 50.0f;
        short level = *reinterpret_cast<const short*>(light->Item + 0x56);
        if (level > 0) {
            toward = level * 100.0f + 50.0f;
        }
        t4Vector nearer(position.x() - facing.x() * toward, position.y() - facing.y() * toward,
                        position.z() - facing.z() * toward, 1.0f);
        int z = static_cast<int>(ProjectToScreen(nearer).z());
        if (z < 0) {
            z = 0;
        } else if (z > 0xFFFFFF) {
            z = 0xFFFFFF;
        }

        const int* rect = reinterpret_cast<const int*>(&Unknown1478[Unknown1468][Unknown1474]);
        int left = rect[0];
        int top = rect[1];
        int width = rect[2];
        int height = rect[3];
        if (x < left) {
            x = left;
        } else if (x > left + width - 1) {
            x = left + width - 1;
        }
        if (y < top) {
            y = top;
        } else if (y > top + height - 1) {
            y = top + height - 1;
        }
        // The 16 by 8 block round it, kept inside the view, and where in the block it is.
        int blockX = x - 8;
        int blockY = y - 4;
        int readX = 8;
        int readY = 4;
        if (blockX < left) {
            readX = 8 - (left - blockX);
            blockX = left;
        } else if (x + 8 > static_cast<int>(static_cast<float>(left + width))) {
            int over = blockX - (left + width - 16);
            blockX -= over;
            readX = over + 8;
        }
        if (blockY < top) {
            readY = 4 - (top - blockY);
            blockY = top;
        } else if (y + 4 > static_cast<int>(static_cast<float>(top + height))) {
            int over = blockY - (top + height - 8);
            blockY -= over;
            readY = over + 4;
        }
        light->Limit = z;
        light->BlockX = blockX;
        light->BlockY = blockY;
        light->ReadX = readX;
        light->ReadY = readY;
        light->X = x;
        light->Y = y;

        short kind = *reinterpret_cast<const short*>(light->Item + 0x54);
        float scale = 0.0f;
        switch (kind) {
        case 1:
            scale = 100.739632f;
            break;
        case 2:
            scale = 200.078415f;
            break;
        case 3:
            scale = 300.0f;
            break;
        }

        // The first square, of the light's own size.
        place = reinterpret_cast<const float*>(light->Item + 0x24);
        t4Vector middle(place[0], place[1], place[2], 1.0f);
        t4Vector centre = ProjectToScreen(middle);
        t4Vector beside(middle.x() + right.x() * scale, middle.y() + right.y() * scale,
                        middle.z() + right.z() * scale, 1.0f);
        t4Vector besideOnScreen = ProjectToScreen(beside);
        t4Vector above(middle.x() + up.x() * scale, middle.y() + up.y() * scale, middle.z() + up.z() * scale, 1.0f);
        t4Vector aboveOnScreen = ProjectToScreen(above);
        *reinterpret_cast<t4Vector*>(light->Centre[0]) = centre * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Sizes[0]) = (besideOnScreen - centre) * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Skews[0]) = (aboveOnScreen - centre) * 16.0f;

        // The second: larger the nearer the light is to the middle of the screen.
        float fromX = (static_cast<float>(x) + x) / static_cast<unsigned int>(Unknown240) - 1.0f;
        float fromY = (static_cast<float>(y) + y) / static_cast<unsigned int>(Unknown244) - 1.0f;
        float glow = (1.41421998f - EA::Math::fSqrt(fromX * fromX + fromY * fromY)) * 0.707103550f;
        glow = glow * glow;
        glow = glow * glow;
        float spread = glow * 1.00958133f;
        float length = scale * (*reinterpret_cast<const float*>(settings + 0x34) + spread);
        centre = ProjectToScreen(middle);
        t4Vector beside2(middle.x() + right.x() * length, middle.y() + right.y() * length,
                         middle.z() + right.z() * length, 1.0f);
        besideOnScreen = ProjectToScreen(beside2);
        t4Vector above2(middle.x() + up.x() * length, middle.y() + up.y() * length, middle.z() + up.z() * length, 1.0f);
        aboveOnScreen = ProjectToScreen(above2);
        *reinterpret_cast<t4Vector*>(light->Centre[1]) = centre * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Sizes[1]) = (besideOnScreen - centre) * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Skews[1]) = (aboveOnScreen - centre) * 16.0f;

        // The third: turned by where the light is across the screen.
        float angle = -(fromX * 3.1415927f * 0.5f);
        float cosine = fCos(angle);
        float sine = fSin(angle);
        angle += 1.5707964f;
        float cosine2 = fCos(angle);
        float sine2 = fSin(angle);
        float reach = scale * (*reinterpret_cast<const float*>(settings + 0x38) + glow * 1.25225449f);
        t4Vector beside3(middle.x() + (right.x() * cosine + up.x() * sine) * reach,
                         middle.y() + (right.y() * cosine + up.y() * sine) * reach,
                         middle.z() + (right.z() * cosine + up.z() * sine) * reach, 1.0f);
        t4Vector above3(middle.x() + (right.x() * cosine2 + up.x() * sine2) * reach,
                        middle.y() + (right.y() * cosine2 + up.y() * sine2) * reach,
                        middle.z() + (right.z() * cosine2 + up.z() * sine2) * reach, 1.0f);
        centre = ProjectToScreen(middle);
        besideOnScreen = ProjectToScreen(beside3);
        aboveOnScreen = ProjectToScreen(above3);
        *reinterpret_cast<t4Vector*>(light->Centre[2]) = centre * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Sizes[2]) = (besideOnScreen - centre) * 16.0f;
        *reinterpret_cast<t4Vector*>(light->Skews[2]) = (aboveOnScreen - centre) * 16.0f;

        // Its colour: the direction of its velocity.
        const t3vect* velocity = reinterpret_cast<const t3vect*>(light->Item + 0xC);
        float speed = EA::Math::fSqrt(*velocity * *velocity);
        t3vect direction;
        if (speed == 0.0f) {
            direction = *velocity;
        } else {
            direction = *velocity / speed;
        }
        light->Colour[0] = direction.Vector.X * 128.0f;
        light->Colour[1] = direction.Vector.Y * 128.0f;
        light->Colour[2] = direction.Vector.Z * 128.0f;

        // It fades out over the far half of the range.
        float half = *reinterpret_cast<const float*>(settings + 0x5C) * 0.5f;
        float fade = 1.0f;
        if (half < light->Depth) {
            fade = (half - (light->Depth - half)) / half;
        }
        int type = *reinterpret_cast<const int*>(light->Item);
        if (type == 1 || type == 2) {
            light->Intensity = fade;
        }
    }
}
#endif



INCLUDE_ASM("render/ps2graphicsman", SetUpSunFlare);
#ifdef SKIP_ASM
extern const float D_002B73C8[]; // the angles round the sun at which a ray is drawn, ascending
extern const float D_002B7460[]; // how bright each is

// 37.39%: checked against the assembly; the behaviour is the same; registers, frame layout and instruction order
// differ.
// Fills the current view's sun record: nothing unless the sun is in view, else its place and depth, the block of the
// z buffer to read, the glare's square and the ends of the rays on the view's edges.
extern "C" void SetUpSunFlare(cUnknown2913B0* graphics)
{
    char* members = reinterpret_cast<char*>(graphics);
    char* game = *reinterpret_cast<char**>(reinterpret_cast<char*>(&D_002852F8) + 0x6EC);
    const char* settings = *reinterpret_cast<const char* const*>(game + 0x24);
    float view[4][4];
    memcpy(view, D_00295E90.Unknown3D4, sizeof(view));
    tFlareSun* sun = reinterpret_cast<tFlareSun*>(&graphics->Unknown3CD0[graphics->Unknown1468][graphics->Unknown1474]);

    float heading = *reinterpret_cast<const float*>(settings + 0x28) * 0.0174532925f;
    float rise = *reinterpret_cast<const float*>(settings + 0x2C) * 0.0174532925f;
    float sinHeading;
    float cosHeading;
    float sinRise;
    float cosRise;
    fSinCos(heading, &sinHeading, &cosHeading);
    fSinCos(rise, &sinRise, &cosRise);

    // The eye: the view matrix's translation, turned back.
    t4Vector place(view[3][0], view[3][1], view[3][2], view[3][3]);
    t4Vector back = -place;
    float eye[3];
    for (int i = 0; i < 3; i++) {
        eye[i] = back.x() * view[i][0] + back.y() * view[i][1] + back.z() * view[i][2] + back.w() * view[i][3];
    }

    float direction[3] = { cosHeading * cosRise, sinHeading * cosRise, sinRise };
    float farthest = *reinterpret_cast<const float*>(settings + 0x30);
    float reach = *reinterpret_cast<const float*>(members + 0x1EC);
    float size = *reinterpret_cast<const float*>(settings + 0x14);
    float distance = farthest;
    if (reach < farthest) {
        distance = reach - 1.0f;
        size *= distance / farthest;
    }
    t4Vector position(direction[0] * distance + eye[0], direction[1] * distance + eye[1],
                      direction[2] * distance + eye[2], 1.0f);

    float(*product)[4] = reinterpret_cast<float(*)[4]>(members + 0x1380);
    if (!graphics->Unknown13C0) {
        graphics->Unknown13C0 = 1;
        const float(*screen)[4] = reinterpret_cast<const float(*)[4]>(members + 0x1320);
        const float(*world)[4] = reinterpret_cast<const float(*)[4]>(members + 0x12E0);
        float result[4][4];
        for (int row = 0; row < 4; row++) {
            for (int column = 0; column < 4; column++) {
                result[row][column] = screen[0][column] * world[row][0] + screen[1][column] * world[row][1] +
                                      screen[2][column] * world[row][2] + screen[3][column] * world[row][3];
            }
        }
        memcpy(product, result, sizeof(result));
    }
    float clip[4];
    for (int column = 0; column < 4; column++) {
        clip[column] = product[0][column] * position.x() + product[1][column] * position.y() +
                       product[2][column] * position.z() + product[3][column] * position.w();
    }
    float depth = clip[2];
    float inverse = 1.0f / clip[3];
    float screenX = clip[0] * inverse;
    float screenY = clip[1] * inverse;
    const float* limits = reinterpret_cast<const float*>(members + 0x1360);
    int outside = 0;
    if (screenX < limits[0]) {
        outside = 2;
    }
    if (limits[4] < screenX) {
        outside |= 1;
    }
    if (screenY < limits[1]) {
        outside |= 8;
    }
    if (limits[5] < screenY) {
        outside |= 4;
    }
    if (inverse < 0.0f) {
        outside ^= 0x2F;
    } else {
        if (limits[2] < depth) {
            outside |= 0x20;
        }
        if (depth < limits[6]) {
            outside |= 0x10;
        }
    }
    if (outside) {
        sun->Visible = 0;
        return;
    }
    sun->Visible = 1;

    t4Vector onScreen = graphics->ProjectToScreen(position);
    int x = static_cast<int>(onScreen.x() -
                             (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->Unknown240) >> 1)));
    int y = static_cast<int>(onScreen.y() -
                             (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->Unknown244) >> 1)));
    int z = static_cast<int>(onScreen.z());
    if (z < 0) {
        z = 0;
    } else if (z > 0xFFFFFF) {
        z = 0xFFFFFF;
    }
    const int* rect = reinterpret_cast<const int*>(&graphics->Unknown1478[graphics->Unknown1468][graphics->Unknown1474]);
    int left = rect[0];
    int top = rect[1];
    int width = rect[2];
    int height = rect[3];
    if (x < left) {
        x = left;
    } else if (x > left + width - 1) {
        x = left + width - 1;
    }
    if (y < top) {
        y = top;
    } else if (y > top + height - 1) {
        y = top + height - 1;
    }

    // The 16 by 16 block round it, kept inside the view, and where in the block it is.
    int blockX = x - 8;
    int blockY = y - 8;
    int readX = 8;
    int readY = 8;
    if (blockX < left) {
        readX = 8 - (left - blockX);
        blockX = left;
    } else if (x + 8 > static_cast<int>(static_cast<float>(left + width))) {
        int over = blockX - (left + width - 16);
        blockX -= over;
        readX = over + 8;
    }
    if (blockY < top) {
        readY = 8 - (top - blockY);
        blockY = top;
    } else if (y + 8 > static_cast<int>(static_cast<float>(top + height))) {
        int over = blockY - (top + height - 16);
        blockY -= over;
        readY = over + 8;
    }
    sun->X = x;
    sun->Y = y;
    sun->Limit = z;
    sun->BlockX = blockX;
    sun->BlockY = blockY;
    sun->ReadX = readX;
    sun->ReadY = readY;

    // The glare: a square of the size facing the view, as it lands on the screen.
    t4Vector right(view[0][0] * size, view[1][0] * size, view[2][0] * size, 0.0f);
    t4Vector up(view[0][1] * size, view[1][1] * size, view[2][1] * size, 0.0f);
    t4Vector centre = graphics->ProjectToScreen(position);
    t4Vector beside(position.x() + right.x(), position.y() + right.y(), position.z() + right.z(), 1.0f);
    t4Vector besideOnScreen = graphics->ProjectToScreen(beside);
    t4Vector above(position.x() + up.x(), position.y() + up.y(), position.z() + up.z(), 1.0f);
    t4Vector aboveOnScreen = graphics->ProjectToScreen(above);
    *reinterpret_cast<t4Vector*>(sun->GlareCentre) = centre * 16.0f;
    *reinterpret_cast<t4Vector*>(sun->GlareSize) = (besideOnScreen - centre) * 16.0f;
    *reinterpret_cast<t4Vector*>(sun->GlareSkew) = (aboveOnScreen - centre) * 16.0f;

    // The angles from the sun to the view's corners, in the view's own coordinates (-1 to 1).
    float sunX = static_cast<float>(x - left) * 2.0f / width - 1.0f;
    float sunY = static_cast<float>(y - top) * 2.0f / height - 1.0f;
    float corners[4][2] = { { 1.0f, 1.0f }, { -1.0f, 1.0f }, { -1.0f, -1.0f }, { 1.0f, -1.0f } };
    float angles[4];
    for (int i = 0; i < 4; i++) {
        float dy = corners[i][1] - sunY;
        float dx = corners[i][0] - sunX;
        float angle;
        if (dx > 0.0f) {
            angle = EA::Math::fATan(dy / dx);
        } else if (dx < 0.0f) {
            angle = EA::Math::fATan(dy / dx) + 3.1415927f;
        } else {
            angle = dy > 0.0f ? 1.5707964f : -1.5707964f;
        }
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        angles[i] = angle;
    }

    // A ray at each angle of the table and at each corner, ending on the view's edge; shorter the farther it is.
    int points = 0;
    int corner = 0;
    for (int k = 0; k < 37;) {
        float angle;
        float brightness;
        if (corner < 4 && angles[corner] < D_002B73C8[k]) {
            angle = angles[corner];
            corner++;
            brightness = D_002B7460[k - 1];
        } else {
            angle = D_002B73C8[k];
            brightness = D_002B7460[k];
            k++;
        }
        float sine;
        float cosine;
        fSinCos(angle, &sine, &cosine);
        float alongX = 10.0f;
        if (cosine > 0.0f) {
            alongX = (1.0f - sunX) / cosine;
        } else if (cosine < 0.0f) {
            alongX = (-1.0f - sunX) / cosine;
        }
        float alongY = 10.0f;
        if (sine > 0.0f) {
            alongY = (1.0f - sunY) / sine;
        } else if (sine < 0.0f) {
            alongY = (-1.0f - sunY) / sine;
        }
        float edgeX;
        float edgeY;
        if (alongX < alongY) {
            edgeY = sunY + alongX * sine;
            edgeX = cosine > 0.0f ? 1.0f : -1.0f;
        } else {
            edgeX = sunX + alongY * cosine;
            edgeY = sine > 0.0f ? 1.0f : -1.0f;
        }
        float away = (edgeX - sunX) * (edgeX - sunX) + (edgeY - sunY) * (edgeY - sunY);
        if (away > 3.0f) {
            away = 3.0f;
        }
        sun->Points[points][0] = left + (edgeX + 1.0f) * 0.5f * (width - 1);
        sun->Points[points][1] = top + (edgeY + 1.0f) * 0.5f * (height - 1);
        sun->Rays[points].Intensity = brightness;
        sun->Rays[points].Length = (3.0f - away) / 3.0f;
        points++;
    }
    // The fan is closed.
    sun->Points[points][0] = sun->Points[0][0];
    sun->Points[points][1] = sun->Points[0][1];
    sun->NumPoints = points + 1;
    sun->Rays[points] = sun->Rays[0];
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ReadFlareDepth__14cUnknown2913B0);
#ifdef SKIP_ASM
// 76.82%: checked against the assembly; the same packets and register writes; registers and the order of the loads
// differ.
// Reads back a 16 by 8 block of the z buffer under each entry of the two views' queues (for the lens flares): a
// local to host transfer through the GS's FINISH signal and VIF1's reverse FIFO.
void cUnknown2913B0::ReadFlareDepth()
{
    for (int view = 0; view < 2; view++) {
        int count = Unknown14B8[Unknown28C][view];
        if (!count) {
            continue;
        }
        const tDepthEntry* entries = reinterpret_cast<const tDepthEntry*>(Unknown14D0) + Unknown28C * 20 + view * 10;
        const tModeNumbers* mode = reinterpret_cast<const tModeNumbers*>(&DisplayModes[DisplayMode]);
        for (int i = 0; i < count; i++) {
            const int* entry = reinterpret_cast<const int*>(&entries[i]);
            gFinishGifPacket[0] = 0x1000000000008001UL;
            gFinishGifPacket[3] = 0x61; // FINISH
            gFinishGifPacket[4] = 0x1000000000008004UL;
            gFinishGifPacket[1] = 0xE;
            gFinishGifPacket[5] = 0xE;
            gFinishGifPacket[2] = 0;
            gFinishGifPacket[6] = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage << 5))
                            | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZFormat)) << 24)
                            | (static_cast<long>(mode->Width >> 6) << 16)
                            | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZFormat)) << 56);
            gFinishGifPacket[7] = 0x50; // BITBLTBUF
            gFinishGifPacket[8] = entry[10] | (static_cast<long>(entry[11]) << 16);
            gFinishGifPacket[9] = 0x51;               // TRXPOS
            gFinishGifPacket[10] = 0x800000010UL;     // 16 by 8
            gFinishGifPacket[11] = 0x52;              // TRXREG
            gFinishGifPacket[13] = 0x53;              // TRXDIR
            gFinishGifPacket[12] = 1;                 // local to host
            FlushCache(0);
            while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
            }
            while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
            }
            while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
            }
            while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
            }
            *reinterpret_cast<volatile unsigned long*>(0x12001000) = 2;
            func_00243BB8(0, 0);
            sendGifDma(gFinishGifPacket, 2, 6);
            while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 2)) {
            }
            *reinterpret_cast<volatile unsigned long*>(0x12001000) = 2;
            sendGifDma(&gFinishGifPacket[4], 5, 6);
            *reinterpret_cast<volatile int*>(0x10003C00) = 0x800000;          // VIF1 FIFO reversed
            *reinterpret_cast<volatile unsigned long*>(0x12001040) = 1;       // BUSDIR
            *reinterpret_cast<volatile int*>(0x10009010) = entry[14];         // D1_MADR
            *reinterpret_cast<volatile int*>(0x10009020) = 0x18;              // D1_QWC
            *reinterpret_cast<volatile int*>(0x10009000) = 0x100;
            while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
            }
            *reinterpret_cast<volatile int*>(0x10003C00) = 0;
            *reinterpret_cast<volatile unsigned long*>(0x12001040) = 0;
            func_00243BB8(0, 0);
        }
    }
}
#endif


INCLUDE_ASM("render/ps2graphicsman", BuildFlarePacket);
#ifdef SKIP_ASM
// 16.63%: checked against the assembly; the behaviour is the same; the packet pointer, registers and the order of the
// stores differ.
// Builds the packet that draws the flares of each view from what ReadFlareDepth and BuildSunFlarePacket read of the z buffer:
// for each light of the view's queue three squares, the more faded the more of it is hidden.
extern "C" void BuildFlarePacket(cUnknown2913B0* graphics)
{
    unsigned long* q = *reinterpret_cast<unsigned long**>(reinterpret_cast<char*>(graphics) + 0x146C);
    char* game = *reinterpret_cast<char**>(reinterpret_cast<char*>(&D_002852F8) + 0x6EC);
    const char* settings = game ? *reinterpret_cast<const char* const*>(game + 0x24) : 0;
    int any = 0;
    if (settings) {
        for (int i = 0; i < 2 && !any; i++) {
            if (graphics->Unknown14B8[graphics->Unknown28C][i]) {
                any = 1;
            } else if (*reinterpret_cast<const int*>(settings) &&
                       graphics->Unknown3CD0[graphics->Unknown28C][i].Count) {
                any = 1;
            }
        }
    }
    if (!any) {
        q[0] = 0x70000000;
        q[1] = 0;
        return;
    }

    q[0] = 0x10000005;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0x5000000400000000UL;
    q[4] = 0x1000000000008003UL;
    q[5] = 0xE;
    q[6] = 0x30000;
    q[7] = 0x47; // TEST_1
    q[8] = static_cast<unsigned long>(static_cast<unsigned int>(graphics->ZBufferPage)) |
           static_cast<unsigned long>(static_cast<unsigned int>(graphics->Unknown24C - 0x30)) << 24 |
           0x100000000UL;
    q[9] = 0x4E; // ZBUF_1
    q[10] = 0x48;
    q[11] = 0x42; // ALPHA_1
    q += 12;

    for (int view = 0; view < 2; view++) {
        const int* rect = reinterpret_cast<const int*>(&graphics->Unknown1478[graphics->Unknown1468][view]);
        int x = rect[0];
        int y = rect[1];
        int w = rect[2];
        int h = rect[3];
        q[0] = 0x10000003;
        q[1] = 0;
        q[2] = 0x1000000000000000UL;
        q[3] = 0x5000000200000000UL;
        q[4] = 0x1000000000008001UL;
        q[5] = 0xE;
        q[6] = static_cast<long>(x) | static_cast<long>(x - 1 + w) << 16 | static_cast<long>(y) << 32 |
               static_cast<long>(y - 1 + h) << 48;
        q[7] = 0x40; // SCISSOR_1
        q += 8;
        BuildSunFlarePacket(graphics, &q, view);

        int count = graphics->Unknown14B8[graphics->Unknown28C][view];
        for (int i = 0; i < count; i++) {
            char* light = reinterpret_cast<char*>(graphics->Unknown14D0) + graphics->Unknown28C * 0x1400 +
                          view * 0xA00 + i * 0x100;
            tFlareLight* flare = reinterpret_cast<tFlareLight*>(light);
            int x0 = flare->ReadX - 4;
            int x1 = flare->ReadX + 4;
            int y0 = flare->ReadY - 4;
            int y1 = flare->ReadY + 4;
            if (x1 > 15) {
                x1 = 15;
            }
            if (y1 > 7) {
                y1 = 7;
            }
            if (x0 < 0) {
                x0 = 0;
            }
            if (y0 < 0) {
                y0 = 0;
            }
            int width = x1 - x0 + 1;
            int height = y1 - y0 + 1;
            int seen = countSeen(flare->Data, x0, y0, width, height, flare->Limit);
            if (!seen) {
                continue;
            }
            float shown;
            if (width == 8 && height == 8) {
                shown = seen * (1.0f / 64.0f) * flare->Intensity;
            } else {
                float part = (seen - 32.0f) * (1.0f / 32.0f);
                shown = part > 0.0f ? part * flare->Intensity : flare->Intensity * 0.0f;
            }
            float brightness = graphics->Unknown1470;
            unsigned long colour =
                static_cast<long>(static_cast<int>(flare->Colour[0])) | 0x3F80000000000000UL |
                static_cast<long>(static_cast<int>(flare->Colour[2])) << 16 |
                static_cast<long>(static_cast<int>(flare->Colour[1])) << 8;

            float alpha = shown * 128.0f * *reinterpret_cast<const float*>(settings + 0x3C) * brightness;
            q[0] = 0x10000013;
            q[1] = 0;
            q[2] = 0;
            q[3] = 0x5000001200000000UL;
            q[4] = 0xA400000000008001UL;
            q[5] = 0x5353535310UL;
            q[6] = 0x154;
            q[7] = colour | static_cast<long>(static_cast<int>(alpha)) << 24;
            writeCorners(q + 8, flare->Centre[0], flare->Sizes[0], flare->Skews[0], 0, 0x7F0, 0x7F00000, 0x7F007F0);

            alpha = shown * 128.0f * *reinterpret_cast<const float*>(settings + 0x40) * brightness;
            q[16] = 0xA400000000008001UL;
            q[17] = 0x5353535310UL;
            q[18] = 0x154;
            q[19] = colour | static_cast<long>(static_cast<int>(alpha)) << 24;
            writeCorners(q + 20, flare->Centre[1], flare->Sizes[1], flare->Skews[1], 0x800, 0xFF0, 0x7F00800, 0x7F00FF0);

            // The third square shrinks with what is hidden instead of fading.
            alpha = *reinterpret_cast<const float*>(settings + 0x44) * 128.0f * brightness;
            flare->Sizes[2][0] *= shown;
            flare->Sizes[2][1] *= shown;
            flare->Skews[2][0] *= shown;
            flare->Skews[2][1] *= shown;
            q[28] = 0xA400000000008001UL;
            q[29] = 0x5353535310UL;
            q[30] = 0x154;
            q[31] = colour | static_cast<long>(static_cast<int>(alpha)) << 24;
            writeCorners(q + 32, flare->Centre[2], flare->Sizes[2], flare->Skews[2], 0x8000000, 0x80007F0, 0xFF00000, 0xFF007F0);
            q += 40;
        }
    }
    q[0] = 0x70000000;
    q[1] = 0;
}
#endif


INCLUDE_ASM("render/ps2graphicsman", BuildSunFlarePacket);
#ifdef SKIP_ASM
// 46.77%: checked against the assembly; the behaviour is the same; registers and layout differ.
// The sun's flare of one view: reads a 16 by 16 block of the z buffer under it, and adds to the packet the streaks and
// the glare, as bright as the part of the block that is not hidden.
extern "C" void BuildSunFlarePacket(cUnknown2913B0* graphics, unsigned long** packet, int view)
{
    const tModeNumbers* mode = reinterpret_cast<const tModeNumbers*>(&graphics->DisplayModes[graphics->DisplayMode]);
    tFlareSun* sun = reinterpret_cast<tFlareSun*>(&graphics->Unknown3CD0[graphics->Unknown28C][view]);
    char* game = *reinterpret_cast<char**>(reinterpret_cast<char*>(&D_002852F8) + 0x6EC);
    const char* settings = *reinterpret_cast<const char* const*>(game + 0x24);
    if (!sun->Visible) {
        return;
    }
    gFinishGifPacket[0] = 0x1000000000008001UL;
    gFinishGifPacket[3] = 0x61; // FINISH
    gFinishGifPacket[5] = 0xE;
    gFinishGifPacket[1] = 0xE;
    gFinishGifPacket[4] = 0x1000000000008004UL;
    gFinishGifPacket[2] = 0;
    gFinishGifPacket[6] = static_cast<unsigned long>(static_cast<unsigned int>(graphics->ZBufferPage << 5))
                    | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZFormat)) << 24)
                    | (static_cast<long>(mode->Width >> 6) << 16)
                    | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZFormat)) << 56);
    gFinishGifPacket[8] = sun->BlockX | (static_cast<long>(sun->BlockY) << 16);
    gFinishGifPacket[13] = 0x53;              // TRXDIR
    gFinishGifPacket[7] = 0x50;               // BITBLTBUF
    gFinishGifPacket[9] = 0x51;               // TRXPOS
    gFinishGifPacket[10] = 0x1000000010UL;    // 16 by 16
    gFinishGifPacket[11] = 0x52;              // TRXREG
    gFinishGifPacket[12] = 1;                 // local to host
    FlushCache(0);
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
    }
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 2;
    func_00243BB8(0, 0);
    sendGifDma(gFinishGifPacket, 2, 6);
    while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 2)) {
    }
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 2;
    sendGifDma(&gFinishGifPacket[4], 5, 6);
    *reinterpret_cast<volatile int*>(0x10003C00) = 0x800000;          // VIF1 FIFO reversed
    *reinterpret_cast<volatile unsigned long*>(0x12001040) = 1;       // BUSDIR
    *reinterpret_cast<volatile int*>(0x10009010) = reinterpret_cast<int>(sun->Data); // D1_MADR
    *reinterpret_cast<volatile int*>(0x10009020) = 0x30;              // D1_QWC
    *reinterpret_cast<volatile int*>(0x10009000) = 0x100;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    *reinterpret_cast<volatile int*>(0x10003C00) = 0;
    *reinterpret_cast<volatile unsigned long*>(0x12001040) = 0;
    func_00243BB8(0, 0);

    int x0 = sun->ReadX - 8;
    int y0 = sun->ReadY - 8;
    int x1 = sun->ReadX + 8;
    int y1 = sun->ReadY + 8;
    if (y1 > 15) {
        y1 = 15;
    }
    if (x1 > 15) {
        x1 = 15;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    int width = x1 - x0 + 1;
    int height = y1 - y0 + 1;
    int seen = countSeen(sun->Data, x0, y0, width, height, sun->Limit);
    if (!seen) {
        return;
    }
    float shown;
    if (width == 16 && height == 16) {
        shown = seen * (1.0f / 256.0f);
    } else {
        shown = (seen - 128.0f) * (1.0f / 128.0f);
        if (!(shown > 0.0f)) {
            shown = 0.0f;
        }
    }

    int left = static_cast<int>(2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->Unknown240) >> 1));
    int top = static_cast<int>(2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->Unknown244) >> 1));
    const int* colours = reinterpret_cast<const int*>(settings);
    float brightness = graphics->Unknown1470;
    float scale = *reinterpret_cast<const float*>(settings + 0x10) * 128.0f * shown * brightness;
    float glare = *reinterpret_cast<const float*>(settings + 0x24);
    unsigned long colour = static_cast<long>(colours[1]) | 0x3F80000000000000UL |
                           static_cast<long>(colours[3]) << 16 | static_cast<long>(colours[2]) << 8;
    unsigned long centre = static_cast<long>((left + sun->X) << 4) | static_cast<long>((top + sun->Y) << 4) << 16 |
                           0x100000000UL;
    int segments = sun->NumPoints - 1;
    if (segments > 0) {
        unsigned long* q = *packet;
        for (int i = 0; i < segments; i++) {
            float alpha = sun->Rays[i].Intensity * scale;
            q[0] = 0x10000006;
            q[1] = 0;
            q[2] = 0;
            q[3] = 0x5000000500000000UL;
            q[4] = 0x7400000000008001UL;
            q[5] = 0x5151510;
            q[6] = 0x14D;
            q[7] = colour | static_cast<long>(static_cast<int>(alpha)) << 24;
            q[8] = centre;
            q[9] = colour | static_cast<long>(static_cast<int>(alpha * sun->Rays[i].Length)) << 24;
            q[10] = static_cast<long>((left + static_cast<int>(sun->Points[i][0])) << 4) |
                    static_cast<long>((top + static_cast<int>(sun->Points[i][1])) << 4) << 16 | 0x100000000UL;
            q[11] = colour | static_cast<long>(static_cast<int>(alpha * sun->Rays[i + 1].Length)) << 24;
            q[12] = static_cast<long>((left + static_cast<int>(sun->Points[i + 1][0])) << 4) |
                    static_cast<long>((top + static_cast<int>(sun->Points[i + 1][1])) << 4) << 16 | 0x100000000UL;
            q[13] = 0;
            q += 14;
        }
        *packet = q;
    }

    sun->GlareSize[0] *= shown;
    int glareAlpha = static_cast<int>(glare * 128.0f * brightness);
    sun->GlareSize[1] *= shown;
    sun->GlareSkew[0] *= shown;
    sun->GlareSkew[1] *= shown;

    unsigned long* q = *packet;
    q[0] = 0x10000007;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0x5000000600000000UL;
    q[4] = 0xA400000000008001UL;
    q[5] = 0x5353535310UL;
    q[6] = 0x154;
    q[7] = static_cast<long>(colours[6]) | 0x3F80000000000000UL | static_cast<long>(colours[8]) << 16 |
           static_cast<long>(colours[7]) << 8 | static_cast<long>(glareAlpha) << 24;
    writeCorners(q + 8, sun->GlareCentre, sun->GlareSize, sun->GlareSkew, 0x800, 0xFF0, 0x7F00800, 0x7F00FF0);
    *packet = q + 16;
}
#endif


INCLUDE_ASM("render/ps2graphicsman", _$_12cLineBuilder);
#ifdef SKIP_ASM
// SSX Tricky's cLineBuilder destructor: writes the open strip's tags and queues the packet.
cLineBuilder::~cLineBuilder()
{
    if (DMATag != 0) {
        if (CurrentPrim != 0) {
            // Pad the packet to a quadword, then the open strip's tags (its vertex count in the GIF tag).
            ASSERT(StripLen >= 2);
            if (StripLen & 1) {
                *(*mppPacket)++ = 0;
            }
            ASSERT(((*mppPacket - DMATag) & 1) == 0);
            *CurrentPrim++ = 0x1400000000000001UL;
            *CurrentPrim++ = 0;
            *CurrentPrim++ = 0x4A;
            *CurrentPrim++ = 0;
            *CurrentPrim++ = static_cast<unsigned long>(StripLen | 0x8000) | 0x3400000000000000UL;
            *CurrentPrim++ = 0x521;
        }
        unsigned long* header = DMATag;
        unsigned long* end = *mppPacket;
        *mppPacket += 2;
        int qwc = (end - header) / 2;
        header[1] = 0;
        header[2] = 0;
        header[0] = (qwc - 1) | 0x10000000;
        header[3] = static_cast<unsigned long>(static_cast<unsigned int>(qwc - 2) | 0x50000000) << 32;
        D_002913B0.Unknown08->AddDMA(DMATag, end, 0);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::SetTexture(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF328__FP14cUnknown2913B0i);
#ifdef SKIP_ASM
void func_001CF328(cUnknown2913B0* graphics, int a)
{
    graphics->FlipDisplayBuffers(a, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF330__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's copy of operator*(const t4Vector&, float).
t4Vector func_001CF330(const t4Vector& a, float scale) { return a * scale; }
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF360__FRC8t3Vectorf);
#ifdef SKIP_ASM
// This file's copy of t3Vector's division by a float.
t3Vector func_001CF360(const t3Vector& v, float divisor)
{
    return t3Vector(v.Vector.X / divisor, v.Vector.Y / divisor, v.Vector.Z / divisor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF390__FRC8t3VectorT0);
#ifdef SKIP_ASM
// This file's copy of t3Vector's dot product.
float func_001CF390(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF3C0__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_001CF3C0(void* block)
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

INCLUDE_ASM("render/ps2graphicsman", func_001CF428__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_001CF428(void* block)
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
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The display modes: name (empty), width, height and three more.
tUnknown2913B0Mode modes[6] = {
    { "", 512, 448, 0, 49, 1 }, { "", 640, 448, 0, 49, 1 }, { "", 640, 480, 0, 49, 1 }, { "", 512, 448, 1, 49, 1 },
    { "", 640, 448, 1, 49, 1 }, { "", 640, 480, 1, 49, 1 },
};

cPS2IntC gPS2IntC = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gScreenWidth = 0;
int gScreenHeight = 0;
// The sun rays' angles.
extern const float D_002B73C8[37] = {
    0.0f, 0.261799008f, 0.453785986f, 0.541051984f, 0.698131979f, 0.959931016f,
    1.16937101f, 1.34390295f, 1.41371703f, 1.51843596f, 1.74532902f, 1.81514204f,
    1.93731499f, 1.98967505f, 2.26892805f, 2.47836709f, 2.58308697f, 2.65289998f,
    2.80997992f, 3.07177901f, 3.36848497f, 3.61283112f, 3.71755099f, 3.85717702f,
    3.9618969f, 4.2411499f, 4.45058918f, 4.69493484f, 4.79965496f, 5.00909519f,
    5.13126802f, 5.32325411f, 5.41052103f, 5.58505297f, 5.88175917f, 5.96902609f,
    6.14355898f,
};
#endif

#ifdef SKIP_ASM
// The sun rays' brightness.
extern const float D_002B7460[37] = {
    0.285714f, 0.476190001f, 0.761905015f, 0.571429014f, 0.285714f, 0.428570986f,
    0.523809016f, 0.809524f, 0.714286029f, 0.380952001f, 0.809524f, 0.666666985f,
    0.857142985f, 0.238095f, 0.428570986f, 0.714286029f, 0.809524f, 0.571429014f,
    0.285714f, 0.190476f, 0.333332986f, 0.714286029f, 0.619047999f, 0.714286029f,
    0.238095f, 0.428570986f, 0.333332986f, 0.714286029f, 0.428570986f, 0.666666985f,
    0.476190001f, 0.761905015f, 0.523809016f, 0.190476f, 0.761905015f, 0.523809016f,
    0.619047999f,
};
#endif
