#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

BOOL FS_ReadDirectory(W45File *f, u8 *entry);
void FSi_ConvertDirectoryEntry(void *o, void *arc, u8 *e);

BOOL FS_ReadDir(W45File *f, void *o) {
    u8 entry[0x170];
    BOOL ret = FALSE;
    if (FS_ReadDirectory(f, entry)) {
        FSi_ConvertDirectoryEntry(o, f->arc, entry);
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
