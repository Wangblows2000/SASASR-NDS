/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 is_init_fs_api[];

s32 FS_IsAvailable(void) {
    return *(u32 *)is_init_fs_api;
}

#pragma thumb reset
