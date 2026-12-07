/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128f80[];
s32 func_020c9f90();
s32 func_020ca55c();
s32 func_020ca028();
extern u8 data_02128940[];

void func_020ca2d8(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)data_02128f80 + 0xc))(0, *(u32 *)((u8 *)p0 + 0x500), *(u32 *)((u8 *)p0 + 0x4fc), *(u32 *)((u8 *)p0 + 0x504));
    func_020c9f90();
    func_020ca55c();
    func_020ca028(8);
    *(u32 *)*(u32 *)data_02128940 = 0;
}

#pragma thumb reset
