/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bd4[];
s32 func_02061328();

void func_02065370(void) {
    func_02061328(data_02118bd4);
}

#pragma thumb reset
