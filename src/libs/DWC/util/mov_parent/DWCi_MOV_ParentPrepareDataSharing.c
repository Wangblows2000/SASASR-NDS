/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_ParentClearBuffers();
void DWCi_MOV_ParentJudgeAcceptChild();
s32 DWCi_MOV_WH_SetJudgeAcceptFunc();
extern u8 sWork_mov_parent[];

void DWCi_MOV_ParentPrepareDataSharing(void) {
    DWCi_MOV_ParentClearBuffers();
    DWCi_MOV_WH_SetJudgeAcceptFunc((u32)DWCi_MOV_ParentJudgeAcceptChild);
    *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90) = 8;
}

#pragma thumb reset
