#include "common.h"

#ifdef SKIP_ASM
// The host read FILEDEV_readreq queues for the sync task (SSX 3's gReadRequest).
struct FILEDEV_READREQ {
    /* 0x00 */ int pending;
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};

extern volatile FILEDEV_READREQ gReadRequest;
extern const char* kCdPrefix;  // "cd:"
extern const char* kHostPrefix;  // "host0:"
extern const char currentdirectory[]; // the current directory
extern int hostreadfd;          // the host file last read, or -1
extern int currentfilesystem;          // the device a path with no prefix is on: 1 the disc, 2 the host
extern int availablefilesystems;          // the devices that can be used

extern "C" {
int func_0025BF10(const char* a, const char* b, int count); // strncmp
char* func_0025B910(const char* text, int ch);              // strchr
char* libc__strcat(char* dest, const char* src);
int func_00267A70(const char* name, int flags);              // sceOpen
int func_00267BC8(int fd);                                   // sceClose
int func_00267C80(int fd, int offset, int whence);           // sceLseek
int func_00267F20(int fd, const void* data, int size);       // sceWrite
void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(void);
int FILEDEV_readexec(void);
void SYNCTASK_add(int (*func)(void), int interval, int delay);
void iFILESYS_CommandCompleteCallback(int ok);
int findDiscFileIndex__FPCciPi(const char* name, int mode, int* handle);
int startDiscFileRead__FiPcii(int handle, char* data, int offset, int size);
int getDiscFileInfo__FiPcPi(int handle, char* a1, int* a2);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILE_setcurrentpath);
#ifdef SKIP_ASM
extern "C" void FILE_setcurrentpath(const char* path)
{
    FILESYS_setcurrentpath(path);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILE_getcurrentpath);
#ifdef SKIP_ASM
extern "C" void FILE_getcurrentpath(void)
{
    FILESYS_getcurrentpath();
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_resolvename);
#ifdef SKIP_ASM
// 94.6%: checked against the assembly; the same logic. Instruction order differs
// Turns a file name into a device path ('/' separators) and says which device it is on. A name with a ':' must
// start with the disc or the host prefix (dropped); another prefix is refused if the disc is the default, or unless
// its third character is the ':'.
extern "C" void FILEDEV_resolvename(const char* path, char* out, int* kind)
{
    int device;

    *out = 0;
    device = currentfilesystem;
    if (func_0025B910(path, ':') != 0) {
        if (func_0025BF10(path, kCdPrefix, 3) == 0) {
            device = 1;
            path += 3;
        } else if (func_0025BF10(path, kHostPrefix, 6) == 0) {
            device = 2;
            path += 6;
        } else {
            if (currentfilesystem == 1) {
                return;
            }
            if (reinterpret_cast<const unsigned char*>(path)[2] != ':') {
                return;
            }
        }
    }
    if (device == 2) {
        libc__strcat(out, kHostPrefix);
    }
    unsigned char first = *path;
    if (first != '\\' && first != '/' && first != '~') {
        libc__strcat(out, currentdirectory);
    }
    libc__strcat(out, path);
    for (unsigned char* text = reinterpret_cast<unsigned char*>(out); *text != 0; text++) {
        if (*text == '\\') {
            *text = '/';
        }
    }
    if (kind != 0) {
        *kind = device;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init);
#ifdef SKIP_ASM
// 52.3%: checked against the assembly; the same logic
// Tried or-ing 3 or 2 inside each arm: worse.
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
extern "C" void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add(FILEDEV_readexec, 0, 0);
    int devices = availablefilesystems;
    int device;
    devices |= 2;
    if (names != 0) {
        devices |= 1;
        device = 1;
    } else {
        device = 2;
    }
    currentfilesystem = device;
    availablefilesystems = devices;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_open);
#ifdef SKIP_ASM
// 80.8%: checked against the assembly; the same logic. Retail shares the store of the handle
// Opens a file on the disc or the host; the handle's top byte is the device.
extern "C" int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x40];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == 1) {
        if (findDiscFileIndex__FPCciPi(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= 0x1000000;
        return 1;
    }
    if (device != 2) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = 1;
        break;
    case 0:
        flags = 0x103;
        break;
    case 6:
        flags = 0x603;
        break;
    default:
        *handle = -1;
        return 0;
    }
    *handle = func_00267A70(name, flags);
    if (*handle < 0) {
        *handle = 0;
        return 0;
    }
    *handle |= device << 24;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_close);
#ifdef SKIP_ASM
extern "C" int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == 2) {
        func_00267BC8(fd);
        if (hostreadfd == fd) {
            hostreadfd = -1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readreq);
#ifdef SKIP_ASM
// Starts a read: at once on the disc, else queued for the sync task. 0 when a host read is already pending.
extern "C" int FILEDEV_readreq(int fd, void* data, int offset, int size)
{
    int device = fd >> 24;
    int handle = fd & 0xFFFFFF;

    if (device == 1) {
        return startDiscFileRead__FiPcii(handle, static_cast<char*>(data), offset, size);
    }
    if (device == 2 && gReadRequest.pending == 0) {
        gReadRequest.pending = 1;
        gReadRequest.fd = handle;
        gReadRequest.data = data;
        gReadRequest.offset = offset;
        gReadRequest.size = size;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_write);
#ifdef SKIP_ASM
extern "C" int FILEDEV_write(int fd, void* data, int offset, int size)
{
    fd &= 0xFFFFFF;
    func_00267C80(fd, offset, 0);
    func_00267F20(fd, data, size);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getsize);
#ifdef SKIP_ASM
// 94.4%: checked against the assembly; the same logic. Registers differ
extern "C" int FILEDEV_getsize(int handle)
{
    int device = handle >> 24;
    int size = 0;

    handle &= 0xFFFFFF;
    if (device == 1) {
        size = getDiscFileInfo__FiPcPi(handle, 0, 0);
    } else if (device == 2) {
        size = func_00267C80(handle, 0, 2);
    }
    return size;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* kCdPrefix = "cd:";
const char* kHostPrefix = "host0:";
#endif
