#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[4];
} UnkB4_02094058;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    UnkB4_02094058 f14;
} UnkEnt_02094058;

typedef struct {
    s32 n;
    u32 e[1][6];
} UnkArg_02094058;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u16 fc;
    u16 fe;
    u8 pad10[6];
    u8 f16;
    u8 f17;
    u8 pad18[0xc];
    u8 f24[4];
} UnkDesc_02094058;

u8 *func_020996c0(void);
BOOL func_02099df4(void);
void func_02099784(void *);
void func_020d5174(void *, s32, u32);
s32 func_02099778(void);
void func_020996cc(u32);
void func_02097410(u32, u32);
u32 func_02097ce8(u32);
s32 func_0208f65c(s32);
void func_020977dc(void);
u64 func_020d7dd8(void);
void func_02099ac8(void);
void func_02096960(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))
#define F64(o) (*(u64 *)(func_020996c0() + (o)))

static inline void func_02094058_fill(UnkDesc_02094058 *d, u32 *e) {
    u8 *src;
    u8 *dst;
    func_020d5174(d, 0, sizeof(*d));
    d->f16 = e[0];
    d->f17 = e[0] >> 16;
    d->f0 = e[1];
    d->f4 = e[2];
    d->f8 = e[3];
    d->fc = e[4] >> 16;
    d->fe = e[4];
    dst = d->f24;
    src = (u8 *)&e[5];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_02094058(u32 a0, s32 a1, UnkArg_02094058 *a2) {
    switch (a1) {
    case 2:
        if (F32(0x61c) == 1) {
            s32 t;
            u32 v;
            if (a2->n == 1) {
                F32(0x680) = 0;
                F32(0x57c) = 0;
                v = a2->e[0][0];
                F32(0x7c8) = v;
                if (func_02099df4()) {
                    func_02099784(func_020996c0() + 0x554);
                }
            } else {
                UnkDesc_02094058 d;
                func_02094058_fill(&d, a2->e[0]);
                *(UnkDesc_02094058 *)(func_020996c0() + 0x57c) = d;
                v = *(u32 *)((u8 *)a2 + 0x1c);
                F32(0x7c8) = v;
                F32(0x680) = d.f0;
            }
            if (func_02099778() == 1) {
                t = 90000;
            } else {
                t = func_02099778() * 12000;
            }
            *(s64 *)(func_020996c0() + 0x670) = t;
            F8(0x62e) = 0;
            func_020996cc(8);
            func_02097410(a0, 3);
        }
        break;
    case 3:
        if (F32(0x61c) == 0x13) {
            u64 t;
            u8 *b = (u8 *)a2;
            u16 v = b[0] | (b[1] << 8);
            F32(0x650) |= 1 << a0;
            if (v > F16(0x630)) {
                F16(0x630) = v;
            }
            if (func_02097ce8(0) == F32(0x650)) {
                F32(0x7c8) = func_0208f65c(-2) + 1;
                func_020977dc();
                F8(0x62c) = 0;
                t = func_020d7dd8();
                F64(0x658) = t;
            }
        } else {
            func_02097410(a0, 4);
        }
        break;
    case 4:
        if (F32(0x61c) == 8) {
            u32 v;
            s32 n = a2->n;
            if (n != 0) {
                s32 i = 0;
                if (n > 0) do {
                    UnkDesc_02094058 d;
                    s32 last = n - 1;
                    u32 *e = &((u32 *)a2 + 1)[(u32)((last - i) * 6)];
                    func_02094058_fill(&d, e);
                    func_02099784(&d);
                } while (++i < n);
                v = ((u32 *)a2 + 1)[(u32)(n * 6)];
                F32(0x7c8) = v;
                func_02099784(func_020996c0() + 0x554);
                func_02099ac8();
            } else {
                v = a2->e[0][0];
                F32(0x7c8) = v;
            }
            func_02096960(3);
        }
        break;
    }
}

#pragma thumb reset
