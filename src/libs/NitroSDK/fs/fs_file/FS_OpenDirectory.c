#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

BOOL FS_OpenDirectory(W45File *f, const char *path, u32 mode) {
    char buf[0x118];
    W45PathArg arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = FS_NormalizePath(path, &id, buf);
    if (arc != NULL) {
        FS_InitFile(f);
        f->arc = arc;
        f->arg = &arg;
        arg.mode = mode;
        arg.id = id;
        arg.path = buf;
        if (FSi_SendCommand(f, 0x20, TRUE)) {
            ret = TRUE;
        } else {
            f->arc = NULL;
        }
    }
    return ret;
}

#pragma thumb reset
