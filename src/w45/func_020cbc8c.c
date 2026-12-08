#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cbd1c(W45File *f, u32 cmd, BOOL block);

s32 func_020cbc8c(W45File *f) {
    u32 e[2];
    W45Reader rd;
    void *arc = f->arc;
    u32 id = f->prop[1];
    u8 *fat = *(u8 **)((u8 *)arc + 0x20);
    s32 r;
    if (id * 8 >= *(u32 *)(fat + 8)) {
        return 0xb;
    }
    rd.arc = arc;
    rd.pos = *(u32 *)(fat + 4) + id * 8;
    r = func_020cb77c(&rd, e, 8);
    if (r == 0) {
        f->prop[0] = e[0];
        f->prop[1] = e[1];
        f->prop[2] = id;
        r = func_020cbd1c(f, 7, TRUE);
    }
    return r;
}

#pragma thumb reset
