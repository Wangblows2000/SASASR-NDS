/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212148c[];
void func_020ad700();
s32 func_0209b278();

void func_020ad70c(u8 *p0) {
    if (*(u32 *)data_0212148c != 1) {
        *(u32 *)data_0212148c = 1;
        func_0209b278(*(u32 *)((u8 *)p0 + 0xc), (u32)func_020ad700, 0);
        *(u32 *)data_0212148c = 0;
    }
}

#pragma thumb reset
