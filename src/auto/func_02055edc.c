/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064dbc();
s32 func_0206c650();

void func_02055edc(s32 p0, u8 *p1) {
    s32 t0 = func_02064dbc(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
