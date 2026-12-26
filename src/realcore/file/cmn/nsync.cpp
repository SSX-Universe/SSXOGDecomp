#include "common.h"

#ifdef SKIP_ASM
// The synchronous file calls of EA's library.
extern const char D_002C59A8[];  // "host0:"
extern const char D_002C59B0[5];  // ".viv"; the size makes it gp-relative
extern const char* kCdPrefix;   // "cd:"
extern const char* kHostPrefix;   // "host0:"
extern const char currentdirectory[];  // the separator put before a relative path
extern int sync_priority;           // the priority of the loads
extern int hostreadfd;           // a host file that is open, or -1
extern int currentfilesystem;           // the device a path with no prefix is on: 1 the disc, 2 the host
extern int availablefilesystems;           // the devices that can be used
extern int mb_default;           // the default memory flags
extern int gAddedBigFile;           // the big file FILESYNC_setaddbig added
static char gAddedBigName[64];        // and its name

extern "C" {
int func_0025BF10(const char* a, const char* b, int count); // strncmp
int libc__strlen(const char* text);                        // strlen
char* func_0025B910(const char* text, int ch);              // strchr
char* libc__strcat(char* dest, const char* src);
char* libc__strcpy_newlib_(char* dest, const char* src);
int func_00267A70(const char* name, int flags);              // sceOpen
int func_00267F20(int fd, const void* data, int size);       // sceWrite
int func_00267BC8(int fd);                                   // sceClose
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
void MEM_copy(void* dest, const void* src, int size);
int MEM_size(void* block);     // an allocated block's size
int FILE_unpacksizebytype(const void* data); // the unpacked size, 0 when not packed
int FILE_unpack(const void* data, void* dest); // unpacks
void* FILE_loadz(const char* name, int flags); // loads a file into a new block
int FILE_loadatz(const char* name, void* buffer, int size);
int FILE_loadat(const char* name, void* address, int maxsize);
int returnZero(const char* name);
int FILESYS_atomic(void (*callback)(int, int, void*), int a1, int priority, void* userdata);
void loadfileatom(int op, int status, void* userdata);
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);
int FILESYS_closesync(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int FILESYS_addbigsync(const char* name, int flags, int priority, int* handle);
int FILESYS_delbigsync(int handle, int priority);
void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(void);
int FILEDEV_readexec(void);
void SYNCTASK_add(int (*func)(void), int interval, int delay);
int findDiscFileIndex__FPCciPi(const char* name, int mode, int* handle);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_save);
#ifdef SKIP_ASM
// Writes data to a new file on the host.
extern "C" int FILE_save(const char* path, const void* data, int size)
{
    char name[0x100];

    name[0] = 0;
    if (func_0025BF10(path, "host0:", 6) != 0) {
        __builtin_strcpy(name, "host0:");
    }
    libc__strcat(name, path);
    int fd = func_00267A70(name, 0x603);
    if (fd >= 0) {
        func_00267F20(fd, data, size);
        func_00267BC8(fd);
    }
    return fd >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_savez);
