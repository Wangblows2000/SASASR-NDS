#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u8 active;
    u8 pad2d[0x3c - 0x2d];
    u8 id;
    u8 pad3d[0x44 - 0x3d];
} UnkPlayer_020c6808;

typedef struct {
    u8 list0[0xc];
    u8 list1[0xc];
    u32 max;
    u32 f1c;
    u8 prio;
    u8 pad21[3];
} UnkHeapList_020c6808;

extern u8 sFreeList[];
extern u8 sPrioList[];
extern UnkPlayer_020c6808 sSeqPlayer[];
extern UnkHeapList_020c6808 sPlayer[];

void NNS_FndInitList(void *list, u32 ofs);
void NNS_FndAppendListObject(void *list, void *obj);

void NNSi_SndPlayerInit(void) {
    int i;
    NNS_FndInitList(sPrioList, 0x14);
    NNS_FndInitList(sFreeList, 0x14);
    for (i = 0; i < 16; i++) {
        sSeqPlayer[i].active = 0;
        sSeqPlayer[i].id = i;
        NNS_FndAppendListObject(sFreeList, &sSeqPlayer[i]);
    }
    for (i = 0; i < 32; i++) {
        UnkHeapList_020c6808 *h = &sPlayer[i];
        NNS_FndInitList(h->list0, 0xc);
        NNS_FndInitList(h->list1, 0);
        h->prio = 0x7f;
        h->max = 1;
        h->f1c = 0;
    }
}

#pragma thumb reset
