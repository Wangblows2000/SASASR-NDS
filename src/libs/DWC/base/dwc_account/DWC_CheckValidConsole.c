#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void DWC_Auth_GetId(UnkStruct_02074c98 *p);
BOOL DWCi_Acc_GetFlag_DataType(void *p);
u64 DWCi_Acc_GetUserId(void *p);

BOOL DWC_CheckValidConsole(u8 *c) {
    UnkStruct_02074c98 mac;
    if (!DWCi_Acc_GetFlag_DataType(c + 0x10)) {
        return TRUE;
    }
    DWC_Auth_GetId(&mac);
    if (!mac.sel) {
        return FALSE;
    }
    if (DWCi_Acc_GetUserId(c + 0x10) == mac.a) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
