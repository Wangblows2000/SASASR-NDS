#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkEnt_0203d6b8;

typedef struct {
    UnkEnt_0203d6b8 e[16];
    s32 f100;
    s32 f104;
    s32 f108;
} UnkStruct_0203d6b8;

void BgVramHeap_Init(UnkStruct_0203d6b8 *p, s32 a) {
    u32 i;
    p->f104 = a;
    p->f100 = 1;
    p->f108 = 0;
    p->e[0].f4 = a;
    p->e[0].f0 = 0;
    p->e[0].f8 = 0;
    p->e[0].fc = 1;
    for (i = 1; i < 16; i++) {
        p->e[i].f0 = 0;
        p->e[i].f8 = 0;
        p->e[i].f4 = 0;
        p->e[i].fc = 0;
    }
}

#pragma thumb reset
