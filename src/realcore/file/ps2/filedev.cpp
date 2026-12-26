#include "common.h"

#ifdef SKIP_ASM
#include "util/discfilesys.h"
#include "filesys_state.h"
#include "filesys_internal.h"
#include "string.h"
#include "synctask.h"

extern "C" {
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
extern "C" void FILE_getcurrentpath(char* dest)
{
    FILESYS_getcurrentpath(dest);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_resolvename);
#ifdef SKIP_ASM
// Turns a file name into a device path ('/' separators) and says which device it is on. A name with a ':' must
// start with the disc or the host prefix (dropped); another prefix is refused if the disc is the default, or unless
// its third character is the ':'.
extern "C" void FILEDEV_resolvename(const char* path, char* out, int* kind)
{
    int device;

    *out = 0;
    device = currentfilesystem;
    if (libc__strchr(path, ':') != 0) {
        if (libc__strncmp(path, kCdPrefix, 3) == 0) {
            device = FILESYSTEM_DISC;
            path += 3;
        } else if (libc__strncmp(path, kHostPrefix, 6) == 0) {
            device = FILESYSTEM_HOST;
            path += 6;
        } else {
            if (currentfilesystem == FILESYSTEM_DISC) {
                return;
            }
            if (reinterpret_cast<const unsigned char*>(path)[2] != ':') {
                return;
            }
        }
    }
    if (device == FILESYSTEM_HOST) {
        libc__strcat(out, kHostPrefix);
    }
    unsigned char first = *path;
    if (first != '\\' && first != '/' && first != '~') {
        libc__strcat(out, currentdirectory);
    }
    libc__strcat(out, path);
    for (; *reinterpret_cast<unsigned char*>(out) != 0; out++) {
        if (*reinterpret_cast<unsigned char*>(out) == '\\') {
            *out = '/';
        }
    }
    if (kind != 0) {
        *kind = device;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init);
#ifdef SKIP_ASM
// Tried or-ing 3 or 2 inside each arm: worse.
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
extern "C" void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add(FILEDEV_readexec, 0, 0);
    int device = availablefilesystems;
    int devices = device | 2;
    if (names != 0) {
        devices = device | 3;
        device = FILESYSTEM_DISC;
    } else {
        device = FILESYSTEM_HOST;
    }
    currentfilesystem = device;
    availablefilesystems = devices;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_open);
#ifdef SKIP_ASM
// Opens a file on the disc or the host; the handle's top byte is the device.
extern "C" int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x40];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == FILESYSTEM_DISC) {
        if (findDiscFileIndex(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= 0x1000000;
        return 1;
    }
    if (device != FILESYSTEM_HOST) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = SCE_RDONLY;
        break;
    case 0:
        flags = SCE_RDWR | SCE_APPEND;
        break;
    case 6:
        flags = SCE_RDWR | SCE_CREAT | SCE_TRUNC;
        break;
    default:
        *handle = -1;
        return 0;
    }
    *handle = sceOpen(name, flags);
    if (*handle >= 0) {
        *handle |= device << 24;
        return 1;
    }
    *handle = 0;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_close);
#ifdef SKIP_ASM
// Closes a device's file; the top byte of the handle is the device. Only a host file has to be closed.
extern "C" int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == FILESYSTEM_HOST) {
        sceClose(fd);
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

    if (device == FILESYSTEM_DISC) {
        return startDiscFileRead(handle, static_cast<char*>(data), offset, size);
    }
    if (device == FILESYSTEM_HOST && gReadRequest.pending == 0) {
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
// Writes to a file on the host (no device is looked at) and finishes the running operation. Returns 0.
extern "C" int FILEDEV_write(int fd, void* data, int offset, int size)
{
    fd &= 0xFFFFFF;
    sceLseek(fd, offset, SCE_SEEK_SET);
    sceWrite(fd, data, size);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getsize);
#ifdef SKIP_ASM
// The size of an open file; the top byte of the handle is the device.
extern "C" int FILEDEV_getsize(int handle)
{
    int size = 0;
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == FILESYSTEM_DISC) {
        size = getDiscFileInfo(fd, 0, 0);
    } else if (device == FILESYSTEM_HOST) {
        size = sceLseek(fd, 0, 2);
    }
    return size;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* kCdPrefix = "cd:";
const char* kHostPrefix = "host0:";
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
volatile FILEDEV_READREQ gReadRequest;
#endif
