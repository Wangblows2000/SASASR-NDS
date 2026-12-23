#include <w5/ent40.h>

#pragma thumb on
BOOL FriendRoster_IsFull(UnkStruct_Ent40 *p) {
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (!DWC_IsValidFriendData(&p->e[i])) return FALSE;
    }
    return TRUE;
}
#pragma thumb reset
