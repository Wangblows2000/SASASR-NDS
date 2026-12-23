#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    void *f8;
} UnkStruct_0204104c;

extern void *gAudioManager;
extern void *data_027e018c;

void AudioManager_StopAll(void *p);
void AudioManager_StopMusic(void *p);
void Rumble_Stop(void);
s32 NetManager_GetLinkType(void *p);
void *NetManager_GetClientLink(void *p);
void WirelessClientLink_StopWireless(void *p, s32 a);
void NetErrorScreen_VBlankIntr(void);
void OS_SetIrqFunction(u32 mask, void *handler);
u32 OS_EnableIrqMask(u32 mask);
void GX_DispOff(void);
void GX_ResetBankForTex(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForOBJ(void);
void GX_ResetBankForBG(void);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void GX_SetBankForSubBG(s32 a);
void GX_SetGraphicsMode(s32 a, s32 b, s32 c);
void GXS_SetGraphicsMode(s32 a);
void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness);
void MI_UncompressLZ16(const void *src, void *dst);
void *G2S_GetBG0CharPtr(void);
void *G2S_GetBG0ScrPtr(void);
void GX_DispOn(void);
s32 PM_GetLCDPower(void);
BOOL PM_SetLCDPower(s32 a);
void OS_WaitVBlankIntr(void);
void NNS_SndMain(void *p);
void PM_GoSleepMode(s32 a, s32 b, s32 c);
void OS_YieldThread(void);
void PM_ForceToPowerOff(void);

static inline u16 EnableIrq_0204104c(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

static inline u16 PadRead_0204104c(void) {
    u16 v = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff);
    return (u16)(v & ~((v & 0x40) << 1) & ~((v & 0x20) >> 1));
}

void NetErrorScreen_ThreadMain(UnkStruct_0204104c *arg) {
    u16 prev;
    u16 cur;
    u16 trig;
    BOOL slept;

    if (gAudioManager != NULL) {
        AudioManager_StopAll(gAudioManager);
        AudioManager_StopMusic(gAudioManager);
    }
    Rumble_Stop();
    if (NetManager_GetLinkType(data_027e018c)) {
        WirelessClientLink_StopWireless(NetManager_GetClientLink(data_027e018c), 0);
    }
    OS_SetIrqFunction(1, NetErrorScreen_VBlankIntr);
    OS_EnableIrqMask(1);
    EnableIrq_0204104c();
    GX_DispOff();
    *(vu32 *)0x04001000 &= ~0x10000;
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForOBJ();
    GX_ResetBankForBG();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_SetBankForSubBG(0x80);
    *(vu16 *)0x04000304 &= ~0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    *(vu16 *)0x04000050 = 0;
    *(vu32 *)0x04000000 &= ~0x1f00;
    GXS_SetGraphicsMode(0);
    *(vu16 *)0x04001008 &= ~3;
    *(vu16 *)0x04001008 &= 0xffbf;
    *(vu16 *)0x04001050 = 0;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | 0x100;
    GXx_SetMasterBrightness_((vu16 *)0x0400106c, 0);
    *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | 4);
    MI_UncompressLZ16(arg->f0, (void *)0x05000400);
    MI_UncompressLZ16(arg->f4, G2S_GetBG0CharPtr());
    MI_UncompressLZ16(arg->f8, G2S_GetBG0ScrPtr());
    GX_DispOn();
    *(vu32 *)0x04001000 |= 0x10000;
    slept = FALSE;
    prev = PadRead_0204104c();
    do {
        cur = PadRead_0204104c();
        trig = (u16)(~prev & cur);
        prev = cur;
        if (slept) {
            slept = FALSE;
            if (PM_GetLCDPower() == 0) {
                if (!PM_SetLCDPower(1)) {
                    do {
                        OS_WaitVBlankIntr();
                    } while (!PM_SetLCDPower(1));
                }
                GX_DispOn();
            }
        }
        if (gAudioManager != NULL) {
            NNS_SndMain(gAudioManager);
        }
        if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
            PM_GoSleepMode(4, 0, 0);
            slept = TRUE;
        }
        OS_YieldThread();
    } while (!(trig & 1));
    PM_ForceToPowerOff();
}

#pragma thumb reset
