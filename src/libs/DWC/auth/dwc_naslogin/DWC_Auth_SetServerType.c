#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c1dc[];
extern u8 data_0210c204[];
extern u8 data_0210c228[];
void DWC_Auth_SetServerUrl(void *p);

BOOL DWC_Auth_SetServerType(s32 m) {
    switch (m) {
    case 0:
        DWC_Auth_SetServerUrl(data_0210c1dc);
        break;
    case 2:
        DWC_Auth_SetServerUrl(data_0210c204);
        break;
    case 1:
        DWC_Auth_SetServerUrl(data_0210c228);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
