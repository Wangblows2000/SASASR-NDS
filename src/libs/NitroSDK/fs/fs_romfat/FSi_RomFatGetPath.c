#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FSi_TranslateCommand(W45File *f, u32 cmd, BOOL block);

typedef struct {
    void *buf;
    u32 len;
    u16 total;
    u16 dir_id;
} UnkStruct_020cbf6c;

s32 FSi_RomFatGetPath(void *arc, W45File *f, u32 unused, void *buf, u32 *len) {
    UnkStruct_020cbf6c *a = (UnkStruct_020cbf6c *)f->prop;
    s32 r;
    f->prop[0] = (u32)buf;
    a->total = 0;
    a->dir_id = 0;
    a->len = *len;
    r = FSi_TranslateCommand(f, 5, TRUE);
    if (r == 0) {
        *len = a->len;
    }
    return r;
}

#pragma thumb reset
