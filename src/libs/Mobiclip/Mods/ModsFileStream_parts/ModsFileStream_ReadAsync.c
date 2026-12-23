// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "libs/NitroSDK/fs/fs_file.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

s32 ModsFileStream_ReadAsync(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x8) & -0x200);
    s32 t1 = (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0x8) & -0x200));
    s32 t2 = ((s32)p2 + (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0x8) & -0x200)));
    s32 v3 = t2;
    if ((((s32)p2 + (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0x8) & -0x200))) & ((u32)-0x200 >> 0x17)) != 0) {
        v3 = ((v3 & -0x200) + 0x200);
    }
    FS_SeekFile((FSFile *)*(u32 *)((u8 *)p0 + 0xc), t0, 0);
    s32 t4 = FS_ReadFileAsync((FSFile *)*(u32 *)((u8 *)p0 + 0xc), (void *)p1, v3);
    if (t4 == -1) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p2);
    *(u8 *)((u8 *)p0 + 0x10) = 1;
    return t1;
}
