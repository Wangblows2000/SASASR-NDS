#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

void func_020d5174(void *dst, int v, u32 n);

BOOL func_020cb520(W45File *f, u8 *entry) {
    u8 *arg;
    BOOL ret;
    f->arg = &arg;
    ret = FALSE;
    arg = entry;
    func_020d5174(entry, 0, 4);
    *(s32 *)(entry + 0x16c) = -1;
    if (func_020caae4(f, 3, TRUE)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
