#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_0209918c;

u8 *DWCi_GetMatchCnt(void);
UnkEnt_0209918c *DWCi_NodeInfoList_GetByIndex(s32);
UnkEnt_0209918c *DWCi_NodeInfoList_GetByAid(u32);
void DWCi_SetMatchGPStatus(s32);
BOOL DWCi_IsOwnSuspendValid(void);
s32 DWC_GetMyAID(void);
BOOL DWC_GetSuspendMatch(void);
s32 DWCi_NodeInfoList_GetCount(void);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_HandleMatchCommandError(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_UpdateSuspendBitmap(u32 a0, u32 a1, u32 a2) {
    u32 buf[4];
    s32 n = 0;
    UnkEnt_0209918c *self = DWCi_NodeInfoList_GetByIndex(0);
    u32 mask = F32(0x1c);
    UnkEnt_0209918c *e;
    BOOL flag;
    BOOL r;
    s32 i;
    if (a1 != 0) {
        F32(0x1c) |= 1 << a0;
    } else {
        F32(0x1c) &= ~(1 << a0);
    }
    if (mask != F32(0x1c)) {
        DWCi_SetMatchGPStatus(-1);
    }
    mask = F32(0x1c);
    if (!DWCi_IsOwnSuspendValid()) {
        mask &= ~(1 << DWC_GetMyAID());
    }
    r = DWC_GetSuspendMatch();
    flag = TRUE;
    if (!(a1 != 0 && r) && (a1 != 0 || r)) {
        flag = FALSE;
    }
    if (a2 == 1) {
        e = DWCi_NodeInfoList_GetByAid(a0);
        buf[0] = F32(0x678);
        buf[1] = 1;
        n += 2;
        if (flag && F8(0x30) != 0) {
            buf[n++] = a1;
            buf[n++] = mask;
        }
        DWCi_SendMatchCommand(0x82, e->unk0, e->unk4, e->unkC, buf, n);
        if (DWCi_HandleMatchCommandError()) {
            return FALSE;
        }
    }
    if (flag && F8(0x30) != 1) {
        F8(0x30) = 1;
        buf[0] = F32(0x678);
        buf[1] = 1;
        buf[2] = a1;
        buf[3] = mask;
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            UnkEnt_0209918c *e = DWCi_NodeInfoList_GetByIndex(i);
            if (e != self) {
                DWCi_SendMatchCommand(0x82, e->unk0, e->unk4, e->unkC, buf, 4);
                if (DWCi_HandleMatchCommandError()) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
