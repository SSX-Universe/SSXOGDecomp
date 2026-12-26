// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"
#include "object/materialrecord.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "render/graphicstypes.h"
#include "render/mdfblendedmatrix.h"
#include "math/vector2.h"
#include "shape.h"

struct tARGB;
class tParticleEmitter;
struct tSnowBoxData;

class cPS2TexMan;
class cPS2DrawStateMan;
class cBezierMan;
struct tPatchRecord;
struct tPatchCacheRef;
class cPS2GraphicsMan;
class cFont;
class cGridMesh;
struct tBxVertex;
struct tCharModel;
class cBoarderModel;
struct tMdfBlendedMatrix;
class cBoarderModelPart;
struct tInstanceRecord;
struct tModelRecord;
struct tMeshQuadRecord;

// How the picture is fitted to the TV (SSX 3's, from the PSP names).
enum GMDisplayFormat {
    GM_FULLSCREEN = 0,
    GM_WIDESCREEN = 1,
    GM_ANIMORPHIC = 2,
};

// How a texture added to the graphics manager is held (SSX 3's, from the PSP names).
enum eGMTexLockType {
    GM_TEXTYPE_DYNAMIC = 0,
    GM_TEXTYPE_LOCKED = 1,
    GM_TEXTYPE_LOCKED8H = 2,
    GM_TEXTYPE_WINDOW = 3,
    GM_TEXTYPE_VRAM = 4,
};

// What func_001E2948 reads a quad's packed corners through (unnamed).
struct tMeshQuadContext {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Material; // its index in the model's material block
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char* Data; // its DMA packet: UVs at 0x90, normals at 0xD0, vertices at 0x100
    /* 0x10 */ unsigned long* UVOffsetPacket; // descriptive name: RenderModel writes the UV offset here
};
struct tMeshQuadRecord {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ t3Vector BBoxMin; // this name and the next two are the course resolver's (tPS2Mesh)
    /* 0x10 */ t3Vector BBoxMax;
    /* 0x1C */ int Flags; // bit 0: its triangles have two sides
    /* 0x20 */ int Unknown20; // how many contexts it has, summed over a model's meshes by cUVScrollNode
    /* 0x24 */ char Unknown24[4];
    /* 0x28 */ tMeshQuadContext** Contexts;
};

// One display mode (0x94 bytes; SSX 3's is 0xA4). The name comes first.
struct tDisplayMode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ int FrameWidth;
    /* 0x84 */ int FrameHeight;
    /* 0x88 */ int FramePSM; // 0 is a 32 bit frame buffer, 1 is 24 bit
    /* 0x8C */ int ZPSM; // 0x31 is a 24 bit z buffer
    /* 0x90 */ int Interlace;
};

// The window of the current viewport in whole pixels.
struct tViewportWindow {
    tViewportWindow() {}
    tViewportWindow(int x, int y, int w, int h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }
    /* 0x00 */ int X;
    /* 0x04 */ int Y;
    /* 0x08 */ int W;
    /* 0x0C */ int H;
};

// What func_001E9508 applies to the draw state through the setters of slots 55-62 (no names yet).
struct tDrawStateSettings {
    /* 0x00 */ int DepthMask;
    /* 0x04 */ int DepthTest;
    /* 0x08 */ int AlphaTest;
    /* 0x0C */ float AlphaReference;
    /* 0x10 */ int DrawLayer;
    /* 0x14 */ int BlendMode;
    /* 0x18 */ int AlphaSort;
    /* 0x1C */ int AlphaSortKey;
    /* 0x20 */ int Texture0;
    /* 0x24 */ int Texture1;
    /* 0x28 */ int TextureClamp0;
    /* 0x2C */ int TextureClamp1;
};

// The list a graphics node is on (descriptive names; an enum because its store doesn't alias the lists' counts).
enum eGraphicsList {
    GRAPHICSLIST_FREE = 0,
    GRAPHICSLIST_USED = 1,
    GRAPHICSLIST_DELETED = 2, // deleted once the frames that draw it are done
    GRAPHICSLIST_NONE = 3
};

// One node of the manager's four-list pool (0x14 bytes). List 3 is the unlinked state.
struct tGraphicsNode {
    /* 0x00 */ tGraphicsNode* Next;
    /* 0x04 */ tGraphicsNode* Prev;
    /* 0x08 */ cGridMesh* Object; // deleted through its virtual destructor
    /* 0x0C */ eGraphicsList ListIndex;
    /* 0x10 */ unsigned int LastFrame;
};

