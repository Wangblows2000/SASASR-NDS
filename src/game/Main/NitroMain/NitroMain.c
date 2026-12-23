#include <nitro/types.h>
#include "w13/rand.h"

extern UnkRand_w13 gRandom;
extern UnkRand_w13 data_0211514c;

void FX_Init(void);
void GX_Init(void);
void OS_InitTick(void);
void OS_InitAlarm(void);
void OS_InitThread(void);
void GX_DispOff(void);
void VIB_Init(void);
void GX_VBlankIntr(s32);
void func_0203b080(void);
void RTC_Init(void);
void RTC_GetTime(u32 *);
void MainLoop_Boot(void);
void MainLoop_Run(void);

#pragma thumb on

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline void RandInit(UnkRand_w13 *c, u64 seed)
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
    *(vu16 *)0x04000304 = (u16)((*(vu16 *)0x04000304 & 0xfffffdf1) | 0x20e);
    GX_Init();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    GX_DispOff();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    if (!IsMode2()) {
        VIB_Init();
    }
    GX_VBlankIntr(1);
    func_0203b080();
    {
        u16 old = *(vu16 *)0x04000208;
        *(vu16 *)0x04000208 = 1;
        (void)old;
    }
    RTC_Init();
    RTC_GetTime(t);
    seed = t[0] + t[1] + t[2];
    RandInit(&gRandom, seed);
    RandInit(&data_0211514c, seed);
    MainLoop_Boot();
    MainLoop_Run();
}

#pragma thumb reset
