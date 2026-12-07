/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211372c[];
extern u8 data_02122210[];
s32 func_020d6e5c();
extern u8 data_02122150[];

void func_020b9268(s32 p0) {
    *(u32 *)data_0211372c = p0;
    func_020d6e5c(data_02122210, p0);
    func_020d6e5c(data_02122150, p0);
}

#pragma thumb reset
