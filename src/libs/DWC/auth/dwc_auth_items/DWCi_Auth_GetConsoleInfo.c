#include <nitro/types.h>

typedef struct {
    u8 unk0[0x14];
} UnkStruct_02073dec;

void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p);
void DWCi_Auth_MakeConsoleInfo(void *a, UnkStruct_02073dec *p);

#pragma thumb on
void DWCi_Auth_GetConsoleInfo(void *a) {
    UnkStruct_02073dec s;
    DWCi_BM_GetWiFiInfo(&s);
    DWCi_Auth_MakeConsoleInfo(a, &s);
}
#pragma thumb reset
