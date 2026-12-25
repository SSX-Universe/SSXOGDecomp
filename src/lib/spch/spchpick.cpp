#include "common.h"
#include "bxassert.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" void iSPCH_InitSentencePickInfo(SentencePickInfo* q);
extern "C" int iSPCH_ConvertTime(int length);

struct UnkSlotRef {
    short slot;
    short sub;
};

struct ChoiceEntry {
    short a, b, c, d;
};

struct ChoiceRecord {
    int w0;
    VoxSentence* w4;
    unsigned char b8;
    char b9, UnknownA, bB;
    int data[12];
};

struct ChoiceState {
    int key;
    int value;
    int w8;
    ChoiceEntry entries[48];
    ChoiceRecord records[8];
};

extern int multiple[8];
extern ChoiceState gChosenKey;

inline int iSPCH_AddSampleToValidPicks(SentencePickInfo* q, int value)
{
    int result = 0;

    if (q->used < 100) {
        result = 1;
        q->buf[q->used] = value;
        q->used++;
    }
    return result;
}

// The context data after an event's sentence offsets and rules.
// Descriptive name: contextData (SSX 3 has the same helper).
inline char* contextData(UnkEventRec* rec)
{
    return reinterpret_cast<char*>(eventRules(rec)) + ((rec->extra * 3 + 3) & ~3);
}

// One bit per event value that fits what the event's context data asks for.
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_GetBankNumber);
#ifdef SKIP_ASM
// The bank's number.
extern "C" int iSPCH_GetBankNumber(VoxDat* bank)
{
    return bank->b8;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_MatchSample);
