#include <nitro/types.h>

#pragma thumb on

typedef struct UnkHash_0201716c {
    u32 v;
} UnkHash_0201716c;

typedef struct UnkTab_021041d0 {
    u32 f0;
    u32 f4;
    u32 neg10;
    u32 neg5;
    u32 p15;
    u32 p10;
    u32 p5;
    u32 p2;
    u32 catC;
    u32 a2;
    u32 a1;
    u32 a0;
    u32 b2;
    u32 b0;
    u32 b1;
    u32 catB;
    u32 catA;
} UnkTab_021041d0;

typedef struct UnkObj_0201716c {
    u8 pad0[0x5c];
    s32 f5c;
    s32 f60;
    s32 f64;
} UnkObj_0201716c;

extern UnkTab_021041d0 data_021041d0;

void func_0201716c(UnkObj_0201716c *o, UnkHash_0201716c cat, UnkHash_0201716c val) {
    if (cat.v == data_021041d0.catA) {
        if (val.v == data_021041d0.a0) {
            o->f60 = 0;
        } else if (val.v == data_021041d0.a1) {
            o->f60 = 1;
        } else if (val.v == data_021041d0.a2) {
            o->f60 = 2;
        }
    } else if (cat.v == data_021041d0.catB) {
        if (val.v == data_021041d0.b0) {
            o->f5c = 0;
        } else if (val.v == data_021041d0.b2) {
            o->f5c = 2;
        } else if (val.v == data_021041d0.b1) {
            o->f5c = 1;
        }
    } else if (cat.v == data_021041d0.catC) {
        if (val.v == data_021041d0.p2) {
            o->f64 = 2;
        } else if (val.v == data_021041d0.p5) {
            o->f64 = 5;
        } else if (val.v == data_021041d0.p10) {
            o->f64 = 10;
        } else if (val.v == data_021041d0.p15) {
            o->f64 = 15;
        } else if (val.v == data_021041d0.neg5) {
            o->f64 = -5;
        } else if (val.v == data_021041d0.neg10) {
            o->f64 = -10;
        }
    }
}

#pragma thumb reset
