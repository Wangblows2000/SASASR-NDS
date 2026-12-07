/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212022c[];
s32 func_0208d0dc();

s32 func_0207c790(void) {
    if (*(u8 *)data_0212022c == 0) {
        return 0;
    }
    func_0208d0dc(1);
    *(u8 *)data_0212022c = 0;
    return 1;
}

#pragma thumb reset