#ifdef SKIP_ASM
// The same as FILE_save.
extern "C" int FILE_savez(const char* path, const void* data, int size)
{
    char name[0x100];

    name[0] = 0;
    if (func_0025BF10(path, "host0:", 6) != 0) {
        __builtin_strcpy(name, "host0:");
    }
    libc__strcat(name, path);
    int fd = func_00267A70(name, 0x603);
    if (fd >= 0) {
        func_00267F20(fd, data, size);
        func_00267BC8(fd);
    }
    return fd >= 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", filesizeatom);
#ifdef SKIP_ASM
// A file's size; 0 when it can't be opened.
extern "C" int filesizeatom(int priority, const char** name)
{
    int handle;

    if (FILESYS_opensync(*name, 1, priority, &handle)) {
        int size = FILESYS_sizesync(handle, priority - 1);
        FILESYS_closesync(handle, priority - 1);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", loadfileatatom);
#ifdef SKIP_ASM
// Reads a file into the caller's buffer; returns the bytes read.
extern "C" int loadfileatatom(int priority, void** request)
{
    int handle;
    int size = reinterpret_cast<int>(request[2]);

    if (size <= 0) {
        size = 0x7FFFFFFF;
    }
    if (FILESYS_opensync(static_cast<char*>(request[0]), 1, priority, &handle)) {
        size = FILESYS_readsync(handle, 0, request[1], size, priority - 1);
        FILESYS_closesync(handle, priority - 1);
        return size;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", scatterloadatom);
#ifdef SKIP_ASM
// Queues an operation for each of a list of files; 0 when one of them couldn't be queued.
extern "C" int scatterloadatom(int priority, int* request)
{
    struct {
        const char* name;
        int Unknown04;
        int value;
        int Unknown0C;
    } args;
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    // the request, typed: with int results the compiler cannot move the count load above the store
    struct REQ { int count; const char** names; void** results; int value; };
    REQ* r = reinterpret_cast<REQ*>(request);
    int ok = 1;

    for (int i = 0; i < r->count; i++) {
        args.value = r->value;
        args.Unknown0C = 0;
        const char* name = r->names[i];
        args.name = name;
        int op = FILESYS_atomic(loadfileatom, returnZero(name), sync_priority, &args);
        if (op == 0) {
            ok = 0;
        }
        r->results[i] = reinterpret_cast<void*>(op);
    }
    return ok;
}
#endif

#ifdef SKIP_ASM
// Writes back and invalidates the whole data cache: 64 sets of two 64-byte lines (cache operation 0x14).
// Hand-written in retail (the same loop as SSX Tricky's); no C produces these instructions.
static inline void flushDataCache()
{
    asm volatile(".set noreorder\n\t"
                 "addiu $8, $0, 0\n"
                 "1:\n\t"
                 "sync\n\t"
                 "cache 0x14, 0($8)\n\t"
                 "sync\n\t"
                 "cache 0x14, 1($8)\n\t"
                 "sync\n\t"
                 "addiu $8, $8, 0x40\n\t"
                 "slti $9, $8, 0x1000\n\t"
                 "bnez $9, 1b\n\t"
                 "nop\n\t"
                 "nop\n\t"
                 ".set reorder"
                 : : : "$8", "$9");
}

#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_loadpackz);
#ifdef SKIP_ASM
// Loads a file into a new block, unpacking it when it is packed.
extern "C" void* FILE_loadpackz(const char* name, int flags)
{
    void* block = FILE_loadz(name, flags);

    if (block == 0) {
        return 0;
    }
    int packed = MEM_size(block);
    int size = FILE_unpacksizebytype(block);
    if (packed != 0 && size != 0) {
        void* copy = REAL__MEM_alloc(name, packed, flags ^ 0x10);
        if (copy == 0) {
            REAL__MEM_free(block);
            return 0;
        }
        MEM_copy(copy, block, packed);
        REAL__MEM_free(block);
        block = REAL__MEM_alloc(name, size, flags);
        if (block != 0 && !FILE_unpack(copy, block)) {
            REAL__MEM_free(block);
            block = 0;
        }
        REAL__MEM_free(copy);
        flushDataCache();
    }
    return block;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_unpacksize);
#ifdef SKIP_ASM
// The unpacked size of a file, from its first 128 bytes.
extern "C" int FILE_unpacksize(const char* name)
{
    char header[0x80];

    FILE_loadatz(name, header, sizeof(header));
    return FILE_unpacksizebytype(header);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_unpacksizez);
#ifdef SKIP_ASM
extern "C" int FILE_unpacksizez(const char* name)
{
    char header[0x80];

    if (FILE_loadatz(name, header, sizeof(header)) == 0) {
        return 0;
    }
    return FILE_unpacksizebytype(header);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_loadpack);
#ifdef SKIP_ASM
extern "C" void* FILE_loadpack(const char* name, int flags)
{
    return FILE_loadpackz(name, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILE_loadinto);
#ifdef SKIP_ASM
// Loads a file into the caller's buffer, unpacking it when it is packed; returns the bytes copied.
extern "C" int FILE_loadinto(const char* name, void* dest, int maxsize)
{
    void* block = FILE_loadz(name, 0x10);

    if (block == 0) {
        return 0;
    }
    int size = MEM_size(block);
    int unpacked = FILE_unpacksizebytype(block);
    if (size > 0 && unpacked > 0) {
        void* out = REAL__MEM_alloc(name, unpacked, 0x10);
        if (out != 0 && !FILE_unpack(block, out)) {
            REAL__MEM_free(out);
            out = 0;
        }
        REAL__MEM_free(block);
        if (out == 0) {
            return 0;
        }
        block = out;
        size = unpacked;
    }
    if (maxsize > 0 && maxsize < size) {
        size = maxsize;
    }
    MEM_copy(dest, block, size);
    REAL__MEM_free(block);
    flushDataCache();
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237278);
#ifdef SKIP_ASM
// The same as FILE_loadinto.
extern "C" int func_00237278(const char* name, void* dest, int maxsize)
{
    void* block = FILE_loadz(name, 0x10);

    if (block == 0) {
        return 0;
    }
    int size = MEM_size(block);
    int unpacked = FILE_unpacksizebytype(block);
    if (size > 0 && unpacked > 0) {
        void* out = REAL__MEM_alloc(name, unpacked, 0x10);
        if (out != 0 && !FILE_unpack(block, out)) {
            REAL__MEM_free(out);
            out = 0;
        }
        REAL__MEM_free(block);
        if (out == 0) {
            return 0;
        }
        block = out;
        size = unpacked;
    }
    if (maxsize > 0 && maxsize < size) {
        size = maxsize;
    }
    MEM_copy(dest, block, size);
    REAL__MEM_free(block);
    flushDataCache();
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_exists);
#ifdef SKIP_ASM
extern "C" int FILE_exists(const char* name);
extern "C" int FILESYNC_exists(const char* name)
{
    return FILE_exists(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_size);
#ifdef SKIP_ASM
extern "C" int FILE_size(const char* name);
extern "C" int FILESYNC_size(const char* name)
{
    return FILE_size(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_sizez);
#ifdef SKIP_ASM
extern "C" int FILE_sizez(const char* name);
extern "C" int FILESYNC_sizez(const char* name)
{
    return FILE_sizez(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_loadfileadr);
#ifdef SKIP_ASM
extern "C" void* REAL__loadfileadr_(const char* path, int flags);
extern "C" void* FILESYNC_loadfileadr(const char* path, int flags)
{
    return REAL__loadfileadr_(path, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_loadz);
#ifdef SKIP_ASM
extern "C" void* FILESYNC_loadz(const char* name, int flags)
{
    return FILE_loadz(name, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_loadat);
#ifdef SKIP_ASM
extern "C" void* FILESYNC_loadat(const char* name, void* address)
{
    return FILE_loadat(name, address, 0) ? address : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_loadatz);
#ifdef SKIP_ASM
extern "C" void* FILESYNC_loadatz(const char* name, void* address)
{
    return FILE_loadatz(name, address, 0) ? address : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_scatterload);
#ifdef SKIP_ASM
extern "C" int FILE_scatterload(int count, const char** names, void** results, int flags);
extern "C" int FILESYNC_scatterload(int count, const char** names, void** results, int flags)
{
    return FILE_scatterload(count, names, results, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_scatterloadz);
#ifdef SKIP_ASM
extern "C" int FILE_scatterloadz(int count, const char** names, void** results, int flags);
extern "C" int FILESYNC_scatterloadz(int count, const char** names, void** results, int flags)
{
    return FILE_scatterloadz(count, names, results, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_save);
#ifdef SKIP_ASM
extern "C" int FILESYNC_save(const char* path, const void* data, int size)
{
    return FILE_save(path, data, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_savez);
#ifdef SKIP_ASM
extern "C" int FILESYNC_savez(const char* path, const void* data, int size)
{
    return FILE_savez(path, data, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_setaddbig);
#ifdef SKIP_ASM
// Swaps the added big file for the named one (".viv" when it has no extension); returns its name, or 0.
extern "C" char* FILESYNC_setaddbig(const char* name)
{
    if (gAddedBigFile != 0) {
        FILESYS_delbigsync(gAddedBigFile, 100);
        gAddedBigFile = 0;
    }
    if (name != 0) {
        libc__strcpy_newlib_(gAddedBigName, name);
        if (func_0025B910(gAddedBigName, '.') == 0) {
            libc__strcat(gAddedBigName, D_002C59B0);
        }
        FILESYS_addbigsync(gAddedBigName, mb_default ^ 0x10, 100, &gAddedBigFile);
    }
    return gAddedBigFile != 0 ? gAddedBigName : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_getaddbig);
#ifdef SKIP_ASM
extern "C" char* FILESYNC_getaddbig(void)
{
    return gAddedBigFile != 0 ? gAddedBigName : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", FILESYNC_loadbigheader);
#ifdef SKIP_ASM
extern "C" int FILE_loadbigheader(const char* name);
extern "C" int FILESYNC_loadbigheader(const char* name)
{
    return FILE_loadbigheader(name);
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char D_002C59B0[] = ".viv";
int gAddedBigFile;
#endif
