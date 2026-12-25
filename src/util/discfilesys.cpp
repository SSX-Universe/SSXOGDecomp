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
extern tDisc gDisc;
extern unsigned char gDiscSectorBuffer[0x800]; // the sector buffer
extern char gDiscInterruptStack[0x800];          // the drive's interrupt stack
extern char gDiscThreadStack[0x4000];         // the thread's stack
extern char gDiscDirectory[0x40];           // the directory being listed

extern void (*gDiscTransferCallback)(tDiscFile* file, int sector, int sectors); // told of each transfer, when set
extern tDiscFile* gDiscReadFile;                                         // the file being read
extern volatile int libticks;                                                // the frame count
extern int TIMERhz;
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
int func_00248F88(int mode);  // waits for, or (mode 1) asks after, the last command: nonzero while busy
int func_00249218(int mode);
int func_00249410(int mode); // waits for the drive
int func_00249690();          // the kind of disc
int func_002497E0();          // the drive's error
void func_00264600(int semaphore);
void iSignalSema(int semaphore);
void WaitSema(int semaphore); // waits for it
int CreateSema(tSemaParam* param);
int CreateThread(tThreadParam* param);
void StartThread(int thread, void* arg);
void FlushCache(int operation);
void func_0025A55C(void* dest, const void* src, int size);                                           // memcpy
void* func_002599D8(const void* key, const void* base, int count, int size, tDiscCompare compare); // bsearch
void func_0025A770(void* base, int count, int size, tDiscCompare compare);                         // qsort
char* func_0025C0C8(char* dest, const char* src, int count);                                       // strncpy
}

unsigned char* readDiscSector();
unsigned int hashDiscPath(const char* path);
void addDiscDirectory(int sector, int sectors, int maxFiles);
int compareDiscPaths(const char* a, const char* b);
int compareDiscFiles(const tDiscFile* a, const tDiscFile* b);
int compareHashToDiscFile(const unsigned int* hash, const tDiscFile* file);
void onDiscInterrupt(int reason);
void startDiscTransfer();
void discReadThread();
int recoverDiscRead();
int checkDiscReadTimeout();
int findDiscFileIndex(const char* name, int unused, int* index);
#endif

INCLUDE_ASM("util/discfilesys", readDiscSector__Fv);
#ifdef SKIP_ASM
// Reads the sector of gDisc.Read into the buffer, until it succeeds.
unsigned char* readDiscSector()
{
    int tries = 10;
    int done;
    do {
        if (!tries) {
            func_00249218(0);
            tries = 10;
        }
        func_00249410(0);
        done = func_002486D0(gDisc.Read.Sector, 1, gDiscSectorBuffer, &gDisc.Mode);
        func_00248F88(0);
        if (done) {
            done = func_002497E0() == 0;
        }
        if (!done) {
            tries--;
        }
    } while (!done);
    return gDiscSectorBuffer;
}
#endif

INCLUDE_ASM("util/discfilesys", hashDiscPath__FPCc);
#ifdef SKIP_ASM
// The ELF hash of a path.
unsigned int hashDiscPath(const char* path)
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

