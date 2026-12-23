#include <nitro/types.h>

#pragma thumb on

typedef union {
    s32 i;
    u8 b;
    struct {
        s32 v;
        u8 x;
        u8 y;
    } r;
    struct {
        s32 a;
        s32 b;
    } pr;
} UnkUnion_0205c5c0;

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0xbc - 0x80];
    s32 fbc;
    UnkUnion_0205c5c0 fc0;
    s32 fc8;
} UnkStruct_0205c5c0;

BOOL iSAL2_SounderGroup_SetPerfType(UnkStruct_0205c5c0 *p, s32 v) {
    switch (p->f7c) {
    case 0:
        break;
    case 1:
    case 2:
        return TRUE;
    }
    if (v == p->fc8) {
        return FALSE;
    }
    p->fc8 = v;
    switch (v) {
    case 4:
        p->fbc = 0;
        p->fc0.i = 0;
        break;
    case 3:
        p->fbc = 0;
        p->fc0.b = 0;
        break;
    case 1:
        p->fbc = 1;
        p->fc0.r.x = 1;
        p->fc0.r.v = -1;
        p->fc0.r.y = 100;
        break;
    case 2:
        p->fbc = 0;
        p->fc0.b = 1;
        break;
    case 0:
        p->fbc = 0;
        p->fc0.pr.a = 0x0ffff000;
        p->fc0.pr.b = 0;
        break;
    case 5:
        p->fc0.i = 0;
        p->fbc = 0;
        break;
    }
    return FALSE;
}

#pragma thumb reset
