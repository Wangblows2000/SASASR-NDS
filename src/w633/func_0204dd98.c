#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 a[11];
    u8 b[11];
    u8 c[16];
    u8 pad2a[2];
    u32 f2c;
    u8 f30;
    u8 f31;
    u32 f34;
    u32 f38;
    u32 f3c;
} UnkStruct_0204dd98_e;

typedef struct {
    UnkStruct_0204dd98_e e0[6];
    UnkStruct_0204dd98_e e1[64];
    UnkStruct_0204dd98_e e2[6];
    u32 f1300;
    u32 f1304;
    u8 f1308;
    u8 f1309;
    u32 f130c;
    u32 f1310;
    u32 f1314;
    u32 f1318;
    u32 f131c;
    u32 f1320;
    u8 f1324;
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 f1334[3];
    u32 f1338;
    u32 f133c;
    u32 f1340;
    u32 f1344;
    u32 f1348;
} UnkStruct_0204dd98;

extern char data_02108484[];
u32 func_020e378c(const char *s);
u32 func_02060de8(const char *s, u32 len, u32 poly);

static inline void InitElem(UnkStruct_0204dd98_e *e) {
    e->f0 = 0;
    e->f2c = 0;
    e->f30 = 1;
    e->f31 = 0;
    e->f34 = 0;
    e->f38 = 0;
    e->f3c = 0;
    __builtin__clear(e->a, sizeof(e->a));
    __builtin__clear(e->b, sizeof(e->b));
    __builtin__clear(e->c, sizeof(e->c));
}

UnkStruct_0204dd98 *func_0204dd98(UnkStruct_0204dd98 *o) {
    UnkStruct_0204dd98_e *e;
    e = o->e0;
    do { InitElem(e); e++; } while (e < o->e0 + 6);
    e = o->e1;
    do { InitElem(e); e++; } while (e < o->e1 + 64);
    e = o->e2;
    do { InitElem(e); e++; } while (e < o->e2 + 6);
    o->f1300 = 0;
    o->f1304 = 0;
    o->f1308 = 0;
    o->f1309 = 0;
    o->f130c = 0;
    o->f1310 = 0;
    o->f1314 = 0xff;
    o->f1318 = 0;
    o->f131c = 0;
    o->f1320 = 0;
    o->f1324 = 0;
    o->f1328 = 0;
    o->f132c = 0;
    o->f1330 = 0;
    o->f1344 = 0;
    o->f1338 = 2;
    o->f133c = 3;
    o->f1340 = 1;
    __builtin__clear(o->f1334, sizeof(o->f1334));
    o->f1348 = func_02060de8(data_02108484, func_020e378c(data_02108484), 0x04c11db7);
    return o;
}

#pragma thumb reset
