#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x68];
    s32 f68;
    u8 pad6c[4];
    s32 f70;
    u8 pad74[0x88 - 0x74];
    s32 f88;
    u8 pad8c[0x9c - 0x8c];
    s32 f9c;
    s32 fa0;
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
} UnkStruct_020195cc;

void AiController_SetDifficulty(UnkStruct_020195cc *p, s32 lv) {
    if (lv < 0) {
        lv = 0;
    }
    if (lv > 2) {
        lv = 2;
    }
    p->f88 = lv;
    switch (lv) {
    case 0:
        p->f70 = 0xb2;
        p->f68 = 0xf33;
        p->f9c = 5;
        p->fa0 = 0x14;
        p->fa4 = 0x78;
        p->fa8 = 0x14;
        p->fac = 0x28;
        p->fb0 = 0xf0;
        break;
    case 1:
        p->f70 = 0xb3;
        p->f68 = 0x1000;
        p->f9c = 5;
        p->fa0 = 0x14;
        p->fa4 = 0xd2;
        p->fa8 = 0x14;
        p->fac = 0x28;
        p->fb0 = 0x96;
        break;
    case 2:
        p->f70 = 0xb3;
        p->f68 = 0x1000;
        p->f9c = 5;
        p->fa0 = 0x14;
        p->fa4 = 0xf0;
        p->fa8 = 0x14;
        p->fac = 0x28;
        p->fb0 = 0x78;
        break;
    }
}

#pragma thumb reset
