/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02063248();
extern u8 data_0210aa24[];
s32 func_02063254();
s32 func_0206325c();
s32 func_020632c8();

s32 func_02063218(u8 *p0) {
    func_02063248(((u8 *)p0 + 0x4));
    *(u32 *)p0 = (u32)data_0210aa24;
    func_02063254(((u8 *)p0 + 0x18));
    func_0206325c(((u8 *)p0 + 0x24));
    func_020632c8(p0, 0);
    return (s32)p0;
}

#pragma thumb reset
