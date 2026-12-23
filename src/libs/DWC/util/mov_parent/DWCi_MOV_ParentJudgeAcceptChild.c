/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_MBP_GetPlayerNo();
s32 DWCi_MOV_MBP_GetChildInfo();
extern u8 sWork_mov_parent[];

s32 DWCi_MOV_ParentJudgeAcceptChild(s32 p0) {
    s32 t0 = DWCi_MOV_MBP_GetPlayerNo(((u8 *)p0 + 0xa));
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DWCi_MOV_MBP_GetChildInfo(t0);
    *(u32 *)((u8 *)(*(u32 *)sWork_mov_parent + ((t0 - 0x1) << 2)) + 0xaa0) = t1;
    return 1;
}

#pragma thumb reset
