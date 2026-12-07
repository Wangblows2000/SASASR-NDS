/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115494[];
s32 func_020c1a00();
s32 func_020c1898();
extern u8 data_02115478[];

void func_0203ebb4(void) {
    func_020c1a00(data_02115494);
    func_020c1898(data_02115494);
    func_020c1a00(data_02115478);
    func_020c1898(data_02115478);
}

#pragma thumb reset
