#include "common.h"
#ifdef SKIP_ASM
#include "eekernel.h"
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
#include "render/graphicsman.h"
#include "visualfx/effectsloader.h"
#include "fe/fe3dcharselscreen.h"
#include "math/quat.h"
#include "render/dmautil.h"
#include "render/ps2graphicsman.h"
#include "stdio.h"

// Descriptive name: the GS has 4 MB, in blocks of 256 bytes.
#define GS_MEMORY_BLOCKS 0x4000

extern "C" {
void DisableDmac(int cause);
void RemoveDmacHandler(int channel, int id);
void BuildFlarePacket(class cPS2GraphicsMan* graphics);
void sceVu0MulMatrix(tDrawMatrix* out, const tDrawMatrix* a, const tDrawMatrix* b);
void sceGsResetGraph(short resetMode, short interlace, short outputMode, short fieldMode);
}
extern "C" int sceGsSyncPath(int mode, int flag);
static unsigned long gFinishGifPacket[14] __attribute__((aligned(16)));
static unsigned long gFlipGifPacket[500] __attribute__((aligned(16))); // the flip's GS packet
extern "C" short* sceGsGetGParam(); // the readback's two GS packets

extern "C" {
void sceDevVif0Reset();
void sceDevVu0Reset();
void sceDevVu1Reset();
void sceGsResetPath();
void sceDmaReset(int flag);
int AddDmacHandler2(int channel, int (*handler)(int, void*, void*), int next, void* arg);
void EnableDmac(int channel);
}
int RenderThreadEntry(void* arg);

extern int gScreenWidth; // the screen's width and height
extern int gScreenHeight;

int GetBufferBlocks(int width, int height, int frameFormat, int zFormat);

extern tDisplayMode modes[];
extern char Vu1DrawPointStrip[]; // the VU1 program that draws a strip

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
    int result = GM_CLIPCODE_OUTSIDE;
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
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
    Vertices = new ("PS2Verts", 0) tClipVertex[500];
    NumVertices = 0;
    NetMatrixValid = 0;
    TextureSet = 0;

    char* vif = new ("VifBuff", 0) char[VIF_BUFFER_SIZE * 2 + 0x40];
    VifBuffMem = vif;
    CurrentVifBuf = 0;
    char* base = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F);
    VifBuffBase = base;
    VifBuff = reinterpret_cast<unsigned long*>(base);
    VifPtr = reinterpret_cast<unsigned long*>(base);
    LensVifBuff = reinterpret_cast<unsigned long*>(new ("Lens VifBuff", 0) char[0x8000]);
    InitFlareQueues();

    *D_STAT = 0xA006;
    *D1_CHCR = CHCR_TAG_INTERRUPT | CHCR_FROM_MEMORY;
    *D2_CHCR = CHCR_TAG_INTERRUPT | CHCR_FROM_MEMORY;
    *GIF_CTRL = 1;
    *VIF1_FBRST = 9;
    *VIF1_ERR = 0;
    for (int i = 0; i < 10000; i++) {
    }
    unsigned int scratchpad = SCRATCHPAD;
    SPR_REG(scratchpad)[0] = 0;
    SPR_REG(0x70000000)[1] = 0;
    while (*D1_CHCR & DMA_BUSY) {
    }
    *D1_MADR = (scratchpad & 0x0FFFFFFF) | 0x80000000; // the empty tag above, sent from the scratchpad
    *D1_QWC = 1;
    *D1_CHCR = DMA_BUSY | CHCR_FROM_MEMORY;
    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }

    KickState = KICK_IDLE;
    VifBufState[0] = VIFBUF_FREE;
    VifBufState[1] = VIFBUF_FREE;
    ActiveVifBuf = -1;
    ReadyVifBuf = 1;
    MinFlipWait = 1;
    FlipWaitCount = 0;
    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x10;
    sema.initCount = 0;
    SemaId = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    FrameSemaId = CreateSema(&sema);
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = reinterpret_cast<void (*)(void*)>(RenderThreadEntry);
    thread.stack = ThreadStack;
    thread.stackSize = 0x1000;
    thread.initPriority = 5;
    thread.currentPriority = 5;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    DisableIntc(INTC_VBLANK_START);
    IntcHandlerId = AddIntcHandler2(INTC_VBLANK_START, GSInterruptHandler, 0, this);
    EnableIntc(INTC_VBLANK_START);
    DisableDmac(DMAC_VIF1);
    DmacHandlerId = AddDmacHandler2(1, DMAInterruptHandler, 0, this);
    EnableDmac(DMAC_VIF1);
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
    FilterEnabled = kTrue;
    FilterBrightness = 1.0f;
    setColourScale(*this, tRGB(1.0f, 1.0f, 1.0f));
    BrightnessScale = 1.0f;
    Widescreen = kFalse;
    SetDisplayMode(this, 3);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::Purge()
{
    DisableIntc(INTC_VBLANK_START);
    RemoveIntcHandler(INTC_VBLANK_START, IntcHandlerId);
    DisableDmac(DMAC_VIF1);
    RemoveDmacHandler(0, DmacHandlerId);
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
// How many blocks of 256 bytes two frame buffers and a depth buffer of this size take.
int GetBufferBlocks(int width, int height, int frameFormat, int zFormat)
{
    int columns = (width + 0x3F) >> 6;
    int frame;
    int depth;
    switch (frameFormat) {
    case 0x00:
    case 0x01:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        frame = columns * ((height + 0x1F) >> 5);
        break;
    case 0x02:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        frame = columns * ((height + 0x3F) >> 6);
        break;
    default:
        frame = 0;
        break;
    }
    switch (zFormat) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        depth = columns * ((height + 0x1F) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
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
// Names each mode "WxHxBPP (size k)".
void cPS2GraphicsMan::EnumerateDisplayModes()
{
    __typeof__("%dx%dx%d (%.2fk)")& format = "%dx%dx%d (%.2fk)";
    NumDisplayModes = 6;
    DisplayModes = modes;
    for (int i = 0; i < NumDisplayModes; i++) {
        sprintf(modes[i].Name, format, modes[i].FrameWidth, modes[i].FrameHeight,
                modes[i].FramePSM == SCE_GS_PSMCT16 ? 16 : (modes[i].FramePSM == SCE_GS_PSMCT24 ? 24 : 32),
static_cast<float>(GetBufferBlocks(modes[i].FrameWidth, modes[i].FrameHeight, modes[i].FramePSM,
                                   modes[i].ZPSM) << 8) / 1024.0f);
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
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMZ16S:
        if (zFormat == SCE_GS_PSMZ32 || zFormat == SCE_GS_PSMZ24 || zFormat == SCE_GS_PSMZ16S) {
            return 1;
        }
        break;
    case 0x02:
    case SCE_GS_PSMZ16:
        if (zFormat == SCE_GS_PSMZ16) {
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
    TimerTick = 0;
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
    case SCE_GS_PSMZ32: // PSMZ32
    case SCE_GS_PSMZ24: // PSMZ24
        DitherEnable = 0;
        FrameBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x1F) >> 5);
        break;
    case 0x02: // PSMCT16
    case SCE_GS_PSMCT16S: // PSMCT16S
    case SCE_GS_PSMZ16: // PSMZ16
    case SCE_GS_PSMZ16S: // PSMZ16S
        DitherEnable = 1;
        FrameBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x3F) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(mZPSM)) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        ZBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x1F) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        ZBufferPages = FrameBufferWidth * (static_cast<unsigned int>(FrameHeight + 0x3F) >> 6);
        break;
    }
    FrameBufferBase = 0;
    DisplayBufferBase = FrameBufferPages;
    ZBufferPage = FrameBufferPages * 2;
    // What is left of the GS memory goes to the textures
    TextureMemory = (FrameBufferPages * 2 + ZBufferPages) << 5;
    TextureMemorySize = GS_MEMORY_BLOCKS - TextureMemory;
    High8Memory = 0;
    if (mFramePSM == SCE_GS_PSMCT24) {
        if (mZPSM == SCE_GS_PSMZ24) {
            High8MemorySize = FrameBufferPages * 0x60;
        } else {
            High8MemorySize = FrameBufferPages * 0x40;
        }
    } else {
        High8MemorySize = 0;
    }
    FlushCache(0);
    *GS_CSR = GS_CSR_VSINT; // GS_CSR: clear the VSync interrupt flag
    while (!(*GS_CSR & GS_CSR_VSINT)) {
    }
    *GS_CSR;
    sceGsResetGraph(resetMode, Interlace, OutputMode, FieldMode);
    movieFlipDisplayBuffers(this, 0);
    mDrawStateMan->SetZBuffer(mZPSM, ZBufferPage);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GSInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
