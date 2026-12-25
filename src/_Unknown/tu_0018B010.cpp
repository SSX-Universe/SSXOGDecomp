#include "common.h"
#ifdef SKIP_ASM
#include "string.h"

// Reading files from the disc (not in SSX Tricky's source): a table of every file of the disc's ISO 9660
// directories, and reads in the background through a thread that the drive's interrupt wakes. The structures
// and their member names are descriptive.

// One file of the table. Size 0x4C.
struct tDiscFile {
    /* 0x00 */ char Path[0x40]; // from the root, in capitals
    /* 0x40 */ unsigned int Hash;
    /* 0x44 */ int Sector;
    /* 0x48 */ int Size;
};

// What the drive library takes for a read (its sceCdRMode).
struct tDiscMode {
    unsigned char TryCount;
    unsigned char SpindleControl;
    unsigned char DataPattern;
    unsigned char Pad;
};

// The read in progress.
struct tDiscRead {
    /* 0x00 */ int Bytes;     // how many the current transfer gives
    /* 0x04 */ int Remaining; // and how many come after it
    /* 0x08 */ int Offset;    // of the first byte in the sector
    /* 0x0C */ int Sector;
    /* 0x10 */ int Sectors;
    /* 0x14 */ char* Dest;
};

// The directory records' numbers are not aligned.
struct tPackedInt {
    int Value;
} __attribute__((packed));
struct tPackedUnsigned {
    unsigned int Value;
} __attribute__((packed));
static inline int getInt(const void* p)
{
    return static_cast<const tPackedInt*>(p)->Value;
}
static inline unsigned int getUnsigned(const void* p)
{
    return static_cast<const tPackedUnsigned*>(p)->Value;
}

typedef int (*tDiscCompare)(const void* a, const void* b);

// Size 0x48.
struct tDisc {
    /* 0x00 */ int Flags; // 1: the transfer goes through the sector buffer
    /* 0x04 */ int NumFiles;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Semaphore;
    /* 0x10 */ int Retries;
    /* 0x14 */ int BufferSector; // which sector the buffer holds
    /* 0x18 */ int Timeout; // the frame the read is given up at; -1 when nothing is being read
    /* 0x1C */ void (*Callback)(int done);
    /* 0x20 */ tDiscCompare Compare;
    /* 0x24 */ tDiscMode Mode;
    /* 0x28 */ tDiscRead Read;
    /* 0x40 */ tDiscFile* Files;
    /* 0x44 */ unsigned char* Buffer;
};
extern tDisc D_00285B00;
extern unsigned char D_00285B80[0x800]; // the sector buffer
extern char D_00286380[0x800];          // the drive's interrupt stack
extern char D_00286B80[0x4000];         // the thread's stack
extern char D_0028AB80[0x40];           // the directory being listed

extern void (*D_002C4E9C)(tDiscFile* file, int sector, int sectors); // told of each transfer, when set
extern tDiscFile* D_002C4EA0;                                         // the file being read
extern volatile int D_002C5AA0;                                                // the frame count
extern int D_002C5AB4;
extern char D_002C8FF0[]; // the program's global pointer
extern char gCharClasses[]; // the C library's character classes; 2 is a small letter

// The disc drive library's sector and directory records, as far as used.
struct tThreadParam {
    int Status;
    void (*Entry)();
    void* Stack;
    int StackSize;
    void* GpReg;
    int InitPriority;
    int CurrentPriority;
    unsigned int Attr;
    unsigned int Option;
};
struct tSemaParam {
    int CurrentCount;
    int MaxCount;
    int InitCount;
    int WaitThreads;
    unsigned int Attr;
    unsigned int Option;
};

extern "C" {
// Not named yet, in units that are not split.
void SYNCTASK_add(void* handler, int a, int b);
void SYNCTASK_del(void* handler);
void func_002479D0(void (*handler)(int reason));
void func_00247B40(int type, void* stack, int size);
int func_002486D0(int sector, int sectors, void* dest, tDiscMode* mode); // starts a read
void func_002489E8(void* clock);
void func_00248E00();
void func_00248F88(int mode);
int func_00249218(int mode);
void func_00249410(int mode); // waits for the drive
int func_00249690();          // the kind of disc
int func_002497E0();          // the drive's error
void func_00264600(int semaphore);
void iSignalSema(int semaphore);
void WaitSema(int semaphore); // waits for it
int CreateSema(tSemaParam* param);
int CreateThread(tThreadParam* param);
void StartThread(int thread, void* arg);
void FlushCache(int operation);
void func_0025A55C(void* dest, const void* src);
void* func_002599D8(const void* key, const void* base, int count, int size, tDiscCompare compare); // bsearch
void func_0025A770(void* base, int count, int size, tDiscCompare compare);                         // qsort
char* func_0025C0C8(char* dest, const char* src, int count);                                       // strncpy
}

