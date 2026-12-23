#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsNewNodeInfoValid(void);
void DWCi_ClearNewNodeInfo(void);
void NNCancel(u32);
s32 DWCi_GetHostState(void);
void DWCi_SetMatchStatus(u32);
void DWCi_CloseConnectionByProfileId(u32);
s32 DWCi_NodeInfoList_GetCount(void);
u32 *DWCi_NodeInfoList_GetByIndex(s32);
BOOL DWCi_SendCancelMatchSynCommand(u32, u32);
void DWCi_RestartFromCancel(u32);
s32 DWCi_StopMeshMaking(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_StartHostCancel(u32 a0, u32 a1) {
    s32 i;
    if (DWCi_IsNewNodeInfoValid()) {
        DWCi_ClearNewNodeInfo();
    }
    F8(0x6d8) = 0xff;
    if (F32(0x618) != 0) {
        NNCancel(F32(0x618));
        F32(0x618) = 0;
    }
    F32(0x67c) = 0;
    if (DWCi_GetHostState() == 2) {
        F8(0x18) = 0;
        F32(0x5dc) = 0;
        DWCi_SetMatchStatus(0x11);
        F32(0x654) = 0;
        *(u16 *)(DWCi_GetMatchCnt() + 0x632) = 0;
        DWCi_CloseConnectionByProfileId(a0);
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            if (!DWCi_SendCancelMatchSynCommand(*DWCi_NodeInfoList_GetByIndex(i), 0xd)) {
                return FALSE;
            }
        }
        if (DWCi_NodeInfoList_GetCount() == 1) {
            DWCi_RestartFromCancel(a1);
        }
    } else {
        DWCi_StopMeshMaking();
    }
    return TRUE;
}

#pragma thumb reset
