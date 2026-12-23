#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

s32 DWCi_SpotScan_Process(void);
void DWCi_SpotScan_Free(void);
void DWCi_ConnectInetSpecifyAp(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode);
void DWCi_AC_unk_0206f094(void);
s32 DWC_AC_Process(void);
s32 WCM_GetPhase(void);

void DWC_ProcessInet(void) {
    W23Conn *w = sInet_dwc_connectinet.conn;
    if (w == NULL) {
        return;
    }
    switch (w->step) {
    case 1:
        w->result = 0;
        sInet_dwc_connectinet.conn->step = DWCi_SpotScan_Process();
        return;
    case 2:
        DWCi_SpotScan_Free();
        w = sInet_dwc_connectinet.conn;
        DWCi_ConnectInetSpecifyAp(w->name, w->key, w->arg58, w->arg5c, w->arg5e, 8);
        DWCi_AC_unk_0206f094();
        sInet_dwc_connectinet.conn->step = 0;
        return;
    case 3:
        DWCi_SpotScan_Free();
        sInet_dwc_connectinet.conn->result = -1;
        sInet_dwc_connectinet.conn->busy = 1;
        return;
    case 4:
    case 5:
        return;
    }
    if (w->phase == 2) {
        sInet_dwc_connectinet.conn->result = DWC_AC_Process();
    } else if (w->phase == 4 && w->pending != 0 && WCM_GetPhase() != 9) {
        sInet_dwc_connectinet.conn->pending = 0;
        sInet_dwc_connectinet.conn->phase = 6;
    }
}

#pragma thumb reset
