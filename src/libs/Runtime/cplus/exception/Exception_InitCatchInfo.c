/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Exception_InitCatchInfo(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x18) + (s32)p1);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x18) + (s32)p1) = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)p0;
    *(u32 *)((u8 *)t0 + 0x8) = *(u32 *)((u8 *)p0 + 0x8);
    if (*(u8 *)*(u32 *)p0 == 0x2a) {
        *(u32 *)((u8 *)t0 + 0xc) = (t0 + 0x10);
        *(u32 *)((u8 *)t0 + 0x10) = (*(u32 *)*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
        return;
    }
    *(u32 *)((u8 *)t0 + 0xc) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
}

#pragma thumb reset