INCLUDE_ASM("util/discfilesys", addDiscDirectory__Fiii);
#ifdef SKIP_ASM
// 77.2%: the stack layout and register use differ; the logic follows retail.
// Adds a directory's files to the table, its directories' too.
void addDiscDirectory(int sector, int sectors, int maxFiles)
{
    tDiscRead* read = &gDisc.Read;
    int left = sectors - 1;
    int previous = read->Sector;
    read->Sector = sector;
    unsigned char* record = readDiscSector();
    record += static_cast<signed char>(record[0]); // "." and ".."
    record += static_cast<signed char>(record[0]);

    while (gDisc.NumFiles < maxFiles) {
        if (!record[0]) {
            if (!left) {
                break;
            }
            left--;
            read->Sector++;
            record = readDiscSector();
        }
        if (record[0x19] & 2) {
            char name[0x10];
            char path[0x40];
            func_0025A55C(name, record + 0x21, static_cast<signed char>(record[0x20]));
            name[static_cast<signed char>(record[0x20])] = '/';
            name[static_cast<signed char>(record[0x20]) + 1] = 0;
            libc__strcpy_newlib_(path, gDiscDirectory);
            libc__strcat(gDiscDirectory, name);
            addDiscDirectory(getInt(record + 2),
                          getUnsigned(record + 10) >> 11, maxFiles);
            readDiscSector();
            libc__strcpy_newlib_(gDiscDirectory, path);
        } else {
            char name[0x50];
            int length = static_cast<signed char>(record[0x20]);
            MEM_copy(name, record + 0x21, length - 2);
            tDiscFile* file = &gDisc.Files[gDisc.NumFiles];
            name[static_cast<signed char>(record[0x20]) - 2] = 0;
            libc__strcpy_newlib_(file->Path, gDiscDirectory);
            libc__strcat(file->Path, name);
            file->Sector = getInt(record + 2);
            file->Size = getInt(record + 10);
            file->Hash = hashDiscPath(file->Path);
            gDisc.NumFiles++;
        }
        record += static_cast<signed char>(record[0]);
    }
    read->Sector = previous;
}
#endif

INCLUDE_ASM("util/discfilesys", compareDiscPaths__FPCcT0);
#ifdef SKIP_ASM
int compareDiscPaths(const char* a, const char* b)
{
    return libc__strcmp(a, b);
}
#endif

INCLUDE_ASM("util/discfilesys", compareDiscFiles__FPC9tDiscFileT0);
#ifdef SKIP_ASM
// Sorts by hash; two the same make the table search by name.
int compareDiscFiles(const tDiscFile* a, const tDiscFile* b)
{
    int difference = a->Hash - b->Hash;
    if (!difference) {
        gDisc.Compare = reinterpret_cast<tDiscCompare>(compareDiscPaths);
    }
    return difference;
}
#endif

INCLUDE_ASM("util/discfilesys", compareHashToDiscFile__FPCUiPC9tDiscFile);
#ifdef SKIP_ASM
int compareHashToDiscFile(const unsigned int* hash, const tDiscFile* file)
{
    return *hash - file->Hash;
}
#endif

INCLUDE_ASM("util/discfilesys", onDiscInterrupt__Fi);
#ifdef SKIP_ASM
// The drive's interrupt.
void onDiscInterrupt(int reason)
{
    if (reason == 1) {
        iSignalSema(gDisc.Semaphore);
    }
}
#endif

INCLUDE_ASM("util/discfilesys", startDiscTransfer__Fv);
#ifdef SKIP_ASM
// Starts the transfer of read->
void startDiscTransfer()
{
    tDiscRead* read = &gDisc.Read;
    if (gDiscTransferCallback) {
        gDiscTransferCallback(gDiscReadFile, read->Sector, read->Sectors);
    }
    void* dest = gDisc.Flags & 1 ? static_cast<void*>(gDisc.Buffer) : static_cast<void*>(read->Dest);
    bool started = false;
    for (int i = 0; i < 3; i++) {
        if (func_002486D0(read->Sector, read->Sectors, dest, &gDisc.Mode)) {
            if (gDisc.Timeout == -1) {
                gDisc.Timeout = libticks + TIMERhz * 1000;
            }
            started = true;
            break;
        }
    }
    if (!started) {
        gDisc.Timeout = libticks;
    }
}
#endif

