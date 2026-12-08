#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

void func_020c7224(W44StrmFile *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f8c = 0;
    if (func_020cb2cc(&p->fileId, path)) {
        func_020cb280(p->file);
        if (!func_020cb33c(p->file, p->fileId)) {
            return;
        }
    } else {
        p->fileId.id = (u32)-1;
        p->fileId.arc = NULL;
        if (!func_020cb36c(p->file, path, 1)) {
            return;
        }
    }
    p->opened = 1;
    if (func_020c7328(p, a, b)) {
        data_02126df4 = p;
    }
}

#pragma thumb reset
