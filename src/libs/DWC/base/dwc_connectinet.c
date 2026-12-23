#include <nitro/types.h>
#include "libs/DWC/base/dwc_connectinet.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/ac/ac_spotscan.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroWiFi/WCM/wcm_util.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef struct UnkStruct_0206f434 UnkStruct_0206f434;

struct UnkStruct_0206f434 {
    void *cb1;  /* 0x00 */
    void *cb2;  /* 0x04 */
    u8 a;       /* 0x08 */
    u8 b;       /* 0x09 */
    u8 pad[2];
    u32 c;      /* 0x0c */
    u8 d;       /* 0x10 */
};

#pragma thumb on

void DWC_InitInetEx(u8 *p0, s32 p1, s32 p2, s32 p3) {
    if (*(u32 *)((u8 *)((u8 *)&sInet_dwc_connectinet) + 0x4) == 0) {
        MI_CpuFill8(p0, 0, 0x68);
        *(u16 *)((u8 *)p0 + 0xa) = 1;
        *(u16 *)((u8 *)p0 + 0x4) = 1;
        *(u16 *)((u8 *)p0 + 0x8) = p1;
        *(u16 *)((u8 *)p0 + 0x6) = 0;
        *(u8 *)((u8 *)p0 + 0x11) = 0;
        *(u32 *)((u8 *)p0 + 0x14) = 0;
        *(u8 *)((u8 *)p0 + 0x10) = 0;
        *(u32 *)((u8 *)((u8 *)&sInet_dwc_connectinet) + 0x4) = (u32)p0;
        CPS_SetSslHandshakePriority(p3);
    }
}

/* Original falls off the end on the false path (r0 = code either way). */
s32 func_0206f414(s32 code) {
    if (sInet_dwc_connectinet.control != NULL && code >= 0x10c0 && code <= 0xffff) {
        return code;
    }
}

void DWC_ConnectInetAsync(void) {
    UnkStruct_0206f434 req;
    DWCInetControl *w = sInet_dwc_connectinet.control;
    if (w != NULL) {
        if (w->state == 1) {
        MI_CpuFill8(&req, 0, sizeof(req));
        w = sInet_dwc_connectinet.control;
        req.a = w->dmaNo;
        req.b = w->powerMode;
        req.c = w->unk_0c;
        req.cb1 = DWC_Alloc;
        req.cb2 = DWC_Free;
        req.d = w->unk_10;
        w->state = 2;
        if (DWC_AC_Create((W60Param_0206ece4 *)&req) == 0) {
            DWCi_SetError(9, -0xc417);
        }
        }
    } else {
        DWCi_SetError(9, -0xc417);
    }
}

void DWCi_ConnectInetSpecifyAp(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode) {
    DWC_ConnectInetAsync();
    if (sInet_dwc_connectinet.control != NULL) {
        sInet_dwc_connectinet.control->isLastAttempt = 1;
    }
    if (DWC_GetInetStatus() == 2) {
        DWC_AC_SetSpecifyApEx(name, b, c, d, key, mode);
    }
}