INCLUDE_ASM("util/discfilesys", discReadThread__Fv);
#ifdef SKIP_ASM
// The reading thread.
void discReadThread()
{
    int none = -1; // set before the loop, and the unused words are part of retail's frame
    int unused[2];
    tDiscRead* read = &gDisc.Read;
    for (;;) {
        WaitSema(gDisc.Semaphore);
        if (func_002497E0()) {
            if (gDisc.Timeout > 0) {
                if (--gDisc.Retries > 0) {
                    startDiscTransfer();
                } else {
                    gDisc.Timeout = libticks;
                }
            }
            continue;
        }
        if (gDisc.Flags & 1) {
            gDisc.Flags &= ~1;
            gDisc.BufferSector = read->Sector;
            MEM_copy(read->Dest, gDisc.Buffer + read->Offset, read->Bytes);
        }
        int remaining = read->Remaining;
        if (remaining > 0) {
            read->Offset = 0;
            read->Dest += read->Bytes;
            read->Sector += read->Sectors;
            if (remaining < 0x800) {
                read->Sectors = 1;
                gDisc.Flags |= 1;
                read->Bytes = remaining;
            } else if (reinterpret_cast<int>(read->Dest) & 0x3F) {
                read->Bytes = 0x800;
                gDisc.Flags |= 1;
                read->Sectors = 1;
            } else {
                int bytes = remaining & -0x800;
                gDisc.Flags &= ~1;
                read->Sectors = bytes >> 11;
                read->Bytes = bytes;
            }
            read->Remaining = remaining - read->Bytes;
            startDiscTransfer();
        } else if (gDisc.Callback) {
            if (gDiscTransferCallback) {
                gDiscTransferCallback(gDiscReadFile, 0, 0);
            }
            gDisc.Timeout = none;
            gDisc.Callback(1);
        }
    }
}
#endif

INCLUDE_ASM("util/discfilesys", recoverDiscRead__Fv);
#ifdef SKIP_ASM
// 98.90%: retail keeps the last delay loop's count (0xFFFFF) in a saved register across the sector loop; ours loads it
// inside. Tried the loop forms, int and long counters and an inline delay function.
// Waits for the drive after a read has timed out, reads the rest sector by sector and starts the drive's
// interrupt and the thread again.
int recoverDiscRead()
{
    long delay = 0x8000;
    for (;;) {
        delay <<= 1;
        for (long i = 0; i < delay; i++) {}
        FlushCache(0);
        func_002479D0(0);
        func_00249218(0);
        func_00249410(0);
        if (func_002486D0(0x10, 1, gDisc.Buffer, &gDisc.Mode)) {
            func_00248F88(0);
            int error = func_002497E0();
            FlushCache(0);
            if (!error) {
                for (long i = 0; i < delay; i++) {}
                long wait = 0xFFFFF;
                while (gDisc.Read.Sectors) {
                    func_00249410(0);
                    func_002486D0(gDisc.Read.Sector, 1,
                                  gDisc.Flags & 1 ? static_cast<void*>(gDisc.Buffer)
                                                       : static_cast<void*>(gDisc.Read.Dest),
                                  &gDisc.Mode);
                    int busy = 0;
                    do {
                        busy = func_00248F88(1);
                        for (long i = 0; i < 0x100000; i++) {}
                    } while (busy);
                    if (func_002497E0()) {
                        break;
                    }
                    gDisc.Read.Sector++;
                    gDisc.Read.Sectors--;
                    gDisc.Read.Dest += 0x800;
                    gDisc.Read.Bytes -= 0x800;
                }
            }
        }
        if (!func_002497E0()) {
            break;
        }
    }
    SYNCTASK_del(recoverDiscRead);
    func_00247B40(0xB, gDiscInterruptStack, 0x800);
    func_002479D0(onDiscInterrupt);
    func_00264600(gDisc.Semaphore);
    return 0;
}
#endif

INCLUDE_ASM("util/discfilesys", checkDiscReadTimeout__Fv);
#ifdef SKIP_ASM
// Each frame: gives the read up when it has taken too long.
int checkDiscReadTimeout()
{
    if (gDisc.Timeout != -1 && gDisc.Timeout < libticks) {
        gDisc.Timeout = -1;
        SYNCTASK_add(recoverDiscRead, 0, 0);
    }
    return 0;
}
#endif

