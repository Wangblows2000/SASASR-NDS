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

extern u8 data_021263b0[];
extern u8 data_021263bc[];
extern UnkPlayer_020c6808 data_021263c8[];
extern UnkHeapList_020c6808 data_02126808[];

void func_020c01fc(void *list, u32 ofs);
void func_020c0224(void *list, void *obj);

void func_020c6808(void) {
    int i;
    func_020c01fc(data_021263bc, 0x14);
    func_020c01fc(data_021263b0, 0x14);
    for (i = 0; i < 16; i++) {
        data_021263c8[i].active = 0;
        data_021263c8[i].id = i;
        func_020c0224(data_021263b0, &data_021263c8[i]);
    }
    for (i = 0; i < 32; i++) {
        UnkHeapList_020c6808 *h = &data_02126808[i];
        func_020c01fc(h->list0, 0xc);
        func_020c01fc(h->list1, 0);
        h->prio = 0x7f;
        h->max = 1;
        h->f1c = 0;
    }
}

#pragma thumb reset
