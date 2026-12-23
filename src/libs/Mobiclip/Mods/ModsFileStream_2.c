#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "libs/NitroSDK/fs/fs_file.h"

void ModsFileStream_WaitAsync(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        FS_WaitAsync((FSFile *)*(u32 *)((u8 *)p0 + 0xc));
    }
    *(u8 *)((u8 *)p0 + 0x10) = 0;
}

void ModsFileStream_Close(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x14))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x14));
}

void ModsFileStream_dtor(void) {
}

