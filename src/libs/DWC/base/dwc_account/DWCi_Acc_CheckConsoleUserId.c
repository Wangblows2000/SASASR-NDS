#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void DWC_Auth_GetId(UnkStruct_02074c98 *p);
u64 DWCi_Acc_GetUserId(void *o);

BOOL DWCi_Acc_CheckConsoleUserId(void *o) {
    UnkStruct_02074c98 mac;
    DWC_Auth_GetId(&mac);
    if (mac.sel) {
        if (DWCi_Acc_GetUserId(o) == mac.a) {
            return TRUE;
        }
        return FALSE;
    }
    if (DWCi_Acc_GetUserId(o) == mac.b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
