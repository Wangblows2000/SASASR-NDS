#include <nitro/types.h>
#include "w45/fs.h"
#pragma thumb on
s32 FS_ReadFile(W45File *f, void *buf, s32 len) {
    struct { void *buf; s32 len; } arg;
    f->arg = &arg;
    arg.buf = buf;
    arg.len = len;
    if (FSi_SendCommand(f, 0, TRUE)) { len = arg.len; } else if (f->error == 6) { len = -1; } else { len = arg.len; } return len;
}
#pragma thumb reset
