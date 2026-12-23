/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 is_init_fs_api[];
s32 FSi_InitRom();
s32 FSi_InitOverlay();

void FS_Init(s32 p0) {
    if (*(u32 *)is_init_fs_api == 0) {
        *(u32 *)is_init_fs_api = 1;
        FSi_InitRom(p0, is_init_fs_api, 1);
        FSi_InitOverlay();
    }
}

#pragma thumb reset
