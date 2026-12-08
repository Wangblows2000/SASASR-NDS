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

extern u8 data_021263b0[];
extern u8 data_021263bc[];
extern W44Player data_021263c8[];
extern W44HeapList data_02126808[];

void *func_020c02f0(void *list, void *obj);
void func_020c02b4(void *list, void *obj);
void func_020c0224(void *list, void *obj);
void func_020c027c(void *list, void *next, void *obj);

#ifdef __cplusplus
}
#endif

#endif
