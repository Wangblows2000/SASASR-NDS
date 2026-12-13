#include <nitro/types.h>

#pragma thumb on

typedef struct UnkP_020d404c {
    u8 pad0[0x32];
    u16 f32;          /* 0x032 */
    u16 f34;          /* 0x034 */
    u16 f36;          /* 0x036 */
    u8 pad38[0x500 - 0x38];
    u16 f500;         /* 0x500 */
    u16 f502;         /* 0x502 */
    u8 pad504[4];
    void *f508;       /* 0x508 */
    u8 pad50c[0x518 - 0x50c];
    u16 f518;         /* 0x518 */
    u16 f51a;         /* 0x51a */
    void *f51c;       /* 0x51c */
    u8 pad520[4];
    u16 f524;         /* 0x524 */
} UnkP_020d404c;

typedef struct UnkW_020d404c {
    u8 pad0[0x1318];
    u32 f1318;        /* 0x1318 */
    u8 pad131c[0x1340 - 0x131c];
    u8 f1340[0x14e4 - 0x1340];
    u32 f14e4;        /* 0x14e4 */
    u32 st[15];       /* 0x14e8 */
    u8 f1524;         /* 0x1524 */
    u8 f1525;
    s8 grp[15];       /* 0x1526 */
    u8 pad1535[0x1538 - 0x1535];
    u8 f1538[0x1754 - 0x1538];
    u8 f1754[0x1788 - 0x1754];
    u8 f1788[0x74c8 - 0x1788];
    u32 f74c8;        /* 0x74c8 */
} UnkW_020d404c;

typedef struct UnkCtx_020d404c {
    u32 f0;
    u32 f4;
    u32 f8;
    UnkP_020d404c *p;   /* 0x0c */
    UnkW_020d404c *w;   /* 0x10 */
} UnkCtx_020d404c;

extern UnkCtx_020d404c data_021295f0;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d5040(u32 val, void *dst, u32 len);
void func_020d5174(void *dst, u32 val, u32 len);
void func_020d128c(u32 x);
void func_020d4840(u16 x);
void func_020d485c(void *p);
void func_020d1418(void);
void func_020d3150(void);
void func_020d2bc4(void);
int func_020d3fbc(void);
u32 func_020d88b8(u32 a, u32 b);

int func_020d404c(u16 a0) {
    u32 x;
    u32 en;
    int i;
    int r;

    en = func_020d83fc();
    data_021295f0.p->f32 = a0;
    data_021295f0.f4 = ((u32)data_021295f0.w + 0x7d1f) & ~0x1f;
    x = data_021295f0.w->f14e4;
    func_020d5040(0, data_021295f0.w->f1340, 0x69c0);
    func_020d128c(x);
    data_021295f0.w->f1318 = data_021295f0.p->f500 - 6;
    func_020d4840(data_021295f0.p->f502);
    func_020d485c(data_021295f0.w->f1538);
    for (i = 0; i < 15; i++) {
        data_021295f0.w->st[i] = 0;
        data_021295f0.w->grp[i] = -1;
    }
    data_021295f0.w->f1524 = 0;
    func_020d5040(0, data_021295f0.w->f1788, 0x5d40);
    func_020d5174(data_021295f0.w->f1754, 0, 0x1e);
    data_021295f0.p->f524 = 1;
    data_021295f0.p->f51c = (void *)func_020d1418;
    data_021295f0.p->f508 = (void *)func_020d3150;
    data_021295f0.p->f34 = data_021295f0.p->f500;
    data_021295f0.p->f518 = (data_021295f0.p->f34 + 0x23) & ~0x1f;
    data_021295f0.p->f36 = data_021295f0.p->f502;
    data_021295f0.p->f51a = (((data_021295f0.p->f36 + 0xe) * 0xf + 0x29) & ~0x1f) * 2;
    func_020d2bc4();
    r = func_020d3fbc();
    func_020d8410(en);
    data_021295f0.w->f74c8 = func_020d88b8(0xf, 1);
    return r;
}

#pragma thumb reset
