#include <nitro/types.h>
#include "engine/Input/Pad.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Input/Rumble.h"
#include "game/Audio/AudioManager.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Save/SaveCard.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSDK/spi/tp.h"

typedef struct TPData_020371b4 TPData_020371b4;

struct TPData_020371b4 {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
};

#pragma thumb on
static inline BOOL open_02036e08(UnkStruct_02036e08 *o)
{
    TPCalibrateParam t;
    if (o->f38 != 0) {
        return TRUE;
    }
    if (o->f3a == 0) {
        return FALSE;
    }
    if (o->f39 != 0) {
        o->f38 = TRUE;
        return TRUE;
    }
    TP_Init();
    if (!TP_GetUserInfo(&t)) {
        o->f3a = FALSE;
        return FALSE;
    }
    TP_SetCalibrateParam(&t);
    o->f38 = TRUE;
    return TRUE;
}

UnkStruct_02036e08 *Pad_ctor(UnkStruct_02036e08 *o, BOOL open)
{
    u32 *p = o->data;
    do {
        *p++ = 0;
    } while (p < (u32 *)&o->f38);
    o->f38 = 0;
    o->f39 = 0;
    o->f3a = 1;
    o->f3c = -1;
    o->f40 = -1;
    o->f44 = 0;
    o->f48 = 0;
    o->f50 = 0;
    if (open) {
        open_02036e08(o);
    }
    o->f4d = 0;
    return o;
}

void Pad_UpdateLid(Pad *p) {
    BOOL r = FALSE;
    if ((*(vu16 *)DSSHARED(0x02ffffa8) & 0x8000) >> 15) {
        if (p->lidClosedOnline == 0) {
            p->soundWasMuted = 0;
            p->rumbleWasPaused = 0;
            if (((BOOL (*)(void *))SaveCard_IsBusy)((*(void * *)&gSaveCard)) != 0 || p->sleepDisabled != 0) return;
            if ((*(void * *)&gAudioManager) != 0) AudioManager_Pause((*(void * *)&gAudioManager));
            if (NetManager_GetLinkState((*(void * *)data_027e018c)) == 0) {
                PM_GoSleepMode(0xc, 0, 0);
                r = TRUE;
            } else {
                PM_SetLCDPower(0);
                p->lidClosedOnline = 1;
                p->soundWasMuted = ((u8 (*)(void *))AudioManager_IsMuted)((*(void * *)&gAudioManager));
                p->rumbleWasPaused = (*(u8 *)sRumblePaused);
                Rumble_SetPaused(1);
                if (p->soundWasMuted == 0) ((void (*)(void *))AudioManager_Mute)((*(void * *)&gAudioManager));
            }
        }
    } else if (p->lidClosedOnline != 0) {
        r = TRUE;
        if (PM_GetLCDPower() == 0) {
            if (PM_SetLCDPower(r) == 0) {
                do {
                    OS_WaitVBlankIntr();
                } while (PM_SetLCDPower(1) == 0);
            }
            GX_DispOn();
            if ((*(void * *)&gAudioManager) != 0 && p->soundWasMuted == 0) ((void (*)(void *))AudioManager_Unmute)((*(void * *)&gAudioManager));
            if (p->rumbleWasPaused == 0) Rumble_SetPaused(0);
        }
        p->lidClosedOnline = 0;
    }
    if (r && (*(void * *)&gAudioManager) != 0) {
        if (gRace != 0) {
            if (gRace->paused == 0) AudioManager_Resume((*(void * *)&gAudioManager));
        } else {
            AudioManager_Resume((*(void * *)&gAudioManager));
        }
    }
}

