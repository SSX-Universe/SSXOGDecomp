// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "render/ps2graphicsman.h"

// The game's debug print (0x0023D5D0).
void debug_printf(const char* format, ...);

// A list of GS register writes being built: each entry is a 64-bit value followed by its register number. The code is
// in tu_001C03E8; the class and function names are the SSX 3 decomp's stand-ins
// (render/bxps2ds.h), the members' are descriptive.
struct cGSPacket {
    void setScissor(int x, int w, int y, int h); // SCISSOR_1 and SCISSOR_2
    void texFlush(); // TEXFLUSH, so that the next texture is read again
    void setAlpha(int mode, unsigned char fix, int context); // ALPHA_1 or 2 from a blend mode
    void setClamp(int mode, int context); // CLAMP_1 or 2
    void setZBuffer(unsigned int page, unsigned int format, int mask, int context); // ZBUF_1 or 2; mask 1 stops depth writes
    void setTest(int depthTest, int alphaTest, int reference, int context); // TEST_1 or 2
    void closeList(unsigned long*& chain, int type); // writes the DMA, VIF and GIF tags and adds the list to the chain

    /* 0x0 */ int NumEntries;
    /* 0x4 */ unsigned long* Next; // where the next entry goes
    /* 0x8 */ unsigned long* Start; // the room for the tags, before the entries
};

// Starts a DMA transfer of the packet at start (unnamed; 0x002408C8).
void func_002408C8(void* start, int channel);

// A colour with float components, 0 to 1 (SSX 3's name; the order follows the name).
struct tARGB {
    tARGB() {}
    // cColorMenuItem::render loads all the channels before it stores them, as with a constructor.
    tARGB(float a, float r, float g, float b)
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
    /* 0x0 */ float A;
    /* 0x4 */ float R;
    /* 0x8 */ float G;
    /* 0xC */ float B;
};

// One texture of the PS2 texture manager (0x58 bytes; Tricky's is 0x5C). Only what decompiled code uses is named.
struct tPS2TexEntry {
    /* 0x00 */ eGMTexLockType Unknown00;
    /* 0x04 */ char Name[8];
    /* 0x0C */ int Unknown0C; // its size in 256 byte units
    /* 0x10 */ int Width;
    /* 0x14 */ int WidthLog2; // -1 unless the width is a power of two up to 512
    /* 0x18 */ int Height;
    /* 0x1C */ int HeightLog2;
    /* 0x20 */ int TexelFormat; // 0 is 32 bit, 2 is 16 bit, 0x13 is 8 bit with a palette
    /* 0x24 */ int Block; // the texture's block in the manager's block table, or -1
    /* 0x28 */ char* Unknown28; // freed with the texture
    /* 0x2C */ char* Data;
    /* 0x30 */ int Slot; // its slot in the manager's slot list, or -1
    /* 0x34 */ char* Unknown34; // freed with the texture
    /* 0x38 */ char* Palette;
    /* 0x3C */ int Unknown40; // Tricky's members from here on are 4 lower (its swizzle flag is not here)
    /* 0x40 */ eGMTexLockType Unknown44;
    /* 0x44 */ eGMTexLockType Unknown48;
    /* 0x48 */ int Unknown4C;
    /* 0x4C */ int Unknown50;
    /* 0x50 */ int Unknown54;
    /* 0x54 */ float Unknown58; // how much the texture is wanted; it decays each update
};

// One block of GS memory in the manager's block table (0x14 bytes).
struct tPS2TexBlock {
    /* 0x00 */ int Address;
    /* 0x04 */ int Texture; // the texture that holds it, or -1
    /* 0x08 */ int Index; // its index in the block table
    /* 0x0C */ tPS2TexBlock* Next; // the next block of the same size
    /* 0x10 */ tPS2TexBlock* Previous;
};

// descriptive name: the blocks of one size (0x18 bytes).
struct tPS2TexBlockSize {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Size; // in 256 byte units
    /* 0x08 */ int Count;
    /* 0x0C */ tPS2TexBlock* Unknown0C; // set to the first block too
    /* 0x10 */ tPS2TexBlock* Unknown10;
    /* 0x14 */ tPS2TexBlock* First;
};

// Descriptive name: the textures of one size and kind, while the manager divides the GS memory up (the allocation is
// tagged "Buckets").
struct tPS2TexBucket {
    /* 0x00 */ int Size; // in 256 byte units
    // 1 locked, 2 locked in the high 8 bits, 4 a render target, 8 an 8 bit format, 0x10 in the high 8 bits' area
    /* 0x04 */ int Flags;
    /* 0x08 */ int NumTextures;
    /* 0x0C */ int NumBlocks; // how many of them can be resident at once
};

// One slot of the manager's slot list (0x10 bytes).
struct tPS2TexSlot {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Texture; // the texture in the slot, or -1
};

