// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSess_0204e8e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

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
    u8 pad1318[0x10];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkStruct_0204e8e8;

extern "C" {
extern char data_02108484[];
extern char data_021084c0[];
extern u8 *data_027e0064;
extern void *data_027e018c;
u32 func_020e378c(const char *s);
u32 func_02060de8(const char *s, u32 len, u32 poly);
BOOL func_02015054(void *, u32, void *);
s32 func_0204316c(void *);
UnkSess_0204e8e8 *func_02042ec8(void *);
BOOL func_02045368(UnkSess_0204e8e8 *);
void func_020439cc(UnkSess_0204e8e8 *);
void func_0204e510(UnkStruct_0204e8e8 *o);
BOOL func_0204e8e8(UnkStruct_0204e8e8 *o);
}

static inline BOOL Has_0204e8e8(u8 i) {
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = data_027e0064 + 0x126;
    if (q == 0)
        return FALSE;
    if (func_02015054(data_027e0064 + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

BOOL func_0204e8e8(UnkStruct_0204e8e8 *o) {
    u8 n;
    u8 i;
    o->f1348 = func_02060de8(data_02108484, func_020e378c(data_02108484), 0x04c11db7);
    n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_0204e8e8(i)) {
            n++;
        }
    }
    if (n == 0) {
        return TRUE;
    }
    if (!func_0204316c(data_027e018c) || !func_02042ec8(data_027e018c) || func_02042ec8(data_027e018c)->v3()) {
        o->f1309 = 0;
        o->f1348 = func_02060de8(data_021084c0, func_020e378c(data_021084c0), 0x04c11db7);
        return TRUE;
    }
    if (o->f1330 == 6) {
        o->f1309 = 0;
        return TRUE;
    }
    if (!func_02045368(func_02042ec8(data_027e018c)) && o->f1330 != 1) {
        o->f1328 = 0;
        o->f1309 = 0;
        o->f1314 = 4;
        o->f1308 = 0;
        func_020439cc(func_02042ec8(data_027e018c));
        o->f1330 = 1;
    }
    if (o->f1330 == 1) {
        func_0204e510(o);
        return FALSE;
    }
    for (; o->f1308 < 0x18; o->f1308++) {
        if (Has_0204e8e8(o->f1308)) {
            o->f1330 = 3;
            func_0204e510(o);
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