// One strip of a grid mesh's packed vertex data (SSX 3's, unnamed there). Size 0x10.
struct tGridStrip {
    /* 0x0 */ int cnt;
    /* 0x4 */ short* Verts; // 16-bit fixed point
    /* 0x8 */ short* Uvs; // 4.12 fixed point
    /* 0xC */ short* Colours;
};

// The grid mesh base class (vtable pointer at 0). SSX 3's names and slots; pure in retail's vtable.
class cGridMesh {
public:
    virtual ~cGridMesh();
    virtual bool IsOk() = 0; // slot 1
    virtual void Update(t3Vector* verts) = 0; // slot 2
    virtual void Update(t2Vector* uvs) = 0; // slot 3
    virtual void Update(t3Vector* verts, t3Vector* colours) = 0; // slot 4
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs) = 0; // slot 5
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix) = 0; // slot 6
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix) = 0; // slot 7
};

// The PS2 grid mesh. Only what the destructor uses is declared.
class cPS2GridMesh : public cGridMesh {
public:
    cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags);
    virtual ~cPS2GridMesh();

    virtual bool IsOk(); // slot 1 (SSX 3's name and slot)
    virtual void Update(t3Vector* verts); // slot 2 (SSX 3's, packs the vertices into the buffer not in use)
    virtual void Update(t2Vector* uvs); // slot 3 (the same for the UVs)
    virtual void Update(t3Vector* verts, t3Vector* colours); // slot 4 (the vertices and their colours)
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs); // slot 5 (SSX 3's: all three)
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix); // slot 6 (SSX 3's: renders with the first material's texture)
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix); // slot 7

    int GetPacketSize(int numStrip, int stripLen); // splits the strips into chunks; returns one buffer's size (SSX 3's name)
    void BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem); // points the strips into mem (SSX 3's name)
    // Unnamed, SSX 3's names (this is unused here: the scales are constants).
    void PackUv(short* uvs, int index, const t2Vector& uv); // packs a UV to 4.12 fixed point
    void PackColour(short* colours, int index, const t3Vector& colour); // packs a colour to 16-bit fixed point (SSX 3's name; Tricky's takes three floats)
    void PackVertex(short* verts, int index, const t3Vector& pos); // packs a vertex to 16-bit fixed point (Update(verts) calls it)

    /* 0x04 */ struct tGridChunk { // a run of strips that fits one DMA buffer (SSX 3's; GetPacketSize fills these)
        int Size;
        int NumStrips;
        int NumVertices;
    } Chunks[2];
    /* 0x1C */ int NumChunks; // SSX 3's name
    /* 0x20 */ unsigned short m_iWidth; // SSX 3's name
    /* 0x22 */ unsigned short m_iHeight;
    /* 0x24 */ char* m_pMem; // the block that holds the packed vertex data (SSX 3's name)
    /* 0x28 */ int m_ActiveHandle; // the strip buffer last handed to the GS; the other one is updated (SSX 3's name)
    /* 0x2C */ int m_bUpdate; // set once a buffer has new data
    /* 0x30 */ int BufferQwc; // the quadwords of one buffer (SSX 3's name)
    /* 0x34 */ char* Packets[2]; // the two packed vertex buffers in m_pMem (SSX 3's name)
    /* 0x3C */ tGridStrip* Strips[2]; // the two strip buffers (descriptive name)
    /* 0x44 */ int m_iNumStrip; // height - 1
    /* 0x48 */ int m_iStripLen; // width * 2
    /* 0x4C */ cPS2GraphicsMan* m_pGfxMan;
    /* 0x50 */ bool mbOK; // IsOk returns it
    /* 0x54 */ tGraphicsNode* Node; // the node in the graphics manager's pool that DeleteGridMesh frees
};

