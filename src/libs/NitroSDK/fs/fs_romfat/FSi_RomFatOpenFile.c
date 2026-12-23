#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FSi_RomFatFindPath(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir);
s32 FSi_RomFatOpenFileFast(void *arc, W45File *f, u32 id, u32 x);

s32 FSi_RomFatOpenFile(void *arc, W45File *f, u16 dir_id, const char *path, u32 x) {
    u32 id;
    s32 r = FSi_RomFatFindPath(arc, dir_id, path, &id, FALSE);
    if (r == 0) {
        r = FSi_RomFatOpenFileFast(arc, f, id, x);
    }
    return r;
}

#pragma thumb reset
