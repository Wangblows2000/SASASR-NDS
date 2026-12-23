#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

void MI_CpuFill8(void *dst, int v, u32 n);

BOOL FS_ReadDirectory(W45File *f, u8 *entry) {
    u8 *arg;
    BOOL ret;
    f->arg = &arg;
    ret = FALSE;
    arg = entry;
    MI_CpuFill8(entry, 0, 4);
    *(s32 *)(entry + 0x16c) = -1;
    if (FSi_SendCommand(f, 3, TRUE)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
