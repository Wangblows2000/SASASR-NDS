#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

W32Peer *DWCi_NodeInfoList_GetByProfileId(u32 id);
s32 DWCi_SendMatchCommand(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
BOOL DWCi_HandleMatchCommandError(void);
u64 OS_GetTick(void);

BOOL DWCi_SendCancelMatchSynCommand(u32 id, s32 type) {
    void *tmp;
    s32 flag;
    W32Peer *p;
    u64 t;
    if (type == 0xd) {
        tmp = DWCi_GetMatchCnt()->unk680;
        flag = 1;
    } else {
        flag = 0;
    }
    p = DWCi_NodeInfoList_GetByProfileId(id);
    if (p == NULL) {
        return FALSE;
    }
    DWCi_SendMatchCommand(type, id, p->unk4, p->unkC, &tmp, flag);
    if (DWCi_HandleMatchCommandError()) {
        return FALSE;
    }
    t = OS_GetTick();
    DWCi_GetMatchCnt()->unk660 = t;
    return TRUE;
}

#pragma thumb reset
