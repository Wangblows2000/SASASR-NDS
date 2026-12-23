#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

s32 FS_ReadFileAsync(W45File *f, void *buf, s32 len) {
    u32 end;
    u32 pos;
    if (FSi_GetRomFatFilePosition(f, &pos) && FSi_GetRomFatFileLength(f, &end)) {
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
    FSi_SendCommand(f, 0, FALSE);
    return len;
}

#pragma thumb reset
