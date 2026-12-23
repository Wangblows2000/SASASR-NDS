/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_parent[];
s32 DWCi_MOV_MBP_StartDownloadAll();

s32 DWCi_MOV_ParentAcceptChild(void) {
    s32 t0 = *(u32 *)sWork_mov_parent;
    if (*(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90) == 5) {
        *(u8 *)((u8 *)t0 + 0xa90) = 6;
        DWCi_MOV_MBP_StartDownloadAll(0xa90, 6, t0);
        return 1;
    }
    return 0;
}

#pragma thumb reset
