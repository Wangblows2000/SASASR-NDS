#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107ec4[];

typedef struct {
    void *vt;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u16 f14;
    u8 pad16[6];
    s32 f1c;
    s32 f20;
} UnkStruct_0203c278;

UnkStruct_0203c278 *func_0203c278(UnkStruct_0203c278 *p) {
    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->vt = data_02107ec4;
    p->fe = 0;
    p->ff = 1;
    p->f10 = 0;
    p->f11 = 0;
    p->f13 = 0;
    p->f14 = 0x7c1f;
    p->f1c = 0;
    p->f20 = 0;
    p->f12 = 1;
    return p;
}

#pragma thumb reset
