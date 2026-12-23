/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetManager_GetLinkLevel(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    return t1;
}

#pragma thumb reset
