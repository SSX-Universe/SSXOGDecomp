#ifndef SIFRPC_H
#define SIFRPC_H

extern "C" void sceSifInitRpc(int value);
extern "C" int sceSifLoadModule(const char* path, int length, const char* arguments); // loads a module

#endif /* SIFRPC_H */
