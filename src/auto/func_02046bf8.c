/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117844[];
s32 func_020d74f4();
s32 func_02042374();

void func_02046bf8(u8 *p0) {
    s32 t0 = *(u32 *)data_02117844;
    if (*(u16 *)((u8 *)p0 + 0x2) == 0) {
        if (*(u16 *)((u8 *)p0 + 0x4) == 0x15) {
            func_020d74f4(*(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
            func_02042374(*(u32 *)((u8 *)t0 + 0x4), *(u32 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p0 + 0x10));
        }
    }
}

#pragma thumb reset
