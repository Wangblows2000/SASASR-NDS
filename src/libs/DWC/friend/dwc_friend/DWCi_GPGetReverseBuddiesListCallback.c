#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_02090768;

typedef struct {
    s32 key;
    u8 pad[0x18];
} UnkRec_02090768;

typedef struct {
    s32 f0;
    s32 count;
    UnkRec_02090768 *recs;
} UnkMsg_02090768;

#define ITEM(i) (&((UnkEnt_02090768 *)sWork_dwc_friend.ctx->items)[i])

BOOL DWCi_IsUpdatingServers(void);
void DWC_Free(u32, void *, u32);
void DWCi_EndUpdateServers(void);
s32 DWC_GetFriendDataType(UnkEnt_02090768 *e);
void *DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(void *a, UnkEnt_02090768 *e);
s32 DWCi_Acc_IsReverseBuddy(UnkEnt_02090768 *e);
void DWCi_Acc_SetReverseBuddy(UnkEnt_02090768 *e, u32 v);
BOOL DWCi_Acc_IsMutualBuddy(UnkEnt_02090768 *e);
void DWCi_Acc_SetWasMutualBuddy(UnkEnt_02090768 *e, u32 v);

void DWCi_GPGetReverseBuddiesListCallback(void *unused, UnkMsg_02090768 *m) {
    u32 off;
    int i;
    s32 j;
    if (!DWCi_IsUpdatingServers()) return;
    if (sWork_dwc_friend.ctx->unk5C != 0) {
        DWC_Free(4, (void *)sWork_dwc_friend.ctx->unk5C, 0);
        sWork_dwc_friend.ctx->unk5C = 0;
    }
    if (m->f0 != 0) {
        DWCi_EndUpdateServers();
        return;
    }
    for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
        if (DWC_GetFriendDataType(ITEM(i)) == 3) {
            for (j = 0; j < m->count; j++) {
                if (m->recs[j].key == DWC_GetGsProfileId(DWCi_GetUserData(), ITEM(i))) {
                    if (DWCi_Acc_IsReverseBuddy(ITEM(i)) == 0) {
                        sWork_dwc_friend.ctx->unk1D = 1;
                        off = i * sizeof(UnkEnt_02090768);
                        DWCi_Acc_SetReverseBuddy((UnkEnt_02090768 *)(sWork_dwc_friend.ctx->items + off), 1);
                        if (DWCi_Acc_IsMutualBuddy((UnkEnt_02090768 *)(sWork_dwc_friend.ctx->items + off))) DWCi_Acc_SetWasMutualBuddy(ITEM(i), 1);
                    }
                    break;
                }
            }
            if (j == m->count && DWCi_Acc_IsReverseBuddy(ITEM(i)) == 1) {
                sWork_dwc_friend.ctx->unk1D = 1;
                DWCi_Acc_SetReverseBuddy(ITEM(i), 0);
            }
            if (DWCi_Acc_IsMutualBuddy(ITEM(i))) DWCi_Acc_SetWasMutualBuddy(ITEM(i), 1);
        }
    }
    DWCi_EndUpdateServers();
}

#pragma thumb reset
