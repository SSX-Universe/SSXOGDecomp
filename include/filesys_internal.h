// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef FILESYS_INTERNAL_H
#define FILESYS_INTERNAL_H

#include "asyncfile.h"
#include "synctask.h"

// The file library's own view of its calls (plain C). filesys.h has the few the game uses. Names from SSX 3; the
// functions other units already call by address keep their func_ names here.

#include "filesys.h"

// The most that is read with one operation; a longer read is cut up. Descriptive name.
#define FILEBLOCKSIZE 0x8000

// sceOpen's flags and sceLseek's whence.
#define SCE_RDONLY 1
#define SCE_RDWR 3
#define SCE_APPEND 0x100
#define SCE_CREAT 0x200
#define SCE_TRUNC 0x400
#define SCE_SEEK_SET 0

// The file systems: numbers, and bits of availablefilesystems. A device's file handle has the number in its top byte.
// Descriptive names.
#define FILESYSTEM_DISC 1
#define FILESYSTEM_HOST 2

// The parameters of a synchronous load (SSX 3's name). Size 0x10.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;
    /* 0xC */ int abortflag;
};
// FILE_scatterload's parameters (descriptive name). Size 0x14.
struct SCATTERREQUEST {
    /* 0x00 */ int count;
    /* 0x04 */ const char** names;
    /* 0x08 */ void** results;
    /* 0x0C */ int flags;
    /* 0x10 */ int abortflag;
};

extern "C" {
// Queues an open; returns the operation's handle (0 on failure). userdata goes to the operation's callback.
int FILESYS_open(const char* name, int mode, int priority, void* userdata);
// Queue a read or write of size bytes at offset; return the operation's handle.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata);
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_size(int handle, int priority, void* userdata);
int FILESYS_exists(const char* name, int priority, void* userdata);
int FILESYS_null(int handle, int priority, void* userdata);
int FILESYS_addbig(const char* name, int arg1, int arg2, void* userdata);
int FILESYS_delbig(int handle, int priority, void* userdata);
// Waits for an operation to finish.
int FILESYS_waitop(int op);
// Cancels a queued or running operation.
void FILESYS_cancelop(int op);
// Changes the priority of a queued operation.
void FILESYS_priorityop(int op, int priority);
// Sets the function called when an operation finishes: callback(op, result, userdata).
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));

// The waiting forms: FILESYS_opensync, _readsync, _writesync, _closesync, _sizesync, _addbigsync, _delbigsync and
// _existssync in SSX 3.
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);
int FILESYS_writesync(int handle, int offset, void* data, int size, int priority);
int FILESYS_closesync(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle);
int FILESYS_delbigsync(int handle, int priority);
int FILESYS_existssync(const char* name, int priority);

int FILESYS_init(int handles, int names, int ops);
// Finds a file without queueing an operation and stores its size in length. Returns 1 if it was found.
// Sets the priority limit of the operations that may start.
void FILESYS_setminpriority(int priority);
void FILESYS_setcurrentpath(const char* path);
void FILESYS_getcurrentpath(char* dest);
// Finishes the running operation with this success flag and starts the next.
void iFILESYS_CommandCompleteCallback(int success);

// The unpacked size of packed data, from its header.
// Load a whole file into memory from the file library's allocator. The z forms leave the request's abortflag 0.
void* FILE_loadz(const char* name, int memFlags);
// Load a file to address, maxsize bytes at most.
int FILE_loadat(const char* name, void* address, int maxsize);
int FILE_loadatz(const char* name, void* address, int maxsize);
// Load count files, storing their addresses in results.
int FILE_scatterload(int count, const char** names, void** results, int memFlags);
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags);
void* FILE_loadbigheaderz(const char* name, int memFlags);
int loadfileatom(int priority, void* data);
int loadbigheaderatom(int priority, void* data);
int FILE_size(const char* name);
int FILE_sizez(const char* name);
// Write a whole file; return whether it worked.
int FILE_save(const char* path, const void* data, int size);
int FILE_savez(const char* path, const void* data, int size);
// Runs func(priority, data) as one uninterrupted file operation and returns its result.
int FILESYS_atomic(int (*func)(int priority, void* data), int arg1, int priority, void* data);
void* FILE_loadpack(const char* name, int memFlags);
void* FILE_loadpackz(const char* name, int memFlags);
int FILE_unpacksize(const char* name);
int FILE_unpacksizez(const char* name);
int filesizeatom(int priority, void* data);
int scatterloadatom(int priority, void* data);

int BIG_typeofheader(const void* data);
int BIG_sizeofheader(const void* data);
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size);
int BIG_locateoffset(const void* data, const char* name);
void* BIG_pointer(const void* data, int index);
void* BIG_locate(const void* data, const char* name);
void BIG_locatemany(const void* data, char* names, void** addresses);
int BIG_count(const void* data);
char* BIG_name(const void* data, int index, char* buffer);

int sceOpen(const char* name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceClose(int fd);
int sceWrite(int fd, const void* data, int size);
}

// The file device layer (filedev.cpp): the disc and the host.
extern "C" {
void FILEDEV_init(int handles, int names);
void FILEDEV_resolvename(const char* path, char* out, int* kind);
int FILEDEV_open(const char* path, unsigned int mode, int* handle);
int FILEDEV_close(int handle);
int FILEDEV_readreq(int fd, void* data, int offset, int size);
int FILEDEV_write(int fd, void* data, int offset, int size);
int FILEDEV_getsize(int handle);
}

extern "C" void FILE_setcurrentpath(const char* path); // the file system's current path
extern int sync_priority; // the priority the synchronous calls queue their operations with (SSX 3's sync_priority)
extern "C" int loadfileatatom(int priority, void* data);
extern "C" int FILE_unpacksizebytype(const void* source); // the unpacked size, 0 when not packed
extern "C" int FILE_unpack(const void* source, void* dest); // unpacks
extern "C" int FILEDEV_readexec(void);
extern "C" void* FILE_loadbigheader(const char* name, int flags);
extern "C" int FILESYS_opstatus(int op);
extern "C" char* BIG_locateentry(const void* data, const char* name, int index, int* offset, int* size);
extern "C" void* FILESYNC_loadfileadr(const char* path, int flags); // opens a shape file

#endif /* FILESYS_INTERNAL_H */
