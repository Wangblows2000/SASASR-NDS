#include <nitro/types.h>

s32 DWCi_Acc_GetFlags(void *o);
void DWCi_Acc_SetFlags(void *o, s32 v);

#pragma thumb on
void DWCi_Acc_SetFlag_DataType(void *o, s32 v) {
    s32 t = DWCi_Acc_GetFlags(o);
    t &= ~3;
    t |= v;
    DWCi_Acc_SetFlags(o, t);
}
#pragma thumb reset
