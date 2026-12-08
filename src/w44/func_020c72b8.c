#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

BOOL func_020c72b8(W44StrmFile *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    if (!func_020cb2cc(&p->fileId, path)) {
        return FALSE;
    }
    func_020cb280(p->file);
    if (!func_020cb33c(p->file, p->fileId)) {
        return FALSE;
    }
    p->opened = 1;
    if (!func_020c7328(p, a, b)) {
        return FALSE;
    }
    data_02126df4 = p;
    return TRUE;
}

#pragma thumb reset