// The GS DIMX register: a 4x4 dither matrix of 3-bit entries, each followed by a reserved bit (as in SSX 3).
struct tGS_DIMX {
    unsigned long DM00 : 3;
    unsigned long DM00Reserved : 1;
    unsigned long DM01 : 3;
    unsigned long DM01Reserved : 1;
    unsigned long DM02 : 3;
    unsigned long DM02Reserved : 1;
    unsigned long DM03 : 3;
    unsigned long DM03Reserved : 1;
    unsigned long DM10 : 3;
    unsigned long DM10Reserved : 1;
    unsigned long DM11 : 3;
    unsigned long DM11Reserved : 1;
    unsigned long DM12 : 3;
    unsigned long DM12Reserved : 1;
    unsigned long DM13 : 3;
    unsigned long DM13Reserved : 1;
    unsigned long DM20 : 3;
    unsigned long DM20Reserved : 1;
    unsigned long DM21 : 3;
    unsigned long DM21Reserved : 1;
    unsigned long DM22 : 3;
    unsigned long DM22Reserved : 1;
    unsigned long DM23 : 3;
    unsigned long DM23Reserved : 1;
    unsigned long DM30 : 3;
    unsigned long DM30Reserved : 1;
    unsigned long DM31 : 3;
    unsigned long DM31Reserved : 1;
    unsigned long DM32 : 3;
    unsigned long DM32Reserved : 1;
    unsigned long DM33 : 3;
    unsigned long DM33Reserved : 1;
};

// descriptive name: a window rectangle in whole pixels, kept in the draw state manager's cache (8 bytes).
struct tWindowRect {
    /* 0x0 */ unsigned short X;
    /* 0x2 */ unsigned short Y;
    /* 0x4 */ unsigned short W;
    /* 0x6 */ unsigned short H;
};

// The two lighting matrices SetLightMats takes (SSX 3's name; no other member known).
struct tLightMats {
    /* 0x00 */ t4Matrix Matrix0;
    /* 0x40 */ t4Matrix Matrix1;
};

// A vertex of a line strip (SSX 3's name and layout; size 0x30).
struct tBxVertex {
    /* 0x00 */ float U;
    /* 0x04 */ float V;
    /* 0x08 */ float Q;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ unsigned int R;
    /* 0x14 */ unsigned int G;
    /* 0x18 */ unsigned int B;
    /* 0x1C */ unsigned int A;
    /* 0x20 */ t4Vector Position;
};

// The draw state's matrices are copied with eight ld/sd pairs, as a plain structure is, where t4Matrix's own
// assignment copies its rows with lq/sq. Descriptive name; the animation frames' tFrameMatrix
// (object/animobject.h) is the same kind of type.
struct __attribute__((aligned(8))) tDrawMatrix {
    // For the VU0 operators.
    const t4Matrix& matrix() const { return *reinterpret_cast<const t4Matrix*>(this); }
    void set(const t4Matrix& m) { *this = *reinterpret_cast<const tDrawMatrix*>(&m); }

    // Descriptive name: makes it the identity, column by column as t4Matrix's sixteen-element constructor does.
    void identity()
    {
        M[0][0] = 1.0f;
        M[1][0] = 0.0f;
        M[2][0] = 0.0f;
        M[3][0] = 0.0f;
        M[0][1] = 0.0f;
        M[1][1] = 1.0f;
        M[2][1] = 0.0f;
        M[3][1] = 0.0f;
        M[0][2] = 0.0f;
        M[1][2] = 0.0f;
        M[2][2] = 1.0f;
        M[3][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][3] = 0.0f;
        M[2][3] = 0.0f;
        M[3][3] = 1.0f;
    }

    float M[4][4];
};

// The two lighting matrices as the graphics manager keeps them: 8-byte aligned, unlike tLightMats.
struct tDrawLightMats {
    tDrawMatrix Matrix[2];
};

// The pieces the vertex transforms take (descriptive names).
struct tFloat3 {
    float X, Y, Z;
};
struct tVertexColour {
    float R, G, B, A;
};
struct tVertexUV {
    float U, V;
};

// What the draw state's members say (Tricky's names, descriptive there too).
enum eGMDepthTest {
    GM_DEPTHTEST_GREATER = 0, // nearer than what is there
    GM_DEPTHTEST_GEQUAL = 1,
    GM_DEPTHTEST_ALWAYS = 2,
};
enum eGMAlphaTest {
    GM_ALPHATEST_NONE = 0,
    GM_ALPHATEST_LESS = 1,
    GM_ALPHATEST_GREATER = 2,
};
enum eGMTextureClamp {
    GM_CLAMP_REPEAT = 0,
    GM_CLAMP_EDGE = 1,
};

