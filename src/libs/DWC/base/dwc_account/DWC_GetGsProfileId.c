#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x24];
    u32 f24;
} UnkStruct_0207534c;

s32 DWCi_Acc_GetFlag_DataType(void *p);
u64 DWCi_Acc_GetFriendKey(void *p);
u32 DWC_Acc_FriendKeyToGsProfileId(u64 v, u32 key);
s32 DWCi_Acc_GetGsProfileId(void *p);

s32 DWC_GetGsProfileId(UnkStruct_0207534c *c, void *p) {
    switch (DWCi_Acc_GetFlag_DataType(p)) {
    case 2:
        return DWC_Acc_FriendKeyToGsProfileId(DWCi_Acc_GetFriendKey(p), c->f24);
    case 3:
        return DWCi_Acc_GetGsProfileId(p);
    case 1:
        return -1;
    }
    return 0;
}

#pragma thumb reset
