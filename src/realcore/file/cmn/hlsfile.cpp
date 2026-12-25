#include "common.h"

#ifdef SKIP_ASM
// The parameters of a synchronous load (SSX 3's name). Size 0x10.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;
    /* 0xC */ int abortflag;
};

extern int sync_priority; // the priority the synchronous calls queue their operations with (SSX 3's sync_priority)
extern void* (*gFileLoadFilter)(void* data, const char* name, int flags); // what a loaded file is passed through, if set

extern "C" {
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
void MEM_copy(void* dest, const void* src, int size);
int BIG_typeofheader(const void* data);
int BIG_sizeofheader(const void* data);
int FILESYS_opensync(const char* name, int mode, int priority, int* handle);
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority);
int FILESYS_closesync(int handle, int priority);
int FILESYS_sizesync(int handle, int priority);
int FILESYS_existssync(const char* name, int priority);
int returnZero(const char* name);
int FILESYS_atomic(int (*atom)(int priority, void* data), int a1, int priority, void* data);
int filesizeatom(int priority, void* data);
int loadfileatatom(int priority, void* data);
int scatterloadatom(int priority, void* data);
int loadfileatom(int priority, void* data);
int loadbigheaderatom(int priority, void* data);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadfileatom);
#ifdef SKIP_ASM
// 77.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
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
#endif
