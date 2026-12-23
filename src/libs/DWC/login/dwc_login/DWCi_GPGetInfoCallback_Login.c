#include <nitro/types.h>
#include "w63/ctx450.h"

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
} UnkMsg_02090d38;

void DWCi_Acc_LoginIdToUserName(void *id, u32 a, char *out);
void gpSetInfosA(void *conn, u32 id, const char *val);
BOOL DWCi_HandleGPError_dwc_login(void);
void gpGetInfo(void *conn, s32 a, u32 b, u32 c, void *fn, u32 d);
void gpDisconnect(void *conn);
void DWCi_RemoteLogin(void);
s32 strcmp(const char *a, const char *b);
void DWCi_Acc_SetLoginIdToUserData(UnkSub_w63_02120450 *s, UnkId_w63 *id, s32 v);
void DWCi_GPConnect(void *fn, u32 v);
void DWCi_GPConnectCallback(void *conn, void *m);

void DWCi_GPGetInfoCallback_Login(void *conn, UnkMsg_02090d38 *m) {
    char buf[21];
    char buf2[21];
    char buf3[21];

    if (m->f0 != 0) {
        return;
    }
    if (spLoginControl_dwc_login->f4 == 3) {
        if (m->name[0] == 0) {
            DWCi_Acc_LoginIdToUserName(&spLoginControl_dwc_login->f1c->f4, spLoginControl_dwc_login->fc, buf);
            gpSetInfosA(conn, 0x705, buf);
            if (DWCi_HandleGPError_dwc_login()) {
                return;
            }
            spLoginControl_dwc_login->f4 = 4;
            gpGetInfo(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
            if (DWCi_HandleGPError_dwc_login()) {
                return;
            }
        } else {
            gpDisconnect(conn);
            DWCi_RemoteLogin();
            spLoginControl_dwc_login->f4 = 1;
        }
    } else if (spLoginControl_dwc_login->f4 == 4) {
        DWCi_Acc_LoginIdToUserName(&spLoginControl_dwc_login->f1c->f4, spLoginControl_dwc_login->fc, buf2);
        if (strcmp(m->name, buf2) == 0) {
            DWCi_Acc_LoginIdToUserName(&spLoginControl_dwc_login->f3c, spLoginControl_dwc_login->fc, buf3);
            DWCi_Acc_SetLoginIdToUserData(spLoginControl_dwc_login->f1c, &spLoginControl_dwc_login->f3c, m->f4);
            gpDisconnect(conn);
            DWCi_GPConnect(DWCi_GPConnectCallback, 2);
        } else {
            gpGetInfo(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
            if (DWCi_HandleGPError_dwc_login()) {
                return;
            }
        }
    }
}

#pragma thumb reset
