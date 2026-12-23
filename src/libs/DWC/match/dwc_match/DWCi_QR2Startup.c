#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
u32 gt2GetSocketSOCKET(u32);
u32 gt2GetLocalPort(u32);
s32 qr2_init_socketA(void *, u32, u32, u32, u32, u32, u32, void *, void *, void *, void *, void *, void *, u32);
void qr2_shutdown(u32);
void DWCi_HandleQR2Error(s32);
void qr2_register_publicaddress_callback(u32, void *);
void qr2_register_natneg_callback(u32, void *);
void qr2_register_clientmessage_callback(u32, void *);
void DWCi_RegisterReservedMatchKeys(void);
void qr2_send_statechanged(u32);
void DWCi_QR2ServerKeyCallback(void);
void DWCi_QR2PlayerKeyCallback(void);
void DWCi_QR2TeamKeyCallback(void);
void DWCi_QR2KeyListCallback(void);
void DWCi_QR2CountCallback(void);
void DWCi_QR2AddErrorCallback(void);
void DWCi_QR2PublicAddrCallback(void);
void DWCi_QR2NatnegCallback(void);
void DWCi_QR2ClientMsgCallback(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_QR2Startup(void) {
    s32 i;
    s32 rc;
    if (F32(0x10) != 0) {
        return 0;
    }
    for (i = 0; i < 1; i++) {
        rc = qr2_init_socketA(DWCi_GetMatchCnt() + 0x10, gt2GetSocketSOCKET(**(u32 **)(DWCi_GetMatchCnt() + 4)),
                           gt2GetLocalPort(**(u32 **)(DWCi_GetMatchCnt() + 4)), F32(0x684), F32(0x688), 1, 1,
                           DWCi_QR2ServerKeyCallback, DWCi_QR2PlayerKeyCallback, DWCi_QR2TeamKeyCallback, DWCi_QR2KeyListCallback, DWCi_QR2CountCallback,
                           DWCi_QR2AddErrorCallback, 0);
        if (rc == 0) {
            break;
        }
        qr2_shutdown(F32(0x10));
        F32(0x10) = 0;
        if (rc != 3 || i == 0) {
            DWCi_HandleQR2Error(rc);
            return rc;
        }
    }
    F32(0x5d8) = 0;
    *(u16 *)(DWCi_GetMatchCnt() + 0x5d4) = 0;
    qr2_register_publicaddress_callback(F32(0x10), DWCi_QR2PublicAddrCallback);
    qr2_register_natneg_callback(F32(0x10), DWCi_QR2NatnegCallback);
    qr2_register_clientmessage_callback(F32(0x10), DWCi_QR2ClientMsgCallback);
    DWCi_RegisterReservedMatchKeys();
    qr2_send_statechanged(F32(0x10));
    return rc;
}

#pragma thumb reset
