/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_mbp[];
s32 MB_EndToIdle();

void DWCi_MOV_MBP_CheckAllReboot(void) {
    u32 t0 = *(u32 *)sWork_mov_mbp;
    u16 t1 = *(u16 *)t0;
    if (t1 == 4) {
        u16 t2 = *(u16 *)((u8 *)t0 + 0x2);
        u16 t3 = *(u16 *)((u8 *)t0 + 0xc);
        if (t2 == t3) {
            MB_EndToIdle(t3, t2, t0);
        }
    }
}

#pragma thumb reset
