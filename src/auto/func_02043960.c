/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117838[];
s32 func_02043708();
s32 func_02043438();
s32 func_02038344();

s32 func_02043960(s32 p0) {
    *(u32 *)((u8 *)data_02117838 + 0x4) = 0;
    func_02043708(((u8 *)p0 + 0x3194), 0);
    func_02043438(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
