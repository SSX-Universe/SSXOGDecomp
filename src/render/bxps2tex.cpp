#include "common.h"
#include "math/eamath.h"
#include "render/bxps2tex.h"
#include "render/unknown295e90.h"
#include "string.h"
#include "realmem.h"
#include "bx/appman.h"
#include "eekernel.h"
#include "main/game.h"
#include "render/ps2bezierman.h"
#include "render/dmautil.h"

#ifdef SKIP_ASM
// The sort the draw list goes through (not decompiled).
extern "C" void func_0023BD40(int count, int* keys, int* temp);
// memmove
extern "C" void MEM_move(void* dest, const void* source, int size);
// The game's printf.
void debug_printf(const char* format, ...);
extern "C" char* func_0025C0C8(char* dest, const char* src, int count); // strncpy
extern "C" float func_00252420(float x); // the natural logarithm
extern "C" int func_0025BF10(const char* a, const char* b, int length);             // strncmp

// Descriptive name: the power of two a texture size is, or -1 (only sizes up to 512 are valid).
static inline int sizeLog2(int size)
{
    for (int i = 0, bit = 1; i < 10; i++, bit <<= 1) {
        if (size == bit) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", Init__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Init()
{
    NumTextures = 0;
    NumPalettes = 0;
    Textures = new ("mTexNodes", 0) tPS2TexEntry[2000];
    BoundTexture1 = -1;
    BoundTexture2 = -1;
    LoadMemFlags = 0;
    NumLoadTextures = 0;
    NumLoadPalettes = 0;
    LoadTextures = 0;
    NumBlockSizes = 0;
    BlockMemory = 0;
    BlockSizes = 0;
    NumSlots = 0;
    Slots = 0;
    debug_printf("Init Tex Man\n");
    MipTextureHigh8 = -1;
    MipTexture8Bit = -1;
    MipTexture32Bit = -1;
    MipAddresses[MIP_8BIT_HIGH] = 0;
    MipAddresses[MIP_8BIT] = 0;
    MipAddresses[MIP_32BIT] = 0;
    UpdateLodSettings();
}
#endif

INCLUDE_ASM("render/bxps2tex", UpdateLodSettings__10cPS2TexMan);
#ifdef SKIP_ASM
// The course's texture filter settings as read here (descriptive names): a number and L for one view, then for more.
struct tCourseFilter {
    char Unknown00[0x68];
    int Unknown68;
    float Unknown6C;
    int Unknown70;
    float Unknown74;
    int Unknown78;
};

// TEX1's K is -log2 of the number, shifted by L, with four fraction bits.
void cPS2TexMan::UpdateLodSettings()
{
    cGame* game = D_002852F8.Game;
    tCourseFilter* course;
    float bias;
    if (game && (course = *reinterpret_cast<tCourseFilter**>(reinterpret_cast<char*>(game) + 0x24)) != 0 &&
        course->Unknown68) {
        if (game->NumViews == 1) {
            Settings[0].Unknown00 = 0;
            Settings[0].Unknown04 = course->Unknown70;
            bias = -(func_00252420(course->Unknown6C) / 0.6931472f * (1 << Settings[0].Unknown04));
            Settings[0].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
            Settings[1].Unknown00 = 0;
            Settings[1].Unknown04 = course->Unknown70;
            bias = -(func_00252420(course->Unknown6C) / 0.6931472f * (1 << Settings[0].Unknown04));
            Settings[1].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
            Settings[2].Unknown00 = 0;
            Settings[2].Unknown04 = course->Unknown70;
            bias = -(func_00252420(course->Unknown6C) / 0.6931472f * (1 << Settings[2].Unknown04));
            Settings[2].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        } else {
            Settings[0].Unknown00 = 0;
            Settings[0].Unknown04 = course->Unknown78;
            bias = -(func_00252420(course->Unknown74) / 0.6931472f * (1 << Settings[0].Unknown04));
            Settings[0].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
            Settings[1].Unknown00 = 0;
            Settings[1].Unknown04 = course->Unknown78;
            bias = -(func_00252420(course->Unknown74) / 0.6931472f * (1 << Settings[0].Unknown04));
            Settings[1].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
            Settings[2].Unknown00 = 0;
            Settings[2].Unknown04 = course->Unknown78;
            bias = -(func_00252420(course->Unknown74) / 0.6931472f * (1 << Settings[2].Unknown04));
            Settings[2].Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        }
    } else {
        Settings[0].Unknown00 = 1;
        Settings[0].Unknown04 = 0;
        Settings[0].Unknown08 = 0;
        Settings[1].Unknown00 = 1;
        Settings[1].Unknown04 = 0;
        Settings[1].Unknown08 = 0;
        Settings[2].Unknown00 = 1;
        Settings[2].Unknown04 = 0;
        Settings[2].Unknown08 = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Purge()
{
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    MipTextureHigh8 = -1;
    MipTexture8Bit = -1;
    MipTexture32Bit = -1;
    MipAddresses[MIP_8BIT_HIGH] = 0;
    MipAddresses[MIP_8BIT] = 0;
    MipAddresses[MIP_32BIT] = 0;
    if (Slots) {
        Slots = 0;
    }
    if (Textures) {
        delete[] Textures;
        Textures = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", AddTexture__10cPS2TexManPCcUiUiUiiT1T1i14eGMTexLockType);
#ifdef SKIP_ASM
static inline bool isMipCount(int count)
{
    return count < 3;
}

// Which of the three settings pairs and which kind of texture a name gets goes by its first letters.
int cPS2TexMan::AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels,
                           int texelFormat, const char* name, const char* clut, int clutFormat, eGMTexLockType lockType)
{
    ASSERT(mipLevels == 0 || isMipCount(mipLevels));
    int l = 0;
    int k = 0;
    int lcm = 1;
    eGMTexLockType kind = GM_TEXTYPE_WINDOW;
    if (func_0025BF10(name, "bez", 3) == 0 || func_0025BF10(name, "lmap", 4) == 0) {
        kind = GM_TEXTYPE_LOCKED;
        lcm = Settings[2].Unknown00;
        l = Settings[2].Unknown04;
        k = Settings[2].Unknown08;
    } else if (func_0025BF10(name, "obj", 3) == 0) {
        kind = GM_TEXTYPE_DYNAMIC;
        lcm = Settings[0].Unknown00;
        l = Settings[0].Unknown04;
        k = Settings[0].Unknown08;
    } else if (func_0025BF10(name, "plr", 3) == 0) {
        kind = GM_TEXTYPE_LOCKED8H;
        lcm = Settings[1].Unknown00;
        l = Settings[1].Unknown04;
        k = Settings[1].Unknown08;
    }
    ASSERT(lockType != GM_TEXTYPE_WINDOW);
    if (lockType) {
        NumLockedTextures++;
    }
    ASSERT(LoadTextures);
    switch (texelFormat) {
    case 0:
        break;
    case 2:
        break;
    case 1: {
        func_0025C0C8(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 2;
        LoadTextures[NumLoadTextures].Kind = kind;
        LoadTextures[NumLoadTextures].LodLCM = lcm;
        LoadTextures[NumLoadTextures].LodL = l;
        LoadTextures[NumLoadTextures].LodK = k;
        LoadTextures[NumLoadTextures].LockType = lockType;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Size = pages;
        LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 3: {
        func_0025C0C8(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 0;
        LoadTextures[NumLoadTextures].Kind = kind;
        LoadTextures[NumLoadTextures].LodLCM = lcm;
        LoadTextures[NumLoadTextures].LodL = l;
        LoadTextures[NumLoadTextures].LodK = k;
        LoadTextures[NumLoadTextures].LockType = lockType;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Size = pages;
        LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 4:
        if (clutFormat == 1) {
        func_0025C0C8(LoadTextures[NumLoadTextures].Name, name, 8);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 0x13;
        LoadTextures[NumLoadTextures].Kind = kind;
        LoadTextures[NumLoadTextures].LodLCM = lcm;
        LoadTextures[NumLoadTextures].LodL = l;
        LoadTextures[NumLoadTextures].LodK = k;
        LoadTextures[NumLoadTextures].LockType = lockType;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Size = pages;
        LoadTextures[NumLoadTextures].DataMemory = new (name, LoadMemFlags) char[size + 0x7F];
        LoadTextures[NumLoadTextures].Data = reinterpret_cast<char*>(
            (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].DataMemory) + 0x7F) & ~0x7F);
        MEM_copy(LoadTextures[NumLoadTextures].Data, data, size);
            LoadTextures[NumLoadTextures].PaletteMemory = new (name, LoadMemFlags) char[0x47F];
            LoadTextures[NumLoadTextures].Palette = reinterpret_cast<char*>(
                (reinterpret_cast<unsigned int>(LoadTextures[NumLoadTextures].PaletteMemory) + 0x7F) & ~0x7F);
            char* to = LoadTextures[NumLoadTextures].Palette;
            const char* from = clut;
            for (int i = 0; i < 8; i++) {
                MEM_copy(to, from, 0x20);
                MEM_copy(to + 0x20, from + 0x40, 0x20);
                MEM_copy(to + 0x40, from + 0x20, 0x20);
                MEM_copy(to + 0x60, from + 0x60, 0x20);
                from += 0x80;
                to += 0x80;
            }
            NumLoadPalettes++;
        }
        break;
    }
    return NumLoadTextures++;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddLockedFrameTexture__10cPS2TexManiii);
// 91.8%: the format switch is laid out in another order, and the first member stores use other registers
#ifdef SKIP_ASM
// 91.77%: checked against the assembly; the behaviour is the same; register allocation and the order of the branches'
// loads
int cPS2TexMan::AddLockedFrameTexture(int width, int height, int texelFormat)
{
    switch (texelFormat) {
    case 1: {
        func_0025C0C8(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 2;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 2;
        LoadTextures[NumLoadTextures].Kind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].LodLCM = 1;
        LoadTextures[NumLoadTextures].LodL = 0;
        LoadTextures[NumLoadTextures].LodK = 0;
        LoadTextures[NumLoadTextures].Size = 0;
        LoadTextures[NumLoadTextures].LockType = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Size += pages;
        LoadTextures[NumLoadTextures].DataMemory = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    case 3: {
        func_0025C0C8(LoadTextures[NumLoadTextures].Name, "LOCK", 5);
        LoadTextures[NumLoadTextures].Width = width;
        LoadTextures[NumLoadTextures].WidthLog2 = sizeLog2(width);
        LoadTextures[NumLoadTextures].Height = height;
        LoadTextures[NumLoadTextures].HeightLog2 = sizeLog2(height);
        int size = width * height * 4;
        int pages = (size + 0xFF) / 256;
        LoadTextures[NumLoadTextures].TexelFormat = 0;
        LoadTextures[NumLoadTextures].Kind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].LodLCM = 1;
        LoadTextures[NumLoadTextures].LodL = 0;
        LoadTextures[NumLoadTextures].LodK = 0;
        LoadTextures[NumLoadTextures].Size = 0;
        LoadTextures[NumLoadTextures].LockType = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].NumMipLevels = 0;
        LoadTextures[NumLoadTextures].MipKind = GM_TEXTYPE_WINDOW;
        LoadTextures[NumLoadTextures].Size += pages;
        LoadTextures[NumLoadTextures].DataMemory = 0;
        LoadTextures[NumLoadTextures].Data = 0;
        LoadTextures[NumLoadTextures].PaletteMemory = 0;
        LoadTextures[NumLoadTextures].Palette = 0;
        break;
    }
    }
    int id = NumLoadTextures;
    NumLoadTextures = id + 1;
    NumLockedTextures++;
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddFrameTargetPacket__10cPS2TexManiRPUl);
// 39.2%: SSX Tricky's draft, not yet worked on; the packet here differs
#ifdef SKIP_ASM
// 39.22%: checked against the assembly; the behaviour is the same; the entry's fields are read and combined in another
// order, and the frame differs (two saved registers)
void cPS2TexMan::AddFrameTargetPacket(int textureId, unsigned long*& packet)
{
    unsigned long* p = packet;
    tPS2TexEntry* texture = &Textures[textureId];
    tPS2TexBlock* block = &Blocks[texture->Block];
    *p++ = 0x10000005;
    p[1] = 0x1300000000000000;
    p[2] = 0x5000000400000000;
    p[3] = 0x1000000000008003;
    p[4] = 0xE;
    p[5] = static_cast<long>(block->Address >> 5) | (static_cast<long>(texture->Width >> 6) << 16) |
           (static_cast<long>(texture->TexelFormat) << 24);
    p[6] = 0x4C;
    p[7] = (static_cast<long>(texture->Width - 1) << 16) | (static_cast<long>(texture->Height - 1) << 48);
    p[8] = 0x40;
    p[9] = (0x800 - (texture->Width >> 1) << 4) | (static_cast<long>(0x800 - (texture->Height >> 1) << 4) << 32);
    p[10] = 0x18;
    p[0] = 0;
    packet = p + 11;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClearPacket__10cPS2TexManiRC5tARGBRPUl);
// 59.5%: SSX Tricky's draft, not yet worked on; the packet here differs
#ifdef SKIP_ASM
// 59.45%: checked against the assembly; the behaviour is the same; register allocation and the order the packet words
// are built and stored
void cPS2TexMan::AddClearPacket(int textureId, const tARGB& colour, unsigned long*& packet)
{
    unsigned long* p = packet;
    tPS2TexEntry* texture = &Textures[textureId];
    union {
        float f;
        int i;
    } q;
    *p++ = 0x10000006;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000500000000;
    p[3] = 0x4400000000000001;
    p[4] = 0x5510;
    p[5] = 0x10E;
    int r = EA::Math::floatToInt(colour.R * 128.0f);
    q.f = 1.0f;
    int b = EA::Math::floatToInt(colour.B * 128.0f);
    int g = EA::Math::floatToInt(colour.G * 128.0f);
    int a = EA::Math::floatToInt(colour.A * 128.0f);
    p[6] = static_cast<unsigned long>(r) | (static_cast<unsigned long>(g) << 8) |
           (static_cast<unsigned long>(b) << 16) | (static_cast<unsigned long>(a) << 24) |
                   (static_cast<unsigned long>(q.i) << 32);
    p[7] = static_cast<unsigned long>((0x800 - (texture->Width >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - (texture->Height >> 1)) << 4) << 16) | 0x100000000;
    p[8] = static_cast<unsigned long>(((texture->Width >> 1) + 0x801) << 4) |
           (static_cast<unsigned long>(((texture->Height >> 1) + 0x801) << 4) << 16) | 0x100000000;
    p[9] = 0x1000000000008001;
    p[10] = 0xE;
    p[11] = 1 | (static_cast<unsigned long>(texture->Width - 2) << 16) | (static_cast<unsigned long>(1) << 32) |
            (static_cast<unsigned long>(texture->Height - 2) << 48);
    p[12] = 0x40;
    packet = p + 13;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetNewTextureData__10cPS2TexManPCcT1i);
// 95.7%: retail saves the clut argument and loads the format constant earlier
#ifdef SKIP_ASM
// 95.72%: checked against the assembly; the behaviour is the same; where the source pointer is copied to a saved
// register
void cPS2TexMan::SetNewTextureData(const char* data, const char* clut, int textureId)
{
    ASSERT(clut != 0);
    ASSERT(LoadTextures == 0);
    ASSERT(textureId < NumTextures);
    ASSERT(Textures[textureId].Kind);
    int bytes;
    switch (Textures[textureId].TexelFormat) {
    case 0:
        bytes = 4;
        break;
    case 2:
        bytes = 2;
        break;
    case 19:
        bytes = 1;
        break;
    default:
        bytes = 0;
        break;
    }
    MEM_copy(Textures[textureId].Data, data, Textures[textureId].Width * Textures[textureId].Height * bytes);
    if (BoundTexture1 == textureId) {
        BoundTexture1 = -1;
    }
    if (Blocks) {
        int block = Textures[textureId].Block;
        if (block > 0) {
            Blocks[block].Texture = -1;
            Textures[textureId].Block = -1;
        }
    }
    if (Textures[textureId].TexelFormat == 19) {
        const char* src = clut;
        char* dst = Textures[textureId].Palette;
        for (int n = 7; n >= 0; n--) {
            MEM_copy(dst, src, 0x20);
            MEM_copy(dst + 0x20, src + 0x40, 0x20);
            MEM_copy(dst + 0x40, src + 0x20, 0x20);
            MEM_copy(dst + 0x60, src + 0x60, 0x20);
            src += 0x80;
            dst += 0x80;
        }
        if (Slots) {
            if (Textures[textureId].Slot >= 0) {
                Slots[Textures[textureId].Slot].Texture = -1;
                Textures[textureId].Slot = -1;
            }
        }
    }
}
#endif

extern char gTexPoolMemory[0x2000];      // room for the block sizes and the blocks
extern tPS2TexSlot gTexSlotList[64]; // the slot list

INCLUDE_ASM("render/bxps2tex", layOutMemory__10cPS2TexManiiii);
#ifdef SKIP_ASM
// 95.3%: differing rows checked against the assembly; the behaviour is the same; register allocation, stack slots, an empty counting
// loop retail keeps, and a repeated tail in the last switch; agrees with retail when run (278 trials, 80% covered).
// Descriptive name.
static inline bool testFlag(int flags, int flag)
{
    return flags & flag;
}

// Descriptive name: one line per bucket on the debug output.
static inline void printBuckets(const tPS2TexBucket* buckets, int count)
{
    for (int i = 0; i < count; i++) {
        debug_printf("Size =%d, lock img = %d, lock img 8H = %d, lock frame = %d, Is8bpp = %d, Is8h = %d, No8h = %d, Count = %d Allocated = %d\n",
                      buckets[i].Size, buckets[i].Flags & 1, testFlag(buckets[i].Flags, 2),
                      testFlag(buckets[i].Flags, 4), testFlag(buckets[i].Flags, 8), testFlag(buckets[i].Flags, 0x10),
                      testFlag(buckets[i].Flags, 0x20),
                      buckets[i].NumTextures, buckets[i].NumBlocks);
    }
}
#endif

#ifdef SKIP_ASM
// 95%: induction registers and the loads kept from a few dead tests differ (one lw each of 0x20 and 0x24); the
// first |= 2 of the bucket flags is folded here.
// behaviour_diff: the folded |= 2 (the flags are zero there, so ours stores 2), retail's empty count-down over the new
// array of blocks (its constructor does nothing), a reload of Unknown50 in ours and two induction variables more.
// Divides the GS memory from a, b blocks long, up among the textures, and uploads the locked ones. c is the start of
// the 32 bit buffers whose high 8 bits hold 8 bit textures and d their size.
void cPS2TexMan::layOutMemory(int a, int b, int c, int d)
{
    if (LoadTextures) {
        ASSERT(NumTextures <= NumLoadTextures);
        NumTextures = NumLoadTextures;
        NumPalettes = NumLoadPalettes;
        MEM_copy(Textures, LoadTextures, NumLoadTextures * sizeof(tPS2TexEntry));
        if (LoadTextures) {
            delete[] LoadTextures;
        }
        LoadTextures = 0;
        NumLoadTextures = 0;
        NumLoadPalettes = 0;
    }
    if (NumTextures == 0) {
        return;
    }
    if (D_002852F8.Game == 0) {
        MipTextureHigh8 = -1;
        MipTexture8Bit = -1;
        MipTexture32Bit = -1;
        MipAddresses[MIP_8BIT_HIGH] = 0;
        MipAddresses[MIP_8BIT] = 0;
        MipAddresses[MIP_32BIT] = 0;
    }
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    int available;
    int blockAddress;
    tPS2TexBucket* buckets = new ("Buckets", 0x10) tPS2TexBucket[NumTextures];
    int numBuckets = 0;
    int used = 0;
    int slotSize = NumPalettes * 4;
    if (NumPalettes < 64) {
        NumSlots = NumPalettes;
    } else {
        NumSlots = 64;
        slotSize = NumSlots * 4;
    }
    available = b - slotSize;
    // The slot list takes the start of the memory, the blocks follow it.
    blockAddress = a + slotSize;
    debug_printf("uploading textures\n");

    // One bucket per texture size and set of flags, smallest size first.
    for (int i = 0; i < NumTextures; i++) {
        Textures[i].Block = -1;
        Textures[i].Slot = -1;
        Textures[i].Priority = 0.0f;
        used += Textures[i].Size;
        int j = 0;
        while (1) {
            if (Textures[i].Size < buckets[j].Size || j == numBuckets) {
                MEM_move(&buckets[j + 1], &buckets[j], (numBuckets - j) * sizeof(tPS2TexBucket));
                buckets[j].Size = Textures[i].Size;
                buckets[j].Flags = 0;
                if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
                    buckets[j].Flags = 0x21;
                } else if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
                    buckets[j].Flags = BUCKET_TARGET;
                } else if (Textures[i].LockType == GM_TEXTYPE_LOCKED8H) {
                    ASSERT(Textures[i].TexelFormat == 0x13);
                    buckets[j].Flags |= BUCKET_LOCKED_HIGH8;
                }
                if (Textures[i].TexelFormat == 0x13) {
                    buckets[j].Flags |= BUCKET_8BIT;
                }
                if (Textures[i].TexelFormat == 0x1B) {
                    Textures[i].TexelFormat = 0x13;
                    buckets[j].Flags |= BUCKET_8BIT;
                }
                if (Textures[i].Kind == GM_TEXTYPE_LOCKED8H) {
                    buckets[j].Flags |= BUCKET_RIDER;
                }
                buckets[j].NumBlocks = buckets[j].NumTextures = 1;
                numBuckets++;
                break;
            } else {
                int flags = 0;
                if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
                    flags = 0x21;
                } else if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
                    flags = BUCKET_TARGET;
                } else if (Textures[i].LockType == GM_TEXTYPE_LOCKED8H) {
                    ASSERT(Textures[i].TexelFormat == 0x13);
                    flags = BUCKET_LOCKED_HIGH8;
                }
                if (Textures[i].TexelFormat == 0x13) {
                    flags |= BUCKET_8BIT;
                }
                if (Textures[i].TexelFormat == 0x1B) {
                    Textures[i].TexelFormat = 0x13;
                    flags |= BUCKET_8BIT;
                }
                if (Textures[i].Kind == GM_TEXTYPE_LOCKED8H) {
                    flags |= BUCKET_RIDER;
                }
                if (Textures[i].Size == buckets[j].Size && flags == buckets[j].Flags) {
                    buckets[j].NumTextures++;
                    buckets[j].NumBlocks++;
                    break;
                }
            }
            j++;
        }
    }

    ASSERT(numBuckets == 0 || buckets[numBuckets - 1].Size <= available);
    debug_printf("RAW BUCKET INFO\n");
    printBuckets(buckets, numBuckets);

    // The high 8 bits of 32 bit buffers hold 8 bit textures: the locked ones first, then whole buckets, then parts.
    if (d) {
        int left = static_cast<unsigned int>(d) / 4;
        int high8 = left;
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & 0x3A) == 0xA) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= BUCKET_IN_HIGH8;
                    debug_printf("Assigning locked high8 to high8 area\n");
                }
            }
        }
        for (int i = 0; i < numBuckets; i++) {
            if ((buckets[i].Flags & 0x38) == BUCKET_8BIT) {
                int size = buckets[i].NumTextures * buckets[i].Size;
                if (size < left) {
                    left -= size;
                    buckets[i].Flags |= BUCKET_IN_HIGH8;
                }
            }
        }
        for (int i = 0; i < numBuckets && left; i++) {
            if ((buckets[i].Flags & 0x38) == BUCKET_8BIT) {
                int count = left / buckets[i].Size;
                int size = count * buckets[i].Size;
                if (count > 0) {
                    left -= size;
                    buckets[numBuckets] = buckets[i];
                    buckets[numBuckets].NumTextures = count;
                    buckets[numBuckets].NumBlocks = count;
                    buckets[numBuckets].Flags |= BUCKET_IN_HIGH8;
                    numBuckets++;
                    buckets[i].NumTextures -= count;
                    buckets[i].NumBlocks -= count;
                }
            }
        }
        left = high8 - left;
        used -= left;
    }

    // Takes blocks away until they fit, each time where the textures that share blocks stay the fewest.
    while (used > available) {
        int best = -1;
        float bestShare = 0.0f;
        int last = numBuckets - (buckets[numBuckets - 1].NumBlocks == 1);
        for (int i = 0; i < last; i++) {
            if (buckets[i].NumBlocks > 1 && !(buckets[i].Flags & 0x17)) {
                int missing = 0;
                float share = 0.0f;
                for (int j = 0; j < numBuckets; j++) {
                    int blocks = buckets[j].NumBlocks - (i == j);
                    missing += buckets[j].NumTextures - blocks;
                    if (blocks) {
                        share += static_cast<float>(missing) / static_cast<float>(blocks);
                    }
                }
                if (best < 0 || share < bestShare) {
                    best = i;
                    bestShare = share;
                }
            }
        }
        buckets[best].NumBlocks--;
        used -= buckets[best].Size;
    }

    // Gives blocks back while there is room.
    bool done;
    do {
        done = true;
        for (int i = 0; i < numBuckets && buckets[i].Size < available - used; i++) {
            if (buckets[i].NumBlocks < buckets[i].NumTextures) {
                buckets[i].NumBlocks++;
                used += buckets[i].Size;
                done = false;
            }
        }
    } while (!done);

    // Moves the special buckets to the front.
    int numSpecial = 0;
    for (int i = 0; i < numBuckets; i++) {
        if (buckets[i].Flags & 0x17) {
            if (i > 0 && numSpecial < i) {
                tPS2TexBucket bucket = buckets[i];
                MEM_move(&buckets[1], &buckets[0], i * sizeof(tPS2TexBucket));
                buckets[0] = bucket;
            }
            numSpecial++;
        }
    }
    NumFixedBlockSizes = numSpecial;
    debug_printf("SLOT BUCKET INFO\n");
    printBuckets(buckets, numBuckets);
    NumBlocks = 0;
    int i;
    int j;
    for (i = 0; i < numBuckets; i++) {
        NumBlocks += buckets[i].NumBlocks;
    }

    // Lays out the block sizes and, behind them, the blocks.
    ASSERT(static_cast<int>(numBuckets * sizeof(tPS2TexBlockSize) + NumBlocks * sizeof(tPS2TexBlock)) <= 0x2000);
    char* memory = gTexPoolMemory;
    BlockMemory = reinterpret_cast<int>(memory);
    BlockSizes = reinterpret_cast<tPS2TexBlockSize*>(memory);
    NumBlockSizes = numBuckets;
    memory += numBuckets * sizeof(tPS2TexBlockSize);
    Blocks = reinterpret_cast<tPS2TexBlock*>(memory);
    int index = 0;
    for (i = 0; i < NumBlockSizes; i++) {
        BlockSizes[i].Size = buckets[i].Size;
        BlockSizes[i].Count = buckets[i].NumBlocks;
        BlockSizes[i].Flags = 0;
        if (buckets[i].Flags & BUCKET_IN_HIGH8) {
            BlockSizes[i].Flags = 2;
        }
        if (buckets[i].Flags & BUCKET_LOCKED) {
            BlockSizes[i].Flags |= 4;
        } else if (buckets[i].Flags & BUCKET_LOCKED_HIGH8) {
            BlockSizes[i].Flags |= 8;
        } else if (buckets[i].Flags & BUCKET_TARGET) {
            BlockSizes[i].Flags |= 0x10;
        }
        BlockSizes[i].Unknown10 = BlockSizes[i].Unknown0C = BlockSizes[i].First = &Blocks[index];
        tPS2TexBlock* first = BlockSizes[i].First;
        for (j = 0; j < BlockSizes[i].Count; j++) {
            first[j].Address = -1;
            first[j].Texture = -1;
            first[j].Index = index++;
            if (j == 0) {
                first[0].Previous = 0;
            } else {
                first[j].Previous = &first[j - 1];
            }
            if (j == BlockSizes[i].Count - 1) {
                first[j].Next = 0;
            } else {
                first[j].Next = &first[j + 1];
            }
        }
    }

    // Gives the blocks their addresses.
    int address = c;
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & 2) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size * 4;
            }
        }
    }
    address = blockAddress;
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & 0x10) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if (BlockSizes[i].Flags & 4) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if (!(BlockSizes[i].Flags & 0x1E)) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                block->Address = address;
                address += BlockSizes[i].Size;
            }
        }
    }

    while (!D_002913B0.isRenderThreadIdle()) {
    }

    // Uploads the locked textures, and as many of the others as fit into the high 8 bits.
    int numLocked = NumLockedTextures;
    for (i = 0; i < NumBlockSizes; i++) {
        if ((BlockSizes[i].Flags & 0xA) == 0xA) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Size == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == 0x13 && Textures[j].LockType == GM_TEXTYPE_LOCKED8H) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = 0x1B;
                        UploadImage(j, block->Address);
                        numLocked--;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < NumBlockSizes; i++) {
        if ((BlockSizes[i].Flags & 0xA) == 2) {
            for (tPS2TexBlock* block = BlockSizes[i].First; block; block = block->Next) {
                for (j = 0; j < NumTextures; j++) {
                    if (Textures[j].Block < 0 && Textures[j].Size == BlockSizes[i].Size &&
                        Textures[j].TexelFormat == 0x13 && Textures[j].LockType == GM_TEXTYPE_DYNAMIC &&
                        Textures[j].Kind != GM_TEXTYPE_LOCKED8H) {
                        block->Texture = j;
                        Textures[j].Block = block->Index;
                        Textures[j].TexelFormat = 0x1B;
                        UploadImage(j, block->Address);
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < NumTextures && numLocked; i++) {
        if (Textures[i].LockType == GM_TEXTYPE_WINDOW) {
            bool found = false;
            for (j = 0; j < NumBlockSizes && !found; j++) {
                if ((BlockSizes[j].Flags & 0x10) && BlockSizes[j].Size == Textures[i].Size) {
                    for (tPS2TexBlock* block = BlockSizes[j].First; block; block = block->Next) {
                        if (block->Texture < 0) {
                            block->Texture = i;
                            Textures[i].Block = block->Index;
                            found = true;
                            break;
                        }
                    }
                }
            }
            numLocked--;
        }
        if (Textures[i].LockType == GM_TEXTYPE_LOCKED) {
            bool found = false;
            for (j = 0; j < NumBlockSizes && !found; j++) {
                if ((BlockSizes[j].Flags & 4) && BlockSizes[j].Size == Textures[i].Size) {
                    for (tPS2TexBlock* block = BlockSizes[j].First; block; block = block->Next) {
                        if (block->Texture < 0) {
                            block->Texture = i;
                            Textures[i].Block = block->Index;
                            found = true;
                            UploadImage(i, block->Address);
                            break;
                        }
                    }
                }
            }
            numLocked--;
        }
    }

    ASSERT(NumSlots <= 64);
    Slots = gTexSlotList;
    address = a;
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Address = address;
        Slots[i].Size = 4;
        Slots[i].Texture = -1;
        address += 4;
    }
    UpdateLodSettings();
    for (int i = 0; i < NumTextures; i++) {
        switch (Textures[i].Kind) {
        case 0:
        case 2:
            Textures[i].LodLCM = Settings[0].Unknown00;
            Textures[i].LodL = Settings[0].Unknown04;
            Textures[i].LodK = Settings[0].Unknown08;
            break;
        case 1:
            Textures[i].LodLCM = Settings[2].Unknown00;
            Textures[i].LodL = Settings[2].Unknown04;
            Textures[i].LodK = Settings[2].Unknown08;
            break;
        case 3:
            Textures[i].LodLCM = 1;
            Textures[i].LodK = 0;
            break;
        }
    }
    if (D_002852F8.Game) {
        if (MipTextureHigh8 >= 0) {
            tPS2TexEntry* texture = &Textures[MipTextureHigh8];
            tPS2TexBlock* block = &Blocks[texture->Block];
            ASSERT(block->Texture == MipTextureHigh8);
            ASSERT(texture->TexelFormat == 0x1B);
            int width = texture->Width >> 6;
            MipAddresses[0] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (MipTexture8Bit >= 0) {
            tPS2TexEntry* texture = &Textures[MipTexture8Bit];
            tPS2TexBlock* block = &Blocks[texture->Block];
            ASSERT(block->Texture == MipTexture8Bit);
            ASSERT(texture->TexelFormat == 0x13);
            int width = texture->Width >> 6;
            MipAddresses[1] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        if (MipTexture32Bit >= 0) {
            tPS2TexEntry* texture = &Textures[MipTexture32Bit];
            tPS2TexBlock* block = &Blocks[texture->Block];
            int width = texture->Width >> 6;
            MipAddresses[2] = block->Address | static_cast<long>(width > 0 ? width : 1) << 14;
        }
        for (int i = 0; i < NumTextures; i++) {
            switch (Textures[i].Kind) {
            case 0:
            case 2:
                Textures[i].NumMipLevels = 1;
                switch (Textures[i].TexelFormat) {
                case 0x13:
                    Textures[i].MipKind = GM_TEXTYPE_LOCKED;
                    break;
                case 0x1B:
                    Textures[i].MipKind = GM_TEXTYPE_DYNAMIC;
                    break;
                }
                break;
            case 1:
                Textures[i].NumMipLevels = 1;
                switch (Textures[i].TexelFormat) {
                case 0x13:
                    Textures[i].MipKind = GM_TEXTYPE_LOCKED;
                    break;
                case 0:
                    Textures[i].MipKind = GM_TEXTYPE_LOCKED8H;
                    break;
                case 0x1B:
                    Textures[i].MipKind = GM_TEXTYPE_DYNAMIC;
                    break;
                }
                break;
            case 3:
                Textures[i].NumMipLevels = 0;
                break;
            }
        }
    }
    if (buckets) {
        delete[] buckets;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", UpdateTextures__10cPS2TexMan);
#ifdef SKIP_ASM
// Lets the wanted values of the textures decay.
void cPS2TexMan::UpdateTextures()
{
    for (int i = 0; i < NumTextures; i++) {
        Textures[i].Priority = Textures[i].Priority * 0.8f;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", beginLoad__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::beginLoad(int flags)
{
    ASSERT(!LoadTextures);
    NumLoadTextures = 0;
    NumLoadPalettes = 0;
    NumLockedTextures = 0;
    LoadTextures = new ("mLoadTexNodes", flags ^ 0x10) tPS2TexEntry[2000];
    LoadMemFlags = flags;
}
#endif

INCLUDE_ASM("render/bxps2tex", freeTextures__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::freeTextures()
{
    for (int i = 0; i < NumTextures; i++) {
        if (Textures[i].DataMemory) {
            delete[] Textures[i].DataMemory;
            Textures[i].DataMemory = 0;
        }
        if (Textures[i].PaletteMemory) {
            delete[] Textures[i].PaletteMemory;
            Textures[i].PaletteMemory = 0;
        }
    }
    NumTextures = 0;
    NumPalettes = 0;
    if (NumBlockSizes) {
        BlockMemory = 0;
        BlockSizes = 0;
        Blocks = 0;
        NumBlockSizes = 0;
        NumBlocks = 0;
    }
    if (Slots) {
        Slots = 0;
    }
    NumSlots = 0;
    BoundTexture1 = -1;
    BoundTexture2 = -1;
    Slots = 0;
}
#endif

INCLUDE_ASM("render/bxps2tex", EvictBlock__10cPS2TexManii);
#ifdef SKIP_ASM
int cPS2TexMan::EvictBlock(int size, int skip)
{
    int best = -1;
    float bestPriority = 0.0f;
    for (int i = NumFixedBlockSizes; i < NumBlockSizes; i++) {
        tPS2TexBlockSize* blockSize = &BlockSizes[i];
        if (blockSize->Size == size || (blockSize->Size > size && blockSize->Count >= 2)) {
            for (tPS2TexBlock* block = blockSize->First; block; block = block->Next) {
                if (block->Texture < 0) {
                    return block->Index;
                }
                float priority = Textures[block->Texture].Priority * BlockSizes[i].Size;
                if (best < 0 || priority < bestPriority) {
                    if (block->Index != skip) {
                        best = block->Index;
                        bestPriority = priority;
                    }
                }
            }
        }
    }
    Textures[Blocks[best].Texture].Block = -1;
    Blocks[best].Texture = -1;
    return best;
}
#endif

INCLUDE_ASM("render/bxps2tex", EvictSlot__10cPS2TexMani);
#ifdef SKIP_ASM
int cPS2TexMan::EvictSlot(int skip)
{
    int best = -1;
    float bestPriority = 0.0f;
    for (int i = 0; i < NumSlots; i++) {
        int texture = Slots[i].Texture;
        if (texture < 0) {
            return i;
        }
        if (i != skip) {
            float priority = Textures[texture].Priority;
            if (best < 0 || priority < bestPriority) {
                bestPriority = priority;
                best = i;
            }
        }
    }
    Textures[Slots[best].Texture].Slot = -1;
    Slots[best].Texture = -1;
    return best;
}
#endif

INCLUDE_ASM("render/bxps2tex", EnsureResident__10cPS2TexManiiRPUl);
// 98.1%: the order of the last mipmap register writes
#ifdef SKIP_ASM
// 98.10%: checked against the assembly; the behaviour is the same; the order of the last two stores and a dead
// constant load
int cPS2TexMan::EnsureResident(int textureId, int slot, unsigned long*& packet)
{
    tPS2TexEntry* texture = &Textures[textureId];
    texture->Priority += 1.0f;
    int otherBlock;
    int otherSlot;
    if (slot == 1) {
        if (textureId == BoundTexture1) {
            return 0;
        }
        BoundTexture1 = textureId;
        if (BoundTexture2 >= 0) {
            otherBlock = Textures[BoundTexture2].Block;
            otherSlot = Textures[BoundTexture2].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    } else {
        if (textureId == BoundTexture2) {
            return 0;
        }
        BoundTexture2 = textureId;
        if (BoundTexture1 >= 0) {
            otherBlock = Textures[BoundTexture1].Block;
            otherSlot = Textures[BoundTexture1].Slot;
        } else {
            otherBlock = -1;
            otherSlot = -1;
        }
    }
    unsigned long* p = packet;
    *p++ = 0x10000001;
    p[0] = 0;
    p[1] = 0x1100000000000000;
    p[2] = 0;
    packet = p + 3;
    int result = 1;
    if (texture->Block < 0) {
        result = 2;
        texture->Block = EvictBlock(texture->Size, otherBlock);
        Blocks[texture->Block].Texture = textureId;
        AddUploadPacket(textureId, packet, Blocks[texture->Block].Address);
    }
    int palette;
    switch (texture->TexelFormat) {
    case 0x13:
    case 0x1B:
        if (texture->Slot < 0) {
            texture->Slot = EvictSlot(otherSlot);
            Slots[texture->Slot].Texture = textureId;
            AddClutUploadPacket(textureId, packet, Slots[texture->Slot].Address);
        }
        palette = Slots[texture->Slot].Address;
        break;
    default:
        palette = 0;
        break;
    }
    if (texture->NumMipLevels) {
        unsigned long* p = packet;
        *p++ = 0x10000005;
        p[0] = 0;
        p[1] = 0x1100000000000000;
        p[2] = 0x5000000400000000;
        p[3] = 0x1000000000008003;
        p[4] = 0xE;
        packet = p + 5;
    } else {
        unsigned long* p = packet;
        *p++ = 0x10000004;
        p[0] = 0;
        p[1] = 0x1100000000000000;
        p[2] = 0x5000000300000000;
        p[3] = 0x1000000000008002;
        p[4] = 0xE;
        packet = p + 5;
    }
    unsigned long tex0;
    unsigned long tex1;
    unsigned long miptbp;
    if (slot == 1) {
        tex0 = 6;
        tex1 = 0x14;
        miptbp = 0x34;
    } else {
        tex0 = 7;
        tex1 = 0x15;
        miptbp = 0x35;
    }
    int width = texture->Width;
    if (width < 64) {
        width = 64;
    }
    unsigned long* q = packet;
    *q++ = texture->LodLCM | (static_cast<unsigned long>(texture->NumMipLevels) << 2) |
            (static_cast<unsigned long>(1) << 5) | (static_cast<unsigned long>(5) << 6) |
            (static_cast<unsigned long>(texture->LodL) << 19) |
            (static_cast<unsigned long>(texture->LodK) << 32);
    q[0] = tex1;
    q[1] = Blocks[texture->Block].Address | (static_cast<unsigned long>(width / 64) << 14) |
            (static_cast<unsigned long>(texture->TexelFormat) << 20) |
            (static_cast<unsigned long>(texture->WidthLog2) << 26) |
            (static_cast<unsigned long>(texture->HeightLog2) << 30) | (static_cast<unsigned long>(1) << 34) |
            (static_cast<unsigned long>(palette) << 37) | (static_cast<unsigned long>(1) << 61);
    q[2] = tex0;
    packet = q + 3;
    if (texture->NumMipLevels) {
        q[3] = MipAddresses[texture->MipKind];
        packet = q + 5;
        q[4] = miptbp;
    }
    return result;
}
#endif

// Descriptive name: a doubleword of the scratchpad (0x70000000), where retail builds the packet.
static inline unsigned long& scratchpad(int offset)
{
    return *reinterpret_cast<unsigned long*>(0x70000000 + offset);
}

INCLUDE_ASM("render/bxps2tex", UploadImage__10cPS2TexManii);
// 85.6%: registers; the row block count is worked out before the assertion's division here
#ifdef SKIP_ASM
// 85.55%: checked against the assembly; the behaviour is the same; register allocation and instruction order
void cPS2TexMan::UploadImage(int textureId, int address)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int bytes;
    switch (texture->TexelFormat) {
    case 0:
    case 1:
        bytes = 4;
        break;
    case 2:
        bytes = 2;
        break;
    case 19:
    case 27:
        bytes = 1;
        break;
    default:
        bytes = 0;
        break;
    }
    int width = texture->Width;
    int height = texture->Height;
    unsigned long format = texture->TexelFormat;
    int rowBlocks = (width >> 6) > 0 ? (width >> 6) : 1;
    ASSERT(height <= 0x7FFF0 / (width * bytes));
    int quadwords = (width * bytes * height) >> 4;
    unsigned long bitblt = (format << 24) | ((format << 56) | ((static_cast<unsigned long>(rowBlocks) << 48) |
            (static_cast<unsigned long>(address) << 32)));
    unsigned long ref = (quadwords | 0x30000000) |
            (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    scratchpad(0x0) = 0x10000006;
    scratchpad(0x8) = 0;
    scratchpad(0x10) = 0x1000000000000004;
    scratchpad(0x18) = 0xE;
    scratchpad(0x20) = bitblt;
    scratchpad(0x28) = 0x50;
    scratchpad(0x30) = 0;
    scratchpad(0x38) = 0x51;
    scratchpad(0x40) = width | (static_cast<unsigned long>(height) << 32);
    scratchpad(0x48) = 0x52;
    scratchpad(0x50) = 0;
    scratchpad(0x58) = 0x53;
    scratchpad(0x60) = quadwords | 0x800000000000000;
    scratchpad(0x68) = 0;
    scratchpad(0x70) = ref;
    scratchpad(0x78) = 0;
    scratchpad(0x80) = 0x70000002;
    scratchpad(0x88) = 0;
    scratchpad(0x90) = 0x1000000000008001;
    scratchpad(0x98) = 0xE;
    scratchpad(0xA0) = 0;
    scratchpad(0xA8) = 0x3F;
    FlushCache(0);
    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/bxps2tex", AddUploadPacket__10cPS2TexManiRPUli);
// 64.1%: SSX Tricky's draft, not yet worked on
#ifdef SKIP_ASM
// 66.69%: checked against the assembly; the behaviour is the same; register allocation and where the entry's fields
// are loaded
void cPS2TexMan::AddUploadPacket(int textureId, unsigned long*& packet, int value)
{
    tPS2TexEntry* texture = &Textures[textureId];
    int format = texture->TexelFormat;
    int width = texture->Width;
    int height = texture->Height;
    int bytes;
    switch (format) {
    case 0:
    case 1:
        bytes = 4;
        break;
    case 2:
        bytes = 2;
        break;
    case 19:
        bytes = 1;
        break;
    default:
        bytes = 0;
        break;
    }
    int rowBlocks = width >> 6;
    if (rowBlocks <= 0) {
        rowBlocks = 1;
    }
    unsigned long* p = packet;
    *p++ = 0x10000001;
    int quadwords = (width * bytes * height) >> 4;
    p[0] = 0;
    p[1] = 0;
    p[2] = static_cast<unsigned long>(static_cast<unsigned int>(quadwords + 6) | 0x50000000) << 32;
    p[3] = 0x10000006;
    p[4] = 0;
    p[5] = 0x1000000000000004;
    p[6] = 0xE;
    p[7] = (static_cast<unsigned long>(format) << 24) | ((static_cast<unsigned long>(format) << 56) |
            ((static_cast<unsigned long>(rowBlocks) << 48) | (static_cast<unsigned long>(value) << 32)));
    p[8] = 0x50;
    p[9] = 0;
    p[10] = 0x51;
    p[11] = width | (static_cast<unsigned long>(height) << 32);
    p[12] = 0x52;
    p[13] = 0;
    p[14] = 0x53;
    p[15] = quadwords | 0x800000000000000;
    p[16] = 0;
    p[17] = (quadwords | 0x30000000) | (static_cast<unsigned long>(reinterpret_cast<int>(texture->Data)) << 32);
    p[18] = 0;
    p[19] = 0x10000003;
    p[20] = 0;
    p[21] = 0;
    p[22] = 0x5000000200000000;
    p[23] = 0x1000000000008001;
    p[24] = 0xE;
    p[25] = 0;
    p[26] = 0x3F;
    packet = p + 27;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClutUploadPacket__10cPS2TexManiRPUli);
#ifdef SKIP_ASM
void cPS2TexMan::AddClutUploadPacket(int textureId, unsigned long*& packet, int value)
{
    unsigned long* p = packet;
    *p++ = 0x10000007;
    p[2] = 0x5000004800000000;
    p[3] = 0x1000000000000004;
    p[4] = 0xE;
    p[5] = (static_cast<unsigned long>(value) << 32) | 0x1000000000000;
    p[6] = 0x50;
    p[8] = 0x51;
    p[9] = 0x1000000010;
    p[10] = 0x52;
    p[12] = 0x53;
    p[13] = 0x800000000000040;
    p[0] = 0;
    p[1] = 0;
    p[7] = 0;
    p[11] = 0;
    p[14] = 0;
    p[15] = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(Textures[textureId].Palette)) << 32) |
            0x30000040;
    p[16] = 0;
    p[17] = 0x10000002;
    p[18] = 0;
    p[19] = 0x1000000000008001;
    p[20] = 0xE;
    p[21] = 0;
    p[22] = 0x3F;
    packet = p + 23;
}
#endif

INCLUDE_ASM("render/bxps2tex", Init__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Init()
{
    NumTexStates = 0;
    TexStates = new ("Texture State Pool", 0) tTexStateNode[0x800];
    NumDrawStates = 0;
    DrawStates = new ("Draw State Pool", 0) tDrawStateNode[0x1000];
    Clear();
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Purge()
{
    if (TexStates) {
        delete[] TexStates;
    }
    if (DrawStates) {
        delete[] DrawStates;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", Clear__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::Clear()
{
    NumTexStates = 0;
    NumDrawStates = 0;
    ClearBuckets();
    NumSorted = 0;
    CurrentTextureA = -1;
    CurrentTextureB = -1;
    CurrentTexStateValid = false;
    CurrentStateValid = false;
    CurrentDrawState = 0;
    SetDefaultState(&Current);
    NumViewStates = 0;
    CurrentUnknown1C = -1;
    NumWindows = 0;
    CurrentUnknown20 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetDefaultState__16cPS2DrawStateManP12tRenderState);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetDefaultState(tRenderState* state)
{
    state->AlphaSort = 0;
    state->AlphaSortKey = 0;
    state->DrawLayer = 3;
    state->Shader = 0;
    state->Program = 0;
    state->TextureClamp1 = 0;
    state->BlendMode1 = 0;
    state->DepthMask1 = 0;
    state->DepthTest1 = 1;
    state->AlphaTest1 = 2;
    state->AlphaReference1 = 0.1f;
    state->TextureClamp2 = 0;
    state->BlendMode2 = 0;
    state->DepthMask2 = 0;
    state->DepthTest2 = 1;
    state->AlphaTest2 = 2;
    state->AlphaReference2 = 0.1f;
}
#endif

INCLUDE_ASM("render/bxps2tex", ClearBuckets__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::ClearBuckets()
{
    for (int i = 127; i >= 0; i--) {
        Buckets[i] = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SortDrawStates__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SortDrawStates()
{
    func_0023BD40(NumSorted, SortKeys, SortTemp);
    for (int i = 0; i < NumSorted; i++) {
        int index = SortKeys[i] >> 16;
        SortKeys[i] = (index << 16) | (static_cast<unsigned int>(Sorted[index]->SortKey) >> 16);
    }
    func_0023BD40(NumSorted, SortKeys, SortTemp);
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectTexState__16cPS2DrawStateMan);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SelectTexState()
{
    ASSERT(CurrentTextureA >= -1 && CurrentTextureA < D_002913B0.TexMan->NumTextures);
    ASSERT(CurrentTextureB >= -1 && CurrentTextureB < D_002913B0.TexMan->NumTextures);
    int key = CurrentTextureA > -1 ? CurrentTextureA : 0;
    int bucket = key % 128;
    tTexStateNode* first = Buckets[bucket];
    for (tTexStateNode* node = first; node != 0; node = node->Next) {
        if (hasTextures(node, CurrentTextureA, CurrentTextureB)) {
            CurrentTexState = node;
            CurrentTexStateValid = true;
            CurrentStateValid = false;
            return;
        }
    }
    ASSERT(NumTexStates < 0x800);
    tTexStateNode* added = &TexStates[NumTexStates++];
    added->Next = first;
    Buckets[bucket] = added;
    added->TextureA = CurrentTextureA;
    added->TextureB = CurrentTextureB;
    added->DrawStates = 0;
    CurrentTexState = added;
    CurrentTexStateValid = true;
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectDrawState__16cPS2DrawStateMani);
// 99.6%: two loads of the current state come out the other way round
#ifdef SKIP_ASM
// 99.57%: checked against the assembly; the behaviour is the same; the order of the new node's stores
// Makes the draw state node of the current state current: one already queued with the current textures, or a new one.
// A linked node (linked != 0) hangs off the last node instead of being sorted on its own.
void cPS2DrawStateMan::SelectDrawState(int linked)
{
    ASSERT(CurrentTexStateValid);
    if (CurrentStateValid) {
        return;
    }
    tDrawStateNode* last = CurrentDrawState;
    tDrawStateNode* first = CurrentTexState->DrawStates;
    for (tDrawStateNode* node = first; node != 0; node = node->Next) {
        if (isSameDrawState(&node->State, &Current) && node->Unknown5C == 0 && node->Unknown44 == CurrentUnknown1C &&
            node->Unknown48 == CurrentUnknown20) {
            CurrentDrawState = node;
            CurrentStateValid = true;
            return;
        }
    }
    ASSERT(NumDrawStates < 0x1000);
    tDrawStateNode* added = &DrawStates[NumDrawStates++];
    added->Next = first;
    CurrentTexState->DrawStates = added;
    added->State = Current;
    added->Unknown44 = CurrentUnknown1C;
    added->Unknown60 = 0;
    added->TexState = CurrentTexState;
    added->Unknown48 = CurrentUnknown20;
    added->ChainStart = 0;
    added->ChainEnd = 0;
    added->Unknown5C = linked;
    CurrentDrawState = added;
    CurrentStateValid = true;
    if (linked && last) {
        last->Unknown60 = added;
        last->Unknown5C = 1;
    } else {
        int key = getSortKey();
        added->SortKey = key;
        int index = NumSorted;
        ASSERT(index < 0x1000);
        SortKeys[index] = (index << 16) | (key & 0xFFFF);
        Sorted[index] = added;
        NumSorted++;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", SetZBuffer__16cPS2DrawStateManii);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetZBuffer(int a, int b)
{
    ZBufferFormat = a;
    ZBufferPage = b;
}
#endif

INCLUDE_ASM("render/bxps2tex", SelectViewState__16cPS2DrawStateManRC15tDeferViewState);
#ifdef SKIP_ASM
// Keeps a copy of a view's matrices for the draw calls that follow.
void cPS2DrawStateMan::SelectViewState(const tDeferViewState& view)
{
    ASSERT(NumViewStates < 8);
    ViewStates[NumViewStates].World = view.World;
    ViewStates[NumViewStates].View = view.View;
    ViewStates[NumViewStates].WorldView = view.WorldView;
    ViewStates[NumViewStates].GuardScale = view.GuardScale;
    ViewStates[NumViewStates].GuardOffset = view.GuardOffset;
    ViewStates[NumViewStates].ViewProj = view.ViewProj;
    ViewStates[NumViewStates].WorldClip = view.WorldClip;
    ViewStates[NumViewStates].ScreenScale = view.ScreenScale;
    ViewStates[NumViewStates].ScreenOffset = view.ScreenOffset;
    CurrentStateValid = false;
    CurrentUnknown1C = NumViewStates;
    NumViewStates++;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetScissor__16cPS2DrawStateManPC11tWindowRect);
#ifdef SKIP_ASM
// Adds a window rectangle to the frame's list and makes it the current one.
void cPS2DrawStateMan::SetScissor(const tWindowRect* window)
{
    ASSERT(NumWindows < 64);
    int index = NumWindows;
    Windows[index].X = window->X;
    Windows[index].Y = window->Y;
    Windows[index].W = window->W;
    Windows[index].H = window->H;
    CurrentUnknown20 = index;
    NumWindows++;
    CurrentStateValid = false;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetTextures__16cPS2DrawStateManii);
#ifdef SKIP_ASM
void cPS2DrawStateMan::SetTextures(int textureA, int textureB)
{
    if (CurrentTextureA != textureA || CurrentTextureB != textureB) {
        ASSERT(textureA >= -1 && textureA < D_002913B0.TexMan->NumTextures);
        ASSERT(textureB >= -1 && textureB < D_002913B0.TexMan->NumTextures);
        CurrentTextureA = textureA;
        CurrentTextureB = textureB;
        CurrentTexStateValid = false;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", setState__16cPS2DrawStateManRC12tRenderState);
#ifdef SKIP_ASM
// Takes over a whole draw state; a difference means the draw state node has to be looked up again.
void cPS2DrawStateMan::setState(const tRenderState& state)
{
    if (state.AlphaSort != Current.AlphaSort) {
        Current.AlphaSort = state.AlphaSort;
        CurrentStateValid = false;
    }
    if (state.AlphaSortKey != Current.AlphaSortKey) {
        Current.AlphaSortKey = state.AlphaSortKey;
        CurrentStateValid = false;
    }
    if (state.DrawLayer != Current.DrawLayer) {
        Current.DrawLayer = state.DrawLayer;
        CurrentStateValid = false;
    }
    if (state.Shader != Current.Shader) {
        Current.Shader = state.Shader;
        CurrentStateValid = false;
    }
    if (state.Program != Current.Program) {
        Current.Program = state.Program;
        CurrentStateValid = false;
    }
    if (state.BlendMode1 != Current.BlendMode1) {
        Current.BlendMode1 = state.BlendMode1;
        CurrentStateValid = false;
    }
    if (state.TextureClamp1 != Current.TextureClamp1) {
        Current.TextureClamp1 = state.TextureClamp1;
        CurrentStateValid = false;
    }
    if (state.DepthMask1 != Current.DepthMask1) {
        Current.DepthMask1 = state.DepthMask1;
        CurrentStateValid = false;
    }
    if (state.DepthTest1 != Current.DepthTest1) {
        Current.DepthTest1 = state.DepthTest1;
        CurrentStateValid = false;
    }
    if (state.AlphaTest1 != Current.AlphaTest1) {
        Current.AlphaTest1 = state.AlphaTest1;
        CurrentStateValid = false;
    }
    if (state.AlphaReference1 != Current.AlphaReference1) {
        Current.AlphaReference1 = state.AlphaReference1;
        CurrentStateValid = false;
    }
    if (state.BlendMode2 != Current.BlendMode2) {
        Current.BlendMode2 = state.BlendMode2;
        CurrentStateValid = false;
    }
    if (state.TextureClamp2 != Current.TextureClamp2) {
        Current.TextureClamp2 = state.TextureClamp2;
        CurrentStateValid = false;
    }
    if (state.DepthMask2 != Current.DepthMask2) {
        Current.DepthMask2 = state.DepthMask2;
        CurrentStateValid = false;
    }
    if (state.DepthTest2 != Current.DepthTest2) {
        Current.DepthTest2 = state.DepthTest2;
        CurrentStateValid = false;
    }
    if (state.AlphaTest2 != Current.AlphaTest2) {
        Current.AlphaTest2 = state.AlphaTest2;
        CurrentStateValid = false;
    }
    if (state.AlphaReference2 != Current.AlphaReference2) {
        Current.AlphaReference2 = state.AlphaReference2;
        CurrentStateValid = false;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", AddDMA__16cPS2DrawStateManPUlT1i);
#ifdef SKIP_ASM
void cPS2DrawStateMan::AddDMA(unsigned long* start, unsigned long* end, int linked)
{
    if (!CurrentTexStateValid) {
        SelectTexState();
    }
    if (!CurrentStateValid) {
        SelectDrawState(linked);
    }
    if (CurrentDrawState->ChainStart == 0) {
        CurrentDrawState->ChainStart = start;
        CurrentDrawState->ChainEnd = end;
    } else {
        unsigned long* tag = CurrentDrawState->ChainEnd;
        tag[0] = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(start)) << 32) | 0x20000000;
        tag[1] = 0;
        CurrentDrawState->ChainEnd = end;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", BuildChain__16cPS2DrawStateManRPUl);
// 74.4%: one more saved register here (a constant is kept out of the loop), so the frame differs
#ifdef SKIP_ASM
// 73.71%: checked against the assembly; the behaviour is the same; one more saved register here (a constant is kept
// out of the loop), so the frame differs
// Closes the frame's draw call list: sorts the draw states and chains their packets into the list at chain.
unsigned long* cPS2DrawStateMan::BuildChain(unsigned long*& chain)
{
    CurrentUnknown20 = -1;
    CurrentUnknown1C = -1;
    tTexStateNode* texState = 0;
    unsigned long* start = chain;
    cPS2TexMan* texMan = D_002913B0.TexMan;
    SetDefaultState(&Current);
    WriteDrawState(chain);
    SortDrawStates();
    for (int i = 0; i < NumSorted; i++) {
        for (tDrawStateNode* node = Sorted[SortKeys[i] >> 16]; node; node = node->Unknown60) {
            if (texState != node->TexState) {
                texState = node->TexState;
                int idA = texState->TextureA;
                ASSERT(idA >= -1 && idA < D_002913B0.TexMan->NumTextures);
                if (idA >= 0) {
                    texMan->EnsureResident(idA, 1, chain);
                }
                int idB = texState->TextureB;
                ASSERT(idB >= -1 && idB < D_002913B0.TexMan->NumTextures);
                if (idB >= 0) {
                    texMan->EnsureResident(idB, 2, chain);
                }
            }
            SetupDrawState(node, node->Unknown44, node->Unknown48, chain);
            node->ChainEnd[0] = 0x60000000;
            node->ChainEnd[1] = 0;
            *chain++ = static_cast<unsigned long>(reinterpret_cast<unsigned int>(node->ChainStart)) << 32 | 0x50000000;
            *chain++ = 0;
        }
    }
    if (D_002913B0.HasQueuedFlares()) {
        texMan->EnsureResident(*reinterpret_cast<int*>(static_cast<char*>(D_002852F8.Game->Unknown7C) + 0x70), 1, chain);
    }
    *chain++ = 0x70000000;
    *chain++ = 0;
    return start;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteDrawState__16cPS2DrawStateManRPUl);
#ifdef SKIP_ASM
// Builds the packet that sets every register to the default state.
void cPS2DrawStateMan::WriteDrawState(unsigned long*& packet)
{
    tRenderState state;
    SetDefaultState(&state);
    unsigned long* p = packet;
    *p++ = 0x10000001;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x1000000000000000;
    packet = p + 3;
    WriteVu1ProgramSetup(state.Shader, 0, state.Program, packet);
    WriteClamp(state.TextureClamp1, 1, packet);
    WriteAlpha(state.BlendMode1, 1, packet);
    WriteZBuffer(state.DepthMask1, 1, packet);
    WriteTest(state.DepthTest1, state.AlphaTest1, 1, state.AlphaReference1, packet);
    WriteClamp(state.TextureClamp2, 2, packet);
    WriteAlpha(state.BlendMode2, 2, packet);
    WriteZBuffer(state.DepthMask2, 2, packet);
    WriteTest(state.DepthTest2, state.AlphaTest2, 2, state.AlphaReference2, packet);
}
#endif

INCLUDE_ASM("render/bxps2tex", SetupDrawState__16cPS2DrawStateManP14tDrawStateNodeiiRPUl);
#ifdef SKIP_ASM
// 93.84%: checked against the assembly; the behaviour is the same; store order, and retail jumps to the last WriteTest
// instead of calling it
// Descriptive name: opens the packet the register writes go into, once.
static inline void openPacket(unsigned long*& packet, bool& open)
{
    if (!open) {
        unsigned long* p = packet;
        *p++ = 0x10000001;
        p[2] = 0x1000000000000000;
        packet = p + 3;
        p[0] = 0;
        p[1] = 0;
        open = true;
    }
}

// 93.8%: the same tests, stores and calls; retail loads some members again in another order and its last call is a
// tail jump.
// Applies what differs between the draw state and the one last applied.
void cPS2DrawStateMan::SetupDrawState(tDrawStateNode* node, int viewState, int window, unsigned long*& packet)
{
    bool open = false;
    if (window != CurrentUnknown20) {
        CurrentUnknown20 = window;
        if (window >= 0) {
            openPacket(packet, open);
            WriteScissor(window, packet);
        }
    }
    if (node->State.Shader) {
        if (Current.Shader != node->State.Shader) {
            Current.Program = node->State.Program;
            Current.Shader = node->State.Shader;
            CurrentUnknown1C = viewState;
            openPacket(packet, open);
            WriteVu1ProgramSetup(Current.Shader, 0, Current.Program, packet);
        } else if (viewState != CurrentUnknown1C) {
            Current.Program = node->State.Program;
            Current.Shader = node->State.Shader;
            CurrentUnknown1C = viewState;
            openPacket(packet, open);
            WriteVu1ProgramSetup(Current.Shader, 1, Current.Program, packet);
        }
        if (Current.Program != node->State.Program) {
            CurrentUnknown1C = viewState;
            Current.Shader = node->State.Shader;
            Current.Program = node->State.Program;
            openPacket(packet, open);
            WriteVu1ProgramSetup(Current.Shader, 2, Current.Program, packet);
        }
    }
    if (Current.TextureClamp1 != node->State.TextureClamp1) {
        Current.TextureClamp1 = node->State.TextureClamp1;
        openPacket(packet, open);
        WriteClamp(Current.TextureClamp1, 1, packet);
    }
    if (Current.BlendMode1 != node->State.BlendMode1) {
        Current.BlendMode1 = node->State.BlendMode1;
        openPacket(packet, open);
        WriteAlpha(Current.BlendMode1, 1, packet);
    }
    if (Current.DepthMask1 != node->State.DepthMask1) {
        Current.DepthMask1 = node->State.DepthMask1;
        openPacket(packet, open);
        WriteZBuffer(Current.DepthMask1, 1, packet);
    }
    int depthTest = node->State.DepthTest1;
    int alphaTest = node->State.AlphaTest1;
    float reference = node->State.AlphaReference1;
    if (Current.DepthTest1 != depthTest || Current.AlphaTest1 != alphaTest || Current.AlphaReference1 != reference) {
        Current.DepthTest1 = depthTest;
        Current.AlphaTest1 = alphaTest;
        Current.AlphaReference1 = reference;
        openPacket(packet, open);
        WriteTest(Current.DepthTest1, Current.AlphaTest1, 1, Current.AlphaReference1, packet);
    }
    if (Current.TextureClamp2 != node->State.TextureClamp2) {
        Current.TextureClamp2 = node->State.TextureClamp2;
        openPacket(packet, open);
        WriteClamp(Current.TextureClamp2, 2, packet);
    }
    if (Current.BlendMode2 != node->State.BlendMode2) {
        Current.BlendMode2 = node->State.BlendMode2;
        openPacket(packet, open);
        WriteAlpha(Current.BlendMode2, 2, packet);
    }
    if (Current.DepthMask2 != node->State.DepthMask2) {
        Current.DepthMask2 = node->State.DepthMask2;
        openPacket(packet, open);
        WriteZBuffer(Current.DepthMask2, 2, packet);
    }
    if (Current.DepthTest2 != node->State.DepthTest2 || Current.AlphaTest2 != node->State.AlphaTest2 ||
        Current.AlphaReference2 != node->State.AlphaReference2) {
        Current.DepthTest2 = node->State.DepthTest2;
        Current.AlphaTest2 = node->State.AlphaTest2;
        Current.AlphaReference2 = node->State.AlphaReference2;
        openPacket(packet, open);
        WriteTest(Current.DepthTest2, Current.AlphaTest2, 2, Current.AlphaReference2, packet);
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteScissor__16cPS2DrawStateManiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteScissor(int window, unsigned long*& packet)
{
    unsigned long* p = packet;
    *p++ = 0x10000004;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000300000000;
    p[3] = 0x1000000000008002;
    p[4] = 0xE;
    p[5] = Windows[window].X | (static_cast<unsigned long>(Windows[window].X + (Windows[window].W - 1)) << 16) |
            (static_cast<unsigned long>(Windows[window].Y) << 32) |
            (static_cast<unsigned long>(Windows[window].Y + (Windows[window].H - 1)) << 48);
    p[6] = 0x40;
    p[7] = Windows[window].X | (static_cast<unsigned long>(Windows[window].X + (Windows[window].W - 1)) << 16) |
            (static_cast<unsigned long>(Windows[window].Y) << 32) |
            (static_cast<unsigned long>(Windows[window].Y + (Windows[window].H - 1)) << 48);
    p[8] = 0x41;
    packet = p + 9;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteAlpha__16cPS2DrawStateManiiRPUl);
// 0.0% (624 bytes of 632): the shared tail of the cases is placed after the last case, retail has it after the first
#ifdef SKIP_ASM
// 0.00%: checked against the assembly; the behaviour is the same; retail places the shared tail of the cases after the
// first case, here it follows the last
void cPS2DrawStateMan::WriteAlpha(int mode, int context, unsigned long*& packet)
{
    int reg;
    switch (context) {
    default:
        reg = 0x42;
        ASSERT(0);
        break;
    case 1:
        reg = 0x42;
        break;
    case 2:
        reg = 0x43;
        break;
    }
    switch (mode) {
    case 0: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x2A;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 3: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x44;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 4: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x46;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 8: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x49;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 5: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x48;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 6: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x81;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 7: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x42;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 2: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x89;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    case 1: {
        unsigned long* p = packet;
        *p++ = 0x10000003;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x5000000200000000;
        p[3] = 0x1000000000008001;
        p[4] = 0xE;
        p[5] = 0x6A;
        p[6] = reg;
        packet = p + 7;
        break;
    }
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteClamp__16cPS2DrawStateManiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteClamp(int mode, int context, unsigned long*& packet)
{
    int reg;
    switch (context) {
    default:
        reg = 8;
        ASSERT(0);
        break;
    case 1:
        reg = 8;
        break;
    case 2:
        reg = 9;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    packet = p + 5;
    // The GS's CLAMP register: how u and v wrap, then the region's lowest u.
    *packet++ = static_cast<unsigned long>(mode == 1 ? 1 : 0) | (static_cast<unsigned long>(mode == 1 ? 1 : 0) << 2) |
            (static_cast<unsigned long>(0) << 4);
    *packet++ = reg;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteZBuffer__16cPS2DrawStateManiiRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteZBuffer(int mode, int context, unsigned long*& packet)
{
    int reg;
    switch (context) {
    default:
        reg = 0x4E;
        ASSERT(0);
        break;
    case 1:
        reg = 0x4E;
        break;
    case 2:
        reg = 0x4F;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    unsigned long value = ZBufferPage | (static_cast<unsigned long>(ZBufferFormat - 0x30) << 24);
    packet = p + 6;
    if (mode == 1) {
        value |= 0x100000000;
    }
    p[5] = value;
    p[6] = reg;
    packet = p + 7;

}
#endif

INCLUDE_ASM("render/bxps2tex", WriteTest__16cPS2DrawStateManiiifRPUl);
#ifdef SKIP_ASM
void cPS2DrawStateMan::WriteTest(int depthTest, int alphaTest, int context, float reference, unsigned long*& packet)
{
    int reg;
    switch (context) {
    default:
        reg = 0x47;
        ASSERT(0);
        break;
    case 1:
        reg = 0x47;
        break;
    case 2:
        reg = 0x48;
        break;
    }
    int alphaMethod;
    switch (alphaTest) {
    case 1:
        alphaMethod = 2;
        break;
    case 2:
        alphaMethod = 6;
        break;
    case 0:
    default:
        alphaMethod = 1;
        break;
    }
    unsigned long* p = packet;
    *p++ = 0x10000003;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0x5000000200000000;
    p[3] = 0x1000000000008001;
    p[4] = 0xE;
    packet = p + 5;
    int depthMethod = 1;
    switch (depthTest) {
    case 0:
        depthMethod = 3;
        break;
    case 1:
        depthMethod = 2;
        break;
    case 2:
        depthMethod = 1;
        break;
    }
    *packet++ = 1 | (static_cast<unsigned long>(alphaMethod) << 1) |
            (static_cast<unsigned long>(static_cast<int>(reference * 128.0f)) << 4) |
            (static_cast<unsigned long>(1) << 16) | (static_cast<unsigned long>(depthMethod) << 17);
    *packet++ = reg;
}
#endif

INCLUDE_ASM("render/bxps2tex", WriteVu1ProgramSetup__16cPS2DrawStateManiiiRPUl);
#ifdef SKIP_ASM
// 98.10%: checked against the assembly; the behaviour is the same; the order the call arguments and constants are
// loaded in
// The patch shaders' VU1 programs (DMA chains).
extern char gVu1Shader3Program[], gVu1Shader2Program[], gVu1Shader1Program[], gVu1Shader4Program[];
extern char gVu1Shader5Program[], D_00276830[], gVu1Shader6Program[], gVu1Shader8Program[];

// Descriptive name. Adds count vectors to the packet, two doublewords each.
static inline void addVectors(unsigned long*& packet, const void* vectors, int count)
{
    const unsigned long* from = reinterpret_cast<const unsigned long*>(vectors);
    while (count--) {
        *packet++ = *from++;
        *packet++ = *from++;
    }
}

// 98.1%: the right size and no difference in calls, offsets or constants; registers differ.
// SSX Tricky's source with this game's programs; shader 8 sends no world matrix here.
// Adds what a patch shader needs to the packet. Stage 0 calls its VU1 program and sends the clip matrix with the
// shader's constants, stage 1 sends the matrix again for another view, stage 2 only calls the microprogram (8 and 9).
void cPS2DrawStateMan::WriteVu1ProgramSetup(int shader, int stage, int microprogram, unsigned long*& packet)
{
    tDeferViewState& view = ViewStates[CurrentUnknown1C];
    const unsigned long* constants = reinterpret_cast<const unsigned long*>(&view);
    switch (shader) {
    case 0:
        break;
    case 3:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader3Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C2D000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8);
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Tables[0]) << 32) | 0x30000022;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 2:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader2Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C41000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8);
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Tables[1]) << 32) | 0x30000036;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 1:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader1Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C5D000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8);
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Tables[2]) << 32) | 0x30000052;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 4:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader4Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x1000000C;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C41000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            int* scale = reinterpret_cast<int*>(&p[17]);
            scale[0] = 128;
            scale[1] = 128;
            scale[2] = 128;
            scale[3] = 128;
            p[19] = 0x302E400000008000;
            p[20] = 0x412;
            p[21] = 0x312E400000008000;
            p[22] = 0x412;
            p[23] = 0x302EC00000008000;
            p[24] = 0x412;
            p[25] = 0x312EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            cPS2BezierMan* bezier = reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8);
            unsigned long* q = packet;
            *q++ = (static_cast<unsigned long>(bezier->Tables[3]) << 32) | 0x30000036;
            q[0] = 0;
            packet = q + 1;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 5:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader5Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000007;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C06000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            p[17] = 0x10000004;
            p[18] = 0;
            p[19] = 0;
            p[20] = 0x6C0103C800000000;
            p[21] = 0x302EC00000008000;
            p[22] = 0x412;
            p[23] = 0;
            p[24] = 0x6C0103E400000000;
            p[25] = 0x302EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            break;
        }
        case 2:
            break;
        }
        break;
    case 6:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(D_00276830)) << 32) | 0x50000000;
            float x = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[0].Vector.X;
            p[0] = 0;
            p[1] = 0x10000008;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C07000000000000;
            packet = p + 5;
            float y = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[1].Vector.Y;
            addVectors(packet, &reinterpret_cast<t4Matrix&>(view.WorldClip), 4);
            t4Vector scale = view.ScreenScale;
            scale.Vector.Z *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(x, y, 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000008;
            float x = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[0].Vector.X;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C07000000000000;
            packet = p + 3;
            float y = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[1].Vector.Y;
            addVectors(packet, &reinterpret_cast<t4Matrix&>(view.WorldClip), 4);
            t4Vector scale = view.ScreenScale;
            scale.Vector.Z *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(x, y, 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case 7:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader6Program)) << 32) | 0x50000000;
            float x = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[0].Vector.X;
            p[0] = 0;
            p[1] = 0x10000008;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C07000000000000;
            packet = p + 5;
            float y = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[1].Vector.Y;
            addVectors(packet, &reinterpret_cast<t4Matrix&>(view.WorldClip), 4);
            t4Vector scale = view.ScreenScale;
            scale.Vector.Z *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(x, y, 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000008;
            float x = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[0].Vector.X;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C07000000000000;
            packet = p + 3;
            float y = reinterpret_cast<t4Matrix&>(view.ViewProj).Rows[1].Vector.Y;
            addVectors(packet, &reinterpret_cast<t4Matrix&>(view.WorldClip), 4);
            t4Vector scale = view.ScreenScale;
            scale.Vector.Z *= 0.0625f;
            addVectors(packet, &scale, 1);
            t4Vector offset = view.ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            addVectors(packet, &offset, 1);
            t4Vector projection(x, y, 0.0f, 0.0f);
            addVectors(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case 8:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader8Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000007;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C06000000000000;
            p[5] = constants[16];
            p[6] = constants[17];
            p[7] = constants[18];
            p[8] = constants[19];
            p[9] = constants[20];
            p[10] = constants[21];
            p[11] = constants[22];
            p[12] = constants[23];
            p[13] = constants[24];
            p[14] = constants[25];
            p[15] = constants[26];
            p[16] = constants[27];
            p[17] = 0x10000004;
            p[18] = 0;
            p[19] = 0;
            p[20] = 0x6C0103C800000000;
            p[21] = 0x300EC00000008000;
            p[22] = 0x412;
            p[23] = 0;
            p[24] = 0x6C0103E400000000;
            p[25] = 0x300EC00000008000;
            p[26] = 0x412;
            packet = p + 27;
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 1: {
            unsigned long* p = packet;
            *p++ = 0x10000007;
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x6C06000000000000;
            p[3] = constants[16];
            p[4] = constants[17];
            p[5] = constants[18];
            p[6] = constants[19];
            p[7] = constants[20];
            p[8] = constants[21];
            p[9] = constants[22];
            p[10] = constants[23];
            p[11] = constants[24];
            p[12] = constants[25];
            p[13] = constants[26];
            p[14] = constants[27];
            packet = p + 15;
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 2:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        break;
    case 9:
        switch (stage) {
        case 0: {
            unsigned long* p = packet;
            *p++ = (static_cast<unsigned long>(reinterpret_cast<unsigned int>(gVu1Shader8Program)) << 32) | 0x50000000;
            p[0] = 0;
            p[1] = 0x10000004;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x6C0103C800000000;
            p[5] = 0x300EC00000008000;
            p[6] = 0x412;
            p[7] = 0;
            p[8] = 0x6C0103E400000000;
            p[9] = 0x300EC00000008000;
            p[10] = 0x412;
            packet = p + 11;
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        case 1:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        case 2:
            if (microprogram) {
                unsigned long* q = packet;
                *q++ = (static_cast<unsigned long>(static_cast<unsigned int>(microprogram)) << 32) | 0x50000000;
                q[0] = 0;
                packet = q + 1;
            }
            break;
        }
        break;
    case 10:
        break;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", isSameDrawState__FPC12tRenderStateT0);
#ifdef SKIP_ASM
bool isSameDrawState(const tRenderState* a, const tRenderState* b)
{
    if (a->AlphaSort == b->AlphaSort && a->AlphaSortKey == b->AlphaSortKey && a->DrawLayer == b->DrawLayer &&
           a->Shader == b->Shader && a->Program == b->Program && a->TextureClamp1 == b->TextureClamp1 &&
           a->BlendMode1 == b->BlendMode1 && a->DepthMask1 == b->DepthMask1 && a->DepthTest1 == b->DepthTest1 &&
           a->AlphaTest1 == b->AlphaTest1 && a->AlphaReference1 == b->AlphaReference1 && a->TextureClamp2 == b->TextureClamp2 &&
           a->BlendMode2 == b->BlendMode2 && a->DepthMask2 == b->DepthMask2 && a->DepthTest2 == b->DepthTest2 &&
           a->AlphaTest2 == b->AlphaTest2 && a->AlphaReference2 == b->AlphaReference2) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("render/bxps2tex", hasTextures__FP13tTexStateNodeii);
#ifdef SKIP_ASM
bool hasTextures(tTexStateNode* node, int a, int b)
{
    if (node->TextureA == a && node->TextureB == b) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("render/bxps2tex", getSortKey__16cPS2DrawStateMan);
// 91.4%: register allocation, and where the mode is loaded
#ifdef SKIP_ASM
// 91.35%: checked against the assembly; the behaviour is the same; register allocation, and where the mode is loaded
// The current draw state's sort key.
int cPS2DrawStateMan::getSortKey()
{
    int depth = 19 - CurrentDrawState->State.DrawLayer;
    int mode;
    switch (CurrentDrawState->State.AlphaSort) {
    case 0:
        mode = 0x3FF;
        break;
    case 1:
        mode = 0;
        break;
    case 2:
        mode = CurrentDrawState->State.AlphaSortKey;
        break;
    default:
        mode = 0;
        break;
    }
    int type;
    switch (CurrentDrawState->State.Shader) {
    case 3:
        type = 7;
        break;
    case 2:
        type = 6;
        break;
    case 1:
        type = 5;
        break;
    case 4:
        type = 4;
        break;
    case 5:
        type = 3;
        break;
    case 8:
    case 9:
        type = 2;
        break;
    case 6:
    case 7:
    case 10:
        type = 1;
        break;
    case 0:
    default:
        type = 0;
        break;
    }
    int unknown = 0;
    if (CurrentDrawState->Unknown44 >= 0) {
        unknown = CurrentDrawState->Unknown44;
    }
    int texture = 0;
    if (CurrentTexState->TextureA >= 0) {
        texture = CurrentTexState->TextureA;
    }
    ASSERT(static_cast<unsigned int>(depth) < 0x20);
    ASSERT(static_cast<unsigned int>(mode) < 0x400);
    ASSERT(static_cast<unsigned int>(type) < 8);
    ASSERT(static_cast<unsigned int>(texture) < 0x800);
    ASSERT(static_cast<unsigned int>(unknown) < 8);
    return ((depth << 27) | unknown) | ((type << 14) | (mode << 17)) | (texture << 3);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_001D5D30__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001D5D30(void* block)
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
