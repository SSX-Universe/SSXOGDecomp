#include "common.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "math/eamath.h"
#include "math/vector2.h"
#include "realmem.h"
#include "shape.h"
#include "stdarg.h"
#include "string.h"
#include "bxassert.h"
#include "render/unknown295e90.h"
#include "util/menu.h"

// The rest of cFont (the constructors, loadFont and purge are the unit before). SSX Tricky's render/font has the
// same start (linkFont, findChar, textExtent, charAdvance); from there this game's differs: the text functions are
// variadic and all end in two functions that draw a string themselves, where Tricky calls its graphics manager's
// DrawString3D, and there are no centred or right-aligned versions and no typed-text classes.

extern "C" {
int func_0025E858(char* dest, const char* format, va_list args); // vsprintf
int USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args); // the same for 16-bit text
// Adds a finished packet to the draw list (Tricky's cPS2GraphicsMan::AddDMAToWorld).
}

// The bits of a float as an integer (descriptive name; Tricky's sources have the same helper).
static inline int floatBits(float value)
{
    return *reinterpret_cast<int*>(&value);
}

INCLUDE_ASM("render/font", linkFont__5cFontPCcii);
#ifdef SKIP_ASM
// Copies the file's glyph table, adding advance to every glyph's, then downloads its texture. The glyphs are always
// the packed ones of 11 bytes (Tricky looks at the file's version).
void cFont::linkFont(const char* data, int advance, int offsetY)
{
    const tFontFile* file = reinterpret_cast<const tFontFile*>(data);
    ASSERT(file->Magic == 0x53544E46); // "FNTS"

    OffsetX = file->OffsetX;
    OffsetY = file->OffsetY + offsetY;
    NumGlyphs = file->NumGlyphs;
    Glyphs = new ("Glyphs", MemFlags) tGlyph[NumGlyphs];

    const tPackedGlyph* src = reinterpret_cast<const tPackedGlyph*>(data + file->GlyphTableOffset);
    for (int i = 0; i < NumGlyphs; i++) {
        Glyphs[i].code = src[i].code[0] + (src[i].code[1] << 8);
        Glyphs[i].width = src[i].width;
        Glyphs[i].height = src[i].height;
        Glyphs[i].u = src[i].u[0] + (src[i].u[1] << 8);
        Glyphs[i].v = src[i].v[0] + (src[i].v[1] << 8);
        Glyphs[i].advance = src[i].advance + advance;
        Glyphs[i].xoffset = src[i].xoffset;
        Glyphs[i].yoffset = src[i].yoffset;
    }

    LastLinearCode = FirstCode = Glyphs[0].code;
    MaxCharHeight = 0;
    for (int i = 0; i < NumGlyphs; i++) {
        int code = Glyphs[i].code;
        if (i != 0 && code == LastLinearCode + 1) {
            LastLinearCode = code;
        }
        int height = Glyphs[i].height + Glyphs[i].yoffset;
        if (MaxCharHeight < height) {
            MaxCharHeight = height;
        }
    }
    downloadTexture(reinterpret_cast<const SHAPE*>(data + file->ShapeOffset));
}
#endif

