#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#include "string.h"

// Streams that play a graph of pieces of one file: each node lists the nodes that can follow it, by a key, and a
// table gives the node to jump to for a key. The library's names for these are not known.

struct SNDGRAPHNODE {
    /* 0x00 */ unsigned char row;            // its row in the jump table
    /* 0x01 */ unsigned char numtransitions;
    /* 0x02 */ unsigned char repeats;
    /* 0x03 */ char Unknown03;
    struct {
        signed char keymin;
        signed char keymax;
        unsigned char node;
    } /* 0x04 */ transition[8];
};

struct SNDGRAPHHEADER {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned char repeats;  // whether the nodes' repeat counts are used
    /* 0x05 */ unsigned char start;
    /* 0x06 */ unsigned char numnodes;
    /* 0x07 */ unsigned char numkeys;
    /* 0x08 */ char Unknown08[3];
    /* 0x0B */ unsigned char numrows;
    /* 0x0C */ SNDGRAPHNODE node[1]; // then the jump table and the file offset of each node
};

struct SNDGRAPHJUMP {
    short node; // -1 for none
    short mode; // 1: at once
};

struct SNDGRAPHREQUEST {
    int node;
    int request;
};

struct SNDGRAPH {
    /* 0x00 */ unsigned short leadtime; // the next piece is queued below this many buffered milliseconds
    /* 0x02 */ short current;
    /* 0x04 */ unsigned char repeats;
    /* 0x05 */ unsigned char left; // plays left of the current node
    /* 0x06 */ signed char key;
    /* 0x07 */ signed char ended;
    /* 0x08 */ unsigned char numrequests;
    /* 0x09 */ unsigned char nextrequest;
    /* 0x0C */ int request;
    /* 0x10 */ unsigned char* jumptable;
    /* 0x14 */ int* offsets;
    /* 0x18 */ char name[0x80];
    /* 0x98 */ SNDGRAPHJUMP jump;
    /* 0x9C */ SNDGRAPHJUMP nextjump;
    /* 0xA0 */ SNDGRAPHHEADER* header;
    /* 0xA4 */ SNDGRAPHNODE* nodes;
    /* 0xA8 */ int stream;
    /* 0xAC */ SNDGRAPHREQUEST* requests;
};

extern SNDGRAPH* gSndGraphs[8];
extern "C" {
char* libc__strcpy_newlib_(char* to, const char* from);
int SNDI_getb(const void* src, int size); // reads size bytes, the low one first
int SNDSTRM_replacefile(int stream, int holdtime, const char* name, int offset);
void SNDGRAPH_queuenext(int index);
void SNDGRAPH_server(void);
int SNDGRAPH_destroyall(void);
int SNDSTRM_overhead(int requests, int packets);
int SNDGRAPH_destroy(int index);
}

static inline SNDGRAPH* getgraph(int index)
{
    if (static_cast<unsigned int>(index) >= 8) {
        return 0;
    }
    return gSndGraphs[index];
}

static inline int numgraphs(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (gSndGraphs[i] != 0) {
            count++;
        }
    }
    return count;
}

