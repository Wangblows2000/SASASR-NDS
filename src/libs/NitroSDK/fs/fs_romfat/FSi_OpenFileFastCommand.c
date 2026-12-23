#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FSi_TranslateCommand(W45File *f, u32 cmd, BOOL block);

s32 FSi_OpenFileFastCommand(W45File *f) {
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
    r = FSi_ReadTable(&rd, e, 8);
    if (r == 0) {
        f->prop[0] = e[0];
        f->prop[1] = e[1];
        f->prop[2] = id;
        r = FSi_TranslateCommand(f, 7, TRUE);
    }
    return r;
}

#pragma thumb reset
