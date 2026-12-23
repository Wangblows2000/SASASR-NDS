#include <nitro/types.h>

s32 DWCi_Acc_GetFlags(void *o);
s32 DWCi_Acc_GetFlag_DataType(void *p);
void DWCi_Acc_SetFlags(void *o, s32 v);

#pragma thumb on
void DWCi_SetBuddyFriendData(void *o) {
    if (DWCi_Acc_GetFlag_DataType(o) == 3) {
        s32 t = DWCi_Acc_GetFlags(o);
        s32 v = 4;
        v |= t;
        DWCi_Acc_SetFlags(o, v);
    }
}
#pragma thumb reset
