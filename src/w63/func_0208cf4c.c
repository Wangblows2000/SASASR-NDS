#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBg_0208cf4c {
    u8 pad0[0x18];
    struct UnkBg_0208cf4c *f18;  /* 0x18 */
    void *f1c;                   /* 0x1c */
    u32 f20;                     /* 0x20 */
    u32 f24;                     /* 0x24 */
    void *f28;                   /* 0x28 */
    void *f2c;                   /* 0x2c */
} UnkBg_0208cf4c;

typedef struct {
    u8 obj[2][8];               /* 0x000 */
    u8 pad10[0x610 - 0x10];
    UnkBg_0208cf4c bg[2];       /* 0x610 */
    u8 pad670[0x67c - 0x670];
    u8 f67c[2];                 /* 0x67c */
} UnkStruct_021203a0;

typedef struct { u16 v; u16 pad; } UnkDim_0208cf4c;

extern UnkStruct_021203a0 *data_021203a0;
extern UnkDim_0208cf4c data_020fdee2[];
extern UnkDim_0208cf4c data_020fdee0[];
extern u16 data_020fdedc[];

void *func_0208d638(u32 size, u32 align);
void func_020c50c8(UnkBg_0208cf4c *e, void *buf, u32 w, u32 h, u32 a);
void *func_020cec28(void);
void *func_020cebfc(void);
void func_020c515c(void *dst, u32 w, u32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
void func_0208d278(UnkBg_0208cf4c *e, u32 v);
void *func_0208e360(u32 a, void *fn, void *arg, u32 b);
void func_0208d034(void);

UnkBg_0208cf4c *func_0208cf4c(s32 idx, u32 obj) {
    UnkBg_0208cf4c *e = &data_021203a0->bg[idx];
    u32 h = data_020fdee2[idx].v;
    u32 w = data_020fdee0[idx].v;
    void *dst;

    e->f28 = func_0208d638(w * h * 32, 0x20);
    if (idx == 1) {
        *(vu16 *)0x04001008 &= 0xffbf;
        *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | 0xc00);
    } else {
        *(vu16 *)0x04000008 &= 0xffbf;
        *(vu16 *)0x04000008 = (u16)((*(vu16 *)0x04000008 & 0x43) | 0xc00);
    }
    func_020c50c8(e, e->f28, w, h, 4);
    dst = data_021203a0->obj[obj];
    e->f18 = e;
    e->f1c = dst;
    e->f20 = 1;
    e->f24 = 1;
    if (idx == 1) {
        dst = func_020cec28();
    } else {
        dst = func_020cebfc();
    }
    func_020c515c(dst, w, h, 0, 0, 0x20, data_020fdedc[idx], 0xf);
    func_0208d278(e, 0);
    e->f2c = func_0208e360(1, func_0208d034, &data_021203a0->f67c[idx], 200);
    return e;
}

#pragma thumb reset
