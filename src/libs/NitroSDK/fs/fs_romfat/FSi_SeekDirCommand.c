#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef struct {
    u32 start;
    u16 index;
    u16 parent;
} UnkStruct_020cb7c8;

s32 FSi_SeekDirCommand(W45File *f) {
    UnkStruct_020cb7c8 e;
    W45Reader rd;
    void *arc = f->arc;
    u8 *fat = *(u8 **)((u8 *)arc + 0x20);
    W45DirPos *p = (W45DirPos *)f->prop;
    s32 r;
    rd.arc = arc;
    rd.pos = *(u32 *)(fat + 0xc) + p->own_id * 8;
    r = FSi_ReadTable(&rd, &e, 8);
    if (r == 0) {
        f->dir = *p;
        if (p->index == 0 && p->pos == 0) {
            f->dir.index = e.index;
            f->dir.pos = *(u32 *)(fat + 0xc) + e.start;
        }
        f->parent = e.parent & 0xfff;
    }
    return r;
}

#pragma thumb reset