INCLUDE_ASM("render/font", findChar__C5cFonti);
#ifdef SKIP_ASM
// Codes up to LastLinearCode index Glyphs directly; the rest are sorted and binary searched.
const tGlyph* cFont::findChar(int code) const
{
    if (code < FirstCode) {
        return 0;
    }
    if (code <= LastLinearCode) {
        return Glyphs + code - FirstCode;
    }
    int low = LastLinearCode - FirstCode;
    int high = NumGlyphs;
    do {
        int mid = (low + high) >> 1;
        const tGlyph* glyph = &Glyphs[mid];
        if (code == glyph->code) {
            return glyph;
        }
        if (code < glyph->code) {
            high = mid;
        } else {
            low = mid + 1;
        }
    } while (low < high);
    return 0;
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontPCcP5tRectf);
#ifdef SKIP_ASM
// The bounds of str at the given scale; returns the width.
int cFont::textExtent(const char* str, tRect* rect, float scale) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0;
    box->Y = 0;
    box->W = 0;
    box->H = 0;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    float x = OffsetX * scaleX;
    float y = OffsetY * scaleY;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(static_cast<unsigned char>(*str));
        if (glyph) {
            int left = box->X;
            int glyphLeft = static_cast<int>(EA::Math::fFloor(x + glyph->xoffset * scaleX));
            box->X = left < glyphLeft ? left : glyphLeft;
            int top = box->Y;
            int glyphTop = static_cast<int>(EA::Math::fFloor(y + (glyph->yoffset + glyph->height) * scaleY));
            box->Y = top < glyphTop ? top : glyphTop;
            int right = box->W;
            int glyphRight = static_cast<int>(EA::Math::fCeil(x + (glyph->xoffset + glyph->width) * scaleX));
            box->W = right > glyphRight ? right : glyphRight;
            int bottom = box->H;
            int glyphBottom = static_cast<int>(EA::Math::fCeil(y + glyph->yoffset * scaleY));
            box->H = bottom > glyphBottom ? bottom : glyphBottom;
            x += glyph->advance * scaleX;
        }
    }
    box->W -= box->X;
    box->H -= box->Y;
    return box->W;
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontPCUsP5tRectf);
#ifdef SKIP_ASM
// The bounds of str at the given scale; returns the width.
int cFont::textExtent(const unsigned short* str, tRect* rect, float scale) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0;
    box->Y = 0;
    box->W = 0;
    box->H = 0;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    float x = OffsetX * scaleX;
    float y = OffsetY * scaleY;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(*str);
        if (glyph) {
            int left = box->X;
            int glyphLeft = static_cast<int>(EA::Math::fFloor(x + glyph->xoffset * scaleX));
            box->X = left < glyphLeft ? left : glyphLeft;
            int top = box->Y;
            int glyphTop = static_cast<int>(EA::Math::fFloor(y + (glyph->yoffset + glyph->height) * scaleY));
            box->Y = top < glyphTop ? top : glyphTop;
            int right = box->W;
            int glyphRight = static_cast<int>(EA::Math::fCeil(x + (glyph->xoffset + glyph->width) * scaleX));
            box->W = right > glyphRight ? right : glyphRight;
            int bottom = box->H;
            int glyphBottom = static_cast<int>(EA::Math::fCeil(y + glyph->yoffset * scaleY));
            box->H = bottom > glyphBottom ? bottom : glyphBottom;
            x += glyph->advance * scaleX;
        }
    }
    box->W -= box->X;
    box->H -= box->Y;
    return box->W;
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontc);
#ifdef SKIP_ASM
// How far ch moves the position on, 0 when the font doesn't have it.
int cFont::charAdvance(char ch) const
{
    const tGlyph* glyph = findChar(static_cast<unsigned char>(ch));
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontUs);
#ifdef SKIP_ASM
int cFont::charAdvance(unsigned short ch) const
{
    const tGlyph* glyph = findChar(ch);
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("render/font", downloadTexture__5cFontPC5SHAPE);
#ifdef SKIP_ASM
// Uploads the font's 4-bit image to a square texture, with a white palette whose alpha ramps from clear to solid.
void cFont::downloadTexture(const SHAPE* shape)
{

    int size = 1;
    do {
        size <<= 1;
    } while (!(shape->height < size));
    TextureHeight = TextureWidth = shape->width < size ? size : shape->width;

    char* pixels = new ("FontTemp", MemFlags ? 0 : 0x10) char[TextureWidth * TextureHeight];
    char* palette = new ("FontPalTemp", MemFlags ? 0 : 0x10) char[0x400];
    MEM_fill(pixels, 0, TextureWidth * TextureHeight);
    MEM_fill(pixels, 0, 0x400); // the palette was probably meant

    const unsigned char* src = reinterpret_cast<const unsigned char*>(shape + 1);
    char* dest = pixels;
    for (int y = 0; y < shape->height; y++) {
        for (int x = 0; x < shape->width / 2; x++) {
            *dest = *src & 0xF;
            dest++;
            *dest = *src >> 4;
            dest++;
            src++;
        }
        dest += TextureWidth - shape->width;
    }

    for (int i = 0; i < 16; i++) {
        palette[i * 4 + 1] = 0x80;
        palette[i * 4 + 2] = 0x80;
        palette[i * 4 + 0] = 0x80;
        palette[i * 4 + 3] = (i << 7) / 15;
    }

    TextureID = D_00295E90.func_001BE688(pixels, TextureWidth, TextureHeight, 0, 4, "font", palette, 1, 0);
    delete[] pixels;
    delete[] palette;
}
#endif

INCLUDE_ASM("render/font", text__5cFontiiPCce);
#ifdef SKIP_ASM
// 26.8%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::text(int x, int y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A16B0(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", text__5cFontiiPCUse);
#ifdef SKIP_ASM
// 26.8%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::text(int x, int y, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A1718(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCce);
#ifdef SKIP_ASM
// 71.6%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::text(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A16B0(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCUse);
#ifdef SKIP_ASM
// 71.6%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::text(float x, float y, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A1718(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfffPCce);
#ifdef SKIP_ASM
// 77.5%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::textf(float scale, float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A16B0(scale, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfffPCUse);
#ifdef SKIP_ASM
// 77.5%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::textf(float scale, float x, float y, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A1718(scale, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfiiPCce);
#ifdef SKIP_ASM
// 67.4%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::textf(float scale, int x, int y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A16B0(scale, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfiiPCUse);
#ifdef SKIP_ASM
// 67.4%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::textf(float scale, int x, int y, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    func_001A1718(scale, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", func_001A1260__5cFontffPCce);
#ifdef SKIP_ASM
// 95.5%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::func_001A1260(float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    func_0025E858(buffer, format, args);

    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    text(x + 2.0f, y + 2.0f, buffer, 1.0f);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    text(x, y, buffer, 1.0f);
}
#endif

