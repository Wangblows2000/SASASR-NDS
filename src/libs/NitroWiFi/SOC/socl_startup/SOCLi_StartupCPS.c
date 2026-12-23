#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[0x14];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
    u32 f20;
    int f24;
    u8 *f28;
    int f2c;
    int f30;
    int f34;
} W68SoCfg;

typedef struct {
    W68SoCfg *cfg;
    u32 f4;
} W68SoGlob;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 padc[8];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x10];
    u32 f3c;
} W68SoState;

typedef struct {
    u32 f0;
    u8 pad4[8];
    void *fc;
    u8 pad10[0xc];
    void *f1c;
    u32 f20;
    int f24;
    u32 f28;
    u8 pad2c[4];
} W68SoIf;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} W68SoTcp;

extern W68SoGlob SOCLiConfigPtr;
extern W68SoIf SOCLiCPSConfig;
extern W68SoState SOCLiYieldWait;
extern W68SoTcp SOCLSocketParamTCP;
extern u32 CPSMyIp;

void MI_CpuFill8(void *p, int v, int n);
void SOCL_LinkIsOn(void);
void SOCLi_DhcpTimeout(void);
void SOCLi_SetMyIP(void);
void CPSi_RecvCallbackFunc(void);
void SOCLi_TrashSocket(void);
void SOCLi_CheckAddressConfig(void);
void CPS_SetThreadPriority(int n);
void WCM_SetRecvDCFCallback(void (*cb)(void));
void CPS_SetScavengerCallback(void (*cb)(void));
void CPS_SetAddressCheckCallback(void (*cb)(void));
void CPS_Startup(W68SoIf *p);

void SOCLi_StartupCPS(void) {
    W68SoIf *ifp = &SOCLiCPSConfig;
    W68SoCfg *cfg = SOCLiConfigPtr.cfg;
    int mtu;
    int win;
    MI_CpuFill8(ifp, 0, 0x30);
    SOCLiYieldWait.alloc = cfg->alloc;
    SOCLiYieldWait.free = cfg->free;
    SOCLiYieldWait.f20 = SOCL_LinkIsOn;
    SOCLiYieldWait.f24 = 0;
    SOCLiYieldWait.f28 = 0;
    SOCLiYieldWait.f3c = SOCLiYieldWait.f0;
    if (cfg->f24 != 0) {
        ifp->f20 = cfg->f24;
    } else {
        ifp->f20 = SOCLiConfigPtr.f4;
    }
    if (cfg->f28 != 0) {
        ifp->f1c = cfg->f28;
    } else {
        ifp->f1c = SOCLiConfigPtr.cfg->alloc(ifp->f20);
    }
    mtu = cfg->f30;
    if (mtu == 0) {
        mtu = 0x240;
    }
    if (mtu > 0x5dc) {
        mtu = 0x5dc;
    } else if (mtu < 0x240) {
        mtu = 0x240;
    }
    win = cfg->f34;
    if (win == 0) {
        win = 0x10c0;
    }
    mtu -= 0x28;
    ifp->f24 = mtu;
    SOCLSocketParamTCP.f2 = win;
    SOCLSocketParamTCP.f4 = mtu * 2;
    CPSMyIp = 0;
    if (cfg->f0 != 0) {
        SOCLiYieldWait.f8 = 1;
        ifp->f0 = 0;
        ifp->fc = SOCLi_DhcpTimeout;
        ifp->f28 = SOCLiYieldWait.f4;
    } else {
        SOCLiYieldWait.f8 = 0;
        ifp->f0 = 1;
        ifp->fc = SOCLi_SetMyIP;
    }
    CPS_SetThreadPriority(cfg->f2c ? cfg->f2c : 0xb);
    WCM_SetRecvDCFCallback(CPSi_RecvCallbackFunc);
    CPS_SetScavengerCallback(SOCLi_TrashSocket);
    CPS_SetAddressCheckCallback(SOCLi_CheckAddressConfig);
    CPS_Startup(ifp);
}

#pragma thumb reset
