#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

BOOL func_020cb4d4(W45File *f, const char *path, u32 mode) {
    char buf[0x118];
    W45PathArg arg;
    u32 id;
    BOOL ret = FALSE;
    void *arc;
    id = 0;
    arc = func_020cacc4(path, &id, buf);
    if (arc != NULL) {
        func_020cb280(f);
        f->arc = arc;
        f->arg = &arg;
        arg.mode = mode;
        arg.id = id;
        arg.path = buf;
        if (func_020caae4(f, 0x20, TRUE)) {
            ret = TRUE;
        } else {
            f->arc = NULL;
        }
    }
    return ret;
}

#pragma thumb reset
