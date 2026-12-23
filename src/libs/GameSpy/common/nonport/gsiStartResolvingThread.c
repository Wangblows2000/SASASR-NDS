/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210f164[];
s32 gsDebugFormat();
s32 SOC_GetHostByName();
s32 gsimalloc();

s32 gsiStartResolvingThread(s32 p0, u8 *p1) {
    gsDebugFormat(8, 3, 0x10, data_0210f164);
    s32 t0 = SOC_GetHostByName(p0);
    if (t0 == 0) {
        return -1;
    }
    s32 t1 = gsimalloc(8);
    if (t1 == 0) {
        return -1;
    }
    *(u32 *)((u8 *)t1 + 0x4) = *(u32 *)*(u32 *)*(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)p1 = t1;
    return 0;
}

#pragma thumb reset
