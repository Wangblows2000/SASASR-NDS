#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    u8 pad4[0x18];
    void *f1c;
    u8 pad20[0x360 - 0x20];
    void *f360;
    u8 pad364[0x39c - 0x364];
    u8 f39c;
    u8 pad39d[0x930 - 0x39d];
    void *f930;
} UnkWork_02090fb0;

typedef struct {
    u32 f0;
    UnkWork_02090fb0 *w;
} UnkStruct_02120454;

extern UnkStruct_02120454 sWork_dwc_main;

void qr2_shutdown(void *p);
void ServerBrowserFree(void *p);
void DWCi_FreeNatNegotiation(void);
void DWCi_SetStatsClosing(void);
void CloseStatsConnection(void);
void DWCi_ClearStatsClosing(void);
void gpSetCallback(void **p, u32 a, u32 b, u32 c);
void gpProcess(void **p);
void gpDestroy(void **p);
void DWCi_ShutdownLogin(void);
void DWCi_ShutdownFriend(void);
void DWCi_MatchShutdown(void);
void DWCi_ShutdownTransport(void);
void gt2CloseSocket(void *p);
void DWC_Free(u32 heap, void *p, u32 a);

void DWC_ShutdownFriendsMatch(void) {
    if (sWork_dwc_main.w == 0) {
        return;
    }
    if (sWork_dwc_main.w->f360) {
        qr2_shutdown(sWork_dwc_main.w->f360);
        sWork_dwc_main.w->f360 = 0;
    }
    sWork_dwc_main.w->f39c = 0;
    if (sWork_dwc_main.w->f930) {
        ServerBrowserFree(sWork_dwc_main.w->f930);
        sWork_dwc_main.w->f930 = 0;
    }
    DWCi_FreeNatNegotiation();
    DWCi_SetStatsClosing();
    CloseStatsConnection();
    DWCi_ClearStatsClosing();
    if (sWork_dwc_main.w->f1c) {
        gpSetCallback(&sWork_dwc_main.w->f1c, 0, 0, 0);
        gpSetCallback(&sWork_dwc_main.w->f1c, 3, 0, 0);
        gpSetCallback(&sWork_dwc_main.w->f1c, 1, 0, 0);
        gpSetCallback(&sWork_dwc_main.w->f1c, 2, 0, 0);
        gpProcess(&sWork_dwc_main.w->f1c);
        gpDestroy(&sWork_dwc_main.w->f1c);
        sWork_dwc_main.w->f1c = 0;
    }
    DWCi_ShutdownLogin();
    DWCi_ShutdownFriend();
    DWCi_MatchShutdown();
    DWCi_ShutdownTransport();
    if (sWork_dwc_main.w->f0) {
        gt2CloseSocket(sWork_dwc_main.w->f0);
        sWork_dwc_main.w->f0 = 0;
    }
    DWC_Free(4, sWork_dwc_main.w, 0);
    sWork_dwc_main.w = 0;
}

#pragma thumb reset