// The programs that VU1 draws with (Tricky's names).
enum eVu1Shader {
    SHADER_NONE = 0,
    SHADER_PATCH_8X8 = 1,
    SHADER_PATCH_6X6 = 2,
    SHADER_PATCH_4X4 = 3,
    SHADER_PATCH_MIXED = 4,
    SHADER_MODEL = 5,
    SHADER_PARTICLES = 6,
    SHADER_SNOW = 7,
    SHADER_CHARACTER = 8,
    SHADER_CHARACTER_SHADOW = 9,
};

// Which variant of the shader's program, what SetupDrawState compares (descriptive name).
enum eVu1Program {
    VU1PROGRAM_DEFAULT = 0,
};

// This game's draw state (Tricky's tPS2DrawState is another one): what the graphics manager is asked for and the draw
// state manager (render/bxps2tex) compares and caches. Size 0x44. The members ending in 1 and 2 are the two GS
// contexts'.
struct tRenderState {
    /* 0x00 */ int AlphaSort;
    /* 0x04 */ int AlphaSortKey;
    /* 0x08 */ int DrawLayer;
    /* 0x0C */ eVu1Shader Shader;
    /* 0x10 */ eVu1Program Program;
    /* 0x14 */ int TextureClamp1;
    /* 0x18 */ int BlendMode1;
    /* 0x1C */ int DepthMask1;
    /* 0x20 */ eGMDepthTest DepthTest1;
    /* 0x24 */ int AlphaTest1;
    /* 0x28 */ float AlphaReference1;
    /* 0x2C */ int TextureClamp2;
    /* 0x30 */ int BlendMode2;
    /* 0x34 */ int DepthMask2;
    /* 0x38 */ eGMDepthTest DepthTest2;
    /* 0x3C */ int AlphaTest2;
    /* 0x40 */ float AlphaReference2;
};

// One view's matrices, from the graphics manager's ViewMatrix to its ScreenOffset; the draw state manager caches them
// per draw call (render/bxps2tex). The member names are SSX Tricky's cPS2GraphicsMan's. Size 0x180.
struct tDeferViewState {
    /* 0x000 */ tDrawMatrix ViewMatrix;          // a copy of the matrix stack's top (ApplyView)
    /* 0x040 */ tDrawMatrix GuardBandProjMatrix;
    /* 0x080 */ tDrawMatrix GuardBandMatrix;     // GuardBandProjMatrix * ViewMatrix
    /* 0x0C0 */ t4Vector GuardBandScale;
    /* 0x0D0 */ t4Vector GuardBandOffset;
    /* 0x0E0 */ tDrawMatrix ProjMatrix;
    /* 0x120 */ tDrawMatrix CurrentNetMatrix;    // ProjMatrix * ViewMatrix, what points are projected with
    /* 0x160 */ t4Vector ScreenScale;            // clip space to GS pixels, scale
    /* 0x170 */ t4Vector ScreenOffset;           // and offset
};

// A transformed vertex in the graphics manager's array (descriptive names). Size 0x30.
struct tClipVertex {
    t4Vector Position; // on the screen; w is 1 / w
    tVertexColour Colour;
    float U, V; // divided by w
    char Unknown28[4];
    int Code; // the clip outcode
};

// A rectangle of a view in whole pixels (descriptive names).
struct tViewRect {
    int X, Y, W, H;
};

// An entry of a view's flare queue, as QueueFlare leaves it and SetUpFlares fills it in (descriptive names).
// Size 0x100.
struct tFlareLight {
    struct tLightRecord* Light; // what was queued (render/lightman.h)
    int X; // on the screen
    int Y;
    float Depth;
    unsigned int Limit; // the z that is in front of it
    float Intensity;
    char Unknown18[4];
    t3Vector Colour;
    int BlockX; // the block of the z buffer to read
    int BlockY;
    int ReadX; // the light in the block read
    int ReadY;
    const unsigned char* Data; // 24 bits a pixel
    char Unknown3C[4];
    t4Vector Centre[4]; // a place for each of the three squares, and one unused
    t4Vector Sizes[4];
    t4Vector Skews[4];
};

// A view's sun record (descriptive names; SSX Tricky's counterpart is tLensSun, object/lensfx.h, laid out
// differently). Size 0x380.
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
    t2Vector Points[50];
    struct {
        float Intensity;
        float Length;
    } Rays[51];
    t4Vector GlareCentre;
    t4Vector GlareSize;
    t4Vector GlareSkew;
};

