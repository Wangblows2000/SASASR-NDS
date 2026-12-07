/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115494[];
s32 func_020c1a00();
extern u8 data_02115478[];
extern u8 data_02115540[];
s32 func_020c27d0();

void func_0203eb7c(void) {
    func_020c1a00(data_02115494);
    func_020c1a00(data_02115478);
    func_020c27d0(data_02115540);
}

#pragma thumb reset
