#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_0209014c;

typedef struct {
    u8 pad[0x18];
    UnkEnt_0209014c *f18;
    u8 pad1c;
    u8 f1d;
} UnkSub_0209014c;

typedef struct {
    u8 pad[0xc];
    UnkSub_0209014c *fc;
} UnkStruct_0212043c;

extern UnkStruct_0212043c sWork_dwc_friend;

s32 DWCi_GetProfileIDFromList(s32 i);
s32 DWC_GetFriendDataType(UnkEnt_0209014c *e);
void DWC_SetGsProfileId(UnkEnt_0209014c *e, s32 k);
BOOL DWC_IsBuddyFriendData(UnkEnt_0209014c *e);
void DWCi_SetBuddyFriendData(UnkEnt_0209014c *e);
BOOL DWCi_Acc_IsMutualBuddy(UnkEnt_0209014c *e);
void DWCi_Acc_SetWasMutualBuddy(UnkEnt_0209014c *e, u32 v);
void DWCi_DeleteFriendFromList(UnkEnt_0209014c *tab, s32 j, s32 i);

s32 DWCi_RemoveAllDuplicateFriends(UnkEnt_0209014c *tab, s32 n, s32 key) {
    s32 found = -1;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < n; i++) {
        k = DWCi_GetProfileIDFromList(i);
        if (k == 0) {
            continue;
        }
        if (k == key) {
            found = i;
        }
        for (j = i + 1; j < n; j++) {
            if (k != DWCi_GetProfileIDFromList(j)) {
                continue;
            }
            if (DWC_GetFriendDataType(&tab[i]) == 2 && DWC_GetFriendDataType(&tab[j]) == 3) {
                DWC_SetGsProfileId(&tab[i], k);
            }
            if (DWC_IsBuddyFriendData(&tab[j])) {
                DWCi_SetBuddyFriendData(&tab[i]);
                if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.fc->f18[i])) {
                    DWCi_Acc_SetWasMutualBuddy(&sWork_dwc_friend.fc->f18[i], 1);
                }
            }
            DWCi_DeleteFriendFromList(tab, j, i);
            sWork_dwc_friend.fc->f1d = 1;
        }
    }
    return found;
}

#pragma thumb reset
