#include "common.h"

#ifdef SKIP_ASM
#include "print.h"
#include "sort.h"
#include "string.h"
extern int D_002A3608[14]; // SORT_shell's gaps, 1 to 797161, and 0x7FFFFFFF (SSX 3's inctable)

#endif

INCLUDE_ASM("realcore/system/cmn/ssort", SORT_shell);
#ifdef SKIP_ASM
// Sorts keys in descending order and moves order's values along with them (a shell sort).
void SORT_shell(int count, int* keys, int* order)
{
    int k;
    int h;
    int i;
    for (k = 1; D_002A3608[k] < count; k++) {
    }
    do {
        k--;
        h = D_002A3608[k];
        for (i = h; i < count; i++) {
            int key = keys[i];
            int value = order[i];
            int j = i - h;
            do {
                if (keys[j] >= key) {
                    break;
                }
                keys[j + h] = keys[j];
                order[j + h] = order[j];
                j -= h;
            } while (j >= 0);
            keys[j + h] = key;
            order[j + h] = value;
        }
    } while (h > 1);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_002A3608[14] = {
    1, 4, 0xD, 0x28, 0x79, 0x16C, 0x445, 0xCD0, 0x2671, 0x7354, 0x159FD, 0x40DF8, 0xC29E9, 0x7FFFFFFF,
};
#endif
