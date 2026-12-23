/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 raise();
extern u8 __console_exit[];
s32 exit();

void abort(void) {
    raise(1);
    *(u32 *)((u8 *)__console_exit + 0xc) = 1;
    exit(1);
}

#pragma thumb reset
