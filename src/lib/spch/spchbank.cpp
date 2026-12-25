#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" void* func_00208820(const char* name, int size);
extern const char D_002BE968[];
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_InitBankMem);
#ifdef SKIP_ASM
// 91.4%: same logic, checked against the assembly; register choice and instruction order differ
// Allocates the bank table once. Returns it.
extern "C" VOXBANKHDR** SPCH_InitBankMem(int count)
{
    if (D_002C5B30 == 0) {
        D_002C5B34 = count;
        D_002C5B30 = static_cast<VOXBANKHDR**>(func_00208820(D_002BE968, count * 4));
        if (D_002C5B30 != 0) {
            for (int i = 0; i < D_002C5B34; i++) {
                D_002C5B30[i] = 0;
            }
        }
    }
    return D_002C5B30;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindInsertPosition);
#ifdef SKIP_ASM
int iSPCH_FindInsertPosition(void)
{
    int result = -1;
    int i;

    for (i = 0; i < D_002C5B34; i++) {
        if (D_002C5B30[i] == 0) {
            result = i;
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindBank);
#ifdef SKIP_ASM
int iSPCH_FindBank(unsigned short id)
{
    short i;

    if (D_002C5B30 != 0) {
        for (i = 0; i < D_002C5B34; i++) {
            if (D_002C5B30[i] != 0 && D_002C5B30[i]->id == id) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_TestSubBankBounds);
#ifdef SKIP_ASM
int iSPCH_TestSubBankBounds(int index, int value)
{
    int result = 0;

    if (D_002C5B30 != 0 && index >= 0) {
        VOXBANKHDR* slot = D_002C5B30[index];
        if (slot->limit != 0xFFFF && value >= 0) {
            result = value < slot->limit;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_FreeBank);
#ifdef SKIP_ASM
void SPCH_FreeBank(int index)
{
    if (D_002C5B30 != 0) {
        D_002C5B30[index] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_AddToQueue);
#ifdef SKIP_ASM
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value)
{
    unsigned int count = slot->count;
    int skip = 0;
    unsigned char* data;
    unsigned char* ring;
    unsigned char pos;

    if (count != 0) {
        data = slotData(slot);
        if (slot->flags & 0xF0) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        pos = ring[0];
        if (pos < count) {
            ring[pos + 1] = value;
        }
        pos++;
        if (!(pos < (unsigned int)slot->count)) {
            pos = 0;
        }
        ring[0] = pos;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_GetSampleTimeInQueue);
#ifdef SKIP_ASM
// 96.2%: same logic, checked against the assembly; register choice and instruction order differ
// Tried break for the return in the loop: much worse.
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value)
{
    int count = slot->count;
    int result = 0;
    int skip;
    int idx;
    unsigned char* data;
    unsigned char* ring;

    if (count > 0) {
        data = slotData(slot);
        skip = 0;
        if (slot->flags & 0xF0) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        idx = *ring++;
        for (int i = 0; i < count; i++) {
            idx--;
            if (idx < 0) {
                idx = count - 1;
            }
            if (ring[idx] == value) {
                result = i + 1;
                return result;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_SetCycleBits);
#ifdef SKIP_ASM
// 87.8%: same logic, checked against the assembly; register choice and instruction order differ
// Marks this game's share of a cycled bank's samples as usable.
void iSPCH_SetCycleBits(VOXBANKHDR* bank)
{
    unsigned char* data = slotData(bank);
    int n = data[0];

    if (n > 0) {
        int width = bank->width;
        int part = D_002C5B3C % n;
        int first = part * width / n;
        int last = (part + 1) * width / n;
        int bit = first % 8;
        int byte = first / 8 + 1;
        int count = last - first;

        for (int i = 0; i < count; i++) {
            data[byte] |= 1 << bit;
            bit++;
            if (bit == 8) {
                bit = 0;
                byte++;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_AddBank);
#ifdef SKIP_ASM
// 95.3%: same logic, checked against the assembly; register choice and instruction order differ
// Takes a loaded bank, unless its repeat queue has already been used (its position isn't 0 or an entry isn't 0xFF).
int SPCH_AddBank(void* header)
{
    int result = -1;

    if (D_002C5B30 != 0) {
        VOXBANKHDR* bank = static_cast<VOXBANKHDR*>(header);

        if (bank->count != 0) {
            unsigned char* data = slotData(bank);
            int skip = 0;
            if (bank->flags & 0xF0) {
                skip = (bank->width + 7) / 8 + 1;
            }
            data += skip;
            if (data[0] != 0) {
                return result;
            }
            for (int i = 0; i < bank->count; i++) {
                if (data[i + 1] != 0xFF) {
                    return result;
                }
            }
        }
        result = iSPCH_FindInsertPosition();
        if (result >= 0) {
            if (bank->flags & 0xF0) {
                iSPCH_SetCycleBits(bank);
            }
            D_002C5B30[result] = bank;
        }
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
VOXBANKHDR** D_002C5B30 = 0;
int D_002C5B34 = 0;
int D_002C5B3C = 0;
#endif
