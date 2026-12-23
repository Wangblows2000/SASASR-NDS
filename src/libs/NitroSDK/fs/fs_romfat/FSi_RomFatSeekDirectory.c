#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FSi_TranslateCommand(W45File *f, u32 cmd, BOOL block);

s32 FSi_RomFatSeekDirectory(void *arc, W45File *f, u32 id, u32 pos) {
    W45DirPos *p = (W45DirPos *)f->prop;
    s32 r;
    p->own_id = id;
    p->index = id >> 16;
    p->pos = pos;
    f->arc = arc;
    p->arc = arc;
    r = FSi_TranslateCommand(f, 2, TRUE);
    if (r == 0) {
        f->stat = (f->stat | 0x20) & ~0x10;
        f->arc = arc;
        f->unk04 = &f->dir;
    }
    return r;
}

#pragma thumb reset
