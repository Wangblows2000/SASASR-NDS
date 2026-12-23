#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 w[10];
} UnkEnt_02099bbc;

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsNewNodeInfoValid(void);
void MI_CpuFill8(void *, s32, u32);
void NNCancel(u32);
void DWCi_CancelReservation(u32);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_ClearNewNodeInfo(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_StopMeshMaking(void) {
    if (F32(0x5a4) == 0) {
        return FALSE;
    }
    F32(0x5a4) = 0;
    F32(0x5a8) = F32(0x61c);
    if (DWCi_IsNewNodeInfoValid()) {
        *(UnkEnt_02099bbc *)(DWCi_GetMatchCnt() + 0x5ac) = *(UnkEnt_02099bbc *)(DWCi_GetMatchCnt() + 0x554);
    } else {
        MI_CpuFill8(DWCi_GetMatchCnt() + 0x5ac, 0, 0x28);
    }
    if (F32(0x618) != 0) {
        u8 *p;
        NNCancel(F32(0x618));
        F32(0x618) = 0;
        F8(0x5f8) = 0;
        F32(0x5fc) = 0;
        p = DWCi_GetMatchCnt();
        *(u64 *)(p + 0x600) = 0;
    }
    if (F32(0x61c) == 3 || F32(0x61c) == 5 || F32(0x61c) == 6 || F32(0x61c) == 0xe || F32(0x61c) == 0xf) {
        if (F32(0x67c) != 0) {
            DWCi_CancelReservation(0);
            if (DWCi_HandleMatchCommandError()) {
                DWCi_ClearNewNodeInfo();
                return TRUE;
            }
        }
        F8(0x18) = 0;
        F32(0x5dc) = 0;
    }
    DWCi_ClearNewNodeInfo();
    return TRUE;
}

#pragma thumb reset