#ifdef SKIP_ASM
// Whether a sample's parameters are among those that a phrase asks for.
extern "C" int iSPCH_MatchSample(int bank, SampleRequest* sample, VoxPhrase* phrase, int* values)
{
    int ok = 1;
    int n = phrase->key.count;

    if (n >= 5) {
        ok = 0;
    } else {
        for (int i = 0; i < n; i++) {
            unsigned int id = sample->ids[i];

            ok = 0;
            if (id < 32) {
                unsigned int bit = 1 << id;
                unsigned int value = phrase->ids[i] & 0xF;

                if (bit & phrase->mask[i]) {
                    if (value == 0) {
                        ok = 1;
                    } else {
                        if (bit & values[value]) {
                            ok = 1;
                        }
                    }
                }
            } else {
                break;
            }
            if (!ok) {
                break;
            }
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_GetPhraseBank);
#ifdef SKIP_ASM
// Which bank (and row) a phrase takes its samples from; -2 marks a bank the event value can't name.
extern "C" int iSPCH_GetPhraseBank(PhraseKey* key, unsigned int* table, UnkSlotRef* out)
{
    unsigned int mode = key->b2 >> 4;
    unsigned int sel = key->b2 & 0xF;
    unsigned int id = key->id;
    int slot;
    int none = -1;

    out->sub = none;
    out->slot = none;
    switch (mode) {
    case 0:
        out->slot = iSPCH_FindBank(id);
        break;
    case 1:
        if (sel >= 12) {
            slot = -2;
        } else {
            slot = table[sel];
        }
        if (slot >= 0) {
            if (slot >= gNumBanks) {
                slot = -2;
            } else if (gVoxBanks[slot]->id != id) {
                if (slot != -2) {
                    slot = -1;
                }
            }
        }
        out->slot = slot;
        break;
    case 2:
        slot = iSPCH_FindBank(id);
        if (iSPCH_TestSubBankBounds(slot, table[sel])) {
            out->sub = table[sel];
        } else {
            slot = -1;
        }
        out->slot = slot;
        break;
    }
    if (out->slot <= -1) {
        return 0;
    }
    return 1;
}



#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ClearCycleBit);
#ifdef SKIP_ASM
void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit)
{
    unsigned char* data = slotData(bank);
    data += (bit / 8 + 1);
    *data &= ~(1 << (bit % 8));
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_TestBit);
#ifdef SKIP_ASM
int iSPCH_TestBit(unsigned char* map, int bit)
{
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_CheckTemplateSample);
#ifdef SKIP_ASM
// Whether the sub-bank row picked for a phrase has the sample.
int iSPCH_CheckTemplateSample(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample)
{
    int row = pick->row;
    int result = 0;

    if (row < bank->limit) {
        int skip = 0;
        unsigned char* data;

        sample += bank->width * row;
        data = slotData(bank);
        if (bank->flags & 0xF0) {
            skip = (bank->width + 7) / 8 + 1;
        }
        unsigned char* matrix = data + skip;
        if (bank->count) {
            matrix += bank->count + 1;
        }
        result = iSPCH_TestBit(matrix, sample);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SampleExists);
#ifdef SKIP_ASM
int iSPCH_SampleExists(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample)
{
    int result = 1;

    if (bank->width < sample) {
        result = 0;
    } else {
        if (pick->row != -1) {
            result = iSPCH_CheckTemplateSample(pick, bank, sample);
        }
        // the repeat bits, when the bank has them, replace the sub-bank row's answer
        if (bank->flags & 0xF0) {
            result = iSPCH_TestBit(slotData(bank) + 1, sample);
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSamples);
#ifdef SKIP_ASM
// Lists the samples of a phrase's bank that fit; when all of them were played recently, the oldest one.
int iSPCH_ChooseSamples(SentencePickInfo* q, PhrasePickInfo* pick, VoxPhrase* phrase, int* values)
{
    int count = 0;
    int bestTime = 0;
    int best = -1;
    int id = pick->id;
    VOXBANKHDR* bank = gVoxBanks[id];
    int width = bank->width;

    for (int i = 0; i < width; i++) {
        SampleRequest sample;

        if (iSPCH_GetSampleSizeData(bank, i, &sample) && iSPCH_MatchSample(id, &sample, phrase, values) &&
            iSPCH_SampleExists(pick, bank, i)) {
            int time = iSPCHBank_GetSampleTimeInQueue(bank, i);

            if (time > 0) {
                if (time > bestTime) {
                    bestTime = time;
                    best = i;
                }
            } else {
                count += iSPCH_AddSampleToValidPicks(q, i);
            }
        }
    }
    if (count == 0 && best != -1) {
        count = iSPCH_AddSampleToValidPicks(q, best);
    }
    return count;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ConvertTime);
#ifdef SKIP_ASM
int iSPCH_ConvertTime(int a)
{
    int result = 0;

    if (gDataRate != 0) {
        result = a * 100 / gDataRate;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceLength);
#ifdef SKIP_ASM
int iSPCH_SentenceLength(VoxSentence* sentence, SentencePickInfo* q)
{
    int total = 0;
    int n = sentence->b3 >> 2;

    for (int i = 0; i < n; i++) {
        SampleRequest sample;
        int picked = q->buf[q->entries[i].sel];
        VOXBANKHDR* bank = gVoxBanks[q->entries[i].id];

        if (iSPCH_GetSampleSizeData(bank, picked, &sample)) {
            total += sample.length;
        }
    }
    return iSPCH_ConvertTime(total);
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_DecodeWeight);
#ifdef SKIP_ASM
int iSPCH_DecodeWeight(unsigned char a)
{
    return (a & 0x1F) * multiple[a >> 5];
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OrderSentences);
#ifdef SKIP_ASM
// A weighted random order of an event's sentences; those without weight come last.
void iSPCH_OrderSentences(UnkEventRec* rec, unsigned char* order)
{
    int weights[100];
    int n = rec->count;
    int total = 0;
    unsigned char* sentence;
    int k;
    int i;

    for (i = 0; i < n; i++) {
        sentence = reinterpret_cast<unsigned char*>(rec) + rec->index[i] * 4;

        weights[i] = iSPCH_DecodeWeight(*sentence);
        total += iSPCH_DecodeWeight(*sentence);
    }
    for (k = 0; total > 0; k++) {
        int r = iSPCH_Rand(total, -1);

        for (i = 0; i < n; i++) {
            r -= weights[i];
            if (r < 0) {
                break;
            }
        }
        order[k] = i;
        total -= weights[i];
        weights[i] = 0;
    }
    for (i = 0; i < n; i++) {
        sentence = reinterpret_cast<unsigned char*>(rec) + rec->index[i] * 4;

        if (iSPCH_DecodeWeight(*sentence) == 0) {
            order[k] = i;
            k++;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RepeatEvent);
#ifdef SKIP_ASM
int iSPCH_RepeatEvent(UnkEventRec* rec, int channel)
{
    int result = 1;

    if (rec->id == gVoxInGame[channel].id) {
        int need = rec->need;
        if (need > 0 && gVoxInGame[channel].value >= need) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ShortRuleStatus);
#ifdef SKIP_ASM
int iSPCH_ShortRuleStatus(VoxSentence* r, int kind)
{
    int mode = r->b3 & 3;
    int result = 0;

    if (mode == 1 && kind == 2) {
        result = 1;
    } else if (mode == 2 && kind != 2) {
        result = 1;
    } else if (mode == 0) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceGetChoices);
#ifdef SKIP_ASM
// 90.3%: same logic, checked against the assembly; register choice and instruction order differ
// Lists the candidate samples of every phrase of a sentence; 1 when each phrase has some, -1 for a missing bank.
extern "C" int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* sentence, int* values, int settings,
                                        int missed, int mode)
{
    int result = 1;
    int n = sentence->b3 >> 2;

    if (n > 12 || !iSPCH_ShortRuleStatus(sentence, mode) || !iSPCH_TestRuleBits(settings, missed, &sentence->rule)) {
        result = 0;
    } else {
        q->b60 = n;
        for (int i = 0; i < n; i++) {
            PhrasePickInfo* pick = &q->entries[i];

            pick->start = q->used;
            VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->hdr[i] * 4);
            if (!iSPCH_GetPhraseBank(&phrase->key, reinterpret_cast<unsigned int*>(values),
                                     reinterpret_cast<UnkSlotRef*>(pick))) {
                result = 0;
                if (pick->id == -2) {
                    result = -1;
                    pick->id = result;
                }
                break;
            }
            int count = iSPCH_ChooseSamples(q, pick, phrase, values);
            if (count == 0) {
                result = 0;
                break;
            }
            pick->count = count;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RandomizeSentencePicks);
#ifdef SKIP_ASM
void iSPCH_RandomizeSentencePicks(VoxSentence* sentence, SentencePickInfo* q)
{
    int n = sentence->b3 >> 2;

    for (int i = 0; i < n; i++) {
        PhrasePickInfo* pick = &q->entries[i];
        unsigned int count = pick->count;
        unsigned char* picks = &q->buf[pick->start];
        int half = count / 2;

        for (int j = 0; j < half; j++) {
            int k = iSPCH_Rand(count, pick->id);
            unsigned char tmp = picks[j];

            picks[j] = picks[k];
            picks[k] = tmp;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_IterateChoice);
#ifdef SKIP_ASM
int iSPCH_IterateChoice(VoxSentence* r, PhrasePickInfo* entries)
{
    int wrapped = 0;
    int stop = 0;
    int k = (r->b3 >> 2) - 1;
    PhrasePickInfo* e = &entries[k];
    int t = e->count;
    int end = e->start + t;
    do {
        if (++e->sel < end) {
            stop = 1;
        } else {
            e->sel = e->start;
            if (--k < 0) {
                stop = 1;
                wrapped = 1;
            }
            e = &entries[k];
            t = e->count;
            end = e->start + t;
        }
    } while (!stop);
    return wrapped;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSentenceIteratively);
#ifdef SKIP_ASM
// Steps through the combinations until the sentence is shorter than the limit.
int iSPCH_ChooseSentenceIteratively(VoxSentence* sentence, SentencePickInfo* q, int limit)
{
    int ok = 0;
    int done = 0;
    int n = sentence->b3 >> 2;

    for (int i = 0; i < n; i++) {
        q->entries[i].sel = q->entries[i].start;
    }
    while (!done && !ok) {
        if (iSPCH_SentenceLength(sentence, q) < limit) {
            ok = 1;
            done = 1;
        } else {
            done = iSPCH_IterateChoice(sentence, q->entries);
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceMakeChoice);
#ifdef SKIP_ASM
extern "C" int iSPCH_SentenceMakeChoice(SentencePickInfo* q, VoxSentence* sentence, int mode, int limit)
{
    int result = 0;

    if (mode == 1) {
        iSPCH_RandomizeSentencePicks(sentence, q);
        result = iSPCH_ChooseSentenceIteratively(sentence, q, limit);
    } else {
        int n = sentence->b3 >> 2;

        for (int i = 0; i < n; i++) {
            PhrasePickInfo* pick = &q->entries[i];
            if (pick->count == 0) {
                result = 0;
                goto done;
            }
            pick->sel = pick->start + iSPCH_Rand(pick->count, pick->id);
            result = 1;
        }
    }
done:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ConstantRuleSet);
#ifdef SKIP_ASM
// Reports the rules that the chosen samples of a sentence set.
extern "C" void iSPCH_ConstantRuleSet(UnkEventRec* rec, VoxSentence* sentence, int first)
{
    if (gSetRuleCallback == 0) {
        return;
    }
    int n = sentence->b3 >> 2;
    for (int i = 0; i < n; i++) {
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->hdr[i] * 4);

        for (int j = 0; j < 4; j++) {
            unsigned int rule = phrase->ids[j] >> 4;

            if (rule != 0xF) {
                SampleRequest sample;
                int id = iSPCH_GetRuleID(reinterpret_cast<RuleTable*>(rec), rule);
                int picked = static_cast<unsigned short>(gChosenKey.entries[i + first].c);

                if (iSPCH_GetSampleSizeData(gVoxBanks[gChosenKey.entries[first + i].a], picked, &sample)) {
                    long bit = 1 << sample.ids[j];
                    gSetRuleCallback(rec->id, id, static_cast<int>(bit));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_MakeSampleRequests);
#ifdef SKIP_ASM
// Hands the chosen samples of a sentence to the game; returns their length in percent of the data rate.
extern "C" int iSPCH_MakeSampleRequests(VoxSentence* sentence, int key, int first)
{
    int total = 0;
    int value = 0;
    int n = sentence->b3 >> 2;

    for (int i = 0; i < n; i++) {
        SampleRequest sample;
        SamplePlayInfo info;
        ChoiceEntry* entry = &gChosenKey.entries[first + i];
        int id = entry->a;
        int picked = static_cast<unsigned short>(entry->c);
        VOXBANKHDR* bank = gVoxBanks[id];

        if ((bank->flags & 0xF0) && D_002C5B38 != 0) {
            iSPCH_ClearCycleBit(bank, picked);
        }
        if (iSPCH_GetSampleSizeData(bank, picked, &sample)) {
            int pos = sample.start;
            int size = bank->end * ((bank->scale + 1) << 8);

            if (entry->b != -1) {
                pos = entry->b * size + pos;
            }
            total += sample.length;
            iSPCH_GetEventDatValue(key, &value);
            info.id = id;
            info.pos = pos;
            info.length = sample.length;
            info.value = value;
            info.subId = bank->subId;
            info.key = key;
            gSampleRequestCallback(&info);
            iSPCHBank_AddToQueue(bank, picked);
        }
    }
    ASSERT(key >= 0); // compiles to nothing; only with it does the function match
    return iSPCH_ConvertTime(total);
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentencePickInfo);
#ifdef SKIP_ASM
void iSPCH_InitSentencePickInfo(SentencePickInfo* q)
{
    q->used = 0;
    q->b60 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentenceChoice);
#ifdef SKIP_ASM
void iSPCH_InitSentenceChoice(void)
{
    int i;

    gChosenKey.key = -1;
    gChosenKey.value = 0;
    gChosenKey.w8 = 0;
    for (i = 0; i < 8; i++) {
        gChosenKey.records[i].w0 = 0;
        gChosenKey.records[i].w4 = 0;
        gChosenKey.records[i].b8 = 0;
        gChosenKey.records[i].b9 = 0;
        gChosenKey.records[i].bB = 0;
    }
    for (i = 0; i < 48; i++) {
        gChosenKey.entries[i].a = -1;
        gChosenKey.entries[i].b = -1;
        gChosenKey.entries[i].c = 0;
        gChosenKey.entries[i].d = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SaveChosenSentence);
#ifdef SKIP_ASM
void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data)
{
    int n;
    int i;
    int m;
    int j;

    if (gChosenKey.key < 0 || gChosenKey.key == key) {
        n = gChosenKey.value++;
        if (n < 8) {
            gChosenKey.key = key;
            gChosenKey.records[n].w0 = w0;
            gChosenKey.records[n].w4 = rec;
            gChosenKey.records[n].b8 = b8;
            for (i = 0; i < 12; i++) {
                gChosenKey.records[n].data[i] = data[i];
            }
            gChosenKey.records[n].b9 = 1;
            m = rec->b3 >> 2;
            j = gChosenKey.w8;
            for (i = 0; i < m; i++) {
                gChosenKey.entries[j + i].a = q->entries[i].id;
                gChosenKey.entries[j + i].b = q->entries[i].row;
                gChosenKey.entries[j + i].c = q->buf[q->entries[i].sel];
            }
            gChosenKey.w8 += m;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OneChosen);
#ifdef SKIP_ASM
int iSPCH_OneChosen(int a)
{
    int result = 0;

    if (gChosenKey.key == a) {
        result = gChosenKey.value > 0;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_PlayChosen);
#ifdef SKIP_ASM
// Plays the sentences saved for a channel; returns the number of phrases.
extern "C" int iSPCH_PlayChosen(int channel)
{
    int total = 0;

    if (iSPCH_OneChosen(channel)) {
        int n = gChosenKey.value;

        for (int i = 0; i < n; i++) {
            int key = gChosenKey.records[i].data[0];

            iSPCH_RuleSet(reinterpret_cast<UnkEventRec*>(gChosenKey.records[i].w0), gChosenKey.records[i].b8, gChosenKey.records[i].data);
            iSPCH_ConstantRuleSet(reinterpret_cast<UnkEventRec*>(gChosenKey.records[i].w0), gChosenKey.records[i].w4, total);
            iSPCH_MakeSampleRequests(gChosenKey.records[i].w4, key, total);
            total += gChosenKey.records[i].w4->b3 >> 2;
            if (i == 0) {
                if (key == gVoxInGame[channel].id) {
                    gVoxInGame[channel].value++;
                } else {
                    gVoxInGame[channel].id = key;
                    gVoxInGame[channel].value = 1;
                }
            }
        }
    }
    iSPCH_InitSentenceChoice();
    return total;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSentence);
#ifdef SKIP_ASM
// 85.9%: retail keeps rec->index in a stack slot and masks the sentence count with -4 (ours 0x3FC); the loop that
// builds the context mask is compiled differently
// Whether a parameter is what the context data asks for, 2 bits for each: 1 for not 0, 2 for not -1.
inline int spchParmFits(unsigned int context, unsigned int value, int parm)
{
    int match = 0;

    switch ((context >> (parm * 2)) & 3) {
    case 1:
        match = 1;
        if (value == 0) {
            match = 0;
        }
        break;
    case 2:
        if (~value != 0) {
            match = 1;
        }
        break;
    }
    return match;
}

inline char* spchContextData(UnkEventRec* rec, int count)
{
    return reinterpret_cast<char*>(rec) + (((count * 2 + 3) & ~3) + 0xC) + ((rec->extra * 2 + 3) & ~3);
}

// One bit per event value that fits what the context word asks for.
inline int spchValidParms(unsigned int word, int* data)
{
    unsigned short bit = 1;
    int bits = 0;

    for (int i = 0; i < 12; i++) {
        if (spchParmFits(word, data[i + 1], i)) {
            bits |= bit;
        }
        bit <<= 1;
    }
    return bits;
}
// Chooses a sentence of an event and saves it for its channel; -1 when the event has none.
extern "C" int iSPCH_ChooseSentence(int* data)
{
    unsigned char order[100]; // sentence numbers, best first
    SentencePickInfo q;
    unsigned char missed = 0;
    int channel;
    int i = 0;
    int settings;
    int mask = 0;
    int hasContext;
    int limit = 0;
    int result = 0;
    int mode;
    int n;
    int key = data[0];
    UnkEventRec* rec = reinterpret_cast<UnkEventRec*>(iSPCH_FindEvent(key));

    if (rec != 0 && iSPCH_GetEventDatValue(key, &channel) && iSPCH_RepeatEvent(rec, channel)) {
        mode = gFilterSetting;
        if (gVoxEvents.stolen == 1) {
            mode++;
            if (mode > 2) {
                mode = 2;
            }
        }
        if ((rec->flags & 1) == 0 && mode == 1) {
            mode = 0;
        }
        if (mode != 0) {
            limit = iSPCH_GetFilterLength(key);
        }
        settings = iSPCH_GetRuleSettings(rec, data, &missed);
        iSPCH_OrderSentences(rec, order);
        n = rec->count;
        if (n <= 0) {
            result = -1;
        } else {
            hasContext = (rec->flags >> 3) & 1;
            if (hasContext) {
                mask = spchValidParms(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(eventRules(rec)) + ((rec->extra * 2 + 3) & ~3)), data);
            }
            unsigned short* index = rec->index;
            while (result == 0 && i < n) {
                int which = order[i];
                int fits = 1;
                VoxSentence* sentence;

                if (which < 0 || which >= n) {
                    return result;
                }
                sentence = reinterpret_cast<VoxSentence*>(reinterpret_cast<char*>(rec) + index[which] * 4);
                if (hasContext && reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(eventRules(rec)) + ((rec->extra * 2 + 3) & ~3) + 4)[which] != mask) {
                    fits = 0;
                }
                if (fits) {
                    iSPCH_InitSentencePickInfo(&q);
                    if (iSPCH_SentenceGetChoices(&q, sentence, data, settings, missed, mode) > 0) {
                        result = iSPCH_SentenceMakeChoice(&q, sentence, mode, limit);
                        if (result != 0) {
                            iSPCH_SaveChosenSentence(&q, channel, reinterpret_cast<int>(rec), sentence, which, data);
                        }
                    }
                }
                i++;
            }
        }
    }
    return result;
}





#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSingleSentence);
#ifdef SKIP_ASM
int iSPCH_ChooseSingleSentence(int index)
{
    int* data = gVoxEvents.voices[index].data;
    int result = iSPCH_ChooseSentence(data);

    if (result == 0 && gReparmCallback != 0) {
        int attempt = 0;
        int status;

        do {
            status = gReparmCallback(attempt, data);
            if (status >= 0) {
                result = iSPCH_ChooseSentence(data);
            }
            attempt++;
        } while (result == 0 && status > 0);
    }
    return result >= 0 ? result : 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", SPCH_SetPreLoadTicks);
#ifdef SKIP_ASM
void SPCH_SetPreLoadTicks(int value)
{
    gPreLoadTicks = value;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int multiple[8] = { 1, 4, 0x10, 0x40, 0x100, 0x400, 0x1000, 0x4000 };

ChoiceState gChosenKey = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C5B38 = 1;
#endif
