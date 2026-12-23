/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 s_managerState_[];

void NNS_GfdDumpFrmPlttVramManagerEx(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)s_managerState_ + 0x4);
    u32 t1 = *(u32 *)s_managerState_;
    u32 t2 = *(u32 *)((u8 *)s_managerState_ + 0x8);
    ((s32 (*)())(s32)p0)(t1, t0, (t0 - t1), t2);
}

#pragma thumb reset
