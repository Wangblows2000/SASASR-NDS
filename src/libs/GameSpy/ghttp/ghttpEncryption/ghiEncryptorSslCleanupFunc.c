/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
extern u8 data_0210f830[];
s32 gsDebugFormat();

s32 ghiEncryptorSslCleanupFunc(s32 p0, u8 *p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)p1;
        if (t0 != 0) {
            gsifree(t0);
            *(u32 *)p1 = 0;
        }
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        *(u32 *)((u8 *)p1 + 0xc) = 0;
    }
    gsDebugFormat(8, 4, 0xf, data_0210f830);
    return 1;
}

#pragma thumb reset
