#include <nitro/types.h>
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_g2.h"

#pragma thumb on

void DWCUtilFade_Init(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x18, 4);
    *(u32 *)sFades_util_fade = t0;
    G2x_SetBlendBrightness_((u8 *)0x4000050, 0x3f, 0x10);
    G2x_SetBlendBrightness_((u8 *)0x4001050, 0x3f, 0x10);
}

void DWCUtilFade_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sFades_util_fade);
}

s32 DWCUtilFade_IsActive(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 1) {
        v0 = *(u32 *)sFades_util_fade;
    } else {
        v0 = (*(u32 *)sFades_util_fade + 0xc);
    }
    return *(u8 *)((u8 *)v0 + 0x9);
}

BOOL DWCUtilFade_Start(s32 dir, s32 screen, s32 plane, u16 duration) {
    UnkTab_020fded8 tab = kStartLevels_util_fade;
    DWCUtilFade *f;
    if (screen == 1) {
        f = &(*(DWCUtilFade * *)sFades_util_fade)[0];
    } else {
        f = &(*(DWCUtilFade * *)sFades_util_fade)[1];
    }
    if (f->isActive) {
        return FALSE;
    }
    if (screen == 1) {
        G2x_SetBlendBrightness_((u8 *)0x04001050, plane, tab.v[dir]);
    } else {
        G2x_SetBlendBrightness_((u8 *)0x04000050, plane, tab.v[dir]);
    }
    f->task = ((void * (*)(s32, void (*)(void *, DWCUtilFade *), void *, s32))DWCUtilTask_Add)(1, DWCUtilFade_Task, f, 0xc8);
    f->frame = 0;
    f->mode = dir;
    f->duration = duration;
    f->isActive = 1;
    return TRUE;
}

void DWCUtilFade_Task(void *task, DWCUtilFade *f) {
    UnkTabU_0208cca0 flags = kFlags_util_fade;
    UnkTabS_0208cca0 last = kEndLevels_util_fade;
    s32 v;
    u8 fl;
    f->frame++;
    v = FX_DivS32(f->frame << 4, f->duration);
    fl = flags.v[f->mode];
    if (fl & 1) {
        v = 16 - v;
    }
    if (fl & 0x10) {
        v = -v;
    }
    G2x_ChangeBlendBrightness_((u8 *)(f == (*(DWCUtilFade * *)sFades_util_fade) ? (vu16 *)0x04001050 : (vu16 *)0x04000050), v);
    if (f->frame >= f->duration) {
        if (f == (*(DWCUtilFade * *)sFades_util_fade)) {
            G2x_ChangeBlendBrightness_((u8 *)0x04001050, last.v[f->mode]);
        } else {
            G2x_ChangeBlendBrightness_((u8 *)0x04000050, last.v[f->mode]);
        }
        f->isActive = 0;
        DWCUtilTask_DeleteLater(1, (s32)task);
    }
}

s32 DWCUtilFade_StartTimer(s32 p0) {
    s32 t0 = *(u32 *)sFades_util_fade;
    if (*(u8 *)((u8 *)*(u32 *)sFades_util_fade + 0x9) != 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())DWCUtilTask_Add)(1, (u32)DWCUtilFade_TimerTask, t0, 0xc8);
    *(u32 *)t0 = t1;
    *(u16 *)((u8 *)t0 + 0x4) = 0;
    *(u16 *)((u8 *)t0 + 0x6) = p0;
    *(u8 *)((u8 *)t0 + 0x9) = 1;
    return 1;
}

void DWCUtilFade_TimerTask(s32 p0, u8 *p1) {
    *(u16 *)((u8 *)p1 + 0x4) = (*(s16 *)((u8 *)p1 + 4) + 0x1);
    s32 t0 = *(s16 *)((u8 *)p1 + 4);
    if (t0 >= *(u16 *)((u8 *)p1 + 0x6)) {
        *(u8 *)((u8 *)p1 + 0x9) = 0;
        ((s32 (*)())DWCUtilTask_DeleteLater)(1, p0, p0, t0);
    }
}

#pragma thumb reset

