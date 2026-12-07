/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02111854[];
s32 func_020e1324();

s32 func_020af9cc(s32 p0) {
    s32 t0 = func_020e1324(p0, data_02111854, 6);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
