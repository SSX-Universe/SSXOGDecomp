#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#include <stdarg.h>

extern unsigned int D_002C5B4C;
extern unsigned short D_002C5B50;

struct UnkIdList {
    int count;
    unsigned short* ids;
};


#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240370);
#ifdef SKIP_ASM
// Splits an event key into its bank number and event number.
extern "C" void func_00240370(int key, int* bank, int* event)
{
    *bank = (key >> 13) & 7;
    *event = key & 0x1FFF;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240388);
#ifdef SKIP_ASM
extern "C" int func_00240388(int bank, int event)
{
    return (bank << 13) | (event & 0x1FFF);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_SearchEventDat);
#ifdef SKIP_ASM
unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id)
{
    unsigned short* record;
    int count = b->count;
    int i;

    for (i = 0; i < count; i++) {
        record = (unsigned short*)((char*)b + b->index[i] * 4);
        if (*record == id) {
            return record;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventDatInfo);
#ifdef SKIP_ASM
// Finds the loaded event data of a bank number.
extern "C" int iSPCH_FindEventDatInfo(int bank, EventDat** out)
{
    int found = 0;

    for (int i = 0; i < 4; i++) {
        if (D_002A4B40[i].bank != 0 && D_002A4B40[i].bank->b8 == bank) {
            *out = &D_002A4B40[i];
            found = 1;
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEvent);
#ifdef SKIP_ASM
extern "C" unsigned short* iSPCH_FindEvent(int key)
{
    int bank;
    int event;
    EventDat* entry;
    unsigned short* result = 0;

    func_00240370(key, &bank, &event);
    if (iSPCH_FindEventDatInfo(bank, &entry)) {
        result = iSPCH_SearchEventDat(entry->bank, key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240498);
#ifdef SKIP_ASM
extern "C" int func_00240498(int key, int* out)
{
    int bank;
    int event;
    EventDat* entry;
    int found = 0;

    func_00240370(key, &bank, &event);
    if (iSPCH_FindEventDatInfo(bank, &entry)) {
        *out = entry->value;
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventDat);
#ifdef SKIP_ASM
void iSPCH_InitEventDat(void)
{
    EventDat* entry = D_002A4B40;
    for (int i = 3; i >= 0; i--) {
        entry->bank = 0;
        entry->value = 0;
        entry++;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240528);
#ifdef SKIP_ASM
extern "C" int func_00240528(int key)
{
    int bank;
    int event;
    EventDat* entry;
    int result = 0;

    func_00240370(key, &bank, &event);
    if (iSPCH_FindEventDatInfo(bank, &entry)) {
        result = entry->bank->filterLength;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventQueue);
#ifdef SKIP_ASM
void iSPCH_InitEventQueue(void)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        D_002A4B60.counts[i] = 0;
        D_002A4B60.a[i] = -1;
        D_002A4B60.b[i] = -1;
    }
    D_002A4B60.stolen = 0;
    for (i = 0; i < 16; i++) {
        D_002A4B60.voices[i].active = 0;
        D_002A4B60.voices[i].sub = 0;
        D_002A4B60.voices[i].age = 0;
        D_002A4B60.voices[i].sound = 0;
        D_002A4B60.voices[i].slot = 0xFF;
        for (j = 11; j >= 0; j--) {
            D_002A4B60.voices[i].data[j] = 0;
        }
    }
    D_002C5B4C = 0;
    D_002C5B50 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventSlot);
#ifdef SKIP_ASM
// 90.2%: same logic, checked against the assembly; register choice and instruction order differ
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag)
{
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_002A4B60.voices[i].active == 0) {
            result = i;
            return result;
        }
    }
    if (flag) {
        skip = D_002A4B60.b[slot];
    }
    now = func_00208800();
    for (i = 0; i < 16; i++) {
        if (D_002A4B60.voices[i].busy == 0) {
            unsigned int t = D_002A4B60.voices[i].sound->timeout;
            if (t != 0 && t < now - D_002A4B60.voices[i].age && skip != i) {
                iSPCH_ClearEvent(i);
                result = i;
                return result;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_002A4B60.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_002A4B60.voices[i].sound->level;
            vs = D_002A4B60.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_002A4B60.voices[i].active = 0;
                result = i;
                D_002A4B60.counts[vs]--;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_CheckLastEventIndex);
#ifdef SKIP_ASM
int iSPCH_CheckLastEventIndex(int index)
{
    int ok = (unsigned int)D_002A4B60.a[index] < 16;

    if ((unsigned int)D_002A4B60.b[index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_AddEvent);
#ifdef SKIP_ASM
// 89.0%: same logic, checked against the assembly; register choice and instruction order differ
int iSPCH_AddEvent(int* data)
{
    int key;
    int slot;
    int ok = 0;
    int prev = -1;
    int last = -1;

    {
        UnkEventRec* rec;

        key = data[0];
        rec = reinterpret_cast<UnkEventRec*>(iSPCH_FindEvent(key));
        if (rec != 0 && func_00240498(key, &slot)) {
            int linked = (rec->flags >> 5) & 1;
            int level;
            int index;
            unsigned int now;
            int i;

            if (linked) {
                if (!iSPCH_CheckLastEventIndex(slot)) {
                    return ok;
                }
                last = D_002A4B60.b[slot];
                prev = D_002A4B60.a[slot];
                level = D_002A4B60.voices[last].sound->level;
            } else {
                if (rec->priority < func_00243638(100, -1)) {
                    return ok;
                }
                level = rec->level;
            }
            index = iSPCH_FindEventSlot(level, slot, linked);
            if (index < 0) {
                if (linked) {
                    iSPCH_ClearEvent(last);
                }
                return ok;
            }
            now = func_00208800();
            if (now == D_002C5B4C) {
                D_002C5B50++;
            } else {
                D_002C5B50 = 0;
            }
            D_002C5B4C = now;
            D_002A4B60.voices[index].sound = rec;
            D_002A4B60.voices[index].slot = slot;
            D_002A4B60.voices[index].sub = D_002C5B50;
            D_002A4B60.voices[index].age = now;
            D_002A4B60.voices[index].next = -1;
            D_002A4B60.voices[index].busy = linked;
            if (linked) {
                D_002A4B60.voices[prev].next = index;
            }
            for (i = 0; i < 12; i++) {
                D_002A4B60.voices[index].data[i] = data[i];
            }
            if (!linked) {
                D_002A4B60.counts[slot]++;
            }
            D_002A4B60.voices[index].active = 1;
            D_002A4B60.a[slot] = index;
            if (!linked) {
                D_002A4B60.b[slot] = index;
            }
            ok = 1;
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002409F0);
#ifdef SKIP_ASM
void func_002409F0(UnkIdList* list)
{
    list->count = 0;
    list->ids = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_EventInFollowGroup);
#ifdef SKIP_ASM
int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list)
{
    int found = 0;
    int i;

    for (i = 0; i < list->count; i++) {
        if (list->ids[i] == id) {
            found = 1;
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEventSearch);
#ifdef SKIP_ASM
// 97.9%: same logic, checked against the assembly; register choice and instruction order differ
// The best waiting event of a slot (highest level, then newest), only from the follow list when one is given.
int iSPCH_ChooseEventSearch(UnkIdList* follow, int slot)
{
    unsigned int now;
    int i;
    unsigned int bestAge = 0xFFFFFFFF;
    int bestLevel;
    int best;
    unsigned int bestSub;

    best = -1;
    bestLevel = 0;
    bestSub = 0;

    now = func_00208800() + D_002C5B48;
    for (i = 0; i < 16; i++) {
        if (D_002A4B60.voices[i].active != 0 && D_002A4B60.voices[i].slot == slot && D_002A4B60.voices[i].busy == 0) {
            UnkEventRec* rec = D_002A4B60.voices[i].sound;
            int timedOut = 0;
            int locked = 0;
            int listed = 1;
            unsigned int age;

            if (follow != 0) {
                listed = iSPCH_EventInFollowGroup(rec->id, follow);
            }
            age = now - D_002A4B60.voices[i].age;
            if (rec->timeout != 0 && rec->timeout < age) {
                timedOut = 1;
            }
            if (D_002C5B44 == 1 && (rec->flags & 1)) {
                // Whether the event's level is below the one its bank sets.
                int bank;
                int event;
                EventDat* entry;
                int below = 0;

                func_00240370(rec->id, &bank, &event);
                if (iSPCH_FindEventDatInfo(bank, &entry)) {
                    if (rec->level < entry->bank->level) {
                        below = 1;
                    }
                }
                locked = below;
            }
            if (timedOut) {
                iSPCH_ClearEvent(i);
            } else if (listed && !locked) {
                if (bestLevel < rec->level) {
                    best = i;
                    bestAge = age;
                    bestLevel = rec->level;
                    bestSub = D_002A4B60.voices[best].sub;
                } else if (rec->level == bestLevel) {
                    if (age < bestAge || (age == bestAge && bestSub < D_002A4B60.voices[i].sub)) {
                        best = i;
                        bestAge = age;
                        bestSub = D_002A4B60.voices[best].sub;
                    }
                }
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEvent);
#ifdef SKIP_ASM
// 81.0%: same logic, checked against the assembly; register choice and instruction order differ
int iSPCH_ChooseEvent(int slot)
{
    UnkIdList follow;
    int listed = 0;
    int event;

    func_002409F0(&follow);
    if (D_002A4F98[slot].id != -1) {
        UnkEventRec* rec =
            reinterpret_cast<UnkEventRec*>(iSPCH_FindEvent(D_002A4F98[slot].id));

        if (rec != 0) {
            int found = 0;

            if ((rec->flags >> 4) & 1) {
                unsigned char* p = reinterpret_cast<unsigned char*>(rec) + (((rec->count * 2 + 3) & ~3) + 0xC);
                p += (rec->extra * 2 + 3) & ~3;

                found = 1;
                if ((rec->flags >> 3) & 1) {
                    p += (rec->count * 2 + 7) & ~3;
                }
                follow.count = *reinterpret_cast<unsigned short*>(p);
                follow.ids = reinterpret_cast<unsigned short*>(p + 2);
            }
            listed = found;
        }
    }
    if (listed) {
        event = iSPCH_ChooseEventSearch(&follow, slot);
    } else {
        event = iSPCH_ChooseEventSearch(0, slot);
    }
    if (listed && event < 0) {
        event = iSPCH_ChooseEventSearch(0, slot);
    }
    return event;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240DD8);
#ifdef SKIP_ASM
void func_00240DD8(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (D_002A4B60.voices[i].active) {
            D_002A4B60.voices[i].active = 0;
            D_002A4B60.counts[D_002A4B60.voices[i].slot]--;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_002A4B60.counts[i]) {
            D_002A4B60.counts[i] = 0;
        }
    }
    iSPCH_InitInGame();
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00240E48);
#ifdef SKIP_ASM
int func_00240E48(int index)
{
    return D_002A4B60.counts[index];
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearEvent);
#ifdef SKIP_ASM
void iSPCH_ClearEvent(unsigned int index)
{
    int slot;
    int next = -1;

    if (index < 16) {
        if (D_002A4B60.voices[index].busy == 0) {
            slot = D_002A4B60.voices[index].slot;
            D_002A4B60.voices[index].active = 0;
            if (index == D_002A4B60.b[slot]) {
                D_002A4B60.b[slot] = -1;
            }
            if (index == D_002A4B60.a[slot]) {
                D_002A4B60.a[slot] = -1;
            }
            next = D_002A4B60.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (D_002A4B60.voices[next].busy != 0 && D_002A4B60.voices[next].active != 0) {
                    if (next == D_002A4B60.a[slot]) {
                        D_002A4B60.a[slot] = -1;
                    }
                    D_002A4B60.voices[next].active = 0;
                    next = D_002A4B60.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (D_002A4B60.voices[index].busy == 0) {
                D_002A4B60.counts[slot]--;
            }
            if (D_002A4B60.counts[slot] < 0) {
                D_002A4B60.counts[slot] = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearOldEvents);
#ifdef SKIP_ASM
// Drops the events of a slot that are older than the given one, unless they ask to be kept.
void iSPCH_ClearOldEvents(int index)
{
    unsigned int age;
    unsigned int slot;
    unsigned int sub;
    int i;

    age = D_002A4B60.voices[index].age;
    slot = D_002A4B60.voices[index].slot;
    sub = D_002A4B60.voices[index].sub;
    D_002A4B60.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!D_002A4B60.voices[i].active || D_002A4B60.voices[i].slot != slot || D_002A4B60.voices[i].busy != 0) {
            continue;
        }
        unsigned int otherAge = D_002A4B60.voices[i].age;
        unsigned int otherSub = D_002A4B60.voices[i].sub;
        if (otherAge < age || (otherAge == age && otherSub < sub)) {
            if (((D_002A4B60.voices[i].sound->flags >> 2) & 1) == 0) {
                iSPCH_ClearEvent(i);
            }
        } else if (D_002A4B60.voices[i].sound->priority == 100) {
            if (D_002A4B60.voices[i].slot == slot) {
                D_002A4B60.stolen = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002410E0);
#ifdef SKIP_ASM
int func_002410E0(int a)
{
    int result = 1;

    if (D_002C5B28 != 0) {
        result = D_002C5B28(a);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Play);
#ifdef SKIP_ASM
extern "C" int SPCH_Play(int key)
{
    int result = 0;

    if (iSPCH_OneChosen(key)) {
        return iSPCH_PlayChosen(key);
    }
    if (SPCH_Choose(key)) {
        result = iSPCH_PlayChosen(key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00241170);
#ifdef SKIP_ASM
void func_00241170(void)
{
    SPCH_Play(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Choose);
#ifdef SKIP_ASM
// 98.0%: same logic, checked against the assembly; register choice and instruction order differ
int SPCH_Choose(int slot)
{
    int done = 0;
    int result = 0;

    if (D_002A4B60.counts[slot] != 0) {
        int event;
        int next;

        do {
            event = iSPCH_ChooseEvent(slot);
            if (event < 0) {
                return result;
            }
            if (func_002410E0(D_002A4B60.voices[event].data[0]) == 1) {
                done = 1;
            } else {
                iSPCH_ClearEvent(event);
            }
        } while (!done);
        iSPCH_ClearOldEvents(event);
        next = event;
        iSPCH_InitSentenceChoice();
        do {
            result = iSPCH_ChooseSingleSentence(next);
            next = D_002A4B60.voices[next].next;
        } while (next != -1 && result != 0);
        iSPCH_ClearEvent(event);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_00241280);
#ifdef SKIP_ASM
int func_00241280(void)
{
    return SPCH_Choose(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002412A0);
#ifdef SKIP_ASM
extern "C" void func_002412A0(int setting)
{
    D_002C5B44 = setting;
}
#endif
