#include "common.h"

#ifdef SKIP_ASM
// The synchronous file calls of EA's library.
extern const char D_002C59A8[];  // "host0:"
extern const char D_002C59B0[];  // ".viv"
extern const char* D_002C59BC;   // "cd:"
extern const char* D_002C59C8;   // "host0:"
extern const char D_002A3388[];  // the separator put before a relative path
extern int D_002C59A0;           // the priority of the loads
extern int D_002C59CC;           // a host file that is open, or -1
extern int D_002C5A54;           // the device a path with no prefix is on: 1 the disc, 2 the host
extern int D_002C5A58;           // the devices that can be used
extern int D_002C5AC0;           // the default memory flags
extern int D_002C5BE8;           // the big file func_00237528 added
extern char D_002D03C0[];        // and its name

extern "C" {
int func_0025BF10(const char* a, const char* b, int count); // strncmp
int func_0025BCF8(const char* text);                        // strlen
char* func_0025B910(const char* text, int ch);              // strchr
char* libc__strcat(char* dest, const char* src);
char* libc__strcpy_newlib_(char* dest, const char* src);
int func_00267A70(const char* name, int flags);              // sceOpen
int func_00267F20(int fd, const void* data, int size);       // sceWrite
int func_00267BC8(int fd);                                   // sceClose
void FlushCache(int mode);
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
void MEM_copy(void* dest, const void* src, int size);
int func_0023B460(void* block);     // an allocated block's size
int func_002365E8(const void* data); // the unpacked size, 0 when not packed
int func_00236440(const void* data, void* dest); // unpacks
void* func_002369F0(const char* name, int flags); // loads a file into a new block
int func_00236A98(const char* name, void* buffer, int size);
int FILE_loadat(const char* name, void* address, int maxsize);
int func_0023E600(const char* name);
int func_002395C8(void (*callback)(int, int, void*), int a1, int priority, void* userdata);
void func_002366C0(int op, int status, void* userdata);
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);
int FILESYS_closesync(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int FILESYS_addbigsync(const char* name, int flags, int priority, int* handle);
int FILESYS_delbigsync(int handle, int priority);
void FILESYS_setcurrentpath(const char* path);
void func_002385D0(void);
int func_00237A40(void);
void SYNCTASK_add(int (*func)(void), int interval, int delay);
int func_0018BB30__FPCciPi(const char* name, int mode, int* handle);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236C58);
#ifdef SKIP_ASM
// Writes data to a new file on the host.
extern "C" int func_00236C58(const char* path, const void* data, int size)
{
    char name[0x100];

    name[0] = 0;
    if (func_0025BF10(path, D_002C59A8, 6) != 0) {
        libc__strcpy_newlib_(name, D_002C59A8);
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

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236D18);
#ifdef SKIP_ASM
// The same as func_00236C58.
extern "C" int func_00236D18(const char* path, const void* data, int size)
{
    char name[0x100];

    name[0] = 0;
    if (func_0025BF10(path, D_002C59A8, 6) != 0) {
        libc__strcpy_newlib_(name, D_002C59A8);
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

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236DD8);
#ifdef SKIP_ASM
// A file's size; 0 when it can't be opened.
extern "C" int func_00236DD8(int priority, const char** name)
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

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236E48);
#ifdef SKIP_ASM
// Reads a file into the caller's buffer; returns the bytes read.
extern "C" int func_00236E48(int priority, void** request)
{
    int handle;
    int size = reinterpret_cast<int>(request[2]);

    if (size <= 0) {
        size = 0x7FFFFFFF;
    }
    if (FILESYS_opensync(static_cast<char*>(request[0]), 1, priority, &handle)) {
        int read = FILESYS_readsync(handle, 0, request[1], size, priority - 1);
        FILESYS_closesync(handle, priority - 1);
        return read;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236EE0);
#ifdef SKIP_ASM
// Queues an operation for each of a list of files; 0 when one of them couldn't be queued.
extern "C" int func_00236EE0(int priority, int* request)
{
    struct {
        const char* name;
        int Unknown04;
        int value;
        int Unknown0C;
    } args;
    int ok = 1;

    for (int i = 0; i < request[0]; i++) {
        args.value = request[3];
        args.Unknown0C = 0;
        args.name = reinterpret_cast<const char**>(request[1])[i];
        int op = func_002395C8(func_002366C0, func_0023E600(args.name), D_002C59A0, &args);
        if (op == 0) {
            ok = 0;
        }
        reinterpret_cast<int*>(request[2])[i] = op;
    }
    return ok;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00236FA0);
#ifdef SKIP_ASM
// Loads a file into a new block, unpacking it when it is packed.
extern "C" void* func_00236FA0(const char* name, int flags)
{
    void* block = func_002369F0(name, flags);

    if (block == 0) {
        return 0;
    }
    int packed = func_0023B460(block);
    int size = func_002365E8(block);
    if (packed != 0 && size != 0) {
        void* copy = REAL__MEM_alloc(name, packed, flags ^ 0x10);
        if (copy == 0) {
            REAL__MEM_free(block);
            return 0;
        }
        MEM_copy(copy, block, packed);
        REAL__MEM_free(block);
        block = REAL__MEM_alloc(name, size, flags);
        if (block != 0 && !func_00236440(copy, block)) {
            REAL__MEM_free(block);
            block = 0;
        }
        REAL__MEM_free(copy);
        FlushCache(0); // the original has the cache instructions inline
    }
    return block;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002370D0);
#ifdef SKIP_ASM
// The unpacked size of a file, from its first 128 bytes.
extern "C" int func_002370D0(const char* name)
{
    char header[0x80];

    func_00236A98(name, header, sizeof(header));
    return func_002365E8(header);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002370F8);
#ifdef SKIP_ASM
extern "C" int func_002370F8(const char* name)
{
    char header[0x80];

    if (func_00236A98(name, header, sizeof(header)) == 0) {
        return 0;
    }
    return func_002365E8(header);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237128);
#ifdef SKIP_ASM
extern "C" void* func_00237128(const char* name, int flags)
{
    return func_00236FA0(name, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237148);
#ifdef SKIP_ASM
// Loads a file into the caller's buffer, unpacking it when it is packed; returns the bytes copied.
extern "C" int func_00237148(const char* name, void* dest, int maxsize)
{
    void* block = func_002369F0(name, 0x10);

    if (block == 0) {
        return 0;
    }
    int size = func_0023B460(block);
    int unpacked = func_002365E8(block);
    if (size > 0 && unpacked > 0) {
        void* out = REAL__MEM_alloc(name, unpacked, 0x10);
        if (out != 0 && !func_00236440(block, out)) {
            REAL__MEM_free(out);
            out = 0;
        }
        REAL__MEM_free(block);
        block = out;
        if (out == 0) {
            return 0;
        }
        size = unpacked;
    }
    if (maxsize > 0 && maxsize < size) {
        size = maxsize;
    }
    MEM_copy(dest, block, size);
    REAL__MEM_free(block);
    FlushCache(0); // the original has the cache instructions inline
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237278);
#ifdef SKIP_ASM
// The same as func_00237148.
extern "C" int func_00237278(const char* name, void* dest, int maxsize)
{
    void* block = func_002369F0(name, 0x10);

    if (block == 0) {
        return 0;
    }
    int size = func_0023B460(block);
    int unpacked = func_002365E8(block);
    if (size > 0 && unpacked > 0) {
        void* out = REAL__MEM_alloc(name, unpacked, 0x10);
        if (out != 0 && !func_00236440(block, out)) {
            REAL__MEM_free(out);
            out = 0;
        }
        REAL__MEM_free(block);
        block = out;
        if (out == 0) {
            return 0;
        }
        size = unpacked;
    }
    if (maxsize > 0 && maxsize < size) {
        size = maxsize;
    }
    MEM_copy(dest, block, size);
    REAL__MEM_free(block);
    FlushCache(0);
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002373A8);
#ifdef SKIP_ASM
extern "C" int func_002368E8(const char* name);
extern "C" int func_002373A8(const char* name)
{
    return func_002368E8(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002373C8);
#ifdef SKIP_ASM
extern "C" int func_00236908(const char* name);
extern "C" int func_002373C8(const char* name)
{
    return func_00236908(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002373E8);
#ifdef SKIP_ASM
extern "C" int func_00236958(const char* name);
extern "C" int func_002373E8(const char* name)
{
    return func_00236958(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237408);
#ifdef SKIP_ASM
extern "C" void* REAL__loadfileadr_(const char* path, int flags);
extern "C" void* func_00237408(const char* path, int flags)
{
    return REAL__loadfileadr_(path, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237428);
#ifdef SKIP_ASM
extern "C" void* func_00237428(const char* name, int flags)
{
    return func_002369F0(name, flags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237448);
#ifdef SKIP_ASM
extern "C" void* func_00237448(const char* name, void* address)
{
    return FILE_loadat(name, address, 0) ? address : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237478);
#ifdef SKIP_ASM
extern "C" void* func_00237478(const char* name, void* address)
{
    return func_00236A98(name, address, 0) ? address : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002374A8);
#ifdef SKIP_ASM
extern "C" int FILE_scatterload(int priority, void* request);
extern "C" int func_002374A8(int priority, void* request)
{
    return FILE_scatterload(priority, request);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002374C8);
#ifdef SKIP_ASM
extern "C" int FILE_scatterloadz(int priority, void* request);
extern "C" int func_002374C8(int priority, void* request)
{
    return FILE_scatterloadz(priority, request);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002374E8);
#ifdef SKIP_ASM
extern "C" int func_002374E8(const char* path, const void* data, int size)
{
    return func_00236C58(path, data, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237508);
#ifdef SKIP_ASM
extern "C" int func_00237508(const char* path, const void* data, int size)
{
    return func_00236D18(path, data, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237528);
#ifdef SKIP_ASM
// Swaps the added big file for the named one (".viv" when it has no extension); returns its name, or 0.
extern "C" char* func_00237528(const char* name)
{
    if (D_002C5BE8 != 0) {
        FILESYS_delbigsync(D_002C5BE8, 100);
        D_002C5BE8 = 0;
    }
    if (name != 0) {
        libc__strcpy_newlib_(D_002D03C0, name);
        if (func_0025B910(D_002D03C0, '.') == 0) {
            libc__strcat(D_002D03C0, D_002C59B0);
        }
        FILESYS_addbigsync(D_002D03C0, D_002C5AC0 ^ 0x10, 100, &D_002C5BE8);
    }
    return D_002C5BE8 != 0 ? D_002D03C0 : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002375C8);
#ifdef SKIP_ASM
extern "C" char* func_002375C8(void)
{
    return D_002C5BE8 != 0 ? D_002D03C0 : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002375E8);
#ifdef SKIP_ASM
extern "C" int func_00236BB8(const char* name);
extern "C" int func_002375E8(const char* name)
{
    return func_00236BB8(name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237608);
#ifdef SKIP_ASM
extern "C" void func_00237608(const char* path)
{
    FILESYS_setcurrentpath(path);
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237610);
#ifdef SKIP_ASM
extern "C" void func_00237610(void)
{
    func_002385D0();
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237618);
#ifdef SKIP_ASM
// Turns a path into a full one for its device ('/' separators) and says which device it is.
extern "C" void func_00237618(const char* path, char* out, int* device)
{
    int type = D_002C5A54;

    *out = 0;
    if (func_0025B910(path, ':') != 0) {
        if (func_0025BF10(path, D_002C59BC, 3) == 0) {
            type = 1;
            path += 3;
        } else if (func_0025BF10(path, D_002C59C8, 6) == 0) {
            type = 2;
            path += 6;
        } else {
            if (D_002C5A54 == 1) {
                return;
            }
            if (path[2] != ':') {
                return;
            }
        }
    }
    if (type == 2) {
        libc__strcat(out, D_002C59C8);
    }
    if (*path != '\\' && *path != '/' && *path != '~') {
        libc__strcat(out, D_002A3388);
    }
    libc__strcat(out, path);
    for (; *out != 0; out++) {
        if (*out == '\\') {
            *out = '/';
        }
    }
    if (device != 0) {
        *device = type;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237758);
#ifdef SKIP_ASM
// Sets up the devices: the disc only, or the disc and the host.
extern "C" void func_00237758(int unused, int host)
{
    D_002C5A58 = 0;
    SYNCTASK_add(func_00237A40, 0, 0);
    if (host != 0) {
        D_002C5A58 |= 3;
        D_002C5A54 = 1;
    } else {
        D_002C5A58 |= 2;
        D_002C5A54 = 2;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_002377B8);
#ifdef SKIP_ASM
// Opens a file on its device; the handle's top byte is the device.
extern "C" int func_002377B8(const char* path, int mode, int* handle)
{
    char name[0x40];
    int device;

    func_00237618(path, name, &device);
    if (device == 1) {
        if (func_0018BB30__FPCciPi(name, mode, handle)) {
            *handle |= 0x1000000;
            return 1;
        }
    } else if (device == 2) {
        int flags;

        if ((mode & 7) == 1) {
            flags = 1;
        } else if ((mode & 7) == 0) {
            flags = 0x103;
        } else if ((mode & 7) == 6) {
            flags = 0x603;
        } else {
            *handle = -1;
            return 0;
        }
        *handle = func_00267A70(name, flags);
        if (*handle >= 0) {
            *handle |= device << 24;
            return 1;
        }
        *handle = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/nsync", func_00237898);
#ifdef SKIP_ASM
extern "C" int func_00237898(int handle)
{
    int fd = handle & 0xFFFFFF;

    if ((handle >> 24) == 2) {
        func_00267BC8(fd);
        if (D_002C59CC == fd) {
            D_002C59CC = -1;
        }
    }
    return 0;
}
#endif
