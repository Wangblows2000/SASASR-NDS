/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInput_util_input[];

s32 DWCUtilInput_IsTouchReleased(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1c) >> 0x1f) == 0) {
        return 0;
    }
    s32 t1 = *(u16 *)((u8 *)t0 + 0x28);
    if ((u32)*(u16 *)p0 > (u32)t1) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x4) < (u32)t1) {
        return 0;
    }
    s32 t2 = *(u16 *)((u8 *)t0 + 0x2a);
    if ((u32)*(u16 *)((u8 *)p0 + 0x2) > (u32)t2) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x6) >= (u32)t2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
