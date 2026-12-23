#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x16];
    u8 unk16;
} UnkEnt_02096c3c;

u8 *DWCi_GetMatchCnt(void);
void DWCi_SetMatchStatus(u32);
s32 DWCi_StopMeshMaking(void);
s32 DWCi_NodeInfoList_GetCount(void);
u64 OS_GetTick(void);
void qr2_send_statechanged(u32);
UnkEnt_02096c3c *DWCi_NodeInfoList_GetByIndex(s32);
void DWCi_SendMatchSynPacket(u8, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_StartMatchSync(void) {
    s32 i;
    s32 ret = 0;
    if (F32(0x5a4) != 0 || F32(0x5a8) == 0xf) {
        F8(0x18) = 0;
        F32(0x5dc) = 0;
        DWCi_SetMatchStatus(1);
        DWCi_StopMeshMaking();
        return 0;
    }
    F8(0x18) = 0;
    F32(0x5dc) = 0;
    if (F8(0xd) == 0 && DWCi_NodeInfoList_GetCount() == 1) {
        u64 v = OS_GetTick();
        u8 *p = DWCi_GetMatchCnt();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    qr2_send_statechanged(F32(0x10));
    if (F8(0x14) == 2) {
        F32(0x680) = F32(0x554);
    }
    DWCi_SetMatchStatus(0x13);
    F32(0x650) = 0;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        DWCi_SendMatchSynPacket(DWCi_NodeInfoList_GetByIndex(i)->unk16, 2);
    }
    DWCi_SendMatchSynPacket(F8(0x56a), 2);
    if (F8(0x14) != 2) {
        ret = 1;
    }
    return ret;
}

#pragma thumb reset