// The state of a packet buffer (SSX Tricky's declaration, whose names are descriptive).
enum eVifBufState {
    VIFBUF_FREE = 0,
    VIFBUF_FILLING = 1,
    VIFBUF_READY = 2,  // queued for the render thread
    VIFBUF_SENDING = 3 // its DMA is running
};

// The PS2 graphics manager (SSX Tricky's and SSX 3's cPS2GraphicsMan). This game's has no virtual table and no base
// class: the viewport and matrix stacks and the forwarding that are in Tricky's class are in a second object here
// (cGraphicsMan, render/graphicsman.h), which calls this one. There is one, gPS2GraphicsMan, defined in
// render/graphicsman. Names are Tricky's for the members and methods that do the same job there.
class cPS2GraphicsMan {
public:
    // Project vertices into the Vertices array; positions of four or three floats, with or without colours (white
    // without) and texture coordinates.
    void TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours);
    void TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours, const tVertexUV* uvs);
    void TransformVertices(int count, const t4Vector* positions);
    void TransformVertices(int count, const tFloat3* positions);
    void TransformVertices(int count, const tFloat3* positions, int unused, const tVertexUV* uvs);
    void TransformVertices(int count, const t4Vector* positions, int unused, const tVertexUV* uvs);
    void Init(); // sets everything up (Tricky's Init)
    void SetDitherMatrix(const long* fields); // Tricky's SetDitherMatrix
    void EnumerateDisplayModes(); // makes the list of display modes
    void FillRect(const int* rect, const float* colour); // fills a rectangle of the frame buffer
    void ReadFlareDepth(); // reads the z buffer back under the lens flare queues
    int ApplyDisplayMode(int width, int height, int frameFormat, int zFormat, int one, int interlaced, int zero);
    int IsZFormatCompatible(int frameFormat, int zFormat);
    void OnGSInterrupt(); // the vertical blank
    void OnDMAInterrupt(); // the end of a transfer
    int RunDmaKickThread(); // the kick thread
    void FlipDisplayBuffers(int a, int b);
    int CopyFrameBuffer(int a, int b, int c, int d, int e, int f);
    void CopyImage(int a, int b, int c, int d, int width, int e, int f, int g); // copies within GS memory
    int UploadImage(int a, int b, int c, int d, int e);
    void UploadImageRows(int a, int b, int c, int d, int width, int e, int f, int g);
    void QueueImageUpload(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay); // queued
    void SetDefaultDrawState(); // the default draw state
    void func_001C5350();
    int ClipBoxToView(const t4Vector& min, const t4Vector& max);
    int ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max);
    // Tricky's ClipBoundBox. 1 when the box is out of view of the matrix (render/ps2bezierman).
    int ClipBoundBox(const t4Vector& min, const t4Vector& max, const tDrawMatrix& matrix);
    t4Vector ProjectToScreen(const t4Vector& v);
    t4Vector ProjectToClip(const t4Vector& v);
    void InitFlareQueues(); // makes the buffer of the flare queues
    void SetFlareView(int view);
    void freeFlareReadBuffer(); // frees it
    void ClearFlareQueues();
    void DrawTransformedStrip(int count, const int* indices); // draws the vertices named
    void ClipPolygonByPlane(int a, int b, int c);           // one triangle, clipped
    bool ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes); // Tricky's ClipLineSegment
    void DrawClippedStrip(int count, const int* indices, int clip);
    void QueueFlare(struct tLightRecord* light, float depth);
    void SetUpFlares(); // draws what QueueFlare queued
    void Purge(); // shuts the drawing down
    // What render/graphicsman's texture functions call; the names of the arguments are SSX 3's where known.
    int AddTexture(void* pixels, int width, int height, int mipmaps, int bits, const char* name, void* palette,
                      int one, int type);
    int AddLockedFrameTexture(int width, int height, int one);
    int GetTextureWidth(int textureId); // the texture's width
    int GetTextureHeight(int textureId); // and height
    // What ai/boarderrender's copies of the inline forwarders call.
    void LockFrameToTexture(int index);
    void ShadowClearLockTexture(int textureId, const tARGB& colour); // clears a frame texture to a colour
    // The same function as ai/boarderrender's forwarder still declares it (its arguments pass straight through).
    void RestoreFrameLock(); // queues a DMA packet
    void SetDepthMask(int value, int one);
    void SetAlphaSort(int value, int value2);
    void RenderPointStrip(int count, const tBxVertex* vertices); // draws the transformed vertices
    void RenderParticleEmitter(const tParticleEmitter& emitter); // Tricky's RenderParticleEmitter
    void RenderSnowBoxFlakes(const tSnowBoxData& data);       // Tricky's RenderSnowBoxFlakes
    void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                       const tARGB& colour);
    void SetTexture(int textureId, int context);
    void SetBlendMode(int value, int one);
    void SetPixelTest(int value, int value2, float f, int one); // where the float sits in the list is a guess
    void SetDrawLayer(int layer);
    void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's RenderLineStrip
    void DrawMenuStrip(int count, const tBxVertex* vertices); // projects, clips and draws a strip
    // What main/loadmodules calls; the arguments are what it passes.
    int IsFrameReady(); // nonzero once the drawing is taken over by the caller
    int isRenderThreadIdle(); // and once it is given back
    void DrawFrame();
    void InitTextures(int value);
    void UploadTextures();
    void PurgeTextures();
    void SetTextureClamp(int value, int one);
    void SetViewportPerspective(float x, float y, float w, float h, float zNear, float zFar, float fov);
    void ApplyView();
    void SetViewportWindow(float x, float y, float w, float h);
    void SetViewportOrthographic(float x, float y, float w, float h, float zNear, float zFar, float left, float top, float right,
                       float bottom);
    // Descriptive name (an inline of the original, inferred): the view's matrix; the product is made again when
    // it is next needed.
    void setView(const tDrawMatrix& m)
    {
        ScreenView = m;
        NetMatrixValid = 0;
    }

    bool HasQueuedFlares(); // render/bxps2tex draws one more texture while it is true
    void SetVu1Program(int value, int value2); // (5, 0) before a world model is drawn and (0, 0) after
    // Tricky's cPS2GraphicsMan::ComputeNetMatrix, in line in cFont::text.
    void computeNetMatrix()
    {
        if (!NetMatrixValid) {
            NetMatrixValid = 1;
            t4Matrix net = ScreenMatrix.matrix() * ScreenView.matrix();
            ScreenNetMatrix = *reinterpret_cast<tDrawMatrix*>(&net);
        }
    }

    // Tricky's functions of these names, in line in this game: the last filter's colour and the screen's brightness.
    tRGB GetRGBScale()
    {
        tRGB colour;
        colour.R = RGBAScale[0] * (1.0f / 128.0f);
        colour.G = RGBAScale[1] * (1.0f / 128.0f);
        colour.B = RGBAScale[2] * (1.0f / 128.0f);
        return colour;
    }
    void SetRGBScale(tRGB colour)
    {
        RGBAScale[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
        RGBAScale[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
        RGBAScale[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
    }
    void SetFilterBrightness(float brightness) { FilterBrightness = bracket(0.0f, brightness, 2.0f); }

    // Descriptive name: the sides of the screen's box a projected point is outside (all flipped for one behind).
    int screenOutCode(const t4Vector& p) const
    {
        int outside = 0;
        if (p.x() < ScreenBounds[0]) {
            outside = 2;
        }
        if (ScreenBounds[4] < p.x()) {
            outside |= 1;
        }
        if (p.y() < ScreenBounds[1]) {
            outside |= 8;
        }
        if (ScreenBounds[5] < p.y()) {
            outside |= 4;
        }
        if (p.w() < 0.0f) {
            outside ^= 0x2F;
        } else {
            if (p.z() > ScreenBounds[2]) {
                outside |= 0x20;
            }
            if (p.z() < ScreenBounds[6]) {
                outside |= 0x10;
            }
        }
        return outside;
    }

    // Descriptive name: the same again, for pointOutCode. The empty loop left no code, but the registers of the rest
    // depend on it, and TransformVertices has none.
    int projectedOutCode(const t4Vector& p) const
    {
        int outside = 0;
        if (p.x() < ScreenBounds[0]) {
            outside = 2;
        }
        if (ScreenBounds[4] < p.x()) {
            outside |= 1;
        }
        do {
        } while (0);
        if (p.y() < ScreenBounds[1]) {
            outside |= 8;
        }
        if (ScreenBounds[5] < p.y()) {
            outside |= 4;
        }
        if (p.w() < 0.0f) {
            outside ^= 0x2F;
        } else {
            if (p.z() > ScreenBounds[2]) {
                outside |= 0x20;
            }
            if (p.z() < ScreenBounds[6]) {
                outside |= 0x10;
            }
        }
        return outside;
    }

    // Tricky's cPS2GraphicsMan::SetLightMats, in line here.
    void SetLightMats(const tLightMats& mats)
    {
        LightMats.Matrix[0] = reinterpret_cast<const tDrawMatrix&>(mats.Matrix0);
        const tDrawMatrix& colours = reinterpret_cast<const tDrawMatrix&>(mats.Matrix1);
        LightMats.Matrix[1] = colours;
    }

    // Descriptive name: the same for a point of the world.
    int pointOutCode(const t4Vector& point)
    {
        computeNetMatrix();
        t4Vector projected = ScreenNetMatrix.matrix() * point;
        float inverseW = 1.0f / projected.w();
        projected.x() *= inverseW;
        projected.y() *= inverseW;
        projected.w() = inverseW;
        return projectedOutCode(projected);
    }

    /* 0x0000 */ class cPS2TexMan* mTexMan; // the textures (render/bxps2tex)
    /* 0x0004 */ int TextureSet; // whether a texture is set
    /* 0x0008 */ class cPS2DrawStateMan* mDrawStateMan; // the draw states (render/bxps2tex)
    /* 0x000C */ tRenderState State; // the draw state asked for, what setState is given
    /* 0x0050 */ int Texture1; // the two contexts' textures
    /* 0x0054 */ int Texture2;
    /* 0x0058 */ char Unknown58[8];
    /* 0x0060 */ tDeferViewState ViewState; // what SelectViewState is given
    /* 0x01E0 */ tWindowRect Scissor;
    /* 0x01E8 */ float CurrentFOV; // the perspective projection's
    /* 0x01EC */ float CurrentFarZ;
    /* 0x01F0 */ float SortZRange;
    /* 0x01F4 */ char Unknown1F4[0xC];
    /* 0x0200 */ t4Vector SortZScale;
    /* 0x0210 */ int NumDisplayModes;
    /* 0x0214 */ int CurrentDisplayMode;
    /* 0x0218 */ tDisplayMode* DisplayModes;
    /* 0x021C */ int DitherEnable; // set with a 16-bit frame buffer
    /* 0x0220 */ tGS_DIMX DitherMatrix;
    /* 0x0228 */ tBool FilterEnabled; // set to 1 by the set-up
    /* 0x022C */ unsigned int RGBAScale[4]; // the colour of the last filter, 128 for 1.0
    /* 0x023C */ float FilterBrightness; // the debug menu's "Screen Brightness"
    /* 0x0240 */ int FrameWidth; // the screen's width and height
    /* 0x0244 */ int FrameHeight;
    /* 0x0248 */ int mFramePSM; // the frame buffer's PSM
    /* 0x024C */ int mZPSM; // the z buffer's PSM
    /* 0x0250 */ short Interlace; // these three go to sceGsResetGraph
    /* 0x0252 */ short FieldMode;
    /* 0x0254 */ short OutputMode; // 2 is NTSC
    /* 0x0258 */ int FrameBufferWidth; // in 64-pixel units
    /* 0x025C */ int DisplayMagV;
    /* 0x0260 */ int DisplayMagH;
    /* 0x0264 */ int FrameBufferPages;
    /* 0x0268 */ int ZBufferPages;
    /* 0x026C */ int TimerTick;
    /* 0x0270 */ int FrameBufferBase;
    /* 0x0274 */ int DisplayBufferBase;
    /* 0x0278 */ int FrameBufferPage;
    /* 0x027C */ int DisplayBufferPage;
    /* 0x0280 */ volatile int KickState; // the kick thread's state
    /* 0x0284 */ volatile eVifBufState VifBufState[2]; // the two DMA buffers' states
    /* 0x028C */ volatile int ActiveVifBuf; // the buffer being sent
    /* 0x0290 */ volatile int ReadyVifBuf; // the buffer queued next
    /* 0x0294 */ unsigned long* volatile ReadyVifChain; // its packet chain
    void setMinFlipWait(int wait) { MinFlipWait = wait; } // descriptive name
    /* 0x0298 */ int MinFlipWait; // vertical blanks to wait for; also set to 1 when a race ends
    /* 0x029C */ int FlipWaitCount; // vertical blanks since the last flip
    /* 0x02A0 */ int IntcHandlerId;
    /* 0x02A4 */ int DmacHandlerId;
    /* 0x02A8 */ int SemaId;
    /* 0x02AC */ int FrameSemaId;
    /* 0x02B0 */ int ThreadId; // the kick thread
    /* 0x02B4 */ char Unknown2B4[0xC];
    /* 0x02C0 */ char ThreadStack[0x1000]; // the kick thread's
    /* 0x12C0 */ int ZBufferPage; // the page the z buffer starts at
    /* 0x12C4 */ int TextureMemory; // four values the texture manager is set up with
    /* 0x12C8 */ int TextureMemorySize;
    /* 0x12CC */ int High8Memory;
    /* 0x12D0 */ int High8MemorySize;
    /* 0x12D4 */ int ScreenClearColour; // 0x00BBGGRR
    /* 0x12D8 */ char Unknown12D8[8];
    /* 0x12E0 */ tDrawMatrix ScreenView; // the view's matrix, as setView gives it
    /* 0x1320 */ tDrawMatrix ScreenMatrix; // view space to GS coordinates
    /* 0x1360 */ float ScreenBounds[8]; // the screen's least and most, four floats each
    /* 0x1380 */ tDrawMatrix ScreenNetMatrix; // the product of the two
    /* 0x13C0 */ int NetMatrixValid; // set once the product is made
    /* 0x13C4 */ tBool Widescreen; // 1 for 16/9 (the debug menu's "Aspect Ratio")
    /* 0x13C8 */ char Unknown13C8[8];
    /* 0x13D0 */ tDrawLightMats LightMats; // the lighting matrices, copied from a tLightMats
    /* 0x1450 */ tClipVertex* Vertices; // the transformed vertices, 500 of them
    /* 0x1454 */ int NumVertices;
    /* 0x1458 */ unsigned long* VifPtr; // where the next packet goes
    /* 0x145C */ unsigned long* VifBuff; // where the frame's packets start
    /* 0x1460 */ char* VifBuffMem; // the block the two DMA buffers are cut from
    /* 0x1464 */ char* VifBuffBase; // the first of the two DMA buffers
    /* 0x1468 */ int CurrentVifBuf; // the buffer being filled
    /* 0x146C */ unsigned long* LensVifBuff; // the flare packets' buffer (tag "Lens VifBuff")
    /* 0x1470 */ float BrightnessScale; // 1 plus the screen brightness
    /* 0x1474 */ int FlareView; // the view being drawn
    /* 0x1478 */ tViewRect FlareViewRects[2][2]; // per buffer and view
    /* 0x14B8 */ int NumFlares[2][2];
    /* 0x14C8 */ char Unknown14C8[8];
    /* 0x14D0 */ tFlareLight FlareLights[2][2][10]; // per buffer and view
    /* 0x3CD0 */ tFlareSun FlareSuns[2][2];
    /* 0x4AD0 */ char* FlareReadBuffer;
};
extern cPS2GraphicsMan gPS2GraphicsMan; // descriptive name

// Writes GS line primitives into a packet (SSX 3's class and names; size 0x10 here). RenderLineStrip calls its members
// and retail emits them at the end of the file, so they are inlines defined after it.
class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);
    ~cLineBuilder(); // closes the packet and queues it with the current draw state
    void AddVertex(const tBxVertex& vertex, const t4Vector& pos);
    void BeginStrip(const tBxVertex& vertex, const t4Vector& pos);

    /* 0x0 */ unsigned long** mppPacket;
    /* 0x4 */ unsigned long* DMATag;      // the packet's header, reserved by the first strip
    /* 0x8 */ unsigned long* CurrentPrim; // the open strip's tag
    /* 0xC */ int StripLen;               // the open strip's vertex count
};

// The GS (cause 2) and DMA channel 1 interrupt handlers; arg is the graphics manager.
int GSInterruptHandler(int cause, void* arg, void* addr);
int DMAInterruptHandler(int channel, void* arg, void* addr);

extern "C" void SetDisplayMode(cPS2GraphicsMan* graphics, int index); // sets the display mode
extern "C" void clearFlareCounts(cPS2GraphicsMan* graphics);

#endif /* RENDER_PS2GRAPHICSMAN_H */