// The PS2 texture manager (SSX 3's cPS2TexMan, from its source file bxps2tex). Tricky's is an older layout: the
// textures are 0x5C byte entries in an array, not pointers to records. Only what decompiled code uses is declared.
class cPS2TexMan {
public:
    void Init(); // SSX 3's name (cPS2GraphicsMan::Init calls it right after creating the manager)
    void Purge(); // SSX 3's name (cPS2GraphicsMan::Purge calls it before deleting the manager)
    void func_001CF988(); // sets the texture filter bias from the game's view
    void func_001D21D0();
    int AddLockedFrameTexture(int width, int height, int texelFormat);
    void AddFrameTargetPacket(int textureId, unsigned long*& packet); // makes the texture the render target
    void AddClearPacket(int textureId, const tARGB& colour, unsigned long*& packet);
    void SetNewTextureData(const char* data, const char* clut, int textureId);
    void func_001D2210(int flags);
    void func_001D2340();
    void func_001D0DF8(int a, int b, int c, int d); // sets the manager up (called with the four values at graphics manager 0x1714)
    int func_001D2428(int size, int skip); // finds a block for a texture of this size, throwing out the least wanted one
    int func_001D2548(int skip);
    int func_001D25F8(int textureId, int slot, unsigned long*& packet); // makes a texture resident for texture slot 1 or 2
    void func_001D2990(int textureId, int address);
    void func_001D2B88(int textureId, unsigned long*& packet, int value);
    void func_001D2D88(int textureId, unsigned long*& packet, int value);
    // The texture swizzle (SSX 3's names), in _Unknown/tu_001FB4E0.
    int Swizzle4Block(unsigned char* src, unsigned char* dst);
    int Swizzle8Block(unsigned char* src, unsigned char* dst);
    int Swizzle4Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8Tile(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle4(int width, int height, unsigned char* src, unsigned char* dst);
    int Swizzle8(int width, int height, char* buffer, char* data);

    // Adds a texture (SSX 3's takes the arguments in another order). Returns its id.
    int AddTexture(const char* data, unsigned int width, unsigned int height, unsigned int mipLevels, int texelFormat,
                   const char* name, const char* clut, int clutFormat, eGMTexLockType lockType);

    // Three texture settings, picked by the first letters of a name (AddTexture): [0] is the one the
    // course's filter bias goes to.
    /* 0x00 */ struct tSettings {
        int Unknown00;
        int Unknown04;
        int Unknown08;
    } Settings[3];
    /* 0x24 */ int NumTextures;
    /* 0x28 */ tPS2TexEntry* Textures; // one entry per texture id, 2000 of them
    /* 0x2C */ int Unknown14;
    /* 0x30 */ int Unknown18;
    /* 0x34 */ int NumLoadTextures;
    /* 0x38 */ int Unknown20;
    /* 0x3C */ tPS2TexEntry* LoadTextures;
    /* 0x40 */ int NumLockedTextures;
    /* 0x44 */ int Unknown2C;
    /* 0x48 */ int Unknown30;
    /* 0x4C */ tPS2TexBlockSize* BlockSizes; // descriptive name
    /* 0x50 */ int Unknown38;
    /* 0x54 */ tPS2TexBlock* Blocks;
    /* 0x58 */ int Unknown40;
    /* 0x5C */ int Unknown44;
    /* 0x60 */ int Unknown48;
    /* 0x64 */ int Unknown4C;
    /* 0x68 */ long MipAddresses[3]; // descriptive name: MIPTBP1 values, picked by the texture's Unknown44
    /* 0x80 */ int NumSlots;
    /* 0x84 */ tPS2TexSlot* Slots;
    /* 0x88 */ int Unknown70;
    /* 0x8C */ int Unknown74;
}; // 0x90 bytes, by cPS2GraphicsMan::Init's allocation

// descriptive name: one pair of textures with the draw states used with it (0x10 bytes).
struct tTexStateNode {
    /* 0x00 */ int TextureA;
    /* 0x04 */ int TextureB;
    /* 0x08 */ struct tDrawStateNode* DrawStates; // the draw states used with these textures
    /* 0x0C */ tTexStateNode* Next; // the next node of its hash bucket
};

// This game's draw state (Tricky's tPS2DrawState is another one): what the manager compares and caches. Only the
// offsets and the types the comparison shows are known. Size 0x44.
struct tRenderState {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ float Unknown40;
};

// descriptive name: one draw state in the pool (0x68 bytes).
struct tDrawStateNode {
    /* 0x00 */ tRenderState State;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ tTexStateNode* TexState;
    /* 0x50 */ int SortKey;
    /* 0x54 */ unsigned long* Unknown54; // the draw call list's start
    /* 0x58 */ unsigned long* Unknown58; // and its last tag
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ tDrawStateNode* Unknown60;
    /* 0x64 */ tDrawStateNode* Next; // the next draw state of its texture pair
};

bool func_001D5A98(const tRenderState* a, const tRenderState* b); // whether the two states are the same
bool func_001D5BC8(tTexStateNode* node, int a, int b); // whether the node holds this texture pair

// Descriptive name: a matrix as the view cache copies it, eight 8 byte moves.
struct tDeferMatrix {
    long Rows[8];
};

// One cached set of view matrices, the graphics manager's from ViewMatrix to ScreenOffset (SSX 3's stand-in names,
// where its PS2 defer manager keeps them). Size 0x180.
struct tDeferViewState {
    /* 0x000 */ tDeferMatrix World;
    /* 0x040 */ tDeferMatrix View;
    /* 0x080 */ tDeferMatrix WorldView;
    /* 0x0C0 */ t4Vector GuardScale;
    /* 0x0D0 */ t4Vector GuardOffset;
    /* 0x0E0 */ tDeferMatrix ViewProj;
    /* 0x120 */ tDeferMatrix WorldClip;
    /* 0x160 */ t4Vector ScreenScale;
    /* 0x170 */ t4Vector ScreenOffset;
};

// descriptive name: the PS2 draw state manager. It pools the texture pairs and draw states of the frame's draw calls,
// remembers the state last applied (Current) and builds the GS packets that change it. Size 0xD098 or more.
class cPS2DrawStateMan {
public:
    void func_001D2EA8(); // allocates the pools
    void func_001D2F50(); // frees them
    void func_001D2F98();
    void func_001D3018(tRenderState* state); // resets a state to the defaults
    void func_001D3070();
    void func_001D30A0();
    void func_001D3138();
    void func_001D32B8(int linked);
    void func_001D3518(int a, int b);
    void func_001D3530(const tDeferViewState& view);
    void func_001D3828(const tRenderState& state);
    void func_001D3748(const tWindowRect* window);
    void func_001D37B0(int textureA, int textureB);
    void func_001D39E8(unsigned long* start, unsigned long* end, int linked); // queues a DMA packet with the current state
    unsigned long* func_001D3AA0(unsigned long*& chain); // closes the frame's draw call list and links it into chain
    void func_001D3CA8(unsigned long*& packet); // builds the packet that sets every register to the default state
    void func_001D3DD8(tDrawStateNode* node, int viewState, int window, unsigned long*& packet); // applies a state
    int func_001D5BE8();
    void func_001D49E8(int shader, int stage, int microprogram, unsigned long*& packet); // sends a microprogram
    void func_001D43C0(int window, unsigned long*& packet); // sets both scissors to the window
    void func_001D44D0(int mode, int context, unsigned long*& packet); // sets the alpha blending
    void func_001D4748(int mode, int context, unsigned long*& packet);
    void func_001D4800(int mode, int context, unsigned long*& packet);
    void func_001D48C8(int depthTest, int alphaTest, int context, float reference, unsigned long*& packet); // pixel tests

