/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115470[];
extern u8 data_02115494[];
s32 func_020c1898();
extern u8 data_02115478[];

void func_0203ebdc(void) {
    if (*(u8 *)data_02115470 != 0) {
        func_020c1898(data_02115494);
        func_020c1898(data_02115478);
        *(u8 *)data_02115470 = 0;
    }
}

#pragma thumb reset
