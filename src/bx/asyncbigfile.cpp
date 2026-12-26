// Descriptive file name (the real one isn't known; it is the SSX Tricky decomp's name for the same code).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "asyncbigfile.h"
#endif
#include "ai/asyncbigfile.h"
#include "bx/asyncbigfile.h"

// Descriptive names (the Tricky decompilation's): how far a request is.
enum tBigFileStatus {
    kBigFile_Free = 0, // the place in the list isn't used
    kBigFile_Waiting = 1,
    kBigFile_Loading = 2,
    kBigFile_Loaded = 3
};

// A file a cAsyncBigFile was asked for (descriptive name). This game's has no reference count (Tricky's ends with
// one) and there are 50 of them (100 in Tricky). Size 0x58.
struct tBigFileRequest {
    /* 0x00 */ cAsyncBigFile* Owner;
    /* 0x04 */ void (*Callback)(int, void*);
    /* 0x08 */ int CallbackData;
    /* 0x0C */ tBigFileStatus Status;
    /* 0x10 */ int Flags;
    /* 0x14 */ int Size;
    /* 0x18 */ int Handle;
    /* 0x1C */ char* Data;
    /* 0x20 */ char* Buffer; // the unpacked data
    /* 0x24 */ char Path[0x34];
};

extern tBigFileRequest gBigFileRequests[50];

#ifdef SKIP_ASM
#include "bxassert.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "string.h"

void onFileLoaded(int handle);
#endif

INCLUDE_ASM("bx/asyncbigfile", __8cBigFile);
#ifdef SKIP_ASM
cBigFile::cBigFile()
{
    reset();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_8cBigFile);
