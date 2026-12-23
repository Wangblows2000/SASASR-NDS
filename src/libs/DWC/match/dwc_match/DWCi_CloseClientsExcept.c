#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_020972d4;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_020972d4 *DWCi_NodeInfoList_GetByIndex(s32);
UnkEnt_020972d4 *DWCi_NodeInfoList_GetByProfileId(u32);
BOOL DWCi_IsNewNodeInfoValid(void);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_CloseConnectionHardByAid(s32);
void DWCi_ClearNewNodeInfo(void);
s32 DWCi_GetAidFromProfileId(u32, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_CloseClientsExcept(u32 mask) {
    u32 kick[32];
    u32 keep[32];
    BOOL self;
    BOOL ret;
    int nm;
    int nk;
    s32 i;
    s32 j;
    s32 k;
    self = FALSE;
    nk = 0;
    nm = 0;
    ret = TRUE;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        UnkEnt_020972d4 *e = DWCi_NodeInfoList_GetByIndex(i);
        if (e != NULL) {
            if ((1 << e->unk16) & mask) {
                keep[nm] = e->unk0; nm++;
            } else {
                kick[nk] = e->unk0; nk++;
            }
        }
    }
    if (DWCi_IsNewNodeInfoValid()) {
        UnkEnt_020972d4 *me = (UnkEnt_020972d4 *)(DWCi_GetMatchCnt() + 0x554);
        if (mask & (1 << me->unk16)) {
            keep[nm] = me->unk0; nm++;
        } else {
            kick[nk] = me->unk0; nk++;
            self = TRUE;
        }
    }
    for (j = 0; j < nm; j++) {
        u32 id = keep[j];
        UnkEnt_020972d4 *e = DWCi_NodeInfoList_GetByProfileId(id);
        if (DWCi_IsNewNodeInfoValid() && e == NULL && id == F32(0x554)) {
            e = (UnkEnt_020972d4 *)(DWCi_GetMatchCnt() + 0x554);
        }
        if (e != NULL) {
            DWCi_SendMatchCommand(0x10, id, e->unk4, e->unkC, kick, nk);
            if (DWCi_HandleMatchCommandError()) {
                ret = FALSE;
            }
        }
    }
    F8(0x629) = 1;
    if (self) {
        DWCi_CloseConnectionHardByAid(F8(0x56a));
        DWCi_ClearNewNodeInfo();
    }
    for (nm = 0; nm < nk; nm++) {
        s32 r = DWCi_GetAidFromProfileId(kick[nm], 0);
        if (r != 0xff) {
            DWCi_CloseConnectionHardByAid(r);
        }
    }
    F8(0x629) = 0;
    return ret;
}

#pragma thumb reset
