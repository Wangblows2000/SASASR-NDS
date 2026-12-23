#include <nitro/types.h>

#pragma thumb on

u32 DWCi_Acc_GetFlags(void *o);
void DWCi_Acc_SetFlags(void *o, u32 v);

void DWCi_Acc_SetWasMutualBuddy(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = DWCi_Acc_GetFlags(o) | 0x10;
    } else {
        v = DWCi_Acc_GetFlags(o) & ~0x10;
    }
    DWCi_Acc_SetFlags(o, v);
}

#pragma thumb reset