INCLUDE_ASM("util/discfilesys", initDiscFileSystem__FiiP9tDiscFilePFi_v);
#ifdef SKIP_ASM
// 67.0%: the stack frame and the order of the parameter records differ (the drive library's structures are guessed).
// Makes the table of the disc's files and starts the reading thread; returns the number of files, or 0.
int initDiscFileSystem(int unused, int maxFiles, tDiscFile* files, void (*callback)(int))
{
    MEM_fill(&gDisc, 0, sizeof(gDisc));
    MEM_fill(files, 0, maxFiles * sizeof(tDiscFile));
    MEM_fill(gDiscThreadStack, 0xAEAEAEAE, sizeof(gDiscThreadStack));
    MEM_fill(gDiscInterruptStack, 0xAEAEAEAE, sizeof(gDiscInterruptStack));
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
        gDisc.Mode.SpindleControl = 1;
        gDisc.Read.Sector = 0x10;
        gDisc.Mode.TryCount = 0;
        gDisc.Mode.DataPattern = 0;
        unsigned char* descriptor = readDiscSector();
        gDiscDirectory[0] = '/';
        gDisc.Files = files;
        gDiscDirectory[1] = 0;
        addDiscDirectory(getInt(descriptor + 0x9E),
                      getUnsigned(descriptor + 0xA6) >> 11, maxFiles);
        gDisc.Compare = reinterpret_cast<tDiscCompare>(compareHashToDiscFile);
        func_0025A770(gDisc.Files, gDisc.NumFiles, sizeof(tDiscFile),
                      reinterpret_cast<tDiscCompare>(compareDiscFiles));
        if (gDisc.Compare == reinterpret_cast<tDiscCompare>(compareDiscPaths)) {
            func_0025A770(gDisc.Files, gDisc.NumFiles, sizeof(tDiscFile), gDisc.Compare);
        }
        tSemaParam sema;
        sema.InitCount = 0;
        sema.MaxCount = 0x20;
        gDisc.Semaphore = CreateSema(&sema);
        tThreadParam thread;
        thread.Entry = discReadThread;
        thread.Stack = gDiscThreadStack;
        thread.StackSize = sizeof(gDiscThreadStack);
        thread.InitPriority = 0xC;
        thread.GpReg = D_002C8FF0;
        thread.Option = 0;
        int id = CreateThread(&thread);
        if (id > 0) {
            StartThread(id, 0);
            func_00247B40(0xB, gDiscInterruptStack, 0x800);
            func_002479D0(onDiscInterrupt);
            gDisc.Buffer = gDiscSectorBuffer;
            gDisc.Timeout = -1;
            gDisc.Callback = callback;
            SYNCTASK_add(checkDiscReadTimeout, 0, 0);
            return gDisc.NumFiles;
        }
    }
    func_00248E00();
    return 0;
}
#endif

INCLUDE_ASM("util/discfilesys", findDiscFileIndex__FPCciPi);
#ifdef SKIP_ASM
// 95.1%: retail tests the first character through the pointer it then steps.
// Looks a file up by name; index is its place in the table, counted from 1.
int findDiscFileIndex(const char* name, int unused, int* index)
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
    if (gDisc.Compare == reinterpret_cast<tDiscCompare>(compareHashToDiscFile)) {
        unsigned int hash = hashDiscPath(path);
        file = static_cast<tDiscFile*>(
            func_002599D8(&hash, gDisc.Files, gDisc.NumFiles, sizeof(tDiscFile), gDisc.Compare));
    } else {
        file = static_cast<tDiscFile*>(
            func_002599D8(path, gDisc.Files, gDisc.NumFiles, sizeof(tDiscFile), gDisc.Compare));
    }
    if (!file) {
        *index = 0;
        return 0;
    }
    *index = file - gDisc.Files + 1;
    return 1;
}
#endif

