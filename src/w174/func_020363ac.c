#include <nitro/types.h>

typedef struct { u32 v; } Hash_020363ac;

typedef struct {
    Hash_020363ac h[12];
} Tab_020363ac;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
} UnkStruct_020363ac;

extern Tab_020363ac data_02114ee4;

#pragma thumb on

void func_020363ac(UnkStruct_020363ac *p, Hash_020363ac a, Hash_020363ac b)
{
    if (a.v != data_02114ee4.h[11].v)
        return;
    if (b.v == data_02114ee4.h[10].v) {
        p->f50 = 0;
    } else if (b.v == data_02114ee4.h[9].v) {
        p->f50 = 1;
    } else if (b.v == data_02114ee4.h[8].v) {
        p->f50 = 2;
    } else if (b.v == data_02114ee4.h[7].v) {
        p->f50 = 3;
    } else if (b.v == data_02114ee4.h[4].v) {
        p->f50 = 6;
    } else if (b.v == data_02114ee4.h[6].v) {
        p->f50 = 5;
    } else if (b.v == data_02114ee4.h[5].v) {
        p->f50 = 4;
    } else if (b.v == data_02114ee4.h[3].v) {
        p->f50 = 7;
    } else if (b.v == data_02114ee4.h[2].v) {
        p->f50 = 8;
    } else if (b.v == data_02114ee4.h[1].v) {
        p->f50 = 9;
    } else if (b.v == data_02114ee4.h[0].v) {
        p->f50 = 10;
    }
}

#pragma thumb reset
