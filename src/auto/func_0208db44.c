/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203a8[];

s32 func_0208db44(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)data_021203a8 + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)data_021203a8 + 0x4) + 0x38) << 0x1f) >> 0x1f) == 0) {
        *(u16 *)p0 = *(u16 *)((u8 *)t0 + 0x2c);
        *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)t0 + 0x2e);
        return 0;
    }
    *(u16 *)p0 = *(u16 *)((u8 *)t0 + 0x28);
    *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)t0 + 0x2a);
    return 1;
}

#pragma thumb reset
