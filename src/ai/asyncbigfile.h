// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), then corrected against this
// game's bx/asyncbigfile (0x2191A8-0x21A270): the vtables (0x002BDCE8, 0x002BDCA0) have 8 slots here, where
// Tricky's have 16, and the placeholder names carry this game's addresses.
#ifndef AI_ASYNCBIGFILE_H
#define AI_ASYNCBIGFILE_H

// bx/asyncbigfile holds the out-of-line copies of the inline functions below (#pragma implementation there).
#pragma interface

// Loads files in the background and keeps them until they are asked for. Size 0x14, the vtable pointer last.
// (The class names are Tricky's, from its type info.)
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile(); // slot 1
    virtual void open(const char* path, int flags); // slot 2: empty here; cMemoryBigFile loads the archive
    virtual void close(); // slot 3: empty here; cMemoryBigFile frees the archive
    virtual void startPendingLoads(); // slot 4: starts loading the queued requests
    virtual void getArchivePath(char* dest, const char* path); // slot 5: the name a request is kept under
    virtual void releaseFile(int index); // slot 6: gives a request up
    virtual bool isLoaded(int index); // slot 7: whether the request is loaded
    virtual char* getFile(int index, int flags); // slot 8: the request's data, unpacked
    // Tricky has these two in its vtable; they are empty.
    void openAsync(const char* path, int flags);
    void func_00219400(); // nothing calls it
    int getNumPending(); // how many requests are queued or loading
    int requestFile(const char* path, int flags, int callback, int callbackData); // queues a file
    char* takeFile(int index, int flags, const char* name); // the data in a buffer the caller keeps
    // Inline: bx/asyncbigfile has their copies at its end, after cMemoryBigFile's functions.
    void setOneAtATime() { OneAtATime = true; }
    void clearOneAtATime() { OneAtATime = false; }
    int isOneAtATime() { return OneAtATime; }
    void setIsLoading() { IsLoading = 1; }
    void clearIsLoading() { IsLoading = 0; }
    int getIsLoading() { return IsLoading; }
    int isOpen() { return IsOpen; }

    /* 0x00 */ int IsOpen; // whether requests may start loading
    /* 0x04 */ int ArchiveHandle;
    /* 0x08 */ int IsLoading; // a request is loading (only kept when OneAtATime is set)
    /* 0x0C */ bool OneAtATime; // load one request at a time
    // vtable pointer at 0x10
};

// The same over an archive held in memory. Size 0x18.
class cMemoryBigFile : public cAsyncBigFile {
public:
    cMemoryBigFile();
    virtual ~cMemoryBigFile();
    virtual void open(const char* path, int flags);
    virtual void close();
    virtual void startPendingLoads();
    virtual void getArchivePath(char* dest, const char* path);
    virtual void releaseFile(int index);
    virtual bool isLoaded(int index);
    virtual char* getFile(int index, int flags);

    /* 0x14 */ void* Data; // the archive
};

#endif
