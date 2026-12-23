#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[6];
    u8 unk16;
    u8 unk17;
    u8 pad18[0xc];
    u32 unk24;
} UnkEnt_02096d38;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_GetNodeCount(void);
void DWCi_SetMatchStatus(u32);
UnkEnt_02096d38 *DWCi_NodeInfoList_GetByIndex(s32);
s32 DWCi_StartMatchSync(void);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_HandleMatchCommandError(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_RequestNextClientLink(void) {
    u32 buf[16];
    UnkEnt_02096d38 self = *(UnkEnt_02096d38 *)(DWCi_GetMatchCnt() + 0x554);
    UnkEnt_02096d38 *me = &self;
    UnkEnt_02096d38 *e;
    u8 idx;
    if (F8(0x620) < DWCi_GetNodeCount() - 1) {
        idx = DWCi_GetNodeCount() - 1 - F8(0x620);
        DWCi_SetMatchStatus(0x10);
        e = DWCi_NodeInfoList_GetByIndex(idx);
        buf[0] = e->unk0;
        buf[1] = idx;
        buf[2] = e->unk16;
        buf[3] = e->unk4;
        buf[4] = e->unkC;
        buf[5] = e->unk8;
        buf[6] = e->unkE;
        buf[7] = e->unk17;
        buf[8] = e->unk24;
    } else {
        F8(0x620) = 0;
        return DWCi_StartMatchSync();
    }
    if (F32(0x61c) != 0x13) {
        DWCi_SendMatchCommand(8, me->unk0, me->unk4, me->unkC, buf, 9);
        if (DWCi_HandleMatchCommandError()) {
            return 0;
        }
        e = DWCi_NodeInfoList_GetByIndex(idx);
        buf[0] = me->unk0;
        buf[1] = me->unk16;
        DWCi_SendMatchCommand(10, e->unk0, e->unk4, e->unkC, buf, 2);
        if (DWCi_HandleMatchCommandError()) {
            return 0;
        }
        F8(0x6d9) = 0;
    }
    return 0;
}

#pragma thumb reset
