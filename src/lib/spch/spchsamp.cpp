#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

#endif

INCLUDE_ASM("lib/spch/spchsamp", iSPCH_InitSampleRequest);
#ifdef SKIP_ASM
void iSPCH_InitSampleRequest(SampleRequest* obj)
{
    obj->start = -1;
    obj->length = 0;
    obj->count = 0;
    obj->ids[0] = 0xFF;
    obj->ids[1] = 0xFF;
    obj->ids[2] = 0xFF;
    obj->ids[3] = 0xFF;
}
#endif

INCLUDE_ASM("lib/spch/spchsamp", iSPCH_GetSampleSizeData);
#ifdef SKIP_ASM
// Reads a sample's place, size and parameters from its bank's header. Its end is where the next sample with data
// of its own starts. Returns 0 if the bank doesn't have it.
int iSPCH_GetSampleSizeData(VOXBANKHDR* bank, int index, SampleRequest* out)
{
    int result = 0;
    int done = 0;
    int end = 0;

    iSPCH_InitSampleRequest(out);
    if (index < bank->width) {
        unsigned char* rec = bank->rows;
        int n = bank->flags & VOXBANK_NUMPARMS;
        int stride = n + 2;

        out->count = n;
        rec += index * stride;
        for (int i = 0; i < n; i++) {
            out->ids[i] = rec[i + 2];
        }
        if (rec[0] & 0x80) {
            index = rec[1];
            rec = bank->rows;
            rec += index * stride;
        }
        unsigned char* next = rec + stride;
        int i = index + 1;
        int scale = (bank->scale + 1) << 8;
        int start = (rec[0] << 8) + rec[1];
        start *= scale;
        out->start = start;
        while (done == 0) {
            if (i >= bank->width) {
                done = 1;
                end = bank->end * scale;
            } else if (next[0] & 0x80) {
                next += stride;
                i++;
            } else {
                done = 1;
                end = (next[0] << 8) + next[1];
                end *= scale;
            }
        }
        out->length = end - start;
        result = 1;
    }
    return result;
}
#endif
