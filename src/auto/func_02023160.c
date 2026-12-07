/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_02031f28();

void func_02023160(void) {
    func_02031f28(*(u32 *)data_027e006c);
}

#pragma thumb reset