unsigned char* func_0018B010();
unsigned int func_0018B0B8(const char* path);
void func_0018B110(int sector, int sectors, int maxFiles);
int func_0018B300(const char* a, const char* b);
int func_0018B320(const tDiscFile* a, const tDiscFile* b);
int func_0018B348(const unsigned int* hash, const tDiscFile* file);
void func_0018B358(int reason);
void func_0018B378();
void func_0018B488();
void func_0018B628();
int func_0018B850();
int func_0018BB30(const char* name, int unused, int* index);
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B010__Fv);
#ifdef SKIP_ASM
// Reads the sector of D_00285B00.Read into the buffer, until it succeeds.
unsigned char* func_0018B010()
{
    int tries = 10;
    int done;
    do {
        if (!tries) {
            func_00249218(0);
            tries = 10;
        }
        func_00249410(0);
        done = func_002486D0(D_00285B00.Read.Sector, 1, D_00285B80, &D_00285B00.Mode);
        func_00248F88(0);
        if (done) {
            done = func_002497E0() == 0;
        }
        if (!done) {
            tries--;
        }
    } while (!done);
    return D_00285B80;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B0B8__FPCc);
#ifdef SKIP_ASM
// The ELF hash of a path.
unsigned int func_0018B0B8(const char* path)
{
    unsigned int hash = 0;
    while (*path) {
        hash = (hash << 4) + *path++;
        unsigned int top = hash & 0xF0000000;
        if (top) {
            hash = (hash ^ (top >> 24)) ^ top;
        }
    }
    return hash;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B110__Fiii);
#ifdef SKIP_ASM
// 77.2%: the stack layout and register use differ; the logic follows retail.
// Adds a directory's files to the table, its directories' too.
void func_0018B110(int sector, int sectors, int maxFiles)
{
    tDiscRead* read = &D_00285B00.Read;
    int left = sectors - 1;
    int previous = read->Sector;
    read->Sector = sector;
    unsigned char* record = func_0018B010();
    record += static_cast<signed char>(record[0]); // "." and ".."
    record += static_cast<signed char>(record[0]);

    while (D_00285B00.NumFiles < maxFiles) {
        if (!record[0]) {
            if (!left) {
                break;
            }
            left--;
            read->Sector++;
            record = func_0018B010();
        }
        if (record[0x19] & 2) {
            char name[0x10];
            char path[0x40];
            func_0025A55C(name, record + 0x21);
            name[static_cast<signed char>(record[0x20])] = '/';
            name[static_cast<signed char>(record[0x20]) + 1] = 0;
            libc__strcpy_newlib_(path, D_0028AB80);
            libc__strcat(D_0028AB80, name);
            func_0018B110(getInt(record + 2),
                          getUnsigned(record + 10) >> 11, maxFiles);
            func_0018B010();
            libc__strcpy_newlib_(D_0028AB80, path);
        } else {
            char name[0x50];
            int length = static_cast<signed char>(record[0x20]);
            MEM_copy(name, record + 0x21, length - 2);
            tDiscFile* file = &D_00285B00.Files[D_00285B00.NumFiles];
            name[static_cast<signed char>(record[0x20]) - 2] = 0;
            libc__strcpy_newlib_(file->Path, D_0028AB80);
            libc__strcat(file->Path, name);
            file->Sector = getInt(record + 2);
            file->Size = getInt(record + 10);
            file->Hash = func_0018B0B8(file->Path);
            D_00285B00.NumFiles++;
        }
        record += static_cast<signed char>(record[0]);
    }
    read->Sector = previous;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B300__FPCcT0);
#ifdef SKIP_ASM
int func_0018B300(const char* a, const char* b)
{
    return libc__strcmp(a, b);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B320__FPC9tDiscFileT0);
#ifdef SKIP_ASM
// Sorts by hash; two the same make the table search by name.
int func_0018B320(const tDiscFile* a, const tDiscFile* b)
{
    int difference = a->Hash - b->Hash;
    if (!difference) {
        D_00285B00.Compare = reinterpret_cast<tDiscCompare>(func_0018B300);
    }
    return difference;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B348__FPCUiPC9tDiscFile);
