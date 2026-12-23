#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef struct {
    u32 unk0;
    s32 top;
    s32 bottom;
    s32 pos;
} UnkStruct_020cc0c8;

s32 FSi_RomFatSeekFile(void *arc, W45File *f, s32 *pos, u32 mode) {
    UnkStruct_020cc0c8 *p = (UnkStruct_020cc0c8 *)f->unk04;
    s32 v = *pos;
    switch (mode) {
    case 0:
        v += p->top;
        break;
    case 1:
    default:
        v += p->pos;
        break;
    case 2:
        v += p->bottom;
        break;
    }
    if (v < p->top || v > p->bottom) {
        return 6;
    }
    p->pos = v;
    *pos = v;
    return 0;
}

#pragma thumb reset
