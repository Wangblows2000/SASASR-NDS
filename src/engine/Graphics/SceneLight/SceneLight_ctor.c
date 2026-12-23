/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SceneLight_ctor(u8 *p0) {
    *(u32 *)p0 = -32767;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xc) = 0x7c1f;
    *(u16 *)((u8 *)p0 + 0xe) = 0;
}

#pragma thumb reset
