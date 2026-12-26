#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "eeasm.h"
#include "eeregs.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "math/vu0micro.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/lightman.h"
#include "render/ps2intc.h"
#include "render/unknown295e90.h"
#include "visualfx/effectsloader.h"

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
void BuildFlarePacket(class cPS2GraphicsMan* graphics);
void WaitSema(int semaphore);
void func_002456B8(tDrawMatrix* out, const tDrawMatrix* a, const tDrawMatrix* b);
int sprintf(char* out, const char* format, ...);
void func_00243A00(short resetMode, short interlace, short outputMode, short fieldMode); // sceGsResetGraph
}
void func_001712C0(cPS2GraphicsMan* graphics, int flag); // flips the pages
extern "C" int func_00243BB8(int mode, int flag);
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
void SetDisplayMode(class cPS2GraphicsMan* graphics, int index);
}
extern int _gp; // the value of $gp
int RenderThreadEntry(void* arg);
int GSInterruptHandler(int cause, void* arg, void* addr);
int DMAInterruptHandler(int channel, void* arg, void* addr);
void sendGifChain(void* packet, int channel);         // sends a packet by DMA

extern int gScreenWidth; // the screen's width and height
extern int gScreenHeight;

int GetBufferBlocks(int width, int height, int frameFormat, int zFormat);

extern tDisplayMode modes[];
extern char D_5D8[] asm("D_5D8"); // the VU1 program that draws a strip
extern const char D_002B70C0[];
extern const char D_002B73B0[];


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

// The GS registers' words (sceGs's names, as SSX Tricky's render/gsregs.h has them) and two VIF codes in one doubleword.
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) | ((unsigned long)(a) << 24) | \
     ((unsigned long)(q) << 32))
#define SCE_GS_SET_ST(s, t) ((unsigned long)(s) | ((unsigned long)(t) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define VIF_CODES(first, second) (((unsigned long)(unsigned int)(second) << 32) | (first))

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

