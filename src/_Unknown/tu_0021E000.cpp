#include "common.h"
#include "_Unknown/tu_00221A08.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldinttypes.h"
#include "math/matrix.h"
#include "object/counternode.h"
#include "realmem.h"

// The second part of the world intersection file that starts at 0x21BE10 (_Unknown/tu_0021BE10; SSX Tricky's
// _Unknown/tu_00257DC0). cBxCache and cAIFwdDiffCache (intersect/aifwddiff, 0x21DB38-0x21E000) sit in the middle of
// it and have no tail of their own: their inline accessors are in the tail here, so the three units are probably
// one file in this game. The three tests against the course (0x21E000, 0x21E828, 0x21ED18) are not written yet.

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021E000__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP8tIntHint);

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021E828__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021ED18__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord);

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F668__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
// Whether anything solid is hit (Tricky's func_0025C690). The hit names its instance by section and index here.
bool func_0021F668(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    if (func_0021E000(&D_00299CC8, test, info, 0) > 0.0f) {
        return true;
    }
    if (func_0021E828(&D_00299CC8, test, info) > 0.0f) {
        tInstanceRecord* inst = func_002237F8(&D_00299CC8, *reinterpret_cast<const tInstanceId*>(&info->Inst));
        if (inst && (inst->m_iFlags & 0x80)) {
            return true;
        }
    }
    return false;
}
#endif

// The file's tail: its copies of inline functions.
INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F730__17cObjUnknown346488i);
#ifdef SKIP_ASM
bool cObjUnknown346488::func_0021F730(int index)
{
    ASSERT(Header != 0);
    return Groups[index].Group == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F750__15cAIFwdDiffCache);
#ifdef SKIP_ASM
// The accessors of the two cache classes (Tricky has them in intersect/aifwddiff).
tAIFwdDiff* cAIFwdDiffCache::func_0021F750()
{
    return reinterpret_cast<tAIFwdDiff*>(func_0021DD40());
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F770__15cAIFwdDiffCache);
#ifdef SKIP_ASM
tAIFwdDiff* cAIFwdDiffCache::func_0021F770()
{
    return reinterpret_cast<tAIFwdDiff*>(Data);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F778__8cBxCache);
#ifdef SKIP_ASM
int cBxCache::func_0021F778()
{
    return NumSlots;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F780__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::func_0021F780()
{
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F788__FRC8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
// This file's out-of-line copies of two of the vector operators.
t4Vector func_0021F788(const t4Matrix& m, const t4Vector& v)
{
    return m * v;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F7C8__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_0021F7C8(const t4Vector& v, float scale)
{
    return v * scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F7F8__FPv);
#ifdef SKIP_ASM
// This file's two copies of the inline that frees a block: to the pool it came from, or to REAL.
void func_0021F7F8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F860__FPv);
#ifdef SKIP_ASM
void func_0021F860(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
