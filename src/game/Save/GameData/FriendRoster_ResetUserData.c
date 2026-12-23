#include <nitro/types.h>
typedef struct { u8 data[0xc]; } UnkStruct_020153dc_e;
typedef struct {
    u8 pad0[0x40];
    UnkStruct_020153dc_e e[0x40];
    u8 pad340[0x358 - 0x340];
    u64 v;
} UnkStruct_020153dc;
void DWC_CreateUserData(UnkStruct_020153dc *p);
u64 DWC_CreateFriendKey(UnkStruct_020153dc *p);
BOOL DWC_IsValidFriendData(UnkStruct_020153dc_e *e);
BOOL DWCi_Acc_IsMutualBuddy(UnkStruct_020153dc_e *e);
void DWCi_Acc_ClearBuddyFlags(UnkStruct_020153dc_e *e);
void DWC_ClearDirtyFlag(UnkStruct_020153dc *p);

#pragma thumb on
BOOL FriendRoster_ResetUserData(UnkStruct_020153dc *p) {
    u32 i;
    DWC_CreateUserData(p);
    p->v = DWC_CreateFriendKey(p);
    for (i = 0; i < 0x40; i++) {
        if (DWC_IsValidFriendData(&p->e[i]) && DWCi_Acc_IsMutualBuddy(&p->e[i])) {
            DWCi_Acc_ClearBuddyFlags(&p->e[i]);
        }
    }
    DWC_ClearDirtyFlag(p);
    return TRUE;
}
#pragma thumb reset
