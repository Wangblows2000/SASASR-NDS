#include <nitro/types.h>

#pragma thumb on

extern char data_0210d35c[];
u64 DWCi_Acc_GetUserId(void *o);
u32 DWCi_Acc_GetPlayerId(void *o);
void DWCi_Acc_U64ToString32(u64 v, s32 bits, char *out);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);

void DWCi_Acc_LoginIdToUserName(void *o, u32 ip, char *out) {
    char a[0x18];
    char b[0x14];
    DWCi_Acc_U64ToString32(DWCi_Acc_GetUserId(o), 0x2b, &a[1]);
    DWCi_Acc_U64ToString32(DWCi_Acc_GetPlayerId(o), 0x20, b);
    OS_SNPrintf(out, 0x15, data_0210d35c, &a[1], (ip >> 24) & 0xff, (ip >> 16) & 0xff, (ip >> 8) & 0xff, ip & 0xff, b);
}

#pragma thumb reset
