#ifndef ASYNCFILE_H
#define ASYNCFILE_H

// Files read in the background: the file library's part that the game calls (realcore/file/cmn/hlafile).

void ASYNCFILE_init(int requests, int memtype);
void ASYNCFILE_restore(void);
int ASYNCFILE_load(const char* name, int memtype); // returns the request's handle
int ASYNCFILE_loadat(const char* name, void* address, int maxsize);
void ASYNCFILE_setcallback(int id, void (*callback)(int id));
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_release(int handle, void** address, int* size);
int ASYNCFILE_cancel(int handle);

#endif
