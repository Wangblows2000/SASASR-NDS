/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a80[];
s32 func_020d4cb8();
extern u8 data_021294e8[];
s32 func_020cf928();

void func_020cf420(void) {
    s32 t0 = *(u32 *)data_02113a80;
    if (t0 != -1) {
        func_020d4cb8(t0, -1);
    }
    func_020cf928(*(u32 *)((u8 *)data_021294e8 + 0x14));
    *(u32 *)((u8 *)data_021294e8 + 0x14) = 0;
    *(u32 *)((u8 *)data_021294e8 + 0x10) = 0;
    *(u32 *)((u8 *)data_021294e8 + 0xc) = 0;
}

#pragma thumb reset
