#include <w5/ent40.h>

#pragma thumb on
int FriendRoster_GetCount(UnkStruct_Ent40 *p) {
    int n = 0;
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (DWC_IsValidFriendData(&p->e[i])) n++;
    }
    return n;
}
#pragma thumb reset
