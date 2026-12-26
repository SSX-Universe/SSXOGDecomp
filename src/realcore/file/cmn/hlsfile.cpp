#include "common.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "string.h"

#ifdef SKIP_ASM
// The parameters of a synchronous load (SSX 3's name). Size 0x10.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;
    /* 0xC */ int abortflag;
};

extern void* (*gFileLoadFilter)(void* data, const char* name, int flags); // what a loaded file is passed through, if set

extern "C" {
int returnZero(const char* name);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom);
#ifdef SKIP_ASM
// Loads a whole file into a new block, then passes it through the load hook.
extern "C" int loadfileatom(int priority, void* data)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(data);
    int handle;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        int pri = priority - 1;
        int size = FILESYS_sizesync(handle, pri);
        void* buffer = REAL__MEM_alloc(req->name, size, req->parm);
        if (buffer != 0) {
            FILESYS_readsync(handle, 0, buffer, size, pri);
            FILESYS_closesync(handle, pri);
            if (gFileLoadFilter != 0) {
                void* result = gFileLoadFilter(buffer, req->name, req->parm);
                if (result == 0) {
                    REAL__MEM_free(buffer);
                }
                buffer = result;
            }
            return reinterpret_cast<int>(buffer);
        }
        FILESYS_closesync(handle, pri);
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadbigheaderatom);
#ifdef SKIP_ASM
// Loads a big file's header into a new block, reading 0xA90 bytes first and the rest when it is larger.
extern "C" int loadbigheaderatom(int priority, void* data)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(data);
    int handle;
    char* header;
    unsigned int size;
    char* full;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        header = static_cast<char*>(REAL__MEM_alloc(req->name, 0xA90, req->parm));
        if (header != 0) {
            FILESYS_readsync(handle, 0, header, 0xA90, priority - 1);
            if (!BIG_typeofheader(header)) {
                REAL__MEM_free(header);
                FILESYS_closesync(handle, priority - 1);
                return 0;
            }
            size = BIG_sizeofheader(header);
            if (size > 0xA90) {
                full = static_cast<char*>(REAL__MEM_alloc(req->name, size, req->parm));
                if (full == 0) {
                    REAL__MEM_free(header);
                    FILESYS_closesync(handle, priority - 1);
                    return 0;
                }
                MEM_copy(full, header, 0xA90);
                REAL__MEM_free(header);
                header = full;
                FILESYS_readsync(handle, 0xA90, header + 0xA90, size - 0xA90, priority - 1);
            }
            FILESYS_closesync(handle, priority - 1);
            return reinterpret_cast<int>(header);
        }
        FILESYS_closesync(handle, priority - 1);
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_exists);
#ifdef SKIP_ASM
extern "C" int FILE_exists(const char* name)
{
    return FILESYS_existssync(name, sync_priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_size);
#ifdef SKIP_ASM
extern "C" int FILE_size(const char* name)
{
    FILEREQUEST req;

    req.name = name;
    req.abortflag = 1;
    return FILESYS_atomic(filesizeatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_sizez);
#ifdef SKIP_ASM
extern "C" int FILE_sizez(const char* name)
{
    FILEREQUEST req;

    req.name = name;
    req.abortflag = 0;
    return FILESYS_atomic(filesizeatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", REAL__loadfileadr_);
#ifdef SKIP_ASM
extern "C" void* REAL__loadfileadr_(const char* name, int flags)
{
    FILEREQUEST req;

    req.name = name;
    req.parm = flags;
    req.abortflag = 1;
    return reinterpret_cast<void*>(FILESYS_atomic(loadfileatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadz);
#ifdef SKIP_ASM
extern "C" void* FILE_loadz(const char* name, int flags)
{
    FILEREQUEST req;

    req.name = name;
    req.parm = flags;
    req.abortflag = 0;
    return reinterpret_cast<void*>(FILESYS_atomic(loadfileatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadat);
#ifdef SKIP_ASM
extern "C" int FILE_loadat(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;

    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 1;
    return FILESYS_atomic(loadfileatatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadatz);
#ifdef SKIP_ASM
extern "C" int FILE_loadatz(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;

    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 0;
    return FILESYS_atomic(loadfileatatom, returnZero(name), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterload);
#ifdef SKIP_ASM
// The request is a list: count, names, results, memory flags, abort flag.
extern "C" int FILE_scatterload(int count, const char** names, void** results, int flags)
{
    struct {
        int count;
        const char** names;
        void** results;
        int flags;
        int abortflag;
    } req;

    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.flags = flags;
    req.abortflag = 1;
    return FILESYS_atomic(scatterloadatom, returnZero(names[0]), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterloadz);
#ifdef SKIP_ASM
extern "C" int FILE_scatterloadz(int count, const char** names, void** results, int flags)
{
    struct {
        int count;
        const char** names;
        void** results;
        int flags;
        int abortflag;
    } req;

    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.flags = flags;
    req.abortflag = 0;
    return FILESYS_atomic(scatterloadatom, returnZero(names[0]), sync_priority, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheader);
#ifdef SKIP_ASM
extern "C" void* FILE_loadbigheader(const char* name, int flags)
{
    FILEREQUEST req;

    req.name = name;
    req.parm = flags;
    req.abortflag = 1;
    return reinterpret_cast<void*>(FILESYS_atomic(loadbigheaderatom, returnZero(name), sync_priority, &req));
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadbigheaderz);
#ifdef SKIP_ASM
extern "C" void* FILE_loadbigheaderz(const char* name, int flags)
{
    FILEREQUEST req;

    req.name = name;
    req.parm = flags;
    req.abortflag = 0;
    return reinterpret_cast<void*>(FILESYS_atomic(loadbigheaderatom, returnZero(name), sync_priority, &req));
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int sync_priority = 100;
void* (*gFileLoadFilter)(void* data, const char* name, int flags) = 0;
// Nothing in the program refers to these.
int D_002C5B10 = 0;
int D_002C5B14 = 0;
#endif
