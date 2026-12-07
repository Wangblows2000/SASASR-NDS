/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 data_02118c6c[];
s32 func_020675b8();

s32 func_02067b98(void) {
    s32 t0 = func_020675b8(data_02118c6c);
    return (t0 != 0);
}
