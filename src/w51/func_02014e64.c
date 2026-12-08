// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02014e64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02014e64 {
    u8 pad0[8];
    Sub_02014e64 *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct Save_02014e64 {
    u8 pad0[0x3d];
    u8 bits[5];
    u8 pad42[0x42 - 0x42];
    u8 f42;
};

struct Flags_02014e64 {
    u8 pad0[5];
    u8 f5;
};

extern "C" {
extern G_02014e64 *data_027e0064;
extern Flags_02014e64 data_0211498c;
s32 func_02014e20(Save_02014e64 *o);
BOOL func_02013158(Save_02014e64 *o, s32 id);
void func_0201300c(s32 id, s32 v);
void func_0201506c(Save_02014e64 *o, s32 id, u8 *bits);
void func_020132d4(Save_02014e64 *o, s32 id);
void func_02014e64(Save_02014e64 *o);
}

static inline BOOL IsSet_02014e64(Save_02014e64 *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o->bits[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on

void func_02014e64(Save_02014e64 *o)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 50; i++) {
        if (IsSet_02014e64(o, i)) {
            n++;
        }
    }
    if (n == 49 && data_027e0064->fb08 != 0x10 && !(u8)((o->f42 >> 7) & 1)) {
        data_0211498c.f5 |= 1;
        o->f42 |= 0x80;
        if (!data_027e0064->f1410) {
            data_027e0064->f8->Refresh();
        }
        if (func_02014e20(o) == 49 && data_027e0064->fb08 != 0x10 && !func_02013158(o, 47)) {
            func_0201300c(47, 1);
            func_0201506c(o, 47, o->bits);
            if (!data_027e0064->f1410) {
                data_027e0064->f8->Refresh();
            }
            if (func_02014e20(o) == 49) {
                func_020132d4(o, 47);
            }
        }
    }
}

#pragma thumb reset
