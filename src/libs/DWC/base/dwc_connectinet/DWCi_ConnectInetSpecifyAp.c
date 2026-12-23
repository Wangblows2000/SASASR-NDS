#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void DWC_ConnectInetAsync(void);
s32 DWC_GetInetStatus(void);
void DWC_AC_SetSpecifyApEx(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode);

void DWCi_ConnectInetSpecifyAp(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode) {
    DWC_ConnectInetAsync();
    if (sInet_dwc_connectinet.conn != NULL) {
        sInet_dwc_connectinet.conn->busy = 1;
    }
    if (DWC_GetInetStatus() == 2) {
        DWC_AC_SetSpecifyApEx(name, b, c, d, key, mode);
    }
}

#pragma thumb reset
