#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 v[4];
} UnkTab_020fded8;

typedef struct {
    void *task;     /* 0x0 */
    s16 count;      /* 0x4 */
    u16 duration;   /* 0x6 */
    u8 dir;         /* 0x8 */
    u8 active;      /* 0x9 */
    u8 pada[2];
} UnkFade_0212039c;

extern const UnkTab_020fded8 kStartLevels_util_fade;
extern UnkFade_0212039c *sFades_util_fade;
extern void G2x_SetBlendBrightness_(vu16 *reg, s32 plane, s32 v);
extern void *DWCUtilTask_Add(s32 a, void (*fn)(void *, UnkFade_0212039c *), void *arg, s32 prio);
extern void DWCUtilFade_Task(void *task, UnkFade_0212039c *f);

BOOL DWCUtilFade_Start(s32 dir, s32 screen, s32 plane, u16 duration) {
    UnkTab_020fded8 tab = kStartLevels_util_fade;
    UnkFade_0212039c *f;
    if (screen == 1) {
        f = &sFades_util_fade[0];
    } else {
        f = &sFades_util_fade[1];
    }
    if (f->active) {
        return FALSE;
    }
    if (screen == 1) {
        G2x_SetBlendBrightness_((vu16 *)0x04001050, plane, tab.v[dir]);
    } else {
        G2x_SetBlendBrightness_((vu16 *)0x04000050, plane, tab.v[dir]);
    }
    f->task = DWCUtilTask_Add(1, DWCUtilFade_Task, f, 0xc8);
    f->count = 0;
    f->dir = dir;
    f->duration = duration;
    f->active = 1;
    return TRUE;
}

#pragma thumb reset
