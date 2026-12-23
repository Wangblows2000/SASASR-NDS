/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_SeekFile();
s32 FS_ReadFile();

void ArcStrm_ReadFile(s32 p0, s32 p1, s32 p2, s32 p3) {
    FS_SeekFile(((u8 *)p0 + 0x64), (*(u32 *)((u8 *)p0 + 0xac) + (s32)p3), 0);
    FS_ReadFile(((u8 *)p0 + 0x64), p1, p2);
}

#pragma thumb reset
