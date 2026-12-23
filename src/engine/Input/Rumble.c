#include <nitro/types.h>
#include "engine/Input/Rumble.h"
#include "engine/Input/Pad.h"
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/ctrdg/ctrdg_vib.h"

typedef struct UnkStruct_02114f1c_02037304 UnkStruct_02114f1c_02037304;

struct UnkStruct_02114f1c_02037304 {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padc[0x3c - 0xc];
    s32 f3c;
};

#pragma thumb on

s32 Rumble_IsPakPresent(void) {
    s32 v0 = *(u16 *)DSSHARED(0x2fffc40);
    if (*(u16 *)DSSHARED(0x2fffc40) == 2) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    if (v0 == 0) {
        s32 t1 = ((s32 (*)())VIB_IsExistPulse)(v0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

static inline BOOL check_02037304(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void Rumble_Start(s32 n, s32 v, s32 a2, s32 a3)
{
    s32 i;
    if ((*(u8 * *)&gGameData)[0x11c] != 0 && (*(UnkStruct_02114f1c_02037304 *)sRumblePaused).f0 == 0) {
        (*(UnkStruct_02114f1c_02037304 *)sRumblePaused).f4 = n;
        (*(UnkStruct_02114f1c_02037304 *)sRumblePaused).f8 = a2;
        (*(UnkStruct_02114f1c_02037304 *)sRumblePaused).f3c = a3;
        for (i = 0; i < n; i++) {
            sRumblePulse.a[i] = v;
            sRumblePulse.b[i] = v;
        }
        if (!check_02037304()) {
            VIB_StartPulse((VIBPulseState *)&sRumblePulse);
        }
    }
}

void Rumble_PlayBoost(void) {
    Rumble_Start(1, 0xf, 0x12c, 0x14);
}

void Rumble_PlayHeavyHit(void) {
    Rumble_Start(4, 0xf, 0x96, 0xa);
}

void Rumble_PlayLightHit(void) {
    Rumble_Start(2, 0xf, 0x96, 8);
}

void Rumble_PlayDriftStart(void) {
    Rumble_Start(1, 7, 0x96, 4);
}

void Rumble_Stop(void) {
    s32 v0 = *(u16 *)DSSHARED(0x2fffc40);
    if (*(u16 *)DSSHARED(0x2fffc40) == 2) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    if (v0 == 0) {
        s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11c);
        s32 t2 = *(u32 *)((u8 *)&gGameData);
        if (t1 != 0) {
            ((s32 (*)())VIB_StopPulse)(t1, t2);
        }
    }
}

void Rumble_SetPaused(s32 p0) {
    if ((s32)p0 != *(u8 *)sRumblePaused) {
        if ((s32)p0 != 0) {
            s32 v0 = *(u16 *)DSSHARED(0x2fffc40);
            if (*(u16 *)DSSHARED(0x2fffc40) == 2) {
                v0 = 1;
            } else {
                v0 = 0;
            }
            if (v0 == 0) {
                s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11c);
                s32 t2 = *(u32 *)((u8 *)&gGameData);
                if (t1 != 0) {
                    ((s32 (*)())VIB_StopPulse)(t1, t2);
                }
            }
        }
        *(u8 *)sRumblePaused = p0;
    }
}

#pragma thumb reset