    /* 0x0000 */ int NumTexStates;
    /* 0x0004 */ tTexStateNode* TexStates; // "Texture State Pool", 0x800 nodes
    /* 0x0008 */ int NumDrawStates;
    /* 0x000C */ tDrawStateNode* DrawStates; // "Draw State Pool", 0x1000 nodes
    /* 0x0010 */ int NumViewStates; // SSX 3's name
    /* 0x0020 */ tDeferViewState ViewStates[8];
    /* 0x0C20 */ int NumWindows;
    /* 0x0C24 */ tWindowRect Windows[64];
    /* 0x0E24 */ tTexStateNode* Buckets[128]; // hash buckets of TexStates
    /* 0x1024 */ int NumSorted;
    /* 0x1028 */ tDrawStateNode* Sorted[0x1000];
    /* 0x5028 */ int SortKeys[0x1000]; // the sort key in the low half, the index in the high half
    /* 0x9028 */ int SortTemp[0x1000];
    /* 0xD028 */ tRenderState Current; // the state last applied
    /* 0xD06C */ int CurrentTextureA;
    /* 0xD070 */ int CurrentTextureB;
    /* 0xD074 */ bool CurrentTexStateValid;
    /* 0xD078 */ tTexStateNode* CurrentTexState;
    /* 0xD07C */ bool CurrentStateValid; // 0 once Current has changed
    /* 0xD080 */ tDrawStateNode* CurrentDrawState;
    /* 0xD084 */ int CurrentUnknown1C;
    /* 0xD088 */ int CurrentUnknown20;
    /* 0xD08C */ unsigned int Unknown_FA64;
    /* 0xD090 */ unsigned int Unknown_FA68;
    /* 0xD094 */ char UnknownFA6C[4];
};

#endif /* RENDER_BXPS2TEX_H */