// The start of a vertical blank (interrupt 2); arg is the manager.
int GSInterruptHandler(int cause, void* arg, void* addr)
{
    if (cause != INTC_VBLANK_START) {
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
    if (KickState == KICK_WAITING_FOR_FLIP && FlipWaitCount >= MinFlipWait) {
        KickState = KICK_FLIP;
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
    if (channel != DMAC_VIF1) {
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
    if (KickState == KICK_SENDING_FRAME) {
        KickState = KICK_FRAME_SENT;
        iSignalSema(SemaId);
        return;
    }
    if (KickState == 3) {
        KickState = KICK_WAITING_FOR_FLIP;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::IsFrameReady()
{
    if (VifBufState[CurrentVifBuf] == VIFBUF_FREE || VifBufState[CurrentVifBuf] == VIFBUF_FILLING) {
        if (VifBufState[CurrentVifBuf] == VIFBUF_FREE) {
            VifBufState[CurrentVifBuf] = VIFBUF_FILLING;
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
        if (KickState == KICK_FLIP) {
            ASSERT(VifBufState[ActiveVifBuf] == VIFBUF_SENDING);
            VifBufState[ActiveVifBuf] = VIFBUF_FREE;
            KickState = KICK_IDLE;
            FlipDisplayBuffers(1, 0);
        }
        if (KickState == 0 && VifBufState[ReadyVifBuf] == VIFBUF_READY) {
            ASSERT(ActiveVifBuf != ReadyVifBuf);
            ASSERT(ActiveVifBuf < 0 || VifBufState[ActiveVifBuf] != VIFBUF_READY);
            ActiveVifBuf = ReadyVifBuf;
            VifBufState[ActiveVifBuf] = VIFBUF_SENDING;
            KickState = KICK_SENDING_FRAME;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(ReadyVifChain);
            *D1_CHCR = DMA_BUSY | CHCR_TAG_INTERRUPT | CHCR_CHAIN | CHCR_FROM_MEMORY;
        } else if (KickState == KICK_FRAME_SENT) {
            ReadFlareDepth();
            BuildFlarePacket(this);
            KickState = KICK_SENDING_LENS_FX;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(LensVifBuff);
            *D1_CHCR = DMA_BUSY | CHCR_TAG_INTERRUPT | CHCR_CHAIN | CHCR_FROM_MEMORY;
        }
        SignalSema(FrameSemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// SSX Tricky's FlipDisplayBuffers, without its TV format bars.
void cPS2GraphicsMan::FlipDisplayBuffers(int enable1, int waitVsync)
{
    TimerTick++;
    if (!FilterEnabled && (TimerTick & 1)) {
        FrameBufferPage = FrameBufferBase;
        DisplayBufferPage = DisplayBufferBase;
    } else {
        FrameBufferPage = DisplayBufferBase;
        DisplayBufferPage = FrameBufferBase;
    }

    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) { // GS_CSR FIFO not empty
    }
    if (waitVsync) {
        *GS_CSR = GS_CSR_VSINT; // GS_CSR: clear VSINT
        while (!(*GS_CSR & GS_CSR_VSINT)) {
        }
        *GS_CSR;
    }

    // PMODE: EN1, MMOD, ALP 0xFF
    unsigned long mode = static_cast<unsigned long>(static_cast<unsigned int>(enable1));
    mode |= (1UL << 5) | (0xFFUL << 8);
    *GS_PMODE = mode;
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
    short* pal = sceGsGetGParam();
    *GS_DISPLAY1 =
        static_cast<unsigned long>(*pal ? 0x32291 :
                                   0x19291) | (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagH)) << 23) |
        (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagV)) << 27) | (2560UL << 32) |
        (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) - 1) * fieldScale) << 44);
    *GS_BGCOLOR = 0;

    unsigned long* start = gFlipGifPacket;
    unsigned long* p = start;
    if (FilterEnabled) {
        // Copy the drawn frame into the display buffer: GIF tag, 9 A+D
        p[0] = 0x1000000000000009;
        p[1] = GIF_ADDRESS_DATA;
        p[2] = static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferPage)) |
               (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
        p[3] = SCE_GS_FRAME_1;
        p[4] = 0x61;
        p[5] = SCE_GS_TEX1_1;
        p[6] = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage << 5)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 14) |
               (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 20) | (10UL << 26) | (9UL << 30);
        p[7] = SCE_GS_TEX0_1;
        p[8] = 0x30002;
        p[9] = SCE_GS_TEST_1;
        p[10] = (0x80UL << 32) | 0x44;
        p[11] = SCE_GS_ALPHA_1;
        p[12] = 5;
        p[13] = SCE_GS_CLAMP_1;
        p[14] = (static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(FrameHeight) - 1) << 48);
        p[15] = SCE_GS_SCISSOR_1;
        p[16] = (static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(FrameHeight) - 1) << 48);
        p[17] = SCE_GS_SCISSOR_2;
        p[18] = 0;
        p[19] = SCE_GS_TEXFLUSH;
        p[20] = 0xA400000000000001;
        p[21] = 0x5353535310;
        int blend = RGBAScale[3] != 0x80;
        p[22] = (static_cast<unsigned long>(blend) << 6) | 0x11E;
        p += 23;
        *p++ = SCE_GS_SET_RGBAQ(EA::Math::floatToInt(static_cast<float>(RGBAScale[0]) * FilterBrightness),
                                EA::Math::floatToInt(static_cast<float>(RGBAScale[1]) * FilterBrightness),
                                EA::Math::floatToInt(static_cast<float>(RGBAScale[2]) * FilterBrightness),
                                RGBAScale[3], static_cast<unsigned int>(floatBits(1.0f)));
        *p++ = 8UL << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>((-(static_cast<unsigned int>(FrameHeight) >> 1) << 4) +
                                           0x7FF8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) << 4) |
            (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) +
                                           0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16;
        *p++ = static_cast<unsigned long>((-(static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) +
                                           0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameWidth) << 4) |
            (static_cast<unsigned long>((static_cast<unsigned int>(FrameHeight) << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((static_cast<unsigned int>(FrameWidth) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(FrameHeight) >> 1) << 4) +
                                           0x7FF8) << 16) | (0x8000UL << 32);
    }

    // The draw context: GIF tag, 16 A+D, end of packet
    *p++ = 0x1000000000008010;
    *p++ = GIF_ADDRESS_DATA;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    *p++ = SCE_GS_FRAME_1;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferPage)) | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    *p++ = SCE_GS_FRAME_2;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    *p++ = SCE_GS_ZBUF_1;
    *p++ = static_cast<unsigned long>(static_cast<unsigned int>(ZBufferPage)) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    *p++ = SCE_GS_ZBUF_2;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameWidth) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 32);
    *p++ = SCE_GS_XYOFFSET_1;
    *p++ = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameWidth) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 32);
    *p++ = SCE_GS_XYOFFSET_2;
    *p++ = 0;
    *p++ = SCE_GS_FBA_1;
    *p++ = 0;
    *p++ = SCE_GS_FBA_2;
    *p++ = 0x80UL << 32;
    *p++ = SCE_GS_TEXA;
    *p++ = 1;
    *p++ = SCE_GS_PRMODECONT;
    *p++ = 1;
    *p++ = SCE_GS_COLCLAMP;
    *p++ = static_cast<unsigned int>(DitherEnable);
    *p++ = SCE_GS_DTHE;
    *p++ = *reinterpret_cast<unsigned long*>(&DitherMatrix);
    *p++ = SCE_GS_DIMX;
    *p++ = 0;
    *p++ = SCE_GS_PABE;
    *p++ = 0;
    *p++ = SCE_GS_SCANMSK;
    *p++ = 0;
    *p++ = SCE_GS_TEXFLUSH;
    *p++ = 0x1000000000008006;
    *p++ = GIF_ADDRESS_DATA;
    *p++ = 0x30000;
    *p++ = SCE_GS_TEST_1;
    *p++ = 6;
    *p++ = 0;
    *p++ = static_cast<unsigned long>(ScreenClearColour | 0x80000000) | (0x3F800000UL << 32);
    *p++ = 1;
    *p++ = static_cast<unsigned long>(((0x800 - (static_cast<unsigned int>(static_cast<unsigned int>(FrameWidth)) >> 1)) << 4)) |
        (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(FrameHeight) >> 1)) << 4) << 16);
    *p++ = 5;
    *p++ = static_cast<unsigned long>(((0x800 +
                                        (static_cast<unsigned int>(static_cast<unsigned int>(FrameWidth)) >> 1)) << 4)) |
        (static_cast<unsigned long>(((0x800 +
                                      (static_cast<unsigned int>(static_cast<unsigned int>(FrameHeight)) >> 1)) << 4)) << 16);
    *p++ = 5;
    *p++ = 0x500AD;
    *p++ = SCE_GS_TEST_1;
    ASSERT((p - start) < 500);
    FlushCache(0);
    sendGifDma(gFlipGifPacket, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CopyFrameBuffer__15cPS2GraphicsManiiiiii);
