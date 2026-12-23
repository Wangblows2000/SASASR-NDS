// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "libs/NitroSDK/fs/fs_file.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

s32 ModsFileStream_Read(u8 *p0, s32 p1, s32 p2) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        FS_WaitAsync((FSFile *)*(u32 *)((u8 *)p0 + 0xc));
        FS_SeekFile((FSFile *)*(u32 *)((u8 *)p0 + 0xc), *(u32 *)((u8 *)p0 + 0x8), 0);
        *(u8 *)((u8 *)p0 + 0x10) = 0;
    }
    s32 t0 = FS_ReadFile((FSFile *)*(u32 *)((u8 *)p0 + 0xc), (void *)p1, p2);
    if (t0 == -1) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p2);
    return 1;
}