#ifdef SKIP_ASM
int func_0018B348(const unsigned int* hash, const tDiscFile* file)
{
    return *hash - file->Hash;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B358__Fi);
#ifdef SKIP_ASM
// The drive's interrupt.
void func_0018B358(int reason)
{
    if (reason == 1) {
        iSignalSema(D_00285B00.Semaphore);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B378__Fv);
#ifdef SKIP_ASM
// Starts the transfer of read->
void func_0018B378()
{
    tDiscRead* read = &D_00285B00.Read;
    if (D_002C4E9C) {
        D_002C4E9C(D_002C4EA0, read->Sector, read->Sectors);
    }
    void* dest = D_00285B00.Flags & 1 ? static_cast<void*>(D_00285B00.Buffer) : static_cast<void*>(read->Dest);
    bool started = false;
    for (int i = 0; i < 3; i++) {
        if (func_002486D0(read->Sector, read->Sectors, dest, &D_00285B00.Mode)) {
            if (D_00285B00.Timeout == -1) {
                D_00285B00.Timeout = D_002C5AA0 + D_002C5AB4 * 1000;
            }
            started = true;
            break;
        }
    }
    if (!started) {
        D_00285B00.Timeout = D_002C5AA0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B488__Fv);
#ifdef SKIP_ASM
// 91.8%: retail reads the sector before the copy out of the buffer, and keeps -1 in a saved register.
// The reading thread.
void func_0018B488()
{
    tDiscRead* read = &D_00285B00.Read;
    for (;;) {
        WaitSema(D_00285B00.Semaphore);
        if (func_002497E0()) {
            if (D_00285B00.Timeout > 0) {
                if (--D_00285B00.Retries > 0) {
                    func_0018B378();
                } else {
                    D_00285B00.Timeout = D_002C5AA0;
                }
            }
            continue;
        }
        if (D_00285B00.Flags & 1) {
            D_00285B00.Flags &= ~1;
            MEM_copy(read->Dest, D_00285B00.Buffer + read->Offset, read->Bytes);
            D_00285B00.BufferSector = read->Sector;
        }
        int remaining = read->Remaining;
        if (remaining > 0) {
            read->Offset = 0;
            read->Dest += read->Bytes;
            read->Sector += read->Sectors;
            if (remaining < 0x800) {
                read->Sectors = 1;
                D_00285B00.Flags |= 1;
                read->Bytes = remaining;
            } else if (reinterpret_cast<int>(read->Dest) & 0x3F) {
                read->Bytes = 0x800;
                D_00285B00.Flags |= 1;
                read->Sectors = 1;
            } else {
                int bytes = remaining & -0x800;
                D_00285B00.Flags &= ~1;
                read->Sectors = bytes >> 11;
                read->Bytes = bytes;
            }
            read->Remaining = remaining - read->Bytes;
            func_0018B378();
        } else if (D_00285B00.Callback) {
            if (D_002C4E9C) {
                D_002C4E9C(D_002C4EA0, 0, 0);
            }
            D_00285B00.Timeout = -1;
            D_00285B00.Callback(1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B628__Fv);
#ifdef SKIP_ASM
// 73.9%: the delay loops and the loop over the sectors are laid out differently.
// Waits for the drive after a read has timed out, reads the rest sector by sector and starts the drive's
// interrupt and the thread again.
void func_0018B628()
{
    long delay = 0x10000;
    for (;;) {
        for (long i = delay; i > 0; i--) {
        }
        FlushCache(0);
        func_002479D0(0);
        func_00249218(0);
        func_00249410(0);
        if (func_002486D0(0x10, 1, D_00285B00.Buffer, &D_00285B00.Mode)) {
            func_00248F88(0);
            int error = func_002497E0();
            FlushCache(0);
            if (!error) {
                for (long i = delay; i > 0; i--) {
                }
                while (D_00285B00.Read.Sectors) {
                    func_00249410(0);
                    func_002486D0(D_00285B00.Read.Sector, 1,
                                  D_00285B00.Flags & 1 ? static_cast<void*>(D_00285B00.Buffer)
                                                       : static_cast<void*>(D_00285B00.Read.Dest),
                                  &D_00285B00.Mode);
                    int busy;
                    do {
                        busy = 0;
                        func_00248F88(1);
                        for (long i = 0x100000; i > 0; i--) {
                        }
                    } while (busy);
                    if (func_002497E0()) {
                        break;
                    }
                    D_00285B00.Read.Sector++;
                    D_00285B00.Read.Dest += 0x800;
                    D_00285B00.Read.Bytes -= 0x800;
                    D_00285B00.Read.Sectors--;
                }
            }
        }
        if (!func_002497E0()) {
            break;
        }
        delay <<= 1;
    }
    SYNCTASK_del(func_0018B628);
    func_00247B40(0xB, D_00286380, 0x800);
    func_002479D0(func_0018B358);
    func_00264600(D_00285B00.Semaphore);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B850__Fv);
#ifdef SKIP_ASM
// Each frame: gives the read up when it has taken too long.
int func_0018B850()
{
    if (D_00285B00.Timeout != -1 && D_00285B00.Timeout < D_002C5AA0) {
        D_00285B00.Timeout = -1;
        SYNCTASK_add(func_0018B628, 0, 0);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018B8A8__FiiP9tDiscFilePFi_v);
#ifdef SKIP_ASM
// 67.0%: the stack frame and the order of the parameter records differ (the drive library's structures are guessed).
// Makes the table of the disc's files and starts the reading thread; returns the number of files, or 0.
int func_0018B8A8(int unused, int maxFiles, tDiscFile* files, void (*callback)(int))
{
    MEM_fill(&D_00285B00, 0, sizeof(D_00285B00));
    MEM_fill(files, 0, maxFiles * sizeof(tDiscFile));
    MEM_fill(D_00286B80, 0xAEAEAEAE, sizeof(D_00286B80));
    MEM_fill(D_00286380, 0xAEAEAEAE, sizeof(D_00286380));
    if (!func_00249218(0)) {
        return 0;
    }
    int found = 0;
    func_00249410(0);
    if (func_00249690() == 0x12 || func_00249690() == 0x14) {
        found = 1;
    }
    if (found) {
        func_00249410(0);
        char clock[0x800];
        func_002489E8(clock);
        D_00285B00.Mode.SpindleControl = 1;
        D_00285B00.Read.Sector = 0x10;
        D_00285B00.Mode.TryCount = 0;
        D_00285B00.Mode.DataPattern = 0;
        unsigned char* descriptor = func_0018B010();
        D_0028AB80[0] = '/';
        D_00285B00.Files = files;
        D_0028AB80[1] = 0;
        func_0018B110(getInt(descriptor + 0x9E),
                      getUnsigned(descriptor + 0xA6) >> 11, maxFiles);
        D_00285B00.Compare = reinterpret_cast<tDiscCompare>(func_0018B348);
        func_0025A770(D_00285B00.Files, D_00285B00.NumFiles, sizeof(tDiscFile),
                      reinterpret_cast<tDiscCompare>(func_0018B320));
        if (D_00285B00.Compare == reinterpret_cast<tDiscCompare>(func_0018B300)) {
            func_0025A770(D_00285B00.Files, D_00285B00.NumFiles, sizeof(tDiscFile), D_00285B00.Compare);
        }
        tSemaParam sema;
        sema.InitCount = 0;
        sema.MaxCount = 0x20;
        D_00285B00.Semaphore = CreateSema(&sema);
        tThreadParam thread;
        thread.Entry = func_0018B488;
        thread.Stack = D_00286B80;
        thread.StackSize = sizeof(D_00286B80);
        thread.InitPriority = 0xC;
        thread.GpReg = D_002C8FF0;
        thread.Option = 0;
        int id = CreateThread(&thread);
        if (id > 0) {
            StartThread(id, 0);
            func_00247B40(0xB, D_00286380, 0x800);
            func_002479D0(func_0018B358);
            D_00285B00.Buffer = D_00285B80;
            D_00285B00.Timeout = -1;
            D_00285B00.Callback = callback;
            SYNCTASK_add(func_0018B850, 0, 0);
            return D_00285B00.NumFiles;
        }
    }
    func_00248E00();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018BB30__FPCciPi);
#ifdef SKIP_ASM
// 95.1%: retail tests the first character through the pointer it then steps.
// Looks a file up by name; index is its place in the table, counted from 1.
int func_0018BB30(const char* name, int unused, int* index)
{
    char path[0x40];
    path[0] = '/';
    const char* src = name + 1;
    if (*name != '/') {
        src = name;
    }
    char* dest = path + 1;
    for (; *src; src++, dest++) {
        if (*src == '\\') {
            *dest = '/';
        } else {
            *dest = ({ int c = *src; gCharClasses[c] & 2 ? c - 'a' + 'A' : c; });
        }
    }
    *dest = 0;

    tDiscFile* file;
    if (D_00285B00.Compare == reinterpret_cast<tDiscCompare>(func_0018B348)) {
        unsigned int hash = func_0018B0B8(path);
        file = static_cast<tDiscFile*>(
            func_002599D8(&hash, D_00285B00.Files, D_00285B00.NumFiles, sizeof(tDiscFile), D_00285B00.Compare));
    } else {
        file = static_cast<tDiscFile*>(
            func_002599D8(path, D_00285B00.Files, D_00285B00.NumFiles, sizeof(tDiscFile), D_00285B00.Compare));
    }
    if (!file) {
        *index = 0;
        return 0;
    }
    *index = file - D_00285B00.Files + 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018BC78__FiPcii);
#ifdef SKIP_ASM
// 93.5%: retail keeps one value more in a saved register.
// Starts reading a file: at most length bytes from offset into dest; returns how many will be read.
int func_0018BC78(int index, char* dest, int offset, int length)
{
    tDiscFile* file = &D_00285B00.Files[index - 1];
    tDiscRead* read = &D_00285B00.Read;
    int aligned = offset >= 0 ? offset : offset + 0x7FF;
    int skip = offset - ((aligned >> 11) << 11);
    D_002C4EA0 = file;
    int left = file->Size - offset;
    read->Offset = skip;
    int count = left < length ? left : length;
    read->Dest = dest;
    if (skip) {
        read->Sectors = 1;
        D_00285B00.Flags |= 1;
        read->Bytes = skip + count > 0x800 ? 0x800 - skip : count;
    } else if (count < 0x800) {
        read->Sectors = 1;
        D_00285B00.Flags |= 1;
        read->Bytes = count;
    } else if (reinterpret_cast<int>(dest) & 0x3F) {
        read->Sectors = 1;
        read->Bytes = 0x800;
        D_00285B00.Flags |= 1;
    } else {
        int bytes = count & -0x800;
        D_00285B00.Flags &= ~1;
        read->Bytes = bytes;
        read->Sectors = bytes >> 11;
    }
    int bytes = read->Bytes;
    int sectors = offset >= 0 ? offset : offset + 0x7FF;
    read->Remaining = count - bytes;
    read->Sector = file->Sector + (sectors >> 11);
    if (read->Sector == D_00285B00.BufferSector && bytes <= 0x800) {
        MEM_copy(read->Dest, D_00285B00.Buffer + read->Offset, bytes);
        int remaining = read->Remaining;
        if (remaining > 0) {
            read->Offset = 0;
            read->Dest += read->Bytes;
            read->Sector++;
            if (remaining < 0x800) {
                read->Sectors = 1;
                D_00285B00.Flags |= 1;
                read->Bytes = remaining;
            } else if (reinterpret_cast<int>(read->Dest) & 0x3F) {
                read->Bytes = 0x800;
                read->Sectors = 1;
                D_00285B00.Flags |= 1;
            } else {
                int whole = remaining & -0x800;
                D_00285B00.Flags &= ~1;
                read->Bytes = whole;
                read->Sectors = whole >> 11;
            }
            read->Remaining = remaining - read->Bytes;
        } else if (D_00285B00.Callback) {
            if (D_002C4E9C) {
                D_002C4E9C(D_002C4EA0, 0, 0);
            }
            D_00285B00.Timeout = -1;
            D_00285B00.Callback(1);
            return count;
        }
    }
    if (D_002C4E9C) {
        D_002C4E9C(D_002C4EA0, read->Sector, read->Sectors);
    }
    D_00285B00.Retries = 3;
    func_0018B378();
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018BF30__FiPcPi);
#ifdef SKIP_ASM
// A file's name and size by its place in the table.
int func_0018BF30(int index, char* name, int* size)
{
    tDiscFile* file = &D_00285B00.Files[index - 1];
    if (name) {
        func_0025C0C8(name, file->Path, sizeof(file->Path));
    }
    if (size) {
        *size = file->Size;
    }
    return file->Size;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018B010", func_0018BF98__FPCc);
#ifdef SKIP_ASM
tDiscFile* func_0018BF98(const char* name)
{
    int index;
    if (func_0018BB30(name, 0, &index)) {
        return &D_00285B00.Files[index - 1];
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The sector buffer.
unsigned char D_00285B80[2048] = { 0 };

// The drive's interrupt stack.
char D_00286380[2048] = { 0 };

// The thread's stack.
char D_00286B80[16384] = { 0 };

// The directory being listed.
char D_0028AB80[64] = { 0 };

tDisc D_00285B00 = { 0 };
#endif
