#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void OS_GetLowEntropyData(u32 *out);
void DWC_Auth_GetId(UnkStruct_02074c98 *p);
void DWCi_Acc_SetUserId(void *p, u64 v);
void DWCi_Acc_SetPlayerId(void *p, u32 v);
void DWCi_Acc_SetFlag_DataType(void *p, u32 v);

void DWCi_Acc_CreateTempLoginId(void *p) {
    UnkStruct_02074c98 mac;
    u32 buf[8];
    u32 i;
    u64 seed;
    OS_GetLowEntropyData(buf);
    for (i = 1; i < 8; i++) {
        buf[i] = buf[i - 1] ^ buf[i];
    }
    seed = buf[7];
    DWC_Auth_GetId(&mac);
    if (mac.sel) {
        DWCi_Acc_SetUserId(p, mac.a);
    } else {
        DWCi_Acc_SetUserId(p, mac.b);
    }
    DWCi_Acc_SetPlayerId(p, (seed * 0x5d588b656c078965ULL + 0x269ec3) >> 32);
    DWCi_Acc_SetFlag_DataType(p, 1);
}

#pragma thumb reset
