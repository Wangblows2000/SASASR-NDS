#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FSi_RomFatFindPath(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir);
s32 FSi_RomFatSeekDirectory(void *arc, W45File *f, u32 id, u32 pos);

s32 FSi_RomFatOpenDirectory(void *arc, W45File *f, u16 dir_id, const char *path) {
    u32 id = 0;
    s32 r = FSi_RomFatFindPath(arc, dir_id, path, &id, TRUE);
    if (r == 0) {
        r = FSi_RomFatSeekDirectory(arc, f, id, 0);
    }
    return r;
}

#pragma thumb reset
