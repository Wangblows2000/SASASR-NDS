#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

u32 FS_GetFileLength(W45File *f) {
    u32 v = 0;
    u32 tmp;
    if (!FSi_GetRomFatFileLength(f, &v)) {
        f->arg = &tmp;
        tmp = 0;
        if (FSi_SendCommand(f, 0xf, TRUE)) {
            v = tmp;
        }
    }
    return v;
}

#pragma thumb reset
