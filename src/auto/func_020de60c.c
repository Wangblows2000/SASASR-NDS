/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b750[];
s32 func_020dabbc();

void func_020de60c(void) {
    func_020dabbc(data_0212b750);
}

#pragma thumb reset
