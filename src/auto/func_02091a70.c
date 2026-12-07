/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212047c[];
s32 func_020d5074();
extern u8 data_021204fc[];

void func_02091a70(void) {
    func_020d5074(0, data_0212047c, 0x80);
    func_020d5074(0, data_021204fc, 0x100);
}

#pragma thumb reset
