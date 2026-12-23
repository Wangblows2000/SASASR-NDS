#include <nitro/types.h>
#include "game/Main/NitroMain.h"
#include "engine/Resource/HostFile.h"
#include "game/Entities/Trap.h"
#include "game/Items/Pickup.h"
#include "game/Main/MainLoop.h"
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/ctrdg/ctrdg_vib.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/external.h"

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE);
}

static inline void RandInit(Random *c, u64 seed)
{
    c->x = seed;
    c->mul = 0x5d588b656c078965ULL;
    c->add = 0x269ec3ULL;
}

/* The SDK start-up code (Entry) jumps here; NitroSDK programs call it NitroMain. */
void NitroMain(void)
{
    u32 t[3];
    u32 seed;

    FX_Init();
    *(vu16 *)DSREG(0x04000304) = (u16)((*(vu16 *)DSREG(0x04000304) & 0xfffffdf1) | 0x20e);
    GX_Init();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    GX_DispOff();
    *(vu32 *)DSREG(0x04001000) &= 0xfffeffff;
    if (!IsMode2()) {
        VIB_Init();
    }
    GX_VBlankIntr(1);
    func_0203b080();
    {
        u16 old = *(vu16 *)DSREG(0x04000208);
        *(vu16 *)DSREG(0x04000208) = 1;
        (void)old;
    }
    RTC_Init();
    RTC_GetTime((s32)t);
    seed = t[0] + t[1] + t[2];
    RandInit(&gRandom, seed);
    RandInit(&data_0211514c, seed);
    MainLoop_Boot();
    MainLoop_Run();
}

#pragma thumb reset