#ifdef SKIP_ASM
// Copies one of the buffers to another: 0 is the frame that is being drawn, 1 the one that is shown and 2 the
// texture memory.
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
    packet[13] = SCE_GS_TRXDIR; // TRXDIR: within GS memory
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
    case SCE_GS_PSMCT16S:
        bpr = w << 1;
        break;
    case SCE_GS_PSMT8:
        bpr = w;
        break;
    case SCE_GS_PSMT4:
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
        *VifPtr++ = 0x10000008;
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = static_cast<unsigned long>(static_cast<unsigned int>((size >> 4) + 7) | 0x50000000) << 32;
        *VifPtr++ = 0x1000000000000005UL;
        *VifPtr++ = GIF_ADDRESS_DATA;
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
        *VifPtr++ = static_cast<unsigned long>((size >> 4) | 0x8000) | (2UL << 58);
        *VifPtr++ = 0;
        *VifPtr++ = (static_cast<unsigned long>(src) << 32) | static_cast<unsigned long>((size >> 4) | 0x30000000);
        *VifPtr++ = 0;
        src += size;
        height -= rows;
        dsay += rows;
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
    case SCE_GS_PSMCT16S:
        bpr = w << 1;
        break;
    case SCE_GS_PSMT8:
        bpr = w;
        break;
    case SCE_GS_PSMT4:
        bpr = w >> 1;
        break;
    }

    // Wait for the GIF channel.
    while (*D2_CHCR & DMA_BUSY) {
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
        packet[3] = GIF_ADDRESS_DATA;
        packet[4] = (static_cast<unsigned long>(dbp) << 32) | (static_cast<unsigned long>(dbw >> 6) << 48) |
                    (static_cast<unsigned long>(psm) << 56);
        packet[5] = SCE_GS_BITBLTBUF; // BITBLTBUF
        packet[6] = (static_cast<unsigned long>(dsax) << 32) | (static_cast<unsigned long>(dsay) << 48);
        packet[7] = SCE_GS_TRXPOS; // TRXPOS
        packet[9] = SCE_GS_TRXREG; // TRXREG
        packet[10] = 0;
        packet[11] = SCE_GS_TEXFLUSH; // TEXFLUSH
        packet[12] = 0;
        packet[13] = SCE_GS_TRXDIR; // TRXDIR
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
    VifBufState[ReadyVifBuf] = VIFBUF_READY;
    SignalSema(FrameSemaId);
    SignalSema(SemaId);
    CurrentVifBuf = CurrentVifBuf == 0;
    VifPtr = VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase + CurrentVifBuf * VIF_BUFFER_SIZE);
    SetDefaultDrawState();
    mDrawStateMan->Clear();
    mTexMan->UpdateTextures();
    gPS2IntC.onFrameDrawn();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Points the GS at a texture so later drawing goes into it.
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
// Fills a locked texture with a colour.
void cPS2GraphicsMan::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    unsigned long* start = VifPtr;
    gGraphicsMan.BoarderRenderSetTexture(textureId, 1);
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
    packet[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X +
                                                                                    (Scissor.W - 1)) << 16) | (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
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
// Sets when transparent drawing is done: GM_ALPHASORT_..., and the key for GM_ALPHASORT_KEY.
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
extern "C" float tanf(float angle);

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
    if (mZPSM == SCE_GS_PSMZ24) {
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
    if (Widescreen == kTrue) {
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
    float px = 1.0f / tanf(fov);
    float py = 1.0f / tanf(fov) * aspect2;
    if (Widescreen == kTrue) {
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
// The window, kept inside the screen.
void cPS2GraphicsMan::SetViewportWindow(float x, float y, float w, float h)
{
    Scissor.X = bracket(0, EA::Math::floatToInt(x), FrameWidth - 1);
    Scissor.Y = bracket(0, EA::Math::floatToInt(y), FrameHeight - 1);
    int wide = EA::Math::floatToInt(w);
    int width = FrameWidth;
    Scissor.W = bracket(0, wide, width - Scissor.X);
    Scissor.H = bracket(0, EA::Math::floatToInt(h), FrameHeight - Scissor.Y);
    mDrawStateMan->SetScissor(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Takes over the current view's matrix, works the products with the projections out and tells the draw states.
void cPS2GraphicsMan::ApplyView()
{
    ViewState.ViewMatrix = *gGraphicsMan.CurrentView;
    sceVu0MulMatrix(&ViewState.GuardBandMatrix, &ViewState.GuardBandProjMatrix, &ViewState.ViewMatrix);
    sceVu0MulMatrix(&ViewState.CurrentNetMatrix, &ViewState.ProjMatrix, &ViewState.ViewMatrix);
    mDrawStateMan->SelectViewState(ViewState);
    mDrawStateMan->SetScissor(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportOrthographic__15cPS2GraphicsManffffffffff);
#ifdef SKIP_ASM
// SSX Tricky's SetViewportOrthographic, the part that makes the screen matrix and the screen's bounds. The view shows
// orthoWidth by orthoHeight from left and top on.
void cPS2GraphicsMan::SetViewportOrthographic(float x, float y, float w, float h, float zNear, float zFar, float left,
                                              float top,
                                   float orthoWidth, float orthoHeight)
{
    float zMax;
    if (mZPSM == SCE_GS_PSMZ24) {
        zMax = 16777215.0f;
    } else {
        zMax = 65535.0f;
    }
    float sx = w / orthoWidth * 16.0f;
    float sy = h / orthoHeight * 16.0f;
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
    ScreenBounds[4] = (x + w) * 16.0f + offX;
    ScreenBounds[2] = zz * zNear + zOffset;
    ScreenBounds[3] = 1.0f;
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
void cPS2GraphicsMan::RenderPointStrip(int count, const tBxVertex* vertices)
{
    unsigned int program = reinterpret_cast<unsigned int>(Vu1DrawPointStrip) >> 3;
    gPS2GraphicsMan.SetVu1Program(5, 0);
    if (!TextureSet) {
        ASSERT(gApplication.getGame());
        gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[29], 1);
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
// Draws a textured strip given as vertices of the menus: projects them, then clips and sends them as
// DrawClippedStrip does for a list of indices.
static inline void setColour(tVertexColour& colour, float r, float g, float b, float a)
{
    colour.R = r;
    colour.G = g;
    colour.B = b;
    colour.A = a;
}
void cPS2GraphicsMan::DrawMenuStrip(int count, const tBxVertex* vertices)
{
    ASSERT(count < 500);
    tClipVertex* vertex = Vertices;
    NumVertices = count;
    int i = 0;
    int indices[500];
    computeNetMatrix();
    while (count-- != 0) {
        vertex->Position = ScreenNetMatrix.matrix() * vertices->Position;
        vertex->Position.w() = 1.0f / vertex->Position.w();
        tVertexColour colour;
        setColour(colour, static_cast<float>(vertices->A) * (1.0f / 128.0f),
                  static_cast<float>(vertices->R) * (1.0f / 128.0f),
static_cast<float>(vertices->G) * (1.0f / 128.0f), static_cast<float>(vertices->B) * (1.0f / 128.0f));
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
    if (outside & OUT_NEAR) {
        float w0 = points[0].w();
        float plane = ScreenBounds[3];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & OUT_NEAR) == 0;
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
            codes[k] |= OUT_ABOVE;
        }
        if (points[k].y() > ScreenBounds[5]) {
            codes[k] |= OUT_BELOW;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_FAR) {
        float w0 = points[0].w();
        float plane = ScreenBounds[7];
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & OUT_FAR) == 0;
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
            codes[k] |= OUT_ABOVE;
        }
        if (points[k].y() > ScreenBounds[5]) {
            codes[k] |= OUT_BELOW;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_ABOVE) {
        float t = (points[0].y() - ScreenBounds[1]) / (points[0].y() - points[1].y());
        int k = (codes[0] & OUT_ABOVE) == 0;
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
    if (outside & OUT_BELOW) {
        float t = (points[0].y() - ScreenBounds[5]) / (points[0].y() - points[1].y());
        int k = (codes[0] & OUT_BELOW) == 0;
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
    if (outside & OUT_LEFT) {
        float plane = ScreenBounds[0];
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & OUT_LEFT) == 0;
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
    if (outside & OUT_RIGHT) {
        float plane = ScreenBounds[4];
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & OUT_RIGHT) == 0;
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
        *CurrentPrim++ = SCE_GS_PRIM;
        *CurrentPrim++ = 0x4A;
        *CurrentPrim++ = SCE_GS_PRIM;
        *CurrentPrim++ = static_cast<unsigned long>(StripLen | 0x8000) | 0x3400000000000000;
        *CurrentPrim++ = 0x521;
    }
    ASSERT(((*mppPacket - DMATag) & 1) == 0);
    CurrentPrim = *mppPacket;
    StripLen = 0;
    *mppPacket += 6;
    AddVertex(vertex, pos);
}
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
    int made;
    tClipVertex* vertices = Vertices;
    int codes = vertices[a].Code | vertices[b].Code | vertices[c].Code;
// One pass of the clipper: cuts the polygon in (count corners) by one plane of the view's box into out, making the new
// vertices at the end of the array. Its corner count, made, is one variable for all six passes in retail.
#define CLIP_PLANE(plane) \
    if (codes & plane) { \
        made = 0; \
        int last = in[count - 1]; \
        for (int i = 0; i < count; i++) { \
            int next = in[i]; \
            if (!(Vertices[last].Code & plane)) { \
                ASSERT(made < 9); \
                out[made++] = last; \
            } \
            if ((Vertices[last].Code ^ Vertices[next].Code) & plane) { \
                tClipVertex* polygon = Vertices; \
                ASSERT(NumVertices < 500); \
                const tClipVertex& from = polygon[last]; \
                const tClipVertex& to = polygon[next]; \
                ASSERT(made < 9); \
                out[made] = NumVertices; \
                tClipVertex& point = Vertices[NumVertices++]; \
                if (plane & 0x30) { \
                    int side = plane == 0x20 ? 0 : 4; \
                    float t = (from.Position.w() - ScreenBounds[side + 3]) / (from.Position.w() - to.Position.w()); \
                    float x = t * (from.Position.x() - to.Position.x()); \
                    float y = t * (from.Position.y() - to.Position.y()); \
                    float colour = t * to.Position.w() / ScreenBounds[side + 3]; \
                    point.Position.x() = from.Position.x() - x; \
                    point.Position.y() = from.Position.y() - y; \
                    point.Position.z() = ScreenBounds[side + 2]; \
                    point.Position.w() = ScreenBounds[side + 3]; \
                    point.U = from.U + t * (to.U - from.U); \
                    point.V = from.V + t * (to.V - from.V); \
                    point.Colour.G = from.Colour.G + colour * (to.Colour.G - from.Colour.G); \
                    point.Colour.B = from.Colour.B + colour * (to.Colour.B - from.Colour.B); \
                    point.Colour.A = from.Colour.A + colour * (to.Colour.A - from.Colour.A); \
                    point.Colour.R = from.Colour.R + colour * (to.Colour.R - from.Colour.R); \
                    Vertices[out[made]].Code = 0; \
                    if (point.Position.x() < ScreenBounds[0]) { \
                        Vertices[out[made]].Code |= 2; \
                    } \
                    if (point.Position.x() > ScreenBounds[4]) { \
                        Vertices[out[made]].Code |= 1; \
                    } \
                    if (point.Position.y() < ScreenBounds[1]) { \
                        Vertices[out[made]].Code |= 8; \
                    } \
                    if (point.Position.y() > ScreenBounds[5]) { \
                        Vertices[out[made]].Code |= 4; \
                    } \
                } else if (plane & 0xC) { \
                    int side = plane == 8 ? 1 : 5; \
                    float t = (from.Position.y() - ScreenBounds[side]) / (from.Position.y() - to.Position.y()); \
                    float x = t * (from.Position.x() - to.Position.x()); \
                    float z = t * (from.Position.z() - to.Position.z()); \
                    float w = t * (from.Position.w() - to.Position.w()); \
                    point.Position.x() = from.Position.x() - x; \
                    point.Position.y() = ScreenBounds[side]; \
                    point.Position.z() = from.Position.z() - z; \
                    point.Position.w() = from.Position.w() - w; \
                    point.U = from.U + t * (to.U - from.U); \
                    point.V = from.V + t * (to.V - from.V); \
                    point.Colour.G = from.Colour.G + t * (to.Colour.G - from.Colour.G); \
                    point.Colour.B = from.Colour.B + t * (to.Colour.B - from.Colour.B); \
                    point.Colour.A = from.Colour.A + t * (to.Colour.A - from.Colour.A); \
                    point.Colour.R = from.Colour.R + t * (to.Colour.R - from.Colour.R); \
                    Vertices[out[made]].Code = 0; \
                    if (point.Position.x() < ScreenBounds[0]) { \
                        Vertices[out[made]].Code |= 2; \
                    } \
                    if (point.Position.x() > ScreenBounds[4]) { \
                        Vertices[out[made]].Code |= 1; \
                    } \
                } else { \
                    int side = plane == 2 ? 0 : 4; \
                    float t = (from.Position.x() - ScreenBounds[side]) / (from.Position.x() - to.Position.x()); \
                    float y = t * (from.Position.y() - to.Position.y()); \
                    float z = t * (from.Position.z() - to.Position.z()); \
                    float w = t * (from.Position.w() - to.Position.w()); \
                    point.Position.x() = ScreenBounds[side]; \
                    point.Position.y() = from.Position.y() - y; \
                    point.Position.z() = from.Position.z() - z; \
                    point.Position.w() = from.Position.w() - w; \
                    point.U = from.U + t * (to.U - from.U); \
                    point.V = from.V + t * (to.V - from.V); \
                    point.Colour.G = from.Colour.G + t * (to.Colour.G - from.Colour.G); \
                    point.Colour.B = from.Colour.B + t * (to.Colour.B - from.Colour.B); \
                    point.Colour.A = from.Colour.A + t * (to.Colour.A - from.Colour.A); \
                    point.Colour.R = from.Colour.R + t * (to.Colour.R - from.Colour.R); \
                    Vertices[out[made]].Code = 0; \
                } \
                made++; \
            } \
            last = next; \
        } \
        if (made == 0) { \
            return; \
        } \
        ASSERT(made >= 3); \
        int* swap = out; \
        out = in; \
        count = made; \
        in = swap; \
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
        int k;
        if (i & 1) {
            int j = (i >> 1) + 1;
            k = count - j;
        } else {
            k = i >> 1;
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
                static_cast<int>(colour.A * 128.0f), static_cast<int>(colour.R * 128.0f),
*reinterpret_cast<const int*>(&vertex.Position.w()));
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
                static_cast<int>(colour.A * 128.0f), static_cast<int>(colour.R * 128.0f),
*reinterpret_cast<const int*>(&vertex.Position.w()));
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
        code = OUT_LEFT;
    }
    if (draw->ScreenBounds[4] < point.Vector.X) {
        code |= OUT_RIGHT;
    }
    if (point.Vector.Y < draw->ScreenBounds[1]) {
        code |= OUT_ABOVE;
    }
    if (draw->ScreenBounds[5] < point.Vector.Y) {
        code |= OUT_BELOW;
    }
    if (point.Vector.W < 0.0f) {
        code ^= OUT_LEFT | OUT_RIGHT | OUT_ABOVE | OUT_BELOW | OUT_NEAR;
    } else {
        if (point.Vector.Z > draw->ScreenBounds[2]) {
            code |= OUT_NEAR;
        }
        if (point.Vector.Z < draw->ScreenBounds[6]) {
            code |= OUT_FAR;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
// A sprite of size around position that faces the screen: skipped when both corners are outside the same side of
// the clip bounds, otherwise a GS sprite (ST, RGBAQ and XYZ2, then ST and XYZ2) queued with the draw state.
void cPS2GraphicsMan::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                   const t2Vector& uv1, const tARGB& colour)
{
    computeNetMatrix();
    t4Vector centre = ScreenNetMatrix.matrix() * position;
    float inverseW = 1.0f / centre.Vector.W;
    centre.Vector.X *= inverseW;
    centre.Vector.Y *= inverseW;
    centre.Vector.W = inverseW;
    t4Vector half(ScreenMatrix.M[0][0] * size.Vector.X * inverseW, ScreenMatrix.M[1][1] * size.Vector.Y * inverseW,
                  0.0f, 0.0f);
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
// Fills a rectangle (x, y, width, height) of the frame buffer being drawn with a colour, through packets built in
// the scratchpad and sent at once. The packets' words are written through two types: as members of a union they keep
// loads of the draw state behind them, as plain words they don't, and retail shows both.
void cPS2GraphicsMan::FillRect(const int* rect, const float* colour)
{
    FlushCache(0);
    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }
    unsigned long* first = reinterpret_cast<unsigned long*>(0x70000000);
    tGifWord* firstEnd = reinterpret_cast<tGifWord*>(first);
    tFloatBits one;
    (firstEnd++)->Long = 0x1000000000008003UL;
    (firstEnd++)->Long = 0xE;
    (firstEnd++)->Long = static_cast<unsigned int>(DisplayBufferPage)
                | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16)
                | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    (firstEnd++)->Long = 0x4C; // FRAME_1
    (firstEnd++)->Long = 0x30000;
    (firstEnd++)->Long = 0x47; // TEST_1
    (firstEnd++)->Long = (0x80UL << 32) | 0x44;
    (firstEnd++)->Long = 0x42; // ALPHA_1
    sendGifDma(first, (reinterpret_cast<unsigned int>(firstEnd) - reinterpret_cast<unsigned int>(first)) >> 4, 6);

    unsigned long* packet = reinterpret_cast<unsigned long*>(SCRATCHPAD);
    unsigned long* q = packet;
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
    sendGifDma(packet, (reinterpret_cast<unsigned int>(q) - reinterpret_cast<unsigned int>(packet)) >> 4, 6);

    packet = reinterpret_cast<unsigned long*>(0x70000000);
    tGifWord* p = reinterpret_cast<tGifWord*>(packet);
    (p++)->Long = 0x1000000000008001UL;
    (p++)->Long = 0xE;
    (p++)->Long = static_cast<unsigned int>(FrameBufferPage)
                | (static_cast<unsigned long>(static_cast<unsigned int>(FrameBufferWidth)) << 16)
                | (static_cast<unsigned long>(static_cast<unsigned int>(mFramePSM)) << 24);
    (p++)->Long = 0x4C; // FRAME_1
    sendGifDma(packet, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(packet)) >> 4, 6);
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
    case SCE_GS_PSMCT16S:
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitFlareQueues__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitFlareQueues()
{
    char* buffer = new ("Lens Zbuff Samples", 0) char[0x4800];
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
    if (gApplication.Game) {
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
// The flares that are queued from now on belong to this view, and are cut off at its edges.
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
// Queues an entry at a depth for the current view: when its ten are full, over the deepest.
void cPS2GraphicsMan::QueueFlare(tLightRecord* light, float depth)
{
    ASSERT(gApplication.getGame()->CourseConf);
    ASSERT(depth > 0.0f && depth < gApplication.Game->CourseConf->HaloDistance);
    int view = FlareView;
    ASSERT(static_cast<unsigned int>(view) < 2);
    tFlareLight* entries = FlareLights[CurrentVifBuf][view];
    int n = NumFlares[CurrentVifBuf][view];
    if (n >= 10) {
        float deepest = 0.0f;
        int found = -1;
        for (int i = 0; i < n; i++) {
            if (deepest < entries[i].Depth) {
                deepest = entries[i].Depth;
                found = i;
            }
        }
        if (deepest < 0.0f) {
            return;
        }
        entries[found].Light = light;
        entries[found].Depth = depth;
    } else {
        NumFlares[CurrentVifBuf][view] = n + 1;
        tFlareLight* e = &entries[n];
        e->Light = light;
        e->Depth = depth;
    }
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
    cGame* game = gApplication.Game;
    ASSERT(game);
    const cCourseConf* settings = game->CourseConf;
    if (settings->SunEnabled) {
        SetUpSunFlare(this);
    }
    if (NumFlares[CurrentVifBuf][FlareView] == 0) {
        return;
    }

    t4Matrix view = *reinterpret_cast<const t4Matrix*>(gGraphicsMan.CurrentView);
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
extern const float kSunRayAngles[]; // the angles round the sun at which a ray is drawn, ascending
extern const float kSunRayBrightness[]; // how bright each is

// (descriptive name)
static inline void copyPair(float* out, const float* v)
{
    out[0] = v[0];
    out[1] = v[1];
}

// Fills the current view's sun record: nothing unless the sun is in view, else its place and depth, the block of the
// z buffer to read, the glare's square and the ends of the rays on the view's edges.
extern "C" void SetUpSunFlare(cPS2GraphicsMan* graphics)
{
    cGame* game = gApplication.Game;
    ASSERT(game);
    const cCourseConf* settings = game->CourseConf;
    t4Vector position;
    t4Vector onScreen;
    t4Matrix view;
    reinterpret_cast<tDrawMatrix&>(view) = *gGraphicsMan.CurrentView;
    tFlareSun* sun = &graphics->FlareSuns[graphics->CurrentVifBuf][graphics->FlareView];

    float heading = settings->SunHeading * 0.0174532925f;
    float rise = settings->SunPitch * 0.0174532925f;
    float sinHeading, cosHeading, sinRise, cosRise;
    fSinCos(heading, &sinHeading, &cosHeading);
    fSinCos(rise, &sinRise, &cosRise);
    float size;
    {
        // The eye: the view matrix's translation, turned back.
        t4Vector eye = -t4Vector(view.Rows[3].Vector.X, view.Rows[3].Vector.Y, view.Rows[3].Vector.Z,
                                 view.Rows[3].Vector.W);
        eye = transform(view, eye);
        eye.Vector.W = 1.0f;

        // A sun beyond the far plane is brought in front of it and made smaller.
        float distance;
        if (graphics->CurrentFarZ < settings->SunDistance) {
            distance = graphics->CurrentFarZ - 1.0f;
            size = settings->SunSize * (distance / settings->SunDistance);
        } else {
            size = settings->SunSize;
            distance = settings->SunDistance;
        }
        position = t4Vector(cosHeading * cosRise, sinHeading * cosRise, sinRise, 1.0f);
        position *= distance;
        position += eye;
        position.Vector.W = 1.0f;
    }
    // The screen's matrices and bounds are read from the one graphics object by name, not through the argument.
    if (gPS2GraphicsMan.pointOutCode(position)) {
        sun->Visible = 0;
        return;
    }
    sun->Visible = 1;

    onScreen = graphics->ProjectToScreen(position);
    int x = EA::Math::floatToInt(
        onScreen.Vector.X - (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameWidth) >> 1)));
    int y = EA::Math::floatToInt(
        onScreen.Vector.Y - (2048.0f - static_cast<float>(static_cast<unsigned int>(graphics->FrameHeight) >> 1)));
    int z = clampTo(EA::Math::floatToInt(onScreen.Vector.Z), 0, 0xFFFFFF);
    int left = graphics->FlareViewRects[graphics->CurrentVifBuf][graphics->FlareView].X;
    int top = graphics->FlareViewRects[graphics->CurrentVifBuf][graphics->FlareView].Y;
    int width = graphics->FlareViewRects[graphics->CurrentVifBuf][graphics->FlareView].W;
    int height = graphics->FlareViewRects[graphics->CurrentVifBuf][graphics->FlareView].H;
    x = clampTo(x, left, left + width - 1);
    y = clampTo(y, top, top + height - 1);

    // The 16 by 16 block round it, kept inside the view, and where in the block it is.
    int blockX = x - 8;
    int readX = 8;
    int readY = 8;
    int blockY = y - 8;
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
    } else if (blockY + 16 > EA::Math::floatToInt(top + height)) {
        int last = top + height - 16;
        int over = blockY - last;
        readY += over;
        blockY -= over;
    }
    ASSERT(blockX >= left && blockX + 16 <= EA::Math::floatToInt(left + width));
    ASSERT(blockY >= top && blockY + 16 <= EA::Math::floatToInt(top + height));
    ASSERT(graphics);
    ASSERT(readX >= 0 && readX < 16);
    ASSERT(readY >= 0 && readY < 16);
    sun->Limit = z;
    sun->BlockX = blockX;
    sun->BlockY = blockY;
    sun->ReadX = readX;
    sun->ReadY = readY;
    sun->X = x;
    sun->Y = y;

    // The glare: a square of the size facing the view, as it lands on the screen.
    t4Vector unitX(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector unitY(0.0f, 1.0f, 0.0f, 0.0f);
    t3Vector right;
    t3Vector up;
    t3Vector across;
    t3Vector along;
    t3Vector place;
    place = position;
    right = transform(view, unitX);
    up = transform(view, unitY);
    across = right * size;
    along = up * size;
    t4Vector centre = graphics->ProjectToScreen(t4Vector(place, 1.0f));
    t4Vector beside = graphics->ProjectToScreen(t4Vector(place + across, 1.0f));
    t4Vector above = graphics->ProjectToScreen(t4Vector(place + along, 1.0f));
    sun->GlareCentre = centre * 16.0f;
    sun->GlareSize = (beside - centre) * 16.0f;
    sun->GlareSkew = (above - centre) * 16.0f;

    // The view is a square from -1 to 1 here: the sun's place in it, and the angles from there to its corners.
    float sunX = static_cast<float>(x - left) * 2.0f / width - 1.0f;
    float sunY = static_cast<float>(y - top) * 2.0f / height - 1.0f;
    t2Vector corners[4];
    corners[0].Vector.X = 1.0f;
    corners[0].Vector.Y = 1.0f;
    corners[1].Vector.X = -1.0f;
    corners[1].Vector.Y = 1.0f;
    corners[2].Vector.X = -1.0f;
    corners[2].Vector.Y = -1.0f;
    corners[3].Vector.X = 1.0f;
    corners[3].Vector.Y = -1.0f;
    float angles[4];
    float sine, cosine;
    int i;
    for (i = 0; i < 4; i++) {
        cosine = corners[i].Vector.X - sunX;
        sine = corners[i].Vector.Y - sunY;
        float angle;
        if (0.0f < cosine) {
            angle = EA::Math::fATan(sine / cosine);
        } else if (cosine < 0.0f) {
            angle = EA::Math::fATan(sine / cosine) + 3.1415927f;
        } else if (0.0f < sine) {
            angle = 1.5707964f;
        } else {
            angle = -1.5707964f;
        }
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        angles[i] = angle;
    }

    // A ray at each angle of the table and at each corner, ending on the view's edge; shorter the farther it is.
    int corner = 0;
    int points = 0;
    for (i = 0; i < 37; i++) {
        float angle;
        float brightness;
        if (corner < 4 && kSunRayAngles[i] > angles[corner]) {
            angle = angles[corner];
            corner++;
            ASSERT(i > 0);
            brightness = kSunRayBrightness[i - 1];
            i--;
        } else {
            angle = kSunRayAngles[i];
            brightness = kSunRayBrightness[i];
        }
        fSinCos(angle, &sine, &cosine);
        float alongX = 10.0f;
        if (0.0f < cosine) {
            alongX = (1.0f - sunX) / cosine;
        } else if (cosine < 0.0f) {
            alongX = (-1.0f - sunX) / cosine;
        }
        float alongY = 10.0f;
        if (0.0f < sine) {
            alongY = (1.0f - sunY) / sine;
        } else if (sine < 0.0f) {
            alongY = (-1.0f - sunY) / sine;
        }
        float edgeX;
        float edgeY;
        if (alongX < alongY) {
            edgeY = sunY + alongX * sine;
            if (0.0f < cosine) {
                edgeX = 1.0f;
            } else {
                edgeX = -1.0f;
            }
        } else {
            edgeX = sunX + alongY * cosine;
            if (0.0f < sine) {
                edgeY = 1.0f;
            } else {
                edgeY = -1.0f;
            }
        }
        float away = (edgeX - sunX) * (edgeX - sunX) + (edgeY - sunY) * (edgeY - sunY);
        if (3.0f < away) {
            away = 3.0f;
        }
        sun->Points[points].Vector.X = left + (edgeX + 1.0f) * 0.5f * (width - 1);
        sun->Points[points].Vector.Y = top + (edgeY + 1.0f) * 0.5f * (height - 1);
        sun->Rays[points].Intensity = brightness;
        sun->Rays[points].Length = (3.0f - away) / 3.0f;
        points++;
    }
    // The last point closes the fan.
    copyPair(&sun->Points[points].Vector.X, &sun->Points[0].Vector.X);
    sun->Rays[points].Intensity = sun->Rays[0].Intensity;
    sun->Rays[points].Length = sun->Rays[0].Length;
    points++;
    sun->NumPoints = points;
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
            while (*D1_CHCR & DMA_BUSY) {
            }
            while (*D2_CHCR & DMA_BUSY) {
            }
            while (*VIF1_STAT & VIF1_BUSY) {
            }
            while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
            }
            *GS_CSR = 2;
            sceGsSyncPath(0, 0);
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
            while (*D1_CHCR & DMA_BUSY) {
            }
            *VIF1_STAT = 0;
            *GS_BUSDIR = 0;
            sceGsSyncPath(0, 0);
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
    if (!gApplication.Game || !(settings = gApplication.Game->CourseConf)) {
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
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].X +
                                               (graphics->FlareViewRects[graphics->CurrentVifBuf][view].W - 1)) << 16 |
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].Y) << 32 |
                    static_cast<unsigned long>(graphics->FlareViewRects[graphics->CurrentVifBuf][view].Y +
                                               (graphics->FlareViewRects[graphics->CurrentVifBuf][view].H - 1)) << 48;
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
    cGame* game = gApplication.Game;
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
    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }
    *GS_CSR = 2;
    sceGsSyncPath(0, 0);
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
    while (*D1_CHCR & DMA_BUSY) {
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    sceGsSyncPath(0, 0);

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
            *CurrentPrim++ = SCE_GS_PRIM;
            *CurrentPrim++ = 0x4A;
            *CurrentPrim++ = SCE_GS_PRIM;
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
        gPS2GraphicsMan.mDrawStateMan->AddDMA(DMATag, end, 0);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::SetTexture(int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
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

INCLUDE_ASM("render/ps2graphicsman", graphicsManScaleVector__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's copy of operator*(const t4Vector&, float).
t4Vector graphicsManScaleVector(const t4Vector& a, float scale) { return a * scale; }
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
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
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
// Nothing in the program refers to these.
int D_002C5A80 = 0;
int D_002C5A84 = 2;
int D_002C5A88 = 16;
int D_002C5A8C = 1;
int D_002C5A90 = 1;
int D_002C5A94 = 10;
int D_002C5A98 = 0;
// The sun rays' angles.
extern const float kSunRayAngles[37] = {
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
extern const float kSunRayBrightness[37] = {
    0.285714f, 0.476190001f, 0.761905015f, 0.571429014f, 0.285714f, 0.428570986f,
    0.523809016f, 0.809524f, 0.714286029f, 0.380952001f, 0.809524f, 0.666666985f,
    0.857142985f, 0.238095f, 0.428570986f, 0.714286029f, 0.809524f, 0.571429014f,
    0.285714f, 0.190476f, 0.333332986f, 0.714286029f, 0.619047999f, 0.714286029f,
    0.238095f, 0.428570986f, 0.333332986f, 0.714286029f, 0.428570986f, 0.666666985f,
    0.476190001f, 0.761905015f, 0.523809016f, 0.190476f, 0.761905015f, 0.523809016f,
    0.619047999f,
};
#endif
