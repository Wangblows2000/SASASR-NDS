// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 FS_WaitAsync();
s32 FS_SeekFile();
s32 FS_ReadFile();

s32 ModsFileStream_Read(u8 *p0, s32 p1, s32 p2) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        FS_WaitAsync(*(u32 *)((u8 *)p0 + 0xc));
        FS_SeekFile(*(u32 *)((u8 *)p0 + 0xc), *(u32 *)((u8 *)p0 + 0x8), 0);
        *(u8 *)((u8 *)p0 + 0x10) = 0;
    }
    s32 t0 = FS_ReadFile(*(u32 *)((u8 *)p0 + 0xc), p1, p2);
    if (t0 == -1) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p2);
    return 1;
}
