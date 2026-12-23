#include <nitro/types.h>

#pragma thumb on

extern char data_0210ec1c[];
extern char data_0210ec20[];
extern char data_0210ec24[];
extern char data_0210ec28[];
extern char data_0210ec2c[];
u8 *DWCi_GetMatchCnt(void);
s32 OS_SNPrintf(char *, u32, const char *, ...);
void DWC_SetCommonKeyValueString(const char *, const char *, char *, s32);
void DWC_AddCommonKeyValueString(const char *, const char *, char *, s32);
s32 DWCi_NodeInfoList_GetCount(void);
BOOL DWCi_IsMatchLocked(void);
void DWCi_SetGPStatus(u32, char *, u32);

void DWCi_SetMatchGPStatus(u32 a0) {
    char tmp[16];
    char out[0x24];
    s32 n;
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, DWCi_GetMatchCnt()[0x17] + 1);
    DWC_SetCommonKeyValueString(data_0210ec20, tmp + 3, out, 0x2f);
    n = DWCi_NodeInfoList_GetCount();
    if (DWCi_GetMatchCnt()[0x15] == 2 && n == 0) {
        n = 1;
    }
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, n);
    DWC_AddCommonKeyValueString(data_0210ec24, tmp + 3, out, 0x2f);
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, 0x5a);
    DWC_AddCommonKeyValueString(data_0210ec28, tmp + 3, out, 0x2f);
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, DWCi_IsMatchLocked() ? 1 : 0);
    DWC_AddCommonKeyValueString(data_0210ec2c, tmp + 3, out, 0x2f);
    DWCi_SetGPStatus(a0, out, 0);
}

#pragma thumb reset
