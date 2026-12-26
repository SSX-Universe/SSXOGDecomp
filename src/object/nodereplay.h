// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef OBJECT_NODEREPLAY_H
#define OBJECT_NODEREPLAY_H

#include "common.h"
#include "bx/bxobjnode.h"

// The replay helpers the controller nodes share (unnamed, defined in replay/replay.cpp). Each takes the frame
// twice. One declaration of each, here: scriptnode.h and railmannode.h both include this header.

// Reads a pointer back from the replay (stored relative to the level's data).
char* readReplayEmitterData(cBxReplayFrame* frame, cBxReplayFrame* frame2);
tInstanceRecord* readReplayInstance(cBxReplayFrame* frame, cBxReplayFrame* frame2);
tInstanceRecord* readReplayInstance(cBxReplayFrame* frame, cBxObjNode* node, cBxReplayFrame* frame2);
char* readReplayNodeData(cBxReplayFrame* frame, cBxReplayFrame* frame2);
// Writes a pointed-to value of a node to the replay.
void writeReplayEmitterData(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
void writeReplayNodeData(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
void writeReplayInstance(cBxReplayFrame* frame, tInstanceRecord* item, cBxReplayFrame* frame2);
void writeReplayInstance(cBxReplayFrame* frame, cBxObjNode* node, tInstanceRecord* item, cBxReplayFrame* frame2);

#endif /* OBJECT_NODEREPLAY_H */