INCLUDE_ASM("util/discfilesys", startDiscFileRead__FiPcii);
#ifdef SKIP_ASM
// 93.66%: retail keeps one value more in a saved register; agrees with retail when run (100 trials, 83% covered)
// Starts reading a file: at most length bytes from offset into dest; returns how many will be read.
int startDiscFileRead(int index, char* dest, int offset, int length)
{
    tDiscFile* file = &gDisc.Files[index - 1];
    tDiscRead* read = &gDisc.Read;
    int aligned = offset >= 0 ? offset : offset + 0x7FF;
    int skip = offset - ((aligned >> 11) << 11);
    gDiscReadFile = file;
    int left = file->Size - offset;
    read->Offset = skip;
    int count;
    if (left < length) {
        count = left;
    } else {
        count = length;
    }
    read->Dest = dest;
    if (skip) {
        read->Sectors = 1;
        gDisc.Flags |= 1;
        read->Bytes = skip + count > 0x800 ? 0x800 - skip : count;
    } else if (count < 0x800) {
        read->Sectors = 1;
        gDisc.Flags |= 1;
        read->Bytes = count;
    } else if (reinterpret_cast<int>(dest) & 0x3F) {
        read->Sectors = 1;
        read->Bytes = 0x800;
        gDisc.Flags |= 1;
    } else {
        int bytes = count & -0x800;
        gDisc.Flags &= ~1;
        read->Bytes = bytes;
        read->Sectors = bytes >> 11;
    }
    int bytes = read->Bytes;
    int sectors = offset >= 0 ? offset : offset + 0x7FF;
    read->Remaining = count - bytes;
    read->Sector = file->Sector + (sectors >> 11);
    if (read->Sector == gDisc.BufferSector && bytes <= 0x800) {
        MEM_copy(read->Dest, gDisc.Buffer + read->Offset, bytes);
        int remaining = read->Remaining;
        if (remaining > 0) {
            read->Offset = 0;
            read->Dest += read->Bytes;
            read->Sector++;
            if (remaining < 0x800) {
                read->Sectors = 1;
                gDisc.Flags |= 1;
                read->Bytes = remaining;
            } else if (reinterpret_cast<int>(read->Dest) & 0x3F) {
                read->Bytes = 0x800;
                read->Sectors = 1;
                gDisc.Flags |= 1;
            } else {
                int whole = remaining & -0x800;
                gDisc.Flags &= ~1;
                read->Bytes = whole;
                read->Sectors = whole >> 11;
            }
            read->Remaining = remaining - read->Bytes;
        } else {
            // the buffer had all of it: no read to start
            if (gDisc.Callback) {
                if (gDiscTransferCallback) {
                    gDiscTransferCallback(gDiscReadFile, 0, 0);
                }
                gDisc.Timeout = -1;
                gDisc.Callback(1);
            }
            return count;
        }
    }
    if (gDiscTransferCallback) {
        gDiscTransferCallback(gDiscReadFile, read->Sector, read->Sectors);
    }
    gDisc.Retries = 3;
    startDiscTransfer();
    return count;
}
#endif

INCLUDE_ASM("util/discfilesys", getDiscFileInfo__FiPcPi);
#ifdef SKIP_ASM
// A file's name and size by its place in the table.
int getDiscFileInfo(int index, char* name, int* size)
{
    tDiscFile* file = &gDisc.Files[index - 1];
    if (name) {
        func_0025C0C8(name, file->Path, sizeof(file->Path));
    }
    if (size) {
        *size = file->Size;
    }
    return file->Size;
}
#endif

INCLUDE_ASM("util/discfilesys", findDiscFile__FPCc);
#ifdef SKIP_ASM
tDiscFile* findDiscFile(const char* name)
{
    int index;
    if (findDiscFileIndex(name, 0, &index)) {
        return &gDisc.Files[index - 1];
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The sector buffer.
unsigned char gDiscSectorBuffer[2048] = { 0 };

// The drive's interrupt stack.
char gDiscInterruptStack[2048] = { 0 };

// The thread's stack.
char gDiscThreadStack[16384] = { 0 };

// The directory being listed.
char gDiscDirectory[64] = { 0 };

tDisc gDisc = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
tDiscFile* gDiscReadFile = 0;
void (*gDiscTransferCallback)(tDiscFile* file, int sector, int sectors) = 0;
#endif
