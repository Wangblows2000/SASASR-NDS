#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cbf1c(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir);
s32 func_020cbf94(void *arc, W45File *f, u32 id, u32 x);

s32 func_020cc09c(void *arc, W45File *f, u16 dir_id, const char *path, u32 x) {
    u32 id;
    s32 r = func_020cbf1c(arc, dir_id, path, &id, FALSE);
    if (r == 0) {
        r = func_020cbf94(arc, f, id, x);
    }
    return r;
}

#pragma thumb reset
