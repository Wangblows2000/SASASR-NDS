// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "libs/NitroSDK/fs/fs_file.h"

BOOL ModsFileStream_Seek(ModsFileStream *p, u32 x) {
    if (p->isReading == 1) {
        FS_WaitAsync(p->file);
        p->isReading = 0;
    }
    if (!((BOOL (*)(void *, u32, u32))FS_SeekFile)(p->file, x, 0)) {
        return FALSE;
    }
    p->base.pos = x;
    return TRUE;
}
