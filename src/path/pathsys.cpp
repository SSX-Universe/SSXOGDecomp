#include "common.h"
#include "path/pathsys.h"
#include "realmem.h"
#include "bxassert.h"

// In this game loadPaths reads both kinds of path itself (SSX Tricky has loadTrackPaths and loadAIPaths), the path
// data is read in place (no pathREAD functions) and there is no static initialiser.

extern "C" {
// Loads a file into a new block (SSX Tricky's FILE_loadpack?).
void* FILE_loadpack(const char* name, int memFlags);
}

INCLUDE_ASM("path/pathsys", loadPaths__8cPathSysPCc);
#ifdef SKIP_ASM
// Loads the path file: the two counts, the index of an event path, the indices of the eight start paths, then the
// event paths and the riders' paths.
void cPathSys::loadPaths(const char* fileName)
{
    char* data = static_cast<char*>(FILE_loadpack(fileName, 0));
    Data = data;
    ASSERT(data);
    int value;
    value = *reinterpret_cast<int*>(data);
    data += 4;
    NumTrackPaths = value;
    value = *reinterpret_cast<int*>(data);
    data += 4;
    NumAIPaths = value;
    AIPaths = new ("AIPaths", 0) cAIPath[NumAIPaths];
    TrackPaths = new ("EventPaths", 0) cEventPath[NumTrackPaths];
    value = *reinterpret_cast<int*>(data);
    data += 4;
    ASSERT(value < NumTrackPaths && value >= 0); // in this order, retail reads TrackPaths again
    MainPath = &TrackPaths[value];
    int i;
    for (i = 0; i < 8; i++) {
        value = *reinterpret_cast<int*>(data);
        data += 4;
        ASSERT(value < NumAIPaths);
        StartPaths[i] = &AIPaths[value];
    }
    for (i = 0; i < NumTrackPaths; i++) {
        data += TrackPaths[i].initPath(data);
    }
    for (i = 0; i < NumAIPaths; i++) {
        data += AIPaths[i].initPath(data);
    }
}
#endif

INCLUDE_ASM("path/pathsys", purgePaths__8cPathSys);
#ifdef SKIP_ASM
void cPathSys::purgePaths()
{
    delete[] TrackPaths;
    delete[] AIPaths;
    delete[] Data;
    TrackPaths = 0;
    AIPaths = 0;
    Data = 0;
}
#endif

INCLUDE_ASM("path/pathsys", getMainPath__8cPathSys);
#ifdef SKIP_ASM
cEventPath* cPathSys::getMainPath()
{
    return MainPath;
}
#endif

INCLUDE_ASM("path/pathsys", getStartPath__8cPathSysi);
#ifdef SKIP_ASM
// The path a rider follows from one of the eight places at the start gate.
cAIPath* cPathSys::getStartPath(int index)
{
    ASSERT(index < 8);
    return StartPaths[index];
}
#endif

INCLUDE_ASM("path/pathsys", getNearestAIPaths__8cPathSysRC6t4vectPP7cAIPathi);
#ifdef SKIP_ASM
// The paths nearest to a position, at most maxPaths: first those whose bounds hold it, then the others by their
// distance. Returns how many.
int cPathSys::getNearestAIPaths(const t4vect& position, cAIPath** paths, int maxPaths)
{
    ASSERT(paths);
    if (NumAIPaths < maxPaths) {
        maxPaths = NumAIPaths;
    }
    float distances[200];
    int count = 0;
    int i;
    for (i = 0; i < NumAIPaths; i++) {
        distances[i] = AIPaths[i].getProximity(position);
        if (distances[i] == 0.0f) {
            distances[i] = 1e37f; // taken
            paths[count] = &AIPaths[i];
            count++;
            if (count == maxPaths) {
                break;
            }
        }
    }
    for (; count < maxPaths; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumAIPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1e37f;
        paths[count] = &AIPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", getNearestTrackPaths__8cPathSysRC6t4vectPP10cEventPathi);
#ifdef SKIP_ASM
// As getNearestAIPaths, for the event paths.
int cPathSys::getNearestTrackPaths(const t4vect& position, cEventPath** paths, int maxPaths)
{
    ASSERT(paths);
    if (NumTrackPaths < maxPaths) {
        maxPaths = NumTrackPaths;
    }
    float distances[50];
    int count = 0;
    int i;
    for (i = 0; i < NumTrackPaths; i++) {
        distances[i] = TrackPaths[i].getProximity(position);
        if (distances[i] == 0.0f) {
            distances[i] = 1e37f; // taken
            paths[count] = &TrackPaths[i];
            count++;
            if (count == maxPaths) {
                break;
            }
        }
    }
    for (; count < maxPaths; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumTrackPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1e37f;
        paths[count] = &TrackPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", findTrackPathAt__8cPathSysP6t4vectf);
#ifdef SKIP_ASM
// The first event path that has a point at a distance from the end of the course, with that point; 0 if none has. A
// distance longer than the course is cut to its length.
cEventPath* cPathSys::findTrackPathAt(t4vect* position, float distance)
{
    ASSERT(distance >= 0.0f);
    float left = MainPath->BaseDistanceLeft;
    if (distance > left) {
        distance = left;
    }
    for (int i = 0; i < NumTrackPaths; i++) {
        left = TrackPaths[i].BaseDistanceLeft - distance;
        if (left < 0.0f || TrackPaths[i].getLength() < left) {
            continue;
        }
        *position = TrackPaths[i].getPathPos(left, 0);
        return &TrackPaths[i];
    }
    return 0;
}
#endif

INCLUDE_ASM("path/pathsys", findTrackPathWithEvent__8cPathSysii);
#ifdef SKIP_ASM
// The loop never moves on from the first path: retail tests it NumTrackPaths times.
cEventPath* cPathSys::findTrackPathWithEvent(int type, int arg)
{
    cEventPath* path = TrackPaths;
    for (int i = 0; i < NumTrackPaths; i++) {
        if (path->findEvent(type, arg)) {
            return path;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("path/pathsys", getTrackPathIndex__8cPathSysP10cEventPath);
#ifdef SKIP_ASM
// An event path's index, or -1.
int cPathSys::getTrackPathIndex(cEventPath* path)
{
    for (int i = 0; i < NumTrackPaths; i++) {
        if (path == &TrackPaths[i]) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", getTrackPathIndex__8cPathSysP7cAIPath);
#ifdef SKIP_ASM
// A riders' path's index, or -1.
int cPathSys::getTrackPathIndex(cAIPath* path)
{
    for (int i = 0; i < NumAIPaths; i++) {
        if (path == &AIPaths[i]) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", pathSysFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void pathSysFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
cPathSys gPaths = { 0 };
#endif