s32 DWC_CheckInet(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sInet_dwc_connectinet) + 0x4);
    if (t0 == 0) {
        return 0;
    }
    if (*(u32 *)t0 != 0) {
        *(u16 *)((u8 *)t0 + 0x4) = 3;
        ((s32 (*)())DWC_GetInetStatus)(3, t0);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sInet_dwc_connectinet) + 0x4) + 0x11) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void DWC_ProcessInet(void) {
    DWCInetControl *w = sInet_dwc_connectinet.control;
    if (w == NULL) {
        return;
    }
    switch (w->spotStep) {
    case 1:
        w->acResult = 0;
        sInet_dwc_connectinet.control->spotStep = DWCi_SpotScan_Process();
        return;
    case 2:
        DWCi_SpotScan_Free();
        w = sInet_dwc_connectinet.control;
        DWCi_ConnectInetSpecifyAp(w->spotAp.ssid, w->spotAp.wepKey, w->spotAp.wepMode, w->spotAp.unk_44, ((u8 *)&w->spotAp.spotInfo), 8);
        DWCi_AC_unk_0206f094();
        sInet_dwc_connectinet.control->spotStep = 0;
        return;
    case 3:
        DWCi_SpotScan_Free();
        sInet_dwc_connectinet.control->acResult = -1;
        sInet_dwc_connectinet.control->isLastAttempt = 1;
        return;
    case 4:
    case 5:
        return;
    }
    if (w->state == 2) {
        sInet_dwc_connectinet.control->acResult = DWC_AC_Process();
    } else if (w->state == 4 && w->isOnline != 0 && WCM_GetPhase() != 9) {
        sInet_dwc_connectinet.control->isOnline = 0;
        sInet_dwc_connectinet.control->state = 6;
    }
}

#pragma opt_propagation off