INCLUDE_ASM("render/ps2graphicsman", Init__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Descriptive names, both: the colour of the last filter, and the colour the screen is cleared to.
static inline void setColourScale(cPS2GraphicsMan& graphics, const tRGB& colour)
{
    graphics.RGBAScale[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    graphics.RGBAScale[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    graphics.RGBAScale[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
    float alpha = 1.0f;
    graphics.RGBAScale[3] = static_cast<unsigned int>(bracket(0.0f, alpha, 1.0f) * 128.0f);
}
static inline void setClearColour(cPS2GraphicsMan& graphics, const tRGB& colour)
{
    graphics.ScreenClearColour = static_cast<unsigned int>(colour.R * 255.0f) |
                                 static_cast<unsigned int>(colour.G * 255.0f) << 8 |
                                 static_cast<unsigned int>(colour.B * 255.0f) << 16;
}

// SSX Tricky's Init: the buffers, the DMA and interface registers, the kick thread, the interrupt handlers, the
// managers and the first display settings.
void cPS2GraphicsMan::Init()
{
    func_00245358();
    func_00244A08();
    func_00244EB8();
    func_00243B50();
    func_00243F30(1);
    Vertices = new ("PS2Verts", 0) tClipVertex[500];
    NumVertices = 0;
    NetMatrixValid = 0;
    TextureSet = 0;

    char* vif = new ("VifBuff", 0) char[0x198F80 * 2 + 0x40];
    VifBuffMem = vif;
    CurrentVifBuf = 0;
    char* base = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F);
    VifBuffBase = base;
    VifBuff = reinterpret_cast<unsigned long*>(base);
    VifPtr = reinterpret_cast<unsigned long*>(base);
    LensVifBuff = reinterpret_cast<unsigned long*>(new ("Lens VifBuff", 0) char[0x8000]);
    InitFlareQueues();

    *D_STAT = 0xA006;
    *D1_CHCR = 0x81;
    *D2_CHCR = 0x81;
    *GIF_CTRL = 1;
    *VIF1_FBRST = 9;
    *VIF1_ERR = 0;
    for (int i = 0; i < 10000; i++) {
    }
    unsigned int scratchpad = 0x70000000;
    SPR_REG(scratchpad)[0] = 0;
    SPR_REG(0x70000000)[1] = 0;
    while (*D1_CHCR & 0x100) {
    }
    *D1_MADR = (scratchpad & 0x0FFFFFFF) | 0x80000000; // the empty tag above, sent from the scratchpad
    *D1_QWC = 1;
    *D1_CHCR = 0x101;
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }

    KickState = 0;
    VifBufState[0] = 0;
    VifBufState[1] = 0;
    ActiveVifBuf = -1;
    ReadyVifBuf = 1;
    MinFlipWait = 1;
    FlipWaitCount = 0;
    tSemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.MaxCount = 0x10;
    sema.InitCount = 0;
    SemaId = CreateSema(&sema);
    sema.MaxCount = 1;
    sema.InitCount = 1;
    FrameSemaId = CreateSema(&sema);
    tThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.Status = 0x10;
    thread.Entry = RenderThreadEntry;
    thread.Stack = ThreadStack;
    thread.StackSize = 0x1000;
    thread.InitPriority = 5;
    thread.CurrentPriority = 5;
    thread.GpReg = &_gp;
    thread.Attr = 0;
    thread.Option = 0;
    ThreadId = CreateThread(&thread);
    DisableIntc(2);
    IntcHandlerId = func_002642D0(2, GSInterruptHandler, 0, this);
    EnableIntc(2);
    func_00265110(1);
    DmacHandlerId = func_00264300(1, DMAInterruptHandler, 0, this);
    func_00265178(1);
    StartThread(ThreadId, this);

    EnumerateDisplayModes();
    mTexMan = new ("TEX MAN", 0) cPS2TexMan;
    mTexMan->Init();
    mDrawStateMan = new ("REND MAN", 0) cPS2DrawStateMan;
    mDrawStateMan->Init();
    gPS2IntC.init();
    SetDefaultDrawState();
    DitherEnable = 1;
    long dither[16] = {0, 4, 1, 5, 6, 2, 7, 3, 1, 5, 0, 4, 7, 3, 6, 2};
    SetDitherMatrix(dither);
    setClearColour(*this, tRGB(0.0f, 0.0f, 0.0f));
    FilterEnabled = 1;
    FilterBrightness = 1.0f;
    setColourScale(*this, tRGB(1.0f, 1.0f, 1.0f));
    BrightnessScale = 1.0f;
    Widescreen = 0;
    SetDisplayMode(this, 3);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::Purge()
{
    DisableIntc(2);
    RemoveIntcHandler(2, IntcHandlerId);
    func_00265110(1);
    func_00264310(0, DmacHandlerId);
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
    DeleteSema(FrameSemaId);
    mTexMan->Purge();
    delete mTexMan;
    mDrawStateMan->Purge();
    delete mDrawStateMan;
    gPS2IntC.purge();
    if (Vertices) {
        delete[] Vertices;
    }
    freeFlareReadBuffer();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetBufferBlocks__Fiiii);
#ifdef SKIP_ASM
int GetBufferBlocks(int width, int height, int frameFormat, int zFormat)
{
    int columns = (width + 0x3F) >> 6;
    int frame;
    int depth;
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
    default:
        frame = 0;
        break;
    }
    switch (zFormat) {
    case 0x30:
    case 0x31:
        depth = columns * ((height + 0x1F) >> 5);
        break;
    case 0x32:
    case 0x3A:
        depth = columns * ((height + 0x3F) >> 6);
        break;
    default:
        depth = 0;
        break;
    }
    return (frame * 2 + depth) << 5;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnumerateDisplayModes__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::EnumerateDisplayModes()
{
    __typeof__(D_002B70C0)& format = D_002B70C0;
    NumDisplayModes = 6;
    DisplayModes = modes;
    for (int i = 0; i < NumDisplayModes; i++) {
        sprintf(modes[i].Name, format, modes[i].FrameWidth, modes[i].FrameHeight, modes[i].FramePSM == 2 ? 0x10 : (modes[i].FramePSM == 1 ? 0x18 : 0x20), static_cast<float>(GetBufferBlocks(modes[i].FrameWidth, modes[i].FrameHeight, modes[i].FramePSM, modes[i].ZPSM) << 8) / 1024.0f);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode);
#ifdef SKIP_ASM

// A free function: util/debugmenu calls it by its plain name.
extern "C" void SetDisplayMode(cPS2GraphicsMan* graphics, int index)
{
    ASSERT(index >= 0 && index < graphics->NumDisplayModes);
    if (graphics->CurrentDisplayMode != index) {
        tDisplayMode* modes = graphics->DisplayModes;
        graphics->ApplyDisplayMode(modes[index].FrameWidth, modes[index].FrameHeight, modes[index].FramePSM,
                                modes[index].ZPSM, 0, modes[index].Interlace != 0, 0);
        graphics->CurrentDisplayMode = index;
        graphics->UploadTextures();
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDitherMatrix__15cPS2GraphicsManPCl);
#ifdef SKIP_ASM
// SSX Tricky's SetDitherMatrix.
void cPS2GraphicsMan::SetDitherMatrix(const long* fields)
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

INCLUDE_ASM("render/ps2graphicsman", IsZFormatCompatible__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// GS formats: 32-, 24- and 16S-bit colour go with a 32-, 24- or 16S-bit z buffer, 16-bit colour with a 16-bit one.
int cPS2GraphicsMan::IsZFormatCompatible(int frameFormat, int zFormat)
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

INCLUDE_ASM("render/ps2graphicsman", ApplyDisplayMode__15cPS2GraphicsManiiiiiii);
#ifdef SKIP_ASM
// SSX Tricky's ApplyDisplayMode: sets the display up from a mode's numbers. 0 when the formats don't go together.
int cPS2GraphicsMan::ApplyDisplayMode(int width, int height, int frameFormat, int zFormat, int one, int interlaced,
                                  int zero)
{
    short resetMode = one;
    short interlace = interlaced;
    short fieldMode = zero;
    if (!IsZFormatCompatible(frameFormat, zFormat)) {
        return 0;
    }
    mFramePSM = frameFormat;
    mZPSM = zFormat;
    FrameCount = 0;
    FrameWidth = width;
    FrameHeight = height;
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
    FrameBufferWidth = static_cast<unsigned int>(FrameWidth + 0x3F) >> 6;
    switch (mFramePSM) {
    case 0x00: // PSMCT32
    case 0x01: // PSMCT24
    case 0x30: // PSMZ32
    case 0x31: // PSMZ24
        DitherEnable = 0;
        FrameBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x1F) >> 5);
        break;
    case 0x02: // PSMCT16
    case 0x0A: // PSMCT16S
    case 0x32: // PSMZ16
    case 0x3A: // PSMZ16S
        DitherEnable = 1;
        FrameBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x3F) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(mZPSM)) {
    case 0x30:
    case 0x31:
        ZBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x1F) >> 5);
        break;
    case 0x32:
    case 0x3A:
        ZBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x3F) >> 6);
        break;
    }
    FrameBufferBase = 0;
    DisplayBufferBase = FrameBufferPages;
    ZBufferPage = FrameBufferPages * 2;
    // What is left of the GS memory goes to the textures
    TextureMemory = (FrameBufferPages * 2 + ZBufferPages) << 5;
    TextureMemorySize = 0x4000 - TextureMemory;
    High8Memory = 0;
    if (mFramePSM == 1) {
        if (mZPSM == 0x31) {
            High8MemorySize = FrameBufferPages * 0x60;
        } else {
            High8MemorySize = FrameBufferPages * 0x40;
        }
    } else {
        High8MemorySize = 0;
    }
    FlushCache(0);
    *GS_CSR = 8; // GS_CSR: clear the VSync interrupt flag
    while (!(*GS_CSR & 8)) {
    }
    *GS_CSR;
    func_00243A00(resetMode, Interlace, OutputMode, FieldMode);
    func_001712C0(this, 0);
    mDrawStateMan->SetZBuffer(mZPSM, ZBufferPage);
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
    static_cast<cPS2GraphicsMan*>(arg)->OnGSInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnGSInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnGSInterrupt()
{
    FlipWaitCount++;
    if (KickState == 4 && FlipWaitCount >= MinFlipWait) {
        KickState = 5;
        FlipWaitCount = 0;
        iSignalSema(SemaId);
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
    static_cast<cPS2GraphicsMan*>(arg)->OnDMAInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnDMAInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnDMAInterrupt()
{
    if (KickState == 1) {
        KickState = 2;
        iSignalSema(SemaId);
        return;
    }
    if (KickState == 3) {
        KickState = 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::IsFrameReady()
{
    if (VifBufState[CurrentVifBuf] == 0 || VifBufState[CurrentVifBuf] == 1) {
        if (VifBufState[CurrentVifBuf] == 0) {
            VifBufState[CurrentVifBuf] = 1;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", isRenderThreadIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::isRenderThreadIdle() { return KickState == 0; }
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderThreadEntry__FPv);
#ifdef SKIP_ASM
// The kick thread's entry.
int RenderThreadEntry(void* graphics)
{
    return static_cast<cPS2GraphicsMan*>(graphics)->RunDmaKickThread();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RunDmaKickThread__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// SSX Tricky's RunDmaKickThread.
int cPS2GraphicsMan::RunDmaKickThread()
{
    for (;;) {
        WaitSema(SemaId);
        WaitSema(FrameSemaId);
        if (KickState == 5) {
            ASSERT(VifBufState[ActiveVifBuf] == 3);
            VifBufState[ActiveVifBuf] = 0;
            KickState = 0;
            FlipDisplayBuffers(1, 0);
        }
        if (KickState == 0 && VifBufState[ReadyVifBuf] == 2) {
            ASSERT(ActiveVifBuf != ReadyVifBuf);
            ASSERT(ActiveVifBuf < 0 || VifBufState[ActiveVifBuf] != 2);
            ActiveVifBuf = ReadyVifBuf;
            VifBufState[ActiveVifBuf] = 3;
            KickState = 1;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(ReadyVifChain);
            *D1_CHCR = 0x185;
        } else if (KickState == 2) {
            ReadFlareDepth();
            BuildFlarePacket(this);
            KickState = 3;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(LensVifBuff);
            *D1_CHCR = 0x185;
        }
        func_00264600(FrameSemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// 95.7%: the order in which the packets' fields are combined
// SSX Tricky's FlipDisplayBuffers, without its TV format bars.
void cPS2GraphicsMan::FlipDisplayBuffers(int enable1, int waitVsync)
{
    FrameCount++;
    if (!FilterEnabled && (FrameCount & 1)) {
        FrameBufferPage = FrameBufferBase;
        DisplayBufferPage = DisplayBufferBase;
    } else {
        FrameBufferPage = DisplayBufferBase;
        DisplayBufferPage = FrameBufferBase;
    }

    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) { // GS_CSR FIFO not empty
    }
    if (waitVsync) {
        *GS_CSR = 8; // GS_CSR: clear VSINT
        while (!(*GS_CSR & 8)) {
        }
        *GS_CSR;
    }

    // PMODE: EN1, MMOD, ALP 0xFF
    *GS_PMODE =
        static_cast<unsigned long>(static_cast<unsigned int>(enable1)) | (1UL << 5) | (0xFFUL << 8);
    // SMODE2: INT, FFMD
    *GS_SMODE2 =
        static_cast<unsigned long>(Interlace) | (static_cast<unsigned long>(FieldMode) << 1);
    // DISPFB1: FBP, FBW, PSM
    *GS_DISPFB1 =
        static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferPage)) |
        (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 9) | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 15);
    // DISPLAY1: DX, DY, MAGH, MAGV, DW, DH
    int fieldScale;
    if (Interlace != 0) {
        fieldScale = FieldMode == 1 ? 2 : 1;
    } else {
        fieldScale = 1;
    }
    *GS_DISPLAY1 =
        static_cast<unsigned long>(*func_00243B40() ? 0x32291 : 0x19291) | (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagH)) << 23) |
        (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagV)) << 27) | (2560UL << 32) |
        (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) - 1) * fieldScale) << 44);
    *GS_BGCOLOR = 0;

    unsigned long* start = gFlipGifPacket;
    unsigned long* p = start;
    if (FilterEnabled) {
        // Copy the drawn frame into the display buffer: GIF tag, 9 A+D
        p[0] = 0x1000000000000009;
        p[1] = 0xE;
        p[2] = static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferPage)) |
               (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
        p[3] = 0x4C;
        p[4] = 0x61;
        p[5] = 0x14;
        p[6] = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage << 5)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 14) |
               (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 20) | (10UL << 26) | (9UL << 30);
        p[7] = 6;
        p[8] = 0x30002;
        p[9] = 0x47;
        p[10] = (0x80UL << 32) | 0x44;
        p[11] = 0x42;
        p[12] = 5;
        p[13] = 8;
        p[14] = (static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(FrameHeight) - 1) << 48);
        p[15] = 0x40;
        p[16] = (static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(FrameHeight) - 1) << 48);
        p[17] = 0x41;
        p[18] = 0;
        p[19] = 0x3F;
        p[20] = 0xA400000000000001;
        p[21] = 0x5353535310;
        int blend = RGBAScale[3] != 0x80;
        p[22] = (static_cast<unsigned long>(blend) << 6) | 0x11E;
        p += 23;
        *p++ = static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBAScale[0]) * FilterBrightness)) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBAScale[1]) * FilterBrightness))
                << 8) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBAScale[2]) * FilterBrightness))
                << 16) |
               (static_cast<unsigned long>(RGBAScale[3]) << 24) | (static_cast<unsigned long>(0x3F800000) << 32);
        *p++ = 8UL << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>((-(static_cast<unsigned int>(FrameHeight) >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) << 4) |
            (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) << 4) |
            (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
    }

    // The draw context: GIF tag, 16 A+D, end of packet
    *p++ = 0x1000000000008010;
    *p++ = 0xE;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    *p++ = 0x4C;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    *p++ = 0x4D;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    *p++ = 0x4E;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    *p++ = 0x4F;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameWidth) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 32);
    *p++ = 0x18;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameWidth) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 32);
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
    *p++ = 0x1000000000008006;
    *p++ = 0xE;
    *p++ = 0x30000;
    *p++ = 0x47;
    *p++ = 6;
    *p++ = 0;
    *p++ = static_cast<unsigned long>(ScreenClearColour | 0x80000000) | (0x3F800000UL << 32);
    *p++ = 1;
    *p++ = static_cast<unsigned long>(((0x800 - (static_cast<unsigned int>(static_cast<unsigned int>(FrameWidth)) >> 1)) << 4)) |
        (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 16);
    *p++ = 5;
    *p++ = static_cast<unsigned long>(((0x800 + (static_cast<unsigned int>(static_cast<unsigned int>(FrameWidth)) >> 1)) << 4)) |
        (static_cast<unsigned long>(((0x800 + (static_cast<unsigned int>(static_cast<unsigned int>(FrameHeight)) >> 1)) << 4)) << 16);
    *p++ = 5;
    *p++ = 0x500AD;
    *p++ = 0x47;
    ASSERT((p - start) < 500);
    FlushCache(0);
    sendGifDma(gFlipGifPacket, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CopyFrameBuffer__15cPS2GraphicsManiiiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::CopyFrameBuffer(int a, int b, int c, int d, int e, int f)
{
    int first = 0;
    int second = 0;
    switch (e) {
    case 0:
        first = FrameBufferPage << 5;
        break;
    case 1:
        first = DisplayBufferPage << 5;
        break;
    case 2:
        first = TextureMemory;
        break;
    }
    switch (f) {
    case 0:
        second = FrameBufferPage << 5;
        break;
    case 1:
        second = DisplayBufferPage << 5;
        break;
    case 2:
        second = TextureMemory;
        break;
    }
    CopyImage(first, second, c, d, FrameWidth, mFramePSM, a, b);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CopyImage__15cPS2GraphicsManiiiiiiii);
#ifdef SKIP_ASM
// Copies a rectangle from one place in GS memory to another: both buffers have the width and format given.
void cPS2GraphicsMan::CopyImage(int src, int dst, int w, int h, int width, int psm, int x, int y)
{
    unsigned long* packet = VifPtr;
    packet[0] = 0x10000008;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x5000000600000000UL;
    packet[4] = 0x1000000000008005UL;
    packet[5] = 0xE;
    packet[6] = static_cast<unsigned long>(src) | (static_cast<unsigned long>(width >> 6) << 16) |
                (static_cast<unsigned long>(psm) << 24) | (static_cast<unsigned long>(dst) << 32) |
                (static_cast<unsigned long>(width >> 6) << 48) | (static_cast<unsigned long>(psm) << 56);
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
    VifPtr = packet + 20;
    mDrawStateMan->AddDMA(packet, packet + 18, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", QueueImageUpload__15cPS2GraphicsManiiiiiiii);
#ifdef SKIP_ASM
// 94.61%: checked against the assembly; the behaviour is the same; registers differ, and ours keeps one more of the
// packet's addresses on the stack.
// The same upload as UploadImageRows, built in the frame's packet buffer and queued with the draw state instead of
// being sent at once: every DMA tag carries a VIF DIRECT code and refers to its strip of the image.
void cPS2GraphicsMan::QueueImageUpload(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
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
    mDrawStateMan->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImage__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::UploadImage(int a, int b, int c, int d, int e)
{
    FlushCache(0);
    UploadImageRows(e, FrameBufferPage << 5, c, d, FrameWidth, mFramePSM, a, b);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImageRows__15cPS2GraphicsManiiiiiiii);
#ifdef SKIP_ASM
// SSX Tricky's UploadImageRows: sends an image to GS memory in strips of as many rows as one transfer takes.
void cPS2GraphicsMan::UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
{
    int bpr = 0;
    unsigned long* packet = SPR_REG(0x70000000);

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
    while (*D2_CHCR & 0x100) {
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
        packet[16] = (height != 0 ? 3UL << 28 : 0) | qwc | (static_cast<unsigned long>(src) << 32);
        dsay += rows;
        packet[17] = 0;
        packet += 18;
        src += bpr * rows;
    } while (height != 0);

    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawFrame__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 96.79%: checked against the assembly; the behaviour is the same; loads are in another order, and ours loads this+8
// once more (the assertion).
// Ends the frame: closes the packet, waits for the other buffer and swaps them.
void cPS2GraphicsMan::DrawFrame()
{
    unsigned long* start = VifPtr;
    mDrawStateMan->BuildChain(VifPtr);
    ASSERT((VifPtr - VifBuff) <= 0x331F0);
    FlushCache(0);
    WaitSema(FrameSemaId);
    ReadyVifBuf = CurrentVifBuf;
    ReadyVifChain = start;
    VifBufState[ReadyVifBuf] = 2;
    ASSERT(mDrawStateMan);
    func_00264600(FrameSemaId);
    func_00264600(SemaId);
    CurrentVifBuf = CurrentVifBuf == 0;
    VifPtr = VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase + CurrentVifBuf * 0x198F80);
    SetDefaultDrawState();
    mDrawStateMan->Clear();
    mTexMan->UpdateTextures();
    gPS2IntC.onFrameDrawn();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::LockFrameToTexture(int index)
{
    unsigned long* start = VifPtr;
    mTexMan->AddFrameTargetPacket(index, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    mDrawStateMan->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ShadowClearLockTexture__15cPS2GraphicsManiRC5tARGB);
#ifdef SKIP_ASM
void cPS2GraphicsMan::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    unsigned long* start = VifPtr;
    D_00295E90.BoarderRenderSetTexture(textureId, 1);
    mTexMan->AddClearPacket(textureId, colour, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    mDrawStateMan->AddDMA(start, end, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPviiiiPCcT1ii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddTexture(void* pixels, int width, int height, int mipmaps, int bits, const char* name,
                                  void* palette, int one, int type)
{
    return mTexMan->AddTexture(static_cast<char*>(pixels), width, height, mipmaps, bits, name,
                              static_cast<char*>(palette), one, static_cast<eGMTexLockType>(type));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddLockedFrameTexture__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddLockedFrameTexture(int width, int height, int one)
{
    return mTexMan->AddLockedFrameTexture(width, height, one);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureWidth__15cPS2GraphicsMani);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetTextureWidth(int textureId)
{
    ASSERT(mTexMan->LoadTextures);
    return mTexMan->Textures[textureId].Width;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureHeight__15cPS2GraphicsMani);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetTextureHeight(int textureId)
{
    ASSERT(mTexMan->LoadTextures);
    return mTexMan->Textures[textureId].Height;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitTextures__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitTextures(int flags) { mTexMan->beginLoad(flags); }
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::UploadTextures()
{
    mTexMan->layOutMemory(TextureMemory, TextureMemorySize, High8Memory, High8MemorySize);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PurgeTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PurgeTextures()
{
    Texture1 = -1;
    Texture2 = -1;
    mTexMan->freeTextures();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RestoreFrameLock__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Queues a packet that draws into the whole frame: the frame buffer, the window as the scissor and the screen's
// centre as the offset.
void cPS2GraphicsMan::RestoreFrameLock()
{
    unsigned long* packet = VifPtr;
    packet[0] = 0x10000005;
    packet[1] = 0;
    packet[2] = 0x1300000000000000UL;
    packet[3] = 0x5000000400000000UL;
    packet[4] = 0x1000000000008003UL;
    packet[5] = 0xE;
    packet[6] = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage)) |
                (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    packet[7] = 0x4C;
    packet[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) | (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    packet[9] = 0x40;
    packet[10] = static_cast<unsigned long>(static_cast<unsigned int>((0x800 - (static_cast<unsigned int>(FrameWidth) >> 1)) << 4)) |
                 (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 32);
    packet[11] = 0x18;
    VifPtr = packet + 14;
    mDrawStateMan->AddDMA(packet, packet + 12, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTexture(int textureId, int context)
{
    if (textureId >= 0) {
        TextureSet = 1;
    } else {
        TextureSet = 0;
    }
    switch (context) {
    case 1:
        if (Texture1 != textureId) {
            Texture1 = textureId;
            mDrawStateMan->SetTextures(textureId, Texture2);
        }
        break;
    case 2:
        if (Texture2 != textureId) {
            Texture2 = textureId;
            mDrawStateMan->SetTextures(Texture1, textureId);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDefaultDrawState__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDefaultDrawState()
{
    State.AlphaSort = 0;
    State.AlphaSortKey = 0;
    State.DrawLayer = 3;
    State.Shader = SHADER_NONE;
    State.Program = VU1PROGRAM_DEFAULT;
    State.TextureClamp1 = 0;
    State.BlendMode1 = 0;
    State.DepthMask1 = 0;
    State.TextureClamp2 = 0;
    State.BlendMode2 = 0;
    State.DepthMask2 = 0;
    State.DepthTest1 = GM_DEPTHTEST_GEQUAL;
    State.AlphaTest1 = 2;
    State.AlphaReference1 = 0.1f;
    State.DepthTest2 = GM_DEPTHTEST_GEQUAL;
    State.AlphaTest2 = 2;
    State.AlphaReference2 = 0.1f;
    mDrawStateMan->setState(State);
    Texture1 = -1;
    Texture2 = -1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetBlendMode__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetBlendMode(int value, int context)
{
    switch (context) {
    case 1:
        if (State.BlendMode1 != value) {
            State.BlendMode1 = value;
            mDrawStateMan->setState(State);
        }
        break;
    case 2:
        if (State.BlendMode2 != value) {
            State.BlendMode2 = value;
            mDrawStateMan->setState(State);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTextureClamp__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTextureClamp(int value, int context)
{
    switch (context) {
    case 1:
        if (State.TextureClamp1 != value) {
            State.TextureClamp1 = value;
            mDrawStateMan->setState(State);
        }
        break;
    case 2:
        if (State.TextureClamp2 != value) {
            State.TextureClamp2 = value;
            mDrawStateMan->setState(State);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDepthMask__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDepthMask(int value, int context)
{
    switch (context) {
    case 1:
        if (State.DepthMask1 != value) {
            State.DepthMask1 = value;
            mDrawStateMan->setState(State);
        }
        break;
    case 2:
        if (State.DepthMask2 != value) {
            State.DepthMask2 = value;
            mDrawStateMan->setState(State);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetPixelTest__15cPS2GraphicsManiifi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetPixelTest(int value, int value2, float f, int context)
{
    switch (context) {
    case 1:
        if (State.DepthTest1 != value || State.AlphaTest1 != value2 || State.AlphaReference1 != f) {
            State.DepthTest1 = static_cast<eGMDepthTest>(value);
            State.AlphaTest1 = value2;
            State.AlphaReference1 = f;
            mDrawStateMan->setState(State);
        }
        break;
    case 2:
        if (State.DepthTest2 != value || State.AlphaTest2 != value2 || State.AlphaReference2 != f) {
            State.DepthTest2 = static_cast<eGMDepthTest>(value);
            State.AlphaTest2 = value2;
            State.AlphaReference2 = f;
            mDrawStateMan->setState(State);
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDrawLayer__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDrawLayer(int layer)
{
    if (State.DrawLayer != layer) {
        State.DrawLayer = layer;
        mDrawStateMan->setState(State);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetAlphaSort__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetAlphaSort(int a, int b)
{
    if (State.AlphaSort != a || State.AlphaSortKey != b) {
        State.AlphaSort = a;
        State.AlphaSortKey = b;
        mDrawStateMan->setState(State);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001C5350__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001C5350() {}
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

INCLUDE_ASM("render/ps2graphicsman", SetViewportPerspective__15cPS2GraphicsManfffffff);
#ifdef SKIP_ASM
// Sets a perspective projection for a view's rectangle: the matrices to clip space, the guard band and GS
// coordinates, the scissor and the sort key's range (SSX Tricky's SetViewportPerspective).
void cPS2GraphicsMan::SetViewportPerspective(float x, float y, float w, float h, float zNear, float zFar, float fov)
{
    float zScale;
    float zCentre;
    float zMax;
    if (mZPSM == 0x31) {
        zMax = 16777215.0f;
        zScale = -8388486.0f;
        zCentre = 8388486.0f;
    } else {
        zMax = 65535.0f;
        zScale = -32767.5f;
        zCentre = 32767.5f;
    }
    CurrentFarZ = zFar;
    CurrentFOV = fov;
    float aspect = static_cast<float>(FrameHeight) * 1.3333334f / static_cast<float>(FrameWidth);
    float sine;
    float cosine;
    fSinCos(fov, &sine, &cosine);
    float sx = w * 0.5f / (sine / cosine);
    float sy = sx * aspect;
    if (Widescreen == 1) {
        sx *= 0.75f;
    }
    float offX = 32768.0f - static_cast<float>(FrameWidth * 8);
    float offY = 32768.0f - static_cast<float>(FrameHeight * 8);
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
    ScreenBounds[0] = x * 16.0f + offX;
    ScreenBounds[1] = y * 16.0f + offY;
    ScreenBounds[2] = zz * zNear + zOffset;
    ScreenBounds[4] = (x + w) * 16.0f + offX;
    ScreenBounds[5] = (y + h) * 16.0f + offY;
    ScreenBounds[6] = zz * zFar + zOffset;
    ScreenBounds[3] = 1.0f / zNear;
    ScreenBounds[7] = 1.0f / zFar;
    NetMatrixValid = 0;
    float aspect2 = aspect * (w / h);
    float px = 1.0f / func_00252148(fov);
    float py = 1.0f / func_00252148(fov) * aspect2;
    if (Widescreen == 1) {
        px *= 0.75f;
    }
    float width = static_cast<float>(FrameWidth);
    float cx = -(width * 0.5f) + w * 0.5f + x;
    float height = static_cast<float>(FrameHeight);
    float cy = -(height * 0.5f) + h * 0.5f + y;
    float zA = (zFar + zNear) / (zFar - zNear);
    float zB = -(2.0f * zFar * zNear) / (zFar - zNear);
    ViewState.ProjMatrix.M[0][0] = px;
    ViewState.ProjMatrix.M[0][1] = 0.0f;
    ViewState.ProjMatrix.M[0][2] = 0.0f;
    ViewState.ProjMatrix.M[0][3] = 0.0f;
    ViewState.ProjMatrix.M[1][0] = 0.0f;
    ViewState.ProjMatrix.M[1][1] = py;
    ViewState.ProjMatrix.M[1][2] = 0.0f;
    ViewState.ProjMatrix.M[1][3] = 0.0f;
    ViewState.ProjMatrix.M[2][0] = 0.0f;
    ViewState.ProjMatrix.M[2][1] = 0.0f;
    ViewState.ProjMatrix.M[2][2] = zA;
    ViewState.ProjMatrix.M[2][3] = 1.0f;
    ViewState.ProjMatrix.M[3][0] = 0.0f;
    ViewState.ProjMatrix.M[3][1] = 0.0f;
    ViewState.ProjMatrix.M[3][2] = zB;
    ViewState.ProjMatrix.M[3][3] = 0.0f;
    ViewState.ScreenScale.Vector.X = w * 0.5f;
    ViewState.ScreenScale.Vector.Y = -(h * 0.5f);
    ViewState.ScreenScale.Vector.Z = zScale;
    ViewState.ScreenScale.Vector.W = 0.0f;
    ViewState.ScreenOffset.Vector.X = cx + 2047.5f;
    ViewState.ScreenOffset.Vector.Y = cy + 2047.5f;
    ViewState.ScreenOffset.Vector.Z = zCentre;
    ViewState.ScreenOffset.Vector.W = 0.0f;
    float gw = 896.0356f - 2.0f * EA::Math::fAbs(cx);
    float gh = 1024.0325f - 2.0f * EA::Math::fAbs(cy);
    ViewState.GuardBandProjMatrix.M[0][0] = w / gw * px;
    ViewState.GuardBandProjMatrix.M[0][1] = 0.0f;
    ViewState.GuardBandProjMatrix.M[0][2] = 0.0f;
    ViewState.GuardBandProjMatrix.M[0][3] = 0.0f;
    ViewState.GuardBandProjMatrix.M[1][0] = 0.0f;
    ViewState.GuardBandProjMatrix.M[1][1] = h / gh * py;
    ViewState.GuardBandProjMatrix.M[1][2] = 0.0f;
    ViewState.GuardBandProjMatrix.M[1][3] = 0.0f;
    ViewState.GuardBandProjMatrix.M[2][0] = 0.0f;
    ViewState.GuardBandProjMatrix.M[2][1] = 0.0f;
    ViewState.GuardBandProjMatrix.M[2][2] = zA;
    ViewState.GuardBandProjMatrix.M[2][3] = 1.0f;
    ViewState.GuardBandProjMatrix.M[3][0] = 0.0f;
    ViewState.GuardBandProjMatrix.M[3][1] = 0.0f;
    ViewState.GuardBandProjMatrix.M[3][2] = zB;
    ViewState.GuardBandProjMatrix.M[3][3] = 0.0f;
    ViewState.GuardBandScale.Vector.X = gw * 0.5f;
    ViewState.GuardBandScale.Vector.Y = -(gh * 0.5f);
    ViewState.GuardBandScale.Vector.Z = zScale;
    ViewState.GuardBandScale.Vector.W = 0.0f;
    ViewState.GuardBandOffset.Vector.X = cx + 2047.5f;
    ViewState.GuardBandOffset.Vector.Y = cy + 2047.5f;
    ViewState.GuardBandOffset.Vector.Z = zCentre;
    ViewState.GuardBandOffset.Vector.W = 0.0f;
    Scissor.X = clampWindow(EA::Math::floatToInt(x), FrameWidth - 1);
    Scissor.Y = clampWindow(EA::Math::floatToInt(y), FrameHeight - 1);
    Scissor.W = clampWindow(EA::Math::floatToInt(w), FrameWidth - Scissor.X);
    Scissor.H = clampWindow(EA::Math::floatToInt(h), FrameHeight - Scissor.Y);
    SortZRange = 40000.0f;
    SortZScale.Vector.X = 1023.0f;
    SortZScale.Vector.Y = 0.0f;
    SortZScale.Vector.Z = 0.0f;
    SortZScale.Vector.W = 1023.0f / 40000.0f;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportWindow__15cPS2GraphicsManffff);
#ifdef SKIP_ASM
// 94.6%: checked against the assembly; the behaviour is the same; the order of two loads and registers differ.
// The window, kept inside the screen.
void cPS2GraphicsMan::SetViewportWindow(float x, float y, float w, float h)
{
    ASSERT(this);
    Scissor.X = bracket(0, EA::Math::floatToInt(x), FrameWidth - 1);
    Scissor.Y = bracket(0, EA::Math::floatToInt(y), FrameHeight - 1);
    Scissor.W = bracket(0, EA::Math::floatToInt(w), FrameWidth - Scissor.X);
    Scissor.H = bracket(0, EA::Math::floatToInt(h), FrameHeight - Scissor.Y);
    mDrawStateMan->SetScissor(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::ApplyView()
{
    ViewState.ViewMatrix = *D_00295E90.CurrentView;
    func_002456B8(&ViewState.GuardBandMatrix, &ViewState.GuardBandProjMatrix, &ViewState.ViewMatrix);
    func_002456B8(&ViewState.CurrentNetMatrix, &ViewState.ProjMatrix, &ViewState.ViewMatrix);
    mDrawStateMan->SelectViewState(ViewState);
    mDrawStateMan->SetScissor(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportOrthographic__15cPS2GraphicsManffffffffff);
#ifdef SKIP_ASM
// 97.46%: checked against the assembly; the behaviour is the same; registers and the order of the two divisions and
// their products differ.
// SSX Tricky's SetViewportOrthographic, the part that makes the screen matrix and the screen's bounds.
void cPS2GraphicsMan::SetViewportOrthographic(float x, float y, float w, float h, float zNear, float zFar, float left, float top,
                                   float right, float bottom)
{
    float zMax;
    if (mZPSM == 0x31) {
        zMax = 16777215.0f;
    } else {
        zMax = 65535.0f;
    }
    float sx = w / right * 16.0f;
    float sy = h / bottom * 16.0f;
    float zz = -zMax / (zFar - zNear);
    int height = FrameHeight;
    int width = FrameWidth;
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
    ScreenBounds[0] = x * 16.0f + offX;
    ScreenBounds[1] = y * 16.0f + offY;
    ScreenBounds[2] = zz * zNear + zOffset;
    ScreenBounds[3] = 1.0f;
    ScreenBounds[4] = (x + w) * 16.0f + offX;
    ScreenBounds[5] = (y + h) * 16.0f + offY;
    ScreenBounds[6] = zz * zFar + zOffset;
    ScreenBounds[7] = 1.0f;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToView__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
int cPS2GraphicsMan::ClipBoxToView(const t4Vector& min, const t4Vector& max)
{
    return clipBox(min, max, ViewState.CurrentNetMatrix.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoundBox__15cPS2GraphicsManRC8t4VectorT1RC11tDrawMatrix);
#ifdef SKIP_ASM
// SSX Tricky's ClipBoundBox (exact pair); render/ps2bezierman calls it by this name.
int cPS2GraphicsMan::ClipBoundBox(const t4Vector& min, const t4Vector& max, const tDrawMatrix& matrix)
{
    return clipBox(min, max, matrix.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToGuardBand__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
int cPS2GraphicsMan::ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max)
{
    return clipBox(min, max, ViewState.GuardBandMatrix.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToScreen__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
t4Vector cPS2GraphicsMan::ProjectToScreen(const t4Vector& v)
{
    return vu0ProjectToScreen(v, ViewState.CurrentNetMatrix.matrix(), ViewState.ScreenScale, ViewState.ScreenOffset);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToClip__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
t4Vector cPS2GraphicsMan::ProjectToClip(const t4Vector& v)
{
    return vu0ProjectToClip(v, ViewState.CurrentNetMatrix.matrix());
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC8t4VectorPC13tVertexColour);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * *positions;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        vertex->Colour = *colours;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
        colours++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC8t4VectorPC13tVertexColourPC9tVertexUV);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours,
                                  const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * *positions;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        vertex->Colour = *colours;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->U = uvs->U * vertex->Position.w();
        vertex->V = uvs->V * vertex->Position.w();
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
        colours++;
        uvs++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const t4Vector* positions)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * *positions;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a vector through a matrix, the vector first: retail builds the vector before it takes the matrix's
// address in the two functions below.
static inline t4Vector through(const t4Vector& v, const t4Matrix& m) { return m * v; }
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC7tFloat3);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const tFloat3* positions)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = through(t4Vector(positions->X, positions->Y, positions->Z, 1.0f), ScreenNetMatrix.matrix());
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        white.A = 1.0f;
        vertex->Colour = white;
        vertex->Position.x() *= vertex->Position.w();
        vertex->Position.y() *= vertex->Position.w();
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC7tFloat3iPC9tVertexUV);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const tFloat3* positions, int unused, const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = through(t4Vector(positions->X, positions->Y, positions->Z, 1.0f), ScreenNetMatrix.matrix());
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
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
        uvs++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TransformVertices__15cPS2GraphicsManiPC8t4VectoriPC9tVertexUV);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TransformVertices(int count, const t4Vector* positions, int unused, const tVertexUV* uvs)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * *positions;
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
        vertex->Code = screenOutCode(vertex->Position);
        positions++;
        vertex++;
        uvs++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderPointStrip__15cPS2GraphicsManiPC9tBxVertex);
#ifdef SKIP_ASM
// 98.60%: retail loads the game before the address of the draw state
void cPS2GraphicsMan::RenderPointStrip(int count, const tBxVertex* vertices)
{
    unsigned int program = reinterpret_cast<unsigned int>(D_5D8) >> 3;
    D_002913B0.SetVu1Program(5, 0);
    if (!TextureSet) {
        D_00295E90.BoarderRenderSetTexture(
            D_002852F8.getGame()->EffectsLoader->Textures[29], 1);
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
        *VifPtr++ = VIF_CODES(0, ((n * 3 + 2) << 16) | 0x6C008000);
        *VifPtr++ = static_cast<unsigned long>(n | 0x8000) | (0xC0B9UL << 46);
        *VifPtr++ = 0x412;
        *VifPtr++ = static_cast<long>(n) * 3;
        *VifPtr++ = 0;
        tBxVertex* dest = reinterpret_cast<tBxVertex*>(VifPtr);
        int left = n;
        while (left--) {
            *dest++ = vertices[offset];
            offset++;
        }
        VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<tBxVertex*>(VifPtr) + n);
        *VifPtr++ = 0;
        *VifPtr++ = VIF_CODES(0, program | 0x14000000);
        unsigned long* end = VifPtr;
        VifPtr += 2;
        ASSERT((VifPtr - VifBuff) <= 0x331F0);
        mDrawStateMan->AddDMA(start, end, 0);
        continued = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawMenuStrip__15cPS2GraphicsManiPC9tBxVertex);
#ifdef SKIP_ASM
// 93.40%: checked against the assembly; the behaviour is the same; registers, the stack layout and where the colour
// products are computed differ.
// Draws a textured strip given as vertices of the menus: projects them, then clips and sends them as
// DrawClippedStrip does for a list of indices.
void cPS2GraphicsMan::DrawMenuStrip(int count, const tBxVertex* vertices)
{
    tClipVertex* vertex = Vertices;
    int indices[500];
    ASSERT(count < 500);
    NumVertices = count;
    computeNetMatrix();
    int i = 0;
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * vertices->Position;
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
        vertex->Code = screenOutCode(vertex->Position);
        indices[i] = i;
        vertices++;
        vertex++;
        i++;
    }
    DrawClippedStrip(NumVertices, indices, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipLineSegment__15cPS2GraphicsManP9tBxVertexP8t4VectorPi);
#ifdef SKIP_ASM
// Cuts a line's ends to the screen, one plane at a time (codes are the ends' outcodes); returns false if none of it is left.
bool cPS2GraphicsMan::ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes)
{
    int outside = codes[0] | codes[1];
    if (outside & 0x20) {
        float w0 = points[0].w();
        float plane = ScreenBounds[3];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & 0x20) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = ScreenBounds[2];
        points[k].w() = ScreenBounds[3];
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenBounds[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > ScreenBounds[4]) {
            codes[k] |= 1;
        }
        if (points[k].y() < ScreenBounds[1]) {
            codes[k] |= 8;
        }
        if (points[k].y() > ScreenBounds[5]) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 0x10) {
        float w0 = points[0].w();
        float plane = ScreenBounds[7];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & 0x10) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = ScreenBounds[6];
        points[k].w() = ScreenBounds[7];
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenBounds[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > ScreenBounds[4]) {
            codes[k] |= 1;
        }
        if (points[k].y() < ScreenBounds[1]) {
            codes[k] |= 8;
        }
        if (points[k].y() > ScreenBounds[5]) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 8) {
        float t = (points[0].y() - ScreenBounds[1]) / (points[0].y() - points[1].y());
        int k = (codes[0] & 8) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = ScreenBounds[1];
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenBounds[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > ScreenBounds[4]) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 4) {
        float t = (points[0].y() - ScreenBounds[5]) / (points[0].y() - points[1].y());
        int k = (codes[0] & 4) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = ScreenBounds[5];
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenBounds[0]) {
            codes[k] |= 2;
        }
        if (points[k].x() > ScreenBounds[4]) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 2) {
        float plane = ScreenBounds[0];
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
        float plane = ScreenBounds[4];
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

INCLUDE_ASM("render/ps2graphicsman", RenderLineStrip__15cPS2GraphicsManiPC9tBxVertexi);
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
    ASSERT(CurrentPrim != 0);
    *(*mppPacket)++ = SCE_GS_SET_RGBAQ(vertex.R, vertex.G, vertex.B, vertex.A, floatBits(pos.Vector.W));
    *(*mppPacket)++ = SCE_GS_SET_ST(floatBits(vertex.U * pos.Vector.W), floatBits(vertex.V * pos.Vector.W));
    *(*mppPacket)++ = SCE_GS_SET_XYZ(
        static_cast<int>(pos.Vector.X),
        static_cast<int>(pos.Vector.Y), static_cast<int>(pos.Vector.Z * pos.Vector.W));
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
void cPS2GraphicsMan::RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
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
        int code = screenOutCode(point);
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
                ASSERT(ClipLineSegment(ends, points, codes));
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
            ASSERT(ClipLineSegment(ends, points, codes));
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

INCLUDE_ASM("render/ps2graphicsman", ClipPolygonByPlane__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
// Descriptive name: one pass of the triangle clipper. Cuts the polygon named by in (count corners) by one plane of the
// view's box into out, making the new vertices at the end of the array; returns out's corner count.
static inline int clipPolygon(cPS2GraphicsMan& graphics, int plane, int count, const int* in, int* out)
{
    int made = 0;
    int last = in[count - 1];
    for (int i = 0; i < count; i++) {
        int next = in[i];
        tClipVertex* vertices = graphics.Vertices;
        if (!(vertices[last].Code & plane)) {
            ASSERT(made < 9);
            out[made++] = last;
        }
        if ((vertices[last].Code ^ vertices[next].Code) & plane) {
            const tClipVertex& from = vertices[last];
            const tClipVertex& to = vertices[next];
            ASSERT(graphics.NumVertices < 500);
            ASSERT(made < 9);
            out[made] = graphics.NumVertices;
            tClipVertex& point = vertices[graphics.NumVertices++];
            if (plane & 0x30) {
                int side = plane == 0x20 ? 0 : 4;
                float t = (from.Position.w() - graphics.ScreenBounds[side + 3]) / (from.Position.w() - to.Position.w());
                float x = t * (from.Position.x() - to.Position.x());
                float y = t * (from.Position.y() - to.Position.y());
                float colour = t * to.Position.w() / graphics.ScreenBounds[side + 3];
                point.Position.x() = from.Position.x() - x;
                point.Position.y() = from.Position.y() - y;
                point.Position.z() = graphics.ScreenBounds[side + 2];
                point.Position.w() = graphics.ScreenBounds[side + 3];
                point.U = from.U + t * (to.U - from.U);
                point.V = from.V + t * (to.V - from.V);
                point.Colour.G = from.Colour.G + colour * (to.Colour.G - from.Colour.G);
                point.Colour.B = from.Colour.B + colour * (to.Colour.B - from.Colour.B);
                point.Colour.A = from.Colour.A + colour * (to.Colour.A - from.Colour.A);
                point.Colour.R = from.Colour.R + colour * (to.Colour.R - from.Colour.R);
                vertices[out[made]].Code = 0;
                if (point.Position.x() < graphics.ScreenBounds[0]) {
                    vertices[out[made]].Code |= 2;
                }
                if (graphics.ScreenBounds[4] < point.Position.x()) {
                    vertices[out[made]].Code |= 1;
                }
                if (point.Position.y() < graphics.ScreenBounds[1]) {
                    vertices[out[made]].Code |= 8;
                }
                if (graphics.ScreenBounds[5] < point.Position.y()) {
                    vertices[out[made]].Code |= 4;
                }
            } else if (plane & 0xC) {
                int side = plane == 8 ? 1 : 5;
                float t = (from.Position.y() - graphics.ScreenBounds[side]) / (from.Position.y() - to.Position.y());
                float x = t * (from.Position.x() - to.Position.x());
                float z = t * (from.Position.z() - to.Position.z());
                float w = t * (from.Position.w() - to.Position.w());
                point.Position.x() = from.Position.x() - x;
                point.Position.y() = graphics.ScreenBounds[side];
                point.Position.z() = from.Position.z() - z;
                point.Position.w() = from.Position.w() - w;
                point.U = from.U + t * (to.U - from.U);
                point.V = from.V + t * (to.V - from.V);
                point.Colour.G = from.Colour.G + t * (to.Colour.G - from.Colour.G);
                point.Colour.B = from.Colour.B + t * (to.Colour.B - from.Colour.B);
                point.Colour.A = from.Colour.A + t * (to.Colour.A - from.Colour.A);
                point.Colour.R = from.Colour.R + t * (to.Colour.R - from.Colour.R);
                vertices[out[made]].Code = 0;
                if (point.Position.x() < graphics.ScreenBounds[0]) {
                    vertices[out[made]].Code |= 2;
                }
                if (graphics.ScreenBounds[4] < point.Position.x()) {
                    vertices[out[made]].Code |= 1;
                }
            } else {
                int side = plane == 2 ? 0 : 4;
                float t = (from.Position.x() - graphics.ScreenBounds[side]) / (from.Position.x() - to.Position.x());
                point.Position.x() = graphics.ScreenBounds[side];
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
void cPS2GraphicsMan::ClipPolygonByPlane(int a, int b, int c)
{
    int corners[2][9];
    int* in = corners[0];
    int* out = corners[1];
    in[0] = a;
    in[1] = b;
    in[2] = c;
    int count = 3;
    tClipVertex* vertices = Vertices;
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

INCLUDE_ASM("render/ps2graphicsman", DrawTransformedStrip__15cPS2GraphicsManiPCi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DrawTransformedStrip(int count, const int* indices)
{
    unsigned long* start = VifPtr;
    if (TextureSet) {
        int qwords = (count * 3 + 1) / 2;
        *VifPtr++ = (qwords + 4) | 0x10000000;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = VIF_CODES(0, (qwords + 3) | 0x50000000);
        *VifPtr++ = (0x14000000UL << 32) | 1;
        *VifPtr++ = 0;
        *VifPtr++ = 0x5C;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(count | 0x8000) | (0xD000UL << 46);
        *VifPtr++ = 0x521;
        for (int i = 0; i < count; i++) {
            const tClipVertex& vertex = Vertices[indices[i]];
            const tVertexColour& colour = vertex.Colour; // alpha, red, green and blue in that order
            *VifPtr++ = SCE_GS_SET_RGBAQ(
                static_cast<int>(colour.G * 128.0f), static_cast<int>(colour.B * 128.0f),
                static_cast<int>(colour.A * 128.0f), static_cast<int>(colour.R * 128.0f), *reinterpret_cast<const int*>(&vertex.Position.w()));
            *VifPtr++ = SCE_GS_SET_ST(
                *reinterpret_cast<const int*>(&vertex.U),
                *reinterpret_cast<const int*>(&vertex.V));
            *VifPtr++ = SCE_GS_SET_XYZ(
                static_cast<int>(vertex.Position.x()),
                static_cast<int>(vertex.Position.y()), static_cast<int>(vertex.Position.z() * vertex.Position.w()));
        }
        if (count & 1) {
            *VifPtr++ = 0;
        }
    } else {
        *VifPtr++ = (count + 4) | 0x10000000;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = VIF_CODES(0, (count + 3) | 0x50000000);
        *VifPtr++ = (0x14000000UL << 32) | 1;
        *VifPtr++ = 0;
        *VifPtr++ = 0x4C;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(count | 0x8000) | (0x9000UL << 46);
        *VifPtr++ = 0x51;
        for (int i = 0; i < count; i++) {
            const tClipVertex& vertex = Vertices[indices[i]];
            const tVertexColour& colour = vertex.Colour; // alpha, red, green and blue in that order
            *VifPtr++ = SCE_GS_SET_RGBAQ(
                static_cast<int>(colour.G * 128.0f), static_cast<int>(colour.B * 128.0f),
                static_cast<int>(colour.A * 128.0f), static_cast<int>(colour.R * 128.0f), *reinterpret_cast<const int*>(&vertex.Position.w()));
            *VifPtr++ = SCE_GS_SET_XYZ(
                static_cast<int>(vertex.Position.x()),
                static_cast<int>(vertex.Position.y()), static_cast<int>(vertex.Position.z() * vertex.Position.w()));
        }
    }
    unsigned long* end = VifPtr;
    VifPtr = end + 2;
    ASSERT((VifPtr - VifBuff) <= 0x331F0);
    mDrawStateMan->AddDMA(start, end, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawClippedStrip__15cPS2GraphicsManiPCii);
#ifdef SKIP_ASM
// Draws a strip of the transformed vertices, clipping the triangles that leave the view.
void cPS2GraphicsMan::DrawClippedStrip(int count, const int* indices, int clip)
{
    if (!clip) {
        DrawTransformedStrip(count, indices);
        return;
    }
    int all = -1;
    int any = 0;
    for (int i = 0; i < count; i++) {
        int code = Vertices[indices[i]].Code;
        any |= code;
        all &= code;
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
        triangle[2] = indices[j + 2 - odd];
        int first = Vertices[triangle[0]].Code;
        int second = Vertices[triangle[1]].Code;
        int third = Vertices[triangle[2]].Code;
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
// Which sides of the clip bounds (their least, then their most) a projected point is outside of (SSX Tricky's
// projOutCode).
static inline int projOutCode(const t4Vector& point, const cPS2GraphicsMan* draw)
{
    int code = 0;
    if (point.Vector.X < draw->ScreenBounds[0]) {
        code = 2;
    }
    if (draw->ScreenBounds[4] < point.Vector.X) {
        code |= 1;
    }
    if (point.Vector.Y < draw->ScreenBounds[1]) {
        code |= 8;
    }
    if (draw->ScreenBounds[5] < point.Vector.Y) {
        code |= 4;
    }
    if (point.Vector.W < 0.0f) {
        code ^= 0x2F;
    } else {
        if (point.Vector.Z > draw->ScreenBounds[2]) {
            code |= 0x20;
        }
        if (point.Vector.Z < draw->ScreenBounds[6]) {
            code |= 0x10;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                   const t2Vector& uv1, const tARGB& colour)
{
    computeNetMatrix();
    t4Vector centre = ScreenNetMatrix.matrix() * position;
    float inverseW = 1.0f / centre.Vector.W;
    centre.Vector.X *= inverseW;
    centre.Vector.Y *= inverseW;
    centre.Vector.W = inverseW;
    t4Vector half(ScreenMatrix.M[0][0] * size.Vector.X * inverseW, ScreenMatrix.M[1][1] * size.Vector.Y * inverseW, 0.0f, 0.0f);
    t4Vector low = centre - half;
    t4Vector high = centre + half;
    if (projOutCode(low, this) & projOutCode(high, this)) {
        return;
    }
    unsigned long* start = VifPtr;
    *VifPtr++ = 0x10000005;
    *VifPtr++ = 0;
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, 0x50000004);
    *VifPtr++ = 0x6400000000008001;
    *VifPtr++ = 0x525120;
    *VifPtr++ = 0x56;
    *VifPtr++ = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
    *VifPtr++ = SCE_GS_SET_RGBAQ(static_cast<int>(colour.R * 128.0f), static_cast<int>(colour.G * 128.0f),
                                 static_cast<int>(colour.B * 128.0f), static_cast<int>(colour.A * 128.0f),
                                 floatBits(1.0f));
    *VifPtr++ = SCE_GS_SET_XYZ(static_cast<int>(low.Vector.X), static_cast<int>(low.Vector.Y),
                               static_cast<int>(low.Vector.Z * low.Vector.W));
    *VifPtr++ = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
    *VifPtr++ = SCE_GS_SET_XYZ(static_cast<int>(high.Vector.X), static_cast<int>(high.Vector.Y),
                               static_cast<int>(high.Vector.Z * high.Vector.W));
    unsigned long* end = VifPtr;
    VifPtr += 2;
    mDrawStateMan->AddDMA(start, end, 0);
    ASSERT((VifPtr - VifBuff) <= 0x331F0);
}
#endif

#ifdef SKIP_ASM
// A word of a packet, and a float's bits (descriptive names).
union tGifWord {
    unsigned long Long;
    float Floats[2];
};
union tFloatBits {
    float Float;
    int Int;
};
#endif

INCLUDE_ASM("render/ps2graphicsman", FillRect__15cPS2GraphicsManPCiPCf);
#ifdef SKIP_ASM
// 94.4%: retail keeps the second packet's address in a register; ours loads it again at each use
// Fills a rectangle (x, y, width, height) of the frame buffer being drawn with a colour, through packets built in
// the scratchpad and sent at once. The packets' words are written through two types: as members of a union they keep
// loads of the draw state behind them, as plain words they don't, and retail shows both.
void cPS2GraphicsMan::FillRect(const int* rect, const float* colour)
{
    FlushCache(0);
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }
    tGifWord* start = reinterpret_cast<tGifWord*>(0x70000000);
    tGifWord* p = start;
    tFloatBits one;
    (p++)->Long = 0x1000000000008003UL;
    (p++)->Long = 0xE;
    (p++)->Long = static_cast<unsigned int>(DisplayBufferPage)
                | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16)
                | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    (p++)->Long = 0x4C; // FRAME_1
    (p++)->Long = 0x30000;
    (p++)->Long = 0x47; // TEST_1
    (p++)->Long = (0x80UL << 32) | 0x44;
    (p++)->Long = 0x42; // ALPHA_1
    sendGifDma(start, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);

    unsigned long* tag = SPR_REG(0x70000000);
    unsigned long* q = tag;
    one.Float = 1.0f;
    *q++ = 0x4400000000008001UL;
    *q++ = 0x5510; // RGBAQ, XYZ2, XYZ2
    *q++ = 0x46;   // a blended sprite
    *q++ = static_cast<unsigned long>(static_cast<int>(colour[0] * 128.0f))
                | (static_cast<unsigned long>(static_cast<int>(colour[1] * 128.0f)) << 8)
                | (static_cast<unsigned long>(static_cast<int>(colour[2] * 128.0f)) << 16) | 0x80000000UL
                | (static_cast<unsigned long>(one.Int) << 32);
    *q++ = static_cast<unsigned long>(static_cast<int>(
                    rect[0] * 16.0f + 32768.0f - static_cast<unsigned int>(FrameWidth) * 8.0f))
                | (static_cast<unsigned long>(static_cast<int>(
                       rect[1] * 16.0f + 32768.0f - static_cast<unsigned int>(FrameHeight) * 8.0f))
                   << 16)
                | (1UL << 32);
    *q++ = static_cast<unsigned long>(static_cast<int>(
                    (rect[0] + rect[2]) * 16.0f + 32768.0f - static_cast<unsigned int>(FrameWidth) * 8.0f))
                | (static_cast<unsigned long>(static_cast<int>(
                       (rect[1] + rect[3]) * 16.0f + 32768.0f - static_cast<unsigned int>(FrameHeight) * 8.0f))
                   << 16)
                | (1UL << 32);
    sendGifDma(tag, (reinterpret_cast<unsigned int>(q) - reinterpret_cast<unsigned int>(tag)) >> 4, 6);

    start = reinterpret_cast<tGifWord*>(0x70000000);
    p = start;
    (p++)->Long = 0x1000000000008001UL;
    (p++)->Long = 0xE;
    (p++)->Long = static_cast<unsigned int>(FrameBufferPage)
                | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16)
                | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    (p++)->Long = 0x4C; // FRAME_1
    sendGifDma(start, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);
}

#endif

INCLUDE_ASM("render/ps2graphicsman", SetVu1Program__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// Sets how what follows is drawn; 8 and 9 take a second value (descriptive account).
void cPS2GraphicsMan::SetVu1Program(int value, int value2)
{
    switch (value) {
    case 3:
        if (State.Shader != SHADER_PATCH_4X4) {
            State.Shader = SHADER_PATCH_4X4;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 2:
        if (State.Shader != SHADER_PATCH_6X6) {
            State.Shader = SHADER_PATCH_6X6;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 1:
        if (State.Shader != SHADER_PATCH_8X8) {
            State.Shader = SHADER_PATCH_8X8;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 4:
        if (State.Shader != SHADER_PATCH_MIXED) {
            State.Shader = SHADER_PATCH_MIXED;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 5:
        if (State.Shader != SHADER_MODEL) {
            State.Shader = SHADER_MODEL;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 6:
        if (State.Shader != SHADER_PARTICLES) {
            State.Shader = SHADER_PARTICLES;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 7:
        if (State.Shader != SHADER_SNOW) {
            State.Shader = SHADER_SNOW;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 8:
        if (State.Shader != SHADER_CHARACTER) {
            State.Shader = SHADER_CHARACTER;
            State.Program = static_cast<eVu1Program>(value2);
            mDrawStateMan->setState(State);
        } else if (State.Program != value2) {
            State.Program = static_cast<eVu1Program>(value2);
            mDrawStateMan->setState(State);
        }
        break;
    case 9:
        if (State.Shader != SHADER_CHARACTER_SHADOW) {
            State.Shader = SHADER_CHARACTER_SHADOW;
            State.Program = static_cast<eVu1Program>(value2);
            mDrawStateMan->setState(State);
        } else if (State.Program != value2) {
            State.Program = static_cast<eVu1Program>(value2);
            mDrawStateMan->setState(State);
        }
        break;
    case 0:
        if (State.Shader != SHADER_NONE) {
            State.Shader = SHADER_NONE;
            State.Program = VU1PROGRAM_DEFAULT;
            mDrawStateMan->setState(State);
        }
        break;
    case 10:
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitFlareQueues__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitFlareQueues()
{
    char* buffer = new (D_002B73B0, 0) char[0x4800];
    FlareReadBuffer = buffer;
    char* p = buffer;
    for (int i = 0; i < 2; i++) {
        NumFlares[0][i] = 0;
        NumFlares[1][i] = 0;
        int j;
        for (j = 0; j < 10; j++) {
            FlareLights[0][i][j].Data = reinterpret_cast<unsigned char*>(p);
            p += 0x180;
        }
        for (j = 0; j < 10; j++) {
            FlareLights[1][i][j].Data = reinterpret_cast<unsigned char*>(p);
            p += 0x180;
        }
        FlareSuns[0][i].Data = reinterpret_cast<unsigned char*>(p);
        p += 0x300;
        FlareSuns[1][i].Data = reinterpret_cast<unsigned char*>(p);
        p += 0x300;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", HasQueuedFlares__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::HasQueuedFlares()
{
    bool result = false;
    if (D_002852F8.Game) {
        for (int i = 0; i < 2; i++) {
            if (NumFlares[CurrentVifBuf][i] > 0 || FlareSuns[CurrentVifBuf][i].Visible) {
                result = true;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetFlareView__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFlareView(int view)
{
    ASSERT(view < 2);
    FlareView = view;
    FlareViewRects[CurrentVifBuf][FlareView].X = Scissor.X;
    FlareViewRects[CurrentVifBuf][FlareView].Y = Scissor.Y;
    FlareViewRects[CurrentVifBuf][FlareView].W = Scissor.W;
    FlareViewRects[CurrentVifBuf][FlareView].H = Scissor.H;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", freeFlareReadBuffer__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::freeFlareReadBuffer() { delete[] FlareReadBuffer; }
#endif

INCLUDE_ASM("render/ps2graphicsman", ClearFlareQueues__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::ClearFlareQueues()
{
    for (int i = 0; i < 2; i++) {
        NumFlares[CurrentVifBuf][i] = 0;
        FlareSuns[CurrentVifBuf][i].Visible = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", clearFlareCounts);
#ifdef SKIP_ASM
// A free function: main/game calls it by its plain name.
extern "C" void clearFlareCounts(cPS2GraphicsMan* graphics)
{
    for (int i = 0; i < 2; i++) {
        graphics->NumFlares[0][i] = 0;
        graphics->NumFlares[1][i] = 0;
        graphics->FlareSuns[0][i].Visible = 0;
        graphics->FlareSuns[1][i].Visible = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", QueueFlare__15cPS2GraphicsManP12tLightRecordf);
#ifdef SKIP_ASM
// 83.8%: checked against the assembly; the behaviour is the same; registers and the entry addressing differ.
// Queues an entry at a depth for the current view: when its ten are full, over the deepest.
void cPS2GraphicsMan::QueueFlare(tLightRecord* light, float depth)
{
    ASSERT(D_002852F8.Game->CourseConf);
    ASSERT(depth > 0.0f && depth < D_002852F8.Game->CourseConf->HaloDistance);
    int view = FlareView;
    ASSERT(static_cast<unsigned int>(view) < 2);
    int& count = NumFlares[CurrentVifBuf][view];
    tFlareLight* entries = FlareLights[CurrentVifBuf][view];
    tFlareLight* entry;
    if (count >= 10) {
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
    } else {
        entry = &entries[count++];
    }
    entry->Depth = depth;
    entry->Light = light;
}
#endif

#ifdef SKIP_ASM
// The pixels of the rectangle of a 16 wide block whose z is not beyond the limit.
static inline int countSeen(const unsigned char* data, int x0, int y0, int width, int height, unsigned int limit)
{
    int seen = 0;
    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
            const unsigned char* p = data + (x0 + i + (y0 + j) * 16) * 3;
            unsigned int z = p[0] | p[1] << 8 | p[2] << 16;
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

extern "C" void BuildSunFlarePacket(cPS2GraphicsMan* graphics, unsigned long** packet, int view);
extern "C" void SetUpSunFlare(cPS2GraphicsMan* graphics);
float fCos(float angle); // cosine
float fSin(float angle); // sine
#endif

INCLUDE_ASM("render/ps2graphicsman", SetUpFlares__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The vector turned by the matrix's rows, into out by way of a local (descriptive name).
static inline void transformTo(t4Vector& out, const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.Vector.X = v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                      v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W;
    result.Vector.Y = v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                      v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W;
    result.Vector.Z = v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                      v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W;
    result.Vector.W = v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                      v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W;
    out = result;
}

static inline int lightType(const tFlareLight* light) { return light->Light->m_eLightType; } // descriptive name

// (descriptive name)
static inline t3Vector scaled(const t3vect& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}

// x kept between the two limits (descriptive name).
static inline int clampTo(int x, int lowest, int highest)
{
    return x < lowest ? lowest : (highest < x ? highest : x);
}

// Sets up the view's flares for this frame: the sun's record, and for each queued light its place and depth on the
// screen, the block of the z buffer to read, three squares (the middle and two that grow toward the screen's centre),
// its colour and its fade.
void cPS2GraphicsMan::SetUpFlares()
{
    cGame* game = D_002852F8.Game;
    ASSERT(game);
    const cCourseConf* settings = game->CourseConf;
    if (settings->SunEnabled) {
        SetUpSunFlare(this);
    }
    if (NumFlares[CurrentVifBuf][FlareView] == 0) {
        return;
    }

    t4Matrix view = *reinterpret_cast<const t4Matrix*>(D_00295E90.CurrentView);
    t3Vector facing;
    {
        t4Vector turned;
        t4Vector unit(0.0f, 0.0f, 1.0f, 0.0f);
        transformTo(turned, view, unit);
        facing = asVector3(turned);
    }

    for (int i = 0; i < NumFlares[CurrentVifBuf][FlareView]; i++) {
        tFlareLight* light = &FlareLights[CurrentVifBuf][FlareView][i];
        int x, y, z;
        {
            t4Vector place;
            t4Vector onScreen;
            place = t4Vector(light->Light->m_fvWorldPos, 1.0f);
            onScreen = ProjectToScreen(place);
            x = EA::Math::floatToInt(onScreen.Vector.X -
                                         (2048.0f - static_cast<float>(static_cast<unsigned int>(FrameWidth) >> 1)));
            y = EA::Math::floatToInt(onScreen.Vector.Y -
                                         (2048.0f - static_cast<float>(static_cast<unsigned int>(FrameHeight) >> 1)));

            // The depth it is tested at: a little toward the camera, more the higher it is.
            if (light->Light->FlareDepthOffset > 0) {
                place = t4Vector(light->Light->m_fvWorldPos -
                                     facing * (light->Light->FlareDepthOffset * 100.0f + 50.0f),
                                 1.0f);
                onScreen = ProjectToScreen(place);
            } else {
                place = t4Vector(light->Light->m_fvWorldPos - facing * 50.0f, 1.0f);
                onScreen = ProjectToScreen(place);
            }
            z = clampTo(EA::Math::floatToInt(onScreen.Vector.Z), 0, 0xFFFFFF);
        }

        int left = FlareViewRects[CurrentVifBuf][FlareView].X;
        int top = FlareViewRects[CurrentVifBuf][FlareView].Y;
        int width = FlareViewRects[CurrentVifBuf][FlareView].W;
        int height = FlareViewRects[CurrentVifBuf][FlareView].H;
        x = clampTo(x, left, left + width - 1);
        y = clampTo(y, top, top + height - 1);
        // The 16 by 8 block round it, kept inside the view, and where in the block it is.
        int blockX = x - 8;
        int readX = 8;
        int readY = 4;
        int blockY = y - 4;
        if (blockX < left) {
            int over = left - blockX;
            readX -= over;
            blockX += over;
        } else if (x + 8 > EA::Math::floatToInt(left + width)) {
            int last = left + width - 16;
            int over = blockX - last;
            readX += over;
            blockX -= over;
        }
        if (blockY < top) {
            int over = top - blockY;
            readY -= over;
            blockY += over;
        } else if (blockY + 8 > EA::Math::floatToInt(top + height)) {
            int last = top + height - 8;
            int over = blockY - last;
            readY += over;
            blockY -= over;
        }
        ASSERT(blockX >= 0 && blockX + 16 <= EA::Math::floatToInt(left + width));
        ASSERT(blockY >= 0 && blockY + 8 <= EA::Math::floatToInt(top + height));
        ASSERT(readX >= 0 && readX < 16);
        ASSERT(readY >= 0 && readY < 8);
        light->Limit = z;
        light->BlockX = blockX;
        light->BlockY = blockY;
        light->ReadX = readX;
        light->ReadY = readY;
        light->X = x;
        light->Y = y;

        float scale = 0.0f;
        switch (light->Light->FlareSize) {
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

        t4Vector unitX(1.0f, 0.0f, 0.0f, 0.0f);
        t4Vector unitY(0.0f, 1.0f, 0.0f, 0.0f);
        t3Vector right;
        t3Vector up;
        t3Vector across;
        t3Vector along;
        t3Vector position;
        position = light->Light->m_fvWorldPos;
        right = transform(view, unitX);
        up = transform(view, unitY);

        // The first square, of the light's own size.
        across = right * scale;
        along = up * scale;
        t4Vector centre = ProjectToScreen(t4Vector(position, 1.0f));
        t4Vector beside = ProjectToScreen(t4Vector(position + across, 1.0f));
        t4Vector above = ProjectToScreen(t4Vector(position + along, 1.0f));
        light->Centre[0] = centre * 16.0f;
        light->Sizes[0] = (beside - centre) * 16.0f;
        light->Skews[0] = (above - centre) * 16.0f;

        // The second: larger the nearer the light is to the middle of the screen.
        float fromX = x * 2.0f / static_cast<unsigned int>(FrameWidth) - 1.0f;
        float fromY = y * 2.0f / static_cast<unsigned int>(FrameHeight) - 1.0f;
        float glow = (1.41421998f - EA::Math::fSqrt(fromX * fromX + fromY * fromY)) * 0.707103550f;
        glow = glow * glow;
        glow = glow * glow;
        across = right * (scale * (settings->HaloSize + glow * 1.00958133f));
        along = up * (scale * (settings->HaloSize + glow * 1.00958133f));
        {
            t4Vector centre2 = ProjectToScreen(t4Vector(position, 1.0f));
            t4Vector beside2 = ProjectToScreen(t4Vector(position + across, 1.0f));
            t4Vector above2 = ProjectToScreen(t4Vector(position + along, 1.0f));
            light->Centre[1] = centre2 * 16.0f;
            light->Sizes[1] = (beside2 - centre2) * 16.0f;
            light->Skews[1] = (above2 - centre2) * 16.0f;

            // The third: turned by where the light is across the screen.
            float angle = -(fromX * 3.1415927f * 0.5f);
            unitX = t4Vector(fCos(angle), fSin(angle), 0.0f, 0.0f);
            angle += 1.5707964f;
            unitY = t4Vector(fCos(angle), fSin(angle), 0.0f, 0.0f);
            across = transform(view, unitX) * (scale * (settings->TurnedHaloSize + glow * 1.25225449f));
            along = transform(view, unitY) * (scale * (settings->TurnedHaloSize + glow * 1.25225449f));
            centre2 = ProjectToScreen(t4Vector(position, 1.0f));
            beside2 = ProjectToScreen(t4Vector(position + across, 1.0f));
            above2 = ProjectToScreen(t4Vector(position + along, 1.0f));
            light->Centre[2] = centre2 * 16.0f;
            light->Sizes[2] = (beside2 - centre2) * 16.0f;
            light->Skews[2] = (above2 - centre2) * 16.0f;
        }

        // Its colour: the light's colour, to unit length.
        const t3vect* colour = &light->Light->Colour;
        float length = EA::Math::fSqrt(*colour * *colour);
        light->Colour = scaled(length != 0.0f ? *colour / length : *colour, 128.0f);

        // It fades out over the far half of the range.
        float half = settings->HaloDistance * 0.5f;
        float fade = half < light->Depth ? (half - (light->Depth - half)) / half : 1.0f;
        if (lightType(light) == 1 || lightType(light) == 2) {
            light->Intensity = fade;
        }
    }
}

#endif



INCLUDE_ASM("render/ps2graphicsman", SetUpSunFlare);
#ifdef SKIP_ASM
extern const float D_002B73C8[]; // the angles round the sun at which a ray is drawn, ascending
extern const float D_002B7460[]; // how bright each is

// 37.9%: registers, frame layout and instruction order
// differ.
// Fills the current view's sun record: nothing unless the sun is in view, else its place and depth, the block of the
// z buffer to read, the glare's square and the ends of the rays on the view's edges.
extern "C" void SetUpSunFlare(cPS2GraphicsMan* graphics)
{
    const cCourseConf* settings = D_002852F8.Game->CourseConf;
    float view[4][4];
    memcpy(view, D_00295E90.CurrentView, sizeof(view));
    tFlareSun* sun = &graphics->FlareSuns[graphics->CurrentVifBuf][graphics->FlareView];

    float heading = settings->SunHeading * 0.0174532925f;
    float rise = settings->SunPitch * 0.0174532925f;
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
    float farthest = settings->SunDistance;
    float reach = graphics->CurrentFarZ;
    float size = settings->SunSize;
    float distance = farthest;
    if (reach < farthest) {
        distance = reach - 1.0f;
        size *= distance / farthest;
    }
    t4Vector position(direction[0] * distance + eye[0], direction[1] * distance + eye[1],
                      direction[2] * distance + eye[2], 1.0f);

    // The screen's matrices and bounds are read from the one graphics object by name, not through the argument.
    float(*product)[4] = D_002913B0.ScreenNetMatrix.M;
    if (!D_002913B0.NetMatrixValid) {
        D_002913B0.NetMatrixValid = 1;
        const float(*screen)[4] = D_002913B0.ScreenMatrix.M;
        const float(*world)[4] = D_002913B0.ScreenView.M;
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
    const float* limits = D_002913B0.ScreenBounds;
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
                             (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameWidth) >> 1)));
    int y = static_cast<int>(onScreen.y() -
                             (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameHeight) >> 1)));
    int z = static_cast<int>(onScreen.z());
    if (z < 0) {
        z = 0;
    } else if (z > 0xFFFFFF) {
        z = 0xFFFFFF;
    }
    const tViewRect* rect = &graphics->FlareViewRects[graphics->CurrentVifBuf][graphics->FlareView];
    int left = rect->X;
    int top = rect->Y;
    int width = rect->W;
    int height = rect->H;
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
    sun->GlareCentre = centre * 16.0f;
    sun->GlareSize = (besideOnScreen - centre) * 16.0f;
    sun->GlareSkew = (aboveOnScreen - centre) * 16.0f;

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

INCLUDE_ASM("render/ps2graphicsman", ReadFlareDepth__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Reads back a 16 by 8 block of the z buffer under each entry of the two views' queues (for the lens flares): a
// local to host transfer through the GS's FINISH signal and VIF1's reverse FIFO.
void cPS2GraphicsMan::ReadFlareDepth()
{
    for (int view = 0; view < 2; view++) {
        const tFlareLight* entries;
        int count = NumFlares[ActiveVifBuf][view];
        if (!count) {
            continue;
        }
        entries = FlareLights[ActiveVifBuf][view];
        const tDisplayMode* mode = &DisplayModes[CurrentDisplayMode];
        for (int i = 0; i < count; i++) {
            gFinishGifPacket[0] = 0x1000000000008001UL;
            gFinishGifPacket[3] = 0x61; // FINISH
            gFinishGifPacket[4] = 0x1000000000008004UL;
            gFinishGifPacket[1] = 0xE;
            gFinishGifPacket[5] = 0xE;
            gFinishGifPacket[2] = 0;
gFinishGifPacket[6] = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage << 5)) | (static_cast<long>(mode->FrameWidth >> 6) << 16) | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 24) | (static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 56);
            gFinishGifPacket[7] = 0x50; // BITBLTBUF
            gFinishGifPacket[8] = (&entries[i])->BlockX | (static_cast<long>((&entries[i])->BlockY) << 16);
            gFinishGifPacket[9] = 0x51;               // TRXPOS
            gFinishGifPacket[10] = 0x800000010UL;     // 16 by 8
            gFinishGifPacket[11] = 0x52;              // TRXREG
            gFinishGifPacket[13] = 0x53;              // TRXDIR
            gFinishGifPacket[12] = 1;                 // local to host
            FlushCache(0);
            while (*D1_CHCR & 0x100) {
            }
            while (*D2_CHCR & 0x100) {
            }
            while (*VIF1_STAT & 0x1F000003) {
            }
            while ((*GS_CSR & 0xC000) != 0x4000) {
            }
            *GS_CSR = 2;
            func_00243BB8(0, 0);
            sendGifDma(gFinishGifPacket, 2, 6);
            while (!(*GS_CSR & 2)) {
            }
            *GS_CSR = 2;
            sendGifDma(&gFinishGifPacket[4], 5, 6);
            *VIF1_STAT = 0x800000;          // VIF1 FIFO reversed
            *GS_BUSDIR = 1;
            *D1_MADR = reinterpret_cast<int>((&entries[i])->Data);
            *D1_QWC = 0x18;             
            *D1_CHCR = 0x100;
            while (*D1_CHCR & 0x100) {
            }
            *VIF1_STAT = 0;
            *GS_BUSDIR = 0;
            func_00243BB8(0, 0);
        }
    }
}
#endif


INCLUDE_ASM("render/ps2graphicsman", BuildFlarePacket);
#ifdef SKIP_ASM
// Builds the packet that draws the flares of each view from what ReadFlareDepth and BuildSunFlarePacket read of the z buffer:
// for each light of the view's queue three squares, the more faded the more of it is hidden.
extern "C" void BuildFlarePacket(cPS2GraphicsMan* graphics)
{
    unsigned long* packet = graphics->LensVifBuff;
    const cCourseConf* settings;
    if (!D_002852F8.Game || !(settings = D_002852F8.Game->CourseConf)) {
        *packet++ = 0x70000000;
        *packet++ = 0;
        return;
    }
    int any = 0;
    for (int i = 0; i < 2; i++) {
        if (graphics->NumFlares[graphics->ActiveVifBuf][i] ||
            (settings->SunEnabled && graphics->FlareSuns[graphics->ActiveVifBuf][i].Visible)) {
                    any = 1;
            break;
        }
    }
    if (!any) {
        *packet++ = 0x70000000;
        *packet++ = 0;
        return;
    }

    *packet++ = 0x10000005;
    *packet++ = 0;
    *packet++ = 0;
    *packet++ = 0x5000000400000000UL;
    *packet++ = 0x1000000000008003UL;
    *packet++ = 0xE;
    *packet++ = 0x30000;
    *packet++ = 0x47;
    *packet++ = static_cast<unsigned long>(static_cast<unsigned int>(graphics->ZBufferPage)) |
                static_cast<unsigned long>(static_cast<unsigned int>(graphics->mZPSM - 0x30)) << 24 |
                0x100000000UL;
    *packet++ = 0x4E;
    *packet++ = 0x48;
    *packet++ = 0x42;
    for (int view = 0; view < 2; view++) {
        ASSERT(settings);
        *packet++ = 0x10000003;
        *packet++ = 0;
        *packet++ = 0x1000000000000000UL;
        *packet++ = 0x5000000200000000UL;
        *packet++ = 0x1000000000008001UL;
        *packet++ = 0xE;
        *packet++ = static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].X) |
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].X + (graphics->FlareViewRects[graphics->CurrentVifBuf][view].W - 1)) << 16 |
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].Y) << 32 |
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].Y + (graphics->FlareViewRects[graphics->CurrentVifBuf][view].H - 1)) << 48;
        *packet++ = 0x40;
        BuildSunFlarePacket(graphics, &packet, view);

        int count = graphics->NumFlares[graphics->ActiveVifBuf][view];
        if (count == 0) {
            continue;
        }
        tFlareLight* flares = graphics->FlareLights[graphics->ActiveVifBuf][view];
        for (int i = 0; i < count; i++) {
            int x1 = flares[i].ReadX;
            int y1 = flares[i].ReadY;
            int x0 = x1 - 4;
            int y0 = y1 - 4;
            x1 += 4;
            y1 += 4;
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
            int seen = countSeen(flares[i].Data, x0, y0, width, height, flares[i].Limit);
            if (!seen) {
                continue;
            }
            float shown;
            if (width == 8 && height == 8) {
                shown = seen * (1.0f / 64.0f) * flares[i].Intensity;
            } else {
                float part = (seen - 32.0f) * (1.0f / 32.0f);
                shown = (part > 0.0f ? part : 0.0f) * flares[i].Intensity;
            }
            float brightness = graphics->BrightnessScale;
            int alpha;
            alpha = EA::Math::floatToInt(shown * 128.0f * settings->HaloAlphas[0] * brightness);
            t4Vector* centre = flares[i].Centre;
            t4Vector* size = flares[i].Sizes;
            t4Vector* skew = flares[i].Skews;
            *packet++ = 0x10000013;
            *packet++ = 0;
            *packet++ = 0;
            *packet++ = 0x5000001200000000UL;
            *packet++ = 0xA400000000008001UL;
            *packet++ = 0x5353535310UL;
            *packet++ = 0x154;
            *packet++ = SCE_GS_SET_RGBAQ(
                EA::Math::floatToInt(flares[i].Colour.Vector.X), EA::Math::floatToInt(flares[i].Colour.Vector.Y),
                EA::Math::floatToInt(flares[i].Colour.Vector.Z), alpha, floatBits(1.0f));
            *packet++ = 0;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[0].Vector.X - size[0].Vector.X + skew[0].Vector.X),
                EA::Math::floatToInt(centre[0].Vector.Y - size[0].Vector.Y + skew[0].Vector.Y), 1);
            *packet++ = 0x7F0;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[0].Vector.X + size[0].Vector.X + skew[0].Vector.X),
                EA::Math::floatToInt(centre[0].Vector.Y + size[0].Vector.Y + skew[0].Vector.Y), 1);
            *packet++ = 0x7F00000;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[0].Vector.X - size[0].Vector.X - skew[0].Vector.X),
                EA::Math::floatToInt(centre[0].Vector.Y - size[0].Vector.Y - skew[0].Vector.Y), 1);
            *packet++ = 0x7F007F0;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[0].Vector.X + size[0].Vector.X - skew[0].Vector.X),
                EA::Math::floatToInt(centre[0].Vector.Y + size[0].Vector.Y - skew[0].Vector.Y), 1);
            alpha = EA::Math::floatToInt(shown * 128.0f * settings->HaloAlphas[1] * brightness);
            *packet++ = 0xA400000000008001UL;
            *packet++ = 0x5353535310UL;
            *packet++ = 0x154;
            *packet++ = SCE_GS_SET_RGBAQ(
                static_cast<int>(flares[i].Colour.Vector.X), static_cast<int>(flares[i].Colour.Vector.Y),
                static_cast<int>(flares[i].Colour.Vector.Z), alpha, floatBits(1.0f));
            *packet++ = 0x800;
            *packet++ = SCE_GS_SET_XYZ(
                static_cast<int>(centre[1].Vector.X - size[1].Vector.X + skew[1].Vector.X),
                static_cast<int>(centre[1].Vector.Y - size[1].Vector.Y + skew[1].Vector.Y), 1);
            *packet++ = 0xFF0;
            *packet++ = SCE_GS_SET_XYZ(
                static_cast<int>(centre[1].Vector.X + size[1].Vector.X + skew[1].Vector.X),
                static_cast<int>(centre[1].Vector.Y + size[1].Vector.Y + skew[1].Vector.Y), 1);
            *packet++ = 0x7F00800;
            *packet++ = SCE_GS_SET_XYZ(
                static_cast<int>(centre[1].Vector.X - size[1].Vector.X - skew[1].Vector.X),
                static_cast<int>(centre[1].Vector.Y - size[1].Vector.Y - skew[1].Vector.Y), 1);
            *packet++ = 0x7F00FF0;
            *packet++ = SCE_GS_SET_XYZ(
                static_cast<int>(centre[1].Vector.X + size[1].Vector.X - skew[1].Vector.X),
                static_cast<int>(centre[1].Vector.Y + size[1].Vector.Y - skew[1].Vector.Y), 1);
            alpha = static_cast<int>(settings->HaloAlphas[2] * 128.0f * brightness);
            // The third square shrinks with what is hidden instead of fading.
            size[2].Vector.X *= shown;
            size[2].Vector.Y *= shown;
            skew[2].Vector.X *= shown;
            skew[2].Vector.Y *= shown;
            *packet++ = 0xA400000000008001UL;
            *packet++ = 0x5353535310UL;
            *packet++ = 0x154;
            *packet++ = SCE_GS_SET_RGBAQ(
                EA::Math::floatToInt(flares[i].Colour.Vector.X), EA::Math::floatToInt(flares[i].Colour.Vector.Y),
                EA::Math::floatToInt(flares[i].Colour.Vector.Z), alpha, floatBits(1.0f));
            *packet++ = 0x8000000;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[2].Vector.X - size[2].Vector.X + skew[2].Vector.X),
                EA::Math::floatToInt(centre[2].Vector.Y - size[2].Vector.Y + skew[2].Vector.Y), 1);
            *packet++ = 0x80007F0;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[2].Vector.X + size[2].Vector.X + skew[2].Vector.X),
                EA::Math::floatToInt(centre[2].Vector.Y + size[2].Vector.Y + skew[2].Vector.Y), 1);
            *packet++ = 0xFF00000;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[2].Vector.X - size[2].Vector.X - skew[2].Vector.X),
                EA::Math::floatToInt(centre[2].Vector.Y - size[2].Vector.Y - skew[2].Vector.Y), 1);
            *packet++ = 0xFF007F0;
            *packet++ = SCE_GS_SET_XYZ(
                EA::Math::floatToInt(centre[2].Vector.X + size[2].Vector.X - skew[2].Vector.X),
                EA::Math::floatToInt(centre[2].Vector.Y + size[2].Vector.Y - skew[2].Vector.Y), 1);
        }
    }
    *packet++ = 0x70000000;
    *packet++ = 0;
}

#endif


INCLUDE_ASM("render/ps2graphicsman", BuildSunFlarePacket);
#ifdef SKIP_ASM
// The sun's flare of one view: reads a 16 by 16 block of the z buffer under it, and adds to the packet the streaks and
// the glare, as bright as the part of the block that is not hidden.
extern "C" void BuildSunFlarePacket(cPS2GraphicsMan* graphics, unsigned long** packet, int view)
{
    cGame* game = D_002852F8.Game;
    const tDisplayMode* mode = &graphics->DisplayModes[graphics->CurrentDisplayMode];
    ASSERT(game);
    tFlareSun* sun = &graphics->FlareSuns[graphics->ActiveVifBuf][view];
    const cCourseConf* settings = game->CourseConf;
    if (!sun->Visible) {
        return;
    }
    gFinishGifPacket[0] = 0x1000000000008001UL;
    gFinishGifPacket[1] = 0xE;
    gFinishGifPacket[2] = 0;
    gFinishGifPacket[3] = 0x61; // FINISH
    gFinishGifPacket[4] = 0x1000000000008004UL;
    gFinishGifPacket[5] = 0xE;
    gFinishGifPacket[6] = static_cast<unsigned long>(static_cast<unsigned int>(graphics->ZBufferPage << 5)) |
        static_cast<unsigned long>(mode->FrameWidth >> 6) << 16 |
        static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 24 |
        static_cast<unsigned long>(static_cast<unsigned int>(mode->ZPSM)) << 56;
    gFinishGifPacket[7] = 0x50;               // BITBLTBUF
    gFinishGifPacket[8] = sun->BlockX | (static_cast<long>(sun->BlockY) << 16);
    gFinishGifPacket[9] = 0x51;               // TRXPOS
    gFinishGifPacket[10] = 0x1000000010UL;    // 16 by 16
    gFinishGifPacket[11] = 0x52;              // TRXREG
    gFinishGifPacket[12] = 1;                 // local to host
    gFinishGifPacket[13] = 0x53;              // TRXDIR
    FlushCache(0);
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }
    *GS_CSR = 2;
    func_00243BB8(0, 0);
    sendGifDma(gFinishGifPacket, 2, 6);
    while (!(*GS_CSR & 2)) {
    }
    *GS_CSR = 2;
    sendGifDma(&gFinishGifPacket[4], 5, 6);
    *VIF1_STAT = 0x800000;          // VIF1 FIFO reversed
    *GS_BUSDIR = 1;
    *D1_MADR = reinterpret_cast<int>(sun->Data);
    *D1_QWC = 0x30;             
    *D1_CHCR = 0x100;
    while (*D1_CHCR & 0x100) {
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    func_00243BB8(0, 0);

    int x1 = sun->ReadX + 8;
    int y1 = sun->ReadY + 8;
    int x0 = sun->ReadX - 8;
    int y0 = sun->ReadY - 8;
    if (x1 > 15) {
        x1 = 15;
    }
    if (y1 > 15) {
        y1 = 15;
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
        shown = ((seen - 128.0f) * (1.0f / 128.0f) > 0.0f ? (seen - 128.0f) * (1.0f / 128.0f) : 0.0f);
    }

    int left = EA::Math::floatToInt(2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameWidth) >> 1));
    int top = EA::Math::floatToInt(2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameHeight) >> 1));
    float scale = settings->RayAlpha * 128.0f * shown * graphics->BrightnessScale;
    int rayRed = settings->RayRed;
    int rayGreen = settings->RayGreen;
    int rayBlue = settings->RayBlue;
    t2Vector* points = sun->Points;
    int x = left + sun->X;
    int y = top + sun->Y;
    for (int i = 0; i < sun->NumPoints - 1; i++) {
        *(*packet)++ = 0x10000006;
        *(*packet)++ = 0;
        *(*packet)++ = 0;
        *(*packet)++ = 0x5000000500000000UL;
        *(*packet)++ = 0x7400000000008001UL;
        *(*packet)++ = 0x5151510;
        *(*packet)++ = 0x14D;
        float inner = sun->Rays[i].Length;
        float outer = sun->Rays[i + 1].Length;
        float alpha = sun->Rays[i].Intensity * scale;
        *(*packet)++ = SCE_GS_SET_RGBAQ(
            rayRed, rayGreen, rayBlue,
            EA::Math::floatToInt(alpha), floatBits(1.0f));
        *(*packet)++ = SCE_GS_SET_XYZ(x << 4, y << 4, 1);
        *(*packet)++ = SCE_GS_SET_RGBAQ(
            rayRed, rayGreen, rayBlue,
            EA::Math::floatToInt((alpha) * inner), floatBits(1.0f));
        *(*packet)++ = SCE_GS_SET_XYZ(
            (left + EA::Math::floatToInt(points[i][0])) << 4,
            (top + EA::Math::floatToInt(points[i][1])) << 4, 1);
        *(*packet)++ = SCE_GS_SET_RGBAQ(
            rayRed, rayGreen, rayBlue,
            EA::Math::floatToInt((alpha) * outer), floatBits(1.0f));
        *(*packet)++ = SCE_GS_SET_XYZ(
            (left + EA::Math::floatToInt(points[i + 1][0])) << 4,
            (top + EA::Math::floatToInt(points[i + 1][1])) << 4, 1);
        *(*packet)++ = 0;
    }
    t4Vector* centre = &sun->GlareCentre;
    t4Vector* size = &sun->GlareSize;
    t4Vector* skew = &sun->GlareSkew;
    int alpha = EA::Math::floatToInt(settings->SunAlpha * 128.0f * graphics->BrightnessScale);
    size->Vector.X *= shown;
    size->Vector.Y *= shown;
    skew->Vector.X *= shown;
    skew->Vector.Y *= shown;
    *(*packet)++ = 0x10000007;
    *(*packet)++ = 0;
    *(*packet)++ = 0;
    *(*packet)++ = 0x5000000600000000UL;
    *(*packet)++ = 0xA400000000008001UL;
    *(*packet)++ = 0x5353535310UL;
    *(*packet)++ = 0x154;
    *(*packet)++ = SCE_GS_SET_RGBAQ(
        settings->SunRed, settings->SunGreen, settings->SunBlue,
        alpha, floatBits(1.0f));
    *(*packet)++ = 0x800;
    *(*packet)++ = SCE_GS_SET_XYZ(
        EA::Math::floatToInt(centre->Vector.X - size->Vector.X + skew->Vector.X),
        EA::Math::floatToInt(centre->Vector.Y - size->Vector.Y + skew->Vector.Y), 1);
    *(*packet)++ = 0xFF0;
    *(*packet)++ = SCE_GS_SET_XYZ(
        EA::Math::floatToInt(centre->Vector.X + size->Vector.X + skew->Vector.X),
        EA::Math::floatToInt(centre->Vector.Y + size->Vector.Y + skew->Vector.Y), 1);
    *(*packet)++ = 0x7F00800;
    *(*packet)++ = SCE_GS_SET_XYZ(
        EA::Math::floatToInt(centre->Vector.X - size->Vector.X - skew->Vector.X),
        EA::Math::floatToInt(centre->Vector.Y - size->Vector.Y - skew->Vector.Y), 1);
    *(*packet)++ = 0x7F00FF0;
    *(*packet)++ = SCE_GS_SET_XYZ(
        EA::Math::floatToInt(centre->Vector.X + size->Vector.X - skew->Vector.X),
        EA::Math::floatToInt(centre->Vector.Y + size->Vector.Y - skew->Vector.Y), 1);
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
        D_002913B0.mDrawStateMan->AddDMA(DMATag, end, 0);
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

INCLUDE_ASM("render/ps2graphicsman", flipDisplay__FP15cPS2GraphicsMani);
#ifdef SKIP_ASM
void flipDisplay(cPS2GraphicsMan* graphics, int a)
{
    graphics->FlipDisplayBuffers(a, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001CF330__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's copy of operator*(const t4Vector&, float).
t4Vector func_001CF330(const t4Vector& a, float scale) { return a * scale; }
#endif

INCLUDE_ASM("render/ps2graphicsman", graphicsManDivideVector__FRC8t3Vectorf);
#ifdef SKIP_ASM
// This file's copy of t3Vector's division by a float.
t3Vector graphicsManDivideVector(const t3Vector& v, float divisor)
{
    return t3Vector(v.Vector.X / divisor, v.Vector.Y / divisor, v.Vector.Z / divisor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", graphicsManDotProduct__FRC8t3VectorT0);
#ifdef SKIP_ASM
// This file's copy of t3Vector's dot product.
float graphicsManDotProduct(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", graphicsManFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void graphicsManFreeBlock(void* block)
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

INCLUDE_ASM("render/ps2graphicsman", graphicsManFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void graphicsManFreeArray(void* block)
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
tDisplayMode modes[6] = {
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
