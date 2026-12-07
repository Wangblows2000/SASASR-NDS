#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 pad14[0x10];
    u8 f24;
    u8 f25;
    u8 pad26[2];
    s32 f28;
    s32 f2c;
    s32 f30;
} UnkStruct_0203d4f0;

UnkStruct_0203d4f0 *func_0203d4f0(UnkStruct_0203d4f0 *p, s32 a, s32 b, s32 c, s32 d) {
    p->f0 = a;
    p->f4 = b;
    p->fc = d;
    p->f24 = 0;
    p->f25 = 0;
    p->f8 = c;
    p->f10 = 0;
    p->f28 = -1;
    p->f2c = -1;
    p->f30 = -1;
    return p;
}

#pragma thumb reset
