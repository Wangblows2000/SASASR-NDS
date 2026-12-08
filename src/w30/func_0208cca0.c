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

extern const UnkTabU_0208cca0 data_020fded4;
extern const UnkTabS_0208cca0 data_020fded0;
extern UnkFade_0212039c *data_0212039c;
extern s32 func_020cda5c(s32 a, s32 b);
extern void func_020ce560(vu16 *reg, s32 v);
extern void func_0208e3c8(s32 a, void *task);

void func_0208cca0(void *task, UnkFade_0212039c *f) {
    UnkTabU_0208cca0 flags = data_020fded4;
    UnkTabS_0208cca0 last = data_020fded0;
    s32 v;
    u8 fl;
    f->count++;
    v = func_020cda5c(f->count << 4, f->duration);
    fl = flags.v[f->dir];
    if (fl & 1) {
        v = 16 - v;
    }
    if (fl & 0x10) {
        v = -v;
    }
    func_020ce560(f == data_0212039c ? (vu16 *)0x04001050 : (vu16 *)0x04000050, v);
    if (f->count >= f->duration) {
        if (f == data_0212039c) {
            func_020ce560((vu16 *)0x04001050, last.v[f->dir]);
        } else {
            func_020ce560((vu16 *)0x04000050, last.v[f->dir]);
        }
        f->active = 0;
        func_0208e3c8(1, task);
    }
}

#pragma thumb reset
