/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b640[];

void func_020d97cc(s32 p0) {
    if (((u32)(((s32)(s32)p0 >> 8) << 0x18) >> 0x18) == *(u8 *)((u8 *)((s32)data_0212b640 + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)) + 0x8)) {
        s32 t0 = *(u32 *)((s32)data_0212b640 + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc));
        if (t0 != 0) {
            ((s32 (*)())t0)(*(u32 *)((u8 *)((s32)data_0212b640 + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)) + 0x4), t0, ((s32)data_0212b640 + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)), data_0212b640);
        }
    }
}

#pragma thumb reset
