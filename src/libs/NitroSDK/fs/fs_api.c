#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_api.h"
#include "libs/NitroSDK/fs/fs_overlay.h"
#include "libs/NitroSDK/fs/fs_rom.h"

#pragma thumb on

void FS_Init(s32 p0) {
    if (*(u32 *)is_init_fs_api == 0) {
        *(u32 *)is_init_fs_api = 1;
        ((s32 (*)())FSi_InitRom)(p0, is_init_fs_api, 1);
        FSi_InitOverlay();
    }
}

s32 FS_IsAvailable(void) {
    return *(u32 *)is_init_fs_api;
}

#pragma thumb reset

