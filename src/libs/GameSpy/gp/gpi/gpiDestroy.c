/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gpiDisconnect();
s32 gpiStatusInfoKeysDestroy();
s32 TableFree();
s32 gsifree();

void gpiDestroy(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    gpiDisconnect(p0, 1);
    gpiStatusInfoKeysDestroy(p0);
    TableFree(*(u32 *)((u8 *)t0 + 0x5c8));
    gsifree(t0);
    *(u32 *)p0 = 0;
}

#pragma thumb reset
