/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107f50[];
s32 func_0203c948();

void func_0203c938(void) {
    func_0203c948(data_02107f50, 1);
}

#pragma thumb reset
