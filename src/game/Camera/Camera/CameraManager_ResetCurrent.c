/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void CameraManager_ResetCurrent(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x8))(*(u32 *)((u8 *)p0 + 0x1c), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x1c) + 0x8));
}

#pragma thumb reset
