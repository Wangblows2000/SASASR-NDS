/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
s32 closesocket();
s32 FreeKeyList();
s32 FreePopularValues();

void SBServerListDisconnect(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 != 0) {
        gsifree(t0);
    }
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x6b4);
    if (t1 != -1) {
        closesocket(t1);
    }
    *(u32 *)((u8 *)p0 + 0x6b4) = -1;
    *(u32 *)p0 = 1;
    FreeKeyList(p0);
    *(u32 *)((u8 *)p0 + 0x484) = -1;
    FreePopularValues(p0);
}

#pragma thumb reset