u16 Pad_Update(Pad *p)
{
    u16 keys;

    Pad_UpdateTouch(p);
    p->frames++;
    keys = (u16)(((*(vu16 *)DSREG(0x04000130) | *(vu16 *)DSSHARED(0x02ffffa8)) ^ 0x2fff) & 0x2fff);
    keys = (u16)(keys & ~((keys & 0x40) << 1) & ~((keys & 0x20) >> 1));
    if (p->lidClosedOnline) {
        keys = 0;
    }
    p->a = (keys & 0x1) ? p->a + 1 : 0;
    p->b = (keys & 0x2) ? p->b + 1 : 0;
    p->r = (keys & 0x400) ? p->r + 1 : 0;
    p->l = (keys & 0x800) ? p->l + 1 : 0;
    p->start = (keys & 0x8) ? p->start + 1 : 0;
    p->select = (keys & 0x4) ? p->select + 1 : 0;
    p->x = (keys & 0x200) ? p->x + 1 : 0;
    p->y = (keys & 0x100) ? p->y + 1 : 0;
    p->left = (keys & 0x20) ? p->left + 1 : 0;
    p->right = (keys & 0x10) ? p->right + 1 : 0;
    p->up = (keys & 0x40) ? p->up + 1 : 0;
    p->down = (keys & 0x80) ? p->down + 1 : 0;
    p->debugButton = (keys & 0x2000) ? p->debugButton + 1 : 0;
    Pad_UpdateLid(p);
    return keys;
}

BOOL Pad_EnableTouch(Pad *o)
{
    TPCalibrateParam t;
    if (o->touchEnabled != 0) {
        return TRUE;
    }
    if (o->touchAvailable == 0) {
        return FALSE;
    }
    if (o->skipTouchInit != 0) {
        o->touchEnabled = TRUE;
        return TRUE;
    }
    TP_Init();
    if (!TP_GetUserInfo(&t)) {
        o->touchAvailable = FALSE;
        return FALSE;
    }
    TP_SetCalibrateParam(&t);
    o->touchEnabled = TRUE;
    return TRUE;
}

void Pad_DisableTouch(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x38) != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x44);
        if (t0 != 0) {
            ((s32 (*)())TP_WaitAllBusy)(t0);
            *(u8 *)((u8 *)p0 + 0x44) = 0;
        }
        *(u32 *)((u8 *)p0 + 0x3c) = -1;
        *(u32 *)((u8 *)p0 + 0x40) = -1;
        *(u8 *)((u8 *)p0 + 0x4c) = 0;
        *(u8 *)((u8 *)p0 + 0x4c) = 0;
        *(u8 *)((u8 *)p0 + 0x38) = 0;
    }
}

static inline BOOL IsTouching(Pad *p)
{
    if (((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->touchY >= 0 && p->touchX >= 0) {
        return TRUE;
    }
    return FALSE;
}

void Pad_UpdateTouch(Pad *p)
{
    BOOL was;
    BOOL now;
    TPData_020371b4 tp;

    was = IsTouching(p);
    p->touchJustPressed = 0;
    p->touchY = p->touchX = -1;
    if (p->touchEnabled && TP_CheckBusy(1) == 0) {
        if (p->isSampling) {
            TP_GetCalibratedResult((u8 *)&tp);
            switch (tp.validity) {
            case 0:
                p->touchX = tp.x;
                p->touchY = tp.y;
                break;
            case 1:
                p->touchY = tp.y;
                break;
            case 2:
                p->touchX = tp.x;
                break;
            case 3:
                break;
            }
        }
        now = !was;
        if (now) {
            now = IsTouching(p);
        }
        p->touchJustPressed = now;
        TP_RequestSamplingAsync();
        p->isSampling = 1;
        if (p->lidClosedOnline) {
            p->touchJustPressed = 0;
            p->touchY = p->touchX = -1;
        }
    }
}

BOOL Pad_IsBJustPressed(Pad *o)
{
    BOOL r;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
        r = FALSE;
    } else {
        r = FALSE;
        goto end;
    }
    if (o->b == 1) {
        r = TRUE;
    }
end:
    return r;
}
#pragma thumb reset

