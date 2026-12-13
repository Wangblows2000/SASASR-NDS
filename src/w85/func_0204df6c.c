// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSess_0204df6c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

typedef struct {
    u8 pad[0x28];
    u8 f28;
} UnkSub_0204df6c;

typedef struct {
    u8 pad[0x3c];
    UnkSub_0204df6c *f3c;
} UnkMgr_0204df6c;

typedef struct {
    u8 pad[0x174];
    u8 f174[0xf8];
    u8 f26c[4];
} UnkG_0204df6c;

typedef struct {
    u8 pad[0x1300];
    u32 f1300;
    u32 f1304;
    u8 f1308;
    u8 f1309;
    u8 pad130a[2];
    u32 f130c;
    u32 f1310;
    u32 f1314;
    u32 f1318;
    u32 f131c;
    u32 f1320;
    u8 f1324;
    u8 pad1325[3];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkStruct_0204df6c;

extern "C" {
extern char data_02108484[];
extern char data_0210849c[];
extern char data_021084c0[];
extern UnkG_0204df6c *data_027e0064;
extern UnkMgr_0204df6c *data_027e018c;
u32 func_020e378c(const char *s);
u32 func_02060de8(const char *s, u32 len, u32 poly);
BOOL func_02015864(void *, u32);
BOOL func_02014d84(void *, u32);
void func_020437b4(UnkSub_0204df6c *);
BOOL func_02043784(UnkSub_0204df6c *);
s32 func_0204316c(void *);
UnkSess_0204df6c *func_02042ec8(void *);
BOOL func_02045368(UnkSess_0204df6c *);
void func_020439cc(UnkSess_0204df6c *);
u8 func_0204e488(UnkStruct_0204df6c *o, u32 x, u32 y);
void func_0204e510(UnkStruct_0204df6c *o);
BOOL func_0204f168(UnkStruct_0204df6c *o, s32 idx, s32 force);
u32 func_0204e3c0(UnkStruct_0204df6c *o);
u8 func_0204df6c(UnkStruct_0204df6c *o, u32 x);
}

static inline BOOL Any_0204df6c(void) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (func_02015864(data_027e0064->f26c, i)) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 func_0204df6c(UnkStruct_0204df6c *o, u32 x) {
    u8 n;
    u32 i;
    o->f1348 = func_02060de8(data_02108484, func_020e378c(data_02108484), 0x04c11db7);
    if (o->f1309) {
        o->f1304 = 0;
    }
    if (o->f1304 == 0) {
        if (!Any_0204df6c()) {
            o->f1304 |= 2;
            o->f1328 |= 2;
        }
        if (!func_02014d84(data_027e0064->f174, x)) {
            o->f1304 |= 1;
            o->f1328 |= 1;
        }
    }
    func_020437b4(data_027e018c->f3c);
    n = 10 - data_027e018c->f3c->f28;
    if (n < func_0204e488(o, x, 0)) {
        o->f1348 = func_02060de8(data_0210849c, func_020e378c(data_0210849c), 0x04c11db7);
        return 0;
    }
    if (!func_0204316c(data_027e018c) || !func_02042ec8(data_027e018c) || func_02042ec8(data_027e018c)->v3()) {
        o->f1309 = 0;
        o->f1348 = func_02060de8(data_021084c0, func_020e378c(data_021084c0), 0x04c11db7);
        return 1;
    }
    if (o->f1330 == 6) {
        o->f1309 = 0;
        o->f1348 = func_02060de8(data_021084c0, func_020e378c(data_021084c0), 0x04c11db7);
        return 1;
    }
    if (!func_02045368(func_02042ec8(data_027e018c))) {
        o->f1300 = 0;
        o->f1304 = 0;
        o->f1328 = 0;
        o->f1309 = 0;
        o->f1314 = 0xff;
        o->f1308 = x;
        func_020439cc(func_02042ec8(data_027e018c));
        o->f1330 = 1;
    }
    if (o->f1330 == 1) {
        func_0204e510(o);
        return o->f1309;
    }
    for (i = 0; i < 3; i++) {
        if (!((1 << i) & o->f1304)) {
            if (o->f1330 == 0) {
                func_020437b4(data_027e018c->f3c);
                if (!func_02043784(data_027e018c->f3c)) {
                    func_0204e510(o);
                    return o->f1309;
                }
                func_0204f168(o, i, 1);
            }
            func_0204e510(o);
            return o->f1309;
        }
    }
    o->f1300 = 3;
    o->f1300 = func_0204e3c0(o);
    o->f1309 = 1;
    return o->f1309;
}

#pragma thumb reset