s32 DWC_GetInetStatus(void) {
    DWCInetControl *c = sInet_dwc_connectinet.control;
    s32 r;
    s32 ret;

    if (c == NULL) {
        return 0;
    }
    switch (c->spotStep) {
    case 0:
        break;
    case 1:
        return 2;
    case 2:
        return 2;
    case 3:
        DWC_ProcessInet();
        DWCi_SetError(5, sInet_dwc_connectinet.firstError);
        sInet_dwc_connectinet.control->state = 7;
        sInet_dwc_connectinet.control->spotStep = 4;
        return 7;
    case 4:
        return 7;
    case 5:
        return 5;
    }
    ret = c->state;
    if (ret != 1) {
        r = DWC_AC_GetStatus();
        if (r == 5) {
            sInet_dwc_connectinet.control->state = 4;
            sInet_dwc_connectinet.control->isOnline = 1;
            sInet_dwc_connectinet.control->isLastAttempt = 1;
            return 4;
        }
        if (r < 0) {
            if (r >= -10) {
                sInet_dwc_connectinet.control->isLastAttempt = 1;
                DWCi_SetError(9, -50199);
                sInet_dwc_connectinet.control->state = 8;
                return 8;
            }
            if (r == -50599 || r == -50699) {
                sInet_dwc_connectinet.control->isLastAttempt = 1;
                DWCi_SetError(5, r);
                sInet_dwc_connectinet.control->state = 7;
                return 7;
            }
            c = sInet_dwc_connectinet.control;
            if (c->isLastAttempt == 0) {
                s32 b;
                s32 a;
                u8 p10;
                u32 pc;
                a = c->dmaNo;
                b = CPS_GetSslHandshakePriority();
                p10 = sInet_dwc_connectinet.control->unk_10;
                pc = sInet_dwc_connectinet.control->unk_0c;
                sInet_dwc_connectinet.firstError = r;
                DWC_CleanupInet();
                DWC_InitInetEx((u8 *)c, a, 1, (u16)b);
                sInet_dwc_connectinet.control->unk_10 = p10;
                if (pc != 0) {
                    func_0206f414(pc);
                }
                DWCi_SpotScan_Start((s32)sInet_dwc_connectinet.control->spotAp.ssid);
                sInet_dwc_connectinet.control->spotStep = 1;
                ret = 2;
                sInet_dwc_connectinet.control->acResult = 0;
                return ret;
            }
            if ((s32)sInet_dwc_connectinet.firstError < r) {
                r = sInet_dwc_connectinet.firstError;
            }
            DWCi_SetError(5, r);
            sInet_dwc_connectinet.control->state = 7;
            return 7;
        }
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void DWC_CleanupInet(void) {
    DWCInetControl *w = sInet_dwc_connectinet.control;
    if (w != NULL) {
        if (w->state == 1) {
            if (w->spotStep == 1) {
                DWCi_SpotScan_Abort();
                while ((u32)(DWCi_SpotScan_Process() - 2) > 2) {
                }
                DWCi_SpotScan_Free();
            }
            sInet_dwc_connectinet.control = NULL;
        } else {
            while (!DWC_AC_Destroy()) {
                OS_Sleep(10);
            }
            sInet_dwc_connectinet.control = NULL;
        }
    }
}

BOOL DWC_CleanupInetAsync(void) {
    DWCInetControl *w = sInet_dwc_connectinet.control;
    if (w == NULL) {
        return TRUE;
    }
    if (w->state == 8) {
        return TRUE;
    }
    if (w->state == 1) {
        if (w->spotStep == 1) {
            DWCi_SpotScan_Abort();
            sInet_dwc_connectinet.control->spotStep = 5;
            return FALSE;
        }
        if (w->spotStep == 5) {
            s32 r = DWCi_SpotScan_Process();
            if (r == 1) {
                return FALSE;
            }
            if ((u32)(r - 2) <= 2) {
                DWCi_SpotScan_Free();
            }
        }
        sInet_dwc_connectinet.control = NULL;
        return TRUE;
    }
    w->state = 5;
    if (DWC_AC_Destroy()) {
        sInet_dwc_connectinet.control = NULL;
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_IsInetDisconnected(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sInet_dwc_connectinet) + 0x4);
    if (t0 != 0) {
        if (*(u16 *)((u8 *)t0 + 0x4) == 6) {
            return 1;
        }
    }
    return 0;
}

void DWC_GetLinkLevel(void) {
    WCM_GetLinkLevel();
}

BOOL DWC_GetApInfo(DWCApInfo *p) {
    u8 buf[10];
    u16 len;
    BOOL ret = FALSE;
    u32 en;
    u8 *src;

    MI_CpuFill8(p, 0, 0x40);
    (*(u32 *)&p->areaCode) = 0xff;
    if (DWC_GetInetStatus() != 4) {
        return ret;
    }
    (*(u32 *)&p->apType) = DWC_AC_GetApType();
    if ((u32)p->apType == 0xff || (s32)(u32)p->apType > 0x63) {
        (*(u32 *)&p->apType) = 0x63;
        return FALSE;
    }
    en = OS_DisableInterrupts();
    src = WCM_GetApMacAddress();
    DC_InvalidateRange(src, 6);
    if (src == NULL) {
        OS_RestoreInterrupts(en);
        return ret;
    }
    MI_CpuCopy8(src, p->bssid, 6);
    if ((u32)p->apType <= 2) {
        src = WCM_GetApEssid(&len);
        DC_InvalidateRange(src, 0x20);
        if (src == NULL) {
            OS_RestoreInterrupts(en);
            return ret;
        }
        MI_CpuCopy8(src, p->ssid, len);
    }
    OS_RestoreInterrupts(en);
    if (DWC_AC_GetApSpotInfo(buf)) {
        s32 d = 0;
        u32 v;
        if (buf[0] >= '0' && buf[0] <= '9') {
            d = 1;
        }
        v = buf[0] - '0';
        if (d == 0) {
            v = 0xff;
        }
        (*(u32 *)&p->areaCode) = v;
        MI_CpuCopy8(&buf[1], ((u8 *)&p->spotInfo), 9);
    } else {
        (*(u32 *)&p->areaCode) = 0xff;
    }
    (*(u32 *)&p->wepMode) = DWC_AC_GetApWepMode();
    return TRUE;
}

BOOL DWC_UpdateConnection(void) {
    u8 v;
    DWC_ProcessInet();
    if (DWCi_IsInetDisconnected()) {
        v = DWC_AC_GetApType();
    if (v == 0xff || v > 0x63) {
        v = 0x63;
    }
    if (WCM_GetPhase() == 0xb) {
        DWCi_SetError(9, -0xd674 - v);
    } else {
        DWCi_SetError(8, -0xd2f0 - v);
    }
    return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

