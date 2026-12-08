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

extern const UnkTab_020fded8 data_020fded8;
extern UnkFade_0212039c *data_0212039c;
extern void func_020ce510(vu16 *reg, s32 plane, s32 v);
extern void *func_0208e360(s32 a, void (*fn)(void *, UnkFade_0212039c *), void *arg, s32 prio);
extern void func_0208cca0(void *task, UnkFade_0212039c *f);

BOOL func_0208cc24(s32 dir, s32 screen, s32 plane, u16 duration) {
    UnkTab_020fded8 tab = data_020fded8;
    UnkFade_0212039c *f;
    if (screen == 1) {
        f = &data_0212039c[0];
    } else {
        f = &data_0212039c[1];
    }
    if (f->active) {
        return FALSE;
    }
    if (screen == 1) {
        func_020ce510((vu16 *)0x04001050, plane, tab.v[dir]);
    } else {
        func_020ce510((vu16 *)0x04000050, plane, tab.v[dir]);
    }
    f->task = func_0208e360(1, func_0208cca0, f, 0xc8);
    f->count = 0;
    f->dir = dir;
    f->duration = duration;
    f->active = 1;
    return TRUE;
}

#pragma thumb reset
