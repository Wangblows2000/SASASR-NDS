/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c9f90();
s32 func_020ca55c();
s32 func_020ca028();
extern u8 data_02128940[];
s32 func_020c9880();

void func_020ca234(void) {
    func_020c9f90();
    func_020ca55c();
    func_020ca028(8);
    s32 t0 = *(u32 *)data_02128940;
    *(u32 *)t0 = 0;
    func_020c9880(data_02128940, t0, 0);
}

#pragma thumb reset
