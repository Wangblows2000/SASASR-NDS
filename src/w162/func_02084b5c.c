#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 *f18[5];    /* 0x18 */
    u32 *f2c;       /* 0x2c */
    u32 *f30;       /* 0x30 */
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;
extern u8 data_020fdac7[][3];
s32 func_02084ff4(s32 a);
void func_0208ca74(s32 a, s32 b, u32 *c);

static inline void SetX(u32 *p, u32 lo, u32 hi) { *p = (*p & 0xfe00ff00) | (lo & 0xff) | ((hi << 23) >> 7); }

void func_02084b5c(s32 a, s32 b, s32 idx) {
    u16 tab[5];
    u32 **e;
    tab[0] = 0xcc;
    tab[1] = 0xc0;
    tab[2] = 0xc0;
    tab[3] = 0x8f;
    tab[4] = 0x8f;
    e = &data_0212030c.f8->f18[idx];
    if ((u32)(a - 1) <= 1) {
        if (func_02084ff4(idx) == 2) {
            e = &data_0212030c.f8->f2c;
        } else {
            e = &data_0212030c.f8->f30;
        }
    }
    if (data_020fdac7[a][b] != 0) {
        func_0208ca74(0, data_020fdac7[a][b], *e);
        SetX(*e, 0, tab[a]);
        *(u16 *)((u8 *)*e + 4) = (*(u16 *)((u8 *)*e + 4) & 0xfffff3ff) | 0xc00;
    } else {
        SetX(*e, 0, 0x100);
    }
}

#pragma thumb reset
