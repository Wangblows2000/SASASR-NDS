/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208f460();
extern u8 data_02120414[];

s32 func_0208f034(void) {
    func_0208f460();
    *(u32 *)data_02120414 = 0;
    return 0;
}

#pragma thumb reset