INCLUDE_ASM("render/font", func_001A1368__5cFontffPCUse);
#ifdef SKIP_ASM
// 95.5%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::func_001A1368(float x, float y, const unsigned short* format, ...)
{
    unsigned short buffer[0x800];
    va_list args;
    va_start(args, format);
    USTR_vsprintf(buffer, format, args);

    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    text(x + 2.0f, y + 2.0f, buffer, 1.0f);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    text(x, y, buffer, 1.0f);
}
#endif

INCLUDE_ASM("render/font", func_001A1470__5cFontfffPCce);
#ifdef SKIP_ASM
// 93.9%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::func_001A1470(float scale, float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    func_0025E858(buffer, format, args);

    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    text(x + 2.0f, y + 2.0f, buffer, scale);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", func_001A1578__5cFontfffPCUse);
#ifdef SKIP_ASM
// 93.9%: retail's prologue also stores the float argument registers (swc1 $f12/$f14/$f16/$f18, or the odd ones after
// the named floats) next to the integer ones; ee-991111 never writes those stores (tried -O0 to -O2, -mdouble-float,
// -mfp32, old-style varargs). The rest is the same.
void cFont::func_001A1578(float scale, float x, float y, const unsigned short* format, ...)
{
    unsigned short buffer[0x800];
    va_list args;
    va_start(args, format);
    USTR_vsprintf(buffer, format, args);

    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    text(x + 2.0f, y + 2.0f, buffer, scale);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", func_001A1680__5cFontffPCcPc);
#ifdef SKIP_ASM
void cFont::func_001A1680(float x, float y, const char* format, va_list args)
{
    func_001A16B0(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", func_001A1698__5cFontffPCUsPc);
#ifdef SKIP_ASM
void cFont::func_001A1698(float x, float y, const unsigned short* format, va_list args)
{
    func_001A1718(1.0f, x, y, format, args);
}
#endif

INCLUDE_ASM("render/font", func_001A16B0__5cFontfffPCcPc);
#ifdef SKIP_ASM
void cFont::func_001A16B0(float scale, float x, float y, const char* format, va_list args)
{
    char buffer[0x800];
    func_0025E858(buffer, format, args);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", func_001A1718__5cFontfffPCUsPc);
#ifdef SKIP_ASM
void cFont::func_001A1718(float scale, float x, float y, const unsigned short* format, va_list args)
{
    unsigned short buffer[0x800];
    USTR_vsprintf(buffer, format, args);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCcf);
#ifdef SKIP_ASM
// 84.9%: the same steps. Retail reads the matrix product back through its address and copies it with two registers,
// keeps the 1.0f and half constants and the colours in other registers, and builds the packet header in another
// order. math/matrix.h's operator* is Tricky's; this game's may be written differently.
// Draws str at (x, y) as one GS sprite per glyph: each glyph's centre is projected and its size divided by w
// (the perspective half of Tricky's cPS2GraphicsMan::DrawString3D).
void cFont::text(float x, float y, const char* str, float scale)
{
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
    D_00295E90.func_0011ECD8(TextureID, 1);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    float scaleU = 1.0f / TextureHeight;
    float scaleV = 1.0f / TextureWidth;
    D_002913B0.computeNetMatrix();
    unsigned long* start = D_002913B0.VifPtr;
    unsigned long* out = start + 10;
    int count = 0;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(static_cast<unsigned char>(*str));
        if (glyph) {
            count++;
            int u = glyph->u;
            int v = glyph->v;
            t2Vector uv0(u * scaleU, v * scaleV);
            t2Vector uv1((u + glyph->width) * scaleU, (v + glyph->height) * scaleV);
            t2Vector half(glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
            t4Vector centre(x + glyph->xoffset * scaleX + half.Vector.X, y + glyph->yoffset * scaleY + half.Vector.Y,
                            gShapeRenderer.Depth, 1.0f);
            t4Vector projected = D_002913B0.ScreenNetMatrix.matrix() * centre;
            float inverseW = 1.0f / projected.w();
            projected.x() *= inverseW;
            projected.y() *= inverseW;
            projected.w() = inverseW;
            t4Vector extent(D_002913B0.ScreenMatrix.M[0][0] * half.Vector.X * inverseW,
                            D_002913B0.ScreenMatrix.M[1][1] * half.Vector.Y * inverseW, 0.0f, 0.0f);
            t4Vector topLeft = projected - extent;
            t4Vector bottomRight = projected + extent;
            *out++ = floatBits(uv0.Vector.X) | static_cast<long>(floatBits(uv0.Vector.Y)) << 32;
            *out++ = static_cast<int>(topLeft.x()) | static_cast<long>(static_cast<int>(topLeft.y())) << 16 |
                     static_cast<long>(static_cast<int>(topLeft.z() * topLeft.w())) << 32;
            *out++ = floatBits(uv1.Vector.X) | static_cast<long>(floatBits(uv1.Vector.Y)) << 32;
            *out++ = static_cast<int>(bottomRight.x()) | static_cast<long>(static_cast<int>(bottomRight.y())) << 16 |
                     static_cast<long>(static_cast<int>(bottomRight.z() * bottomRight.w())) << 32;
            x += glyph->advance * scaleX;
        }
    }
    ASSERT(count < 0x7FF);
    start[0] = (count * 2 + 4) | 0x10000000;
    start[1] = 0;
    start[2] = 0;
    start[3] = static_cast<unsigned long>(static_cast<unsigned int>(count * 2 + 3) | 0x50000000) << 32;
    start[4] = 0x2400000000000001;
    start[5] = 0x10;
    start[6] = 0x56;
    start[7] = static_cast<long>(static_cast<int>(gShapeRenderer.Colour.R * 128.0f)) |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.G * 128.0f)) << 8 |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.B * 128.0f)) << 16 |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.A * 128.0f)) << 24 |
               static_cast<long>(floatBits(1.0f)) << 32;
    start[8] = static_cast<unsigned long>(count) | (1UL << 15) | (1UL << 58) | (4UL << 60);
    start[9] = 0x5252;
    D_002913B0.VifPtr = out + 2;
    D_002913B0.Unknown08->AddDMA(start, out, 0);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCUsf);
