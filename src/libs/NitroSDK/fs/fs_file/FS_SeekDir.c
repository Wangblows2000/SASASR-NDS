#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

typedef struct {
    void *arc;
    u16 own_id;
    u16 index;
    u32 pos;
} UnkStruct_020cb558;

BOOL FS_SeekDir(W45File *f, const UnkStruct_020cb558 *pos) {
    struct { u32 id; u32 pos; } arg;
    BOOL ret;
    arg.id = pos->own_id | (pos->index << 16);
    arg.pos = pos->pos;
    f->arc = pos->arc;
    f->arg = &arg;
    ret = FALSE;
    if (FSi_SendCommand(f, 2, TRUE)) {
        f->stat |= 0x20;
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
