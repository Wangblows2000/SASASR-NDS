/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120230[];
s32 func_020e3818();
s32 func_0207f178();
extern u8 data_020fd4b0[];

s32 func_0207c7b0(u8 *p0) {
    func_020e3818(data_02120230, p0, 0x3f);
    s32 t0 = *(u8 *)((u8 *)p0 + 0x5);
    if (t0 == 0x78) {
        return (s32)data_02120230;
    }
    s32 t1 = func_0207f178(t0);
    if (*(u8 *)((u8 *)p0 + 0x5) == 0x79) {
        if (t1 != 0) {
            return (s32)data_02120230;
        }
    }
    *(u8 *)((u8 *)data_02120230 + 0x5) = *(u8 *)((u8 *)data_020fd4b0 + t1);
    return (s32)data_02120230;
}

#pragma thumb reset
