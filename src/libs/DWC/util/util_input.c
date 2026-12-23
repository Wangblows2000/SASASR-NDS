#include <nitro/types.h>
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSDK/spi/tp.h"

typedef struct UnkStruct_021203a8_DWCUtilInput_Init UnkStruct_021203a8_DWCUtilInput_Init;
typedef struct UnkStruct_021203a8_DWCUtilInput_UpdateKeys UnkStruct_021203a8_DWCUtilInput_UpdateKeys;
typedef struct UnkStruct_021203a8_DWCUtilInput_UpdateLid UnkStruct_021203a8_DWCUtilInput_UpdateLid;
typedef struct UnkStruct_021203a8_DWCUtilInput_UpdateTouch UnkStruct_021203a8_DWCUtilInput_UpdateTouch;

struct UnkStruct_021203a8_DWCUtilInput_Init {
    u32 f0;
    void *f4;
};

struct UnkStruct_021203a8_DWCUtilInput_UpdateKeys {
    u32 f0;
    DWCUtilInputState *pad;
};

struct UnkStruct_021203a8_DWCUtilInput_UpdateLid {
    u8 closed;
};

struct UnkStruct_021203a8_DWCUtilInput_UpdateTouch {
    u8 f0;
    u8 cnt;
    u8 pad[2];
    DWCUtilInputState *st;
};

#pragma thumb on

void DWCUtilInput_Init(void) {
    TPCalibrateParam buf;
    (*(UnkStruct_021203a8_DWCUtilInput_Init *)sInput_util_input).f4 = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(0x3a, 4);
    if (!TP_GetUserInfo(&buf)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&buf);
    TP_RequestAutoSamplingStartAsync(0, 4, (*(UnkStruct_021203a8_DWCUtilInput_Init *)sInput_util_input).f4, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2)) {
        OS_Terminate();
    }
    DWCUtilInput_Update();
}

void DWCUtilInput_Shutdown(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(4);
    } while (TP_CheckError(4));
    DWCUtilHeap_FreeAndClear((u8 *)&data_021203ac);
}

void DWCUtilInput_Update(void) {
    DWCUtilInput_UpdateKeys();
    DWCUtilInput_UpdateTouch();
}

void DWCUtilInput_UpdateKeys(void) {
    DWCUtilInputState *pad = (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad;
    u16 raw = ((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff;
    s32 noDown = ~((raw & 0x40) << 1);   /* up held: drop down */
    s32 noRight = ~((raw & 0x20) >> 1);  /* left held: drop right */
    u16 keys = raw & noDown & noRight;
    s32 i;

    pad->keysPressed = (pad->keysHeld ^ keys) & keys;
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysReleased = pad->keysHeld & (keys ^ pad->keysHeld);
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysHeld = keys;
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysRepeated = (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysPressed;
    for (i = 0; i < 14; i++) {
        u16 bit = 1 << i;
        if (!(keys & bit)) {
            data_021203b0[i] = 0;
        } else {
            u8 c;
            data_021203b0[i]++;
            c = *(volatile u8 *)&data_021203b0[i];
            if (c == 0x28) {
                (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysRepeated |= bit;
            } else if (c == 0x2f) {
                (*(UnkStruct_021203a8_DWCUtilInput_UpdateKeys *)sInput_util_input).pad->keysRepeated |= bit;
                data_021203b0[i] = 0x28;
            }
        }
    }
}

void DWCUtilInput_UpdateTouch(void) {
    TPData tp;
    BOOL prev;
    s32 i;
    u8 touched;
    s32 idx;
    DWCUtilInputState *st;
    u8 c;

    prev = (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouched ? 1 : 0;
    touched = 0;
    idx = TP_GetLatestIndexInAuto();
    st = (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st;
    st->previousPoint.x = st->point.x;
    st->previousPoint.y = st->point.y;
    for (i = 0; i < 4; i++, idx = FX_ModS32(idx + 4, 5)) {
        if ((*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->samples[idx].touch == 1 && (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->samples[idx].validity == 0) {
            touched = 1;
            TP_GetCalibratedPoint(&tp, &(*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->samples[idx]);
            DWCUtilRect_SetPoint(tp.x, tp.y, (u8 *)&(*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->point.x);
            break;
        }
    }
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchPressed = (u8)(touched & (touched ^ prev));
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchReleased = (u8)((touched ^ prev) & prev);
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouched = touched;
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchRepeated = (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchPressed;
    if (!touched) {
        (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).cnt = 0;
        return;
    }
    (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).cnt++;
    c = *(volatile u8 *)&(*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).cnt;
    if (c == 40) {
        (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchRepeated = 1;
    } else if (c == 47) {
        (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).st->isTouchRepeated = 1;
        (*(UnkStruct_021203a8_DWCUtilInput_UpdateTouch *)sInput_util_input).cnt = 40;
    }
}

s32 DWCUtilInput_IsKeyPressed(s32 p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    if ((s32)p0 == (*(u16 *)((u8 *)*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x32) & (s32)p0)) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsKeyRepeated(s32 p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    if ((s32)p0 == (*(u16 *)((u8 *)*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x34) & (s32)p0)) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsKeyReleased(s32 p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    if ((s32)p0 == (*(u16 *)((u8 *)*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x36) & (s32)p0)) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsTouchHeld(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1f) >> 0x1f) == 0) {
        return 0;
    }
    s32 t1 = *(u16 *)((u8 *)t0 + 0x28);
    if ((u32)*(u16 *)p0 > (u32)t1) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x4) < (u32)t1) {
        return 0;
    }
    s32 t2 = *(u16 *)((u8 *)t0 + 0x2a);
    if ((u32)*(u16 *)((u8 *)p0 + 0x2) > (u32)t2) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x6) >= (u32)t2) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsTouchPressed(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1e) >> 0x1f) == 0) {
        return 0;
    }
    s32 t1 = *(u16 *)((u8 *)t0 + 0x28);
    if ((u32)*(u16 *)p0 > (u32)t1) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x4) < (u32)t1) {
        return 0;
    }
    s32 t2 = *(u16 *)((u8 *)t0 + 0x2a);
    if ((u32)*(u16 *)((u8 *)p0 + 0x2) > (u32)t2) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x6) >= (u32)t2) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsTouchRepeated(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1d) >> 0x1f) == 0) {
        return 0;
    }
    s32 t1 = *(u16 *)((u8 *)t0 + 0x28);
    if ((u32)*(u16 *)p0 > (u32)t1) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x4) < (u32)t1) {
        return 0;
    }
    s32 t2 = *(u16 *)((u8 *)t0 + 0x2a);
    if ((u32)*(u16 *)((u8 *)p0 + 0x2) > (u32)t2) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x6) >= (u32)t2) {
        return 1;
    }
    return 0;
}

