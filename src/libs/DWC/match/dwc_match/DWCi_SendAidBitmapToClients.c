#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_02099090;

u8 *DWCi_GetMatchCnt(void);
BOOL DWC_IsServerMyself(void);
u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
u32 DWC_GetAIDBitmap(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_02099090 *DWCi_NodeInfoList_GetByIndex(s32);
UnkEnt_02099090 *DWCi_NodeInfoList_GetSelf(void);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_HandleMatchCommandError(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_SendAidBitmapToClients(BOOL a0) {
    u32 buf[3];
    s32 i;
    u64 v;
    u8 *p;
    if (!DWC_IsServerMyself()) {
        return 1;
    }
    if (F32(0x61c) == 0x13 || F32(0x61c) == 0x14) {
        return 1;
    }
    if (a0 || _ll_udiv((OS_GetTick() - *(u64 *)(DWCi_GetMatchCnt() + 0x7a0)) << 6, 0x82ea) > 15000) {
        buf[0] = F32(0x678);
        buf[1] = DWC_GetAIDBitmap();
        buf[2] = F32(0x7c8);
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            UnkEnt_02099090 *e = DWCi_NodeInfoList_GetByIndex(i);
            if (e != DWCi_NodeInfoList_GetSelf()) {
                DWCi_SendMatchCommand(0x83, e->unk0, e->unk4, e->unkC, buf, 3);
                if (DWCi_HandleMatchCommandError()) {
                    return -1;
                }
            }
        }
        v = OS_GetTick();
        p = DWCi_GetMatchCnt();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    return 1;
}

#pragma thumb reset
