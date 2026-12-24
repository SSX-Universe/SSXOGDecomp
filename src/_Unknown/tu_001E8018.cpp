#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
extern "C" {
void func_001C51E8(cUnknown2913B0*, int value, int one);
}
#include "object/instanceid.h"
class cObjUnknown346488;
struct tInstanceRecord;
struct tUVScrollModel;
struct tWorldMaterial;
// What the lists hold (descriptive names): the model's index in an instance, its flags and the two tables of
// the course data.
struct tUnknown1E8420Model {
    int Unknown00;
    int Flags;
};
struct tUnknown1E8420Entry {
    tUnknown1E8420Model* Model;
    int Unknown04;
};
struct tUnknown1E8420Instance {
    char Unknown00[0xCC];
    int Model;
};
struct tUnknown1E8420Course {
    char Unknown00[0x18];
    tUnknown1E8420Entry* Models;
    char Unknown1C[4];
    tWorldMaterial* Materials;
};
extern tUnknown1E8420Course D_00299CC8;
tUnknown1E8420Instance* func_002237F8(cObjUnknown346488* course, tInstanceId id);
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8018);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats);
#ifdef SKIP_ASM
// 95%: the same calls; retail keeps the arguments in other registers
// Draws the model of the instance the record names, unless it is hidden.
void func_001E8420(cObjUnknown346488* course, tInstanceRecord* record, const t4Matrix* matrix, tLightMats* lights)
{
    tUnknown1E8420Instance* instance = func_002237F8(course, *reinterpret_cast<tInstanceId*>(record));
    tUnknown1E8420Model* model =
        reinterpret_cast<tUnknown1E8420Course*>(course)->Models[instance->Model].Model;
    if (!(model->Flags & 1)) {
        D_002913B0.func_001CB238(5, 0);
        D_00295E90.func_001BE6D8(reinterpret_cast<tUVScrollModel*>(model), D_00299CC8.Materials,
                                 reinterpret_cast<const tInstanceRecord*>(matrix),
                                 reinterpret_cast<const t4Matrix*>(lights), 0, 0);
        D_002913B0.func_001CB238(0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E84F8);

INCLUDE_ASM("_Unknown/tu_001E8018", _GLOBAL_$I$func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8960__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E8960(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif
