#include <nitro/types.h>
#include "game/Network/NetErrorScreen.h"
#include "engine/Graphics/Display.h"
#include "engine/Input/Rumble.h"
#include "game/Audio/AudioManager.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/WirelessClientLink.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_bgcnt.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_uncompress.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSystem/snd/main.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#else
#define DC_VRAM_RANGE(addr, size) ((void *)(addr))
#endif

#pragma thumb on

void NetErrorScreen_VBlankIntr(void) {
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = (1 | *(u32 *)((u8 *)OS_IRQTable + 0x3ff8));
}

static inline u16 EnableIrq_0204104c(void) {
    u16 prev = *(vu16 *)DSREG(0x04000208);
    *(vu16 *)DSREG(0x04000208) = 1;
    return prev;
}

static inline u16 PadRead_0204104c(void) {
    u16 v = (u16)(((*(vu16 *)DSREG(0x04000130) | *(vu16 *)DSSHARED(0x02ffffa8)) ^ 0x2fff) & 0x2fff);
    return (u16)(v & ~((v & 0x40) << 1) & ~((v & 0x20) >> 1));
}

void NetErrorScreen_ThreadMain(UnkStruct_0204104c *arg) {
    u16 prev;
    u16 cur;
    u16 trig;
    BOOL slept;

    if ((*(void * *)&gAudioManager) != NULL) {
        AudioManager_StopAll((*(void * *)&gAudioManager));
        ((void (*)(void *))AudioManager_StopMusic)((*(void * *)&gAudioManager));
    }
    Rumble_Stop();
    if (NetManager_GetLinkType((*(void * *)data_027e018c))) {
        ((void (*)(void *, s32))WirelessClientLink_StopWireless)((void *)NetManager_GetClientLink((*(void * *)data_027e018c)), 0);
    }
    OS_SetIrqFunction(1, NetErrorScreen_VBlankIntr);
    OS_EnableIrqMask(1);
    EnableIrq_0204104c();
    GX_DispOff();
    *(vu32 *)DSREG(0x04001000) &= ~0x10000;
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForOBJ();
    GX_ResetBankForBG();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_SetBankForSubBG(0x80);
    *(vu16 *)DSREG(0x04000304) &= ~0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    *(vu16 *)DSREG(0x04000050) = 0;
    *(vu32 *)DSREG(0x04000000) &= ~0x1f00;
    GXS_SetGraphicsMode(0);
    *(vu16 *)DSREG(0x04001008) &= ~3;
    *(vu16 *)DSREG(0x04001008) &= 0xffbf;
    *(vu16 *)DSREG(0x04001050) = 0;
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & ~0x1f00) | 0x100;
    GXx_SetMasterBrightness_((vu16 *)DSREG(0x0400106c), 0);
    *(vu16 *)DSREG(0x04001008) = (u16)((*(vu16 *)DSREG(0x04001008) & 0x43) | 4);
    MI_UncompressLZ16(arg->f0, DC_VRAM_RANGE(0x05000400, 0x200));
    MI_UncompressLZ16(arg->f4, (void *)G2S_GetBG0CharPtr());
    MI_UncompressLZ16(arg->f8, (void *)G2S_GetBG0ScrPtr());
    GX_DispOn();
    *(vu32 *)DSREG(0x04001000) |= 0x10000;
    slept = FALSE;
    prev = PadRead_0204104c();
    do {
        cur = PadRead_0204104c();
        trig = (u16)(~prev & cur);
        prev = cur;
        if (slept) {
            slept = FALSE;
            if (PM_GetLCDPower() == 0) {
                if (!((BOOL (*)(s32))PM_SetLCDPower)(1)) {
                    do {
                        OS_WaitVBlankIntr();
                    } while (!((BOOL (*)(s32))PM_SetLCDPower)(1));
                }
                GX_DispOn();
            }
        }
        if ((*(void * *)&gAudioManager) != NULL) {
            ((void (*)(void *))NNS_SndMain)((*(void * *)&gAudioManager));
        }
        if ((*(vu16 *)DSSHARED(0x02ffffa8) & 0x8000) >> 15) {
            ((void (*)(s32, s32, s32))PM_GoSleepMode)(4, 0, 0);
            slept = TRUE;
        }
        OS_YieldThread();
    } while (!(trig & 1));
    PM_ForceToPowerOff();
}

/* declared const so its load may pass the stack-argument stores; probably a function-local
 * `static u8 *const stack = _Znam(0x1000);` with this word as its guard */

u8 *_Znam(u32);

void NetErrorScreen_Show(s32 idx) {
    OSOwnerInfo info;
    UnkEnt_02041254 *ent;
    if ((*(u8 *)sNetErrorScreenEnabled) != 0 && sNetErrorScreenNotShown != 0) {
        sNetErrorScreenNotShown = 0;
        OS_GetOwnerInfo(&info);
        ent = &kNetErrorScreens[idx][info.language];
        if (!(sNetErrorStackGuard & 1)) {
            *(u8 **)&sNetErrorStack = _Znam(0x1000);
            sNetErrorStackGuard |= 1;
        }
        OS_CreateThread((OSThread *)sNetErrorThread, ((void (*)(void *))NetErrorScreen_ThreadMain), (u32)ent, (u32)(sNetErrorStack + 0x1000), 0x1000, 0);
        OS_WakeupThreadDirect(sNetErrorThread);
        OS_RescheduleThread();
    }
}

void NetErrorScreen_SetEnabled(s32 p0) {
    *(u8 *)sNetErrorScreenEnabled = p0;
}

#pragma thumb reset

