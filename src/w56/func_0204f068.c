#include <nitro/types.h>

typedef struct {
    u32 f0;
    u8 f4[0x16];
    u16 f1a;
    s32 f1c;
} UnkQ_0204f068;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    UnkQ_0204f068 *f18;
} UnkP_0204f068;

typedef struct {
    s32 f0;
    u8 pad4[0xb];
    char f0f[0xb];
    char f1a[0x12];
    u32 f2c;
    u8 f30;
    u8 pad31[3];
    u32 f34;
    u32 f38;
    u32 f3c;
} UnkEnt_0204f068;

extern const char data_02108474[];
extern const char data_021086a4[];
extern const char data_021086a8[];
void func_0204dcf4(UnkEnt_0204f068 *, u32);
s32 func_020d680c(char *dst, const char *fmt, ...);
u32 func_020d0c5c(void *, u32);
u32 func_02055fa8(void *);

#pragma thumb on
void func_0204f068(u8 *o, s32 idx, UnkP_0204f068 *p, u32 val) {
    UnkEnt_0204f068 *e;
    UnkEnt_0204f068 *base;
    UnkQ_0204f068 *q;
    u32 t;
    u32 crc;
    char *name;

    if (*(s32 *)(o + 0x1300) == 0) {
        base = (UnkEnt_0204f068 *)o;
    } else if (*(s32 *)(o + 0x1300) == 1) {
        base = (UnkEnt_0204f068 *)(o + 0x180);
    } else if (*(s32 *)(o + 0x1300) == 2) {
        base = (UnkEnt_0204f068 *)(o + 0x1180);
    } else {
        base = NULL;
    }
    e = &base[idx];
    e->f3c = val;
    func_0204dcf4(e, val & 0x7fffffff);
    e->f2c = p->f4;
    e->f38 = p->f8;
    t = p->f8;
    func_020d680c(e->f1a, data_02108474, t / 3600, t / 60 - t / 3600 * 60, (t % 60) * 100 / 60);
    e->f34 = p->f10;
    q = p->f18;
    crc = func_020d0c5c(q->f4, 0x1c);
    name = e->f0f;
    if (q->f0 != crc) {
        func_020d680c(name, data_021086a4, p->f4);
        e->f0 = 0;
        e->f30 = 0;
        return;
    }
    q->f1a = 0;
    func_020d680c(name, data_021086a8, func_02055fa8(q->f4));
    if (q->f1c < 0x14) {
        e->f0 = q->f1c;
    }
    e->f30 = 1;
    (o + 0x1334)[*(s32 *)(o + 0x1300)]++;
}
#pragma thumb reset