#ifdef SKIP_ASM
// 84.9%: the same steps. Retail reads the matrix product back through its address and copies it with two registers,
// keeps the 1.0f and half constants and the colours in other registers, and builds the packet header in another
// order. math/matrix.h's operator* is Tricky's; this game's may be written differently.
// Draws str at (x, y) as one GS sprite per glyph: each glyph's centre is projected and its size divided by w
// (the perspective half of Tricky's cPS2GraphicsMan::DrawString3D).
void cFont::text(float x, float y, const unsigned short* str, float scale)
{
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
    D_00295E90.func_0011ECD8(TextureID, 1);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    float scaleU = 1.0f / TextureHeight;
    float scaleV = 1.0f / TextureWidth;
    D_002913B0.computeNetMatrix();
    unsigned long* start = D_002913B0.VifPtr;
    unsigned long* out = start + 10;
    int count = 0;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(*str);
        if (glyph) {
            count++;
            int u = glyph->u;
            int v = glyph->v;
            t2Vector uv0(u * scaleU, v * scaleV);
            t2Vector uv1((u + glyph->width) * scaleU, (v + glyph->height) * scaleV);
            t2Vector half(glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
            t4Vector centre(x + glyph->xoffset * scaleX + half.Vector.X, y + glyph->yoffset * scaleY + half.Vector.Y,
                            gShapeRenderer.Depth, 1.0f);
            t4Vector projected = D_002913B0.ScreenNetMatrix.matrix() * centre;
            float inverseW = 1.0f / projected.w();
            projected.x() *= inverseW;
            projected.y() *= inverseW;
            projected.w() = inverseW;
            t4Vector extent(D_002913B0.ScreenMatrix.M[0][0] * half.Vector.X * inverseW,
                            D_002913B0.ScreenMatrix.M[1][1] * half.Vector.Y * inverseW, 0.0f, 0.0f);
            t4Vector topLeft = projected - extent;
            t4Vector bottomRight = projected + extent;
            *out++ = floatBits(uv0.Vector.X) | static_cast<long>(floatBits(uv0.Vector.Y)) << 32;
            *out++ = static_cast<int>(topLeft.x()) | static_cast<long>(static_cast<int>(topLeft.y())) << 16 |
                     static_cast<long>(static_cast<int>(topLeft.z() * topLeft.w())) << 32;
            *out++ = floatBits(uv1.Vector.X) | static_cast<long>(floatBits(uv1.Vector.Y)) << 32;
            *out++ = static_cast<int>(bottomRight.x()) | static_cast<long>(static_cast<int>(bottomRight.y())) << 16 |
                     static_cast<long>(static_cast<int>(bottomRight.z() * bottomRight.w())) << 32;
            x += glyph->advance * scaleX;
        }
    }
    ASSERT(count < 0x7FF);
    start[0] = (count * 2 + 4) | 0x10000000;
    start[1] = 0;
    start[2] = 0;
    start[3] = static_cast<unsigned long>(static_cast<unsigned int>(count * 2 + 3) | 0x50000000) << 32;
    start[4] = 0x2400000000000001;
    start[5] = 0x10;
    start[6] = 0x56;
    start[7] = static_cast<long>(static_cast<int>(gShapeRenderer.Colour.R * 128.0f)) |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.G * 128.0f)) << 8 |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.B * 128.0f)) << 16 |
               static_cast<long>(static_cast<int>(gShapeRenderer.Colour.A * 128.0f)) << 24 |
               static_cast<long>(floatBits(1.0f)) << 32;
    start[8] = static_cast<unsigned long>(count) | (1UL << 15) | (1UL << 58) | (4UL << 60);
    start[9] = 0x5252;
    D_002913B0.VifPtr = out + 2;
    D_002913B0.Unknown08->AddDMA(start, out, 0);
}
#endif

INCLUDE_ASM("render/font", func_001A2390__5cFontPCcfff);
#ifdef SKIP_ASM
void cFont::func_001A2390(const char* format, float x, float y, float value)
{
    const tGlyph* glyph = findChar(*format);
    if (glyph) {
        x -= (glyph->width >> 1) + glyph->xoffset;
        y -= (glyph->height >> 1) + glyph->yoffset;
        func_001A1260(x, y, format, value);
    }
}
#endif

INCLUDE_ASM("render/font", func_001A2470__5cFontPCUsfff);
#ifdef SKIP_ASM
void cFont::func_001A2470(const unsigned short* format, float x, float y, float value)
{
    const tGlyph* glyph = findChar(*format);
    if (glyph) {
        x -= (glyph->width >> 1) + glyph->xoffset;
        y -= (glyph->height >> 1) + glyph->yoffset;
        func_001A1368(x, y, format, value);
    }
}
#endif

// This file's copies of two of the graphics manager's inline functions.
INCLUDE_ASM("render/font", func_001A2550__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_001A2550(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/font", func_001A2570__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001A2570(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("render/font", func_001A2580__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001A2580(void* block)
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

INCLUDE_ASM("render/font", func_001A25E8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void func_001A25E8(void* block)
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
