#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 func_020cb48c(W45File *f, void *buf, s32 len) {
    u32 end;
    u32 pos;
    if (func_020cc30c(f, &pos) && func_020cc2e4(f, &end)) {
        if (pos + len > end) {
            len = end - pos;
        }
    }
    {
        u32 *a = f->prop;
        f->arg = a;
        a[1] = len;
        f->prop[0] = (u32)buf;
    }
    func_020caae4(f, 0, FALSE);
    return len;
}

#pragma thumb reset
