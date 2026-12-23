/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_CloseFile();

s32 AudioFile_Close(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        s32 t1 = FS_CloseFile(t0);
        if (t1 == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            *(u8 *)((u8 *)p0 + 0x10) = 0;
            *(u32 *)((u8 *)p0 + 0x20) = 0;
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
