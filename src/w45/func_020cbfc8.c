#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cbd1c(W45File *f, u32 cmd, BOOL block);

s32 func_020cbfc8(void *arc, W45File *f, u32 top, u32 bottom, u32 *id) {
    u32 *a = f->prop;
    s32 r;
    f->prop[0] = top;
    a[1] = bottom;
    a[2] = *id;
    r = func_020cbd1c(f, 7, TRUE);
    if (r == 0) {
        f->stat = (f->stat | 0x10) & ~0x20;
        f->arc = arc;
        f->unk04 = &f->dir;
    }
    return r;
}

#pragma thumb reset