// Whether the piece queued last is playing out, so the next one is due.
static inline int ispieceover(SNDGRAPH* graph)
{
    SNDREQUESTSTATUS status;

    SNDSTRM_requeststatus(graph->request, &status);
    if (status.state == 3) {
        return 1;
    }
    if (status.state == 2) {
        return status.timebuffered >= status.timetoend;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_queuenext);
#ifdef SKIP_ASM
// Picks the next node (the jump asked for, else a transition for the key once the repeats are done) and queues it.
extern "C" void SNDGRAPH_queuenext(int index)
{
    SNDGRAPH* graph = gSndGraphs[index];
    int request;
    int i;

    if (graph->jump.node >= 0) {
        graph->current =
            graph->jumptable[graph->nodes[graph->current].row * graph->header->numkeys + graph->jump.node];
        if (graph->repeats == 0) {
            graph->left = 1;
        } else {
            graph->left = graph->nodes[graph->current].repeats;
        }
        graph->jump = graph->nextjump;
        graph->nextjump.mode = 0;
        graph->nextjump.node = -1;
    } else if (--graph->left == 0) {
        for (i = 0; i < graph->nodes[graph->current].numtransitions; i++) {
            SNDGRAPHNODE* node = &graph->nodes[graph->current];

            if (graph->key >= node->transition[i].keymin && graph->key <= node->transition[i].keymax) {
                graph->current = node->transition[i].node;
                if (graph->repeats == 0) {
                    graph->left = 1;
                } else {
                    graph->left = graph->nodes[graph->current].repeats;
                }
                break;
            }
        }
    }
    request = SNDSTRM_queuefile(graph->stream, 100, graph->name, SNDI_getb(&graph->offsets[graph->current], 4));
    graph->request = request;
    if (request >= 0) {
        graph->requests[graph->nextrequest].request = request;
        graph->requests[graph->nextrequest].node = graph->current;
        if (++graph->nextrequest >= graph->numrequests) {
            graph->nextrequest = 0;
        }
        if (graph->nodes[graph->current].numtransitions == 0 && graph->jump.node < 0) {
            graph->ended = 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_play);
#ifdef SKIP_ASM
// 72.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Creates a graph player in a buffer, which also holds its stream, and queues the start node.
extern "C" int SNDGRAPH_play(SNDGRAPHHEADER* header, const char* name, int leadtime, SNDPLAYOPTS* opts, int requests,
                             int packets, void* buffer, int size)
{
    SNDGRAPH* graph;
    char* streammem;
    int index;
    int i;

    if (!sndgs.installed) {
        return -10;
    }
    for (index = 0; index < 8; index++) {
        if (gSndGraphs[index] == 0) {
            break;
        }
    }
    if (index >= 8) {
        return -13;
    }
    graph = static_cast<SNDGRAPH*>(buffer);
    graph->header = header;
    graph->requests = reinterpret_cast<SNDGRAPHREQUEST*>(static_cast<char*>(buffer) + 0xB0);
    streammem = reinterpret_cast<char*>(graph->requests) + requests * sizeof(SNDGRAPHREQUEST);
    size -= 0xB0;
    size -= requests * sizeof(SNDGRAPHREQUEST);
    graph->nodes = header->node;
    graph->repeats = header->repeats;
    graph->jumptable = reinterpret_cast<unsigned char*>(&header->node[header->numnodes]);
    graph->leadtime = leadtime;
    graph->nextjump.node = -1;
    graph->jump.node = -1;
    graph->jump.mode = 0;
    graph->nextjump.mode = 0;
    graph->offsets = reinterpret_cast<int*>(graph->jumptable + header->numrows * header->numkeys);
    graph->ended = 0;
    graph->key = 0;
    graph->current = header->start;
    graph->numrequests = requests;
    for (i = 0; i < graph->numrequests; i++) {
        graph->requests[i].request = -1;
        graph->requests[i].node = 0;
    }
    libc__strcpy_newlib_(graph->name, name);
    graph->stream = SNDSTRM_create(opts, requests, packets, streammem, size);
    if (graph->stream < 0) {
        return graph->stream;
    }
    graph->request =
        SNDSTRM_queuefile(graph->stream, 100, name, SNDI_getb(&graph->offsets[graph->current], 4));
    graph->requests[0].request = graph->request;
    graph->requests[0].node = graph->current;
    graph->nextrequest = 1;
    if (graph->repeats == 0) {
        graph->left = 1;
    } else {
        graph->left = graph->nodes[graph->current].repeats;
    }
    gSndGraphs[index] = graph;
    if (numgraphs() == 1) {
        iSNDserveraddclient(reinterpret_cast<void (*)()>(SNDGRAPH_server));
        sndgs.UnknownE0 = reinterpret_cast<void (*)()>(SNDGRAPH_destroyall);
    }
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_gotokey);
#ifdef SKIP_ASM
// Jumps to the node the table gives for a key, at once.
extern "C" int SNDGRAPH_gotokey(int index, int key)
{
    SNDGRAPH* graph;
    int node;
    int request;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    SNDSYS_entercritical();
    node = graph->jumptable[graph->nodes[graph->current].row * graph->header->numkeys + key];
    request = SNDSTRM_replacefile(graph->stream, 100, graph->name, SNDI_getb(&graph->offsets[node], 4));
    graph->request = request;
    if (request >= 0) {
        graph->current = node;
        if (graph->repeats == 0) {
            graph->left = 1;
        } else {
            graph->left = graph->nodes[node].repeats;
        }
        graph->jump.mode = 0;
        graph->requests[0].request = graph->request;
        graph->nextjump.mode = 0;
        graph->jump.node = -1;
        graph->requests[0].node = graph->current;
        graph->nextrequest = 1;
        graph->nextjump.node = -1;
        SNDSYS_leavecritical();
        return 0;
    }
    SNDSYS_leavecritical();
    return -18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_overhead);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_overhead(int requests, int packets)
{
    int size = SNDSTRM_overhead(requests, packets) + 0xB0;

    return size + requests * sizeof(SNDGRAPHREQUEST);
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_setleadtime);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_setleadtime(int index, int leadtime)
{
    SNDGRAPH* graph;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    graph->leadtime = leadtime;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_getplayingnode);
#ifdef SKIP_ASM
// The node playing and that piece's length in milliseconds.
extern "C" int SNDGRAPH_getplayingnode(int index, int* out)
{
    SNDGRAPH* graph;
    SNDSTREAMSTATUS stream;
    SNDREQUESTSTATUS request;
    int result;
    int i;

    out[0] = -1;
    out[1] = 0;
    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    SNDSYS_entercritical();
    result = SNDSTRM_status(graph->stream, &stream);
    if (result >= 0) {
        result = SNDSTRM_requeststatus(stream.currentrequest, &request);
        if (result >= 0) {
            out[1] = request.currenttime + request.timetoend;
            for (i = 0; i < graph->numrequests; i++) {
                if (graph->requests[i].request == stream.currentrequest) {
                    out[0] = graph->requests[i].node;
                    goto done;
                }
            }
            result = -1;
        }
    }
done:
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_getstream);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_getstream(int index)
{
    SNDGRAPH* graph;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    return graph->stream;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_setkey);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_setkey(int index, int key)
{
    SNDGRAPH* graph;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    graph->key = key;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_jump);
#ifdef SKIP_ASM
// Asks for a jump.
extern "C" int SNDGRAPH_jump(int index, int node, int mode)
{
    SNDGRAPH* graph;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    if (mode == 1) {
        graph->jump.node = node;
        graph->jump.mode = mode;
        graph->nextjump.node = -1;
        graph->nextjump.mode = 0;
    } else if (graph->jump.mode == 1) {
        graph->nextjump.node = node;
        graph->nextjump.mode = mode;
    } else {
        graph->jump.node = node;
        graph->jump.mode = mode;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_destroy);
#ifdef SKIP_ASM
// 95.9%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDGRAPH_destroy(int index)
{
    SNDGRAPH* graph;

    if (!sndgs.installed) {
        return -10;
    }
    graph = getgraph(index);
    if (graph == 0) {
        return -8;
    }
    gSndGraphs[index] = 0;
    SNDSTRM_destroy(graph->stream);
    if (numgraphs() == 0) {
        iSNDserverremoveclient(reinterpret_cast<void (*)()>(SNDGRAPH_server));
        sndgs.UnknownE0 = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_destroyall);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_destroyall(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        SNDGRAPH_destroy(i);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_getgraph);
#ifdef SKIP_ASM
extern "C" SNDGRAPH* SNDGRAPH_getgraph(int index)
{
    return getgraph(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_ispieceover);
#ifdef SKIP_ASM
// 96.2%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDGRAPH_ispieceover(SNDGRAPH* graph)
{
    return ispieceover(graph);
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_numgraphs);
#ifdef SKIP_ASM
extern "C" int SNDGRAPH_numgraphs(void)
{
    return numgraphs();
}
#endif

INCLUDE_ASM("_Unknown/tu_00227878", SNDGRAPH_server);
#ifdef SKIP_ASM
// 53.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The graphs' server: queues the next piece of each that is running low.
extern "C" void SNDGRAPH_server(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        SNDGRAPH* graph = gSndGraphs[i];
        SNDSTREAMSTATUS status;

        if (graph != 0 && !graph->ended && ispieceover(graph)) {
            SNDSTRM_status(graph->stream, &status);
            if (status.timebuffered < graph->leadtime) {
                SNDGRAPH_queuenext(i);
            }
        }
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
SNDGRAPH* gSndGraphs[8] = { 0 };

SNDGLOBALSTATE sndgs = { 0 };
#endif