#ifdef SKIP_ASM
cBigFile::~cBigFile()
{
    close();
    ASSERT(!Mounted);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", reset__8cBigFile);
#ifdef SKIP_ASM
void cBigFile::reset()
{
    Handle = -1;
    MEM_clear(Name, sizeof(Name));
    Mounted = false;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__8cBigFilePCci);
#ifdef SKIP_ASM
// Mounts the archive if it exists. (Tricky's sets the file library's memory flags for the call.)
bool cBigFile::open(const char* path, int flags)
{
    libc__strcpy_newlib_(Name, path);
    Mounted = FILESYS_existssync(Name, 100) != 0;
    if (Mounted) {
        Mounted = FILESYS_addbigsync(Name, flags, 100, &Handle) != 0;
    }
    return Mounted;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__8cBigFile);
#ifdef SKIP_ASM
bool cBigFile::close()
{
    bool closed = false;
    if (Mounted) {
        closed = FILESYS_delbigsync(Handle, 100) != 0;
    }
    reset();
    return closed;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", __13cAsyncBigFile);
#ifdef SKIP_ASM
// This game's has no lock around the request table (Tricky's makes one here).
cAsyncBigFile::cAsyncBigFile() : IsOpen(1), ArchiveHandle(0), OneAtATime(false)
{
    IsLoading = 0;
    OneAtATime = true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_13cAsyncBigFile);
#ifdef SKIP_ASM
cAsyncBigFile::~cAsyncBigFile()
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", clearAsyncBigFileRequests__Fv);
#ifdef SKIP_ASM
void clearAsyncBigFileRequests()
{
    memset(gBigFileRequests, 0, sizeof(gBigFileRequests));
}
#endif

INCLUDE_ASM("bx/asyncbigfile", onArchiveOpened__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void onArchiveOpened(int operation, int status, cAsyncBigFile* file)
{
    // Placed only for the match: retail compares the flag twice where the order of the first stores is decided.
    ASSERT(file->IsOpen != 1);
    ASSERT(file->IsOpen == 1);
    ASSERT(status == 1);
    file->IsOpen = 1;
    file->ArchiveHandle = FILESYS_completeop(operation);
    file->startPendingLoads();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", onArchiveClosed__FiiP13cAsyncBigFile);
#ifdef SKIP_ASM
void onArchiveClosed(int operation, int status, cAsyncBigFile* file)
{
    ASSERT(status == 1);
    file->IsOpen = 0;
    FILESYS_completeop(operation);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__13cAsyncBigFilePCci);
#ifdef SKIP_ASM
void cAsyncBigFile::open(const char* path, int flags)
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", openAsync__13cAsyncBigFilePCci);
#ifdef SKIP_ASM
void cAsyncBigFile::openAsync(const char* path, int flags)
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::close()
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", func_00219400__13cAsyncBigFile);
#ifdef SKIP_ASM
void cAsyncBigFile::func_00219400()
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", onFileLoaded__Fi);
#ifdef SKIP_ASM
// The file library's callback: finishes the request that was loading through handle. (Tricky's takes the table's
// lock here and does the rest in a second function.)
// Retail clears Handle twice too, before and after the other members.
void onFileLoaded(int handle)
{
    for (int i = 0; i < 50; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Loading && gBigFileRequests[i].Handle == handle) {
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Status = kBigFile_Loaded;
            void* data = 0;
            int size = 0;
            int released = ASYNCFILE_release(handle, &data, &size);
            gBigFileRequests[i].Size = size;
            gBigFileRequests[i].Data = static_cast<char*>(data);
            gBigFileRequests[i].Handle = 0;
            ASSERT(data != 0);
            ASSERT(released == 1);
            void (*callback)(int, void*) = gBigFileRequests[i].Callback;
            if (callback) {
                callback(gBigFileRequests[i].CallbackData, data);
            }
            cAsyncBigFile* owner = gBigFileRequests[i].Owner;
            if (owner->OneAtATime) {
                ASSERT(owner != 0);
                owner->IsLoading = 0;
                owner->startPendingLoads();
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startPendingLoads__13cAsyncBigFile);
#ifdef SKIP_ASM
// Starts loading the queued requests of this file: all of them, or one at a time when Unknown0C is set.
void cAsyncBigFile::startPendingLoads()
{
    if (OneAtATime && IsLoading) {
        return;
    }
    if (!IsOpen) {
        return;
    }
    for (int i = 0; i < 50; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Waiting && gBigFileRequests[i].Owner == this) {
            gBigFileRequests[i].Handle = ASYNCFILE_load(gBigFileRequests[i].Path, gBigFileRequests[i].Flags);
            gBigFileRequests[i].Status = kBigFile_Loading;
            ASYNCFILE_setcallback(gBigFileRequests[i].Handle, onFileLoaded);
            if (OneAtATime) {
                IsLoading = 1;
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getArchivePath__13cAsyncBigFilePcPCc);
#ifdef SKIP_ASM
void cAsyncBigFile::getArchivePath(char* dest, const char* path)
{
    if (*path != '|') {
        __builtin_strcpy(dest, "|");
        libc__strcat(dest, path);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getNumPending__13cAsyncBigFile);
#ifdef SKIP_ASM
// How many requests are queued or loading.
int cAsyncBigFile::getNumPending()
{
    int count = 0;
    for (int i = 0; i < 50; i++) {
        if (gBigFileRequests[i].Status != kBigFile_Free && gBigFileRequests[i].Status != kBigFile_Loaded) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", requestFile__13cAsyncBigFilePCciii);
#ifdef SKIP_ASM
// Queues a file, or finds the request already holding it. Returns the request's index.
// 94.8%: checked against the assembly; the behaviour is the same; the copy of the index and the arguments of the
// string copy come one place early among the new request's stores
int cAsyncBigFile::requestFile(const char* path, int flags, int callback, int callbackData)
{
    char name[0x80];
    getArchivePath(name, path);
    for (int i = 0; i < 50; i++) {
        if (gBigFileRequests[i].Status != kBigFile_Free && libc__strcmp(name, gBigFileRequests[i].Path) == 0) {
            return i;
        }
    }
    int index = -1;
    for (int i = 0; i < 50; i++) {
        if (gBigFileRequests[i].Status == kBigFile_Free) {
            index = i;
            gBigFileRequests[i].CallbackData = callbackData;
            gBigFileRequests[i].Callback = reinterpret_cast<void (*)(int, void*)>(callback);
            gBigFileRequests[i].Status = kBigFile_Waiting;
            gBigFileRequests[i].Flags = flags;
            gBigFileRequests[i].Owner = this;
            gBigFileRequests[i].Size = 0;
            gBigFileRequests[i].Handle = 0;
            gBigFileRequests[i].Buffer = 0;
            libc__strcpy_newlib_(gBigFileRequests[i].Path, name);
            break;
        }
    }
    startPendingLoads();
    return index;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", isLoaded__13cAsyncBigFilei);
#ifdef SKIP_ASM
bool cAsyncBigFile::isLoaded(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    return gBigFileRequests[index].Status == kBigFile_Loaded;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFile__13cAsyncBigFileii);
#ifdef SKIP_ASM
// The request's data, unpacked into a new buffer the first time.
char* cAsyncBigFile::getFile(int index, int flags)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    ASSERT(gBigFileRequests[index].Status == kBigFile_Loaded);
    if (!gBigFileRequests[index].Buffer) {
        char* data;
        int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        if (size) {
            data = new ("ABigFileUnpack", flags) char[size];
            REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
        } else {
            size = MEM_size(gBigFileRequests[index].Data);
            data = new ("ABigFileUnpack", flags) char[size];
            MEM_copy(data, gBigFileRequests[index].Data, size);
        }
        REAL__MEM_free(gBigFileRequests[index].Data);
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = data;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", takeFile__13cAsyncBigFileiiPCc);
#ifdef SKIP_ASM
// The same, handing the buffer over to the caller.
char* cAsyncBigFile::takeFile(int index, int flags, const char* name)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    ASSERT(gBigFileRequests[index].Status == kBigFile_Loaded);
    char* data;
    int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
    if (size) {
        data = new (name, flags) char[size];
        REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
    } else {
        size = MEM_size(gBigFileRequests[index].Data);
        data = new (name, flags) char[size];
        MEM_copy(data, gBigFileRequests[index].Data, size);
    }
    REAL__MEM_free(gBigFileRequests[index].Data);
    gBigFileRequests[index].Data = 0;
    gBigFileRequests[index].Buffer = 0;
    return data;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", releaseFile__13cAsyncBigFilei);
#ifdef SKIP_ASM
// Gives a request up: cancels it if it is loading and frees its data.
void cAsyncBigFile::releaseFile(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    if (gBigFileRequests[index].Status == kBigFile_Loading) {
        ASSERT(ASYNCFILE_cancel(gBigFileRequests[index].Handle) == 1);
        ASYNCFILE_release(gBigFileRequests[index].Handle, 0, 0);
    }
    if (gBigFileRequests[index].Data) {
        REAL__MEM_free(gBigFileRequests[index].Data);
    }
    if (gBigFileRequests[index].Buffer) {
        delete[] gBigFileRequests[index].Buffer;
    }
    MEM_fill(&gBigFileRequests[index], 0, sizeof(tBigFileRequest));
    IsLoading = 0;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", __14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::cMemoryBigFile()
{
    Data = 0;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", _$_14cMemoryBigFile);
#ifdef SKIP_ASM
cMemoryBigFile::~cMemoryBigFile()
{
    IsOpen = 0;
    close();
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getArchivePath__14cMemoryBigFilePcPCc);
#ifdef SKIP_ASM
void cMemoryBigFile::getArchivePath(char* dest, const char* path)
{
    if (*path == '|') {
        libc__strcpy_newlib_(dest, path + 1);
    } else {
        libc__strcpy_newlib_(dest, path);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", open__14cMemoryBigFilePCci);
#ifdef SKIP_ASM
// Loads the whole archive into memory.
void cMemoryBigFile::open(const char* path, int flags)
{
    ASSERT(Data == 0);
    Data = REAL__loadfileadr_(path, flags);
}
#endif

INCLUDE_ASM("bx/asyncbigfile", close__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::close()
{
    if (Data) {
        REAL__MEM_free(Data);
        Data = 0;
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", releaseFile__14cMemoryBigFilei);
#ifdef SKIP_ASM
void cMemoryBigFile::releaseFile(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    if (gBigFileRequests[index].Buffer) {
        delete[] gBigFileRequests[index].Buffer;
        gBigFileRequests[index].Buffer = 0;
    }
    MEM_fill(&gBigFileRequests[index], 0, sizeof(tBigFileRequest));
}
#endif

INCLUDE_ASM("bx/asyncbigfile", startPendingLoads__14cMemoryBigFile);
#ifdef SKIP_ASM
void cMemoryBigFile::startPendingLoads()
{
}
#endif

INCLUDE_ASM("bx/asyncbigfile", isLoaded__14cMemoryBigFilei);
#ifdef SKIP_ASM
bool cMemoryBigFile::isLoaded(int index)
{
    return true;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", getFile__14cMemoryBigFileii);
#ifdef SKIP_ASM
// The request's file, found in the archive in memory and unpacked into a new buffer the first time.
char* cMemoryBigFile::getFile(int index, int flags)
{
    ASSERT(static_cast<unsigned int>(index) < 50);
    if (!gBigFileRequests[index].Buffer) {
        gBigFileRequests[index].Data = static_cast<char*>(BIG_locate(Data, gBigFileRequests[index].Path));
        int size = REAL__unpacksize_wrapper_(gBigFileRequests[index].Data);
        char* data = new ("ABigFileUnpack", flags) char[size];
        REAL__unpack_wrapper_(gBigFileRequests[index].Data, data);
        gBigFileRequests[index].Data = 0;
        gBigFileRequests[index].Buffer = data;
    }
    return gBigFileRequests[index].Buffer;
}
#endif

INCLUDE_ASM("bx/asyncbigfile", setOneAtATime__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", clearOneAtATime__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", isOneAtATime__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", setIsLoading__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", clearIsLoading__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", getIsLoading__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", isOpen__13cAsyncBigFile);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "asyncbigfile.h".
#endif

INCLUDE_ASM("bx/asyncbigfile", asyncBigFileFreeBlock__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls this one or the next.
void asyncBigFileFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("bx/asyncbigfile", asyncBigFileFreeArray__FPv);
#ifdef SKIP_ASM
// The same code again.
void asyncBigFileFreeArray(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tBigFileRequest gBigFileRequests[50] = { 0 };
#endif
