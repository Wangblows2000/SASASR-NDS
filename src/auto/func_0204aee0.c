/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203b08c();
extern u8 data_021083ec[];

s32 func_0204aee0(u8 *p0) {
    func_0203b08c();
    *(u32 *)p0 = (u32)data_021083ec;
    return (s32)p0;
}

#pragma thumb reset
