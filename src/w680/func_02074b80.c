#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;      /* 0x00 */
    u64 key;     /* 0x08 */
    u16 f10;     /* 0x10 */
    u16 f12;     /* 0x12 */
} W60Key_02074b80;

void func_02073dec(W60Key_02074b80 *o);
void func_020d89f8(void);
s32 func_020d8a80(void *date);
s32 func_020d8af0(void *time);
s64 func_020d8f7c(void *date, void *time);
BOOL func_020d7d8c(void);
u64 func_020d7dd8(void);
void func_020d8564(u8 *mac);
u64 func_020748c4(u32 a, u32 b, u8 c, u32 d);

typedef struct {
    u32 x;
    u32 mul;
    u32 add;
} W60Rand_02074b80;

static inline void InitRand_02074b80(W60Rand_02074b80 *r, u32 seed) {
    r->x = seed;
    r->mul = 0x5d588b65;
    r->add = 0x269ec3;
}

static inline u16 Rand_02074b80(W60Rand_02074b80 *r, u16 max) {
    r->x = r->mul * r->x + r->add;
    if (max == 0) {
        return r->x >> 16;
    }
    return ((r->x >> 16) * max) >> 16;
}

BOOL func_02074b80(W60Key_02074b80 *o) {
    u32 date[4];
    u32 time[3];
    BOOL ret = FALSE;
    u8 mac[6] = {0};
    u8 flag;
    u32 lo;
    u32 seed;
    W60Rand_02074b80 rng;

    func_02073dec(o);
    func_020d89f8();
    if (func_020d8a80(date) != 0) {
        return ret;
    }
    if (func_020d8af0(time) != 0) {
        return ret;
    }
    {
        s64 t = func_020d8f7c(date, time);
        seed = (u32)t;
        if (t < 0) {
            return ret;
        }
    }
    if (func_020d7d8c()) {
        seed += (u32)func_020d7dd8;
    }
    func_020d8564(mac);
    flag = (((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x0009bf) ? 1 : 0;
    lo = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    InitRand_02074b80(&rng, seed);
    o->f10 = Rand_02074b80(&rng, 1000);
    o->key = 0;
    while (o->key == 0) {
        Rand_02074b80(&rng, 0);
        while (rng.x == 0 || o->f12 == (u16)rng.x) {
            Rand_02074b80(&rng, 0);
        }
        o->f12 = rng.x;
        o->key = func_020748c4(*(volatile u16 *)&o->f12, lo, flag, 0);
    }
    return TRUE;
}

#pragma thumb reset
