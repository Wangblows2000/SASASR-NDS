#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[4];
} UnkTabU_0208cca0;

typedef struct {
    s8 v[4];
} UnkTabS_0208cca0;

typedef struct {
    void *task;     /* 0x0 */
    s16 count;      /* 0x4 */
    u16 duration;   /* 0x6 */
    u8 dir;         /* 0x8 */
    u8 active;      /* 0x9 */
    u8 pada[2];
} UnkFade_0212039c;

extern const UnkTabU_0208cca0 kFlags_util_fade;
extern const UnkTabS_0208cca0 kEndLevels_util_fade;
extern UnkFade_0212039c *sFades_util_fade;
extern s32 FX_DivS32(s32 a, s32 b);
extern void G2x_ChangeBlendBrightness_(vu16 *reg, s32 v);
extern void DWCUtilTask_DeleteLater(s32 a, void *task);

void DWCUtilFade_Task(void *task, UnkFade_0212039c *f) {
    UnkTabU_0208cca0 flags = kFlags_util_fade;
    UnkTabS_0208cca0 last = kEndLevels_util_fade;
    s32 v;
    u8 fl;
    f->count++;
    v = FX_DivS32(f->count << 4, f->duration);
    fl = flags.v[f->dir];
    if (fl & 1) {
        v = 16 - v;
    }
    if (fl & 0x10) {
        v = -v;
    }
    G2x_ChangeBlendBrightness_(f == sFades_util_fade ? (vu16 *)0x04001050 : (vu16 *)0x04000050, v);
    if (f->count >= f->duration) {
        if (f == sFades_util_fade) {
            G2x_ChangeBlendBrightness_((vu16 *)0x04001050, last.v[f->dir]);
        } else {
            G2x_ChangeBlendBrightness_((vu16 *)0x04000050, last.v[f->dir]);
        }
        f->active = 0;
        DWCUtilTask_DeleteLater(1, task);
    }
}

#pragma thumb reset
