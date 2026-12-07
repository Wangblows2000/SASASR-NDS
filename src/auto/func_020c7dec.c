/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7d98();
s32 func_020d9200();
s32 func_020d9960();

void func_020c7dec(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    func_020d9200(p0, ((s32)p0 + (s32)p1));
    func_020d9960(p0);
}

#pragma thumb reset
