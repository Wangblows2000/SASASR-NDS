/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void CameraManager_GetEye(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)((u8 *)p1 + 0x28);
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x30);
}

#pragma thumb reset
