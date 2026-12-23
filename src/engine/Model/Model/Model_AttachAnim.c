/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Model_AttachAnim(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x74) << 2)) + 0x6c) = p1;
    *(u32 *)((u8 *)p0 + 0x74) = (*(u32 *)((u8 *)p0 + 0x74) + 0x1);
}

#pragma thumb reset
