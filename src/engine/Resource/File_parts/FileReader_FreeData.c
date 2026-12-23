#include <nitro/types.h>
#include "engine/Resource/File.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 _ZdaPv();

void FileReader_FreeData(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        _ZdaPv(t0);
    }
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

#pragma thumb reset
