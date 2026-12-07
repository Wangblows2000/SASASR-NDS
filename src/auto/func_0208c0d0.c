/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208aca8();
s32 func_0208ac84();
extern u8 data_02120388[];

s32 func_0208c0d0(s32 p0) {
    s32 t0 = func_0208aca8(((u8 *)p0 + 0xa));
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_0208ac84(t0);
    *(u32 *)((u8 *)(*(u32 *)data_02120388 + ((t0 - 0x1) << 2)) + 0xaa0) = t1;
    return 1;
}

#pragma thumb reset