s32 DWCUtilInput_IsTouchReleased(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1c) >> 0x1f) == 0) {
        return 0;
    }
    s32 t1 = *(u16 *)((u8 *)t0 + 0x28);
    if ((u32)*(u16 *)p0 > (u32)t1) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x4) < (u32)t1) {
        return 0;
    }
    s32 t2 = *(u16 *)((u8 *)t0 + 0x2a);
    if ((u32)*(u16 *)((u8 *)p0 + 0x2) > (u32)t2) {
        return 0;
    }
    if ((u32)*(u16 *)((u8 *)p0 + 0x6) >= (u32)t2) {
        return 1;
    }
    return 0;
}

BOOL DWCUtilInput_IsTouchPressedPosSize(const UnkRect_0208db08 *r) {
    Rect16 b;
    if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
        return FALSE;
    }
    b.left = r->x;
    b.top = r->y;
    b.right = r->x + r->w;
    b.bottom = r->y + r->h;
    return DWCUtilInput_IsTouchPressed((u8 *)&b);
}

s32 DWCUtilInput_GetTouchPoint(u8 *p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)sInput_util_input + 0x4);
    if (((u32)(*(u8 *)(*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x38) << 0x1f) >> 0x1f) == 0) {
        *(u16 *)p0 = *(u16 *)((u8 *)t0 + 0x2c);
        *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)t0 + 0x2e);
        return 0;
    }
    *(u16 *)p0 = *(u16 *)((u8 *)t0 + 0x28);
    *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)t0 + 0x2a);
    return 1;
}

void DWCUtilInput_UpdateLid(void) {
    if ((*(UnkStruct_021203a8_DWCUtilInput_UpdateLid *)sInput_util_input).closed) {
        if (!((*(vu16 *)0x02ffffa8 & 0x8000) >> 15)) {
            if (PM_SetLCDPower(1)) {
                OS_WaitVBlankIntr();
                GX_DispOn();
                *(vu32 *)0x04001000 |= 1 << 16;
                OS_WaitVBlankIntr();
                (*(UnkStruct_021203a8_DWCUtilInput_UpdateLid *)sInput_util_input).closed = 0;
            }
        }
    } else {
        if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
            OS_WaitVBlankIntr();
            GX_DispOff();
            *(vu32 *)0x04001000 &= 0xfffeffff;
            OS_WaitVBlankIntr();
            if (PM_SetLCDPower(0)) {
                (*(UnkStruct_021203a8_DWCUtilInput_UpdateLid *)sInput_util_input).closed = 1;
            }
        }
    }
}

#pragma thumb reset

