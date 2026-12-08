#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

BOOL func_020cb520(W45File *f, u8 *entry);
void func_020cb5b4(void *o, void *arc, u8 *e);

BOOL func_020cb63c(W45File *f, void *o) {
    u8 entry[0x170];
    BOOL ret = FALSE;
    if (func_020cb520(f, entry)) {
        func_020cb5b4(o, f->arc, entry);
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
