#ifndef W44_SNDPLAYER_H
#define W44_SNDPLAYER_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

struct W44Player;

typedef struct W44HeapNode {
    u8 link[8];
    void *data;
    struct W44Player *player;
    u32 idx;
    u8 body[4];
} W44HeapNode;

typedef struct W44Player {
    struct W44Player **handle;
    struct W44HeapList *list;
    W44HeapNode *node;
    u8 padc[0x2c - 0xc];
    u8 active;
    u8 pad2d[0x3c - 0x2d];
    u8 id;
    u8 prio;
    u8 pad3e[0x44 - 0x3e];
} W44Player;

typedef struct W44HeapList {
    u8 list0[8];
    u16 count;
    u16 padA;
    u8 list1[0xc];
    u32 max;
    u32 f1c;
    u8 prio;
    u8 pad21[3];
} W44HeapList;

extern u8 sFreeList[];
extern u8 sPrioList[];
extern W44Player sSeqPlayer[];
extern W44HeapList sPlayer[];

void *NNS_FndGetNextListObject(void *list, void *obj);
void NNS_FndRemoveListObject(void *list, void *obj);
void NNS_FndAppendListObject(void *list, void *obj);
void NNS_FndInsertListObject(void *list, void *next, void *obj);

#ifdef __cplusplus
}
#endif

#endif
