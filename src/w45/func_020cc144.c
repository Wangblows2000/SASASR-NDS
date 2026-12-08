#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cbf1c(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir);
s32 func_020cbe00(void *arc, W45File *f, u32 id, u32 pos);

s32 func_020cc144(void *arc, W45File *f, u16 dir_id, const char *path) {
    u32 id = 0;
    s32 r = func_020cbf1c(arc, dir_id, path, &id, TRUE);
    if (r == 0) {
        r = func_020cbe00(arc, f, id, 0);
    }
    return r;
}

#pragma thumb reset
