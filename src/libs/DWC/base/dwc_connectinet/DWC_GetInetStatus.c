#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on
#pragma opt_propagation off

void DWC_ProcessInet(void);
void DWCi_SetError(s32 kind, s32 code);
s32 DWC_AC_GetStatus(void);
s32 CPS_GetSslHandshakePriority(void);
void DWC_CleanupInet(void);
void DWC_InitInetEx(W23Conn *p, s32 a, s32 b, s32 c);
s32 func_0206f414(u32 code);
s32 DWCi_SpotScan_Start(u8 *p);

s32 DWC_GetInetStatus(void) {
    W23Conn *c = sInet_dwc_connectinet.conn;
    s32 r;
    s32 ret;

    if (c == NULL) {
        return 0;
    }
    switch (c->step) {
    case 0:
        break;
    case 1:
        return 2;
    case 2:
        return 2;
    case 3:
        DWC_ProcessInet();
        DWCi_SetError(5, sInet_dwc_connectinet.unk0);
        sInet_dwc_connectinet.conn->phase = 7;
        sInet_dwc_connectinet.conn->step = 4;
        return 7;
    case 4:
        return 7;
    case 5:
        return 5;
    }
    ret = c->phase;
    if (ret != 1) {
        r = DWC_AC_GetStatus();
        if (r == 5) {
            sInet_dwc_connectinet.conn->phase = 4;
            sInet_dwc_connectinet.conn->pending = 1;
            sInet_dwc_connectinet.conn->busy = 1;
            return 4;
        }
        if (r < 0) {
            if (r >= -10) {
                sInet_dwc_connectinet.conn->busy = 1;
                DWCi_SetError(9, -50199);
                sInet_dwc_connectinet.conn->phase = 8;
                return 8;
            }
            if (r == -50599 || r == -50699) {
                sInet_dwc_connectinet.conn->busy = 1;
                DWCi_SetError(5, r);
                sInet_dwc_connectinet.conn->phase = 7;
                return 7;
            }
            c = sInet_dwc_connectinet.conn;
            if (c->busy == 0) {
                s32 b;
                s32 a;
                u8 p10;
                u32 pc;
                a = c->param8;
                b = CPS_GetSslHandshakePriority();
                p10 = sInet_dwc_connectinet.conn->param10;
                pc = sInet_dwc_connectinet.conn->paramc;
                sInet_dwc_connectinet.unk0 = r;
                DWC_CleanupInet();
                DWC_InitInetEx(c, a, 1, (u16)b);
                sInet_dwc_connectinet.conn->param10 = p10;
                if (pc != 0) {
                    func_0206f414(pc);
                }
                DWCi_SpotScan_Start(sInet_dwc_connectinet.conn->name);
                sInet_dwc_connectinet.conn->step = 1;
                ret = 2;
                sInet_dwc_connectinet.conn->result = 0;
                return ret;
            }
            if ((s32)sInet_dwc_connectinet.unk0 < r) {
                r = sInet_dwc_connectinet.unk0;
            }
            DWCi_SetError(5, r);
            sInet_dwc_connectinet.conn->phase = 7;
            return 7;
        }
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
