/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120394[];
s32 func_0208c580();

void func_0208ca5c(s32 p0) {
    func_0208c580(*(u32 *)((u8 *)data_02120394 + ((s32)p0 << 2)));
    *(u32 *)((u8 *)data_02120394 + ((s32)p0 << 2)) = 0;
}

#pragma thumb reset
