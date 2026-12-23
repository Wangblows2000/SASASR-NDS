#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_02096180;

u8 *DWCi_GetMatchCnt(void);
void qr2_send_statechanged(u32);
u8 DWCi_NodeInfoList_GetFreeAid(void);
s32 *DWCi_NodeInfoList_GetSelf(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_02096180 *DWCi_NodeInfoList_GetByIndex(s32);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_AcceptReservation(u32 a0) {
    u32 buf[16];
    s32 *me;
    s32 i;
    s32 r;
    if (F8(0x18) != 0 && a0 == F32(0x5dc)) {
        return 0;
    }
    F8(0x18) = 1;
    F32(0x5dc) = a0;
    F32(0x638) = 0;
    F32(0x644) = 0;
    qr2_send_statechanged(F32(0x10));
    F32(0x67c) = 0;
    r = DWCi_NodeInfoList_GetFreeAid();
    F8(0x56a) = r;
    if (F32(0x5a4) == 0) {
        buf[0] = F32(0x554);
        buf[1] = F8(0x56a);
        me = DWCi_NodeInfoList_GetSelf();
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            UnkEnt_02096180 *e = DWCi_NodeInfoList_GetByIndex(i);
            if (*me != e->unk0) {
                r = DWCi_SendMatchCommand(7, e->unk0, e->unk4, e->unkC, buf, 2);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
