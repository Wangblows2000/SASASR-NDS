#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_02099534;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_GetHostState(void);
UnkEnt_02099534 *DWCi_NodeInfoList_GetSelf(void);
UnkEnt_02099534 *DWCi_NodeInfoList_GetByIndex(s32);
BOOL DWCi_UpdateSuspendBitmap(u32, u32, u32);
u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_HandleMatchCommandError(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_SendSuspendRequest(u32 a0) {
    u32 buf[4];
    u64 now;
    if (DWCi_GetHostState() == 2) {
        return DWCi_UpdateSuspendBitmap(DWCi_NodeInfoList_GetSelf()->unk16, a0, 0);
    }
    if (F32(0x61c) != 1) {
        return TRUE;
    }
    if (F8(0x30) != 0) {
        u8 *p;
        u8 *q;
        now = OS_GetTick();
        p = DWCi_GetMatchCnt();
        q = DWCi_GetMatchCnt();
        if (_ll_udiv((now - *(u64 *)(p + 0x20)) << 6, 0x82ea) < *(u64 *)(q + 0x7cc)) {
            return TRUE;
        }
    }
    if (_ll_udiv((OS_GetTick() - *(u64 *)(DWCi_GetMatchCnt() + 0x20)) << 6, 0x82ea) > 3000) {
        UnkEnt_02099534 *me = DWCi_NodeInfoList_GetSelf();
        UnkEnt_02099534 *e = DWCi_NodeInfoList_GetByIndex(0);
        buf[0] = F32(0x678);
        buf[1] = 0;
        buf[2] = a0;
        buf[3] = me->unk16;
        DWCi_SendMatchCommand(0x82, e->unk0, e->unk4, e->unkC, buf, 4);
        if (DWCi_HandleMatchCommandError()) {
            return FALSE;
        }
        now = OS_GetTick();
        *(u64 *)(DWCi_GetMatchCnt() + 0x20) = now;
        *(u64 *)(DWCi_GetMatchCnt() + 0x7cc) = 3000;
    }
    return TRUE;
}

#pragma thumb reset
